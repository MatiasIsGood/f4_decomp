// src/f4staging/f4blk_140210000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x140217720
namespace f4m_140217720 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// ---------------------------------------------------------------------------------------------------------------
// Havok memory

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

void FUN_1414d7200(hkMemoryAllocator& mem, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

extern unsigned long DAT_145b02960;

struct hkMemoryRouter {
    static inline hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }

    char m_stack[0x58];
    hkMemoryAllocator* m_heap;
};

// ---------------------------------------------------------------------------------------------------------------
// Havok reference counting

struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void firstVirtualTableFunction();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    void removeReference() const;   // hkReferencedObject::removeReference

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

    inline void removeReferenceInline()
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

template <class T>
struct hkRefPtr {
    __forceinline hkRefPtr(T* p)
    {
        if (p)
            p->addReference();
        m_pntr = p;
    }
    __forceinline hkRefPtr(const hkRefPtr& other)
    {
        if (other.m_pntr)
            other.m_pntr->addReference();
        m_pntr = other.m_pntr;
    }
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReferenceInline();
    }
    __forceinline void setAndDontIncrementRefCount(T* p)
    {
        if (m_pntr && m_pntr != p)
            m_pntr->removeReferenceInline();
        m_pntr = p;
    }
    T* m_pntr;
};

// ---------------------------------------------------------------------------------------------------------------
// Havok containers

template <class T>
struct hkArrayBase {
    static const int CAPACITY_MASK = 0x3fffffff;

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline T& expandOne()
    {
        if (m_size == getCapacity()) {
            FUN_1414d7200(DAT_14382a4d0, this, sizeof(T));
        }
        ::new (m_data + m_size) T();
        return m_data[m_size++];
    }

