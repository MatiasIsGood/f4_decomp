// src/f4staging/f4blk_1406c0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x1406cc180
namespace f4m_1406cc180 {
class BGSProcedureEatExecState;
class AIProcess;
class BGSInventoryItem;
class TESContainer;
class PlayerCharacter;
class ActorEquipManager;
class BGSEquipSlot;
class TESPackage;
class TESBoundObject : public TESForm {};
class IngredientItem : public TESBoundObject {
public:
  enum { FORM_ID = 0x21 };
};
class AlchemyItem : public TESBoundObject {
public:
  enum { FORM_ID = 0x30 };
};
class BGSListForm : public TESForm {
public:
  enum { FORM_ID = 0x5e };
};
class BSReadWriteLock {
public:
  void LockForRead();
  void UnlockRead();
};
class BSReadLockGuard {
  BSReadWriteLock *lock;

public:
  BSReadLockGuard(BSReadWriteLock &rw) : lock(&rw) { rw.LockForRead(); }
  ~BSReadLockGuard() {
    if (lock)
      lock->UnlockRead();
  }
};
class BGSInventoryList {
public:
  char eventSource[0x58];
  struct Items {
    char array[0x18];
  } DataA;
  float fCachedWeight;
  unsigned hOwner;
  BSReadWriteLock RWLock;
};
class TESObjectREFR : public TESForm {
public:
  virtual void refSlot74();
  virtual void refSlot75();
  virtual void refSlot76();
  virtual void refSlot77();
  virtual bool IsTalking() const;
  char referenceData[0xf8 - sizeof(TESForm)];
  BGSInventoryList *pInventoryList;
  char referenceState[0x28];
};
class ActorState {
public:
  struct Methods {
    void *movementSlots[36];
    unsigned (*DoGetSitSleepState)(const ActorState *);
  } *methods;
  unsigned GetSitSleepState() const {
    return methods->DoGetSitSleepState(this);
  }
};
class Actor : public TESObjectREFR, public ActorState {
public:
  char actorData[0x300 - 0x130];
  AIProcess *pCurrentProcess;
};
class AIProcess {
public:
  char processData[0xa8];
  TESBoundObject *pItemBeingUsed;
};
class BGSProcessContext {
public:
  struct Data {
    Actor *pActor;
  } *pData;
};
class BGSDefaultObjectManager {
public:
  char form[0x20];
  enum { kEatPackageDefaultFood = 15 };
  TESForm *pObjects[394];
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
  ~BGSObjectInstance() {
    TBO_InstanceData *data = spInstanceData;
    if (data) {
      if (!_InterlockedDecrement(&data->refCount))
        delete data;
    }
  }
};
class BGSProcedureEatExecState {
public:
  virtual ~BGSProcedureEatExecState();
  TESBoundObject *pTargetFoodObject;
  unsigned uiTargetFoodType;
  bool bAteRealFood;
  bool bCreateFakeFood;

protected:
  void ProcessHigh(BGSProcessContext &arContext);
};
struct EatInventoryItemFunc {
  BGSProcedureEatExecState &state;
  bool &found;
};
struct EatContainerObjectFunc {
  BGSInventoryItem &item;
  EatInventoryItemFunc &visitor;
};
extern void FUN_1406ccbc0(BGSInventoryList::Items *,
                          const EatInventoryItemFunc &);
extern int FUN_1406cccc0(TESContainer *, const EatContainerObjectFunc &);
extern PlayerCharacter *DAT_145aa4388;
extern ActorEquipManager *DAT_1459d75c8;
extern bool FUN_140e73bb0(AIProcess const *self);
extern bool FUN_140daf800(Actor const *self);
extern bool FUN_140e99520(PlayerCharacter *self);
extern bool FUN_140e358c0(AIProcess *self, class Actor &arActor, bool abInstant,
                          bool abKillFlavor);
extern void FUN_140e73b90(AIProcess *self, bool abFleeing);
extern bool FUN_140e3b300(AIProcess const *self);
extern class TESPackage *FUN_140e2a710(AIProcess *self);
extern class TESContainer *FUN_1404011f0(TESObjectREFR const *self);
extern class BGSInventoryItem &FUN_1401a5f80();
extern bool FUN_140e1bcd0(ActorEquipManager *self, class Actor *apActor,
                          class BGSObjectInstance const &arObject,
                          unsigned int auiStackID, unsigned int auiNumber,
                          class BGSEquipSlot const *apSlot, bool abQueueEquip,
                          bool abForceEquip, bool abPlaySounds, bool abApplyNow,
                          bool abLocked);
extern void FUN_140e2a1f0(AIProcess *self, bool abValue);
extern void FUN_140e12040(Actor *self, class TESBoundObject *apFood,
                          unsigned int auiStackID);
extern void FUN_140717100(BGSProcessContext *self);
extern class BGSDefaultObjectManager &FUN_14006b2a0();
extern unsigned int FUN_1404b09c0(BGSListForm const *self);
extern unsigned int FUN_141b12c80(unsigned int aMax);
extern class TESForm *FUN_1404b0940(BGSListForm *self, unsigned int auiIndex);
extern void FUN_140e2a510(AIProcess *self, class TESBoundObject *apobject);
extern bool FUN_140e352d0(AIProcess *self, class Actor &arActor,
                          int aeDefaultAction, class TESBoundObject *apObject,
                          class TESObjectREFR *apRef);

// src: PC_PDB_2019 0x1406cc180
void BGSProcedureEatExecState::ProcessHigh(BGSProcessContext &arContext) {
  Actor *actor = arContext.pData->pActor;
  AIProcess *process = actor->pCurrentProcess;
  if (!process)
    return;
  if (FUN_140e73bb0(process)) {
    if ((FUN_140daf800(actor) && actor->GetSitSleepState() != 3) ||
        FUN_140e99520(DAT_145aa4388)) {
      FUN_140e358c0(process, *actor, false, true);
      FUN_140e73b90(process, false);
    }
    return;
  }

  unsigned sitState = actor->GetSitSleepState();
  if (actor->IsTalking() || FUN_140e3b300(actor->pCurrentProcess) ||
      (sitState != 3 && (sitState != 0 || FUN_140daf800(actor))) ||
      FUN_140e99520(DAT_145aa4388) || !FUN_140e2a710(process))
    return;
  if (!bCreateFakeFood && !bAteRealFood) {
    bool bfoundItem = false;
    EatInventoryItemFunc visitor = {*this, bfoundItem};
    if (BGSInventoryList *list = actor->pInventoryList) {
      BSReadLockGuard guard(list->RWLock);
      FUN_1406ccbc0(&list->DataA, visitor);
    } else if (TESContainer *container = FUN_1404011f0(actor)) {
      EatContainerObjectFunc containerVisitor = {FUN_1401a5f80(), visitor};
      FUN_1406cccc0(container, containerVisitor);
    }
    if (bfoundItem) {
      {
        BGSObjectInstance foodInstance(pTargetFoodObject, 0);
        FUN_140e1bcd0(DAT_1459d75c8, actor, foodInstance, 0, 1, 0, false, false,
                      true, false, false);
      }
      FUN_140e2a1f0(process, true);
      FUN_140e12040(actor, pTargetFoodObject, 0);
      bAteRealFood = true;
    } else {
      FUN_140717100(&arContext);
      pTargetFoodObject = 0;
      return;
    }
  } else {
    TESForm *food = pTargetFoodObject;
    if (!food)
      food = FUN_14006b2a0()
                 .pObjects[BGSDefaultObjectManager::kEatPackageDefaultFood];
    if (food && food->cFormType == BGSListForm::FORM_ID) {
      BGSListForm *list = static_cast<BGSListForm *>(food);
      food = FUN_1404b0940(list, FUN_141b12c80(FUN_1404b09c0(list)));
    }
    if (food) {
      const ENUM_FORM_ID type = static_cast<ENUM_FORM_ID>(food->cFormType);
      switch (type) {
      case IngredientItem::FORM_ID:
        pTargetFoodObject = static_cast<IngredientItem *>(food);
        break;
      case AlchemyItem::FORM_ID:
        pTargetFoodObject = static_cast<AlchemyItem *>(food);
        break;
      default:
        pTargetFoodObject = 0;
        break;
      }
      if (pTargetFoodObject)
        FUN_140e2a1f0(process, true);
      else {
        FUN_140717100(&arContext);
        return;
      }
    } else {
      FUN_140717100(&arContext);
      return;
    }
  }
  if (pTargetFoodObject) {
    TESBoundObject *previous = process->pItemBeingUsed;
    FUN_140e2a510(process, pTargetFoodObject);
    if (FUN_140e352d0(process, *actor, 0x35, pTargetFoodObject, 0))
      FUN_140e73b90(process, true);
    FUN_140e2a510(process, previous);
  }
}
}   // namespace f4m_1406cc180

// @f4 0x1406ccd90
namespace f4m_1406ccd90 {
struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void FUN_141b10930(Lock* lock);
void FUN_141b10bf0(Lock* lock);
void FUN_1406ccbc0(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_1406cccc0(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        FUN_141b10930(lock);
    }
    ~LockHold() {
        if (lock) FUN_141b10bf0(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void FUN_1406ccd90(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_1406ccbc0(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_1406cccc0(manager, &pair);
        }
    }
}
}   // namespace f4m_1406ccd90
