// src/f4staging/f4blk_140eb0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <float.h>
#include <intrin.h>

// @f4 0x140ebd5d0
#pragma push_macro("RESERVED_128")
#pragma push_macro("RESERVED_16")
#pragma push_macro("RESERVED_2")
#pragma push_macro("RESERVED_32")
#pragma push_macro("RESERVED_4")
#pragma push_macro("RESERVED_64")
#pragma push_macro("RESERVED_8")
#pragma push_macro("RESERVED_SLOT")
namespace f4m_140ebd5d0 {
class Actor;
class TESObjectREFR;
class TESObjectCELL;
class BGSKeyword;
class AIProcess;
class BSFixedString;

// Virtual slots outside the parts of the interfaces used here.
#define RESERVED_SLOT(prefix, n) virtual void prefix##n();
#define RESERVED_2(p, n) RESERVED_SLOT(p, n##0) RESERVED_SLOT(p, n##1)
#define RESERVED_4(p, n) RESERVED_2(p, n##0) RESERVED_2(p, n##1)
#define RESERVED_8(p, n) RESERVED_4(p, n##0) RESERVED_4(p, n##1)
#define RESERVED_16(p, n) RESERVED_8(p, n##0) RESERVED_8(p, n##1)
#define RESERVED_32(p, n) RESERVED_16(p, n##0) RESERVED_16(p, n##1)
#define RESERVED_64(p, n) RESERVED_32(p, n##0) RESERVED_32(p, n##1)
#define RESERVED_128(p, n) RESERVED_64(p, n##0) RESERVED_64(p, n##1)

class TESForm {
    RESERVED_128(FormVirtual, 0)
    RESERVED_8(FormVirtual, 10)
    RESERVED_4(FormVirtual, 110)
    RESERVED_2(FormVirtual, 1110)
    char formData[0x18];
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if (!(_InterlockedDecrement(&refCount) & 0x3ff)) {
            DeleteThis();
        }
    }

private:
    volatile long refCount;
};

class ReferenceEventSinks {
protected:
    virtual ~ReferenceEventSinks();
    uint64_t eventSinks[3];
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* keyword, const void* context) const;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public ReferenceEventSinks, public IKeywordFormBase {
public:
    void ReenableInputForPlayer();
    void SetNoCollision(bool disabled);

protected:
    char referenceData[0x60];
    TESObjectCELL* parentCell;
    char referenceTail[0x50];
};

class MagicTarget {
protected:
    virtual ~MagicTarget();
    uint64_t magicTargetData[2];
};

enum SIT_SLEEP_STATE {
    kNormal = 0,
    kWaitingToSit = 2,
    kSitting = 3,
    kWaitingToSleep = 6,
    kSleeping = 7
};

enum FLY_STATE : unsigned {
    kNotFlying = 0,
    kLanded = 5
};

enum LIFE_STATE : unsigned {
    kDying = 1,
    kDead = 2
};

class ActorState {
    RESERVED_32(StateVirtual, 0)
    RESERVED_4(StateVirtual, 10)

public:
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;

    FLY_STATE GetFlyState() const { return flyState; }
    LIFE_STATE GetLifeState() const { return lifeState; }
    unsigned GetFurnitureState() const { return furnitureState; }

private:
    unsigned movementModes : 14;
    FLY_STATE flyState : 3;
    LIFE_STATE lifeState : 4;
    unsigned otherMovementModes : 11;
    unsigned otherState : 18;
    unsigned furnitureState : 2;
    unsigned otherState2 : 12;
};

template <class T>
class NiPointer {
public:
    enum OWNERSHIP { kAdoptReference };

    NiPointer() : pointer(0) {}
    NiPointer(T* ownedReference, OWNERSHIP) : pointer(ownedReference) {}
    ~NiPointer() {
        if (pointer) {
            pointer->DecRefCount();
        }
    }
    T* get() const { return pointer; }
    operator T*() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    NiPointer(const NiPointer&);
    NiPointer& operator=(const NiPointer&);

