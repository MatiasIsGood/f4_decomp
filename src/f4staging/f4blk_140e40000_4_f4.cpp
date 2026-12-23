// src/f4staging/f4blk_140e40000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140e44930
namespace f4m_140e44930 {
// src: RTTI (BSHandleRefObject: NiRefObject whose low 10 count bits are the reference count)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long refCount;  // 08
};

// src: PC_PDB_2019 (TESObjectREFR; only the parts used here)
class TESObjectREFR
{
public:
    void* vtable;                  // 00
    char pad08[0x1a - 0x08];
    uint8_t formType;              // 1a
    char pad1b[0x20 - 0x1b];
    BSHandleRefObject handleRef;   // 20
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    bool CanAttackActor(Actor* apTarget) throw();
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>: 21 index bits, 5 age bits)
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    uint32_t iHandle;
};

// src: PC_PDB_2019 (BSPointerHandle<T>)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& rhs) throw() : handle(rhs.handle) {}

    Handle handle;
};

// src: Gamebryo NiPointer<T> (for references released through the handle ref count)
template <class T>
class NiPointer
{
public:
    // Takes over a reference the caller already holds.
    struct Adopt {};
    NiPointer(T* apObject, Adopt) throw() : ptr(apObject) {}
    ~NiPointer() throw()
    {
        if (ptr)
            ptr->handleRef.DecRefCount();
    }

    T* ptr;
};

// The shared map's name for NiPointer<TESObjectREFR> as filled by the handle lookup (a reference the caller then owns).
struct SmartPtr_14000ac90
{
    SmartPtr_14000ac90() throw() : pObject(0) {}
    TESObjectREFR* pObject;
};

// src: shared symbol map (BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer)
bool ResolveHandle_14000ac90(const unsigned int* phHandle, SmartPtr_14000ac90& arspObject) throw();

// The reference a handle points to, or none.
__forceinline NiPointer<TESObjectREFR> ResolveReference(unsigned int hHandle) throw()
{
    SmartPtr_14000ac90 spObject;
    ResolveHandle_14000ac90(&hHandle, spObject);
    return NiPointer<TESObjectREFR>(spObject.pObject, NiPointer<TESObjectREFR>::Adopt());
}

// src: PC_PDB_2019 (TESPackage; only the procedure type)
class TESPackage
{
public:
    enum PROCEDURE_TYPE
    {
        kGuard = 0x27
    };

    char pad00[0xc0];
    int32_t eProcedureType;        // c0
};

// src: PC_PDB_2019 (ActorPackage; only the parts used here)
struct ActorPackage
{
    uint64_t PackageLock;                          // 00
    TESPackage* pPackage;                          // 08
    char pad10[0x18 - 0x10];
    BSPointerHandle<TESObjectREFR> hTarget;        // 18
};

// src: PC_PDB_2019 (MiddleHighProcessData; only the run-once package)
struct MiddleHighProcessData
{
    char pad00[0x60];
    ActorPackage RunOncePackage;                   // 60
};

struct MiddleLowProcessData;
struct HighProcessData;

// src: PC_PDB_2019 (AIProcess; only the parts used here)
class AIProcess
{
public:
    bool EnterCombat(Actor* apActor, Actor* apTarget, Actor* apSecondTarget) throw();
    void NotifyGuardAboutActivation(Actor* apActor, TESObjectREFR* apActionRef, TESObjectREFR* apActivated,
                                    bool abOldStyleGuardPackage);

    MiddleLowProcessData* pMiddleLow;              // 00
    MiddleHighProcessData* pMiddleHigh;            // 08
    HighProcessData* pHigh;                        // 10
    ActorPackage CurrentPackage;                   // 18
};

// src: PC_PDB_2019 0x140e44930 (Game/AI/AIProcess_High.cpp)
// A guard whose guard package watches the activated reference turns on whoever activated it.
void AIProcess::NotifyGuardAboutActivation(Actor* apActor, TESObjectREFR* apActionRef, TESObjectREFR* apActivated,
                                           bool abOldStyleGuardPackage)
{
    if (pHigh && apActionRef)
    {
        Actor* pActionActor = apActionRef->formType == 0x41 ? static_cast<Actor*>(apActionRef) : 0;
        if (pActionActor && apActor != apActivated)
        {
            if (abOldStyleGuardPackage)
            {
                ActorPackage* apPackages[2] = { &pMiddleHigh->RunOncePackage, &CurrentPackage };
                for (__int64 i = 0; i < 2; ++i)
                {
                    TESPackage* pPackage = apPackages[i]->pPackage;
                    NiPointer<TESObjectREFR> spTarget(ResolveReference(apPackages[i]->hTarget.handle.iHandle));
                    if (pPackage && pPackage->eProcedureType == TESPackage::kGuard && spTarget.ptr == apActivated &&
                        apActor->CanAttackActor(pActionActor))
                    {
                        EnterCombat(apActor, pActionActor, 0);
                        return;
                    }
                }
            }
            else if (apActor->CanAttackActor(pActionActor))
            {
                EnterCombat(apActor, pActionActor, 0);
            }
        }
    }
}
}   // namespace f4m_140e44930
