#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "TESObjectREFR.h"
#include "Workshop_ExtraData.h"
#include "MemoryManager.h"
#include <functional>
#include <new>

typedef BSTArray<unsigned, BSTArrayHeapAllocator> FormArray;
struct RefSet;
namespace PowerUtils {
struct ConnectionSet;
struct GridAdjacencyMapNode {
  unsigned uiFormID;
  ConnectionSet *pConnectionSet;
};
struct Slot : GridAdjacencyMapNode {
  Slot *next;
};
extern const unsigned char DAT_1436dc3a4;
struct GridTable {
  void *policy;
  unsigned flags, capacity, freeCount, freeIndex;
  const void *sentinel;
  void *allocator;
  Slot *slots;
  GridTable() : capacity(0), freeCount(0), freeIndex(0), sentinel(&DAT_1436dc3a4), slots(0) {}
};
struct GridSaveLoadData;
class PowerGrid {
public:
  GridTable AdjacencyMap;
  BSTArray<GridSaveLoadData, BSTArrayHeapAllocator> LoadGameDataA;
  unsigned LoadElement;
  FormArray CurrentlyPoweredA;
  float fCapacity, fLoad;
  PowerGrid() : fCapacity(0), fLoad(0) {}
  ~PowerGrid();
  static void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
  static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
  bool ContainsNode(TESObjectREFR *);
  void Merge(PowerGrid &);
};
}
using PowerUtils::PowerGrid;
// The two directed edge calls pass the grid first and three form IDs.
extern void FUN_14023f150(PowerGrid *grid, unsigned from, unsigned to, unsigned connector);
typedef BSTArray<PowerGrid *, BSTArrayHeapAllocator> PowerGrids;
struct GridIteratorBase {
  ~GridIteratorBase() {}
};

struct GridIterator : GridIteratorBase {
  PowerGrid **value;
  GridIterator(PowerGrid **p) : value(p) {}
  PowerGrid *operator*() const { return *value; }
  bool operator!=(const GridIterator &other) const { return value != other.value; }
  GridIterator &operator++() {
    ++value;
    return *this;
  }
};
static inline bool Empty(const PowerGrids &grids) { return grids.size == 0; }
static inline GridIterator begin(const PowerGrids &grids) {
  return Empty(grids) ? 0 : static_cast<PowerGrid **>(grids.data);
}
static inline GridIterator end(const PowerGrids &grids) {
  return Empty(grids) ? 0 : static_cast<PowerGrid **>(grids.data) + grids.size;
}
struct FormIterator : GridIteratorBase {
  unsigned *value;
  FormIterator(unsigned *p) : value(p) {}
  unsigned operator*() const { return *value; }
  bool operator!=(const FormIterator &other) const { return value != other.value; }
  FormIterator &operator++() {
    ++value;
    return *this;
  }
};
static inline bool Empty(const FormArray &grids) { return grids.size == 0; }
static inline FormIterator begin(const FormArray &grids) {
  return Empty(grids) ? 0 : static_cast<unsigned *>(grids.data);
}
static inline FormIterator end(const FormArray &grids) {
  return Empty(grids) ? 0 : static_cast<unsigned *>(grids.data) + grids.size;
}
class BSTObjectArenaScrapAllocBase {
public:
  BSTObjectArenaScrapAllocBase();
  void *pArena;
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};
extern void *FUN_141b138a0(BSTObjectArenaScrapAlloc const *self, unsigned int auiSize);
extern class TESForm *FUN_140152c90(unsigned int aiSearchID);
// Both key and value refer to the same reference in the set.
extern bool FUN_1400674e0(RefSet *self, class TESObjectREFR *const &arKey,
                          class TESObjectREFR *const &arValue);
struct Node {
  TESObjectREFR *keys[6];
  Node *children[7];
  unsigned size;
};

// The two trees call the same policy destructor on their headers.
extern void FUN_140065150(RefSet *);
struct RefSet : BSTObjectArenaScrapAlloc {
  unsigned uiActiveEntry, uiAllocatedSize;
  Node *root, *freeNodes;
  RefSet() {
    uiActiveEntry = 0;
    uiAllocatedSize = 6;
    root = 0;
    freeNodes = 0;
    Node *node = static_cast<Node *>(FUN_141b138a0(this, 128));
    node->size = 0;
    node->children[0] = 0;
    root = node;
  }
  ~RefSet() { FUN_140065150(this); }
};
// The second argument points to the powered set header.
extern bool FUN_140242360(PowerGrid *, RefSet &, TESObjectREFR const *, bool);
extern void FUN_140229980(Node *, PowerUtils::PowerGrid **const &);
struct Difference {
  RefSet *set;
  TESObjectREFR **changed;
};
extern void FUN_1402297d0(Node *, Difference *const &);
extern void FUN_140229510(Node *, Difference *const &);
struct Callback;
struct CallbackTable {
  void *base[2];
  int (*invoke)(Callback *, PowerUtils::GridAdjacencyMapNode &);
  void *targetType;
  void (*destroy)(Callback *, bool);
};
// The adjacency visitor stores its callable in the local buffer.
extern CallbackTable DAT_142c66848;
extern CallbackTable DAT_142c66888;
struct Callback {
  CallbackTable *table;
  PowerGrid *grid;
  void *storage;
  Callback *active;
};
static inline bool IsEmpty(PowerUtils::Slot *p, PowerUtils::Slot *end) {
  return p < end && !p->next;
}
static inline void Clear(FormArray &a) {
  if (a.data) {
    a.Deallocate();
    a.size = 0;
  }
}
static __forceinline void ForEachNode(PowerGrid *grid, Callback &callback) {
  using namespace PowerUtils;
  Slot *first = 0, *limit = 0;
  if (grid->AdjacencyMap.slots) {
    first = grid->AdjacencyMap.slots;
    limit = first + grid->AdjacencyMap.capacity;
    while (IsEmpty(first, limit))
      ++first;
  }
  Slot *endSlot =
      grid->AdjacencyMap.slots ? grid->AdjacencyMap.slots + grid->AdjacencyMap.capacity : 0;
  int result = 1;
  while (first != endSlot && result == 1) {
    GridAdjacencyMapNode entry = {first->uiFormID, first->pConnectionSet};
    if (!callback.active)
      std::_Xbad_function_call();
    result = callback.active->table->invoke(callback.active, entry);
    do {
      ++first;
    } while (first < limit && !first->next);
  }
  if (callback.active)
    callback.active->table->destroy(callback.active, callback.active != &callback);
}

