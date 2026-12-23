// src/f4staging/f4blk_1402f0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x1402ff190
namespace f4m_1402ff190 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// ---------------------------------------------------------------------------------------------------------------
// Engine memory

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);

static inline void* AllocateFromManager(size_t size, unsigned alignment, bool aligned)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, alignment, aligned);
}

// ---------------------------------------------------------------------------------------------------------------
// Havok memory

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

void FUN_1414d7200(hkMemoryAllocator& alloc, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

static inline hkMemoryAllocator& ContainerAllocator() { return DAT_14382a4d0; }

struct hkLifoAllocator : hkMemoryAllocator {
    void* FUN_141506f20(int numBytes);             // allocateFromNewSlab
    void FUN_141507190(void* p, int numBytes);     // slowBlockFree

    inline void* fastBlockAlloc(int numBytesIn)
    {
        int numBytes = (numBytesIn + 127) & ~127;
        void* ret = m_cur;
        void* nextCur = static_cast<char*>(ret) + numBytes;
        if (numBytes <= m_slabSize && nextCur <= m_end) {
            m_cur = nextCur;
            return ret;
        }
        return FUN_141506f20(numBytes);
    }

    inline void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            FUN_141507190(p, numBytes);
        }
    }

    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
    void* m_cachedEmptySlab;
    hkMemoryAllocator* m_slabAllocator;
    hkMemoryAllocator* m_largeAllocator;
    hkMemoryAllocator* m_internalAllocator;
};

extern unsigned long DAT_145b02960;

struct hkMemoryRouter {
    static inline hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }

    hkLifoAllocator m_stack;
    hkMemoryAllocator* m_temp;
    hkMemoryAllocator* m_heap;
};

// ---------------------------------------------------------------------------------------------------------------
// Havok reference counting

struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void firstVirtualTableFunction();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    inline void addReference()
    {
        if (m_memSizeAndFlags) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_word;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&m_word, newValue, oldValue) != oldValue);
        }
    }

    inline void removeReference()
    {
        if (m_memSizeAndFlags) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_word;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&m_word, newValue, oldValue) != oldValue);
            if ((newValue & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        long m_word;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

// ---------------------------------------------------------------------------------------------------------------
// Havok containers

template <class T>
struct hkArrayBase {
    static const int CAPACITY_MASK = 0x3fffffff;
    static const int DONT_DEALLOCATE_FLAG = (int)0x80000000;

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        T* data = m_data;
        for (int i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        m_size = 0;
    }

    T& expandOne()
    {
        if (m_size == getCapacity()) {
            FUN_1414d7200(DAT_14382a4d0, this, sizeof(T));
        }
        ::new (m_data + m_size) T();
        return m_data[m_size++];
    }

    template <class A>
    void pushBack(const A& a)
    {
        if (m_size == getCapacity()) {
            FUN_1414d7200(DAT_14382a4d0, this, sizeof(T));
        }
        ::new (m_data + m_size) T(a);
        m_size++;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
struct hkArray : hkArrayBase<T> {
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
    __forceinline ~hkArray()
    {
        this->clear();
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0) {
            ContainerAllocator().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        }
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

template <class T>
struct hkLocalArray : hkArray<T> {
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        if (capacity) {
            this->m_data = static_cast<T*>(hkMemoryRouter::getInstance().m_stack.fastBlockAlloc(capacity * sizeof(T)));
        } else {
            this->m_data = 0;
        }
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data) {
            this->clear();
        }
        void* memory = m_localMemory;
        int numBytes = (m_initialCapacity * sizeof(T) + 127) & ~127;
        hkMemoryRouter::getInstance().m_stack.fastBlockFree(memory, numBytes);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

// ---------------------------------------------------------------------------------------------------------------
// Havok math

extern __declspec(align(16)) const float DAT_142c72ce0[4];
extern __declspec(align(16)) const float DAT_142c72cf0[4];
extern __declspec(align(16)) const float DAT_142c72d10[4];
extern const float DAT_1436e2584;

struct hkVector4f {
    hkVector4f() {}

    inline float getComponent(const float* mask) const
    {
        __m128 selected = _mm_and_ps(_mm_load_ps(mask), m_quad);
        selected = _mm_or_ps(_mm_shuffle_ps(selected, selected, 0x4e), selected);
        selected = _mm_or_ps(_mm_shuffle_ps(selected, selected, 0xb1), selected);
        return _mm_cvtss_f32(selected);
    }

    __m128 m_quad;
};

// ---------------------------------------------------------------------------------------------------------------
// Havok physics data

class hknpShape : public hkReferencedObject {
};
class hknpCompressedMeshShape : public hknpShape {
};

struct hkStringPtr {
    void* m_stringAndFlag;
};
void FUN_1414b01c0(hkStringPtr* self);          // ~hkStringPtr

void FUN_1414db1e0(void* self);                 // hknpBodyCinfo::hknpBodyCinfo

struct hknpBodyCinfo {
    hknpBodyCinfo() { FUN_1414db1e0(this); }
    ~hknpBodyCinfo()
    {
        hkReferencedObject* frame = m_localFrame;
        if (frame)
            frame->removeReference();
        m_localFrame = 0;
        FUN_1414b01c0(&m_name);
    }

    hknpShape* m_shape;
    unsigned m_reservedBodyId;
    unsigned m_motionId;
    unsigned char m_qualityId;
    unsigned short m_materialId;
    unsigned m_collisionFilterInfo;
    unsigned m_flags;
    float m_collisionLookAheadDistance;
    hkStringPtr m_name;
    unsigned long long m_userData;
    __m128 m_position;
    __m128 m_orientation;
    unsigned long long m_spuFlags;
    hkReferencedObject* m_localFrame;
};

struct hknpMaterial;
void FUN_1414b0880(hknpMaterial* self);                                  // hknpMaterial::hknpMaterial
hknpMaterial& FUN_140303090(hknpMaterial* self, const hknpMaterial& that);   // hknpMaterial::operator=

struct hknpMaterial {
    hknpMaterial() { FUN_1414b0880(this); }
    hknpMaterial& operator=(const hknpMaterial& that) { return FUN_140303090(this, that); }

    unsigned long long m_fields[10];
};

struct hkReferencedObjectPtr {
    hkReferencedObjectPtr(hkReferencedObject* p)
    {
        if (p)
            p->addReference();
        m_pntr = p;
    }
    hkReferencedObject* m_pntr;
};

class hknpPhysicsSystemData;
hknpPhysicsSystemData* FUN_14005de80(void* self);   // hknpPhysicsSystemData::hknpPhysicsSystemData

class hknpPhysicsSystemData : public hkReferencedObject {
public:
    hkArrayBase<hknpMaterial> m_materials;
    hkArrayBase<char> m_motionProperties;
    hkArrayBase<char> m_motionCinfos;
    hkArrayBase<hknpBodyCinfo> m_bodyCinfos;
    hkArrayBase<char> m_constraintCinfos;
    hkArrayBase<hkReferencedObjectPtr> m_referencedObjects;
    void* m_name;
};

extern hknpCompressedMeshShape* FUN_141d8c7a0(void* arCombinedBodies, hkVector4f& arCombinedBodyPosOUT);

// ---------------------------------------------------------------------------------------------------------------
// Scene graph

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    inline void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    inline void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
            DeleteThis();
    }

    uint32_t m_uiRefCount;
};

class NiObject : public NiRefObject {
};
class NiObjectNET : public NiObject {
public:
    char m_reserved[0x50];
};
struct NiPoint3 {
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    float x;
    float y;
    float z;
};

class NiAVObject : public NiObjectNET {
public:
    NiPoint3 m_translate;
};
class NiNode : public NiAVObject {
public:
    NiNode(unsigned int uiArrayLength);
};

class NiCollisionObject : public NiObject {
};
class NiExtraData : public NiObject {
};
class bhkPhysicsSystem;

void FUN_14005f600(NiAVObject* self, NiCollisionObject* pkCollisionObject);   // NiAVObject::SetCollisionObject
bool FUN_141b978c0(NiObjectNET* self, NiExtraData* pkExtra);                   // NiObjectNET::AddExtraData
bhkPhysicsSystem* FUN_141d83b60(void* mem, hknpPhysicsSystemData* data);
NiCollisionObject* FUN_141d7eff0(void* mem, unsigned flags, bhkPhysicsSystem* system);
NiExtraData* FUN_141cade80(void* mem, unsigned value);

template <class T>
struct NiPointer {
    NiPointer(T* p) : m_pObject(p)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& other)
    {
        m_pObject = other.m_pObject;
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* m_pObject;
};

struct NodeArena {
    NiPointer<NiNode>* FUN_140305770();   // Reserve
};

// ---------------------------------------------------------------------------------------------------------------
// The lambda and its helpers

extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern void FUN_141b10d00(BSTArrayBase*);
extern void FUN_141b10fc0(BSTArrayBase*);
extern void FUN_141b11250(BSTArrayHeapAllocator*);

template <class T>
struct BSTArrayIterator {
    BSTArrayIterator(T* p) : m_ptr(p) {}
    BSTArrayIterator& operator++()
    {
        ++m_ptr;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return m_ptr != other.m_ptr; }
    T& operator*() const { return *m_ptr; }

    T* m_ptr;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    BSTArray()
    {
        FUN_141b10fd0(this);
        FUN_141b10d00(this);
    }
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

class Item;
class StaticCollection;

struct CollectLambda {
    unsigned* aLayer;
    BSTArray<Item*>* items;
};

struct CombineLambda {
    hkLocalArray<hknpBodyCinfo>* combinedStaticBodies;
    NodeArena* arena;
    int FUN_1402ffd80(Item* item);
};

struct BuildLambda {
    StaticCollection* collection;
    NodeArena* arena;
    hknpMaterial* material;
};

void FUN_140300ba0(StaticCollection* collection, CollectLambda* functor);

// src: PC_PDB_2019 0x1402ff190
int FUN_1402ff190(BuildLambda* self, unsigned aLayer)
{
    BSTArray<Item*> items;
    CollectLambda collect = { &aLayer, &items };
    FUN_140300ba0(self->collection, &collect);

    hkLocalArray<hknpBodyCinfo> combinedStaticBodies(items.size);
    CombineLambda combine = { &combinedStaticBodies, self->arena };
    Item** it = items.size == 0 ? 0 : static_cast<Item**>(items.data);
    Item** end = items.size == 0 ? 0 : static_cast<Item**>(items.data) + items.size;
    Item*** cursor = &it;
    for (; *cursor != end; ++*cursor) {
        if (combine.FUN_1402ffd80(**cursor) != 1)
            break;
    }

    if (combinedStaticBodies.m_size) {
        hkVector4f combinedBodyPos;
        hknpCompressedMeshShape* colA = FUN_141d8c7a0(&combinedStaticBodies, combinedBodyPos);
        if (colA) {
            NiNode* nodeMemory = static_cast<NiNode*>(AllocateFromManager(0x140, 16, true));
            NiPointer<NiNode> node(new (nodeMemory) NiNode(0));

            void* dataMemory = hkMemoryRouter::getInstance().m_heap->blockAlloc(0x78);
            hknpPhysicsSystemData* data = dataMemory ? FUN_14005de80(dataMemory) : 0;

            hknpBodyCinfo& cinfo = data->m_bodyCinfos.expandOne();
            cinfo.m_shape = colA;
            cinfo.m_collisionFilterInfo = aLayer;
            colA->addReference();
            data->m_referencedObjects.pushBack(colA);
            colA->removeReference();
            colA->removeReference();

            data->m_materials.expandOne() = *self->material;

            void* systemMemory = AllocateFromManager(0x28, 0, false);
            bhkPhysicsSystem* system = systemMemory ? FUN_141d83b60(systemMemory, data) : 0;
            data->removeReference();

            void* collisionMemory = AllocateFromManager(0x30, 0, false);
            NiPointer<NiCollisionObject> collision(collisionMemory ? FUN_141d7eff0(collisionMemory, 0, system) : 0);
            FUN_14005f600(node.m_pObject, collision.m_pObject);

            void* extraMemory = AllocateFromManager(0x20, 0, false);
            FUN_141b978c0(node.m_pObject, extraMemory ? FUN_141cade80(extraMemory, 2) : 0);

            NodeArena* arena = self->arena;
            NiPoint3 translate;
            translate.x = combinedBodyPos.getComponent(DAT_142c72ce0) * DAT_1436e2584;
            translate.y = combinedBodyPos.getComponent(DAT_142c72cf0) * DAT_1436e2584;
            translate.z = combinedBodyPos.getComponent(DAT_142c72d10) * DAT_1436e2584;
            node.m_pObject->m_translate = translate;

            NiPointer<NiNode>* slot = arena->FUN_140305770();
            if (slot) {
                new (slot) NiPointer<NiNode>(node);
                slot->m_pObject = node.m_pObject;
            }
        }
    }
    return 1;
}
}   // namespace f4m_1402ff190
