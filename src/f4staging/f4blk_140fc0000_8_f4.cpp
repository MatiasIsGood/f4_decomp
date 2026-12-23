// src/f4staging/f4blk_140fc0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140fc8800
namespace f4m_140fc8800 {
class NiAVObject;

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount() { if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0) DeleteThis(); }
};

class TESObjectREFR
{
public:
    virtual void Vf000();
    virtual void Vf001();
    virtual void Vf002();
    virtual void Vf003();
    virtual void Vf004();
    virtual void Vf005();
    virtual void Vf006();
    virtual void Vf007();
    virtual void Vf008();
    virtual void Vf009();
    virtual void Vf010();
    virtual void Vf011();
    virtual void Vf012();
    virtual void Vf013();
    virtual void Vf014();
    virtual void Vf015();
    virtual void Vf016();
    virtual void Vf017();
    virtual void Vf018();
    virtual void Vf019();
    virtual void Vf020();
    virtual void Vf021();
    virtual void Vf022();
    virtual void Vf023();
    virtual void Vf024();
    virtual void Vf025();
    virtual void Vf026();
    virtual void Vf027();
    virtual void Vf028();
    virtual void Vf029();
    virtual void Vf030();
    virtual void Vf031();
    virtual void Vf032();
    virtual void Vf033();
    virtual void Vf034();
    virtual void Vf035();
    virtual void Vf036();
    virtual void Vf037();
    virtual void Vf038();
    virtual void Vf039();
    virtual void Vf040();
    virtual void Vf041();
    virtual void Vf042();
    virtual void Vf043();
    virtual void Vf044();
    virtual void Vf045();
    virtual void Vf046();
    virtual void Vf047();
    virtual void Vf048();
    virtual void Vf049();
    virtual void Vf050();
    virtual void Vf051();
    virtual void Vf052();
    virtual void Vf053();
    virtual void Vf054();
    virtual void Vf055();
    virtual void Vf056();
    virtual void Vf057();
    virtual const char* GetFormEditorID() const;
    virtual void Vf059();
    virtual void Vf060();
    virtual void Vf061();
    virtual void Vf062();
    virtual void Vf063();
    virtual void Vf064();
    virtual void Vf065();
    virtual void Vf066();
    virtual void Vf067();
    virtual void Vf068();
    virtual void Vf069();
    virtual void Vf070();
    virtual void Vf071();
    virtual void Vf072();
    virtual void Vf073();
    virtual void Vf074();
    virtual void Vf075();
    virtual void Vf076();
    virtual void Vf077();
    virtual void Vf078();
    virtual void Vf079();
    virtual void Vf080();
    virtual void Vf081();
    virtual void Vf082();
    virtual void Vf083();
    virtual void Vf084();
    virtual void Vf085();
    virtual void Vf086();
    virtual void Vf087();
    virtual void Vf088();
    virtual void Vf089();
    virtual void Vf090();
    virtual void Vf091();
    virtual void Vf092();
    virtual void Vf093();
    virtual void Vf094();
    virtual void Vf095();
    virtual void Vf096();
    virtual void Vf097();
    virtual void Vf098();
    virtual void Vf099();
    virtual void Vf100();
    virtual void Vf101();
    virtual void Vf102();
    virtual void Vf103();
    virtual void Vf104();
    virtual void Vf105();
    virtual void Vf106();
    virtual void Vf107();
    virtual void Vf108();
    virtual void Vf109();
    virtual void Vf110();
    virtual void Vf111();
    virtual void Vf112();
    virtual void Vf113();
    virtual void Vf114();
    virtual void Vf115();
    virtual void Vf116();
    virtual void Vf117();
    virtual void Vf118();
    virtual void Vf119();
    virtual void Vf120();
    virtual void Vf121();
    virtual void Vf122();
    virtual void Vf123();
    virtual void Vf124();
    virtual void Vf125();
    virtual void Vf126();
    virtual void Vf127();
    virtual void Vf128();
    virtual void Vf129();
    virtual void Vf130();
    virtual void Vf131();
    virtual void Vf132();
    virtual void Vf133();
    virtual void Vf134();
    virtual void Vf135();
    virtual void Vf136();
    virtual void Vf137();
    virtual void Vf138();
    virtual void Vf139();
    virtual NiAVObject* GetCurrent3D() const;
    uint8_t pad08[0xc];
    uint32_t formID;
    uint8_t pad18[0x8];
    BSHandleRefObject kHandle;
    void IncRefCount() { kHandle.IncRefCount(); }
    void DecRefCount() { kHandle.DecRefCount(); }
};

class bhkNPCollisionObject : public NiRefObject {};
class NiNode : public NiRefObject {};
class BGSMaterialType;
class BGSLoadFormBuffer;

