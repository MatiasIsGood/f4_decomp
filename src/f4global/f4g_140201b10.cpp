#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "TESObjectREFR.h"
#include "Workshop_ExtraData.h"
#include "BSScrapArray.h"
#include "PowerUtils_GridConnection.h"
#include "ActorValue.h"

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  struct IteratorBase {
    ~IteratorBase() {}
  };
  struct Iterator : IteratorBase {
    T *value;
    Iterator(T *p) : value(p) {}
    T &operator*() const { return *value; }
    bool operator!=(const Iterator &other) const { return value != other.value; }
    Iterator &operator++() {
      ++value;
      return *this;
    }
  };
  bool empty() const { return !size; }
  T *entries() const { return static_cast<T *>(data); }
  Iterator begin() const {
    T *p = entries();
    if (empty())
      p = 0;
    return p;
  }
  Iterator end() const {
    T *p;
    if (empty())
      p = 0;
    else
      p = entries() + size;
    return p;
  }
};
typedef BSScrapArray<PowerUtils::GridConnection> ConnectionArray;
typedef BSTArray<unsigned, BSTArrayHeapAllocator> FormArray;

namespace PowerUtils {
class PowerGrid {
  unsigned char AdjacencyMap[0x30];
  FormArray LoadGameDataA;
  unsigned LoadElement;
  FormArray CurrentlyPoweredA;

public:
  bool ContainsNode(TESObjectREFR *);
  bool GatherDirectlyConnected(unsigned, ConnectionArray &) const;
  bool UpdateDetectionForWirelessPower(TESObjectREFR &, TESObjectREFR **);
  bool hasWireless(unsigned id) const {
    bool powered = false;
    if (CurrentlyPoweredA.size) {
      powered = find(CurrentlyPoweredA, id) < ~0u;
    }
    return powered;
  }
  static unsigned find(const FormArray &a, const unsigned &id) {
    unsigned found = ~0u;
    for (unsigned i = 0; i < a.size && found == ~0u; ++i)
      if (static_cast<const unsigned *>(a.data)[i] == id)
        found = i;
    return found;
  }
};
void UpdateReferencePower(TESObjectREFR &, bool);
} // namespace PowerUtils
typedef PowerUtils::PowerGrid PowerGrid;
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
static __forceinline PowerGrid *FindGrid(const Workshop::ExtraData &extra, TESObjectREFR *ref) {
  PowerGrid *result = 0;
  for (PowerGrid *grid : extra.PowerGridA) {
    if (grid && grid->ContainsNode(ref)) {
      result = grid;
      break;
    }
  }
  return result;
}
class BSTObjectArenaScrapAllocBase {
public:
  BSTObjectArenaScrapAllocBase();
  void *pArena;
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};
extern void *FUN_141b138a0(BSTObjectArenaScrapAlloc const *self, unsigned int auiSize);
struct RefSet;
// The set arguments point to the tree header, including its arena allocator.
extern void FUN_140201610(TESObjectREFR &arRadiator, RefSet &arPotentialPoweredSet);
extern class TESForm *FUN_140152c90(unsigned int aiSearchID);
extern bool FUN_1403f4070(TESObjectREFR const *self);
extern bool FUN_1401fc140(class TESObjectREFR const &arRefr);
extern bool FUN_140201930(class TESObjectREFR &arRadiator, class TESObjectREFR &arCheck);
extern bool FUN_1400674e0(RefSet *self, class TESObjectREFR *const &arKey,
                          class TESObjectREFR *const &arValue);
extern void FUN_140203c80(class TESObjectREFR &arPowerRadiator, class TESObjectREFR &arReceiver,
                          Workshop::ExtraData &arExtra);
struct Node {
  TESObjectREFR *keys[6];
  Node *children[7];
  unsigned size;
};

