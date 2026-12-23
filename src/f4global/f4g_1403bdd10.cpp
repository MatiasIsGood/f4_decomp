#define BSTARRAY_SPECIAL_MEMBERS
#include "Actor.h"
#include "BSExtraData.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "MemoryManager.h"
#include "f4_common.h"
#include <new>
#include <utility>
class BGSLocation;
class BGSSaveLoadGame;

class BaseExtraList;
class NavMeshArray;
class TESObjectCELL;
class TESObjectLAND;
extern class BGSLocation *FUN_1403af4d0(TESObjectCELL *self);
extern void FUN_14037f900(BGSLocation *self);
extern void FUN_1403b8330(TESObjectCELL *self);
extern class BSExtraData *FUN_140080680(BaseExtraList const *self,
                                        unsigned char acType);
extern void FUN_1400b37a0(class TESObjectREFR *const &key,
                          class TESObjectREFR *const &value);
extern void FUN_1403c4720(TESObjectCELL *self);
extern bool FUN_1403f4da0(TESObjectREFR const *self);
extern class TESFile *FUN_140153690(TESForm const *self, int aiIndex);
extern bool FUN_140131f50(TESFile const *self);
extern bool FUN_140d9a9f0(Actor *self, bool bTempChangeListadd);
struct ReferenceArray;
struct ReferenceArena;
extern void *FUN_1403dd760(ReferenceArena *self);
extern void FUN_1403dcdc0(ReferenceArray *self, unsigned int aiIndex,
                          unsigned int aiHowMany);
extern bool FUN_1403ce2f0(const ReferenceArray *self,
                          ReferenceArray &arDestArray);

extern void FUN_1403c93b0(class TESObjectREFR *apRef,
                          class TESObjectCELL *apCell);

extern class TESObjectLAND *FUN_1403b1530(TESObjectCELL *self);
extern void FUN_140cdc9d0(BGSSaveLoadGame *self, class TESForm *apForm,
                          bool abUnloadWhileLoadingSaveGame);
extern void FUN_14074b6b0(NavMeshArray *self, unsigned int aiNavMeshIndex);
class BSTObjectArenaScrapAlloc;
extern void FUN_141b13830(BSTObjectArenaScrapAlloc *);
struct RefPromoteAutoLock;
extern void FUN_14018ca80(RefPromoteAutoLock *);
extern void FUN_14018cb20(RefPromoteAutoLock *);
struct RefPromoteAutoLock {
  RefPromoteAutoLock() { FUN_14018ca80(this); }
  ~RefPromoteAutoLock() { FUN_14018cb20(this); }
};
extern __declspec(thread) unsigned DAT_146a8c9c0, DAT_146a8c8bc;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned value) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = value;
  }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
struct UnloadFlag {
  unsigned *flags;
  bool wasClear;
  UnloadFlag() : flags(&DAT_146a8c8bc), wasClear(!(*flags & 1)) { *flags |= 1; }
  ~UnloadFlag() {
    if (!wasClear)
      *flags |= 1;
    else
      *flags &= ~1u;
  }
};
inline bool hasBit(unsigned flags, unsigned bit) {
  return ((flags >> bit) & 1) != 0;
}
class TESObjectLAND : public TESForm {};
struct CellReference {
  TESObjectREFR *ptr;
  CellReference(const CellReference &other) : ptr(other.ptr) {
    TESObjectREFR *ref = other.ptr;
    if (ref)
      ref->BSHandleRefObject::IncRefCount();
    ptr = ref;
  }
  ~CellReference() {
    TESObjectREFR *ref = ptr;
    if (ref)
      ref->BSHandleRefObject::DecRefCount();
  }
};
class BSTObjectArenaScrapAlloc {
public:
  ScrapHeap *scrapHeap;
  BSTObjectArenaScrapAlloc() { FUN_141b13830(this); }
};

extern void FUN_1403d4d90(ReferenceArena *self);

struct ReferenceArena : BSTObjectArenaScrapAlloc {
  struct Page {
    CellReference elements[64];
    Page *next;
  };
  struct Iterator {
    CellReference *item;
    Page *page;
    Iterator(CellReference *value, Page *owner) : item(value), page(owner) {}
    bool operator!=(const Iterator &other) const { return item != other.item; }
    CellReference &operator*() const { return *item; }
    void operator++() {
      ++item;
      if (item >= page->elements + 64) {
        page = page->next;
        if (page)
          item = page->elements;
      }
    }
  };
  Page *head;
  Page **next;
  Page *tail;
  Page *freePages;
  CellReference *endSlot;
  CellReference *beginSlot;
  unsigned int size;

  ReferenceArena()
      : head(0), next(&head), tail(0), freePages(0), endSlot(0), beginSlot(0),
        size(0) {}
  ~ReferenceArena() { FUN_1403d4d90(this); }

