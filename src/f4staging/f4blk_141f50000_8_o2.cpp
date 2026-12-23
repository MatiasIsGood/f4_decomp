// src/f4staging/f4blk_141f50000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x141f58100
namespace f4m_141f58100 {
struct IntArray_141f59770;

struct Object_141f58100
{
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
};

struct EntryArray_141f58100
{
    Object_141f58100* data;
    int32_t size;
    uint32_t capacityBits;
};

struct Owner_141f58100
{
    uint8_t unk00[0x40];
    EntryArray_141f58100 array;
};

extern uint32_t DAT_14382a4d0;
void FUN_1414d7200(void*,IntArray_141f59770*,uint32_t);

void FUN_141f58100(Owner_141f58100* owner, const Object_141f58100* entry)
{
    EntryArray_141f58100* array = &owner->array;

    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (IntArray_141f59770*)array, 0x30);

    Object_141f58100* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
        slot->unk20 = entry->unk20;
    }

    array->size++;
}
}   // namespace f4m_141f58100

// @f4 0x141f58170
namespace f4m_141f58170 {
extern unsigned char DAT_14656d580[];

void* FUN_141f58170()
{
    return DAT_14656d580;
}
}   // namespace f4m_141f58170

// @f4 0x141f58180
namespace f4m_141f58180 {
// src: RTTI 0x141f58180 (hkStorageSkinnedMeshShape, vtable slot 11)

// A Havok string handle: the low bit of the pointer marks the copy that the
// handle itself owns. The shared headers do not describe it.
struct hkStringPtr
{
    const char* c_str() const
    {
        return (const char*)(m_stringAndFlag & ~(unsigned long long)1);
    }

    unsigned long long m_stringAndFlag;
};

class hkStorageSkinnedMeshShape
{
public:
    virtual const char* getName() const;
};

// The shape keeps its name string at this offset; the class layout itself is not
// part of the shared headers.
const char* hkStorageSkinnedMeshShape::getName() const
{
    const hkStringPtr* name = (const hkStringPtr*)((const char*)this + 0x50);
    return name->c_str();
}
}   // namespace f4m_141f58180

// @f4 0x141f58190
namespace f4m_141f58190 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void FUN_1414b01e0(void*);

void FUN_141f58190(Object* apArg1)
{
    FUN_1414b01e0(&apArg1->m50);
}
}   // namespace f4m_141f58190

// @f4 0x141f581a0
namespace f4m_141f581a0 {
// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

// src: Havok (hkContainerHeapAllocator::s_alloc)
extern hkMemoryAllocator DAT_14382a4d0;

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// src: Havok (hkArrayUtil)
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        return m_data[m_size++];
    }

    void _append(hkMemoryAllocator& alloc, const T* a, int numElem);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArray<T, Allocator>)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    T& expandOne() { return this->_expandOne(Allocator::get()); }
    void append(const T* a, int numElem) { this->_append(Allocator::get(), a, numElem); }
};

// src: PC_PDB_2019 (hkSkinnedMeshShape)
class hkSkinnedMeshShape
{
public:
    struct BoneSetIdDiscriminant;

    struct BoneSet
    {
        unsigned short m_boneBufferOffset;   // 00
        unsigned short m_numBones;           // 02
    };

    struct BoneSection;
    struct Part;

    virtual ~hkSkinnedMeshShape();

    unsigned int m_memSizeAndRefCount;   // 08
};

// src: Havok (hkHandle)
template <class T, T INVALID, class Discriminant>
struct hkHandle
{
    hkHandle(T v) : m_value(v) {}
    T m_value;
};

// src: PC_PDB_2019 (hkStorageSkinnedMeshShape)
class hkStorageSkinnedMeshShape : public hkSkinnedMeshShape
{
public:
    typedef hkHandle<unsigned short, 65535, hkSkinnedMeshShape::BoneSetIdDiscriminant> BoneSetId;

    BoneSetId addBoneSet(const short* boneIndices, int numBones);

    hkArray<short, hkContainerHeapAllocator> m_bonesBuffer;      // 10
    hkArray<BoneSet, hkContainerHeapAllocator> m_boneSets;       // 20
};

// src: PC_PDB_2019 0x141f581a0
hkStorageSkinnedMeshShape::BoneSetId hkStorageSkinnedMeshShape::addBoneSet(const short* boneIndices, int numBones)
{
    const BoneSetId boneSetId((unsigned short)m_boneSets.getSize());
    BoneSet& boneSet = m_boneSets.expandOne();
    boneSet.m_boneBufferOffset = (unsigned short)m_bonesBuffer.getSize();
    boneSet.m_numBones = (unsigned short)numBones;
    m_bonesBuffer.append(boneIndices, numBones);
    return boneSetId;
}
}   // namespace f4m_141f581a0

