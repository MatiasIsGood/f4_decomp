// src/f4staging/f4blk_140d90000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140d9b2c0
namespace f4m_140d9b2c0 {
class Actor;
class ActiveEffectList;
class BaseExtraList;
class BGSEncounterZone;
class BGSLoadFormBuffer;
class BGSLocationRefType;
class BSFixedString;
class ExtraDataList;
class NiPoint3;
class TESObjectCELL;
class bhkNPCollisionObject;
class TESObjectREFR;
class bhkWorld;
struct BSTDefaultScatterTable;

template <class Key, class Value, class Table>
class BSTHashMap;

enum PROCESS_TYPE {
    kNoProcess = -1,
    kHighProcess = 0,
    kMiddleHighProcess = 1,
    kMiddleLowProcess = 2,
    kLowProcess = 3
};

enum SIT_SLEEP_STATE { kNormal = 0, kPreserveSitSleepState = 9 };
enum ACTOR_LIFE_STATE { kAlive = 0, kDying = 1, kEssentialDown = 7 };

enum PackageType : unsigned char {
    kSleepPackage = 5,
    kActivatePackage = 0x15,
    kFleePackage = 0x17,
    kDoNothingPackage = 0x1c
};

class TESPackage {
public:
    bool IsInterruptPackage();

    unsigned char formAndPackageFlags[0x24];
    PackageType type;
};

extern unsigned int DAT_1438cce04;  // Inactive pointer handle value.

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int value;
};

template <class T, class Handle>
class BSPointerHandle {
public:
    BSPointerHandle() { handle.value = DAT_1438cce04; }
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}

    Handle handle;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* object);
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    unsigned int owner;
    unsigned int state;
};

template <class T>
struct ReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class BaseExtraList {
public:
    bool HasExtra(unsigned char extraType) const;

    unsigned char listStorage[0x18];
};

class ExtraDataList {
public:
    void SetBoneScaleMap(BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable>* scales);

    bool HasPowerArmor() {
        BSAutoLock<BSReadWriteLock, ReadLockPolicy> read(lock);
        return extraList.HasExtra(0xbb);
    }

    uint64_t intrusiveRefCount;
    BaseExtraList extraList;
    BSReadWriteLock lock;
};

class MagicTarget {
public:
    void Dispel(bool force);

    unsigned char effectStorage[0x18];
};

class ActorState;
struct ActorStateVTable {
    const void* earlierSlots[0x118 / sizeof(void*)];
    bool (*DoSetSitSleepState)(ActorState*, SIT_SLEEP_STATE);
};

class ActorState {
public:
    bool SetSitSleepState(SIT_SLEEP_STATE state) { return vtable->DoSetSitSleepState(this, state); }

    const ActorStateVTable* vtable;
    unsigned int movementFlags : 17;
    unsigned int lifeState : 4;
    unsigned int stateAndActionFlags : 11;
    unsigned int postureFlags;
};

class BGSEncounterZone {
public:
    unsigned char formAndZoneData[0x32];
    unsigned char zoneFlags;
};

class bhkCharacterController {
public:
    unsigned char controllerData[0x300];
    unsigned int flags;
};

struct NPCollisionVTable {
    const void* earlierSlots[0x170 / sizeof(void*)];
    void (*AddToWorld)(bhkNPCollisionObject*, bhkWorld&);
};

class bhkNPCollisionObject {
public:
    void AddToWorld(bhkWorld& world) { return vtable->AddToWorld(this, world); }

    const NPCollisionVTable* vtable;
};

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();

    unsigned char formHeader[0x10];
    unsigned int cellFlags;

    bool RequiresRepath() const { return (static_cast<unsigned char>(cellFlags >> 13) & 1) != 0; }
};

class AIProcess {
public:
    bool ActivateLastDoor(Actor* actor);
    void FinishDying(Actor* actor);
    void SetProcedureIndexRunning(int index);
    bhkCharacterController* GetCharController();
    bhkNPCollisionObject* GetPoseBound() const;
    void ClearMountDismountTimer();
    void ForceEquipmentWornQueue(Actor* actor);
    void MoveToMiddleLow();
    void ClearFurniture(Actor& actor, SIT_SLEEP_STATE state);
    bool CheckforNewPackage(Actor* actor, bool force);
    void SetLastTimeProcessed(float time, bool force);
    void CheckCachedValueFlags(Actor* actor);

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > FUN_140e75370();
    unsigned char processData[0x20];
    TESPackage* currentPackage;
    unsigned char evaluationData[0xb7];
    unsigned char processLevel;
};

