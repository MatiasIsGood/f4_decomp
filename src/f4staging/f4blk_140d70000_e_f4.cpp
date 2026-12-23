// src/f4staging/f4blk_140d70000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140d7e0e0
namespace f4m_140d7e0e0 {
class Actor;
class ActorState;
class BGSScene;
class TESTopic;
class TESObjectREFR;
class TESTopicInfo;

class TESForm {
public:
    void SetHasSpokenFlag(bool spoken);
};

class TESFurniture : public TESForm {
public:
    bool QMustExitToTalk();
};

class BSHandleRefObject {
    struct VirtualTable {
        void (*Destroy)(BSHandleRefObject*);
        void (*DeleteThis)(BSHandleRefObject*);
    };

    const VirtualTable* vtable;
    long refCount;

public:
    unsigned GetRefCount() const { return refCount & 0x3ff; }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            vtable->DeleteThis(this);
    }
};

enum SIT_SLEEP_STATE { kNormal };

class ActorState {
    struct VirtualTable {
        void (*beforeSitSleepState[0x24])();
        SIT_SLEEP_STATE (*DoGetSitSleepState)(const ActorState*);
    };

    const VirtualTable* vtable;
    uint32_t previousState;
    uint32_t stateFlags;

public:
    bool IsInFurniture() const
    {
        const unsigned state = (stateFlags >> 18) & 3;
        return state == 1 || state == 3;
    }
    SIT_SLEEP_STATE GetSitSleepState() const { return vtable->DoGetSitSleepState(this); }
};

class TESObjectREFR : public TESForm {
protected:
    struct VirtualTable {
        void (*beforeCanTalk[0x4e])();
        bool (*CanTalk)(TESObjectREFR*);
        void (*beforeGetCurrentScene[0xd])();
        BGSScene* (*GetCurrentScene)(TESObjectREFR*);
        void (*beforeStopCurrentDialogue[4])();
        void (*StopCurrentDialogue)(TESObjectREFR*, bool);
        void (*beforeInitiateGetUpPackage[0x97])();
        void (*InitiateGetUpPackage)(Actor*);
    };

    const VirtualTable* vtable;
    uint8_t formData[0x18];

public:
    BSHandleRefObject handleRef;

private:
    uint8_t referenceData[0xb0];

public:
    TESForm* baseObject;

private:
    uint8_t referenceTail[0x40];

public:
    TESTopicInfo* GetTopicInfoForPlayerGreeting();
    bool CanTalk() { return vtable->CanTalk(this); }
    BGSScene* GetCurrentScene() { return vtable->GetCurrentScene(this); }
    void StopCurrentDialogue(bool force) { vtable->StopCurrentDialogue(this, force); }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
    Handle handle;

public:
    BSPointerHandle() : handle() {}
    const uint32_t* GetNativeHandle() const { return &handle.value; }
};

class HandleManager;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* object);
};

extern const BSPointerHandle<Actor> DAT_1438cce04;

class ViewCasterBase {
public:
    BSPointerHandle<TESObjectREFR> QActivatePickRef() const;
};

struct SmartPtr_14000ac90 {
    TESObjectREFR* pointer;

    SmartPtr_14000ac90() : pointer(nullptr) {}
};

bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& reference);

class ResolvedReference {
public:
    TESObjectREFR* const pointer;

    explicit ResolvedReference(const uint32_t* handle) : pointer(Resolve(handle)) {}
    ~ResolvedReference()
    {
        if (pointer)
            pointer->handleRef.DecRefCount();
    }

private:
    ResolvedReference(const ResolvedReference&);
    ResolvedReference& operator=(const ResolvedReference&);

    static TESObjectREFR* Resolve(const uint32_t* handle)
    {
        SmartPtr_14000ac90 resolved;
        ResolveHandle_14000ac90(handle, resolved);
        return resolved.pointer;
    }
};
uint32_t* AIProcess_GetCurrentFurnitureHandle(void* process, uint32_t* handle);
void SetFlagAndCopyValue_140e48680(void* process, unsigned char fromProximity, void* topicInfo);
bool HasOptionalByteAt10Offset570(const unsigned char* const* process);

