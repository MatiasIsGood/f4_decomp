// src/f4staging/f4blk_140d70000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>

// @f4 0x140d7a100
namespace f4m_140d7a100 {
// The element type whose share of the total weight is being computed.
struct ShareKey;

// Embedded weight table: reports a per-key weight and the total weight.
struct WeightTable
{
    virtual void Unused();                        // vtable slot 0
    virtual float WeightOf(const ShareKey *key);   // vtable slot 1
    virtual float TotalWeight();                  // vtable slot 2
};

// Holder whose weight table lives at offset 0x58.
struct WeightHolder
{
    char pad_0000[0x58];
    WeightTable table;  // at 0x58
};

// Returns key's share of the total weight, or 1.0 when the total is zero.
float FUN_140d7a100(WeightHolder *holder, const ShareKey *key)
{
    float total = holder->table.TotalWeight();
    if (total != 0.0f)
        return holder->table.WeightOf(key) / total;
    return 1.0f;
}
}   // namespace f4m_140d7a100

// @f4 0x140d7a170
namespace f4m_140d7a170 {
extern const float DAT_142c48d60; // 1.0

// An embedded scale source: slot 2 returns the divisor.
struct Scale_140d7a170
{
    virtual void  unk00();
    virtual void  unk01();
    virtual float Get(); // slot 2
};

struct Object_140d7a170
{
    float FUN_140d7a170(void* unused, float value);

    uint8_t         unk00[0x58];
    Scale_140d7a170 scale; // 0x58
};

// The value divided by the scale, or 1 when the scale is zero.
float Object_140d7a170::FUN_140d7a170(void* unused, float value)
{
    float d = scale.Get();
    if (d != 0.0f)
    {
        return value / d;
    }
    return DAT_142c48d60;
}
}   // namespace f4m_140d7a170

// @f4 0x140d7a1c0
namespace f4m_140d7a1c0 {
// src: PC_PDB_2019 0x140d7a1c0

class ActorValueInfo;

class ActorValue {
public:
    char pad[0x240];
    const ActorValueInfo* Stamina;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance() throw();
};

struct BSHandleRefObject {
    void** m_vtable;
    volatile long m_refCount;
};

class TESObjectREFRBase {
public:
    virtual void vfn0() throw();
    char pad08[0x18];
    BSHandleRefObject m_refObject;
    char pad30[0x28];
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner() throw();
    virtual float GetActorValue(const ActorValueInfo& av) const throw();
    virtual float GetPermanentActorValue(const ActorValueInfo& av) const throw();
};

class Actor;

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw() {
        if (m_pObject) {
            BSHandleRefObject* rc = &m_pObject->m_refObject;
            if (((_InterlockedExchangeAdd(&rc->m_refCount, -1) - 1) & 0x3ff) == 0) {
                ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
            }
        }
    }
    operator T*() const throw() { return m_pObject; }
};

class Actor : public TESObjectREFRBase, public ActorValueOwner {
public:
    bool GetControllingActor(NiPointer<Actor>& aOut) throw();
    float GetStaminaPercentage() throw();
};

// src: PC_PDB_2019 0x140d7a1c0
float Actor::GetStaminaPercentage() throw()
{
    int ret = 0;
    NiPointer<Actor> spactor;
    if (GetControllingActor(spactor)) {
        const ActorValueInfo* stamina = BSTSingletonImplicit<ActorValue>::QInstance().Stamina;
        Actor* actor = spactor;
        float max = actor->GetPermanentActorValue(*stamina);
        if (max == 0.0f || (actor->GetActorValue(*stamina) / max) != 0.0f) {
            ret = 1;
        }
    }
    return (float)ret;
}
}   // namespace f4m_140d7a1c0

// @f4 0x140d7a290
namespace f4m_140d7a290 {
extern const float DAT_142c48d60;

class ActorValueInfo;

class ActorValue
{
public:
    char pad00[0xd8];
    ActorValueInfo* health;     // 0xd8
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class ActorValueOwner
{
public:
    virtual void Slot00();
    virtual float GetValue(ActorValueInfo* apInfo);         // +0x08
    virtual float GetPermanentValue(ActorValueInfo* apInfo); // +0x10
};

class Actor
{
public:
    float GetHealthPercentage() const;

