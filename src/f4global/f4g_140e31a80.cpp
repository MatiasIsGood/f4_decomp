#include "Actor.h"
#include "BSScrapArray.h"
class Actor;
class BGSInventoryItem;
class BSReadWriteLock;
class TESContainer;
class TESForm;
class TESObjectREFR;
extern bool FUN_140da7680(Actor const *self, class TESObjectREFR *apObjectRef);
extern bool FUN_14071e0c0(class TESForm *apForm, int aeType);
extern void FUN_1403f4c10(TESObjectREFR *self, bool abVal);
extern void FUN_141b10930(BSReadWriteLock *self);
extern bool FUN_1401a6c20(BGSInventoryItem const *self, unsigned int auiStackID);
extern void FUN_141b10bf0(BSReadWriteLock *self);
extern class TESContainer *FUN_1404011f0(TESObjectREFR const *self);
extern class BGSInventoryItem &FUN_1401a5f80();

struct ReferenceQueries {
  void *beforeChild[126];
  bool (*IsChild)(const TESObjectREFR *);
  void *beforeDead[65];
  bool (*IsDead)(const TESObjectREFR *, bool);
  static const ReferenceQueries &of(const TESObjectREFR *ref) {
    return **reinterpret_cast<const ReferenceQueries *const *>(ref);
  }
};
class TESBoundObject : public TESForm {};
class BGSInventoryItem {
public:
  TESBoundObject *pObject;
  void *pStackDataHead;
};
struct InventoryItems : BSTArrayHeapAllocator, BSTArrayBase {
  struct Iterator {
    BGSInventoryItem *current;
    Iterator(BGSInventoryItem *p) : current(p) {}
    BGSInventoryItem &operator*() const { return *current; }
    bool operator!=(const Iterator &other) const { return current != other.current; }
    void operator++() { ++current; }
  };
  bool empty() const { return size == 0; }
  Iterator begin() { return Iterator(empty() ? 0 : static_cast<BGSInventoryItem *>(data)); }
  Iterator end() { return Iterator(empty() ? 0 : static_cast<BGSInventoryItem *>(data) + size); }
};
class BGSInventoryList {
public:
  char eventSources[0x58];
  InventoryItems items;
  void *owner;
  BSReadWriteLock lock;
};
struct ReadGuard {
  BSReadWriteLock *lock;
  ReadGuard(BSReadWriteLock &l) : lock(&l) { FUN_141b10930(lock); }
  ~ReadGuard() {
    if (lock)
      FUN_141b10bf0(lock);
  }
};
template <>
class BSTArray<TESObjectREFR *, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  unsigned Add(TESObjectREFR *const &item);
};
unsigned BSTArray<TESObjectREFR *, BSScrapArrayAllocator>::Add(TESObjectREFR *const &item) {
  BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
  unsigned index = AddUninitialized(allocator, capacity, sizeof(item));
  if (index != ~0u) {
    TESObjectREFR **slot = static_cast<TESObjectREFR **>(data) + index;
    if (slot)
      *slot = item;
  }
  return index;
}
struct LocationFilter {
  Actor *actor;
  unsigned objectType;
  BSTArray<TESObjectREFR *, BSScrapArrayAllocator> results;
  TESBoundObject *object;
};
struct InventoryFilter {
  LocationFilter *filter;
  bool found;
  bool visit(BGSInventoryItem &item) {
    if (!FUN_1401a6c20(&item, 0) && filter->objectType)
      FUN_14071e0c0(item.pObject, filter->objectType);
    return found;
  }
};
struct ContainerVisitor {
  BGSInventoryItem &item;
  InventoryFilter &visitor;
};
extern void FUN_140e32ee0(TESContainer *, const ContainerVisitor &);
extern Actor *DAT_1459d6fd0;
inline bool refFlag(const TESForm *form, unsigned bit) { return ((form->iFormFlags >> bit) & 1) != 0; }
// src: PC_PDB_2019 0x140e31a80
bool EvaluateGenericLocation(TESObjectREFR *apRef, int64_t aiFilterData) throw() {

  if (aiFilterData) {
    LocationFilter *filter = reinterpret_cast<LocationFilter *>(aiFilterData);
    Actor *actor = filter->actor;
    if (!apRef || refFlag(apRef, 5) || refFlag(apRef, 14) || refFlag(apRef, 11))
      return false;
    if (ReferenceQueries::of(actor).IsChild(actor) && !FUN_140da7680(actor, apRef))
      return false;
    if (!actor->pCurrentProcess)
      return true;
    TESBoundObject *base = apRef->data.pObjectReference;
    unsigned type = base->cFormType;
    if (filter->objectType && FUN_14071e0c0(base, filter->objectType)) {
      if (!ReferenceQueries::of(apRef).IsDead(apRef, false)) {
        FUN_1403f4c10(apRef, true);
        filter->results.Add(apRef);
      }
    } else if (filter->object && filter->object == apRef->data.pObjectReference) {
      if (!ReferenceQueries::of(apRef).IsDead(apRef, false)) {
        FUN_1403f4c10(apRef, true);
        filter->results.Add(apRef);
      }
    } else if (!filter->objectType && !filter->object) {
      FUN_1403f4c10(apRef, true);
      filter->results.Add(apRef);
    }
    Actor *refActor = apRef->cFormType == 65 ? static_cast<Actor *>(apRef) : 0;
    if ((refActor && apRef != DAT_1459d6fd0) || type == 31) {
      InventoryFilter evaluateInv = {filter, false};
      if (BGSInventoryList *list = apRef->pInventoryList) {
        ReadGuard guard(list->lock);
        for (BGSInventoryItem &item : list->items)
          if (evaluateInv.visit(item))
            break;
      } else if (TESContainer *container = FUN_1404011f0(apRef)) {
        ContainerVisitor visitor = {FUN_1401a5f80(), evaluateInv};
        FUN_140e32ee0(container, visitor);
      }
      if (evaluateInv.found) {
        FUN_1403f4c10(apRef, true);
        filter->results.Add(apRef);
      }
    }
    return false;
  }
  return true;
}
