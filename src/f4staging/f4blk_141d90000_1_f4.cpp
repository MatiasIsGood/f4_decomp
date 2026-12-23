// src/f4staging/f4blk_141d90000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x141d91270
namespace f4m_141d91270 {
struct MaterialData_141d91270 {
    uint32_t a;
    uint32_t b;
};

struct ScatterEntry_141d91270 {
    MaterialData_141d91270 key;
    uint16_t value;
    ScatterEntry_141d91270* next;
    ScatterEntry_141d91270(const MaterialData_141d91270& newKey, const uint16_t& newValue, ScatterEntry_141d91270* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_141d91270;
extern ScatterEntry_141d91270* FUN_141d94da0(ScatterTable_141d91270* table, ScatterEntry_141d91270* entries);
extern void FUN_141b10830(uint32_t* outHash, MaterialData_141d91270 key, uint32_t seed);

struct ScatterTable_141d91270 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141d91270* sentinel;
    bool SetAt(ScatterEntry_141d91270* entries, uint32_t hash, const MaterialData_141d91270* key, const uint16_t* value);
};

// src: PC_PDB_2019 0x141d91270
bool ScatterTable_141d91270::SetAt(ScatterEntry_141d91270* entries, uint32_t hash, const MaterialData_141d91270* key, const uint16_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_141d91270* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141d91270(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141d91270* cur = entry;
            do {
                if (cur->key.a == key->a && cur->key.b == key->b) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_141d91270* freeEntry = FUN_141d94da0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_141d91270* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_141d91270(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141d91270), entry, sizeof(ScatterEntry_141d91270));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_141d91270(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141d91270
