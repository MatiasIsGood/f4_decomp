// src/f4staging/f4blk_140610000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1406112e0
namespace f4m_1406112e0 {
// src: TESRace record loader and its idle chatter subrecords.
struct TESRace;
struct IdleChatterTime {
  float minimum, maximum;
};
struct IdleChatterTimeEntry {
  TESRace *key;
  IdleChatterTime value;
  IdleChatterTimeEntry *next;
};
struct OverwriteExisting {};
extern void FUN_141b10830(unsigned *result, TESRace *key, unsigned seed);
struct IdleChatterTimeMap {
  unsigned state, capacity, freeCount, lastFree;
  IdleChatterTimeEntry *end;
  void *allocator;
  IdleChatterTimeEntry *entries;
  bool FUN_14060b310(IdleChatterTimeEntry *, unsigned, TESRace *const &,
                     const IdleChatterTime &, const OverwriteExisting &);
  void FUN_140610050();

  static unsigned hash(TESRace *key) {
    unsigned result;
    FUN_141b10830(&result, key, 0);
    return result;
  }
  bool find(TESRace *const &key, IdleChatterTime &result) const {
    size_t index = hash(key);
    IdleChatterTimeEntry *match = 0;
    if (entries) {
      IdleChatterTimeEntry *entry = entries + ((capacity - 1) & index);
      if (entry && entry->next) {
        while (entry && entry->key != key) {
          entry = entry->next;
          if (!entry)
            break;
          if (entry == end)
            return false;
        }
        match = entry;
      }
    }
    if (match) {
      result = match->value;
      return true;
    }
    return false;
  }
  void insert(TESRace *key, const IdleChatterTime &value) {
    unsigned index = hash(key);
    OverwriteExisting overwrite;
    while (!FUN_14060b310(entries, index, key, value, overwrite))
      FUN_140610050();
  }
};
extern IdleChatterTimeMap DAT_143715fc8;

void FUN_1406112e0(TESRace *key, float amount) {
  IdleChatterTime value = {0.0f, 0.0f};
  TESRace *target = key;
  bool found = DAT_143715fc8.find(target, value);
  if ((!found || value.minimum == 0.0f) && amount == 0.0f) {
    size_t index = DAT_143715fc8.hash(key);
    if (!DAT_143715fc8.entries)
      return;
    IdleChatterTimeEntry *entry =
        DAT_143715fc8.entries + ((DAT_143715fc8.capacity - 1) & index);
    if (!entry->next)
      return;
    IdleChatterTimeEntry *previous = 0;
    do {
      if (entry->key == key) {
        IdleChatterTimeEntry *next = entry->next;
        if (next == DAT_143715fc8.end) {
          if (previous)
            previous->next = DAT_143715fc8.end;
          entry->next = 0;
        } else {
          entry->next = 0;
          memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
          next->next = 0;
        }
        ++DAT_143715fc8.freeCount;
        return;
      }
      previous = entry;
      entry = entry->next;
    } while (entry != DAT_143715fc8.end);
  } else {
    value.maximum = amount;
    DAT_143715fc8.insert(key, value);
  }
}
}   // namespace f4m_1406112e0

// @f4 0x140611520
namespace f4m_140611520 {
// src: TESRace record loader and its idle chatter subrecords.
struct TESRace;
struct IdleChatterTime {
  float minimum, maximum;
};
struct IdleChatterTimeEntry {
  TESRace *key;
  IdleChatterTime value;
  IdleChatterTimeEntry *next;
};
struct OverwriteExisting {};
extern void FUN_141b10830(unsigned *result, TESRace *key, unsigned seed);
struct IdleChatterTimeMap {
  unsigned state, capacity, freeCount, lastFree;
  IdleChatterTimeEntry *end;
  void *allocator;
  IdleChatterTimeEntry *entries;
  bool FUN_14060b310(IdleChatterTimeEntry *, unsigned, TESRace *const &,
                     const IdleChatterTime &, const OverwriteExisting &);
  void FUN_140610050();

  static unsigned hash(TESRace *key) {
    unsigned result;
    FUN_141b10830(&result, key, 0);
    return result;
  }
  bool find(TESRace *const &key, IdleChatterTime &result) const {
    size_t index = hash(key);
    IdleChatterTimeEntry *match = 0;
    if (entries) {
      IdleChatterTimeEntry *entry = entries + ((capacity - 1) & index);
      if (entry && entry->next) {
        while (entry && entry->key != key) {
          entry = entry->next;
          if (!entry)
            break;
          if (entry == end)
            return false;
        }
        match = entry;
      }
    }
    if (match) {
      result = match->value;
      return true;
    }
    return false;
  }
  void insert(TESRace *key, const IdleChatterTime &value) {
    unsigned index = hash(key);
    OverwriteExisting overwrite;
    while (!FUN_14060b310(entries, index, key, value, overwrite))
      FUN_140610050();
  }
};
extern IdleChatterTimeMap DAT_143715fc8;

void FUN_140611520(TESRace *key, float amount) {
  IdleChatterTime value = {0.0f, 0.0f};
  TESRace *target = key;
  bool found = DAT_143715fc8.find(target, value);
  if ((!found || value.maximum == 0.0f) && amount == 0.0f) {
    size_t index = DAT_143715fc8.hash(key);
    if (!DAT_143715fc8.entries)
      return;
    IdleChatterTimeEntry *entry =
        DAT_143715fc8.entries + ((DAT_143715fc8.capacity - 1) & index);
    if (!entry->next)
      return;
    IdleChatterTimeEntry *previous = 0;
    do {
      if (entry->key == key) {
        IdleChatterTimeEntry *next = entry->next;
        if (next == DAT_143715fc8.end) {
          if (previous)
            previous->next = DAT_143715fc8.end;
          entry->next = 0;
        } else {
          entry->next = 0;
          memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
          next->next = 0;
        }
        ++DAT_143715fc8.freeCount;
        return;
      }
      previous = entry;
      entry = entry->next;
    } while (entry != DAT_143715fc8.end);
  } else {
    value.minimum = amount;
    DAT_143715fc8.insert(key, value);
  }
}
}   // namespace f4m_140611520
