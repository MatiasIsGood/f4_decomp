// src/f4staging/f4blk_140d00000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x140d03010
namespace f4m_140d03010 {
struct ValT_140d03010 { uint64_t a, b, c;  };

struct ScatterEntry_140d03010 {
    uint64_t key;
    ValT_140d03010 value;
    ScatterEntry_140d03010* next;
    ScatterEntry_140d03010(const uint64_t& newKey, const ValT_140d03010& newValue, ScatterEntry_140d03010* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140d03010;
extern ScatterEntry_140d03010* FUN_140d05100(ScatterTable_140d03010* table, ScatterEntry_140d03010* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_140d03010 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140d03010* sentinel;
    bool SetAt(ScatterEntry_140d03010* entries, uint32_t hash, const uint64_t* key, const ValT_140d03010* value);
};

// src: PC_PDB_2019 0x140d03010
bool ScatterTable_140d03010::SetAt(ScatterEntry_140d03010* entries, uint32_t hash, const uint64_t* key, const ValT_140d03010* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140d03010* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140d03010(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140d03010* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140d03010* freeEntry = FUN_140d05100(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_140d03010* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140d03010(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140d03010), entry, sizeof(ScatterEntry_140d03010));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140d03010(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140d03010