    T* pointer;
};

struct SmartPtr_14000ac90 {
    TESObjectREFR* pointer;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* get() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

struct BSPathingFaceTarget {
    enum MODE : unsigned { kNone = 0 };

    MODE mode;
    NiPoint3 position;
    float yaw;
    float leftTolerance;
    float rightTolerance;
};

class IMovementInterface {
public:
    virtual ~IMovementInterface();
};

class IMovementSetState : public IMovementInterface {
public:
    virtual void SetFaceTargetWithBlend(const BSPathingFaceTarget& target, float speed, float duration);
    virtual void SetFaceTarget(const BSPathingFaceTarget& target);
};

class MovementControllerNPC {
public:
    RESERVED_SLOT(ControllerVirtual, 0)
    RESERVED_SLOT(ControllerVirtual, 1)
    RESERVED_SLOT(ControllerVirtual, 2)
    virtual IMovementInterface* GetInterface(const BSFixedString& name);
    void SetControlsDriven();
    void SetAIDriven();
};

class TESPackage {
public:
    enum PACKAGE_TYPE : unsigned char { kGetUp = 0x1a };

    char packageData[0x24];
    PACKAGE_TYPE type;
};

class AIProcess {
public:
    bool IsCurrentFurnitureSubgraphFinishedLoading(const Actor& actor) const;
    bool IsInstantInteractionInProgress() const;
    bool IsPackageDone(Actor* actor) const;
    void ClearRunOncePackage(Actor& actor);
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
    virtual bool ShouldProcessInSpecialCamera() const;
    RESERVED_32(ActorVirtual, 0)
    RESERVED_16(ActorVirtual, 10)
    RESERVED_SLOT(ActorVirtual, 110)
    virtual bool IsDead(bool dying) const;
    RESERVED_4(ActorVirtual, 1110)
    RESERVED_2(ActorVirtual, 11110)
    RESERVED_SLOT(ActorVirtual, 111110)
    virtual void SetPlayerControlsEnabled(bool enabled);
    virtual void Update(float delta);

    bool GetMount(NiPointer<Actor>& mount) const;
    bool MountIsOnGroundOrAbsent(NiPointer<Actor>& mount) const {
        return !GetMount(mount) || mount->GetFlyState() == kNotFlying || mount->GetFlyState() == kLanded;
    }
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
    void HandleFailedInteractionPackage();
    void StopInteractingQuick(bool stopAnimation, bool resetInteraction, bool force);
    void StopSprinting();
    void Process(float delta);
    bool DetachCharController();

protected:
    char actorData[0x198];
    uint32_t actorStatusFlags;
    char processData[0x2c];
    AIProcess* currentProcess;
    char actorTail[0x2a8];
};

#undef RESERVED_SLOT
#undef RESERVED_2
#undef RESERVED_4
#undef RESERVED_8
#undef RESERVED_16
#undef RESERVED_32
#undef RESERVED_64
#undef RESERVED_128

class PlayerCharacter : public Actor {
public:
    void UpdateCamera();
    void SetAIControlledToPosition(bool controlled);
    void SetAIControlledFromPosition(bool controlled);
    void SetAIControlledPackage(bool controlled);

protected:
    void UpdateWhenAIControlledOrDead(float delta);

private:
    char playerData[0x780];
    TESObjectREFR* packageDoor;
    char playerTail[0xc5];
    struct ToPositionFlags {
        unsigned char otherFlags : 7;
        bool aiControlled : 1;
    } toPosition;
    struct ControlFlags {
        bool fromPosition : 1;
        bool byPackage : 1;
        unsigned char otherFlags : 6;
    } aiControl;
};

class PlayerControls {
public:
    char controlsData[0x88];
    bool sprinting;
};

class TESCameraState {
public:
    char stateData[0x20];
    unsigned id;
};

class PlayerCamera {
public:
    char cameraData[0x28];
    TESCameraState* currentState;
    void StopFurnitureMode(bool force);
    bool QCameraAtLeast(unsigned id) const { return currentState ? currentState->id >= id : false; }

private:
    friend class PlayerCharacter;
    bool QCameraEquals(unsigned id) const;
};

class SubtitleManager {
public:
    void KillSubtitles();
};

class BGSSaveLoadManager {
public:
    enum QUEUED_TASK { kReloadLatestSave = 4 };

