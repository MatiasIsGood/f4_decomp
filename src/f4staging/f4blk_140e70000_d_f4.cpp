// src/f4staging/f4blk_140e70000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x140e7d130
namespace f4m_140e7d130 {
class Actor;
class AIProcess;
class Calendar;
class NiAVObject;
class PackageTarget;
class TESObjectREFR;
class TESPackage;
class TESWorldSpace;
class HandleManager;
struct ObjectstoAcquire;
struct Owner_140e33e70;

enum IO_TASK_PRIORITY : int;
enum SIT_SLEEP_STATE { kNotSittingOrSleeping = 0 };

class TESObjectCELL {
public:
    enum LoadState { kAttached = 4 };

    bool IsInterior() const { return (cellFlags & 1) != 0; }

    char cellData[0x40];
    unsigned short cellFlags;
    char cellStateData[2];
    unsigned char loadState;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR {
public:
    enum { kActor = 0x41 };

    NiAVObject* Get3D() const { return dispatch->get3D(this); }
    void Set3D(NiAVObject* object, bool update) { dispatch->set3D(this, object, update); }
    bool IsDeleted() const { return deleted; }
    bool IsDisabled() const { return disabled; }
    void DecRefCount() { handleRef.DecRefCount(); }

    TESWorldSpace* GetWorldspace();
    float GetDistanceSqFromReference(const TESObjectREFR*, bool, bool, bool) const;
    static void MoveRefToNewSpace(TESObjectREFR*, TESObjectCELL*, TESWorldSpace*);

protected:
    struct Dispatch {
        void* beforeSet3D[0x440 / sizeof(void*)];
        void (*set3D)(TESObjectREFR*, NiAVObject*, bool);
        void* beforeGet3D[(0x460 - 0x448) / sizeof(void*)];
        NiAVObject* (*get3D)(const TESObjectREFR*);
        void* beforeSetPosition[(0x650 - 0x468) / sizeof(void*)];
        void (*setPosition)(TESObjectREFR*, const NiPoint3&, bool);
        void* killDying;
        void (*resurrect)(Actor*, bool, bool);
    };

    const Dispatch* dispatch;
    const void* sourceFiles;
    unsigned int : 5;
    unsigned int deleted : 1;
    unsigned int : 5;
    unsigned int disabled : 1;
    unsigned int : 20;
    char formIdentity[0xc];
    BSHandleRefObject handleRef;
    char referenceData[0x88];

public:
    TESObjectCELL* parentCell;
    NiPoint3 rotation;
    float rotationAlignment;
    NiPoint3 position;
    char referenceTail[0x34];
};

static_assert(sizeof(TESObjectREFR) == 0x110, "Reference layout");

// The handle manager writes one owning pointer into its output slot.
template <class T>
class NiPointer {
public:
    NiPointer() : pointer(nullptr) {}
    T* get() const { return pointer; }

private:
    NiPointer(const NiPointer&);
    NiPointer& operator=(const NiPointer&);
    T* pointer;
};

class ResolvedReference {
public:
    explicit ResolvedReference(TESObjectREFR* value) : pointer(value) {}
    ~ResolvedReference() { if (pointer) pointer->DecRefCount(); }

    TESObjectREFR* get() const { return pointer; }
    TESObjectREFR* operator->() const { return pointer; }

private:
    ResolvedReference(const ResolvedReference&);
    ResolvedReference& operator=(const ResolvedReference&);

    TESObjectREFR* pointer;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
protected:
    unsigned int bits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    bool HasValue() const { return this->bits != 0; }
    const unsigned int* GetUntypedHandle() const { return &this->bits; }
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
struct SmartPtr_14000ac90 {
    TESObjectREFR* pointer;
};
bool ResolveHandle_14000ac90(const unsigned int*, SmartPtr_14000ac90&);

inline void ResolveCurrentTarget(const ObjectRefHandle& handle, SmartPtr_14000ac90& result)
{
    result.pointer = nullptr;
    ResolveHandle_14000ac90(handle.GetUntypedHandle(), result);
}

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& result);
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefrHandleManager;

class ActorState {
public:
    enum LifeState { kUnconscious = 3, kRecycle = 5 };

    LifeState GetLifeState() const { return static_cast<LifeState>(lifeState); }
    SIT_SLEEP_STATE GetSitSleepState() const { return dispatch->getSitSleepState(this); }

private:
    struct Dispatch {
        void* beforeGetSitSleepState[0x120 / sizeof(void*)];
        SIT_SLEEP_STATE (*getSitSleepState)(const ActorState*);
    };

    const Dispatch* dispatch;
    unsigned int : 17;
    unsigned int lifeState : 4;
    unsigned int : 11;
    unsigned int actionFlags;
};

class Actor : public TESObjectREFR {
public:
    ObjectRefHandle GetCurrentTarget();
    void SetCurrentTarget(TESObjectREFR*);
    void AlertAccompanyToPackageChange();
    TESPackage* GetCurrentPackage() const;
    void SetRunOnceExtraPackage(TESPackage*, char);

    void SetPosition(const NiPoint3& point, bool update) { dispatch->setPosition(this, point, update); }
    void Resurrect(bool resetInventory, bool attach3D) { dispatch->resurrect(this, resetInventory, attach3D); }

