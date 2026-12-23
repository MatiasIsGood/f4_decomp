// src/f4staging/f4blk_141700000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include <new>
#include <string.h>

// @f4 0x1417036f0
namespace f4m_1417036f0 {
struct hkStringMapOperations {};
template <class Operations, class Allocator> class hkCachedHashMap {
  void *m_elem;
  int m_numElems, m_hashMod;
  Operations m_operations;

public:
  hkCachedHashMap(Operations);
  ~hkCachedHashMap();
};
class hkbSymbolLinker {
  hkArray<hkStringPtr, hkContainerHeapAllocator> m_idToNameMap;
  hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_nameToIdMap;

public:
  hkbSymbolLinker() : m_nameToIdMap(hkStringMapOperations()) {}
};
class hkbBehaviorGraph {
public:
  char graphState[0xc8];
  struct Data {
    char graphData[0x68];
    void *m_stringData;
  } *m_data;
};
struct LoadedBehavior {
  hkbBehaviorGraph *behavior;
};
template <class T, unsigned N> class BSTSmallArray {
  unsigned capacity;
  union {
    T *heap;
    T storage[N];
  };

public:
  unsigned size;
  const T &operator[](unsigned i) const { return (capacity >> 31 ? storage : heap)[i]; }
};
extern void FUN_1418b23c0(class hkbBehaviorGraph &behavior, class hkbSymbolLinker &attributeLinker);
extern void FUN_1418b2450(class hkbBehaviorGraph &behavior, class hkbSymbolLinker &variableLinker);
extern void FUN_1418b24e0(class hkbBehaviorGraph &behavior, class hkbSymbolLinker &eventLinker);
extern void FUN_1418b2850(class hkbBehaviorGraph &behavior, class hkbSymbolLinker &characterPropertyLinker);
extern void FUN_1418b4600(class hkbBehaviorGraph &rootBehavior, class hkbBehaviorGraph &subBehavior,
                          class hkbSymbolLinker *attributeLinker, class hkbSymbolLinker *variableLinker,
                          class hkbSymbolLinker *eventLinker, class hkbSymbolLinker *characterPropertyLinker);
namespace BShkbUtils {
// src: PC_PDB_2019 0x1417036f0
void LinkSubBehaviorSymbols(hkbBehaviorGraph &arRootSubBehavior,
                            const BSTSmallArray<LoadedBehavior, 1> &arLoadedSubBehaviorA) {
  if (arRootSubBehavior.m_data && arRootSubBehavior.m_data->m_stringData) {
    hkbSymbolLinker hkbattributeSymbolLinker, hkbvariableSymbolLinker, hkbeventSymbolLinker,
        hkbcharacterPropertySymbolLinker;
    FUN_1418b23c0(arRootSubBehavior, hkbattributeSymbolLinker);
    FUN_1418b2450(arRootSubBehavior, hkbvariableSymbolLinker);
    FUN_1418b24e0(arRootSubBehavior, hkbeventSymbolLinker);
    FUN_1418b2850(arRootSubBehavior, hkbcharacterPropertySymbolLinker);
    for (unsigned i = 1; i < arLoadedSubBehaviorA.size; ++i)
      if (arLoadedSubBehaviorA[i].behavior)
        FUN_1418b4600(arRootSubBehavior, *arLoadedSubBehaviorA[i].behavior, &hkbattributeSymbolLinker,
                      &hkbvariableSymbolLinker, &hkbeventSymbolLinker, &hkbcharacterPropertySymbolLinker);
  }
}
}
}   // namespace f4m_1417036f0