class AIProcess {
public:
    bool QPlayerActivationQueued() const;
    void SetPlayerActivated(bool activated);
    void SetDialogHeadTrackTarget(Actor* actor, TESObjectREFR* target);
    bool ProcessGreet(Actor* speaker, TESTopic* topic, TESTopicInfo* info, bool force, bool replay,
                      bool useDialogueMenu, bool interrupt);
    void SetExclusiveTimer(float seconds);
    void CreateFollownoEscort(Actor* actor, bool follow, bool escort);
};

TESTopicInfo* FUN_140e3ceb0(AIProcess* process);
void FUN_140e3ced0(AIProcess* process, TESTopicInfo* info);
void FUN_140e3ce90(AIProcess* process, float seconds);
bool FUN_1402c21f0(const BGSScene* scene);

enum ACTOR_ACTION_TYPE { kGreeting = 2 };

class BGSScene {
    uint8_t sceneData[0x28];
    uint32_t sceneFlags;
    uint8_t actionData[0x84];
    const BGSScene* inheritedScene;
    uint32_t : 5;
    uint32_t interruptOnGreeting : 1;

public:
    bool AllowsGreeting() const { return static_cast<uint8_t>(sceneFlags >> 2) & 1; }
    bool InterruptsOnGreeting() const
    {
        if (inheritedScene)
            return FUN_1402c21f0(inheritedScene);
        return interruptOnGreeting;
    }

    void EvaluateOutsideActorAction(const TESObjectREFR* actor, ACTOR_ACTION_TYPE action, bool force);
};

class TESTopicInfo {
    uint8_t formData[0x20];

public:
    TESTopic* topic;

private:
    uint8_t responseData[0x1c];
    uint16_t responseFlags;

public:
    bool IgnoresSceneRestriction() const
    {
        return static_cast<uint8_t>(responseFlags >> 7) & 1;
    }

    bool AllowsMovement() const
    {
        return static_cast<bool>((responseFlags >> 10) & 1);
    }

    BGSScene* GetScene() const;
};

class Actor : public TESObjectREFR {
    ActorState actorState;
    uint8_t actorData[0x1c8];
    AIProcess* currentProcess;
    uint8_t dialogueData[0x74];
    BSPointerHandle<Actor> dialoguePartner;
    uint8_t movementData[0xc0];
    uint32_t greetingPlayer : 1;

    void InitiateGetUpPackage() { vtable->InitiateGetUpPackage(this); }

public:
    bool IsOnMount() const;
    bool CanMove() const;
    bool GetMoving() const;
    void StopMoving(float speedMultiplier);
    bool StartGreetingPlayer(TESTopicInfo* topicInfo, bool playerActivated);
};

extern Actor* DAT_145aa4388;
extern ViewCasterBase* DAT_1458e2b30;
extern bool DAT_1437926e8;

class ScopedMemoryContext {
    uint32_t savedContext;

public:
    explicit ScopedMemoryContext(uint32_t context) : savedContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = savedContext; }
};

inline BSPointerHandle<Actor> GetActorHandle(Actor* actor)
{
    if (actor && actor->handleRef.GetRefCount() == 0)
        return DAT_1438cce04;
    return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(actor);
}

