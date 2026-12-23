// src/f4staging/f4blk_140270000_d_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <string.h>
#include <new>

// @f4 0x14027d810
namespace f4m_14027d810 {
struct ScatterEntry_14027d810 {
    NiPoint3 key;
    uint32_t value;
    ScatterEntry_14027d810* next;

    ScatterEntry_14027d810(const NiPoint3& newKey, const uint32_t& newValue, ScatterEntry_14027d810* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_14027d810;
extern ScatterEntry_14027d810* FUN_14027f080(ScatterTable_14027d810* table, ScatterEntry_14027d810* entries);
extern void FUN_141b10740(uint32_t* outHash, const void* data, uint32_t size, uint32_t seed);

struct ScatterTable_14027d810 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14027d810* sentinel;

    bool SetAt(ScatterEntry_14027d810* entries, uint32_t hash, const NiPoint3* key, const uint32_t* value);
};

bool ScatterTable_14027d810::SetAt(ScatterEntry_14027d810* entries, uint32_t hash, const NiPoint3* key, const uint32_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14027d810* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14027d810(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14027d810* cur = entry;
            do {
                if (cur->key.x == key->x && cur->key.y == key->y && cur->key.z == key->z) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_14027d810* freeEntry = FUN_14027f080(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10740(&existingHash, entry, 0xc, 0);
                    ScatterEntry_14027d810* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_14027d810(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14027d810), entry, sizeof(ScatterEntry_14027d810));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_14027d810(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14027d810
