// src/f4staging/f4blk_1402a0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x1402a4bc0
namespace f4m_1402a4bc0 {
template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
  T *begin() const { return size == 0 ? 0 : static_cast<T *>(data); }
  T *end() const { return size == 0 ? 0 : static_cast<T *>(data) + size; }
};

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry {
  K key;
  V value;
  BSTScatterTableEntry *next;
};
template <class E> class BSTScatterTableScrapAllocator {
public:
  ScrapHeap *pScrapHeap;
};
template <class K, class V, class S, class H, class A, unsigned N>
struct BSTScatterTableTraits {
  typedef A Allocator;
};
extern char DAT_1436dfe24;
namespace BGSCharacterTint {
struct PositionMap;
}
template <class Traits> class BSTScatterTableBase {
public:
  BSTScatterTableBase() {
    uiSize = 0;
    uiFree = 0;
    uiLastFree = 0;
    pTerminator = &DAT_1436dfe24;
    allocator.pScrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
    pTable = 0;
  }
  unsigned uiPad;
  unsigned uiSize, uiFree, uiLastFree;
  void *pTerminator;
  typename Traits::Allocator allocator;
  void *pTable;

protected:
  ~BSTScatterTableBase();
  friend struct BGSCharacterTint::PositionMap;
};

namespace BGSCharacterTint {
class Entry;
namespace Template {
class Groups;
}

typedef BSTScatterTableBase<BSTScatterTableTraits<
    Entry *, unsigned, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<Entry *>,
    BSTScatterTableScrapAllocator<BSTScatterTableEntry<
        Entry *, unsigned, BSTScatterTableDefaultKVStorage> >,
    8> >
    PositionTable;

struct PositionMap {
  void *policy;
  PositionTable table;
};

struct PositionFinder {
  Entry **ppEntry;
  PositionMap *pMap;
  unsigned *pCursor;
};
}

extern void FUN_1402a8750(const BGSCharacterTint::Template::Groups *self,
                          BGSCharacterTint::PositionFinder *functor);

namespace {
struct PositionSorter {
  BGSCharacterTint::PositionMap *pMap;
};
}

typedef BSTArray<BGSCharacterTint::Entry *, BSTArrayHeapAllocator> EntryArray;

extern unsigned FUN_1402a7b80(EntryArray &, const PositionSorter &, unsigned,
                              unsigned);
extern void FUN_1402a7c70(EntryArray &, const PositionSorter &, unsigned,
                          unsigned);

namespace BGSCharacterTint {
class Entries {
public:
  EntryArray EntriesA;
  void Sort(const Template::Groups *apTemplate);
};

// src: PC_PDB_2019 0x1402a4bc0
void Entries::Sort(const Template::Groups *apTemplate) {
  if (!apTemplate)
    return;
  PositionMap positionInTemplateMap;
  Entry *const *it = EntriesA.begin();
  Entry *const *end = EntriesA.end();
  for (; it != end; ++it) {
    Entry *pentry = *it;
    unsigned uicursor = 0;
    PositionFinder finder = {&pentry, &positionInTemplateMap, &uicursor};
    FUN_1402a8750(apTemplate, &finder);
  }
  {
    PositionSorter sorter = {&positionInTemplateMap};
    if (EntriesA.size > 1) {
    unsigned last = EntriesA.size - 1;
    if (last > 0) {
      unsigned pivot = FUN_1402a7b80(EntriesA, sorter, 0, last);
      if (pivot)
        FUN_1402a7c70(EntriesA, sorter, 0, pivot - 1);
      if (pivot < EntriesA.size - 1)
        FUN_1402a7c70(EntriesA, sorter, pivot + 1, last);
    }
    }
  }
}
}
}   // namespace f4m_1402a4bc0