class ProcessLists {
public:
    void RemoveReference(ActorHandle handle, PROCESS_TYPE level);
    void RemoveAliveActor(ActorHandle handle);
    void RemoveIdleChatterActorList(ActorHandle handle);
    void RemoveRandomDialogueActorList(ActorHandle handle);
    void AddReference(ActorHandle handle, PROCESS_TYPE level);
    void AddReferenceUnique(ActorHandle handle, PROCESS_TYPE level);
};

class Calendar {
public:
    unsigned int GetHoursPassed() const;
};

class BGSLocation {
public:
    static void SetRefMetaDataSeenTime(unsigned int formID, unsigned int seenTime);
};

class ActiveEffectList {
public:
    void Revert(BGSLoadFormBuffer* buffer);
};

class RefreshableObject {
public:
    void RefreshState();
};

class IMovementMotionDrivenControl {
public:
    virtual void ReservedSlot0();
    virtual void ReservedSlot1();
    virtual void SetMotionDriven();
};

class MovementControllerNPC : public RefreshableObject {
public:
    unsigned char baseController[0x128];
    IMovementMotionDrivenControl motionDrivenControl;
};

struct ActorVTable {
    const void* formAndReferenceSlots[0x308 / sizeof(void*)];
    void (*StopCurrentDialogue)(Actor*, bool);
    const void* referenceSlots[(0x600 - 0x310) / sizeof(void*)];
    bool (*IsDead)(const Actor*, bool);
    const void* actorSlots[(0x7f0 - 0x608) / sizeof(void*)];
    bool (*IsInCombat)(Actor*);
    const void* combatSlots[(0x828 - 0x7f8) / sizeof(void*)];
    void (*SetLifeState)(Actor*, ACTOR_LIFE_STATE);
};

class TESForm {
public:
    void SetHavokDeath(bool enabled);

protected:
    const ActorVTable* vtable;
    unsigned char formData[8];
    unsigned int formFlags;
    unsigned int formID;
    unsigned char formTypeData[8];
};

class TESObjectREFR : public TESForm {
public:
    bool HasLocationRefType(BGSLocationRefType* type) const;
    BGSEncounterZone* GetEncounterZone() const;
    bool GetRefRespawns() const;
    bool GetQuestObject() const;

protected:
    const void* referenceObjectVTable;
    unsigned int referenceCount;
    unsigned char referenceComponents[0x8c];
    TESObjectCELL* parentCell;
    unsigned char cellAndReferenceData[0x40];
    ExtraDataList* extraData;
    unsigned char referenceTail[8];
};

class Actor : public TESObjectREFR {
public:
    bool MovetoMiddleLow();
    void EndInterruptPackage(bool restorePrevious);
    void RemoveFarSkinObject();
    void InterruptCast(bool force);
    void UpdateVoiceTimer(bool clear);
    void DispelPermanentMagic(bool spells, bool perks, bool equipment, bool abilities, bool immediate);
    void UnloadPermanentMagic();
    void DoDeathStuff();
    ActorHandle GetActorHandle();
    void RestoreFullHealthAndConditions();
    void PreDeleteCachedActorValues();
    void HandleCombatProcessLevelChange(PROCESS_TYPE previous, PROCESS_TYPE current);
    void ClearMagicCasters();
    void ClearAnimationStates();

protected:
    void Repath(bool force);

private:
    PROCESS_TYPE GetProcessLevel() const {
        return currentProcess ? static_cast<PROCESS_TYPE>(currentProcess->processLevel) : kNoProcess;
    }

    ActorHandle MakeProcessListHandle() {
        if ((referenceCount & 0x3ff) == 0)
            return ActorHandle();
        return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(this);
    }

    bool NeedsProcessUpdate() const { return (static_cast<unsigned char>(processFlags >> 13) & 1) != 0; }

    MagicTarget magicTarget;
    ActorState actorState;
    unsigned char actorComponents[0x198];
    unsigned int processFlags;
    unsigned char actorData[0x2c];
    AIProcess* currentProcess;
    unsigned char targets[0x10];
    MovementControllerNPC* movementController;
    unsigned char runtimeData[0x6c];
    float voiceTimer;
    unsigned char animationAndCombatData[0xac];
    unsigned int transitionFlags;
    unsigned char transitionData[0x38];
    unsigned int lastSeenTime;
};

class PlayerCharacter : public Actor {
public:
    bool IsActorFollowingPlayer(Actor* actor);
};

class RefrInteraction {
public:
    static void Desync(const TESObjectREFR& reference, bool force);
};

namespace PowerArmor {
void HandleLeaveHigh(Actor& actor, PROCESS_TYPE newProcess);
}

struct ProcessTransitionState {
    unsigned char worldState[0x100d];
    bool suppressProcessUpdates;
};