static inline void AddGrid(PowerGrids &grids, PowerGrid *grid) {
  BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&grids);
  unsigned idx = grids.AddUninitialized(allocator, grids.capacity, sizeof(PowerGrid *));
  if (idx != -1)
    new (static_cast<PowerGrid **>(grids.data) + idx) PowerGrid *(grid);
}

static __forceinline void RemoveGrid(PowerGrids &grids, PowerGrid *grid) {
  unsigned index = -1;
  const unsigned count = grids.size;
  for (unsigned i = 0; i < count && index == -1; ++i) {
    if (static_cast<PowerGrid **>(grids.data)[i] == grid)
      index = i;
  }
  if (grids.size == 1) {
    if (grids.data)
      grids.size = 0;
  } else {
    grids.MoveItems(grids.data, index, index + 1, grids.size - index - 1, sizeof(PowerGrid *));
    --grids.size;
  }
}
static __forceinline void RecordPowered(PowerGrid *grid, RefSet &powered) {
  for (unsigned id : grid->CurrentlyPoweredA) {
    TESObjectREFR *ref = static_cast<TESObjectREFR *>(FUN_140152c90(id));
    if (ref)
      FUN_1400674e0(&powered, ref, ref);
  }
}

// src: PC_PDB_2019 0x1401f6e20
void Workshop::ExtraData::AddConnection(TESObjectREFR &arRefr0, TESObjectREFR &arRefr1,
                                        TESObjectREFR *apConnectionRefr) {
  PowerGrid *first = 0, *second = 0;
  for (PowerGrid *grid : PowerGridA) {
    if (grid) {
      if (!first && grid->ContainsNode(&arRefr0))
        first = grid;
      if (!second && grid->ContainsNode(&arRefr1))
        second = grid;
    }
    if (first && second)
      break;
  }
  PowerGrid *grid = first ? first : second;
  if (!grid) {
    grid = new PowerGrid;
    AddGrid(PowerGridA, grid);
  }

  RefSet poweredSetBefore;
  if (first)
    RecordPowered(first, poweredSetBefore);
  if (second)
    RecordPowered(second, poweredSetBefore);
  if (first && second && first != second) {
    first->Merge(*second);
    RemoveGrid(PowerGridA, second);
    delete second;
    grid = first;
  }

  unsigned connector = apConnectionRefr ? apConnectionRefr->GetFormID() : 0;
  // Q14: Read the destination ID first.
  unsigned to = arRefr1.GetFormID();
  unsigned from = arRefr0.GetFormID();
  if (from != to) {
    FUN_14023f150(grid, from, to, connector);
    FUN_14023f150(grid, to, from, connector);
  }
  // Q14: Reset both totals before visiting the adjacency table.
  float *capacity = &grid->fCapacity;
  float *load = &grid->fLoad;
  *capacity = *load = 0.0f;
  {
    Callback callback;
    callback.table = &DAT_142c66888;
    callback.grid = grid;
    callback.active = &callback;
    ForEachNode(grid, callback);
  }
  RefSet poweredSetAfter;
  {
    Callback callback;
    callback.table = &DAT_142c66848;
    callback.active = &callback;
    ForEachNode(grid, callback);
  }
  FUN_140242360(grid, poweredSetAfter, 0, false);
  Clear(grid->CurrentlyPoweredA);
  {
    PowerGrid *visited = grid;
    PowerGrid **visitor = &visited;
    if (poweredSetAfter.root)
      FUN_140229980(poweredSetAfter.root, visitor);
  }
  {
    TESObjectREFR *changed = 0;
    {
      Difference compare = {&poweredSetAfter, &changed};
      Difference *visitor = &compare;
      if (poweredSetBefore.root)
        FUN_1402297d0(poweredSetBefore.root, visitor);
    }
    {
      Difference compare = {&poweredSetBefore, &changed};
      Difference *visitor = &compare;
      if (poweredSetAfter.root)
        FUN_140229510(poweredSetAfter.root, visitor);
    }
  }
}
