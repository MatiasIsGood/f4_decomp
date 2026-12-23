// src/f4staging/f4blk_140e80000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140e833e0
namespace f4m_140e833e0 {
// src: PC_PDB_2019 0x140e833e0
// AIProcess::ProcessDialogueActivate_MiddleHigh

class Actor;
class TESObjectREFR;
class AIProcess;
class TESPackage;
class BGSLocation;
class BGSStoryEventManager;
class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;
class ObjectstoAcquire;
class CachedValues;
class TESBoundObject;
class HandleManager;

// The handle types and the smart pointer the handle manager fills
template <unsigned int BITS_PER_INDEX, unsigned int BITS_PER_HANDLE>
class BSUntypedPointerHandle
{
public:
    unsigned int handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle handle;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : _ptr(nullptr) {}

    T* _ptr;
};

// Without aliasing: the callers of the game keep the resolved pointer in a register across their later calls
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T>& a_handle, NiPointer<T>& a_ptr);
};

// A reference can also be resolved through a handle the caller may change
template <class Manager>
class BSPointerHandleManagerInterface<TESObjectREFR, Manager>
{
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<TESObjectREFR>& a_handle, NiPointer<TESObjectREFR>& a_ptr);
};

// The handle reference count every reference object carries
class BSHandleRefObject
{
public:
    virtual void Destroy();   // slot 0
    virtual void DeleteThis();   // slot 1

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }

    unsigned int m_uiRefCount;   // 0x8
};

class TESObjectREFR : public TESForm
{
public:
    BSHandleRefObject handleRefObject;   // 0x20

    BGSLocation* GetCurrentLocation() const;
};

struct ActorVTable
{
    void* unused000[0xf5];
    bool (*InitiateDialogue)(TESObjectREFR* apThis, Actor* apTarget, void* apFirst, void* apSecond);   // slot 0xf5
    void (*EndDialogue)(TESObjectREFR* apThis);   // slot 0xf6
};

class Actor : public TESObjectREFR {};

struct TESPackageVTable
{
    void* unused000[0x4a];
    bool (*IsActorAtLocation)(TESPackage* apThis, Actor* apActor, bool abIgnoreDistance, float afExtraRadius, bool abInFurniture);   // slot 0x4a
};

class TESPackage
{
public:
    const TESPackageVTable* vtable;   // 0x0
    unsigned char unused008[0x1c];
    unsigned char type;   // 0x24
    unsigned char unused025[0xb7];
    float fEventWaitTimer;   // 0xdc
};

struct ActorPackage { unsigned char unused000[0x30]; };
struct AITimer { unsigned char unused000[8]; };

class AIProcess
{
private:
    bool ProcessDialogueActivate_MiddleHigh(Actor* apActor);

public:
    bool SetTargetForPackage(Actor* apActor);
    void AddToProcedureIndexRunning(Actor* apActor, int aiProcedureIndex);
    void ProcessTravel(Actor* apActor, bool abFirst, bool abSecond, int aiProcedureIndex, bool abLast);

    MiddleLowProcessData* pMiddleLow;   // 0x0
    MiddleHighProcessData* pMiddleHigh;   // 0x8
    HighProcessData* pHigh;   // 0x10
    ActorPackage CurrentPackage;   // 0x18
    float fHourLastProcessed;   // 0x48
    float fTimeAdjustmentsMade;   // 0x4c
    unsigned int iDateLastProcessed;   // 0x50
    CachedValues* pCachedValues;   // 0x58
    int iNumberItemsActivate;   // 0x60
    BSSimpleList<ObjectstoAcquire*> ObjectList;   // 0x68
    BSSimpleList<TESObjectREFR*> GenericLocationsList;   // 0x78
    ObjectstoAcquire* pAcquireObject;   // 0x88
    ObjectstoAcquire* pSavedAcquireObject;   // 0x90
    float fEssentialDownTimer;   // 0x98
    float fDeathTime;   // 0x9c
    float fTrackedDamage;   // 0xa0
    TESBoundObject* pItemBeingUsed;   // 0xa8
    AITimer fCombatDelayTimer;   // 0xb0
    BSPointerHandle<TESObjectREFR> hFollowTarget;   // 0xb8
    BSPointerHandle<TESObjectREFR> hTarget;   // 0xbc
};

// A dialogue between two references at a location
class BGSDialogueEvent
{
public:
    BGSDialogueEvent() {}
    BGSDialogueEvent(BGSLocation* apLocation, TESObjectREFR* apSpeaker, TESObjectREFR* apTarget);

    BGSLocation* pLocation;   // 0x0
    BSPointerHandle<TESObjectREFR> hSpeaker;   // 0x8
    BSPointerHandle<TESObjectREFR> hTarget;   // 0xc
};