extern bool RemoveSayToTopicInfoExtraData(ExtraDataList* extraData);
extern TESPackage* FUN_140e2a710(AIProcess* process);  // Effective package, including the interrupt package.
extern ActiveEffectList* FUN_140e73950(AIProcess* process);
extern float FUN_140d1dae0(const Calendar* calendar);
extern bool HasOptionalByteAt10Offset574(const unsigned char* const* process);
extern bool HasOptionalByteAt10Offset577(const unsigned char* const* process);

extern Calendar* DAT_1458d0ac0;
extern ProcessLists* DAT_1458cee98;
extern ProcessTransitionState* DAT_1458cf080;
extern PlayerCharacter* DAT_145aa4388;
__declspec(thread) extern unsigned int DAT_146a8c9c0;  // Current thread's memory context.

class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(unsigned int context) : savedContext(DAT_146a8c9c0) {
        DAT_146a8c9c0 = context;
    }

    ~ScopedMemoryContext() { DAT_146a8c9c0 = savedContext; }

private:
    unsigned int savedContext;
};

// src: reasoned from the actor process transition and registered name.
bool Actor::MovetoMiddleLow() {
    ScopedMemoryContext context(0x6f);
    actorState.SetSitSleepState(kNormal);
    if (currentProcess && currentProcess->processLevel == kMiddleLowProcess)
        return true;

    if (currentProcess && currentProcess->processLevel == kHighProcess) {
        vtable->StopCurrentDialogue(this, false);
        EndInterruptPackage(false);
        RemoveFarSkinObject();
        RemoveSayToTopicInfoExtraData(extraData);
        transitionFlags &= ~0x10u;
        if (extraData->HasPowerArmor())
            PowerArmor::HandleLeaveHigh(*this, kMiddleLowProcess);
    }

    if (static_cast<unsigned int>(GetProcessLevel()) <= kMiddleHighProcess) {
        lastSeenTime = DAT_1458d0ac0->GetHoursPassed();
        if (HasLocationRefType(0)) {
            unsigned int seenTime = lastSeenTime;
            BGSEncounterZone* zone = GetEncounterZone();
            if ((zone && (zone->zoneFlags & 1)) || !GetRefRespawns())
                seenTime = static_cast<unsigned int>(-1);
            BGSLocation::SetRefMetaDataSeenTime(formID, seenTime);
        }
    }

    if (currentProcess) {
        currentProcess->ActivateLastDoor(this);
        TESPackage* package = FUN_140e2a710(currentProcess);
        if (package &&
            ((package->type == kDoNothingPackage &&
              HasOptionalByteAt10Offset574(reinterpret_cast<const unsigned char* const*>(currentProcess))) ||
             package->type == kFleePackage)) {
            EndInterruptPackage(false);
        }
    }

    InterruptCast(false);
    if (!(0.0f >= voiceTimer))
        UpdateVoiceTimer(true);

    PROCESS_TYPE oldLevel = GetProcessLevel();
    DispelPermanentMagic(true, true, true, true, false);
    if (static_cast<unsigned int>(oldLevel) <= kMiddleHighProcess)
        UnloadPermanentMagic();
    magicTarget.Dispel(false);

    if (actorState.lifeState == kDying) {
        DoDeathStuff();
        currentProcess->FinishDying(this);
    } else if (vtable->IsDead(this, false) && GetProcessLevel() == kHighProcess) {
        SetHavokDeath(true);
    }

    DAT_1458cee98->RemoveReference(MakeProcessListHandle(), oldLevel);
    DAT_1458cee98->RemoveAliveActor(MakeProcessListHandle());
    DAT_1458cee98->RemoveIdleChatterActorList(MakeProcessListHandle());
    DAT_1458cee98->RemoveRandomDialogueActorList(MakeProcessListHandle());

    if (!DAT_1458cf080->suppressProcessUpdates && currentProcess && currentProcess->currentPackage &&
        currentProcess->currentPackage->type == kSleepPackage) {
        currentProcess->SetProcedureIndexRunning(0);
    }

    if (actorState.lifeState == kEssentialDown) {
        vtable->SetLifeState(this, kAlive);
        RestoreFullHealthAndConditions();
        transitionFlags &= ~0x40u;
        if (currentProcess) {
            bhkCharacterController* controller = currentProcess->GetCharController();
            if (controller)
                controller->flags &= ~0x08000000u;
        }
        if (parentCell) {
            bhkWorld* world = parentCell->GetHavokWorld();
            if (world && currentProcess) {
                bhkNPCollisionObject* poseBound = currentProcess->GetPoseBound();
                if (poseBound)
                    poseBound->AddToWorld(*world);
            }
        }
    }

    bool reevaluatePackage = currentProcess ?
        HasOptionalByteAt10Offset577(reinterpret_cast<const unsigned char* const*>(currentProcess)) : false;
    transitionFlags &= ~0x8u;
    if (GetProcessLevel() <= kMiddleHighProcess && GetProcessLevel() >= kHighProcess)
        currentProcess->ClearMountDismountTimer();
    RefrInteraction::Desync(*this, false);
    ActiveEffectList* effects = FUN_140e73950(currentProcess);
    if (effects)
        effects->Revert(0);

    PreDeleteCachedActorValues();
    currentProcess->ForceEquipmentWornQueue(this);
    currentProcess->MoveToMiddleLow();

    bool inCombat = vtable->IsInCombat(this);
    if (currentProcess && currentProcess->currentPackage && currentProcess->currentPackage->IsInterruptPackage() &&
        !inCombat && (!currentProcess || !currentProcess->currentPackage ||
                      currentProcess->currentPackage->type != kActivatePackage)) {
        EndInterruptPackage(false);
    }
    if (currentProcess && currentProcess->FUN_140e75370().handle.value != 0)
        currentProcess->ClearFurniture(*this, kPreserveSitSleepState);

    DAT_1458cee98->AddReference(MakeProcessListHandle(), kMiddleLowProcess);
    if (!inCombat && reevaluatePackage)
        currentProcess->CheckforNewPackage(this, false);

    if (DAT_1458cf080 && !DAT_1458cf080->suppressProcessUpdates) {
        if (reevaluatePackage)
            currentProcess->CheckforNewPackage(this, false);
        HandleCombatProcessLevelChange(oldLevel, kMiddleLowProcess);
        if (!inCombat && ((GetQuestObject() && NeedsProcessUpdate()) || DAT_145aa4388->IsActorFollowingPlayer(this))) {
            currentProcess->SetLastTimeProcessed(FUN_140d1dae0(DAT_1458d0ac0) - 1.0f, false);
            ProcessLists* processLists = DAT_1458cee98;
            processLists->AddReferenceUnique(GetActorHandle(), kMiddleLowProcess);
        }
        processFlags |= 1u << 13;
    }

    currentProcess->CheckCachedValueFlags(this);
    if (movementController) {
        movementController->RefreshState();
        movementController->motionDrivenControl.SetMotionDriven();
    }
    TESObjectCELL* cell = parentCell;
    if (oldLevel <= kMiddleHighProcess && cell && cell->RequiresRepath())
        Repath(true);
    ClearMagicCasters();
    ClearAnimationStates();
    extraData->SetBoneScaleMap(0);
    return true;
}
}   // namespace f4m_140d9b2c0