  Iterator end() const {
    CellReference *slot = endSlot;
    if (tail && slot >= tail->elements + 64 && tail->next)
      slot = tail->next->elements;
    return Iterator(slot, 0);
  }
  Iterator begin() const {
    return beginSlot == endSlot ? end() : Iterator(head ? beginSlot : 0, head);
  }
};

extern bool DAT_1436e9c00;
class TESDataHandler {
public:
  char state[0x100d];
  bool bClearingData;
};
class BGSSaveLoadGame {
public:
  char state[0x360];
  unsigned iGlobalFlags;
};
extern TESDataHandler *DAT_1458cf080;
extern BGSSaveLoadGame *DAT_145a73360;
struct ReferenceSet {
  struct Entry {
    TESObjectREFR *key;
    Entry *next;
  };
  unsigned flags, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline void clear() {
    if (Entry *entry = entries) {
      for (unsigned left = capacity; left--; ++entry) {
        if (entry->next) {
          FUN_1400b37a0(entry->key, entry->key);
          entry->next = 0;
        }
      }
      Entry *block = entries;
      MemoryManager::Instance().Deallocate(block, false);
      entries = 0;
      capacity = 0;
    } else {
      capacity = 0;
    }
    freeCount = 0;
    freeIndex = 0;
  }
};
class ExtraCombinedRefs : public BSExtraData {
public:
  enum { kType = 0xc5 };
  char CombinedRefIDMap[0x30];
  struct KeyArray : BSTArrayHeapAllocator, BSTArrayBase {
  } KeyA;
  struct {
    void *allocatorBase;
    ReferenceSet table;
  } CombinedRefSet;
};
class BaseExtraList {
public:
  BSExtraData *pHead, **ppTail;
  unsigned char *pFlags;
};
struct ReadLock {
  BSReadWriteLock *lock;
  ReadLock(BSReadWriteLock *p) : lock(p) { lock->LockForRead(); }
  ~ReadLock() {
    if (lock)
      lock->UnlockRead();
  }
};
class ExtraDataList {
public:
  void *referenceData;
  BaseExtraList list;
  BSReadWriteLock lock;
  BSExtraData *get(unsigned char type) {
    ReadLock guard(&lock);
    return FUN_140080680(&list, type);
  }
};
struct ArenaVisitor {
  ReferenceArena &arena;
};
struct SetVisitor {
  ArenaVisitor &visitor;
};
extern void FUN_1403cfb70(ReferenceSet *, SetVisitor &);
struct ArrayIteratorBase {
  ~ArrayIteratorBase() {}
};
enum VisitAction { Stop, Continue };
struct RefIterator : ArrayIteratorBase {
  CellReference *p;
  RefIterator(CellReference *data, unsigned size, unsigned index) {
    if (!size)
      p = 0;
    else
      p = data + index;
  }
  RefIterator(CellReference *v) : p(v) {}
  bool operator!=(const RefIterator &other) const { return p != other.p; }
  void operator++() { ++p; }
};
struct ReferenceArray : BSTArrayHeapAllocator, BSTArrayBase {
  ReferenceArray(unsigned initial) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    InitialReserve(functor, initial, sizeof(CellReference));
  }
  CellReference *items() const { return static_cast<CellReference *>(data); }
  RefIterator begin() const {
    CellReference *first;
    if (!size)
      first = 0;
    else
      first = items();
    return RefIterator(first);
  }
  RefIterator end() const { return RefIterator(!size ? 0 : items() + size); }
  RefIterator eraseFast(const RefIterator &it) {
    unsigned index = static_cast<unsigned>(it.p - items());
    FUN_1403dcdc0(this, index, 1);
    return RefIterator(items(), size, index);
  }
  template <class Visitor>
  __forceinline void ConditionalRemove(const Visitor &visit) {
    VisitAction action = Continue;
    RefIterator it = begin();
    while (it != end() && action == Continue) {
      bool remove = false;
      action = visit(*it.p, remove);
      if (remove)
        it = eraseFast(it);
      else
        ++it;
    }
  }
  void add(const CellReference &ref) {
    unsigned index;
    {
      unsigned allocSize = capacity;
      BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
      index = AddUninitialized(functor, allocSize, sizeof(ref));
    }
    if (index != ~0u)
      new (items() + index) CellReference(ref);
  }
  void swap(ReferenceArray &other) {
    std::swap(other.size, size);
    std::swap(other.capacity, capacity);
    std::swap(other.data, data);
  }
  ~ReferenceArray() {
    if (CellReference *p = items()) {
      for (unsigned i = 0, n = size; i < n; ++i)
        p[i].~CellReference();
      Deallocate();
      size = 0;
    }
  }
};
class NavMesh : public TESForm {
public:
  char navData[0x30 - sizeof(TESForm)];
  volatile long count;
};
struct NavMeshPtr {
  NavMesh *p;
  NavMeshPtr(NavMesh *v) : p(v) {
    if (p)
      _InterlockedIncrement(&p->count);
  }
  NavMeshPtr(const NavMeshPtr &v) : p(v.p) {
    NavMesh *mesh = v.p;
    if (mesh)
      _InterlockedIncrement(&mesh->count);
  }
  ~NavMeshPtr() {
    if (p && !_InterlockedDecrement(&p->count))
      delete p;
  }
};
extern BSReadWriteLock DAT_145a05fd0;
class NavMeshArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  NavMeshPtr get(unsigned i) {
    ReadLock guard(&DAT_145a05fd0);
    if (i >= size)
      return NavMeshPtr(0);
    return static_cast<NavMeshPtr *>(data)[i];
  }
};
// Recheck persistence before unloading references removed from the cell array.
struct DelayUnload {
  ReferenceArena &arena;
  __forceinline VisitAction operator()(CellReference &ref, bool &unload) const {
    if (ref.ptr && !FUN_1403f4da0(ref.ptr) &&
        (!FUN_140153690(ref.ptr, -1) ||
         FUN_140131f50(FUN_140153690(ref.ptr, -1)))) {
      Actor *actor = 0;
      if (ref.ptr->cFormType == 65)
        actor = static_cast<Actor *>(ref.ptr);
      unload = true;
      if (actor && actor->pCurrentProcess &&
          !hasBit(DAT_145a73360->iGlobalFlags, 1) &&
          !DAT_1458cf080->bClearingData) {
        FUN_140d9a9f0(actor, true);
        unload = !FUN_1403f4da0(actor);
      }
      if (unload)
        new (FUN_1403dd760(&arena)) CellReference(ref);
    }
    return Continue;
  }
};
class TESObjectCELL : public TESForm {
public:
  char cellHeader[0x40 - sizeof(TESForm)];
  unsigned short sCellFlags;
  unsigned short sCellGameFlags;
  unsigned char cCellState;
  BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
  void *pCellData;
  TESObjectLAND *pCellLand;
  float fWaterHeight;
  NavMeshArray *pNavMeshes;
  ReferenceArray ReferencesA;
  char waterData[0x38];
  BSSpinLock kSpinLock;
  void UnLoadAllTempData();
};
static_assert(sizeof(TESForm) == 0x20 && sizeof(ReferenceArray) == 0x18 &&
                  sizeof(ReferenceArena) == 0x40,
              "cell container layouts");