    char pad00[0x58];
    ActorValueOwner avOwner;    // 0x58
};

// src: PC_PDB_2019 0x140d7a290
float Actor::GetHealthPercentage() const
{
    ActorValueInfo* health = BSTSingletonImplicit<ActorValue>::QInstance().health;
    ActorValueOwner* owner = const_cast<ActorValueOwner*>(&avOwner);
    float max = owner->GetPermanentValue(health);
    if (max != 0.0f)
        return owner->GetValue(health) / max;
    return DAT_142c48d60;
}
}   // namespace f4m_140d7a290

// @f4 0x140d7a310
namespace f4m_140d7a310 {
// src: PC_PDB_2019 0x140d7a310

struct Actor {
    float GetHealthPercentage(float afValue) const;
};

struct ActorValueOwner {
    virtual void Slot0() {}
    virtual void Slot1() {}
    virtual float GetValue(const void* actorValue) const;
};

extern float DAT_142c48d60;
void* FUN_14006b1f0(void);

float Actor::GetHealthPercentage(float afValue) const
{
    char* singleton = static_cast<char*>(FUN_14006b1f0());
    const ActorValueOwner* owner =
        reinterpret_cast<const ActorValueOwner*>(reinterpret_cast<const char*>(this) + 0x58);
    const void* healthAV = *reinterpret_cast<void* const*>(singleton + 0xd8);
    float value = owner->GetValue(healthAV);
    if (value != 0.0f) {
        return afValue / value;
    }
    return DAT_142c48d60;
}
}   // namespace f4m_140d7a310

// @f4 0x140d7a4e0
namespace f4m_140d7a4e0 {
extern "C" float DAT_142c4b7a8;

extern "C" float FUN_140d7a4e0(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    float a = *reinterpret_cast<float*>(p + 0x390);
    float zero = 0.0f;
    if (a > zero) {
        float b = *reinterpret_cast<float*>(p + 0x38C);
        if (b > zero && b < a) {
            return ((a - b) / a) * DAT_142c4b7a8;
        }
    }
    return zero;
}
}   // namespace f4m_140d7a4e0

// @f4 0x140d7a5d0
namespace f4m_140d7a5d0 {
extern const float DAT_142c4b198; // scale
extern const float DAT_142c48d60; // 1.0

struct Data_140d7a5d0
{
    uint8_t unk000[0x238];
    void*   key; // 0x238
};

// An embedded evaluator: slot 1 returns a value for a key.
struct Evaluator_140d7a5d0
{
    virtual void  unk00();
    virtual float Evaluate(void* key); // slot 1
};

struct Object_140d7a5d0;
Data_140d7a5d0* FUN_14006b1f0(Object_140d7a5d0* object);

struct Object_140d7a5d0
{
    float FUN_140d7a5d0();

    uint8_t             unk00[0x58];
    Evaluator_140d7a5d0 evaluator; // 0x58
};

// The scaled magnitude of the evaluated value, or 1 when it is zero.
float Object_140d7a5d0::FUN_140d7a5d0()
{
    Data_140d7a5d0* data = FUN_14006b1f0(this);
    float v = fabsf(evaluator.Evaluate(data->key)) * DAT_142c4b198;
    if (v != 0.0f)
    {
        return v;
    }
    return DAT_142c48d60;
}
}   // namespace f4m_140d7a5d0

// @f4 0x140d7a620
namespace f4m_140d7a620 {
class SingletonData {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* key;
};

SingletonData* FUN_14006b1f0();

class ValueProvider {
public:
    virtual void v000();
    virtual float GetValue(void* key);
};

class PercentOwner {
public:
    float FUN_140d7a620();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    ValueProvider provider;
};

// Returns the provider's value for the singleton's key as a fraction (percent / 100), or 1 when it is zero.
float PercentOwner::FUN_140d7a620()
{
    void* key = FUN_14006b1f0()->key;
    float result = fabsf(provider.GetValue(key)) * 0.01f;
    return result != 0.0f ? result : 1.0f;
}
}   // namespace f4m_140d7a620

// @f4 0x140d7a6c0
namespace f4m_140d7a6c0 {
class Actor;
class ActorMover;
class ActorValueInfo;
class BGSScene;
class HandleManager;
class NiAVObject;
class TESObjectCELL;
class TESTopic;
class TESTopicInfo;

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
};

class ActorValue {
public:
    const ActorValueInfo& GetHealth() const { return *health; }

private:
    char beforeHealth[0xd8];
    const ActorValueInfo* health;
};

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t GetNativeHandle() const { return value; }

private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T*);
};

