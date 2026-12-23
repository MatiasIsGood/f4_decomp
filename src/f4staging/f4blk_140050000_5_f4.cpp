// src/f4staging/f4blk_140050000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x140055da0
namespace f4m_140055da0 {
typedef void* PtrT_140055da0;
struct ScatterEntry_140055da0 {
    uint64_t key;
    PtrT_140055da0 value;
    ScatterEntry_140055da0* next;

    ScatterEntry_140055da0(const uint64_t& newKey, const PtrT_140055da0& newValue, ScatterEntry_140055da0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140055da0;
extern ScatterEntry_140055da0* FUN_140056720(ScatterTable_140055da0* table, ScatterEntry_140055da0* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_140055da0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140055da0* sentinel;

    bool SetAt(ScatterEntry_140055da0* entries, uint32_t hash, const uint64_t* key, const PtrT_140055da0* value, PtrT_140055da0& prevOut);
};

// src: PC_PDB_2019 0x140055da0
bool ScatterTable_140055da0::SetAt(ScatterEntry_140055da0* entries, uint32_t hash, const uint64_t* key, const PtrT_140055da0* value, PtrT_140055da0& prevOut) {
    bool result = false;
    if (entries) {
        ScatterEntry_140055da0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140055da0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140055da0* cur = entry;
            do {
                if (cur->key == *key) {
                    prevOut = cur->value;
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140055da0* freeEntry = FUN_140056720(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_140055da0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140055da0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140055da0), entry, sizeof(ScatterEntry_140055da0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140055da0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140055da0