// @f4 0x141f58290
namespace f4m_141f58290 {
struct Item16_141f58290
{
    uint8_t unk00[0x10];
};

void FUN_141f56de0(Item16_141f58290* item);

void FUN_141f58290(Item16_141f58290* items, int count)
{
    if (count <= 0)
        return;

    uint64_t remaining = (uint32_t)count;
    Item16_141f58290* current = items;
    do
    {
        if (current != 0)
            FUN_141f56de0(current);
        current = (Item16_141f58290*)((uint8_t*)current + 0x10);
        --remaining;
    } while (remaining != 0);
}
}   // namespace f4m_141f58290

// @f4 0x141f58320
namespace f4m_141f58320 {
// FUN_141f58320: destroys a run of 16-byte entries that each hold a reference-counted object pointer, from the last
// to the first, releasing each reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for such entries).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void FUN_141f58320(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

struct Entry
{
    hkRefPtr<hkReferencedObject> object;
    uint8_t unknown008[0x8];
};

template void hkArrayUtil::FUN_141f58320<Entry>(Entry* t, int n);
}   // namespace f4m_141f58320

// @f4 0x141f583f0
namespace f4m_141f583f0 {
// src: PC_PDB_2019 0x141f583f0

class hkBool {
    char m_bool;
public:
    __forceinline hkBool() {}
    __forceinline hkBool(bool b) : m_bool(static_cast<char>(b)) {}
    __forceinline operator bool() const { return m_bool != 0; }
};

template <typename TYPE, uint32_t INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    TYPE m_value;
    __forceinline hkHandle() {}
    __forceinline hkHandle& operator=(hkHandle other) {
        m_value = other.m_value;
        return *this;
    }
};

template <typename T>
struct hkPadSpu {
    T m_storage;
    __forceinline hkPadSpu() {}
    __forceinline void operator=(T val) { m_storage = val; }
    __forceinline operator T() const { return m_storage; }
};

struct __declspec(align(16)) hkVector4f {
    __m128 m_quad;
    __forceinline void operator=(const hkVector4f& v) {
        m_quad = v.m_quad;
    }
};

class hkSkinnedMeshShape { public: struct BoneSetIdDiscriminant {};
struct Part { int m_startVertex; int m_numVertices; int m_startIndex; int m_numIndices; hkHandle<uint16_t, 65535, BoneSetIdDiscriminant> m_boneSetId; uint16_t m_meshSectionIndex; hkVector4f m_boundingSphere; }; };

namespace hkAlgorithm {
template <typename T> class less { public: __forceinline int operator()(const T& a, const T& b) const { return (a < b); } };
template <typename T, typename L> void quickSortRecursive(T* pArr, int d, int h, L cmpLess);
}
typedef bool (*CmpFn_t)(const hkSkinnedMeshShape::Part&, const hkSkinnedMeshShape::Part&);
template <>
void hkAlgorithm::quickSortRecursive<hkSkinnedMeshShape::Part, CmpFn_t>(hkSkinnedMeshShape::Part* pArr, int d, int h, CmpFn_t cmpLess) {
    int i, j;
    __declspec(align(16)) hkSkinnedMeshShape::Part str;
begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];
    do {
        while (cmpLess(pArr[j], str)) { j++; }
        while (cmpLess(str, pArr[i])) { i--; }
        if (i >= j) {
            if (i != j) {
                hkSkinnedMeshShape::Part* pi = pArr + i;
                hkSkinnedMeshShape::Part* pj = pArr + j;
                __declspec(align(16)) hkSkinnedMeshShape::Part zal;
                zal = *pi; *pi = *pj; *pj = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);
    if (d < i) { quickSortRecursive(pArr, d, i, cmpLess); }
    if (j < h) { d = j; goto begin; }
}
}   // namespace f4m_141f583f0

// @f4 0x141f58890
namespace f4m_141f58890 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f58890)

struct hkMemoryAllocator_141f58890 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141f58890 {
    uint64_t f;
};

template <typename T>
struct hkArray_141f58890 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f58890*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f58890<Elem_141f58890>;
}   // namespace f4m_141f58890

// @f4 0x141f588f0
namespace f4m_141f588f0 {
class hkMemoryAllocator
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void bufFree(void* p, int numBytes);   // 0x20
};

extern hkMemoryAllocator DAT_14382a4d0;
inline hkMemoryAllocator& hkContainerHeapAllocator_get() { return DAT_14382a4d0; }

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        volatile long m_refAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

struct hkContainerHeapAllocator {};

struct hkSkinnedMeshShape
{
    struct BoneSection
    {
        hkReferencedObject* m_startBoneIndex;   // 0x00
        int m_numBones;                         // 0x08
        int m_pad;

        ~BoneSection()
        {
            if (m_startBoneIndex)
                m_startBoneIndex->removeReference();
            m_startBoneIndex = 0;
        }
    };
};

template <typename T, typename A>
class hkArray
{
public:
    ~hkArray();
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141f588f0
template <>
hkArray<hkSkinnedMeshShape::BoneSection, hkContainerHeapAllocator>::~hkArray()
{
    hkSkinnedMeshShape::BoneSection* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~BoneSection();
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        hkContainerHeapAllocator_get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkSkinnedMeshShape::BoneSection));
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_141f588f0