extern "C" const BSPointerHandle<Actor> DAT_1438cce04;

class MenuTopicManager {
public:
    char beforeActivationActor[0x18];
    BSPointerHandle<Actor> activationActor;
};

class TESFaction {
public:
    void RemoveResistArrestTimeStamp();
};

class ExtraDataList {
public:
    bool HasExtra(unsigned char) const;
    void RemovePlayerCrimeListExtra(Actor*);
    void CheckRemoveRunOnceDayPackage(char);
};

enum ACTOR_LIFE_STATE {
    kAlive = 0,
    kDead = 2,
    kUnconscious = 3,
    kRecycle = 5,
    kEssentialDown = 7
};

class TESObjectREFR {
public:
    bool GetRefRespawns() const;
    bool IsDeleted() const { return ((formFlags >> 5) & 1) != 0; }
    bool IsInitiallyDisabled() const { return ((formFlags >> 11) & 1) != 0; }

protected:
    struct VTable {
        void (*beforeSoundCallback[0x288 / 8])();
        void (*UpdateSoundCallBack)(Actor*, bool);
        void (*beforeCurrentScene[(0x2e0 - 0x290) / 8])();
        BGSScene* (*GetCurrentScene)(Actor*);
        void (*before3D[(0x460 - 0x2e8) / 8])();
        NiAVObject* (*Get3D)(const Actor*);
        void (*beforeDead[(0x600 - 0x468) / 8])();
        bool (*IsDead)(const Actor*, bool);
        void (*beforeActiveCombat[(0x7f0 - 0x608) / 8])();
        bool (*IsInActiveCombat)(const Actor*);
        void (*beforeLifeState[(0x828 - 0x7f8) / 8])();
        void (*SetLifeState)(Actor*, ACTOR_LIFE_STATE);
    };
    const VTable* vtable;
    char beforeFormFlags[0x10 - sizeof(void*)];
    uint32_t formFlags;
    char beforeRefCount[0x28 - 0x14];
    uint32_t refCount;
    char beforeActorValueOwner[0x58 - 0x2c];
    ActorValueOwner actorValueOwner;
    char beforeParentCell[0xb8 - 0x60];
    TESObjectCELL* parentCell;
    char beforeLoadedData[0xe0 - 0xc0];
    void* loadedData;
    char beforeExtraList[0x100 - 0xe8];
    ExtraDataList* extraList;
};

enum PACKAGE_TYPE {
    kNoPackage = -1,
    kDoNothing = 0x1b,
    kInGameDialogue = 0x1c,
    kClearMountPosition = 0x2b
};

class TESPackage {
public:
    bool IsInterruptPackage();
    PACKAGE_TYPE GetType() const { return static_cast<PACKAGE_TYPE>(type); }

private:
    char beforeType[0x24];
    signed char type;
};

class TESRace {
public:
    bool UsesMountPackages() const { return ((raceFlags >> 3) & 1) != 0; }

private:
    char beforeFlags[0x1d8];
    uint32_t raceFlags;
};

extern "C" bool FUN_1402c21f0(const BGSScene*); // src: reasoned scene flag lookup

class BGSScene {
public:
    bool AllowsPackageOverride() const { return overridePackages != 0; }
    bool GetLocalPlayerPackageFlag() const { return ((sceneDataFlags >> 5) & 1) != 0; }

    char beforeFlags[0x28];
    unsigned int precedingOverrideFlags : 2;
    unsigned int overridePackages : 1;
    char beforeBaseScene[0xb0 - 0x2c];
    BGSScene* baseScene;
    uint32_t sceneDataFlags;
};

enum PROCESS_TYPE { kInvalidProcess = -1, kHighProcess = 0, kMiddleHighProcess = 1, kLowProcess = 3 };