// @f4 0x141703c80
namespace f4m_141703c80 {
class BSFixedString {
public:
  BSFixedString(const char *);
  BSFixedString(const BSFixedString &);
  BSFixedString &operator=(const BSFixedString &);
  ~BSFixedString();
  const char *data;
};

extern void FUN_141b10830(unsigned int &aiCRC, unsigned __int64 auiData,
                          unsigned int aInitialValue);
extern void FUN_14170e690(void *self);

class hkbSymbolLinker {
public:
  hkArray<hkStringPtr> m_idToNameMap;
};

struct BSTDefaultScatterTable;

template <class K, class V, class S> class BSTHashMap;

struct BSTScatterTableBase {
  struct Entry {
    BSFixedString key;
    int value;
    Entry *next;
    Entry(const BSFixedString &k, const int &v, Entry *n)
        : key(k), value(v), next(n) {}
  };
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  Entry *getFree(Entry *cells) {
    Entry *slot = 0;
    unsigned remaining = freeCount;
    if (remaining) {
      do {
        freeIndex = (freeIndex - 1) & (capacity - 1);
        Entry *entry = cells + freeIndex;
        if (!entry->next)
          slot = entry;
      } while (!slot);
      freeCount = remaining - 1;
    }
    return slot;
  }
  bool updateExisting(Entry *entry, const BSFixedString &key,
                      const int &value) {
    do {
      if (entry->key.data == key.data) {
        entry->value = value;
        return true;
      }
      entry = entry->next;
    } while (entry != sentinel);
    return false;
  }
  __forceinline void SetAt(const BSFixedString &key, const int &value) {
    unsigned secondHash;
    FUN_141b10830(secondHash, (unsigned __int64)key.data, 0);
    const unsigned hash = secondHash;
    for (;;) {
      Entry *cells = entries;
      if (cells) {
        Entry *entry = cells + (size_t(hash) & (capacity - 1));
        if (!entry->next) {
          new (entry) Entry(key, value, sentinel);
          --freeCount;
          break;
        }
        if (updateExisting(entry, key, value))
          break;
        Entry *slot = getFree(cells);
        if (slot) {
          unsigned homeHash;
          FUN_141b10830(homeHash, (unsigned __int64)entry->key.data, 0);
          Entry *home = cells + (size_t(homeHash) & (capacity - 1));
          if (entry == home) {
            new (slot) Entry(key, value, entry->next);
            entry->next = slot;
          } else {
            while (home->next != entry)
              home = home->next;
            memcpy_s(slot, sizeof(Entry), entry, sizeof(Entry));
            home->next = slot;
            new (entry) Entry(key, value, sentinel);
          }
          break;
        }
      }
      FUN_14170e690(this);
    }
  }
};

template <> class BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> {
public:
  void *vptr;
  BSTScatterTableBase table;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  bool SetSize(unsigned);
  void Clear() {
    T *items = static_cast<T *>(this->data);
    if (items) {
      unsigned count = size;
      for (unsigned i = 0; i < count; ++i)
        items[i].~T();
      this->Deallocate();
      size = 0;
    }
  }
  T &operator[](unsigned i) { return static_cast<T *>(this->data)[i]; }
};
namespace BShkbUtils {
// src: PC_PDB_2019 0x141703c80
void RetrieveEventNamesAndIDsFromSymbolLinker(
    const hkbSymbolLinker &arEventLinker,
    BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> &armEventToID,
    BSTArray<BSFixedString, BSTArrayHeapAllocator> &arEventNamesA,
    const char *apNameToPrint) {
  arEventNamesA.Clear();
  arEventNamesA.SetSize(arEventLinker.m_idToNameMap.getSize());
  for (int i = 0; i < arEventLinker.m_idToNameMap.getSize(); ++i) {
    BSFixedString eventName(arEventLinker.m_idToNameMap[i].cString());
    arEventNamesA[i] = eventName;
    armEventToID.table.SetAt(eventName, i);
  }
}
} // namespace BShkbUtils
}   // namespace f4m_141703c80

// @f4 0x141703ed0
namespace f4m_141703ed0 {
class BSFixedString {
public:
  BSFixedString(const char *);
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
  const char *data;
};

extern void FUN_141b10830(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
extern void FUN_14170e690(void *self);

class hkbSymbolLinker {
public:
  hkArray<hkStringPtr> m_idToNameMap;
};

struct BSTDefaultScatterTable;

template <class K, class V, class S> class BSTHashMap;

struct BSTScatterTableBase {
  struct Entry {
    BSFixedString key;
    int value;
    Entry *next;
    Entry(const BSFixedString &k, const int &v, Entry *n) : key(k), value(v), next(n) {}
  };
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  Entry *getFree(Entry *cells) {
    Entry *slot = 0;
    unsigned remaining = freeCount;
    if (remaining) {
      do {
        freeIndex = (freeIndex - 1) & (capacity - 1);
        Entry *entry = cells + freeIndex;
        if (!entry->next)
          slot = entry;
      } while (!slot);
      freeCount = remaining - 1;
    }
    return slot;
  }
  bool updateExisting(Entry *entry, const BSFixedString &key, const int &value) {
    do {
      if (entry->key.data == key.data) {
        entry->value = value;
        return true;
      }
      entry = entry->next;
    } while (entry != sentinel);
    return false;
  }
  __forceinline void SetAt(const BSFixedString &key, const int &value) {
    unsigned secondHash;
    FUN_141b10830(secondHash, (unsigned __int64)key.data, 0);
    const unsigned hash = secondHash;
    for (;;) {
      Entry *cells = entries;
      if (cells) {
        Entry *entry = cells + (size_t(hash) & (capacity - 1));
        if (!entry->next) {
          new (entry) Entry(key, value, sentinel);
          --freeCount;
          break;
        }
        if (updateExisting(entry, key, value))
          break;
        Entry *slot = getFree(cells);
        if (slot) {
          unsigned homeHash;
          FUN_141b10830(homeHash, (unsigned __int64)entry->key.data, 0);
          Entry *home = cells + (size_t(homeHash) & (capacity - 1));
          if (entry == home) {
            new (slot) Entry(key, value, entry->next);
            entry->next = slot;
          } else {
            while (home->next != entry)
              home = home->next;
            memcpy_s(slot, sizeof(Entry), entry, sizeof(Entry));
            home->next = slot;
            new (entry) Entry(key, value, sentinel);
          }
          break;
        }
      }
      FUN_14170e690(this);
    }
  }
};

template <> class BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> {
public:
  void *vptr;
  BSTScatterTableBase table;
};

namespace BShkbUtils {
// src: PC_PDB_2019 0x141703ed0
void RetrieveVariableNamesAndIDsFromSymbolLinker(
    const hkbSymbolLinker &arVariableLinker,
    BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> &armVariableToID,
    const BSFixedString &arProjectName) {
  for (int i = 0; i < arVariableLinker.m_idToNameMap.getSize(); ++i) {
    BSFixedString variableName(arVariableLinker.m_idToNameMap[i].cString());
    armVariableToID.table.SetAt(variableName, i);
  }
}
}
}   // namespace f4m_141703ed0
