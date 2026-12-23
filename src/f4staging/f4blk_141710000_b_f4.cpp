// src/f4staging/f4blk_141710000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include <new>

// @f4 0x14171b7b0
namespace f4m_14171b7b0 {
class hkbBehaviorGraph;
struct LoadedBehavior {
  hkbBehaviorGraph *behavior;
};
template <class T, int N> class BSTSmallArray;
template <>
class BSTSmallArray<LoadedBehavior, 1>
    : public BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8>> {
  // The high capacity bit selects the inline element instead of a heap pointer.
  struct Buffer {
    unsigned capacity;
    union {
      LoadedBehavior *heap;
      LoadedBehavior storage[1];
    };
  };

public:
  const LoadedBehavior &operator[](unsigned i) const {
    const Buffer &buffer = *reinterpret_cast<const Buffer *>(ExtendedBuffer);
    return (buffer.capacity >> 31 ? buffer.storage : buffer.heap)[i];
  }
};
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}
class hkbBehaviorGraph {
public:
  void setData(class hkbBehaviorGraphData *);
};
class IDDQueueCollection;
class BehaviorCleanupQueue;
// The queue takes the address of the loaded graph handle and a separate cleanup queue.
extern void FUN_141717d60(IDDQueueCollection *, hkbBehaviorGraph *const &,
                          BehaviorCleanupQueue *);
