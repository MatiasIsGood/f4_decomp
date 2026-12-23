// src/f4staging/f4blk_140d00000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x140d02e60
namespace f4m_140d02e60 {
typedef uint32_t ScatterKey_140d02e60;

struct ScatterSubVal_140d02e60 {
    uint64_t ptr;
    ScatterSubVal_140d02e60() : ptr(0) {}
};

struct ScatterVal_140d02e60 {
    uint32_t flags;
    ScatterSubVal_140d02e60 data;
    ScatterVal_140d02e60() : flags(0), data() {}
    ScatterVal_140d02e60(const ScatterVal_140d02e60& other) : flags(other.flags), data() { data = other.data; }
};

struct ScatterEntry_140d02e60 {
    ScatterKey_140d02e60 key;
    uint32_t pad04;
    ScatterVal_140d02e60 val;
    ScatterEntry_140d02e60* next;
    ScatterEntry_140d02e60(ScatterKey_140d02e60 k, const ScatterVal_140d02e60& v, ScatterEntry_140d02e60* n)
        : key(k), val(v), next(n) {}
};

extern "C" {
    ScatterEntry_140d02e60* FUN_140d050b0(void* table, ScatterEntry_140d02e60* entries);
    void FUN_141b107a0(uint32_t* outHash, ScatterKey_140d02e60 key, uint32_t seed);
}

struct ScatterTable_140d02e60 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry_140d02e60* sentinel;

    bool SetAt(ScatterEntry_140d02e60* entries, uint32_t hash, const ScatterKey_140d02e60& key, const ScatterVal_140d02e60& val, void* functor);
};

// Inserts or updates a key-value entry in the scatter table, resolving bucket collisions.
// src: PC_PDB_2019 0x140d02e60
bool ScatterTable_140d02e60::SetAt(ScatterEntry_140d02e60* entries, uint32_t hash, const ScatterKey_140d02e60& key, const ScatterVal_140d02e60& val, void* functor) {
    (void)functor;
    bool inserted = false;
    if (entries) {
        ScatterEntry_140d02e60* slot = &entries[(capacity - 1) & hash];
        ScatterKey_140d02e60 k = key;
        if (!slot->next) {
            new (slot) ScatterEntry_140d02e60(k, val, sentinel);
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry_140d02e60* cur = slot;
            bool found = false;
            do {
                if (cur->key == k) {
                    cur->val = val;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                ScatterEntry_140d02e60* spare = FUN_140d050b0(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    FUN_141b107a0(&homeHash, slot->key, 0);
                    ScatterEntry_140d02e60* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry_140d02e60(key, val, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry_140d02e60* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry_140d02e60), slot, sizeof(ScatterEntry_140d02e60));
                        prev->next = spare;
                        new (slot) ScatterEntry_140d02e60(key, val, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140d02e60