    char magicTargetData[0x18];
    ActorState actorState;
    char actorData[0x1c8];
    AIProcess* currentProcess;
};

class TES {
public:
    bool IsCellLoaded(TESObjectCELL*, bool);
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL*, NiPoint3*);
};

class ModelLoader {
public:
    void QueueReference(TESObjectREFR*, IO_TASK_PRIORITY, bool);
};

class PlayerCharacter : public Actor {
public:
    bool IsPlayerFollower(Actor*);
    int GetNumberOfFollowers();
};

class PackageTarget {
public:
    int GetTargValue() const;
};

struct PackageSchedule {
    char dateAndTime[8];
    int duration;
};

class TESUseWeaponPackageData {
public:
    void* dispatch;
    bool repeat;
};

enum PROCEDURE {
    kTravel = 0,
    kActivate = 2,
    kAcquire = 3,
    kEat = 5,
    kFollow = 6,
    kEscort = 7,
    kAlarm = 8,
    kFlee = 9,
    kDialogue = 11,
    kTravelToTarget = 12,
    kActivateTarget = 13,
    kPursue = 14,
    kStartEscort = 16,
    kGetUp = 21,
    kNotify = 25,
    kFollowWithoutAdvance = 26,
    kUseItem = 27,
    kAmbushWait = 29,
    kFleeNonCombat = 33,
    kRemoveWorn = 34,
    kAvoidArea = 38,
    kAdvanceTwice = 40,
    kDialogueActivate = 48,
    kUseItemAtTarget = 49,
    kMovementBlocked = 50,
    kCustom = 52,
    kLand = 53,
    kDone = 55,
};

enum PACKAGE_PROCEDURE_TYPE {
    kNoProcedureType = -1,
    kCustomProcedureType = 33,
    kUseWeaponProcedureType = 36,
    kCustomInterruptProcedureType = 46,
    kCustomProcedureType48 = 48,
    kCustomProcedureType49 = 49,
};

class TESPackage {
public:
    enum PackageType { kFollowPackage = 1, kEatPackage = 3, kSleepPackage = 4, kTravelPackage = 6 };
    enum PackageFlag { kWaiting = 1 << 16 };

    bool IsWaiting() const { return (packageFlags & kWaiting) != 0; }
    const PackageTarget* GetPackageTarget() const { return target; }
    PackageSchedule* GetSchedule() { return &schedule; }
    bool IsActorAtLocation(Actor* actor, bool testFullDistance, float radius, bool checkCell)
    {
        return dispatch->isActorAtLocation(this, actor, testFullDistance, radius, checkCell);
    }

    bool GetIsCreated();
    bool IsInterruptPackage();
    bool GetOncePerDay();
    void SetWaiting(bool);

    struct Dispatch {
        void* beforeIsActorAtLocation[0x250 / sizeof(void*)];
        bool (*isActorAtLocation)(TESPackage*, Actor*, bool, float, bool);
    };

    const Dispatch* dispatch;
    char formData[0x18];
    unsigned int packageFlags;
    unsigned char packageType;
    char packageData[0x1b];
    PackageTarget* target;
    char beforeSchedule[8];
    PackageSchedule schedule;
    char procedureData[0x64];
    PACKAGE_PROCEDURE_TYPE procedureType;
};

class ActorPackage {
public:
    void Clear(Actor&);
    TESPackage* GetPackage() const { return package; }

    BSSpinLock lock;
    TESPackage* package;
    char runtimeState[0x38];
};

struct MiddleHighProcessData {
    char beforeInterruptPackage[0x60];
    ActorPackage interruptPackage;
    char beforeFurnitureState[0x496 - 0xa8];
    unsigned short furnitureState;
};

extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class MemoryManager {
    friend class AIProcess;

protected:
    static void UpdateInitState(char*, unsigned int*);

public:
    void Deallocate(void*, bool);
};

extern TES* DAT_145aa4288;
extern ModelLoader* DAT_1458cee90;
extern PlayerCharacter* DAT_145aa4388;
extern Calendar* DAT_1458d0ac0;
extern float DAT_145b5b6d0;
extern "C" const float DAT_142c4b1f0;
extern const PROCEDURE* const DAT_143797790[];
extern SettingT<GameSettingCollection> fAIEscortWaitDistanceInterior;
extern SettingT<GameSettingCollection> fAIEscortWaitDistanceExterior;
extern SettingT<GameSettingCollection> iNumberActorsAllowedToFollowPlayer;

extern "C" TESPackage* FUN_140e2a710(AIProcess*); // Get the effective package, including an interrupt package.
extern "C" bool FUN_140daf7c0(const Actor*); // Query whether the actor's pathing is complete.
extern "C" bool FUN_140daf7e0(const Actor*); // Query the actor mover's active path state.
extern "C" TESUseWeaponPackageData* FUN_14071b670(TESPackage*); // Get existing use-weapon package data.
extern "C" char FUN_140d1dac0(const Calendar*); // Day of the month.
extern "C" void FUN_140e34610(BSSimpleList<ObjectstoAcquire*>*, ObjectstoAcquire* const&,
                             void (*)(BSSimpleList<ObjectstoAcquire*>*, void*), void*); // BSSimpleList::Remove
extern "C" void FUN_1400b4b70(BSSimpleList<TESObjectREFR*>*,
                             void (*)(BSSimpleList<TESObjectREFR*>*, void*), void*); // BSSimpleList::RemoveAll
Owner_140e33e70* ReleaseOwner(Owner_140e33e70*, unsigned int);
void SetByteBitAtDEMask20(unsigned char*, bool);

class AIProcess {
public:
    bool CheckforNewPackage(Actor*, bool);
    void ClearCurrentDataforProcess(Actor*);
    TESObjectREFR* SetLocationForPackage(Actor*, bool);
    void ResetTarget(Actor*);
    void UpdateTimers(Actor&, float);
    bool CanProcessPackage(Actor*, TESPackage*) const;
    int GetProcedureIndexRunning() const;
    void ProcessTravel(Actor*, bool, bool, int, bool);
    void AddToProcedureIndexRunning(Actor*, int);
    void ProcessRemoveWorn(Actor*, bool);
    bool SetTargetForPackage(Actor*);
    void CreateFollowforEscort(Actor*, TESPackage*);
    bool ProcessGetUp(Actor*);
    void ProcessFollow(Actor*, bool, int, bool);
    void ProcessPursue(Actor*, int);
    void ProcessFlee(Actor*);
    bool IsPackageDoneOnce() const;
    void PackageDone(Actor*, TESPackage*);
    void SetCurrentActionComplete(bool);
    void ClearCurrentPackage(Actor&);
    void ClearTarget();
    void SetEvalTimer(float);
    void SetProcedureEvalTimer(float);
    void SetupNewPackage();
    void ComputeLastTimeProcessed();
    void HandleExtraArrow3DUpdate(Actor*, bool);

private:
    void UpdateMiddleHigh(Actor*);
    void UpdateAnimGraphEventTimeout(Actor&, float);
    void ProcessAvoidArea_Low(Actor*);
    bool ProcessActivate_MiddleHigh(Actor*, bool);
    void ProcessLand_Low(Actor*);
    void ProcessAmbushWait_Low(Actor*);
    void ProcessNotify(Actor*);
    void ProcessFleeNonCombat_MiddleHigh(Actor*);
    void ProcessAcquire_MiddleHigh(Actor*);
    bool ProcessUseItem_Low_Generic(Actor*);
    void ProcessFollow_MiddleHigh(Actor*, bool, int);
    void ProcessEat_MiddleHigh(Actor&);
    void ProcessEscort_MiddleHigh(Actor*);
    void ProcessDialogue_MiddleHigh(Actor*);
    bool ProcessDialogueActivate_MiddleHigh(Actor*);
    void ProcessAlarm_MiddleHigh(Actor*);
    void ProcessCustom(Actor*, bool, bool, float);
    void ProcessMovementBlocked(Actor*);

