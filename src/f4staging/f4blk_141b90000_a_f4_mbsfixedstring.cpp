// src/f4staging/f4blk_141b90000_a_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include <new>
#include <string.h>

// @f4 0x141b9aa00
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_141b9aa00 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
namespace Json {
class Value;
}
// The integer constructor takes the destination and a signed default value.
extern void FUN_141489c60(Json::Value *, int);
namespace Json {
class Value {
  union {
    __int64 integer;
    double real;
    void *pointer;
  } value_;
  unsigned type_;
  void *comments_;
  size_t start_, limit_;

public:
  Value(bool);
  Value(int v) { FUN_141489c60(this, v); }
  ~Value();
  bool isMember(const char *) const;
  Value get(const char *, const Value &) const;
  bool asBool() const;
  const char *asCString() const;
  unsigned asUInt() const;
  unsigned size() const;
  const Value &operator[](const char *) const;
  const Value &operator[](unsigned) const;
};
} // namespace Json
extern const char *DAT_1438489d0, *DAT_1438489d8, *DAT_1438489e0,
    *DAT_1438489e8, *DAT_1438489f0, *DAT_1438489f8, *DAT_143848a00,
    *DAT_143848a08, *DAT_143848a10;
extern BSFixedString DAT_145c08ef8, DAT_145c08f00;
extern int FUN_1400431d0(char *, size_t, const char *, ...);
namespace BSCRC32 {
void GenerateCRC(unsigned& crc, unsigned data, unsigned initial);
}
// SetAt receives the kernel, entry array and previous-value functor by address.
extern bool FUN_140cf6000(void *, void *, unsigned, const unsigned &,
                          const BSFixedString &, void *);
// Rehash takes the same kernel address as SetAt.
extern void FUN_140cfb730(void *);
struct DeltaMap {
  void *tableBase;
  struct Kernel {
    struct Entry {
      unsigned key;
      BSFixedString value;
      Entry *next;
      Entry(unsigned index, const BSFixedString &bone, Entry *chain)
          : key(index), value(bone), next(chain) {}
      __forceinline void Create(const unsigned &index,
                                const BSFixedString &bone, Entry *chain) {
        new (this) Entry(index, bone, chain);
      }
    };
    unsigned state, capacity, freeCount, nextFree;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
    __forceinline void Set(const unsigned& key, const BSFixedString& value) {
      SetAt(key, key, value);
    }
    __forceinline void SetFilter(unsigned segment, const char* filter) {
      // Q14: Keep the hash input separate from the key passed by reference.
      const unsigned key = segment;
      SetAt(key, segment, BSFixedString(filter));
    }
    __forceinline void SetAt(const unsigned& key, unsigned hashInput, const BSFixedString& value) {
      unsigned crc;
      BSCRC32::GenerateCRC(crc, hashInput, 0);
      const unsigned hash = crc;
      struct NoOpPreviousValueFunctor {} prev;
      while (!FUN_140cf6000(this, entries, hash, key, value, &prev))
        FUN_140cfb730(this);
    }
    __forceinline Entry *FreeEntry(Entry *table, unsigned mask) {
      Entry *freeEntry = 0;
      const unsigned numFree = freeCount;
      if (!numFree)
        return 0;
      while (!freeEntry) {
        nextFree = (nextFree - 1) & mask;
        if (!table[nextFree].next)
          freeEntry = table + nextFree;
      }
      freeCount = numFree - 1;
      return freeEntry;
    }
    __forceinline bool Put(Entry *table, unsigned hash, const unsigned &key,
                           const BSFixedString &value) {
      if (!table)
        return false;
      unsigned mask = capacity - 1;
      Entry *slot = table + (hash & mask);
      if (!slot->next) {
        slot->Create(key, value, sentinel);
        --freeCount;
        return true;
      }
      Entry *it = slot;
      do {
        if (it->key == key) {
          it->value = value;
          return true;
        }
        it = it->next;
      } while (it != sentinel);
      Entry *freeEntry = FreeEntry(table, capacity - 1);
      if (!freeEntry)
        return false;
      unsigned previousHash;
      BSCRC32::GenerateCRC(previousHash, slot->key, 0);
      Entry *home = table + (previousHash & (capacity - 1));
      if (slot == home) {
        freeEntry->Create(key, value, slot->next);
        slot->next = freeEntry;
      } else {
        while (home->next != slot)
          home = home->next;
        memcpy_s(freeEntry, sizeof(Entry), slot, sizeof(Entry));
        home->next = freeEntry;
        slot->Create(key, value, sentinel);
      }
      return true;
    }
    __forceinline void SetBone(unsigned key, const BSFixedString &value) {
      unsigned crc;
      BSCRC32::GenerateCRC(crc, key, 0);
      const unsigned hash = crc;
      while (!Put(entries, hash, key, value))
        FUN_140cfb730(this);
    }
  } kernel;
};
class BSGeometrySegmentFlagData {
  DeltaMap SegmentDeltas;
  BSFixedString BaseBoneName;

public:
  void ReadFromJson(const Json::Value &arData);
};
// src: PC_PDB_2019 0x141b9aa00
void BSGeometrySegmentFlagData::ReadFromJson(const Json::Value &arData) {
  bool allEnabled = false;
  if (arData.isMember(DAT_1438489e0)) {
    allEnabled = arData.get(DAT_1438489e0, true).asBool();
    BaseBoneName = allEnabled ? DAT_145c08ef8 : DAT_145c08f00;
  } else if (arData.isMember(DAT_1438489f0)) {
    char filterAsString[5];
    FUN_1400431d0(filterAsString, sizeof(filterAsString), "*%u",
                  arData[DAT_1438489f0].asUInt());
    BaseBoneName = filterAsString;
  } else if (arData.isMember(DAT_1438489e8)) {
    BaseBoneName = arData.get(DAT_1438489e8, true).asCString();
  }
  unsigned count = arData.get(DAT_1438489d8, 0).asUInt();
  if (!count)
    return;
  if (arData.isMember(DAT_143848a10)) {
    Json::Value deltas = arData.get(DAT_143848a10, 0);
    for (unsigned i = 0; i < count; ++i)
      SegmentDeltas.kernel.Set(deltas[i].asUInt(),
                               allEnabled ? DAT_145c08f00 : DAT_145c08ef8);
  } else if (arData.isMember(DAT_143848a08)) {
    Json::Value deltas = arData.get(DAT_143848a08, 0);
    for (unsigned i = 0; i < count; ++i) {
      unsigned filter = deltas[i].asUInt();
      char filterAsString[5];
      FUN_1400431d0(filterAsString, sizeof(filterAsString), "*%u",
                    filter >> 24);
      SegmentDeltas.kernel.SetFilter(filter & 0xffffff, filterAsString);
    }
  } else if (arData.isMember(DAT_1438489d0)) {
    Json::Value deltas = arData.get(DAT_1438489d0, 0);
    // The first pass visits every index list even though the sum is unused.
    unsigned total = 0;
    for (unsigned i = 0; i < count; ++i)
      total += deltas[i][DAT_143848a00].size();
    for (unsigned i = 0; i < count; ++i) {
      const Json::Value &bone = deltas[i];
      const Json::Value &indices = bone[DAT_143848a00];
      unsigned length = indices.size();
      for (unsigned j = 0; j < length; ++j) {
        BSFixedString name(bone[DAT_1438489f8].asCString());
        if (BaseBoneName.pData != name.pData)
          SegmentDeltas.kernel.SetBone(indices[j].asUInt(), name);
      }
    }
  }
}
}   // namespace f4m_141b9aa00
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