// src: pack symbol
bool Actor::StartGreetingPlayer(TESTopicInfo* topicInfo, bool playerActivated)
{
    ScopedMemoryContext context(0x72);
    bool handled = false;
    if (currentProcess) {
        uint32_t furnitureHandle;
        const ResolvedReference furniture(AIProcess_GetCurrentFurnitureHandle(currentProcess, &furnitureHandle));

        if (furniture.pointer && static_cast<TESFurniture*>(furniture.pointer->baseObject)->QMustExitToTalk() &&
            ((!IsOnMount() && !actorState.IsInFurniture() && actorState.GetSitSleepState() != kNormal) ||
             actorState.IsInFurniture())) {
            if (!actorState.IsInFurniture())
                InitiateGetUpPackage();
            if (!currentProcess->QPlayerActivationQueued())
                SetFlagAndCopyValue_140e48680(currentProcess, !playerActivated, topicInfo);
        } else {
            if (CanTalk() && (playerActivated || !greetingPlayer))
                StopCurrentDialogue(false);
            handled = true;
            if (greetingPlayer)
                topicInfo = FUN_140e3ceb0(currentProcess);
            if (!topicInfo) {
                currentProcess->SetPlayerActivated(playerActivated);
                topicInfo = GetTopicInfoForPlayerGreeting();
                currentProcess->SetPlayerActivated(false);
            }
            if (topicInfo && (playerActivated || !GetCurrentScene() || GetCurrentScene()->AllowsGreeting() ||
                              topicInfo->IgnoresSceneRestriction())) {
                FUN_140e3ced0(currentProcess, topicInfo);
                currentProcess->SetDialogHeadTrackTarget(this, DAT_145aa4388);
                DAT_145aa4388->dialoguePartner = GetActorHandle(this);
                dialoguePartner = GetActorHandle(DAT_145aa4388);

                bool proximityGreeting = !topicInfo->IgnoresSceneRestriction();
                bool useDialogueMenu = DAT_1437926e8;
                if (proximityGreeting)
                    proximityGreeting = !playerActivated;
                BGSScene* activeScene = GetCurrentScene();
                if (activeScene && topicInfo->GetScene() && topicInfo->GetScene()->InterruptsOnGreeting())
                    activeScene->EvaluateOutsideActorAction(this, kGreeting, false);

                if (proximityGreeting) {
                    const ResolvedReference pickedReference(DAT_1458e2b30->QActivatePickRef().GetNativeHandle());
                    if (pickedReference.pointer != this && DAT_145aa4388->GetCurrentScene())
                        DAT_145aa4388->GetCurrentScene();
                }

                currentProcess->ProcessGreet(this, topicInfo->topic, topicInfo, false, false, useDialogueMenu, false);
                greetingPlayer = true;
                if (HasOptionalByteAt10Offset570(reinterpret_cast<const unsigned char* const*>(currentProcess))) {
                    if (!topicInfo->GetScene())
                        SetHasSpokenFlag(true);
                    currentProcess->SetExclusiveTimer(2.0f);
                    FUN_140e3ce90(currentProcess, 20.0f);
                    if (actorState.GetSitSleepState() == kNormal && CanMove()) {
                        if (!topicInfo->AllowsMovement())
                            StopMoving(1.0f);
                        else if (GetMoving())
                            goto finished;
                        currentProcess->CreateFollownoEscort(this, true, false);
                    }
                }
            }
        }
    finished:;
    }
    return handled;
}
}   // namespace f4m_140d7e0e0

// @f4 0x140d7e890
namespace f4m_140d7e890 {
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

class TESObjectREFR;
class BGSAction;
class Actor;

// src: PC_PDB_2019 (ActionInput)
class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
        kPriority_Queued = 0,
        kPriority_Try = 1,
        kPriority_Force = 2
    };

    struct Data
    {
        Data(float afValue) : fValue(afValue) {}
        float fValue;
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, Data akData);

public:
    void* pSource;
    void* pTarget;
    BGSAction* pAction;
    unsigned int uiPriority;
    float fValue;
};

// The animation request fields of an action.  src: PC_PDB_2019 (BGSActionData)
struct BGSActionDataFields
{
    BGSActionDataFields() : uiAnimationFlags(0), uiResult(0), uiFlags(0)
    {
        pProcess[0] = 0;
        pProcess[1] = 0;
    }

    BSFixedString strAnimEvent;
    BSFixedString strTargetAnimEvent;
    unsigned int uiAnimationFlags;
    void* pProcess[2];
    unsigned int uiResult;
    unsigned int uiPad54;
    unsigned int uiFlags;
};

// src: PC_PDB_2019 (BGSActionData)
class BGSActionData : public ActionInput, public BGSActionDataFields
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, Data akData = Data(0.0f))
        : ActionInput(aePriority, apSource, apAction, apTarget, akData)
    {
    }
    virtual ~BGSActionData() {}
};

// src: PC_PDB_2019 (TESActionData)
class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, Data akData = Data(0.0f))
        : BGSActionData(aePriority, apSource, apAction, apTarget, akData)
    {
    }
    virtual ~TESActionData() {}
    virtual bool DoIt();
};


class NiAVObject;
class HitData;
class AIProcess;