    void* middleLow;
    MiddleHighProcessData* middleHigh;
    void* high;
    ActorPackage currentPackage;
    char packageData[8];
    BSSimpleList<ObjectstoAcquire*> objectsToAcquire;
    BSSimpleList<TESObjectREFR*> acquiredReferences;
    Owner_140e33e70* activationData;
    char processData[0x2c];
    ObjectRefHandle packageTarget;
};

// src: PC_PDB_2019 0x140e7d130
void AIProcess::UpdateMiddleHigh(Actor* actor)
{
    if (!actor)
        return;
    if (!actor->Get3D() || actor->IsDeleted() || actor->IsDisabled() || !actor->parentCell ||
        actor->parentCell->loadState != TESObjectCELL::kAttached || actor->actorState.GetLifeState() == ActorState::kUnconscious) {
        ComputeLastTimeProcessed();
        return;
    }

    if (actor->actorState.GetLifeState() == ActorState::kRecycle) {
        SmartPtr_14000ac90 resolvedTarget;
        ResolveCurrentTarget(actor->GetCurrentTarget(), resolvedTarget);
        actor->SetCurrentTarget(nullptr);
        const ResolvedReference target(resolvedTarget.pointer);
        if (target.get()) {
            actor->SetPosition(target->position, true);
            TESObjectCELL* targetCell = target->parentCell;
            TESWorldSpace* targetWorld = target->GetWorldspace();
            TESObjectREFR::MoveRefToNewSpace(actor, targetCell, targetWorld);
        }
        actor->Resurrect(true, true);
        if (middleHigh)
            middleHigh->furnitureState = 0;
        TESObjectCELL* cell = actor->parentCell;
        if (cell && DAT_145aa4288->IsCellLoaded(cell, false)) {
            actor->Set3D(nullptr, true);
            ModelLoader* loader = DAT_1458cee90;
            loader->QueueReference(actor, DAT_145aa4288->GetCellPriority(cell, nullptr), false);
        }
        return;
    }

    const bool changedPackage = CheckforNewPackage(actor, false);
    TESPackage* package = FUN_140e2a710(this);
    if (changedPackage || (!package && !FUN_140daf7c0(actor)))
        ClearCurrentDataforProcess(actor);
    package = FUN_140e2a710(this);
    ResetTarget(actor);
    if (changedPackage) {
        actor->AlertAccompanyToPackageChange();
        SetLocationForPackage(actor, false);
    }
    UpdateTimers(*actor, DAT_145b5b6d0);
    UpdateAnimGraphEventTimeout(*actor, DAT_145b5b6d0);

    if (package && package->procedureType != kNoProcedureType && !package->IsWaiting() && CanProcessPackage(actor, package)) {
        const PACKAGE_PROCEDURE_TYPE procedureType = package->procedureType;
        const int procedureIndex = GetProcedureIndexRunning();
        switch (DAT_143797790[procedureType][procedureIndex]) {
        case kTravel:
            ProcessTravel(actor, changedPackage, true, TESObjectREFR::kActor, false);
            break;
        case kAvoidArea:
            ProcessAvoidArea_Low(actor);
            break;
        case kActivate:
            ProcessActivate_MiddleHigh(actor, true);
            break;
        case kAdvanceTwice:
            AddToProcedureIndexRunning(actor, 2);
            break;
        case kLand:
            ProcessLand_Low(actor);
            break;
        case kAmbushWait:
            ProcessAmbushWait_Low(actor);
            break;
        case kNotify:
            ProcessNotify(actor);
            break;
        case kRemoveWorn:
            ProcessRemoveWorn(actor, true);
            break;
        case kFleeNonCombat:
            ProcessFleeNonCombat_MiddleHigh(actor);
            break;
        case kAcquire:
            ProcessAcquire_MiddleHigh(actor);
            break;
        case kUseItem:
        case kUseItemAtTarget:
            ProcessUseItem_Low_Generic(actor);
            break;
        case kFollowWithoutAdvance:
            ProcessFollow_MiddleHigh(actor, true, -1);
            break;
        case kStartEscort: {
            if (!packageTarget.HasValue()) {
                SetTargetForPackage(actor);
                if (!packageTarget.HasValue()) {
                    AddToProcedureIndexRunning(actor, 1);
                    FUN_140daf7c0(actor);
                }
            }
            NiPointer<TESObjectREFR> resolvedTarget;
            RefrHandleManager::GetSmartPointer(packageTarget, resolvedTarget);
            const ResolvedReference target(resolvedTarget.get());
            if (target.get() != DAT_145aa4388)
                CreateFollowforEscort(actor, package);
            AddToProcedureIndexRunning(actor, 1);
            break;
        }
        case kTravelToTarget: {
            NiPointer<TESObjectREFR> resolvedTarget;
            RefrHandleManager::GetSmartPointer(packageTarget, resolvedTarget);
            TESObjectREFR* targetRef = resolvedTarget.get();
            if (!targetRef) {
                SetTargetForPackage(actor);
                RefrHandleManager::GetSmartPointer(packageTarget, resolvedTarget);
                targetRef = resolvedTarget.get();
            }
            const ResolvedReference target(targetRef);
            if (!target.get() || target->IsDeleted())
                AddToProcedureIndexRunning(actor, 1);
            if (!package->IsWaiting()) {
                if (actor->GetCurrentPackage()->packageType == TESPackage::kFollowPackage) {
                    const PackageTarget* followTarget = currentPackage.GetPackage()->GetPackageTarget();
                    const float radius = static_cast<float>(followTarget->GetTargValue());
                    const float distanceSquared = actor->GetDistanceSqFromReference(target.get(), false, false, true);
                    if (!(distanceSquared > radius * radius))
                        AddToProcedureIndexRunning(actor, 1);
                } else {
                    int targetDistance = package->target->GetTargValue();
                    if (targetDistance <= 0)
                        targetDistance = 200;
                    const float radius = actor->parentCell->IsInterior() ? fAIEscortWaitDistanceInterior.uValue.f :
                        static_cast<float>(targetDistance) * fAIEscortWaitDistanceExterior.uValue.f;
                    const float distanceSquared = actor->GetDistanceSqFromReference(target.get(), false, false, true);
                    if (!(distanceSquared > radius * radius * 0.25f))
                        AddToProcedureIndexRunning(actor, 1);
                }
            } else if (!DAT_145aa4388->IsPlayerFollower(actor)) {
                const int followerLimit = iNumberActorsAllowedToFollowPlayer.uValue.i;
                if (DAT_145aa4388->GetNumberOfFollowers() < followerLimit)
                    package->SetWaiting(false);
            }
            break;
        }
        case kGetUp:
            ProcessGetUp(actor);
            if (actor->actorState.GetSitSleepState() == kNotSittingOrSleeping)
                AddToProcedureIndexRunning(actor, 1);
            break;
        case kActivateTarget:
            ProcessActivate_MiddleHigh(actor, false);
            break;
        case kEat:
            ProcessEat_MiddleHigh(*actor);
            break;
        case kFollow:
            ProcessFollow(actor, true, -1, false);
            break;
        case kEscort:
            ProcessEscort_MiddleHigh(actor);
            break;
        case kDialogue:
            ProcessDialogue_MiddleHigh(actor);
            break;
        case kDialogueActivate:
            ProcessDialogueActivate_MiddleHigh(actor);
            break;
        case kAlarm:
            ProcessAlarm_MiddleHigh(actor);
            break;
        case kPursue:
            ProcessPursue(actor, 0);
            break;
        case kFlee:
            ProcessFlee(actor);
            break;
        case kCustom:
            ProcessCustom(actor, changedPackage, false, DAT_145b5b6d0);
            break;
        case kMovementBlocked:
            ProcessMovementBlocked(actor);
            break;
        case kDone: {
            if (!IsPackageDoneOnce() && !package->GetIsCreated() && package->IsInterruptPackage()) {
                PackageDone(actor, package);
                SetByteBitAtDEMask20(reinterpret_cast<unsigned char*>(this), true);
            }
            if (package->procedureType == kUseWeaponProcedureType) {
                const PackageSchedule* schedule = package->GetSchedule();
                if (schedule && static_cast<float>(schedule->duration) > 0.0f)
                    return;
                const TESUseWeaponPackageData* weaponData = FUN_14071b670(package);
                if (weaponData && !weaponData->repeat) {
                    SetCurrentActionComplete(true);
                    ClearCurrentDataforProcess(actor);
                    ClearCurrentPackage(*actor);
                    CheckforNewPackage(actor, true);
                }
                return;
            }
            const unsigned char packageType = package->packageType;
            if (packageType == TESPackage::kEatPackage || packageType == TESPackage::kSleepPackage ||
                (packageType == TESPackage::kTravelPackage && !package->IsActorAtLocation(actor, false, DAT_142c4b1f0, false))) {
                AddToProcedureIndexRunning(actor, -1);
                return;
            }
            switch (package->procedureType) {
            case kCustomProcedureType:
            case kCustomInterruptProcedureType:
            case kCustomProcedureType48:
            case kCustomProcedureType49:
                ProcessCustom(actor, changedPackage, true, DAT_145b5b6d0);
                break;
            default:
                break;
            }
            if (package->GetOncePerDay())
                actor->SetRunOnceExtraPackage(package, FUN_140d1dac0(DAT_1458d0ac0));
            if (package->schedule.duration != 0)
                break;

            ClearTarget();
            if (middleHigh && middleHigh->interruptPackage.package) {
                TESPackage* interrupt = middleHigh->interruptPackage.package;
                middleHigh->interruptPackage.Clear(*actor);
                SetEvalTimer(0.0f);
                SetProcedureEvalTimer(0.0f);
                if (interrupt)
                    SetupNewPackage();
            } else if (currentPackage.package->GetIsCreated()) {
                ClearCurrentPackage(*actor);
                FUN_140daf7c0(actor);
            }
            if (activationData)
                ReleaseOwner(activationData, 1);
            activationData = nullptr;
            while (objectsToAcquire.m_pkNext || objectsToAcquire.m_item) {
                ObjectstoAcquire* item = objectsToAcquire.m_item;
                if (item)
                    ReleaseOwner(reinterpret_cast<Owner_140e33e70*>(item), 1);
                FUN_140e34610(&objectsToAcquire, item, nullptr, nullptr);
            }
            while (acquiredReferences.m_pkNext) {
                BSSimpleList<TESObjectREFR*>* next = acquiredReferences.m_pkNext->m_pkNext;
                acquiredReferences.m_pkNext->m_pkNext = nullptr;
                BSSimpleList<TESObjectREFR*>* entry = acquiredReferences.m_pkNext;
                if (entry) {
                    FUN_1400b4b70(entry, nullptr, nullptr);
                    if (DAT_1438cce00 != 2)
                        MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                    reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(entry, false);
                }
                acquiredReferences.m_pkNext = next;
            }
            acquiredReferences.m_item = nullptr;
            break;
        }
        }
    }

    if (!FUN_140daf7e0(actor))
        actor->currentProcess->ComputeLastTimeProcessed();
    HandleExtraArrow3DUpdate(actor, false);
}
}   // namespace f4m_140e7d130