template <class T> class NiPointer
{
public:
    NiPointer(T* p = 0) : m_pObject(p) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(const NiPointer& o)
    {
        T* pOld = m_pObject;
        if (pOld != o.m_pObject)
        {
            T* pNew = o.m_pObject;
            if (pNew) pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld) pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

template <int A, int B> class BSUntypedPointerHandle { public: uint32_t iHandle; };
template <class T, class U> class BSPointerHandle { public: U hHandle; };
class HandleManager;
template <class T, class M> class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21,5> >& ahHandle, NiPointer<T>& aspSmartPointerOut);
};

struct bhkCollisionQueryResultHandle { uint64_t h; };

struct TraverseLambda
{
    void* pThis;
    short* pCount;
    NiPointer<bhkNPCollisionObject>* pFound;
};
void FUN_140fdc670(NiAVObject* apObj, TraverseLambda& arFunctor);
void SaveGameWarning(const char* apFormat, ...);
extern const char DAT_142d58980[];

class Projectile
{
public:
    class ImpactData
    {
    public:
        NiPoint3 kLocation;
        NiPoint3 kNormal;
        bhkCollisionQueryResultHandle hImpactDecalQuery;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hCollidee;
        uint32_t pad24;
        NiPointer<bhkNPCollisionObject> spColObj;
        BGSMaterialType* pMaterialType;
        int eDamageLimb;
        int eCollisionLayer;
        NiPointer<NiNode> spClosestBone;
        int eResultOverride;
        float fDecalSize;
        unsigned int iCollisionShapeKey;
        short sTargetWorldObjectCount;
        short sTargetWorldObjectIndex;
        bool bProcessed;
        bool bSpellCast;
        bool bEffectSpawned;
        bool bBackface;
        void FinishLoadGame(BGSLoadFormBuffer* __formal);
    };
};

// src: PC_PDB_2019 0x140fc8800
void Projectile::ImpactData::FinishLoadGame(BGSLoadFormBuffer* __formal)
{
    if (sTargetWorldObjectCount != 0 && sTargetWorldObjectIndex != -1)
    {
        NiPointer<TESObjectREFR> spcollidee;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hCollidee, spcollidee);
        if (spcollidee)
        {
            short scurrentWorldObjectCount = 0;
            NiPointer<bhkNPCollisionObject> spcolObjFound;
            TraverseLambda kFn = { this, &scurrentWorldObjectCount, &spcolObjFound };
            FUN_140fdc670(spcollidee->GetCurrent3D(), kFn);
            if (sTargetWorldObjectCount != scurrentWorldObjectCount)
            {
            {
                uint32_t uiFormID = spcollidee->formID;
                SaveGameWarning(DAT_142d58980, spcollidee->GetFormEditorID(), uiFormID, sTargetWorldObjectCount, scurrentWorldObjectCount);
            }
            }
            else
            {
                spColObj = spcolObjFound;
            }
        }
    }
}
}   // namespace f4m_140fc8800

// @f4 0x140fc8980
namespace f4m_140fc8980 {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (lRefCount == 0)
            DeleteThis();
        return lRefCount;
    }

    long m_uiRefCount;   // +0x08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiAVObject : public NiRefObject {};
class NiNode : public NiAVObject {};
class TESFile;
struct TESFileContainer { TESFile** files; };

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class NiPoint3
{
public:
    float x, y, z;

    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual NiAVObject* Get3D() const;
};

class Actor : public TESObjectREFR
{
public:
    NiNode* GetClosestBone(NiPoint3& location, const NiPoint3& direction);
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it (0x14000ab60).
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.uiHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(arspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                arspObject = 0;
            }
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

struct bhkCollisionQueryResultHandle
{
    uint64_t uiHandle;  // name is a guess
};

class bhkNPCollisionObject;
class BGSMaterialType;
namespace BGSBodyPartDefs { enum LIMB_ENUM : int; }
enum COL_LAYER : int;

class Projectile
{
public:
    class ImpactData
    {
    public:
        NiPoint3 kLocation;
        NiPoint3 kNormal;
        bhkCollisionQueryResultHandle hImpactDecalQuery;
        BSPointerHandle<TESObjectREFR> hCollidee;
        NiPointer<bhkNPCollisionObject> spColObj;
        BGSMaterialType* pMaterialType;
        BGSBodyPartDefs::LIMB_ENUM eDamageLimb;
        COL_LAYER eCollisionLayer;
        NiPointer<NiNode> spClosestBone;

        void FindClosestBone();
    };
};

// src: PC_PDB_2019 0x140fc8980
void Projectile::ImpactData::FindClosestBone()
{
    NiPointer<TESObjectREFR> spcollidee;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hCollidee, spcollidee);
    if (spcollidee)
    {
        Actor* actor = spcollidee->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spcollidee)) : 0;
        if (actor && actor->TESObjectREFR::Get3D())
            spClosestBone = actor->GetClosestBone(kLocation, -kNormal);
    }
}
}   // namespace f4m_140fc8980