// src: PC_PDB_2019 (STAGGER_MAGNITUDE)
enum STAGGER_MAGNITUDE
{
    STAGGER_NONE = 0
};

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0A0();
    virtual void Unk0A8();
    virtual void Unk0B0();
    virtual void Unk0B8();
    virtual void Unk0C0();
    virtual void Unk0C8();
    virtual void Unk0D0();
    virtual void Unk0D8();
    virtual void Unk0E0();
    virtual void Unk0E8();
    virtual void Unk0F0();
    virtual void Unk0F8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1A0();
    virtual void Unk1A8();
    virtual void Unk1B0();
    virtual void Unk1B8();
    virtual void Unk1C0();
    virtual void Unk1C8();
    virtual void Unk1D0();
    virtual void Unk1D8();
    virtual void Unk1E0();
    virtual void Unk1E8();
    virtual void Unk1F0();
    virtual void Unk1F8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2A0();
    virtual void Unk2A8();
    virtual void Unk2B0();
    virtual void Unk2B8();
    virtual void Unk2C0();
    virtual void Unk2C8();
    virtual void Unk2D0();
    virtual void Unk2D8();
    virtual void Unk2E0();
    virtual void Unk2E8();
    virtual void Unk2F0();
    virtual void Unk2F8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual void Unk348();
    virtual void Unk350();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void Unk390();
    virtual void Unk398();
    virtual void Unk3A0();
    virtual void Unk3A8();
    virtual void Unk3B0();
    virtual void Unk3B8();
    virtual void Unk3C0();
    virtual void Unk3C8();
    virtual void Unk3D0();
    virtual void Unk3D8();
    virtual void Unk3E0();
    virtual void Unk3E8();
    virtual void Unk3F0();
    virtual void Unk3F8();
    virtual void Unk400();
    virtual void Unk408();
    virtual void Unk410();
    virtual void Unk418();
    virtual void Unk420();
    virtual void Unk428();
    virtual void Unk430();
    virtual void Unk438();
    virtual void Unk440();
    virtual void Unk448();
    virtual void Unk450();
    virtual void Unk458();
    virtual NiAVObject* Get3D() const;

    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// The handle object and event sinks between the form and the animation graph holder.
class TESObjectREFRBases
{
public:
    virtual ~TESObjectREFRBases();

    char pad028[0x20];
};

// src: PC_PDB_2019 (IAnimationGraphManagerHolder)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual bool GetGraphVariableImpl(const BSFixedString& arName, bool& arValue) const;

    bool HasAnimationGraphManager() const;
};

template <int I, int J> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle
{
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm, public TESObjectREFRBases, public IAnimationGraphManagerHolder
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

// src: PC_PDB_2019 (WEAPON_STATE)
enum WEAPON_STATE
{
    WEAPON_STATE_SHEATHED,
    WEAPON_STATE_WANT_TO_DRAW,
    WEAPON_STATE_DRAWING,
    WEAPON_STATE_DRAWN
};

// src: PC_PDB_2019 (ActorState)
struct ActorState
{
    void* pVTable;
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;

    WEAPON_STATE GetWeaponState() const { return static_cast<WEAPON_STATE>(nWeaponState); }
};

// src: PC_PDB_2019 (ArchetypePendingChangeType)
enum ArchetypePendingChangeType : unsigned char
{
    ARCHETYPE_CHANGE_NONE,
    ARCHETYPE_CHANGE_ARCHETYPE,
    ARCHETYPE_CHANGE_FLAVOR
};

class Actor;

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    bool RequestLoadAnimationsForDefaultChange(Actor& arActor);
    bool IsDefaultSubgraphFinishedLoading(const Actor& arActor) const;
    void ClearUnusedDefaultAnimationSet(const Actor& arActor);
    ArchetypePendingChangeType GetArchetypeChangeType() const;
    void SetArchetypeChangeType(const ArchetypePendingChangeType& areType);
};

// src: PC_PDB_2019 (BGSSynchronizedAnimationManager)
class BGSSynchronizedAnimationManager
{
public:
    static BGSSynchronizedAnimationManager* GetSingleton();
    bool IsReferenceInSynchronizedScene(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) const;
};

extern BGSSynchronizedAnimationManager* DAT_1459d7608;

inline BGSSynchronizedAnimationManager* BGSSynchronizedAnimationManager::GetSingleton()
{
    return DAT_1459d7608;
}
// ManualGraphChange.
extern BSFixedString DAT_145ac6798;

// AnimationSystemUtils::GetDefaultObjectForAction (archetype change).
BGSAction* FUN_140802cd0();
// AnimationSystemUtils::GetDefaultObjectForActionChangeAnimFlavor.
BGSAction* FUN_140802cb0();
// AnimationSystemUtils::GetDefaultObjectForActionInstantInitializeToBaseState.
BGSAction* FUN_140802c30();