    bool HasMostRecentSaveGame();
    void QueueSaveLoadTask(QUEUED_TASK task);
};

class Main {
public:
    char mainData[0x25];
    bool returnToMainMenu;
};

enum WARNING_TYPES { kReloadAfterDeath = 0x1a };

class IMessageBoxCallback {
public:
    IMessageBoxCallback() : refCount(0) {}
    virtual ~IMessageBoxCallback();
    virtual void Run(unsigned char button) = 0;

private:
    unsigned refCount;
};

void* AllocateDefaultAlignedBytes(size_t size);

class DefaultMessageBoxCallback : public IMessageBoxCallback {
public:
    typedef void (*Callback)(unsigned char);

    explicit DefaultMessageBoxCallback(Callback function) : function(function) {}
    virtual ~DefaultMessageBoxCallback();
    virtual void Run(unsigned char button);
    void* operator new(size_t size) throw() { return AllocateDefaultAlignedBytes(size); }

private:
    Callback function;
};

class MessageMenuManager {
public:
    void Create(const char* title, const char* detail, IMessageBoxCallback* callback, WARNING_TYPES warning,
                const char* first, const char* second, const char* third, const char* fourth, bool allowCancel);
};

class BGSOpenCloseForm {
public:
    static bool SetOpenState(TESObjectREFR* reference, bool open, bool immediate);
};

class TESObjectCELL {
public:
    void AttachObjectToMultibounds(TESObjectREFR* reference, bool add, bool updateBounds);
};

namespace PowerArmor {
void SwitchToPowerArmor(Actor& actor, TESObjectREFR* reference, bool force);
}

TESPackage* FUN_140e2a710(const AIProcess* process);
TESPackage* FUN_140e72bb0(const AIProcess* process);
bool FUN_140daf7c0(const Actor* actor);
const BGSKeyword* FUN_1401e29d0();
extern const char DAT_142c4bb83[];
unsigned* AIProcess_GetCurrentFurnitureHandle(void* process, unsigned* handle);
bool ResolveHandle_14000ac90(const unsigned* handle, SmartPtr_14000ac90& reference);
void DAT_140eb03a0(unsigned char button);

extern float DAT_145ac7bb0;
extern bool DAT_145ac7bb6;
extern const BSFixedString DAT_146594888;
extern const NiPoint3 DAT_1438487e0;
extern SettingT<GameSettingCollection> fTimerForPlayerFurnitureEnter;
extern SettingT<GameSettingCollection> fPlayerDeathReloadTime;
extern float DAT_1437959fc;
extern PlayerCamera* DAT_1458ceb28;
extern PlayerControls* DAT_1459da218;
extern SubtitleManager* DAT_1458d0ae0;
extern BGSSaveLoadManager* DAT_145a735c8;
extern Main* DAT_145aa4278;
extern MessageMenuManager* DAT_1458d0ae8;
extern SettingT<GameSettingCollection> sMiscPlayerDeadLoadOption;
extern SettingT<GameSettingCollection> sMiscPlayerDeadMenuOption;
extern SettingT<GameSettingCollection> sMiscPlayerDeadMessage;

inline void PlayerCharacter::SetAIControlledToPosition(bool controlled) {
    ToPositionFlags flags = toPosition;
    if (flags.aiControlled && !controlled) {
        DAT_145ac7bb0 = 0.0f;
    }
    if (controlled) {
        actorStatusFlags &= ~0x10000u;
    }
    flags.aiControlled = controlled;
    toPosition = flags;
    SetPlayerControlsEnabled(!aiControl.fromPosition && !toPosition.aiControlled && !aiControl.byPackage);
}

inline void PlayerCharacter::SetAIControlledFromPosition(bool controlled) {
    ControlFlags flags = aiControl;
    if (flags.fromPosition && !controlled) {
        DAT_145ac7bb0 = 0.0f;
    }
    flags.fromPosition = controlled;
    aiControl = flags;
    if (controlled) {
        actorStatusFlags &= ~0x10000u;
    }
    SetPlayerControlsEnabled(!aiControl.fromPosition && !toPosition.aiControlled && !aiControl.byPackage);
}

inline void PlayerCharacter::SetAIControlledPackage(bool controlled) {
    if (controlled) {
        QMovementControllerNPC()->SetAIDriven();
        StopSprinting();
        DAT_1459da218->sprinting = false;
    } else {
        ReenableInputForPlayer();
        QMovementControllerNPC()->SetControlsDriven();
    }
    aiControl.byPackage = controlled;
}

// src: PC_PDB_2019 0x140ebd5d0
void PlayerCharacter::UpdateWhenAIControlledOrDead(float delta) {
    const SIT_SLEEP_STATE sitSleep = DoGetSitSleepState();
    if (toPosition.aiControlled) {
        NiPointer<Actor> mount;
        if (MountIsOnGroundOrAbsent(mount) &&
            !aiControl.byPackage &&
            (GetFurnitureState() != 1 || currentProcess->IsCurrentFurnitureSubgraphFinishedLoading(*this))) {
            DAT_145ac7bb0 += delta;
        }
        if ((currentProcess->IsPackageDone(this) ||
             ((sitSleep == kWaitingToSit || sitSleep == kSitting || sitSleep == kSleeping) || !FUN_140e2a710(currentProcess))) &&
            !currentProcess->IsInstantInteractionInProgress()) {
            SetAIControlledToPosition(false);
            if (FUN_140e72bb0(currentProcess) && FUN_140e72bb0(currentProcess)->type != TESPackage::kGetUp) {
                currentProcess->ClearRunOncePackage(*this);
            }
            if (GetFurnitureState() == 0) {
                SetAIControlledPackage(false);
            }
        }
        if (FUN_140daf7c0(this) && aiControl.byPackage && QMovementControllerNPC().get()) {
            IMovementSetState* const setState =
                static_cast<IMovementSetState*>(QMovementControllerNPC()->GetInterface(DAT_146594888));
            if (setState) {
                const BSPathingFaceTarget noTarget = {BSPathingFaceTarget::kNone, DAT_1438487e0, 0.0f, FLT_MAX, FLT_MAX};
                setState->SetFaceTarget(noTarget);
            }
        }
    } else if (aiControl.fromPosition) {
        NiPointer<Actor> mount;
        if (MountIsOnGroundOrAbsent(mount)) {
            DAT_145ac7bb0 += delta;
        }
        if (sitSleep == kNormal && !currentProcess->IsInstantInteractionInProgress()) {
            SetAIControlledFromPosition(false);
            if (FUN_140e72bb0(currentProcess) && FUN_140e72bb0(currentProcess)->type == TESPackage::kGetUp) {
                currentProcess->ClearRunOncePackage(*this);
            }
        }
    }

    if (DAT_145ac7bb0 > fTimerForPlayerFurnitureEnter.uValue.f &&
        (sitSleep == kNormal || (aiControl.fromPosition && sitSleep == kSitting))) {
        unsigned furnitureHandle;
        const unsigned* handle = AIProcess_GetCurrentFurnitureHandle(currentProcess, &furnitureHandle);
        SmartPtr_14000ac90 resolved = {0};
        ResolveHandle_14000ac90(handle, resolved);
        const NiPointer<TESObjectREFR> furniture(resolved.pointer, NiPointer<TESObjectREFR>::kAdoptReference);
        if (furniture) {
            furniture->ReenableInputForPlayer();
            const BGSKeyword* const powerArmorKeyword = FUN_1401e29d0();
            if (furniture->HasKeyword(powerArmorKeyword, nullptr)) {
                PowerArmor::SwitchToPowerArmor(*this, furniture, false);
            }
        }
        HandleFailedInteractionPackage();
        if (IsDead(false) || sitSleep == kNormal) {
            currentProcess->ClearRunOncePackage(*this);
            SetAIControlledToPosition(false);
            SetAIControlledPackage(false);
        }
        DAT_1458ceb28->StopFurnitureMode(false);
        StopInteractingQuick(true, true, true);
        DAT_145ac7bb0 = 0.0f;
        return;
    }

    if (!DAT_1458ceb28->QCameraEquals(5)) {
        const PlayerCamera* const camera = DAT_1458ceb28;
        const bool specialCamera = camera->QCameraAtLeast(8) || camera->QCameraEquals(7);
        if (!specialCamera || ShouldProcessInSpecialCamera()) {
            Process(delta);
        }
    }

    const float deathReloadDelay = fPlayerDeathReloadTime.uValue.f;
    if (deathReloadDelay > 0.0f) {
        const LIFE_STATE lifeState = GetLifeState();
        if (lifeState == kDying || lifeState == kDead) {
            if (!(DAT_1437959fc >= 0.0f)) {
                DAT_1437959fc = deathReloadDelay;
            }
            DAT_1437959fc -= delta;
            if (!(DAT_1437959fc >= 0.0f)) {
                DAT_1437959fc = -1.0f;
                DAT_1458d0ae0->KillSubtitles();
                if (DAT_145a735c8->HasMostRecentSaveGame()) {
                    DAT_145a735c8->QueueSaveLoadTask(BGSSaveLoadManager::kReloadLatestSave);
                } else {
                    DAT_145aa4278->returnToMainMenu = true;
                }
            }
        } else {
            DAT_1437959fc = -1.0f;
        }
    } else if (GetLifeState() == kDead && !DAT_145ac7bb6) {
        DetachCharController();
        if (DAT_145a735c8->HasMostRecentSaveGame()) {
            DefaultMessageBoxCallback* callback = new DefaultMessageBoxCallback(DAT_140eb03a0);
            DAT_1458d0ae8->Create(DAT_142c4bb83, sMiscPlayerDeadMessage.uValue.str, callback, kReloadAfterDeath,
                                  sMiscPlayerDeadLoadOption.uValue.str, sMiscPlayerDeadMenuOption.uValue.str, 0, 0,
                                  false);
        } else if (!DAT_145a735c8->HasMostRecentSaveGame()) {
            DAT_145aa4278->returnToMainMenu = true;
        }
        DAT_145ac7bb6 = true;
    }

    Actor::Update(delta);
    UpdateCamera();
    if (parentCell) {
        parentCell->AttachObjectToMultibounds(this, true, false);
    }
    if (packageDoor && currentProcess->IsPackageDone(this)) {
        BGSOpenCloseForm::SetOpenState(packageDoor, false, true);
        packageDoor = 0;
        SetAIControlledPackage(false);
        SetNoCollision(false);
    }
}
}   // namespace f4m_140ebd5d0
#pragma pop_macro("RESERVED_128")
#pragma pop_macro("RESERVED_16")
#pragma pop_macro("RESERVED_2")
#pragma pop_macro("RESERVED_32")
#pragma pop_macro("RESERVED_4")
#pragma pop_macro("RESERVED_64")
#pragma pop_macro("RESERVED_8")
#pragma pop_macro("RESERVED_SLOT")