// @f4 0x140e7dbd0
namespace f4m_140e7dbd0 {
class Actor;
class Calendar;
class TESPackage;
class TESFileArray;
struct MiddleLowProcessData;
struct MiddleHighProcessData;
struct ObjectstoAcquire;
struct Owner_140e33e70;

class TESForm {
public:
    virtual ~TESForm();

    bool IsDeleted() const { return ((formFlags >> 5) & 1) != 0; }
    uint8_t GetFormType() const { return formType; }

    enum { kActor = 0x41 };

private:
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint8_t formPadding[5];
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool IsFurniture() const;
    Actor* AsActor();

private:
    uint8_t referenceData[0x110 - 0x30];
};

class MagicTarget {
public:
    virtual ~MagicTarget();

private:
    uint8_t targetData[0x10];
};

enum SIT_SLEEP_STATE { kNotSittingOrSleeping = 0 };
enum PROCESS_TYPE { kMiddleHighProcess = 1 };

class ActorState {
public:
    SIT_SLEEP_STATE GetSitSleepState() const { return methods->getSitSleepState(this); }

private:
    struct Methods {
        void* beforeGetSitSleepState[0x120 / sizeof(void*)];
        SIT_SLEEP_STATE (*getSitSleepState)(const ActorState*);
    };
    const Methods* methods;
    uint32_t movementFlags;
    uint32_t actionFlags;
};

class AIProcess;

class Actor : public TESObjectREFR, public MagicTarget {
public:
    TESPackage* GetCurrentPackage() const;
    PROCESS_TYPE GetCurrentProcessType() const;
    void StopInteractingQuick(bool, bool, bool);
    void SetRunOnceExtraPackage(TESPackage*, char);
    void RemoveExtraArrows3D();