// @f4 0x140d9b9b0
namespace f4m_140d9b9b0 {
class Actor;
class TESObjectREFR;
class TESObjectCELL;
class bhkWorld;
class BSAnimationGraphManager;
class HandleManager;

enum PROCESS_TYPE {
    PROCESS_NONE = -1,
    PROCESS_HIGH,
    PROCESS_MIDDLE_HIGH,
    PROCESS_MIDDLE_LOW,
    PROCESS_LOW
};

enum SIT_SLEEP_STATE {
    NOT_SITTING_OR_SLEEPING = 0,
    IS_SITTING = 3,
    IS_SLEEPING = 7
};

enum ACTOR_LIFE_STATE {
    LIFE_ALIVE = 0,
    LIFE_DYING = 1,
    LIFE_BLEEDOUT = 7
};

enum PACKAGE_TYPE : uint8_t {
    PACKAGE_ALARM = 0x15,
    PACKAGE_TRESPASS = 0x17,
    PACKAGE_GET_UP = 0x1a,
    PACKAGE_DIALOGUE = 0x1c,
    PACKAGE_REACT_TO_DESTROYED_OBJECT = 0x20
};

extern unsigned int DAT_1438cce04;  // Empty reference handle.

// A handle identifies a reference without taking ownership of it.
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(DAT_1438cce04) {}

    unsigned int value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}

    const unsigned int& Value() const { return handle.value; }

private:
    Handle handle;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* object);
};

typedef BSPointerHandle<Actor> ActorHandle;
typedef BSPointerHandle<TESObjectREFR> ReferenceHandle;
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandles;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    enum { kReferenceCountMask = 0x3ff };
    long refCount;

    bool HasReferences() const { return (refCount & kReferenceCountMask) != 0; }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & kReferenceCountMask) == 0)
            DeleteThis();
    }
};

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();
    volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy>
class BSTSmartPointer {
public:
    BSTSmartPointer() : object(nullptr) {}
    ~BSTSmartPointer()
    {
        T* const graph = object;
        if (graph && _InterlockedDecrement(&graph->refCount) == 0)
            delete graph;
    }

private:
    T* object;
};

