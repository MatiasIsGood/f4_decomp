// src/f4staging/f4blk_141720000_1_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"

// @f4 0x141721b10
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_141721b10 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class hkbVariableValue {
public:
  int m_value;
};
class BShkbAnimationGraph;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy> class BSTSmartPointer {
public:
  T *pPtr;
};
struct AnimVariableCacheInfo {
  BSFixedString variableName;
  hkbVariableValue *variableSlot;
};
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T &operator[](unsigned index) {
    return static_cast<T *>(this->QBuffer())[index];
  }
};
typedef BSTArray<AnimVariableCacheInfo, BSTArrayHeapAllocator> VariableCache;
typedef BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>
    GraphPointer;
extern bool DAT_14382f3c8;
extern bool FUN_141722320(const AnimVariableCacheInfo &entry, const char *name);
extern hkbVariableValue *FUN_1417217f0(const BSFixedString &name,
                                       BShkbAnimationGraph &graph);
extern unsigned FUN_141721990(VariableCache *cache, const BSFixedString &name,
                              hkbVariableValue *slot);
extern bool FUN_141626b10(BShkbAnimationGraph *graph, const BSFixedString &name,
                          int &value);

static __forceinline AnimVariableCacheInfo *
findCachedVariable(VariableCache &cache, const char *name) {
  unsigned found = ~0u;
  unsigned count = cache.size;
  for (unsigned i = 0; i < count && found == ~0u; ++i) {
    if (FUN_141722320(cache[i], name))
      found = i;
  }
  return found == ~0u ? 0 : &cache[found];
}

template <class T>
bool GetGraphVariableFromCacheHelper(const BSFixedString &, T &,
                                     VariableCache &, const GraphPointer &,
                                     BSSpinLock &);

// src: shared symbol map 0x141721b10
template <>
bool GetGraphVariableFromCacheHelper<int>(const BSFixedString &name, int &value,
                                          VariableCache &cache,
                                          const GraphPointer &graph,
                                          BSSpinLock &lock) {
  bool result = false;
  if (graph.pPtr) {
    bool queryGraph = !DAT_14382f3c8;
    if (cache.QAllocSize() > 0 && !queryGraph) {
      const char *key = name.QString();
      AnimVariableCacheInfo *entry = findCachedVariable(cache, key);
      if (!entry && cache.size < cache.QAllocSize()) {
        BSAutoLock<BSSpinLock> guard(lock);
        entry = findCachedVariable(cache, key);
        if (!entry && cache.size < cache.QAllocSize()) {
          hkbVariableValue *slot = FUN_1417217f0(name, *graph.pPtr);
          entry = &cache[FUN_141721990(&cache, name, slot)];
        }
      }
      queryGraph = !entry;
      if (entry && entry->variableSlot) {
        value = entry->variableSlot->m_value;
        result = true;
      }
    }
    if (!result && queryGraph)
      result = FUN_141626b10(graph.pPtr, name, value);
  }
  return result;
}
}   // namespace f4m_141721b10
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