class AIProcess;
extern "C" TESPackage* FUN_140e72bb0(AIProcess*); // src: reasoned middle-low package getter
extern "C" float FUN_140e2a1d0(const AIProcess*); // src: reasoned essential-down timer getter
bool HasOptionalByteAt10Offset570(const unsigned char* const*);
bool HasOptionalByteAt10Offset579(const unsigned char* const*);
bool HasOptionalDwordAt10Offset318(const unsigned int* const*);

class AIProcess {
public:
    bool HasGreeting() const
    {
        return HasOptionalByteAt10Offset570(reinterpret_cast<const unsigned char* const*>(this));
    }
    bool ShouldForceGreeting() const
    {
        return HasOptionalByteAt10Offset579(reinterpret_cast<const unsigned char* const*>(this));
    }
    bool HasQueuedGreeting() const
    {
        return HasOptionalDwordAt10Offset318(reinterpret_cast<const unsigned int* const*>(this));
    }
    float GetLastTimeProcessed() const { return lastTimeProcessed; }
    float GetAdjustedLastTimeProcessed() const { return lastTimeProcessed - timeProcessedAdjustment; }
    TESPackage* GetCurrentPackage() const { return currentPackage; }
    PROCESS_TYPE GetProcessType() const { return static_cast<PROCESS_TYPE>(processLevel); }

    bool GetLipQueued() const;
    bool ProcessGreet(Actor*, TESTopic*, TESTopicInfo*, bool, bool, bool, bool);
    void PlayQueuedGreeting(Actor*);
    bool PerformInstantInteractionAnimationIfQueued(Actor&, bool);
    void UpdateSleepTimer(Actor*);
    bool IsRunningRunOnce() const;
    bool GetEndAlarm() const;
    bool QPlayerActivationQueued() const;
    void Update(Actor*, float);
    void Update(Actor*);
    void MoveRider(Actor*);
    void ComputeLastTimeProcessed();
    void CloseEyesInstantly(Actor&);
    void ModEssentialDownTimer();
    void ClearDeathDialogue();

private:
    char beforeCurrentPackage[0x20];
    TESPackage* currentPackage;
    char beforeLastTimeProcessed[0x48 - 0x28];
    float lastTimeProcessed;
    float timeProcessedAdjustment;
    char beforeProcessLevel[0xdf - 0x50];
    unsigned char processLevel;
};

extern "C" const float DAT_142c4b1f0;

class Actor : public TESObjectREFR {
public:
    void Process(float elapsed);
    bool IsFollowing(Actor*);
    void UpdateVoiceTimer(bool);
    void UpdateCommandState();
    bool ShouldRotateToTrack();
    void InitiateMovementBlockedPackage();
    void CalculateEssentialProtected();
    void UpdateLowMovement(float);
    void UpdateMagic(float);
    bool GetMoving() const;
    TESPackage* GetPackage();
    void StopMoving(float);
    void EvaluatePackage(bool, bool);
    ActorMover* GetCurrentActorMover() const;
    void RemoveEnemyFlagFromAllFactions();
    TESFaction* GetCrimeTrackingFaction() const;
    void EndInterruptPackage(bool);
    bool IsBeingRidden() const;
    void InitiateDoNothingPackage();
    void InitiateClearMountPosition();
    bool IsInCombatWithActor(Actor*) const;
    void SetEssentialDown(bool);
    void Kill(Actor*, float, bool, bool);
    bool ShouldReset(unsigned int, bool) const;
    void CheckForCellChange();

protected:
    void CanSpeak();
    AIProcess* GetCurrentProcess() const { return currentProcess; }
    BGSScene* GetCurrentScene() { return vtable->GetCurrentScene(this); }

