#include "AIProcess.h"
#include "Actor.h"
#include "BSPathingLocation.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  NiPointer &operator=(T *object) {
    if (m_pObject != object) {
      T *previous = m_pObject;
      if (object)
        object->IncRefCount();
      m_pObject = object;
      if (previous)
        previous->DecRefCount();
    }
    return *this;
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  unsigned bits = aHandle.iBits;
  if (bits) {
    unsigned index = bits & 0x1fffff;
    unsigned age = bits & 0x3e00000;
    const HandleEntry &entry = DAT_1438cd030[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(entry.pObject);
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

class BaseExtraList;
class ExtraDataList;
class Pathing;
class PlayerCharacter;
class ProcessLists;
class TESFurniture;
class TaskQueueInterface;
extern bool FUN_140080710(BaseExtraList const *self, unsigned char acType);
extern void FUN_140380cd0(unsigned int auiRefID, int aeFlag, bool abVal);
extern void *FUN_140099e90(ExtraDataList const *self);
extern void FUN_1407d7a00(void *self, bool abDisabled);
extern bool FUN_14047c9a0(TESObjectREFR const *self);
extern bool FUN_140316910(TESFurniture const *self);
extern bool FUN_14248a7f0(BSPathingLocation *self);
extern void FUN_140d5b420(TaskQueueInterface *self, class TESObjectREFR *apRef);
extern bool FUN_14040bbf0(class TESForm const &arForm);
extern void FUN_1404032a0(TESObjectREFR *self);
extern void FUN_140154080(TESForm *self, bool abDisabled);
extern void FUN_1403f7a80(TESObjectREFR *self);
extern bool FUN_140e486c0(AIProcess const *self);
extern void FUN_1412b9d30();
extern void FUN_140e12c50(Actor *self, bool abActorBase, bool abRace, bool abEvery, bool abWorn, bool abNow);
extern void FUN_140c6b880(MagicTarget *self, bool abDeleting);
extern void FUN_140da8870(Actor *self);
extern int FUN_140d73dd0(Actor const *self);
extern void FUN_140f07230(ProcessLists *self, class TESObjectREFR *apRef, bool abDeleted);
extern void FUN_140d892e0(Actor *self, bool bNotRunOnceDialogue);
extern void FUN_140d74b70(Actor *self);
extern void FUN_140e0eaa0(Actor *self, bool abInstant, bool abMoveActor, bool abUpdate3d);
extern void FUN_140d96440(Actor *self);
extern void FUN_140dadd30(Actor *self);
extern void FUN_140dadd80(Actor *self);
extern void FUN_140ea4b10(PlayerCharacter *self, class TESObjectREFR *apMovingRef);
extern bool FUN_14008c0f0(ExtraDataList *self);
extern void FUN_14040da90(TESObjectREFR *self, bool aResetInventory);
extern bool FUN_1400b3420(void *self);
typedef BSSimpleList<RefHandle> RefList;
class BaseExtraList {
  void *head, *tail, *flags;
};
struct ReadGuard {
  BSReadWriteLock *lock;
  explicit ReadGuard(BSReadWriteLock *p) : lock(p) { p->LockForRead(); }
  ~ReadGuard() {
    if (lock)
      lock->UnlockRead();
  }
};
class ExtraDataList {
public:
  unsigned __int64 refCount;
  BaseExtraList extraData;
  mutable BSReadWriteLock lock;
  bool HasExtra(unsigned char type) const {
    ReadGuard guard(&lock);
    return FUN_140080710(&extraData, type);
  }
};
// The three handle getters receive storage after the object and return its address.
extern RefHandle *FUN_14008db30(ExtraDataList *, RefHandle *);
extern ActorHandle *FUN_140d89690(Actor *, ActorHandle *);
extern RefHandle *FUN_140e753a0(const AIProcess *, RefHandle *);
// Pathing supplies a location through the second argument and the caller destroys it after update.
extern void FUN_140768620(Pathing *, BSPathingLocation *, const TESObjectREFR *);
extern void FUN_1424891c0(BSPathingLocation *);
struct PathingObstacles {
  virtual ~PathingObstacles();
  virtual void destroy();
  virtual void update(BSPathingLocation const &, float, unsigned);
};
struct FormMethods {
  void *formAndReferenceMethods[136];
  void (*set3D)(TESObjectREFR *, void *, bool);
  void *refrState[39];
  void (*disable)(TESObjectREFR *);
  void *actorAccessors[69];
  void (*endDialogue)(Actor *);
  void *combatAccessors[9];
  void (*stopCombat)(Actor *);
};
static inline FormMethods *methods(TESObjectREFR *ref) { return *reinterpret_cast<FormMethods **>(ref); }
class PlayerCharacter : public Actor {};
struct DialogueState {
  char manager[0x14];
  unsigned handle;
  char state[0x34];
  bool queued;
};
extern PlayerCharacter *DAT_145aa4388;
extern Pathing *DAT_1458cd038;
extern PathingObstacles *DAT_1459d75b8;
extern TaskQueueInterface *DAT_145ac64f0;
extern ProcessLists *DAT_1458cee98;
extern unsigned DAT_1438cce04;
extern DialogueState *DAT_1458ceb30;
// RemoveReference receives the address of its by-value actor handle.
extern void FUN_140f03950(ProcessLists *, const ActorHandle &, int);
extern RefList *FUN_140482070(TESObjectREFR *);
extern RefList *FUN_14008cc40(ExtraDataList *);
// The caller tests a Boolean result and passes only the child.
extern bool FUN_140481c40(TESObjectREFR *);
// SetItemDropper receives the address of its by-value handle.
extern void FUN_14008cb10(ExtraDataList *, const RefHandle &);
static __forceinline void removeHead(RefList *node) {
  RefList *next = node->m_pkNext;
  if (next) {
    node->m_pkNext = next->m_pkNext;
    node->m_item = next->m_item;
    next->m_pkNext = 0;
    next->RemoveAll(0, 0);
    MemoryManager::Instance().Deallocate(next, false);
  } else
    node->m_item.iBits = 0;
}
static inline bool GetFlag(TESObjectREFR *self, unsigned bit) { return (self->iFormFlags >> bit) & 1; }
// TESObjectREFR::Disable takes only the object. The shared class omits this virtual slot.
// src: PC_PDB_2019 0x14040e0b0
void Disable(TESObjectREFR *self) {
  if (GetFlag(self, 11) || self == DAT_145aa4388)
    return;
  bool hasParent = self->spExtraList.pPtr->HasExtra(0x36);
  if (!hasParent && !(self->sInGameFormFlags & 1))
    FUN_140380cd0(self->iFormID, 1, true);
  if (self->IsWater()) {
    void *water = FUN_140099e90(self->spExtraList.pPtr);
    if (water)
      FUN_1407d7a00(water, true);
  }
  if (FUN_14047c9a0(self) && self->data.pObjectReference &&
      reinterpret_cast<TESForm *>(self->data.pObjectReference)->cFormType == 0x2a &&
      FUN_140316910(reinterpret_cast<TESFurniture *>(self->data.pObjectReference))) {
    BSPathingLocation location;
    FUN_140768620(DAT_1458cd038, &location, self);
    FUN_14248a7f0(&location);
    DAT_1459d75b8->update(location, 0, 1);
    FUN_1424891c0(&location);
  }
  FUN_140d5b420(DAT_145ac64f0, self);
  RefHandle ashHandle;
  const RefHandle &ashKey = *FUN_14008db30(self->spExtraList.pPtr, &ashHandle);
  NiPointer<TESObjectREFR> spashpileref;
  FUN_14000ac90(ashKey, spashpileref);
  TESObjectREFR *ash = spashpileref.m_pObject;
  if (ash && FUN_14040bbf0(*ash))
    methods(ash)->disable(ash);
  FUN_1404032a0(self);
  self->SetAltered(true);
  FUN_140154080(self, true);
  FUN_1403f7a80(self);
  Actor *actor = self->cFormType == 0x41 ? static_cast<Actor *>(self) : 0;
  if (actor && actor->pCurrentProcess) {
    actor->uiMoreFlags &= ~0x400;
    if (FUN_140e486c0(actor->pCurrentProcess) && DAT_1458ceb30->queued &&
        DAT_1458ceb30->handle == DAT_1438cce04) {
      FUN_1412b9d30();
      DAT_1458ceb30->queued = false;
    }
    FUN_140e12c50(actor, true, true, true, true, true);
    FUN_140c6b880(actor, false);
    methods(actor)->stopCombat(actor);
    if (actor->nLifeState == 1)
      FUN_140da8870(actor);
    ProcessLists *processLists = DAT_1458cee98;
    int type = FUN_140d73dd0(actor);
    ActorHandle actorHandle;
    FUN_140f03950(processLists, *FUN_140d89690(actor, &actorHandle), type);
    if (self->iFormFlags & 0x40000)
      FUN_140f07230(DAT_1458cee98, self, false);
    if (actor->pCurrentProcess && actor->pCurrentProcess->CurrentPackage.pPackage) {
      methods(actor)->endDialogue(actor);
      FUN_140d892e0(actor, false);
    }
    self->RemoveChange(0x100000);
    self->RemoveChange(0x200000);
    if (actor->pCurrentProcess) {
      FUN_140d74b70(actor);
      RefHandle interaction;
      if (FUN_140e753a0(actor->pCurrentProcess, &interaction)->iBits != DAT_1438cce04)
        FUN_140e0eaa0(actor, true, true, true);
      FUN_140d96440(actor);
    }
    FUN_140dadd30(actor);
    FUN_140dadd80(actor);
  }
  FUN_140ea4b10(DAT_145aa4388, self);
  RefList *child = FUN_140482070(self);
  while (child) {
    RefList *next = child->m_pkNext;
    if (!next && !child->m_item.iBits)
      break;
    NiPointer<TESObjectREFR> spchild;
    FUN_14000ac90(child->m_item, spchild);
    if (TESObjectREFR *ref = spchild.m_pObject) {
      if (FUN_140481c40(ref)) {
        if (FUN_14008c0f0(ref->spExtraList.pPtr))
          ref->iFormFlags |= 0x8000000;
        FUN_14040da90(ref, true);
      } else
        methods(ref)->disable(ref);
      child = next;

    } else
      removeHead(child);
  }
  RefList *dropped = FUN_14008cc40(self->spExtraList.pPtr);
  while (dropped && !FUN_1400b3420(dropped)) {
    NiPointer<TESObjectREFR> spdropref;
    FUN_14000ac90(dropped->m_item, spdropref);
    // Q14: Bind the resolved pointer by reference through the dropper reset.
    TESObjectREFR *const &ref = spdropref.m_pObject;
    if (ref) {
      RefHandle dropper;
      dropper.iBits = 0;
      FUN_14008cb10(ref->spExtraList.pPtr, dropper);
      ref->SetDelete(true);
      ref->SetAltered(true);
      methods(ref)->set3D(ref, 0, true);
    }
    removeHead(dropped);
  }
}
