// src/f4staging/f4blk_140380000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x140386890
namespace f4m_140386890 {
struct ValT_140386890 { uint32_t a; uint8_t b; ValT_140386890(const ValT_140386890& o) : a(o.a), b(o.b) {} ValT_140386890& operator=(const ValT_140386890& o) { a = o.a; b = o.b; return *this; } };

struct ScatterEntry_140386890 {
    uint32_t key;
    ValT_140386890 value;
    ScatterEntry_140386890* next;
    ScatterEntry_140386890(const uint32_t& newKey, const ValT_140386890& newValue, ScatterEntry_140386890* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140386890;
extern ScatterEntry_140386890* FUN_14038a240(ScatterTable_140386890* table, ScatterEntry_140386890* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140386890 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140386890* sentinel;
    bool SetAt(ScatterEntry_140386890* entries, uint32_t hash, const uint32_t* key, const ValT_140386890* value);
};

// src: PC_PDB_2019 0x140386890
bool ScatterTable_140386890::SetAt(ScatterEntry_140386890* entries, uint32_t hash, const uint32_t* key, const ValT_140386890* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140386890* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140386890(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140386890* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140386890* freeEntry = FUN_14038a240(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_140386890* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140386890(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140386890), entry, sizeof(ScatterEntry_140386890));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140386890(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140386890
