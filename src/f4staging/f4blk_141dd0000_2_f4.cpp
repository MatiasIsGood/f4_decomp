// src/f4staging/f4blk_141dd0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x141dd2d40
namespace f4m_141dd2d40 {
struct ScatterEntry_141dd2d40 {
    uint64_t key;
    uint32_t value;
    ScatterEntry_141dd2d40* next;
    ScatterEntry_141dd2d40(const uint64_t& newKey, const uint32_t& newValue, ScatterEntry_141dd2d40* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_141dd2d40;
extern ScatterEntry_141dd2d40* FUN_141dd3580(ScatterTable_141dd2d40* table, ScatterEntry_141dd2d40* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_141dd2d40 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141dd2d40* sentinel;
    int SetAtIfNotPresent(ScatterEntry_141dd2d40* entries, uint32_t hash, const uint64_t* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x141dd2d40
int ScatterTable_141dd2d40::SetAtIfNotPresent(ScatterEntry_141dd2d40* entries, uint32_t hash, const uint64_t* key, const uint32_t* value) {
    int result = 0;
    if (entries) {
        ScatterEntry_141dd2d40* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141dd2d40(*key, *value, sentinel);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry_141dd2d40* cur = entry;
            do {
                if (cur->key == *key) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_141dd2d40* freeEntry = FUN_141dd3580(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_141dd2d40* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_141dd2d40(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141dd2d40), entry, sizeof(ScatterEntry_141dd2d40));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_141dd2d40(*key, *value, sentinel);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141dd2d40
