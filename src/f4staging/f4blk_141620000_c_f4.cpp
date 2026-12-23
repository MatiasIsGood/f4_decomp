// src/f4staging/f4blk_141620000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14162c140
namespace f4m_14162c140 {
class BSFixedString {
public:
  BSFixedString();
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
  const char *data;
};
extern void FUN_141b10830(unsigned *, const char *, unsigned);
extern void FUN_141643a10(void *);

struct ScatterTable {
  void *vptr;
  struct Entry {
    BSFixedString key;
    float value;
    Entry *next;
    Entry(const BSFixedString &k, const float &v, Entry *n) : key(k), value(v), next(n) {}
  };
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline void insert(const BSFixedString &key, const float &value) {
    unsigned secondHash;
    FUN_141b10830(&secondHash, key.data, 0);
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
          FUN_141b10830(&homeHash, entry->key.data, 0);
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
      FUN_141643a10(&metadata);
    }
  }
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
  bool updateExisting(Entry *entry, const BSFixedString &key, const float &value) {
    do {
      if (entry->key.data == key.data) {
        entry->value = value;
        return true;
      }
      entry = entry->next;
    } while (entry != sentinel);
    return false;
  }
  __forceinline bool find(const BSFixedString &key, float &out) const {
    unsigned hash;
    FUN_141b10830(&hash, key.data, 0);
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + (hash & (capacity - 1));
      if (e && e->next) {
        do {
          if (e->key.data == key.data) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    bool exists = found != 0;
    if (exists)
      out = found->value;
    return exists;
  }
};

class IAnimationStreamRead {
public:
  virtual ~IAnimationStreamRead();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void ReadFloat(float &);
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void ReadString(BSFixedString &);
};

typedef ScatterTable ScrapHashMap;

namespace {
// src: PC_PDB_2019 0x14162c140
void ReadNodeData(IAnimationStreamRead &arReadFrom, ScrapHashMap &arDataMap,
                  unsigned auiNumItems) {
  BSFixedString readDataName;
  for (unsigned i = 0; i < auiNumItems; ++i) {
    float readData;
    arReadFrom.ReadString(readDataName);
    arReadFrom.ReadFloat(readData);
    float oldValue;
    arDataMap.find(readDataName, oldValue);
    arDataMap.insert(readDataName, readData);
  }
}
}
}   // namespace f4m_14162c140