class BGSStoryEventManager
{
protected:
    friend class AIProcess;
    unsigned int AddEvent(unsigned int auiIndex, const void* apEvent);
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

extern TESObjectREFR* DAT_145aa4388;   // the player
extern const float DAT_142c4b1f0;   // extra radius
extern float DAT_14371a9b8;   // wait timer
extern unsigned int DAT_14374ab74;   // event index

// Functions of the game that the shared map does not name yet
TESPackage* FUN_140e2a710(AIProcess* apThis);   // AIProcess::GetPackageThatIsRunning
BSPointerHandle<Actor>* FUN_140f52fe0(const TESPackage* apThis, BSPointerHandle<Actor>* apTarget);   // DialoguePackage::GetTargetOfConversation

// Hands the actor's current target to whoever started a conversation with it: a dialogue
// package re-checks its own location, anything else starts or ends the dialogue.
bool AIProcess::ProcessDialogueActivate_MiddleHigh(Actor* apActor)
{
    BGSDialogueEvent actordialogueevent;
    NiPointer<TESObjectREFR> sptarget;
    NiPointer<Actor> pstartedconversation;
    TESPackage* pRunningPackage = FUN_140e2a710(this);

    sptarget._ptr = nullptr;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);

    if (sptarget._ptr == nullptr)
    {
        SetTargetForPackage(apActor);
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
    }

    if (sptarget._ptr != nullptr)
    {
        TESObjectREFR* pTarget = sptarget._ptr;

        if (pRunningPackage != nullptr)
        {
            if (pRunningPackage->type == 28)
            {
                BSPointerHandle<Actor> startedConversationHandle;
                BSPointerHandle<Actor>* pStartedHandle = FUN_140f52fe0(pRunningPackage, &startedConversationHandle);

                pstartedconversation._ptr = nullptr;
                BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(*pStartedHandle, pstartedconversation);
                Actor* pStartedActor = pstartedconversation._ptr;

                if (apActor == pStartedActor)
                {
                    if (!pRunningPackage->vtable->IsActorAtLocation(pRunningPackage, pStartedActor, false, DAT_142c4b1f0, true))
                    {
                        ProcessTravel(apActor, false, false, -1, false);
                    }
                    else
                    {
                        AddToProcedureIndexRunning(apActor, 1);

                        if (pTarget != DAT_145aa4388)
                        {
                            BGSDialogueEvent dialogueEvent(apActor->GetCurrentLocation(), apActor, pTarget);
                            BSTSingletonImplicit<BGSStoryEventManager>::QInstance().AddEvent(DAT_14374ab74, &dialogueEvent);
                            pRunningPackage->fEventWaitTimer = DAT_14371a9b8;
                        }
                    }
                }

                if (pStartedActor != nullptr)
                {
                    pStartedActor->handleRefObject.DecRefHandle();
                    pTarget = sptarget._ptr;
                }
            }
            else if (pTarget == DAT_145aa4388)
            {
                ProcessTravel(apActor, false, false, -1, false);
            }
            else
            {
                Actor* pDialogueTarget = nullptr;
                if (pTarget != nullptr && pTarget->cFormType == 65)
                    pDialogueTarget = static_cast<Actor*>(pTarget);
                (*reinterpret_cast<const ActorVTable* const*>(apActor))->InitiateDialogue(apActor, pDialogueTarget, nullptr, nullptr);
            }
        }
        else
        {
            (*reinterpret_cast<const ActorVTable* const*>(apActor))->EndDialogue(apActor);
        }

        if (pTarget != nullptr)
            pTarget->handleRefObject.DecRefHandle();
    }
    else
    {
        (*reinterpret_cast<const ActorVTable* const*>(apActor))->EndDialogue(apActor);
    }

    return true;
}
}   // namespace f4m_140e833e0

// @f4 0x140e83950
namespace f4m_140e83950 {
enum SIT_SLEEP_STATE
{
    SIT_SLEEP_STATE_NORMAL = 0,
    SIT_SLEEP_STATE_WANT_TO_SIT = 1,
    SIT_SLEEP_STATE_WAITING_FOR_SIT_ANIM = 2,
    SIT_SLEEP_STATE_IS_SITTING = 3,
};

// src: PC_PDB_2019 (the reference part of an actor, up to its ActorState base at 0x128)
class TESObjectREFRPart
{
public:
    virtual ~TESObjectREFRPart();

