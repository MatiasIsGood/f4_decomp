// src/f4staging/f4blk_140490000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x14049a2a0
namespace f4m_14049a2a0 {
struct ScatterEntry_14049a2a0 {
    uint32_t key;
    uint64_t value;
    ScatterEntry_14049a2a0* next;
    ScatterEntry_14049a2a0(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry_14049a2a0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_14049a2a0;
extern ScatterEntry_14049a2a0* FUN_14049cf50(ScatterTable_14049a2a0* table, ScatterEntry_14049a2a0* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_14049a2a0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14049a2a0* sentinel;
    int SetAtIfNotPresent(ScatterEntry_14049a2a0* entries, uint32_t hash, const uint32_t* key, const uint64_t* value, uint64_t* prevVal);
};

// src: PC_PDB_2019 0x14049a2a0
int ScatterTable_14049a2a0::SetAtIfNotPresent(ScatterEntry_14049a2a0* entries, uint32_t hash, const uint32_t* key, const uint64_t* value, uint64_t* prevVal) {
    int result = 0;
    if (entries) {
        ScatterEntry_14049a2a0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14049a2a0(*key, *value, sentinel);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry_14049a2a0* cur = entry;
            do {
                if (cur->key == *key) {
                    *prevVal = cur->value;
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_14049a2a0* freeEntry = FUN_14049cf50(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_14049a2a0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_14049a2a0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14049a2a0), entry, sizeof(ScatterEntry_14049a2a0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_14049a2a0(*key, *value, sentinel);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14049a2a0
