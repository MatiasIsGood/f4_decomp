// src/f4staging/f4blk_140e30000_0_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140e30650
namespace f4m_140e30650 {
class HandleManager;
class ObjectstoAcquire;
class TESBoundObject;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};


// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; 4a virtual functions, none of them used here, each carries its
// slot number)
class TESForm
{
public:
    virtual ~TESForm();                     // 00
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49();

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; its further members are not used here)
// src: modding-community layout (its own virtual functions fill slots 4a and up of the primary virtual table;
// only IsDead in slot c0 is used here, the others carry their slot numbers)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c(); virtual void Virtual4d();
    virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50(); virtual void Virtual51();
    virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54(); virtual void Virtual55();
    virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58(); virtual void Virtual59();
    virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c(); virtual void Virtual5d();
    virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60(); virtual void Virtual61();
    virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64(); virtual void Virtual65();
    virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68(); virtual void Virtual69();
    virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c(); virtual void Virtual6d();
    virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70(); virtual void Virtual71();
    virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74(); virtual void Virtual75();
    virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78(); virtual void Virtual79();
    virtual void Virtual7a(); virtual void Virtual7b(); virtual void Virtual7c(); virtual void Virtual7d();
    virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80(); virtual void Virtual81();
    virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84(); virtual void Virtual85();
    virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88(); virtual void Virtual89();
    virtual void Virtual8a(); virtual void Virtual8b(); virtual void Virtual8c(); virtual void Virtual8d();
    virtual void Virtual8e(); virtual void Virtual8f(); virtual void Virtual90(); virtual void Virtual91();
    virtual void Virtual92(); virtual void Virtual93(); virtual void Virtual94(); virtual void Virtual95();
    virtual void Virtual96(); virtual void Virtual97(); virtual void Virtual98(); virtual void Virtual99();
    virtual void Virtual9a(); virtual void Virtual9b(); virtual void Virtual9c(); virtual void Virtual9d();
    virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0(); virtual void Virtuala1();
    virtual void Virtuala2(); virtual void Virtuala3(); virtual void Virtuala4(); virtual void Virtuala5();
    virtual void Virtuala6(); virtual void Virtuala7(); virtual void Virtuala8(); virtual void Virtuala9();
    virtual void Virtualaa(); virtual void Virtualab(); virtual void Virtualac(); virtual void Virtualad();
    virtual void Virtualae(); virtual void Virtualaf(); virtual void Virtualb0(); virtual void Virtualb1();
    virtual void Virtualb2(); virtual void Virtualb3(); virtual void Virtualb4(); virtual void Virtualb5();
    virtual void Virtualb6(); virtual void Virtualb7(); virtual void Virtualb8(); virtual void Virtualb9();
    virtual void Virtualba(); virtual void Virtualbb(); virtual void Virtualbc(); virtual void Virtualbd();
    virtual void Virtualbe(); virtual void Virtualbf();
    // src: PC_PDB_2019 0x14040f520 (slot c0)
    virtual bool IsDead(bool abNotEssential) const;

    // src: PC_PDB_2019 0x14040f6f0
    float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abIgnoreBounds, bool abIgnorePortals,
        bool abUseEditorLocation) const;
};

// src: RTTI (Actor: its TESObjectREFR base is at 0; its own members are not used here)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (TESPackage: TESForm at 0, its own virtual functions from slot 4a; its members are not used here)
class TESPackage : public TESForm
{
public:
    // src: PC_PDB_2019 0x14071b6f0 (slot 4a)
    virtual bool IsActorAtLocation(Actor* apActor, bool abIgnoreDistance, float afExtraRadius, bool abInfiniteRadius);
    // src: modding-community layout (slots 4b and 4c, not used here)
    virtual void Virtual4b(); virtual void Virtual4c();
    // src: PC_PDB_2019 0x14071c330 (slot 4d)
    virtual bool IsTargetAtLocation(Actor* apActor, int aiTarget);