    SIT_SLEEP_STATE GetSitSleepState() const { return actorState.GetSitSleepState(); }
    AIProcess* GetCurrentProcess() const { return currentProcess; }

    ActorState actorState;

private:
    uint8_t beforeCurrentProcess[0x300 - 0x138];
    AIProcess* currentProcess;
};

inline Actor* TESObjectREFR::AsActor()
{
    return GetFormType() == kActor ? static_cast<Actor*>(this) : nullptr;
}

// GetSmartPointer writes a retained reference into this ABI output slot.
// RetainedReference owns the resolved pointer for the rest of the procedure.
template <class T>
class NiPointer {
public:
    NiPointer() : ptr(nullptr) {}
    T* get() const { return ptr; }

private:
    NiPointer(const NiPointer&);
    NiPointer& operator=(const NiPointer&);
    T* ptr;
};

class RetainedReference {
public:
    explicit RetainedReference(TESObjectREFR* reference) : reference(reference) {}
    ~RetainedReference()
    {
        if (reference)
            reference->DecRefCount();
    }

private:
    RetainedReference(const RetainedReference&);
    RetainedReference& operator=(const RetainedReference&);
    TESObjectREFR* reference;
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>&, NiPointer<T>&);
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ObjectRefHandleManager;

class PackageLocation {
public:
    TESObjectREFR* GetLocReference() const;
};

enum PROCEDURE {
    kTravel = 0,
    kWander = 1,
    kActivate = 2,
    kSleep = 4,
    kEat = 5,
    kFollow = 6,
    kEscort = 7,
    kAlarm = 8,
    kFlee = 9,
    kDialogue = 11,
    kTravelToTarget = 12,
    kActivateTarget = 13,
    kPursue = 14,
    kSkipToCustom = 17,
    kGetUp = 21,
    kAdvance = 22,
    kNotify = 25,
    kFollowWithoutAdvance = 26,
    kUseItem = 27,
    kWaitWithoutProcessing = 32,
    kRemoveWorn = 34,
    kAvoidArea = 38,
    kAdvanceTwice = 40,
    kGuard = 46,
    kUseItemAtTarget = 49,
    kMovementBlocked = 50,
    kCustom = 52,
    kLand = 53,
    kDone = 55
};

enum PACKAGE_PROCEDURE_TYPE {
    kNoProcedureList = -1,
    kTravelOnly = 0,
    kTravelThenAcquire = 3
};

class TESPackage : public TESForm {
public:
    enum PackageType { kEscortPackage = 2, kEatPackage = 3, kSleepPackage = 4, kTravelPackage = 6 };