// @f4 0x141f589c0
namespace f4m_141f589c0 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator DAT_14382a4d0;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void FUN_141f589c0(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &DAT_14382a4d0;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141f589c0

// @f4 0x141f58a20
namespace f4m_141f58a20 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141f58a20)

struct hkMemoryAllocator_141f58a20 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141f58a20 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_141f58a20 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141f58a20() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f58a20*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f58a20<Elem_141f58a20>;
}   // namespace f4m_141f58a20

// @f4 0x141f58ac0
namespace f4m_141f58ac0 {
// Reference-counted mesh object: the low half of m_memSizeAndRefCount is the count.
class MeshReferenced
{
public:
    virtual ~MeshReferenced();
    virtual void firstVirtual();
    virtual void secondVirtual();
    virtual void deleteThisReferencedObject();

    unsigned int m_memSizeAndRefCount; // +8
};

// A bone section owns a reference to the mesh buffer it points at.
struct BoneSection
{
    ~BoneSection()
    {
        MeshReferenced* mesh = m_meshBuffer;
        if (mesh != nullptr && (unsigned short)(mesh->m_memSizeAndRefCount >> 16) != 0) {
            unsigned int oldCount;
            unsigned int newCount;
            do {
                oldCount = mesh->m_memSizeAndRefCount;
                newCount = (oldCount & 0xffff0000u) | (((oldCount & 0xffffu) - 1u) & 0xffffu);
            } while (!hkAtomic::compareAndSwap<hkUint32>(&mesh->m_memSizeAndRefCount, oldCount, newCount));
            if ((unsigned short)newCount == 0)
                mesh->deleteThisReferencedObject();
        }
        m_meshBuffer = nullptr;
    }

    MeshReferenced* m_meshBuffer; // +0
    unsigned __int64 m_reserved;  // +8
};

struct BoneSet
{
    unsigned int m_id;
};

struct Part
{
    unsigned __int64 m_data[6];
};

struct StorageMeshShape
{
    unsigned __int64 m_baseData[2];                              // +0x00
    hkArray<short, hkContainerHeapAllocator> m_bonesBuffer;       // +0x10
    hkArray<BoneSet, hkContainerHeapAllocator> m_boneSets;        // +0x20
    hkArray<BoneSection, hkContainerHeapAllocator> m_boneSections;// +0x30
    hkArray<Part, hkContainerHeapAllocator> m_parts;              // +0x40
    hkStringPtr m_name;                                           // +0x50
};

void FUN_1414b01c0(hkStringPtr* name);
void FUN_141f56e50(StorageMeshShape* shape);

void FUN_141f58ac0(StorageMeshShape* shape) // src: PC_PDB_2019 0x141f58ac0
{
    FUN_1414b01c0(&shape->m_name);
    shape->m_parts.clearAndDeallocate();
    shape->m_boneSections.clearAndDeallocate();
    shape->m_boneSets.clearAndDeallocate();
    shape->m_bonesBuffer.clearAndDeallocate();
    FUN_141f56e50(shape);
}
}   // namespace f4m_141f58ac0

// @f4 0x141f58c40
namespace f4m_141f58c40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141f58c40(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f58c40

// @f4 0x141f58c90
namespace f4m_141f58c90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141f58c90(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f58c90

// @f4 0x141f58cf0
namespace f4m_141f58cf0 {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141f58cf0)

struct hkRefObj_141f58cf0 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_141f58cf0*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr_141f58cf0 {
    const hkRefObj_141f58cf0* m_pntr;

    void FUN_141f58cf0(const hkRefPtr_141f58cf0& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call_141f58cf0(hkRefPtr_141f58cf0* a, const hkRefPtr_141f58cf0& b) {
    a->FUN_141f58cf0(b);
}
}   // namespace f4m_141f58cf0

// @f4 0x141f58d90
namespace f4m_141f58d90 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_141f58d90 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141f58d90
template <>
void hkRefPtr<Obj_141f58d90>::operator=(Obj_141f58d90* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141f58d90

// @f4 0x141f58e20
namespace f4m_141f58e20 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned short m8; // +0x8
    unsigned short ma; // +0xa
};

struct Object2
{
    void* m0; // +0x0
    unsigned short m8; // +0x8
    unsigned short ma; // +0xa
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* FUN_141f58e20(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        HkAddReference(apArg2->m0);
    }
    if (apArg1->m0 != 0)
    {
        HkRemoveReference(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    apArg1->ma = apArg2->ma;
    return apArg1;
}
}   // namespace f4m_141f58e20

// @f4 0x141f58f90
namespace f4m_141f58f90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141f56e50(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141f58f90(hkObj* self, uint32_t flags) {
    FUN_141f56e50(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f58f90

// @f4 0x141f58ff0
namespace f4m_141f58ff0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141f58ac0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141f58ff0(hkObj* self, uint32_t flags) {
    FUN_141f58ac0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x58 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f58ff0