    enum KNOCK_STATE { kKnockNormal = 0, kKnockRecovery = 7 };
    bool HasAI() const { return ((actorFlags >> 1) & 1) != 0; }
    bool PreventsSchedules() const { return ((actorFlags >> 11) & 1) != 0; }
    bool IsEssential() const { return ((actorFlags >> 26) & 1) != 0; }
    bool NeedsPackageEvaluation() const { return ((actorFlags >> 16) & 1) != 0; }
    bool NeedsImmediateEvaluation() const { return ((actorFlags >> 17) & 1) != 0; }
    bool IsMovementBlocked() const { return ((runtimeFlags >> 27) & 1) != 0; }
    bool ForcesPackageUpdate() const { return (runtimeFlags & 1) != 0; }
    bool HoldsMountPosition() const { return ((runtimeFlags >> 2) & 1) != 0; }
    bool UsesMountPackages() const { return ((runtimeFlags >> 3) & 1) != 0; }
    bool RaceUsesMountPackages() const { return race ? race->UsesMountPackages() : false; }
    bool PreventsRecovery() const { return ((runtimeFlags >> 5) & 1) != 0; }
    bool PreventsRespawn() const { return static_cast<uint8_t>(runtimeFlags >> 18) & 1; }
    bool PreventsReset() const { return static_cast<uint8_t>(runtimeFlags >> 19) & 1; }
    bool IsResetBlocked() const
    {
        bool blocked = PreventsRespawn();
        if (!blocked)
            blocked = PreventsReset();
        return blocked;
    }
    bool RunsPackageInScene() const { return ((scheduleFlags >> 3) & 1) != 0; }
    bool StopsWithoutPackage() const { return ((scheduleFlags >> 9) & 1) != 0; }

private:
    PROCESS_TYPE GetCurrentProcessType() const
    {
        return currentProcess ? currentProcess->GetProcessType() : kInvalidProcess;
    }
    float GetLastTimeProcessed() const
    {
        return currentProcess ? currentProcess->GetLastTimeProcessed() : DAT_142c4b1f0;
    }
    float GetAdjustedLastTimeProcessed() const
    {
        return currentProcess ? currentProcess->GetAdjustedLastTimeProcessed() : DAT_142c4b1f0;
    }
    BSPointerHandle<Actor> GetHandle()
    {
        if (!(refCount & 0x3ff))
            return DAT_1438cce04;
        return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(this);
    }

    char beforeActorState[0x130 - 0x108];
    unsigned int movementState : 17;
    unsigned int lifeState : 4;
    unsigned int knockState : 4;
    char beforeActorFlags[0x2d0 - 0x134];
    uint32_t actorFlags;
    char beforeCurrentProcess[0x300 - 0x2d4];
    AIProcess* currentProcess;
    char beforeDeathTimer[0x388 - 0x308];
    float deathTimer;
    char beforeDialogueState[0x39c - 0x38c];
    uint32_t dialogueState;
    float dialogueStateTimer;
    char beforeRace[0x418 - 0x3a4];
    TESRace* race;
    char beforeRuntimeFlags[0x43c - 0x420];
    uint32_t runtimeFlags;
    uint32_t scheduleFlags;
};

class PlayerCharacter : public Actor {
public:
    const BGSScene* QHoloTapeScene() const;
    bool IsSleepingorResting();
    bool GetUnderAIControl();
    AIProcess* GetPlayerProcess() const { return GetCurrentProcess(); }

    char beforeScheduleFlags[0xe02 - sizeof(Actor)];
    unsigned char scheduleFlags;
};

class Calendar {
public:
    float GetTimeScale() const;
    unsigned int GetHoursPassed() const;
};
extern "C" char FUN_140d1dac0(const Calendar*); // src: reasoned calendar day getter

class VATS {
public:
    float GetUpdateMult(const TESObjectREFR*) const;

    char beforeMode[0x40];
    int mode;
    char beforeActor[0x90 - 0x44];
    Actor* actor;
};

class ProcessLists {
public:
    void AddActorToTempChangeList(Actor*);

    char beforeEnablePackageUpdates[0x36];
    bool enablePackageUpdates;
    char beforeRunSchedules[0x214 - 0x37];
    bool bRunSchedules;
};

class TaskQueueInterface {
public:
    void QueueActorStopCombat(Actor&);
};

class TES {
public:
    bool IsCellLoaded(TESObjectCELL*, bool);
};

namespace PowerArmor {
void Update(Actor&, float);
}

extern "C" {
extern PlayerCharacter* DAT_145aa4388;
extern Actor* DAT_1459d6fd0;
extern Calendar* DAT_1458d0ac0;
extern VATS* DAT_1458e2a30;
extern ProcessLists* DAT_1458cee98;
extern MenuTopicManager* DAT_1458ceb30;
extern TaskQueueInterface* DAT_145ac64f0;
extern TES* DAT_145aa4288;
extern float DAT_145b5b6d0;
extern float DAT_145ac73e4;
extern const float DAT_142c48d60;
extern bool DAT_143792928;
}