    bool GetOncePerDay();
    bool GetIsCreated();
    bool IsInterruptPackage();
    unsigned int GetLocationRadius(Actor*);

    bool IsActorAtLocation(Actor* actor, bool fullTest, float radius, bool useLinkedLocation)
    {
        return GetPackageMethods().isActorAtLocation(this, actor, fullTest, radius, useLinkedLocation);
    }
    bool IsActorAtRefTarget(Actor* actor, int radius)
    {
        return GetPackageMethods().isActorAtRefTarget(this, actor, radius);
    }
    bool IsWaiting() const { return (packageFlags & (1u << 16)) != 0; }

    uint32_t packageFlags;
    uint8_t packageType;
    uint8_t beforeLocation[0x38 - 0x25];
    PackageLocation* location;
    uint8_t beforeDuration[0x58 - 0x40];
    int duration;
    uint8_t beforeProcedureType[0xc0 - 0x5c];
    PACKAGE_PROCEDURE_TYPE procedureType;

private:
    struct PackageMethods {
        void* beforeIsActorAtLocation[0x250 / sizeof(void*)];
        bool (*isActorAtLocation)(TESPackage*, Actor*, bool, float, bool);
        void* betweenLocationAndTarget;
        bool (*isActorAtRefTarget)(TESPackage*, Actor*, int);
    };
    const PackageMethods& GetPackageMethods() const { return **reinterpret_cast<const PackageMethods* const*>(this); }
};

extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class MemoryManager {
    friend class AIProcess;

protected:
    static void UpdateInitState(char*, unsigned int*);

public:
    void Deallocate(void*, bool);
};

typedef BSSimpleList<ObjectstoAcquire*> AcquireList;
typedef BSSimpleList<TESObjectREFR*> ReferenceList;

// The shared list layout does not declare Remove or RemoveAll.
extern "C" void FUN_140e34610(AcquireList*, ObjectstoAcquire* const&, void (*)(AcquireList*, void*), void*);
extern "C" void FUN_1400b4b70(ReferenceList*, void (*)(ReferenceList*, void*), void*);
Owner_140e33e70* ReleaseOwner(Owner_140e33e70*, unsigned int);
bool HasOptionalByteAt10Offset577(const uint8_t* const*);

class AIProcess {
public:
    bool CheckforNewPackage(Actor*, bool);
    void ResetTarget(Actor*);
    bool CanProcessPackage(Actor*, TESPackage*) const;
    int GetProcedureIndexRunning() const;
    void ProcessTravel(Actor*, bool, bool, int, bool);
    bool ProcessActivateOneHour(Actor*);
    void AddToProcedureIndexRunning(Actor*, int);
    void ProcessRemoveWorn(Actor*, bool);
    bool SetTargetForPackage(Actor*);
    void CreateFollowforEscort(Actor*, TESPackage*);
    void ProcessPursue(Actor*, int);
    void ProcessFlee(Actor*);
    void ClearTarget();
    void ClearRunOncePackage(Actor&);
    void LoadPackageFromExtraData(Actor*);
    void ClearCurrentPackage(Actor&);
    void ComputeLastTimeProcessed();

private:
    void UpdateMiddleHigh(Actor*, float);
    void ProcessAvoidArea_Low(Actor*);
    void ProcessDialogue_MiddleHigh(Actor*);
    void ProcessNotify(Actor*);
    void ProcessMovementBlocked(Actor*);
    bool ProcessFollowOneHour_MiddleHigh(Actor*, bool);
    void ProcessLand_Low(Actor*);
    bool ProcessUseItem_Low_Generic(Actor*);
    bool ProcessEatOneHour_MiddleHigh(Actor*);
    bool ProcessEscortOneHour_MiddleHigh(Actor*);
    void ProcessAlarm_MiddleHigh(Actor*);
    void ProcessCustom(Actor*, bool, bool, float);