// @f4 0x140fc8aa0
namespace f4m_140fc8aa0 {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    BSPointerHandle& operator=(const BSPointerHandle& ahHandle)
    {
        kHandle = ahHandle.kHandle;
        return *this;
    }

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};

// NiRefObject's reference count with the handle index above its low ten bits: the object is deleted when they reach zero.
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry DAT_1438cd030[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = DAT_1438cd030[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = DAT_1438cd030[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

template <class T_INTERFACE>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> >
{
public:
    T* get() const { return m_pObject; }

    T* m_pObject;
};

class TESBoundObject;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // data.objectReference (offset 0xe0) is not in the shared headers yet.
    TESBoundObject* QBaseObject() const { return *reinterpret_cast<TESBoundObject* const*>(reinterpret_cast<const char*>(this) + 0xe0); }
};

// The reference a handle names, or none.
inline NiPointer<TESObjectREFR> GetReference(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spReference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spReference);
    return spReference;
}

class ProjectileLaunchData
{
public:
    void* unk00;
    void* unk08;
    void* unk10;
    TESBoundObject* pProjectileBase;
    TESObjectREFR* pShooter;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    int eCastingSource;
};

class Projectile : public TESObjectREFR
{
public:
    class FindMatchingProjectileFunctor
    {
    public:
        bool operator()(const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >& aspProjectile,
                        const ProjectileLaunchData& arLaunchData) const;
    };

    // The shooter's handle (offset 0x1a8) and the casting source (offset 0x1d0) are not in the shared headers yet.
    BSPointerHandle<TESObjectREFR> QShooter() const { return *reinterpret_cast<const BSPointerHandle<TESObjectREFR>*>(reinterpret_cast<const char*>(this) + 0x1a8); }
    int QCastingSource() const { return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x1d0); }
};

// src: PC_PDB_2019 0x140fc8aa0
bool Projectile::FindMatchingProjectileFunctor::operator()(
    const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >& aspProjectile,
    const ProjectileLaunchData& arLaunchData) const
{
    bool bMatch = false;
    if (aspProjectile.get())
    {
        NiPointer<TESObjectREFR> spshooter = GetReference(aspProjectile.get()->QShooter());
        bMatch = aspProjectile.get()->QBaseObject() == arLaunchData.pProjectileBase && spshooter == arLaunchData.pShooter &&
                 (arLaunchData.eCastingSource == 4 || aspProjectile.get()->QCastingSource() == arLaunchData.eCastingSource);
    }
    return bMatch;
}
}   // namespace f4m_140fc8aa0

// @f4 0x140fc8fa0
namespace f4m_140fc8fa0 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern void FUN_141b10d00(BSTArrayBase*);
extern bool FUN_141b10f40(BSTArrayBase*, void*, unsigned int, unsigned int, unsigned int);
extern void FUN_140fd1ee0();
class BSClonePools;
extern BSClonePools* FUN_1401c9f70(BSClonePools*);
extern BSClonePools DAT_145ad6fe0;
extern BSClonePools* DAT_1458d4bf0;
extern unsigned DAT_143727830;
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

template<class T>
struct BSTArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    void SetAllocSize(unsigned count) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        FUN_141b10f40(&base, &functor, allocator.capacity, count, sizeof(T));
    }
    BSTArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
};
class Projectile {
public:
    struct WobbleControl;
    class Manager;
};
extern Projectile::Manager* DAT_1458d32f0;
struct ManagerSingleton {
    ManagerSingleton(Projectile::Manager* manager) { DAT_1458d32f0 = manager; }
};
class HandleManager;
template<class T, class Manager> class BSPointerHandleManagerInterface;
template<class Interface> struct BSPointerHandleSmartPointer {
    void* value;
};
struct ProjectileBeginUpdateEvent;
struct ProjectileSpinLock : BSSpinLock {
    ProjectileSpinLock() { owningThread = 0; lockCount = 0; }
};
template<class Event>
struct BSTEventSource {
    ProjectileSpinLock lock;
    BSTArray<void*> sinks, pendingRegisters, pendingUnregisters;
    bool notifying;
    BSTEventSource() : lock(), notifying(false) {}
};
class Projectile::Manager {
    ManagerSingleton singleton;
    typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > Handle;
    BSTArray<Handle> UnlimitedA, LimitedA, PendingA;
    ProjectileSpinLock ProjectileLock;
    BSTArray<WobbleControl> WobbleA;
    BSTEventSource<ProjectileBeginUpdateEvent> ProjectileCreatedSource;
public:
    Manager();
};
// src: PC_PDB_2019 0x140fc8fa0
Projectile::Manager::Manager() : singleton(this), ProjectileLock() {
    MemoryContext context(106);
    if (!DAT_1458d4bf0)
        DAT_1458d4bf0 = FUN_1401c9f70(&DAT_145ad6fe0);
    FUN_140fd1ee0();
    LimitedA.SetAllocSize(DAT_143727830);
}
}   // namespace f4m_140fc8fa0