// src: offline symbol metadata
void Actor::Process(float elapsed)
{
    if (IsInitiallyDisabled() || !HasAI() ||
        (IsFollowing(DAT_145aa4388) && (DAT_145aa4388->scheduleFlags & 0x10)))
        return StopMoving(DAT_142c48d60);

    CanSpeak();
    if (this != DAT_1459d6fd0 || !DAT_145aa4388->QHoloTapeScene()) {
        UpdateVoiceTimer(false);
        vtable->UpdateSoundCallBack(this, true);
    }
    UpdateCommandState();
    if (ShouldRotateToTrack())
        actorFlags |= 1u << 22;
    else
        actorFlags &= ~(1u << 22);

    if (currentProcess) {
        if (currentProcess->HasGreeting()) {
            const bool forceGreeting = currentProcess->ShouldForceGreeting();
            const bool lipQueued = currentProcess->GetLipQueued();
            currentProcess->ProcessGreet(this, 0, 0, false, forceGreeting, lipQueued, false);
        } else if (currentProcess->HasQueuedGreeting()) {
            currentProcess->PlayQueuedGreeting(this);
        } else {
            actorFlags &= ~(1u << 24);
        }
    }

    if (currentProcess) {
        currentProcess->PerformInstantInteractionAnimationIfQueued(*this, false);
        currentProcess->UpdateSleepTimer(this);
    }
    if (IsMovementBlocked()) {
        InitiateMovementBlockedPackage();
        runtimeFlags &= ~(1u << 27);
    }
    if (GetCurrentProcessType() == kHighProcess)
        CalculateEssentialProtected();

    float updateTime = DAT_145b5b6d0;
    if ((GetCurrentProcessType() != kHighProcess || DAT_145aa4388->IsSleepingorResting()) &&
        lifeState != kUnconscious) {
        if (!DAT_145aa4388->IsSleepingorResting()) {
            if (DAT_145ac73e4 != GetLastTimeProcessed()) {
                if (DAT_145ac73e4 > GetLastTimeProcessed())
                    updateTime = DAT_145ac73e4 - GetAdjustedLastTimeProcessed();
                else
                    updateTime = 24.0f - (GetAdjustedLastTimeProcessed() - DAT_145ac73e4);
                updateTime = updateTime * 3600.0f / DAT_1458d0ac0->GetTimeScale();
            } else if (updateTime == 0.0f) {
                updateTime = elapsed;
            }
        } else {
            updateTime = elapsed;
        }
        if (updateTime < 0.0f)
            updateTime = elapsed;
        UpdateLowMovement(updateTime);
        if (!IsDeleted())
            UpdateMagic(0.0f);
    } else if (DAT_1458e2a30->mode == 1 && this == DAT_1458e2a30->actor) {
        updateTime *= DAT_1458e2a30->GetUpdateMult(this);
    }

    if (dialogueStateTimer > 0.0f)
        dialogueStateTimer -= updateTime;
    else
        dialogueState = 0;

    if (!IsDeleted()) {
        if (StopsWithoutPackage() && !ForcesPackageUpdate() && GetMoving() && !vtable->IsInActiveCombat(this) &&
            (!GetPackage() || GetPackage()->GetType() == kInGameDialogue)) {
            StopMoving(DAT_142c48d60);
        }
        if (NeedsPackageEvaluation())
            EvaluatePackage(true, NeedsImmediateEvaluation());

        if ((!vtable->IsDead(this, false) || lifeState == kRecycle) && !PreventsSchedules() &&
            DAT_1458cee98->bRunSchedules && lifeState != kEssentialDown) {
            GetCurrentActorMover();
            if (DAT_143792928)
                currentProcess->IsRunningRunOnce();

            if (DAT_145aa4388->GetPlayerProcess()->GetEndAlarm()) {
                RemoveEnemyFlagFromAllFactions();
                if (TESFaction* faction = GetCrimeTrackingFaction())
                    faction->RemoveResistArrestTimeStamp();
                extraList->RemovePlayerCrimeListExtra(this);
            }

            if ((knockState == kKnockNormal || knockState == kKnockRecovery) &&
                (DAT_1458cee98->enablePackageUpdates ||
                 (currentProcess->GetCurrentPackage() && currentProcess->GetCurrentPackage()->IsInterruptPackage()))) {
                const TESPackage* package = currentProcess->GetCurrentPackage();
                const PACKAGE_TYPE packageType = package ? package->GetType() : kNoPackage;
                if (packageType == kDoNothing) {
                    if (currentProcess->QPlayerActivationQueued()) {
                        const uint32_t actorHandle = GetHandle().GetNativeHandle();
                        if (DAT_1458ceb30->activationActor.GetNativeHandle() != actorHandle)
                            EndInterruptPackage(false);
                    }
                } else {
                    if (GetCurrentScene() &&
                        (!FUN_140e72bb0(currentProcess) || RunsPackageInScene()) && !ForcesPackageUpdate() &&
                        StopsWithoutPackage() && !GetCurrentScene()->AllowsPackageOverride() &&
                        !currentProcess->IsRunningRunOnce()) {
                        if (this != DAT_1459d6fd0 || !DAT_145aa4388->GetUnderAIControl())
                            goto updateRider;
                        const BGSScene* scene = DAT_145aa4388->GetCurrentScene();
                        if (!(scene->baseScene ? FUN_1402c21f0(scene->baseScene) : scene->GetLocalPlayerPackageFlag()))
                            goto updateRider;
                    }
                    if (IsBeingRidden() && (RaceUsesMountPackages() || UsesMountPackages()) &&
                        currentProcess->GetProcessType() <= kMiddleHighProcess) {
                        if (packageType != kClearMountPosition) {
                            if (HoldsMountPosition())
                                InitiateDoNothingPackage();
                            else
                                InitiateClearMountPosition();
                        }
                    } else if (elapsed > 0.0f && this != DAT_145aa4388) {
                        currentProcess->Update(this, elapsed);
                    } else {
                        currentProcess->Update(this);
                    }
                }
            }

        updateRider:
            ExtraDataList* runOnceData = extraList;
            runOnceData->CheckRemoveRunOnceDayPackage(FUN_140d1dac0(DAT_1458d0ac0));
            currentProcess->MoveRider(this);
            if (this != DAT_1459d6fd0 && extraList->HasExtra(0xbb) &&
                GetCurrentProcessType() <= kMiddleHighProcess) {
                PowerArmor::Update(*this, elapsed);
            }
        } else if (vtable->IsDead(this, false)) {
            if (lifeState == kDead) {
                currentProcess->ComputeLastTimeProcessed();
                deathTimer -= updateTime;
                if (currentProcess->GetProcessType() == kLowProcess && vtable->Get3D(this))
                    currentProcess->CloseEyesInstantly(*this);
            } else {
                if (!PreventsRecovery() && (!IsEssential() || !vtable->IsInActiveCombat(this) ||
                                         IsInCombatWithActor(DAT_145aa4388)) && lifeState == kEssentialDown) {
                    currentProcess->ModEssentialDownTimer();
                    if (!(FUN_140e2a1d0(currentProcess) > 0.0f)) {
                        DAT_145ac64f0->QueueActorStopCombat(*this);
                        SetEssentialDown(false);
                        currentProcess->ClearDeathDialogue();
                    }
                }
                currentProcess->Update(this);
            }
            if (!IsResetBlocked()) {
                if (lifeState == kEssentialDown) {
                    vtable->SetLifeState(this, kAlive);
                    if (!(actorValueOwner.GetActorValue(BSTSingletonImplicit<ActorValue>::QInstance().GetHealth()) >
                          0.0f)) {
                        Kill(0, 0.0f, true, false);
                    }
                } else if (GetRefRespawns() && !DAT_145aa4288->IsCellLoaded(parentCell, false) &&
                           ShouldReset(DAT_1458d0ac0->GetHoursPassed(), false)) {
                    DAT_1458cee98->AddActorToTempChangeList(this);
                }
            }
        }

        if (this != DAT_145aa4388 && loadedData && GetCurrentProcessType() != kHighProcess)
            CheckForCellChange();
    }
}
}   // namespace f4m_140d7a6c0