    char cData[0x120];
};

// src: PC_PDB_2019 (ActorState: DoGetSitSleepState in vtable slot 36)
class ActorState
{
public:
    virtual ~ActorState();
    virtual void unresolved_vfunc_1();   // slot 1 (+0x8)
    virtual void unresolved_vfunc_2();   // slot 2 (+0x10)
    virtual void unresolved_vfunc_3();   // slot 3 (+0x18)
    virtual void unresolved_vfunc_4();   // slot 4 (+0x20)
    virtual void unresolved_vfunc_5();   // slot 5 (+0x28)
    virtual void unresolved_vfunc_6();   // slot 6 (+0x30)
    virtual void unresolved_vfunc_7();   // slot 7 (+0x38)
    virtual void unresolved_vfunc_8();   // slot 8 (+0x40)
    virtual void unresolved_vfunc_9();   // slot 9 (+0x48)
    virtual void unresolved_vfunc_10();   // slot 10 (+0x50)
    virtual void unresolved_vfunc_11();   // slot 11 (+0x58)
    virtual void unresolved_vfunc_12();   // slot 12 (+0x60)
    virtual void unresolved_vfunc_13();   // slot 13 (+0x68)
    virtual void unresolved_vfunc_14();   // slot 14 (+0x70)
    virtual void unresolved_vfunc_15();   // slot 15 (+0x78)
    virtual void unresolved_vfunc_16();   // slot 16 (+0x80)
    virtual void unresolved_vfunc_17();   // slot 17 (+0x88)
    virtual void unresolved_vfunc_18();   // slot 18 (+0x90)
    virtual void unresolved_vfunc_19();   // slot 19 (+0x98)
    virtual void unresolved_vfunc_20();   // slot 20 (+0xa0)
    virtual void unresolved_vfunc_21();   // slot 21 (+0xa8)
    virtual void unresolved_vfunc_22();   // slot 22 (+0xb0)
    virtual void unresolved_vfunc_23();   // slot 23 (+0xb8)
    virtual void unresolved_vfunc_24();   // slot 24 (+0xc0)
    virtual void unresolved_vfunc_25();   // slot 25 (+0xc8)
    virtual void unresolved_vfunc_26();   // slot 26 (+0xd0)
    virtual void unresolved_vfunc_27();   // slot 27 (+0xd8)
    virtual void unresolved_vfunc_28();   // slot 28 (+0xe0)
    virtual void unresolved_vfunc_29();   // slot 29 (+0xe8)
    virtual void unresolved_vfunc_30();   // slot 30 (+0xf0)
    virtual void unresolved_vfunc_31();   // slot 31 (+0xf8)
    virtual void unresolved_vfunc_32();   // slot 32 (+0x100)
    virtual void unresolved_vfunc_33();   // slot 33 (+0x108)
    virtual void unresolved_vfunc_34();   // slot 34 (+0x110)
    virtual void unresolved_vfunc_35();   // slot 35 (+0x118)

    SIT_SLEEP_STATE GetSitSleepState() const { return DoGetSitSleepState(); }

protected:
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;   // slot 36 (+0x120)
};

// src: PC_PDB_2019 (Actor, 1168 bytes: ActorState at 0x128)
class Actor : public TESObjectREFRPart, public ActorState
{
public:
    bool IsInActiveCombat() const;
    bool FUN_140daf800() const;   // Actor::IsPathing
};

// src: PC_PDB_2019 (MiddleHighProcessData: the current idle at 0x3b0; name assumed)
struct MiddleHighProcessData
{
    char cData[0x3b0];
    void* pCurrentIdle;
};

// src: PC_PDB_2019 (AIProcess, 232 bytes)
class AIProcess
{
public:
    bool ShouldPickPackIdle(Actor* apActor);
    bool GetPickNewIdle() const;
    bool FUN_140e2adf0() const;   // AIProcess::GetPackageIdleDone

    void* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// Whether the actor should pick an idle of its package now: not when the package idle is done, while the current
// idle still runs, in combat, or while pathing (unless sitting).
// src: PC_PDB_2019 0x140e83950
bool AIProcess::ShouldPickPackIdle(Actor* apActor)
{
    bool bResult = false;
    if (!FUN_140e2adf0() && pMiddleHigh)
    {
        if ((!pMiddleHigh->pCurrentIdle || GetPickNewIdle()) && !apActor->IsInActiveCombat())
        {
            if (!apActor->FUN_140daf800() || apActor->GetSitSleepState() == SIT_SLEEP_STATE_IS_SITTING)
                bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140e83950

// @f4 0x140e839e0
namespace f4m_140e839e0 {
extern "C" bool FUN_1403f3ae0(void* self);
extern "C" void* FUN_141b97a10(void* self, void* type);
extern "C" void* DAT_145ac79d0;

struct Cls_140e839e0 {
    uint8_t unk00[8];
    uint8_t* unk08;
};

struct Vtbl_140e839e0 {
    uint8_t unk00[0x458];
    void* (*unk458)(void* self, int a);
};

extern "C" void* FUN_140e839e0(Cls_140e839e0* self, void* arg)
{
    uint8_t* rbx = self->unk08;
    if (rbx != nullptr) {
        rbx += 0x2a0;
        if (rbx != nullptr) {
            return rbx;
        }
    }
    if (!FUN_1403f3ae0(arg)) {
        return rbx;
    }
    Vtbl_140e839e0* vtbl = *reinterpret_cast<Vtbl_140e839e0**>(arg);
    void* rax = vtbl->unk458(arg, 0);
    if (rax == nullptr) {
        return rbx;
    }
    void* result = FUN_141b97a10(rax, &DAT_145ac79d0);
    if (result == nullptr) {
        return rbx;
    }
    return reinterpret_cast<uint8_t*>(result) + 0x18;
}
}   // namespace f4m_140e839e0

// @f4 0x140e83f60
namespace f4m_140e83f60 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140e83f60(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140e83f60

// @f4 0x140e83f90
namespace f4m_140e83f90 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140e83f90(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140e83f90