typedef BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> AnimationGraphPtr;

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const class BSFixedString&);
    virtual void EventSuccessfullyProcessed();
    virtual bool SetAnimationGraphManagerImpl(AnimationGraphPtr&);
    virtual bool GetAnimationGraphManagerImpl(AnimationGraphPtr&) const;
};

class AnimationFileManagerSingleton {
public:
    void CancelAllLoadingIdlesForGraphManager(const AnimationGraphPtr& graph);
};

class ExtraDataList {
public:
    bool HasExtra(unsigned char type) const;
};

class TESObjectCELL {
public:
    bool IsActorCellOwner(TESObjectREFR* reference);
    bhkWorld* GetHavokWorld();

    bool ShouldRepathOnLevelChange() const { return (formFlags >> 13) & 1; }

    char formHeader[0x10];
    unsigned int formFlags;
    char cellHeader[0x2c];
    uint8_t cellFlags;
    enum { kInterior = 1 };
};

class TESPackage {
public:
    bool GetIsCreated();

    char packageHeader[0x24];
    PACKAGE_TYPE type;
};

class ActorPackage {
public:
    bool IsRunning() const { return flags & 1; }
    bool EndsInOwnerCell() const { return (flags >> 9) & 1; }

    char packageHeader[8];
    TESPackage* package;
    char procedureData[0x14];
    unsigned int flags;
};

class bhkCharacterController {
public:
    char controllerData[0x300];
    unsigned int flags;
    enum { kEssentialDown = 1 << 27 };
};

class bhkNPCollisionObject;

struct NPCollisionFunctions {
    void (*otherFunctions[0x170 / 8])();
    void (*AddToWorld)(bhkNPCollisionObject*, bhkWorld*);
};

class bhkNPCollisionObject {
public:
    const NPCollisionFunctions* functions;
};

class AIProcess {
public:
    bool ActivateLastDoor(Actor* actor);
    TESPackage* FUN_140e2a710();  // Current interrupt package, falling back to the regular package.
    TESPackage* FUN_140e72bb0();  // Current interrupt package.
    void FinishDying(Actor* actor);
    void ProcessGetUpOneHour(Actor* actor);
    void ClearRunOncePackage(Actor& actor);
    void SetSitSleepState(Actor* actor, SIT_SLEEP_STATE state);
    void ClearKnockState(Actor& actor, bool force);
    bhkCharacterController* GetCharController();
    bhkNPCollisionObject* GetPoseBound() const;
    ActorPackage* GetActorPackageThatIsRunning();
    void MoveToMiddleHigh();
    bool FUN_140e2adb0();  // Whether the current process requests weapon drawing.
    bool CheckforNewPackage(Actor* actor, bool force);
    void SetLastTimeProcessed(float time, bool resetElapsedTime);
    ReferenceHandle FUN_140e2a230();  // Reference targeted by the trespass package.
    void CheckCachedValueFlags(Actor* actor);

    ActorPackage* GetRegularPackage()
    {
        return currentPackage.package ? &currentPackage : nullptr;
    }

    class LowProcessData* low;
    class MiddleHighProcessData* middleHigh;
    class HighProcessData* high;
    ActorPackage currentPackage;
    char processData[0x9f];
    uint8_t processLevel;
};

class ActorState;

struct ActorStateFunctions {
    void (*otherFunctions[0x118 / 8])();
    bool (*SetSitSleepState)(ActorState*, SIT_SLEEP_STATE);
    SIT_SLEEP_STATE (*GetSitSleepState)(const ActorState*);
};

class ActorState {
public:
    const ActorStateFunctions* functions;
    unsigned int otherFlags : 17;
    unsigned int lifeState : 4;
    unsigned int flags2;
};

struct ActorFunctions {
    void (*beforeDialogue[0x308 / 8])();
    void (*StopCurrentDialogue)(Actor*, bool);
    void (*beforeDeath[(0x600 - 0x310) / 8])();
    bool (*IsDead)(const Actor*, bool);
    void (*beforeDraw[(0x648 - 0x608) / 8])();
    void (*DrawWeaponMagicHands)(Actor*, bool);
    void (*beforeCombat[(0x7f0 - 0x650) / 8])();
    bool (*HasActiveCombatController)(Actor*);
    void (*beforeLifeState[(0x828 - 0x7f8) / 8])();
    void (*SetLifeState)(Actor*, ACTOR_LIFE_STATE);
};

class TESForm {
public:
    void SetHavokDeath(bool dead);

    const ActorFunctions* functions;
    char formData[0x12];
    uint8_t formType;
    enum { kActorReference = 0x41 };
};

class TESObjectREFR : public TESForm {
public:
    bool GetQuestObject() const;

    BSHandleRefObject handleRefObject;
    char eventSinks[0x18];
    IAnimationGraphManagerHolder animationGraphHolder;
    char referenceData[0x68];
    TESObjectCELL* parentCell;
    char rotationData[0x10];
    NiPoint3 position;
    char objectData[0x24];
    ExtraDataList* extraList;
    char loadedData[8];
};

