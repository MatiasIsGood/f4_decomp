// src/f4staging/f4blk_140850000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x14085b270
namespace f4m_14085b270 {
typedef uint32_t ScatterKey_14085b270;

struct ScatterVal_14085b270 {
    uint8_t a;
    bool b;

    __forceinline ScatterVal_14085b270(const ScatterVal_14085b270& o) : a(o.a), b(o.b) {}
    __forceinline ScatterVal_14085b270& operator=(const ScatterVal_14085b270& o) {
        if (&o != this) {
            a = o.a;
            b = o.b;
        }
        return *this;
    }
};

struct ScatterEntry_14085b270 {
    ScatterKey_14085b270 key;
    ScatterVal_14085b270 val;
    ScatterEntry_14085b270* next;
    ScatterEntry_14085b270(const ScatterKey_14085b270& k, const ScatterVal_14085b270& v, ScatterEntry_14085b270* n)
        : key(k), val(v), next(n) {}
};

extern "C" {
    ScatterEntry_14085b270* FUN_140872a30(void* table, ScatterEntry_14085b270* entries);
    void FUN_141b107a0(uint32_t* outHash, ScatterKey_14085b270 key, uint32_t seed);
}

struct ScatterTable_14085b270 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry_14085b270* sentinel;

    bool SetAt(ScatterEntry_14085b270* entries, uint32_t hash, const ScatterKey_14085b270& key, const ScatterVal_14085b270& val, void* functor);
};

// src: PC_PDB_2019 0x14085b270
bool ScatterTable_14085b270::SetAt(ScatterEntry_14085b270* entries, uint32_t hash, const ScatterKey_14085b270& key, const ScatterVal_14085b270& val, void* functor) {
    (void)functor;
    bool inserted = false;
    if (entries) {
        ScatterEntry_14085b270* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            new (slot) ScatterEntry_14085b270(key, val, sentinel);
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry_14085b270* cur = slot;
            bool found = false;
            do {
                if (cur->key == key) {
                    cur->val = val;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                ScatterEntry_14085b270* spare = FUN_140872a30(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    FUN_141b107a0(&homeHash, slot->key, 0);
                    ScatterEntry_14085b270* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry_14085b270(key, val, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry_14085b270* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry_14085b270), slot, sizeof(ScatterEntry_14085b270));
                        prev->next = spare;
                        new (slot) ScatterEntry_14085b270(key, val, sentinel);
                    }
                    inserted = true;
                } else {
                    inserted = false;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_14085b270