// The three trees call the same policy destructor on their headers.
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
  bool contains(TESObjectREFR *key) const {
    for (Node *node = root; node;) {
      unsigned begin = 0, end = node->size;
      if (end) {
        do {
          unsigned mid = (end + begin) / 2;
          if (key <= node->keys[mid])
            end = mid;
          else
            begin = mid + 1;
        } while (begin < end);
        if (end < node->size && node->keys[end] == key)
          return true;
      }
      node = node->children[end];
    }
    return false;
  }
};
struct CollectAdditions {
  ConnectionArray *connections;
  RefSet *additions;
};
struct RemoveConnection {
  Workshop::ExtraData *extra;
  TESObjectREFR *item;
};
struct AddConnection {
  TESObjectREFR *item;
  Workshop::ExtraData *extra;
};
extern int FUN_1402296d0(Node *, CollectAdditions *const &);
extern int FUN_1402293a0(Node *, RemoveConnection *const &);
extern int FUN_140229630(Node *, AddConnection *const &);
static __forceinline void VisitAdditions(Node *node, AddConnection *const &visitor) {
  if (node && node->size) {
    unsigned count = node->size;
    Node **child = node->children;
    TESObjectREFR **key = node->keys;
    do {
      if (*child && FUN_140229630(*child, visitor) != 1)
        return;
      FUN_140203c80(*visitor->item, **key, *visitor->extra);
      ++key;
      ++child;
    } while (--count);
    if (*child)
      FUN_140229630(*child, visitor);
  }
}
namespace PowerUtils {
// src: PC_PDB_2019 0x140201b10
void UpdateMovingWirelessItem(TESObjectREFR &arItem, Workshop::ExtraData &arExtra) {
  ActorValueInfo *powerRadiation = ActorValue::QInstance().pPOWER_RADIATION;
  if (arItem.GetBaseActorValue(*powerRadiation) > 0.0f) {
    PowerGrid *grid = FindGrid(arExtra, &arItem);
    if (grid) {
      ConnectionArray myGridConnectionsA;
      grid->GatherDirectlyConnected(arItem.GetFormID(), myGridConnectionsA);
      RefSet couldBePoweredSet;
      FUN_140201610(arItem, couldBePoweredSet);
      RefSet deferredRemovalSet;
      for (const GridConnection &connection : myGridConnectionsA) {
        TESObjectREFR *padjRefr =
            static_cast<TESObjectREFR *>(FUN_140152c90(connection.uiConnection));
        if (padjRefr && !FUN_140152c90(connection.uiConnector) &&
            !couldBePoweredSet.contains(padjRefr) && !FUN_1403f4070(padjRefr) &&
            FUN_1401fc140(*padjRefr) && !FUN_140201930(arItem, *padjRefr))
          FUN_1400674e0(&deferredRemovalSet, padjRefr, padjRefr);
      }
      RefSet deferredAdditionSet;
      {
        CollectAdditions collect = {&myGridConnectionsA, &deferredAdditionSet};
        CollectAdditions *visitor = &collect;
        if (couldBePoweredSet.root)
          FUN_1402296d0(couldBePoweredSet.root, visitor);
      }
      {
        RemoveConnection remove = {&arExtra, &arItem};
        RemoveConnection *visitor = &remove;
        if (deferredRemovalSet.root)
          FUN_1402293a0(deferredRemovalSet.root, visitor);
      }
      {
        AddConnection add = {&arItem, &arExtra};
        AddConnection *visitor = &add;
        VisitAdditions(deferredAdditionSet.root, visitor);
      }
    }
  }
  if (FUN_1401fc140(arItem)) {
    PowerGrid *grid = arExtra.GetPowerGrid(arItem);
    if (grid) {
      {
        TESObjectREFR *ppowerRadiator = 0;
        if (grid->UpdateDetectionForWirelessPower(arItem, &ppowerRadiator) &&
            grid->hasWireless(arItem.GetFormID()))
          return;
        if (ppowerRadiator) {
          arExtra.RemoveConnection(arItem, *ppowerRadiator, 0, false);
          if (arExtra.UpdateWirelessConnection(arItem))
            return;
        }
      }
      UpdateReferencePower(arItem, true);
    } else
      arExtra.UpdateWirelessConnection(arItem);
  }
}
} // namespace PowerUtils