struct SmartPtr_14000ac90 {
    SmartPtr_14000ac90() : reference(nullptr) {}

    TESObjectREFR* reference;
};

bool ResolveHandle_14000ac90(const unsigned int* handle, SmartPtr_14000ac90& result);

class ScopedReference {
public:
    explicit ScopedReference(const ReferenceHandle& handle) : pointer(Resolve(handle)) {}
    ~ScopedReference()
    {
        if (pointer)
            pointer->handleRefObject.DecRefCount();
    }

    TESObjectREFR* get() const { return pointer; }

private:
    static TESObjectREFR* Resolve(const ReferenceHandle& handle)
    {
        SmartPtr_14000ac90 resolved;
        ResolveHandle_14000ac90(&handle.Value(), resolved);
        return resolved.reference;
    }

    TESObjectREFR* const pointer;
};

class IMovementMotionDrivenControl {
public:
    virtual ~IMovementMotionDrivenControl();
    virtual void SetAnimationDriven();
    virtual void SetMotionDriven();
};

class RefreshableObject {
public:
    void RefreshState();

    char movementController[0x128];
    IMovementMotionDrivenControl motionControl;
};

class Actor : public TESObjectREFR {
public:
    bool MovetoMiddleHigh();
    void EndInterruptPackage(bool reset);
    void RemoveFarSkinObject();
    void UpdateVoiceTimer(bool force);
    void DoDeathStuff();
    void SetEssentialDown(bool down);
    void PostReanimate();
    void RestoreFullHealthAndConditions();
    bool IsFollowing(Actor* target);
    void HandleCombatProcessLevelChange(PROCESS_TYPE oldLevel, PROCESS_TYPE newLevel);
    ActorHandle GetActorHandle();
    bool IsProcessingTresPassAlarm();

private:
    PROCESS_TYPE GetCurrentProcessLevel() const
    {
        return currentProcess ? static_cast<PROCESS_TYPE>(currentProcess->processLevel) : PROCESS_NONE;
    }

    bool IsRunningPackageType(PACKAGE_TYPE type) const
    {
        const TESPackage* package = currentProcess ? currentProcess->currentPackage.package : nullptr;
        return package && package->type == type;
    }

    TESPackage* GetRunningPackage() const
    {
        TESPackage* package = nullptr;
        if (currentProcess)
            package = currentProcess->FUN_140e2a710();
        return package;
    }

    bool ShouldKeepAlarmPackage() const { return (processFlags >> kKeepAlarmPackageBit) & 1; }
    bool HasChangedProcess() const { return (processFlags >> kHasChangedProcessBit) & 1; }
    bool ShouldKeepTrespassPackage() const { return (actorFlags >> kKeepTrespassPackageBit) & 1; }

    ActorHandle MakeActorHandle()
    {
        if (!handleRefObject.HasReferences())
            return ActorHandle();
        return ActorHandles::CreateHandle(this);
    }

protected:
    void Repath(bool force);

private:
    char magicTarget[0x18];
    ActorState actorState;
    char actorComponents[0x198];
    unsigned int processFlags;
    char actorRuntimeData[0x2c];
    AIProcess* currentProcess;
    char actorProcessData[0x10];
    RefreshableObject* movementController;
    char actorTimers[0x6c];
    float voiceTimer;
    char moreActorData[0xac];
    unsigned int actorFlags;
    char positionData[0x38];
    unsigned int hoursLastSeen;

    enum {
        kHighDialogue = 1 << 4,
        kEssentialDown = 1 << 6,
        kKeepTrespassPackageBit = 12,
        kHasChangedProcessBit = 13,
        kKeepAlarmPackageBit = 30
    };
};

class PlayerCharacter : public Actor {
public:
    bool IsActorFollowingEscortingPlayer(Actor* actor);
};

class ProcessLists {
public:
    void RemoveReference(ActorHandle actor, PROCESS_TYPE level);
    void RemoveAliveActor(ActorHandle actor);
    void RemoveIdleChatterActorList(ActorHandle actor);
    void RemoveRandomDialogueActorList(ActorHandle actor);
    void AddReference(ActorHandle actor, PROCESS_TYPE level);
    void AddReferenceUnique(ActorHandle actor, PROCESS_TYPE level);
};

class TESDataHandler {
public:
    typedef bool (*ReferenceCallback)(TESObjectREFR*, __int64);
    void EnumReferencesCloseToPoint(TESObjectCELL* cell, const NiPoint3& center, float radius,
                                    const NiPoint3& otherCenter, float otherRadius,
                                    ReferenceCallback callback, __int64 context);

