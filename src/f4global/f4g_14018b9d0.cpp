#include "Actor.h"
#include "AIProcess.h"
#include "MemoryManager.h"
#include <new>

class TESFileArray {
public:
  TESFile **pElements;
  unsigned uiNumElements;
};

struct UnloadedRefData {
  unsigned iRefID, iParentSpaceID, uiCellKey;
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  explicit NiPointer(T *value = 0) : m_pObject(value) {
    if (value)
      value->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *value) {
    if (m_pObject != value) {
      T *old = m_pObject;
      if (value)
        value->IncRefCount();
      m_pObject = value;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};

class TESDataHandler;
class ProcessLists;
class TESObjectCELL : public TESForm {};
class TESWorldSpace : public TESForm {};
extern TESDataHandler *DAT_1458cf080;
extern TESForm *FUN_140152c90(unsigned);

extern TESObjectCELL *DAT_1458d3070;
extern TESWorldSpace *DAT_1458d3078;
extern ProcessLists *DAT_1458cee98;
extern __declspec(thread) unsigned DAT_146a8c8bc;
extern __declspec(thread) bool DAT_146a8c6f9;
extern class TESFile *FUN_140153690(TESForm const *self, int aiIndex);
extern class TESFile *FUN_1401322b0(TESFile *self, unsigned int auiBufferSize);
extern bool FUN_140491ef0(TESWorldSpace *self, class TESFile *apFile, int aiX, int aiY);
extern bool FUN_1403bd030(class TESFile *apFile, unsigned int aiRefID);
extern unsigned int FUN_1403bb8f0(TESObjectCELL *self, class TESFile *apFile);
extern bool FUN_140131330(TESFile *self, unsigned int newoffset);
extern bool FUN_140130a20(TESFile *self, class TESForm *apForm);
extern bool FUN_140118c50(TESDataHandler *self, class TESFile *pFile, bool abNoExistingForms,
                          class TESForm *apOldForm, bool abIgnoreMissingLastLoadedCell);
extern void FUN_140152bc0(TESForm *self);
extern int FUN_140d73dd0(Actor const *self);

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
// The getter writes into a caller-owned slot and returns its address for RemoveReference.
extern ActorHandle &FUN_140d89690(Actor *self, ActorHandle &result);
extern void FUN_140f03950(ProcessLists *self, const ActorHandle &ahActor, int aWhichList);
extern void FUN_140e34b00(AIProcess *self);
static inline Actor *asActor(TESObjectREFR *ref) {
  return ref->cFormType == 0x41 ? static_cast<Actor *>(ref) : 0;
}
static inline bool isInitiallyDisabled(const TESForm *form) {
  return ((form->iFormFlags >> 11) & 1) != 0;
}

// @f4-second-body 0x14018cbb0
void FUN_14018cbb0(const UnloadedRefData &arData, NiPointer<TESObjectREFR> &arspOutRef) {
  arspOutRef = 0;
  DAT_1458d3070 = 0;
  DAT_1458d3078 = 0;
  TESFile *found = 0;
  TESForm *parent = FUN_140152c90(arData.iParentSpaceID);
  if (parent) {
    int count = parent->SourceFiles.pArray ? parent->SourceFiles.pArray->uiNumElements : 0;
    for (int i = count - 1; i >= 0 && !found; --i) {
      TESFile *file = FUN_1401322b0(FUN_140153690(parent, i), 0x4000);
      int type = parent->cFormType;
      switch (type) {
      case 0x4a: {
        TESWorldSpace *world = static_cast<TESWorldSpace *>(parent);
        unsigned key = arData.uiCellKey;
        if (FUN_140491ef0(world, file, short(key >> 16), short(key)) &&
            FUN_1403bd030(file, arData.iRefID)) {
          DAT_1458d3078 = world;
          found = file;
        }
        break;
      }
      case 0x3f: {
        TESObjectCELL *cell = static_cast<TESObjectCELL *>(parent);
        unsigned offset = FUN_1403bb8f0(cell, file);
        if ((offset ? FUN_140131330(file, offset) : FUN_140130a20(file, cell)) &&
            FUN_1403bd030(file, arData.iRefID)) {
          DAT_1458d3070 = cell;
          found = file;
        }
        break;
      }
      }
    }
  }
  DAT_146a8c8bc |= 1;
  DAT_146a8c6f9 = true;
  if (found && FUN_140118c50(DAT_1458cf080, found, false, 0, true)) {
    TESForm *form = FUN_140152c90(arData.iRefID);
    arspOutRef = form ? form->IsReference() : 0;
  }
  if (arspOutRef.m_pObject) {
    FUN_140152bc0(arspOutRef.m_pObject);
    Actor *actor = asActor(arspOutRef.m_pObject);
    if (actor && isInitiallyDisabled(actor)) {
      ProcessLists *lists = DAT_1458cee98;
      ActorHandle handle;
      FUN_140f03950(lists, FUN_140d89690(actor, handle), FUN_140d73dd0(actor));
      AIProcess *process = actor->pCurrentProcess;
      actor->pCurrentProcess = 0;
      if (process) {
        FUN_140e34b00(process);
        MemoryManager::Instance().Deallocate(process, false);
      }
    }
  }
  DAT_146a8c8bc &= ~1u;
  DAT_146a8c6f9 = false;
  DAT_1458d3070 = 0;
  DAT_1458d3078 = 0;
}
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern __declspec(thread) bool DAT_146a8c6fb;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 100; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
class BSTObjectArenaScrapAllocBase {
  void *scrapHeap;

public:
  BSTObjectArenaScrapAllocBase();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
  void *Allocate(unsigned) const;
};
template <class T, class Alloc, unsigned N> class BSTObjectArena : private Alloc {
  struct Page {
    T values[N];
    Page *next;
  };
  Page *head, **next, *tail, *free;
  T *endValue, *firstValue;
  unsigned size;

public:
  ~BSTObjectArena();
  BSTObjectArena() : head(0), next(&head), tail(0), free(0), endValue(0), firstValue(0), size(0) {}
  struct Iterator {
    T *value;
    Page *page;
    Iterator(T *v, Page *p) : value(v), page(p) {}
    void advance() {
      ++value;
      if (value >= page->values + N) {
        page = page->next;
        if (page)
          value = page->values;
      }
    }
  };
  Iterator end() const {
    T *v = endValue;
    if (tail && v >= tail->values + N && tail->next)
      v = tail->next->values;
    return Iterator(v, 0);
  }
  Iterator begin() const {
    return firstValue == endValue ? end() : Iterator(head ? firstValue : 0, head);
  }
  __forceinline void append(const T &value) {
    if (!tail || endValue == tail->values + N) {
      Page *page = free;
      if (page)
        free = page->next;
      else
        page = static_cast<Page *>(Allocate(sizeof(Page)));
      if (page) {
        page->next = 0;
        *next = page;
        next = &page->next;
        tail = page;
      } else {
        tail = 0;
      }
      endValue = reinterpret_cast<T *>(tail);
      if (!firstValue)
        firstValue = endValue;
    }
    T *slot = endValue++;
    ++size;
    new (slot) T(value);
  }
};
struct RefIDSet : BSTObjectArenaScrapAlloc {
  struct Page {
    unsigned keys[8];
    Page *children[9];
    unsigned count;
  };
  unsigned size, capacity;
  Page *root, *free;
  RefIDSet() : size(0), capacity(8), root(0), free(0) {
    Page *page = static_cast<Page *>(Allocate(128));
    page->count = 0;
    page->children[0] = 0;
    root = page;
  }
};
extern void FUN_14018e110(RefIDSet *);
extern bool FUN_14018f3b0(RefIDSet *, const unsigned &, const unsigned &);
struct IDSet : RefIDSet {
  ~IDSet() { FUN_14018e110(this); }
};

extern const char DAT_142c4a948[], DAT_142c496c8[];
struct ArrayFunctor {
  const void *vtable;
  void *allocator;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
typedef BSTArray<RefHandle, BSTArrayHeapAllocator> PromotedArray;
typedef BSTArray<UnloadedRefData, BSTArrayHeapAllocator> RefDataArray;

// GetHandle writes through its second argument and returns the address of that copy.
extern const RefHandle &FUN_140411410(TESObjectREFR *self, RefHandle &result);

struct RefIterator {
  const UnloadedRefData *entry;
  RefIterator(const UnloadedRefData *p) : entry(p) {}
  const UnloadedRefData &operator*() const { return *entry; }
  RefIterator &operator++() {
    ++entry;
    return *this;
  }
  bool operator!=(const RefIterator &other) const { return entry != other.entry; }
};
static inline bool empty(const RefDataArray &a) { return a.size == 0; }
static inline RefIterator begin(const RefDataArray &a) {
  return empty(a) ? 0 : static_cast<const UnloadedRefData *>(a.data);
}
static inline RefIterator end(const RefDataArray &a) {
  return empty(a) ? 0 : static_cast<const UnloadedRefData *>(a.data) + a.size;
}
static inline void Add(PromotedArray *array, const RefHandle &value) {
  unsigned cap = array->capacity;
  ArrayFunctor f = {DAT_142c4a948, array};
  unsigned index = array->AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
                                           cap, sizeof(RefHandle));
  f.vtable = DAT_142c496c8;
  new (static_cast<RefHandle *>(array->data) + index) RefHandle(value);
}
class BGSSaveLoadGame {
public:
  char saveData[0x360];
  unsigned flags;
  bool IsLoading() const { return ((flags >> 1) & 1) != 0; }
};
extern BGSSaveLoadGame *DAT_145a73360;
extern bool FUN_14011b060(TESDataHandler *, unsigned);
extern void FUN_140cdc9b0(BGSSaveLoadGame *, unsigned);

extern void FUN_140cdc280(BGSSaveLoadGame *, bool);
class BGSDynamicPersistenceManager {
public:
  bool PromoteReference(TESObjectREFR *, TESForm *);
  void PromoteReferences(const RefDataArray *apRefDataArray, TESForm *apOwner,
                         PromotedArray *apPromotedReferences);
};
// src: PC_PDB_2019 0x14018b9d0
void BGSDynamicPersistenceManager::PromoteReferences(const RefDataArray *apRefDataArray,
                                                     TESForm *apOwner,
                                                     PromotedArray *apPromotedReferences) {
  MemoryContext context;
  if (apPromotedReferences->data)
    apPromotedReferences->size = 0;
  IDSet refIDsToLoadMap;
  typedef BSTObjectArena<const UnloadedRefData *, BSTObjectArenaScrapAlloc, 32> RefArena;
  RefArena loadedRefA;
  for (const UnloadedRefData &data : *apRefDataArray) {
    TESForm *form = FUN_140152c90(data.iRefID);
    if (form) {
      TESObjectREFR *ref = form->IsReference();
      NiPointer<TESObjectREFR> existing(ref);
      if (ref && PromoteReference(ref, apOwner)) {
        RefHandle handle;
        Add(apPromotedReferences, FUN_140411410(ref, handle));
      }
    } else if (FUN_14018f3b0(&refIDsToLoadMap, data.iRefID, data.iRefID))
      loadedRefA.append(&data);
  }
  DAT_146a8c6fb = true;
  NiPointer<TESObjectREFR> spref;

  for (RefArena::Iterator it = loadedRefA.begin(), last = loadedRefA.end(); it.value != last.value;
       it.advance()) {
    const UnloadedRefData *data = *it.value;
    unsigned id = data->iRefID;
    if (FUN_14011b060(DAT_1458cf080, id)) {
      FUN_140cdc9b0(DAT_145a73360, id);
      TESForm *form = FUN_140152c90(id);
      if (form && form->IsReference())
        spref = static_cast<TESObjectREFR *>(form);
    } else {
      FUN_14018cbb0(*data, spref);
    }
    if (spref.m_pObject && PromoteReference(spref.m_pObject, apOwner)) {
      RefHandle handle;
      Add(apPromotedReferences, FUN_140411410(spref.m_pObject, handle));
    }
  }
  DAT_146a8c6fb = false;
  if (!DAT_145a73360->IsLoading())
    FUN_140cdc280(DAT_145a73360, false);
}