    MiddleLowProcessData* middleLow;
    MiddleHighProcessData* middleHigh;
    uint8_t beforeCurrentPackage[0x20 - 0x10];
    TESPackage* currentPackage;
    uint8_t beforeAcquireList[0x68 - 0x28];
    AcquireList objectsToAcquire;
    ReferenceList acquiredReferences;
    Owner_140e33e70* activationData;
    uint8_t beforeActivationTarget[0xa8 - 0x90];
    TESObjectREFR* activationTarget;
    uint8_t beforeTargetHandle[0xbc - 0xb0];
    ObjectRefHandle targetHandle;
    ObjectRefHandle locationHandle;
};

extern "C" const PROCEDURE* const DAT_143797790[];
extern "C" Actor* DAT_145aa4388;
extern "C" Calendar* DAT_1458d0ac0;
extern "C" bool FUN_1403f4da0(const TESForm* form);
extern "C" TESPackage* FUN_140e2a710(AIProcess* process);
extern "C" TESPackage* FUN_140e72bb0(AIProcess* process);
extern "C" PROCESS_TYPE FUN_140db8920(const Actor* actor);
extern "C" char FUN_140d1dac0(const Calendar* calendar);
extern "C" bool FUN_140daf7c0(const Actor* actor);
extern "C" bool FUN_140daf7e0(const Actor* actor);

// src: PC_PDB_2019 0x140e7dbd0
void AIProcess::UpdateMiddleHigh(Actor* actor, float deltaTime)
{
    bool advance = true;
    if (FUN_1403f4da0(actor)) {
        CheckforNewPackage(actor, true);
        TESPackage* package = FUN_140e2a710(this);
        ResetTarget(actor);
        if (package && package->procedureType != kNoProcedureList && !package->IsWaiting() &&
            CanProcessPackage(actor, package)) {
            while (advance) {
                const PACKAGE_PROCEDURE_TYPE procedureType = package->procedureType;
                const int procedureIndex = GetProcedureIndexRunning();
                switch (DAT_143797790[procedureType][procedureIndex]) {
                case kTravel: {
                    TESObjectREFR* location = nullptr;
                    NiPointer<TESObjectREFR> locationRef;
                    ObjectRefHandleManager::GetSmartPointer(locationHandle, locationRef);
                    if (package->location)
                        location = package->location->GetLocReference();
                    TESObjectREFR* resolvedLocation = locationRef.get();
                    const RetainedReference retainedLocation(resolvedLocation);
                    if (resolvedLocation && !FUN_140e72bb0(this))
                        location = resolvedLocation;
                    const ActorState& state = actor->actorState;
                    if (state.GetSitSleepState() != kNotSittingOrSleeping &&
                        !actor->GetCurrentPackage()->IsActorAtLocation(actor, false, -1.0f, false) && middleHigh)
                        actor->StopInteractingQuick(true, true, true);
                    ProcessTravel(actor, true, true, -1, false);
                    advance = state.GetSitSleepState() == kNotSittingOrSleeping && actor->GetCurrentPackage() &&
                              actor->GetCurrentPackage()->packageType != TESPackage::kTravelPackage &&
                              actor->GetCurrentPackage()->IsActorAtLocation(actor, false, -1.0f, false) &&
                              FUN_140db8920(actor) == kMiddleHighProcess && (!location || !location->IsFurniture());
                    break;
                }
                case kActivate:
                    advance = ProcessActivateOneHour(actor);
                    break;
                case kAvoidArea:
                    ProcessAvoidArea_Low(actor);
                    advance = false;
                    break;
                case kDialogue:
                    ProcessDialogue_MiddleHigh(actor);
                    advance = false;
                    break;
                case kAdvanceTwice:
                    AddToProcedureIndexRunning(actor, 2);
                    break;
                case kGetUp:
                    if (middleHigh)
                        actor->StopInteractingQuick(true, true, true);
                    AddToProcedureIndexRunning(actor, 1);
                    break;
                case kAdvance:
                    AddToProcedureIndexRunning(actor, 1);
                    advance = false;
                    break;
                case kNotify:
                    ProcessNotify(actor);
                    advance = false;
                    break;
                case kMovementBlocked:
                    ProcessMovementBlocked(actor);
                    advance = false;
                    break;
                case kRemoveWorn:
                    ProcessRemoveWorn(actor, true);
                    advance = false;
                    break;
                case kFollowWithoutAdvance:
                    ProcessFollowOneHour_MiddleHigh(actor, true);
                    advance = false;
                    break;
                case kLand:
                    ProcessLand_Low(actor);
                    advance = false;
                    break;
                case kUseItem:
                case kUseItemAtTarget:
                    ProcessUseItem_Low_Generic(actor);
                    advance = false;
                    break;
                case kTravelToTarget: {
                    NiPointer<TESObjectREFR> target;
                    ObjectRefHandleManager::GetSmartPointer(targetHandle, target);
                    TESObjectREFR* reference = target.get();
                    if (!reference) {
                        SetTargetForPackage(actor);
                        ObjectRefHandleManager::GetSmartPointer(targetHandle, target);
                        reference = target.get();
                    }
                    const RetainedReference retainedTarget(reference);
                    if (!reference || reference->IsDeleted()) {
                        AddToProcedureIndexRunning(actor, 1);
                    } else {
                        const unsigned int locationRadius = currentPackage->GetLocationRadius(actor);
                        const int targetRadius = locationRadius >= 1 ? 0 : 400;
                        if (package->IsActorAtRefTarget(actor, targetRadius))
                            AddToProcedureIndexRunning(actor, 1);
                    }
                    advance = false;
                    break;
                }
                case kActivateTarget: {
                    NiPointer<TESObjectREFR> target;
                    ObjectRefHandleManager::GetSmartPointer(targetHandle, target);
                    TESObjectREFR* reference = target.get();
                    if (!reference) {
                        SetTargetForPackage(actor);
                        ObjectRefHandleManager::GetSmartPointer(targetHandle, target);
                        reference = target.get();
                    }
                    const RetainedReference retainedTarget(reference);
                    if (!reference) {
                        AddToProcedureIndexRunning(actor, 1);
                    } else {
                        if (reference->AsActor() && reference != DAT_145aa4388 && package->packageType == TESPackage::kEscortPackage)
                            CreateFollowforEscort(actor, currentPackage);
                    }
                    ProcessActivateOneHour(actor);
                    advance = actor->GetCurrentPackage() && actor->GetCurrentPackage()->IsActorAtRefTarget(actor, 0) &&
                              FUN_140db8920(actor) == kMiddleHighProcess;
                    break;
                }
                case kEat:
                    advance = ProcessEatOneHour_MiddleHigh(actor);
                    break;
                case kFollow:
                    if (actor->GetSitSleepState() != kNotSittingOrSleeping && middleHigh)
                        actor->StopInteractingQuick(true, true, true);
                    advance = ProcessFollowOneHour_MiddleHigh(actor, true);
                    break;
                case kEscort:
                    if (actor->GetSitSleepState() != kNotSittingOrSleeping && middleHigh)
                        actor->StopInteractingQuick(true, true, true);
                    advance = ProcessEscortOneHour_MiddleHigh(actor);
                    break;
                case kAlarm:
                    if (actor->GetSitSleepState() != kNotSittingOrSleeping && middleHigh)
                        actor->StopInteractingQuick(true, true, true);
                    ProcessAlarm_MiddleHigh(actor);
                    advance = false;
                    break;
                case kPursue:
                    if (actor->GetSitSleepState() != kNotSittingOrSleeping && middleHigh)
                        actor->StopInteractingQuick(true, true, true);
                    ProcessPursue(actor, 0);
                    advance = false;
                    break;
                case kFlee:
                    if (actor->GetSitSleepState() != kNotSittingOrSleeping && middleHigh)
                        actor->StopInteractingQuick(true, true, true);
                    ProcessFlee(actor);
                    advance = false;
                    break;
                case kSkipToCustom:
                    AddToProcedureIndexRunning(actor, 1);
                    // Fall through to update the next procedure.
                case kCustom:
                    ProcessCustom(actor, true, false, deltaTime);
                    advance = false;
                    break;
                case kDone:
                    ProcessCustom(actor, true, true, deltaTime);
                    advance = false;
                    break;
                case kWander:
                case kSleep:
                case kWaitWithoutProcessing:
                case kGuard:
                    advance = false;
                    break;
                default:
                    advance = false;
                    break;
                }

                if (actor->GetCurrentProcessType() == kMiddleHighProcess) {
                    const PACKAGE_PROCEDURE_TYPE finishedType = package->procedureType;
                    const int finishedIndex = GetProcedureIndexRunning();
                    if (DAT_143797790[finishedType][finishedIndex] != kDone)
                        goto refreshPackage;
                    if (package->procedureType == kTravelOnly) {
                        package = FUN_140e2a710(this);
                        if (!package->IsActorAtLocation(actor, false, -1.0f, false)) {
                            AddToProcedureIndexRunning(actor, -1);
                            return;
                        }
                    } else if (package->procedureType == kTravelThenAcquire || package->packageType == TESPackage::kEatPackage ||
                               package->packageType == TESPackage::kSleepPackage) {
                        AddToProcedureIndexRunning(actor, -1);
                        return;
                    }
                    if (package->GetOncePerDay())
                        actor->SetRunOnceExtraPackage(package, FUN_140d1dac0(DAT_1458d0ac0));
                    if (!package->duration) {
                        ClearTarget();
                        if (FUN_140e72bb0(this) && !HasOptionalByteAt10Offset577(reinterpret_cast<const uint8_t* const*>(this))) {
                            ClearRunOncePackage(*actor);
                        } else if (currentPackage->GetIsCreated()) {
                            if (currentPackage->IsInterruptPackage())
                                LoadPackageFromExtraData(actor);
                            else
                                ClearCurrentPackage(*actor);
                            FUN_140daf7c0(actor);
                        }

                        if (activationData)
                            ReleaseOwner(activationData, 1);
                        activationData = nullptr;
                        activationTarget = nullptr;
                        while (objectsToAcquire.m_pkNext || objectsToAcquire.m_item) {
                            ObjectstoAcquire* object = objectsToAcquire.m_item;
                            if (object)
                                ReleaseOwner(reinterpret_cast<Owner_140e33e70*>(object), 1);
                            FUN_140e34610(&objectsToAcquire, object, nullptr, nullptr);
                        }
                        while (acquiredReferences.m_pkNext) {
                            ReferenceList* next = acquiredReferences.m_pkNext->m_pkNext;
                            acquiredReferences.m_pkNext->m_pkNext = nullptr;
                            ReferenceList* removed = acquiredReferences.m_pkNext;
                            if (removed) {
                                FUN_1400b4b70(removed, nullptr, nullptr);
                                if (DAT_1438cce00 != 2)
                                    MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                                reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(removed, false);
                            }
                            acquiredReferences.m_pkNext = next;
                        }
                        acquiredReferences.m_item = nullptr;
                    }
                }
            refreshPackage:
                package = FUN_140e2a710(this);
            }
        }
    }

    if (!FUN_140daf7e0(actor))
        actor->GetCurrentProcess()->ComputeLastTimeProcessed();
    actor->RemoveExtraArrows3D();
}
}   // namespace f4m_140e7dbd0