    char runtimeData[0x100d];
    bool updatingForms;
};

class TES {
public:
    char worldData[0x360];
    unsigned int worldFlags;

    bool IsChangingCell() const { return (worldFlags >> 1) & 1; }
};

class Calendar {
public:
    float FUN_140d1dae0() const;  // Current game time in days.
};

namespace PowerArmor {
void HandleLeaveHigh(Actor& actor, PROCESS_TYPE newLevel);
}

namespace AIProcessUtils {
bool LockDoorsatLocation(TESObjectREFR* reference, __int64 context);
}

bool RemoveSayToTopicInfoExtraData(ExtraDataList* list);
bool HasOptionalByteAt10Offset574(const unsigned char* const* process);
bool HasOptionalByteAt10Offset577(const unsigned char* const* process);
unsigned int* AIProcess_GetCurrentFurnitureHandle(void* process, unsigned int* handle);

extern ProcessLists* DAT_1458cee98;
extern AnimationFileManagerSingleton* DAT_1459db6a8;
extern PlayerCharacter* DAT_145aa4388;
extern TESDataHandler* DAT_1458cf080;
extern TES* DAT_145a73360;
extern Calendar* DAT_1458d0ac0;

enum ThreadTask { kMoveToMiddleHigh = 110 };

extern __declspec(thread) int DAT_146a8c9c0;

class ScopedThreadTask {
public:
    explicit ScopedThreadTask(ThreadTask task) : previousTask(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = task;
    }
    ~ScopedThreadTask() { DAT_146a8c9c0 = previousTask; }

private:
    int previousTask;
};