namespace BGSAnimationSystemUtils
{
bool RunActionOnActor(Actor& arActor, TESActionData& arAction, bool abForce);
} // namespace BGSAnimationSystemUtils

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    void HandleDefaultAnimationsSwitch();
    bool ShouldBeRagdolled() const;
    char pad050[0xd8];
    ActorState kActorState;
    char pad138[0x1c8];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140d7e890
void Actor::HandleDefaultAnimationsSwitch()
{
    if (pCurrentProcess && HasAnimationGraphManager() && pCurrentProcess->RequestLoadAnimationsForDefaultChange(*this) && pCurrentProcess &&
        pCurrentProcess->IsDefaultSubgraphFinishedLoading(*this))
    {
        pCurrentProcess->ClearUnusedDefaultAnimationSet(*this);
        bool bManualChange = false;
        if (kActorState.GetWeaponState() < WEAPON_STATE_DRAWN && !kActorState.nInteractingState && !ShouldBeRagdolled() &&
            !BGSSynchronizedAnimationManager::GetSingleton()->IsReferenceInSynchronizedScene(GetHandle()) && !(GetGraphVariableImpl(DAT_145ac6798, bManualChange) && bManualChange))
        {
            ArchetypePendingChangeType eChangeType = pCurrentProcess->GetArchetypeChangeType();
            if (eChangeType != ARCHETYPE_CHANGE_NONE)
            {
                BGSAction* pAction = eChangeType == ARCHETYPE_CHANGE_ARCHETYPE ? FUN_140802cd0() : FUN_140802cb0();
                bool bFailed;
                {
                    TESActionData kAction(ActionInput::kPriority_Force, this, pAction, 0);
                    bFailed = !BGSAnimationSystemUtils::RunActionOnActor(*this, kAction, true);
                }
                if (bFailed)
                {
                    TESActionData kAction(ActionInput::kPriority_Force, this, FUN_140802c30(), 0);
                    kAction.DoIt();
                }
            }
        }
        pCurrentProcess->SetArchetypeChangeType(ARCHETYPE_CHANGE_NONE);
    }
}
}   // namespace f4m_140d7e890

// @f4 0x140d7eb20
namespace f4m_140d7eb20 {
struct BSReadWriteLock {
    uint32_t threadID;
    uint32_t lockCount;
};

extern void FUN_141b10930(BSReadWriteLock* lock);
extern void FUN_141b10bf0(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        FUN_141b10930(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            FUN_141b10bf0(m_lock);
        }
    }
};

struct Inner100 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct ObjD7eb20 {
    uint8_t unk00[0x48];
    uint8_t sub48[0xb8];
    Inner100* inner100;
    uint8_t unk108[0x2c];
    uint32_t flags134;
    uint8_t unk138[0x1c8];
    void* ptr300;
};

extern bool FUN_14081cdb0(void* sub48);
extern bool FUN_140e38f20(void* p300);
extern bool FUN_140e38ff0(void* p300);
extern bool FUN_140ca6ce0(ObjD7eb20* self);
extern void FUN_140e7a7d0(void* p300, ObjD7eb20* self, uint8_t a, uint32_t b);
extern bool FUN_140e38dc0(void* p300, ObjD7eb20* self);
extern void FUN_140dc4c10(ObjD7eb20* self, uint8_t flag);
extern void* FUN_140080680(void* sub, uint8_t key);
extern void FUN_1400c8a50(void* e, ObjD7eb20* self);

// src: PC_PDB_2019 0x140d7eb20
void fn_140d7eb20(ObjD7eb20* self, uint8_t flag) {
    if (!self->ptr300 || !FUN_14081cdb0(self->sub48)) {
        return;
    }
    if (flag && !FUN_140e38f20(self->ptr300) && !FUN_140e38ff0(self->ptr300) &&
        !FUN_140ca6ce0(self) && (self->flags134 & 0xe) != 0xa) {
        FUN_140e7a7d0(self->ptr300, self, 1, 2);
    }
    bool b = FUN_140e38dc0(self->ptr300, self);
    FUN_140dc4c10(self, !b);
    Inner100* inner = self->inner100;
    void* e;
    {
        ScopedReadLock guard(&inner->lock20);
        e = FUN_140080680(inner->sub8, 0xce);
    }
    if (e) {
        FUN_1400c8a50(e, self);
    }
}
}   // namespace f4m_140d7eb20