    // src: PC_PDB_2019 0x140717de0
    void SetNeverRun(TESObjectREFR* apRef, bool abNeverRun);
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: reasoned name (owns the reference a handle lookup returned and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    // Looks the object up by handle; a stale handle is cleared. The pointer comes back holding one reference.
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (ActorPackage; 0x30 bytes)
// src: reasoned name (the members after the lock and the package; only the package is used here)
class ActorPackage
{
public:
    BSSpinLock PackageLock;         // 00
    TESPackage* pPackage;           // 08
    void* pData;                    // 10  ActorPackageData*
    TESObjectREFR* pTarget;         // 18
    float fPackageStartTime;        // 20
    float fLastUpdate3DTime;        // 24
    float fLastUpdateTime;          // 28
    uint32_t uiFlags;               // 2c
};

// src: PC_PDB_2019 (AITimer; 8 bytes)
// src: reasoned name (the members: the time the timer was started and the time it runs out)
class AITimer
{
public:
    float fStartTime;               // 00
    float fTargetTime;              // 04
};

class AIProcess;

// src: PC_PDB_2019 0x140e72bb0 (AIProcess::GetRunOncePackage)
TESPackage* FUN_140e72bb0(AIProcess* apProcess, Actor* apActor);

// src: PC_PDB_2019 (AIProcess; 0xe8 bytes, the members up to the target handle)
class AIProcess
{
public:
    // src: PC_PDB_2019 0x140e2a800
    void AddToProcedureIndexRunning(Actor* apActor, int aiIndex);

    void* pMiddleLow;                                   // 00  MiddleLowProcessData*
    void* pMiddleHigh;                                  // 08  MiddleHighProcessData*
    void* pHigh;                                        // 10  HighProcessData*
    ActorPackage CurrentPackage;                        // 18
    float fHourLastProcessed;                           // 48
    float fTimeAdjustmentsMade;                         // 4c
    unsigned int iDateLastProcessed;                    // 50
    void* pCachedValues;                                // 58  CachedValues*
    int iNumberItemsActivate;                           // 60
    BSSimpleList<ObjectstoAcquire*> ObjectList;         // 68
    BSSimpleList<TESObjectREFR*> GenericLocationsList;  // 78
    ObjectstoAcquire* pAcquireObject;                   // 88
    ObjectstoAcquire* pSavedAcquireObject;              // 90
    float fEssentialDownTimer;                          // 98
    float fDeathTime;                                   // 9c
    float fTrackedDamage;                               // a0
    TESBoundObject* pItemBeingUsed;                     // a8
    AITimer fCombatDelayTimer;                          // b0
    BSPointerHandle<TESObjectREFR> hFollowTarget;       // b8
    BSPointerHandle<TESObjectREFR> hTarget;             // bc

private:
    void ProcessAmbushWait_Low(Actor* apActor);
};

// src: reasoned name (the extra radius handed to IsActorAtLocation)
extern const float DAT_142c4b1f0;
// src: reasoned name (the squared distance to the target that is not acted on)
extern const float DAT_142c48d68;

// src: PC_PDB_2019 0x140e30650
// Low-process update of an actor waiting in ambush: gives up on a target that is gone, disabled, deleted or dead,
// and otherwise picks the procedure to run from where the actor and the target are.
void AIProcess::ProcessAmbushWait_Low(Actor* apActor)
{
    // The run-once package, if the actor has one, else the current package.
    TESPackage* pPackage = FUN_140e72bb0(this, apActor);
    if (!pPackage)
        pPackage = CurrentPackage.pPackage;

    // Look the target up by its handle.
    BSScopedHandleRef<TESObjectREFR> sptarget(LookupRefByHandle(hTarget));
    if (!sptarget || ((uint8_t)(sptarget->formFlags >> 11) & 1)) {
        // No target, or a disabled one.
        AddToProcedureIndexRunning(apActor, 2);
    } else if ((uint8_t)(sptarget->formFlags >> 5) & 1) {
        // A deleted target: the package never runs for it again.
        pPackage->SetNeverRun(sptarget, true);
        AddToProcedureIndexRunning(apActor, 2);
    } else {
        // Q14: the procedure index is chosen in a local and added in one place; the plain form, a call to
        // AddToProcedureIndexRunning in each branch, swaps the registers that hold the actor and the package.
        int iIndex = 0;
        if (sptarget->IsDead(true) && !pAcquireObject) {
            // A dead target and nothing to pick up: the package never runs for it again.
            pPackage->SetNeverRun(sptarget, true);
        } else if (!pPackage->IsActorAtLocation(apActor, false, DAT_142c4b1f0, false)) {
            // The actor is not at the package location.
            iIndex = -1;
        } else if (apActor->GetDistanceSqFromReference(sptarget, false, false, true) != DAT_142c48d68
            && pPackage->IsTargetAtLocation(apActor, 0)) {
            // At the location, with the target at a usable distance and at its location.
            iIndex = 1;
        }
        if (iIndex)
            AddToProcedureIndexRunning(apActor, iIndex);
    }
}
}   // namespace f4m_140e30650