// src: mapped game symbol
bool Actor::MovetoMiddleHigh()
{
    const ScopedThreadTask threadTask(kMoveToMiddleHigh);
    if (!currentProcess)
        return true;
    const PROCESS_TYPE startLevel = static_cast<PROCESS_TYPE>(currentProcess->processLevel);
    if (startLevel == PROCESS_MIDDLE_HIGH)
        return true;

    if (startLevel == PROCESS_HIGH) {
        functions->StopCurrentDialogue(this, false);
        EndInterruptPackage(false);
        RemoveFarSkinObject();
        RemoveSayToTopicInfoExtraData(extraList);
        actorFlags &= ~kHighDialogue;
        if (extraList->HasExtra(0xbb))
            PowerArmor::HandleLeaveHigh(*this, PROCESS_MIDDLE_HIGH);
    }

    currentProcess->ActivateLastDoor(this);
    TESPackage* package = currentProcess->FUN_140e2a710();
    if (package && package->type == PACKAGE_GET_UP)
        package = currentProcess->currentPackage.package;
    if (package &&
        ((package->type == PACKAGE_DIALOGUE && HasOptionalByteAt10Offset574(
             reinterpret_cast<const unsigned char* const*>(currentProcess))) ||
         package->type == PACKAGE_TRESPASS || package->type == PACKAGE_REACT_TO_DESTROYED_OBJECT))
        EndInterruptPackage(false);

    if (!(0.0f >= voiceTimer))
        UpdateVoiceTimer(true);

    TESPackage* interruptPackage = currentProcess ? currentProcess->FUN_140e72bb0() : nullptr;
    if (interruptPackage && interruptPackage->GetIsCreated()) {
        const ActorPackage* regularPackage = currentProcess->GetRegularPackage();
        if (regularPackage) {
            if (!IsRunningPackageType(PACKAGE_ALARM) &&
                regularPackage->EndsInOwnerCell() && regularPackage->IsRunning() &&
                parentCell && parentCell->IsActorCellOwner(this))
                EndInterruptPackage(false);
        } else if (IsRunningPackageType(PACKAGE_ALARM) && !ShouldKeepAlarmPackage() &&
                   !(DAT_145aa4388->parentCell->cellFlags & TESObjectCELL::kInterior)) {
            EndInterruptPackage(false);
        }
    }

    const PROCESS_TYPE oldLevel = GetCurrentProcessLevel();
    if (actorState.lifeState == LIFE_DYING) {
        DoDeathStuff();
        currentProcess->FinishDying(this);
    } else if (functions->IsDead(this, true) && GetCurrentProcessLevel() == PROCESS_HIGH) {
        SetHavokDeath(true);
    } else if (actorState.lifeState == LIFE_BLEEDOUT) {
        SetEssentialDown(false);
    }

    hoursLastSeen = 0;
    if (functions->IsDead(this, true))
        PostReanimate();

    const SIT_SLEEP_STATE sitSleep = actorState.functions->GetSitSleepState(&actorState);
    if (sitSleep != NOT_SITTING_OR_SLEEPING) {
        unsigned int furniture;
        if ((sitSleep != IS_SITTING && sitSleep != IS_SLEEPING &&
             *AIProcess_GetCurrentFurnitureHandle(currentProcess, &furniture) != 0) ||
            (GetRunningPackage() && GetRunningPackage()->type == PACKAGE_GET_UP)) {
            currentProcess->ProcessGetUpOneHour(this);
            currentProcess->ClearRunOncePackage(*this);
        }
        unsigned int occupiedFurniture;
        if (sitSleep != IS_SITTING && sitSleep != IS_SLEEPING &&
            *AIProcess_GetCurrentFurnitureHandle(currentProcess, &occupiedFurniture) == 0) {
            currentProcess->SetSitSleepState(this, NOT_SITTING_OR_SLEEPING);
            actorState.functions->SetSitSleepState(&actorState, NOT_SITTING_OR_SLEEPING);
        }
    }
    currentProcess->ClearKnockState(*this, false);

    AnimationGraphPtr animationGraph;
    if (animationGraphHolder.GetAnimationGraphManagerImpl(animationGraph))
        DAT_1459db6a8->CancelAllLoadingIdlesForGraphManager(animationGraph);

    DAT_1458cee98->RemoveReference(MakeActorHandle(), oldLevel);
    DAT_1458cee98->RemoveAliveActor(MakeActorHandle());
    DAT_1458cee98->RemoveIdleChatterActorList(MakeActorHandle());
    DAT_1458cee98->RemoveRandomDialogueActorList(MakeActorHandle());

    if (actorState.lifeState == LIFE_BLEEDOUT) {
        functions->SetLifeState(this, LIFE_ALIVE);
        RestoreFullHealthAndConditions();
        actorFlags &= ~kEssentialDown;
        if (currentProcess) {
            if (bhkCharacterController* controller = currentProcess->GetCharController())
                controller->flags &= ~bhkCharacterController::kEssentialDown;
        }
        if (parentCell) {
            if (bhkWorld* world = parentCell->GetHavokWorld()) {
                if (currentProcess) {
                    if (bhkNPCollisionObject* bound = currentProcess->GetPoseBound())
                        bound->functions->AddToWorld(bound, world);
                }
            }
        }
    }

    if (currentProcess->GetActorPackageThatIsRunning())
        IsFollowing(DAT_145aa4388);

    const bool reevaluatePackage = currentProcess
        ? HasOptionalByteAt10Offset577(reinterpret_cast<const unsigned char* const*>(currentProcess))
        : false;
    currentProcess->MoveToMiddleHigh();
    if (currentProcess->FUN_140e2adb0())
        functions->DrawWeaponMagicHands(this, true);
    DAT_1458cee98->AddReference(MakeActorHandle(), PROCESS_MIDDLE_HIGH);

    if (DAT_1458cf080 && !DAT_1458cf080->updatingForms && !DAT_145a73360->IsChangingCell()) {
        if (reevaluatePackage)
            currentProcess->CheckforNewPackage(this, false);

        HandleCombatProcessLevelChange(oldLevel, PROCESS_MIDDLE_HIGH);
        if (!functions->HasActiveCombatController(this) &&
            (DAT_145aa4388->IsActorFollowingEscortingPlayer(this) ||
             (GetQuestObject() && HasChangedProcess()))) {
            currentProcess->SetLastTimeProcessed(DAT_1458d0ac0->FUN_140d1dae0() - 1.0f, false);
            ProcessLists* const processLists = DAT_1458cee98;
            processLists->AddReferenceUnique(GetActorHandle(), PROCESS_MIDDLE_HIGH);
        }
        processFlags |= 1u << kHasChangedProcessBit;

        if (IsProcessingTresPassAlarm()) {
            const ScopedReference target(currentProcess->FUN_140e2a230());
            if (TESObjectREFR* reference = target.get()) {
                Actor* alarmTarget = reference->formType == TESForm::kActorReference
                    ? static_cast<Actor*>(reference)
                    : nullptr;
                if (alarmTarget && !alarmTarget->ShouldKeepTrespassPackage()) {
                    EndInterruptPackage(false);
                    const float radius = 5000.0f;
                    DAT_1458cf080->EnumReferencesCloseToPoint(parentCell, position, radius, position, radius,
                        AIProcessUtils::LockDoorsatLocation, reinterpret_cast<__int64>(this));
                }
            }
        }
    }

    currentProcess->CheckCachedValueFlags(this);
    if (movementController) {
        movementController->RefreshState();
        movementController->motionControl.SetMotionDriven();
    }

    TESObjectCELL* cell = parentCell;
    if (oldLevel > PROCESS_MIDDLE_HIGH && cell && cell->ShouldRepathOnLevelChange())
        Repath(true);
    return true;
}
}   // namespace f4m_140d9b9b0
