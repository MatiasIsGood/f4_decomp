// src/f4staging/f4blk_142800000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x14280b6d0
namespace f4m_14280b6d0 {
struct ValT_14280b6d0 { uint64_t a; uint64_t b; ValT_14280b6d0(const ValT_14280b6d0& o) : a(o.a), b(o.b) {} ValT_14280b6d0& operator=(const ValT_14280b6d0& o) { if (&o != this) { a = o.a; b = o.b; } return *this; } };

struct ScatterEntry_14280b6d0 {
    uint32_t key;
    ValT_14280b6d0 value;
    ScatterEntry_14280b6d0* next;
    ScatterEntry_14280b6d0(const uint32_t& newKey, const ValT_14280b6d0& newValue, ScatterEntry_14280b6d0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_14280b6d0;
extern ScatterEntry_14280b6d0* FUN_14280ce60(ScatterTable_14280b6d0* table, ScatterEntry_14280b6d0* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_14280b6d0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14280b6d0* sentinel;
    bool SetAt(ScatterEntry_14280b6d0* entries, uint32_t hash, const uint32_t* key, const ValT_14280b6d0* value);
};

// src: PC_PDB_2019 0x14280b6d0
bool ScatterTable_14280b6d0::SetAt(ScatterEntry_14280b6d0* entries, uint32_t hash, const uint32_t* key, const ValT_14280b6d0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14280b6d0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14280b6d0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14280b6d0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_14280b6d0* freeEntry = FUN_14280ce60(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_14280b6d0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_14280b6d0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14280b6d0), entry, sizeof(ScatterEntry_14280b6d0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_14280b6d0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14280b6d0

// @f4 0x14280b870
namespace f4m_14280b870 {
struct ValT_14280b870 { uint64_t a; uint64_t b; ValT_14280b870(const ValT_14280b870& o) : a(o.a), b(o.b) {} ValT_14280b870& operator=(const ValT_14280b870& o) { if (&o != this) { a = o.a; b = o.b; } return *this; } };

struct ScatterEntry_14280b870 {
    uint64_t key;
    ValT_14280b870 value;
    ScatterEntry_14280b870* next;
    ScatterEntry_14280b870(const uint64_t& newKey, const ValT_14280b870& newValue, ScatterEntry_14280b870* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_14280b870;
extern ScatterEntry_14280b870* FUN_14280ceb0(ScatterTable_14280b870* table, ScatterEntry_14280b870* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_14280b870 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14280b870* sentinel;
    bool SetAt(ScatterEntry_14280b870* entries, uint32_t hash, const uint64_t* key, const ValT_14280b870* value);
};

// src: PC_PDB_2019 0x14280b870
bool ScatterTable_14280b870::SetAt(ScatterEntry_14280b870* entries, uint32_t hash, const uint64_t* key, const ValT_14280b870* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14280b870* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14280b870(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14280b870* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_14280b870* freeEntry = FUN_14280ceb0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_14280b870* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_14280b870(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14280b870), entry, sizeof(ScatterEntry_14280b870));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_14280b870(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14280b870