static_assert(sizeof(ExtraCombinedRefs) == 0x90, "combined references layout");
// src: PC_PDB_2019 0x1403bdd10
void TESObjectCELL::UnLoadAllTempData() {
  MemoryContext context(0x67);
  if ((sCellFlags & 16) && !hasBit(iFormFlags, 13) && DAT_1458cf080 &&
      !DAT_1458cf080->bClearingData && hasBit(iFormFlags, 3)) {
    if (BGSLocation *loc = FUN_1403af4d0(this))
      FUN_14037f900(loc);
  }
  {
    UnloadFlag flag;
    FUN_1403b8330(this);
    ReferenceArena DelayedUnloadA;
    RefPromoteAutoLock promoteautolock;
    if (DAT_1436e9c00) {
      if (ExtraCombinedRefs *extra = static_cast<ExtraCombinedRefs *>(
              spExtraList.pPtr->get(ExtraCombinedRefs::kType))) {
        ArenaVisitor capture = {DelayedUnloadA};
        SetVisitor visit = {capture};
        FUN_1403cfb70(&extra->CombinedRefSet.table, visit);
        extra->CombinedRefSet.table.clear();
      }
    }
    FUN_1403c4720(this);
    DelayUnload visit = {DelayedUnloadA};
    ReferencesA.ConditionalRemove(visit);
    ReferenceArray swapA(ReferencesA.size);
    FUN_1403ce2f0(&ReferencesA, swapA);
    ReferencesA.swap(swapA);
    for (CellReference &ref : DelayedUnloadA) {
      if (FUN_1403f4da0(ref.ptr))
        ReferencesA.add(ref);
      else
        FUN_1403c93b0(ref.ptr, this);
    }
    kSpinLock.Unlock();
  }
  if (TESObjectLAND *land = FUN_1403b1530(this)) {
    TESFile *file = FUN_140153690(land, -1);
    if ((!file || FUN_140131f50(file)) && !(sCellFlags & 1) && pCellLand) {
      MemoryContext landContext(0x69);
      delete pCellLand;
      pCellLand = 0;
    }
  }
  if (NavMeshArray *meshes = pNavMeshes) {
    MemoryContext meshContext(0x48);
    for (unsigned i = 0; i < meshes->size; ++i) {
      TESFile *file = FUN_140153690(meshes->get(i).p, -1);
      if (!file || FUN_140131f50(file)) {
        NavMeshPtr nav = meshes->get(i);
        FUN_140cdc9d0(DAT_145a73360, nav.p, false);
        FUN_14074b6b0(meshes, i);
        --i;
      }
    }
  }
  sCellFlags &= ~16;
}