    __forceinline void pushBack(const T& t)
    {
        if (m_size == getCapacity()) {
            FUN_1414d7200(DAT_14382a4d0, this, sizeof(T));
        }
        ::new (m_data + m_size) T(t);
        m_size++;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// ---------------------------------------------------------------------------------------------------------------
// Havok physics data

class hkVector4f;
extern const hkVector4f DAT_143828470;

class hknpShape : public hkReferencedObject {
};
class hknpSphereShape : public hknpShape {
};
hknpSphereShape* FUN_141578260(const hkVector4f& center, float radius);   // hknpSphereShape::createSphereShape

struct hkStringPtr {
    void* m_stringAndFlag;
};

void FUN_1414db1e0(void* self);                 // hknpBodyCinfo::hknpBodyCinfo

struct hknpBodyCinfo {
    hknpBodyCinfo() { FUN_1414db1e0(this); }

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
void FUN_1414b0880(hknpMaterial* self);         // hknpMaterial::hknpMaterial
void FUN_1414b09c0(hknpMaterial* self);         // hknpMaterial::synchronizeFlags

struct hknpMaterial {
    hknpMaterial() { FUN_1414b0880(this); }

    unsigned long long m_fields[10];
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
    hkArrayBase<hkRefPtr<hkReferencedObject> > m_referencedObjects;
    void* m_name;
};

extern hkRefPtr<hknpPhysicsSystemData> DAT_1458e09a0;
extern float DAT_1458df638;
extern const float DAT_1436dbba0;

// ---------------------------------------------------------------------------------------------------------------
// Scene graph and physics objects

class NiAVObject;
class TESObjectCELL;
class bhkWorld;
class bhkPhysicsSystem;
class Projectile;

class bhkNPCollisionObject {
public:
    virtual ~bhkNPCollisionObject();
    virtual void vfunc001(); virtual void vfunc002(); virtual void vfunc003(); virtual void vfunc004(); virtual void vfunc005(); virtual void vfunc006();
    virtual void vfunc007(); virtual void vfunc008(); virtual void vfunc009(); virtual void vfunc010(); virtual void vfunc011(); virtual void vfunc012();
    virtual void vfunc013(); virtual void vfunc014(); virtual void vfunc015(); virtual void vfunc016(); virtual void vfunc017(); virtual void vfunc018();
    virtual void vfunc019(); virtual void vfunc020(); virtual void vfunc021(); virtual void vfunc022(); virtual void vfunc023(); virtual void vfunc024();
    virtual void vfunc025(); virtual void vfunc026(); virtual void vfunc027(); virtual void vfunc028(); virtual void vfunc029(); virtual void vfunc030();
    virtual void vfunc031(); virtual void vfunc032(); virtual void vfunc033(); virtual void vfunc034(); virtual void vfunc035(); virtual void vfunc036();
    virtual void vfunc037(); virtual void vfunc038(); virtual void vfunc039();
    virtual void SetSceneGraphObject(NiAVObject* sceneObject);   // 0x28
    virtual void vfunc041();
    virtual void vfunc042();
    virtual void vfunc043();
    virtual void vfunc044();
    virtual void vfunc045(bhkWorld* world);
    virtual void vfunc046(bhkWorld* world);
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        unsigned newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if ((newRefCount & 0x3ff) == 0)
            DeleteThis();
    }

    unsigned refCount;
};

class BSPointerHandle {
public:
    BSPointerHandle(unsigned h = 0) : handle(h) {}
    unsigned handle;
};

class TESForm {
public:
    virtual ~TESForm();

    char pad08[8];
    unsigned formFlags;
    char pad14[0xc];

    bool IsDeleted() const { return (formFlags >> 5) & 1; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void vfunc001(); virtual void vfunc002(); virtual void vfunc003(); virtual void vfunc004(); virtual void vfunc005(); virtual void vfunc006();
    virtual void vfunc007(); virtual void vfunc008(); virtual void vfunc009(); virtual void vfunc010(); virtual void vfunc011(); virtual void vfunc012();
    virtual void vfunc013(); virtual void vfunc014(); virtual void vfunc015(); virtual void vfunc016(); virtual void vfunc017(); virtual void vfunc018();
    virtual void vfunc019(); virtual void vfunc020(); virtual void vfunc021(); virtual void vfunc022(); virtual void vfunc023(); virtual void vfunc024();
    virtual void vfunc025(); virtual void vfunc026(); virtual void vfunc027(); virtual void vfunc028(); virtual void vfunc029(); virtual void vfunc030();
    virtual void vfunc031(); virtual void vfunc032(); virtual void vfunc033(); virtual void vfunc034(); virtual void vfunc035(); virtual void vfunc036();
    virtual void vfunc037(); virtual void vfunc038(); virtual void vfunc039(); virtual void vfunc040(); virtual void vfunc041(); virtual void vfunc042();
    virtual void vfunc043(); virtual void vfunc044(); virtual void vfunc045(); virtual void vfunc046(); virtual void vfunc047(); virtual void vfunc048();
    virtual void vfunc049(); virtual void vfunc050(); virtual void vfunc051(); virtual void vfunc052(); virtual void vfunc053(); virtual void vfunc054();
    virtual void vfunc055(); virtual void vfunc056(); virtual void vfunc057(); virtual void vfunc058(); virtual void vfunc059(); virtual void vfunc060();
    virtual void vfunc061(); virtual void vfunc062(); virtual void vfunc063(); virtual void vfunc064(); virtual void vfunc065(); virtual void vfunc066();
    virtual void vfunc067(); virtual void vfunc068(); virtual void vfunc069(); virtual void vfunc070(); virtual void vfunc071(); virtual void vfunc072();
    virtual void vfunc073(); virtual void vfunc074(); virtual void vfunc075(); virtual void vfunc076(); virtual void vfunc077(); virtual void vfunc078();
    virtual void vfunc079(); virtual void vfunc080(); virtual void vfunc081(); virtual void vfunc082(); virtual void vfunc083(); virtual void vfunc084();
    virtual void vfunc085(); virtual void vfunc086(); virtual void vfunc087(); virtual void vfunc088(); virtual void vfunc089(); virtual void vfunc090();
    virtual void vfunc091(); virtual void vfunc092(); virtual void vfunc093(); virtual void vfunc094(); virtual void vfunc095(); virtual void vfunc096();
    virtual void vfunc097(); virtual void vfunc098(); virtual void vfunc099(); virtual void vfunc100(); virtual void vfunc101(); virtual void vfunc102();
    virtual void vfunc103(); virtual void vfunc104(); virtual void vfunc105(); virtual void vfunc106(); virtual void vfunc107(); virtual void vfunc108();
    virtual void vfunc109(); virtual void vfunc110(); virtual void vfunc111(); virtual void vfunc112(); virtual void vfunc113(); virtual void vfunc114();
    virtual void vfunc115(); virtual void vfunc116(); virtual void vfunc117(); virtual void vfunc118(); virtual void vfunc119(); virtual void vfunc120();
    virtual void vfunc121(); virtual void vfunc122(); virtual void vfunc123(); virtual void vfunc124(); virtual void vfunc125(); virtual void vfunc126();
    virtual void vfunc127(); virtual void vfunc128(); virtual void vfunc129(); virtual void vfunc130(); virtual void vfunc131(); virtual void vfunc132();
    virtual void vfunc133(); virtual void vfunc134(); virtual void vfunc135(); virtual void vfunc136(); virtual void vfunc137(); virtual void vfunc138();
    virtual void vfunc139();
    virtual NiAVObject* Get3D() const;   // 0x8c
    virtual void vfunc141(); virtual void vfunc142(); virtual void vfunc143(); virtual void vfunc144(); virtual void vfunc145(); virtual void vfunc146();
    virtual void vfunc147(); virtual void vfunc148(); virtual void vfunc149(); virtual void vfunc150(); virtual void vfunc151(); virtual void vfunc152();
    virtual void vfunc153(); virtual void vfunc154(); virtual void vfunc155(); virtual void vfunc156(); virtual void vfunc157(); virtual void vfunc158();
    virtual void vfunc159(); virtual void vfunc160(); virtual void vfunc161(); virtual void vfunc162(); virtual void vfunc163(); virtual void vfunc164();
    virtual void vfunc165(); virtual void vfunc166(); virtual void vfunc167(); virtual void vfunc168(); virtual void vfunc169(); virtual void vfunc170();
    virtual void vfunc171(); virtual void vfunc172(); virtual void vfunc173(); virtual void vfunc174(); virtual void vfunc175(); virtual void vfunc176();
    virtual void vfunc177(); virtual void vfunc178(); virtual void vfunc179(); virtual void vfunc180();
    virtual const Projectile* IsProjectile() const;   // 0xb5

    BSPointerHandle FUN_140411410();   // TESObjectREFR::GetHandle

    char pad30[0x88];
    TESObjectCELL* parentCell;
    char padC0[0x20];
    TESForm* objectReference;
};

template <class T>
class NiPointer;
extern __declspec(noalias) bool FUN_14000ac90(const BSPointerHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut);

template <class T>
class NiPointer {
public:
    NiPointer() : ptr(0) {}
    __forceinline NiPointer(const BSPointerHandle& handle) : ptr(0) { FUN_14000ac90(handle, *this); }
    ~NiPointer()
    {
        if (ptr)
            ptr->DecRefCount();
    }
    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }
    T* ptr;
};

extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned next) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = next; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

// ---------------------------------------------------------------------------------------------------------------
// Callees

extern bool FUN_14014f2a0(const TESForm* apForm);                                // TESContainer::ContainerCanHoldForm
extern bool FUN_1401f4a60(const TESObjectREFR& arRef, bool aIgnoreInventory);   // Workshop::WorkshopCanScrapRef
extern bool FUN_1401f4960(const TESObjectREFR& arWorkshop, const TESObjectREFR& arRef);   // Workshop::IsReferenceWithinBuildableArea
extern bhkNPCollisionObject* FUN_141d8ce70(NiAVObject* apObject);                // bhkUtilFunctions::FindFirstCollisionObject
extern bhkWorld* FUN_1403b49a0(const TESObjectCELL* self);                       // TESObjectCELL::GetbhkWorld
extern void* FUN_1400030d0(unsigned __int64 aSize);                              // operator new
extern void FUN_141d8c540(NiAVObject& ar3d, bhkWorld* apWorld);                  // bhkUtilFunctions::SyncInstanceTo3d
extern bhkPhysicsSystem* FUN_141d83b60(void* mem, hknpPhysicsSystemData* data);
extern bhkNPCollisionObject* FUN_141d7eff0(void* mem, unsigned flags, bhkPhysicsSystem* system);

struct CollisionObjectArray;
extern CollisionObjectArray DAT_1458e0988;
extern unsigned FUN_14005cea0(void* self, bhkNPCollisionObject* aP0);

struct WorkshopLambda {
    TESObjectREFR** workshop;
};

// src: PC_PDB_2019 0x140217720
int FUN_140217720(WorkshopLambda* self, TESObjectREFR* apRef)
{
    if (apRef && !apRef->IsDeleted()) {
        const bool bNotProjectile = apRef->IsProjectile() == 0;
        if (!(FUN_14014f2a0(apRef->objectReference) && bNotProjectile) && FUN_1401f4a60(*apRef, false)) {
            NiPointer<TESObjectREFR> spref(apRef->FUN_140411410());
            if (*self->workshop && FUN_1401f4960(**self->workshop, *apRef)) {
                if (spref && !FUN_141d8ce70(spref->Get3D())) {
                    MemoryContext scope(0x57);
                    TESObjectCELL* cell = spref->parentCell;
                    bhkWorld* world = cell ? FUN_1403b49a0(cell) : 0;
                    NiAVObject* p3d = spref->Get3D();
                    if (world && p3d) {
                        if (!DAT_1458e09a0.m_pntr) {
                            hknpSphereShape* sphere = FUN_141578260(DAT_143828470, DAT_1458df638 * DAT_1436dbba0);
                            void* dataMemory = hkMemoryRouter::getInstance().m_heap->blockAlloc(0x78);
                            hknpPhysicsSystemData* data = dataMemory ? FUN_14005de80(dataMemory) : 0;

                            hknpBodyCinfo& body = data->m_bodyCinfos.expandOne();
                            body.m_collisionFilterInfo = 0x3000f;
                            body.m_motionId = 0x7fffffff;
                            body.m_shape = sphere;
                            body.m_materialId = static_cast<unsigned short>(data->m_materials.m_size);
                            FUN_1414b09c0(&data->m_materials.expandOne());
                            data->m_referencedObjects.pushBack(sphere);
                            sphere->removeReference();
                            DAT_1458e09a0.setAndDontIncrementRefCount(data);
                        }

                        void* systemMemory = FUN_1400030d0(0x28);
                        bhkPhysicsSystem* system = systemMemory ? FUN_141d83b60(systemMemory, DAT_1458e09a0.m_pntr) : 0;
                        void* collisionMemory = FUN_1400030d0(0x30);
                        bhkNPCollisionObject* collision = collisionMemory ? FUN_141d7eff0(collisionMemory, 0, system) : 0;
                        collision->SetSceneGraphObject(p3d);
                        collision->vfunc045(world);
                        FUN_141d8c540(*p3d, world);
                        collision->vfunc046(world);
                        FUN_14005cea0(&DAT_1458e0988, collision);
                    }
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_140217720