namespace BShkbUtils {
void ClearLoadedBehaviorInfo(hkbBehaviorGraph &);
}
struct BehaviorGraphCounts {
  unsigned count : 31;
  unsigned returned : 1;
};
template <class V> struct BehaviorMap {
  struct Slot {
    hkbBehaviorGraph *key;
    V value;
    Slot *next;
    Slot(hkbBehaviorGraph *const &k, const V &v, Slot *n) : key(k), value(v), next(n) {}
  };

  unsigned policy;
  unsigned capacity, freeCount, freeIndex;
  Slot *sentinel;
  void *allocator;
  Slot *entries;

  static unsigned hash(hkbBehaviorGraph *graph) {
    unsigned crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(graph), 0);
    return crc;
  }
  bool get(hkbBehaviorGraph *key, V &value) const {
    unsigned crc = hash(key);
    Slot *found = 0;
    if (entries) {
      Slot *entry = entries + (crc & (size_t)(capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
  __forceinline void remove(hkbBehaviorGraph *key) {
    unsigned crc = hash(key);
    if (!entries)
      return;
    Slot *entry = entries + (crc & (size_t)(capacity - 1));
    if (!entry->next)
      return;
    Slot *previous = 0;
    do {
      if (entry->key == key) {
        Slot *next = entry->next;
        if (next == sentinel) {
          if (previous)
            previous->next = sentinel;
          entry->next = 0;
          ++freeCount;
          return;
        } else {
          entry->next = 0;
          memcpy_s(entry, sizeof(Slot), next, sizeof(Slot));
          next->next = 0;
          ++freeCount;
          return;
        }
      }
      previous = entry;
      entry = entry->next;
    } while (entry != sentinel);
  }
  void set(hkbBehaviorGraph *const &key, const V &value);
};
typedef BehaviorMap<BehaviorGraphCounts> GraphTable;
typedef GraphTable::Slot GraphEntry;
struct NoOpPreviousValueFunctor {};
// Entry allocation receives the kernel and its slot array. Growth takes the kernel alone.
extern GraphEntry *FUN_14171a3b0(GraphTable *, GraphEntry *);
extern void FUN_14171b410(GraphTable *);
// SetAt receives the kernel and slots separately, with the counts and handler by reference.
// @f4-second-body 0x1417184a0
bool FUN_1417184a0(GraphTable *self, GraphEntry *apTable, unsigned auiHashValue,
                   hkbBehaviorGraph *const &aKey, const BehaviorGraphCounts &aValue,
                   NoOpPreviousValueFunctor &arPreviousValueHandler) {
  bool result = false;
  if (apTable) {
    GraphEntry *slot = &apTable[(self->capacity - 1) & size_t(auiHashValue)];
    if (!slot->next) {
      new (slot) GraphEntry(aKey, aValue, self->sentinel);
      --self->freeCount;
      result = true;
    } else {
      GraphEntry *current = slot;
      do {
        if (current->key == aKey) {
          current->value = aValue;
          result = true;
          break;
        }
        current = current->next;
      } while (current != self->sentinel);
      if (!result) {
        GraphEntry *available = FUN_14171a3b0(self, apTable);
        if (available) {
          unsigned hash;
          BSCRC32::GenerateCRC(hash, reinterpret_cast<size_t>(slot->key), 0);
          GraphEntry *head = &apTable[(self->capacity - 1) & size_t(hash)];
          if (slot == head) {
            new (available) GraphEntry(aKey, aValue, slot->next);
            slot->next = available;
          } else {
            while (head->next != slot)
              head = head->next;
            memcpy_s(available, sizeof(GraphEntry), slot, sizeof(GraphEntry));
            head->next = available;
            new (slot) GraphEntry(aKey, aValue, self->sentinel);
          }
          result = true;
        }
      }
    }
  }
  return result;
}
template <>
__forceinline void GraphTable::set(hkbBehaviorGraph *const &key,
                                   const BehaviorGraphCounts &value) {
  NoOpPreviousValueFunctor ignore;
  unsigned crc = hash(key);
  while (!FUN_1417184a0(this, entries, crc, key, value, ignore))
    FUN_14171b410(this);
}
template <class V> struct GraphMap {
  struct HashPolicy {
  } policy;
  BehaviorMap<V> kernel;
};
extern IDDQueueCollection *DAT_145a73d10;
extern BehaviorCleanupQueue *DAT_145b05780;
extern __declspec(thread) unsigned DAT_146a8c9c0;

class MemoryContext {
  unsigned previous;

public:
  explicit MemoryContext(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

class UniqueBehaviorServerHelper
    : public BSTSingletonSDM<UniqueBehaviorServerHelper, BSTSingletonSDMOpStaticBuffer> {
  typedef BehaviorGraphCounts BehaviorGraphData;
  BSSpinLock InternalsLock;
  GraphMap<BehaviorGraphData> UniqueBehaviorMap;
  GraphMap<hkbBehaviorGraph *> UniqueBehaviorToOriginalMap;

public:
  void ReturnBehaviors(const BSTSmallArray<LoadedBehavior, 1> &);
};

// src: PC_PDB_2019 0x14171b7b0
void UniqueBehaviorServerHelper::ReturnBehaviors(
    const BSTSmallArray<LoadedBehavior, 1> &arBehaviorToReturnA) {
  BSAutoLock<BSSpinLock> lock(InternalsLock);
  for (unsigned i = 0; i < arBehaviorToReturnA.size; ++i) {
    hkbBehaviorGraph *poriginalBehavior = arBehaviorToReturnA[i].behavior;
    bool returnedOriginal = false;
    if (UniqueBehaviorToOriginalMap.kernel.get(arBehaviorToReturnA[i].behavior,
                                               poriginalBehavior)) {
      MemoryContext context(0x7a);
      UniqueBehaviorToOriginalMap.kernel.remove(arBehaviorToReturnA[i].behavior);
      if (DAT_145a73d10) {
        arBehaviorToReturnA[i].behavior->setData(0);
        FUN_141717d60(DAT_145a73d10, arBehaviorToReturnA[i].behavior, DAT_145b05780);
      }
    } else {
      BShkbUtils::ClearLoadedBehaviorInfo(*poriginalBehavior);
      returnedOriginal = true;
    }
    BehaviorGraphData graphData;
    if (poriginalBehavior && UniqueBehaviorMap.kernel.get(poriginalBehavior, graphData)) {
      if (--graphData.count == 0)
        UniqueBehaviorMap.kernel.remove(poriginalBehavior);
      else {
        graphData.returned = graphData.returned || returnedOriginal;
        UniqueBehaviorMap.kernel.set(poriginalBehavior, graphData);
      }
    }
  }
}
}   // namespace f4m_14171b7b0
