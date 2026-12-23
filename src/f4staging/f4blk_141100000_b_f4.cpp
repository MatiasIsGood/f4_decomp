// src/f4staging/f4blk_141100000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <new>

// @f4 0x14110bf80
namespace f4m_14110bf80 {
typedef uint32_t ScatterKey;
struct ScatterVal {
    uint64_t f00;
    uint16_t f08;
    uint8_t pad0a[6];
    uint32_t f10;
    uint32_t f14;
    uint32_t f18;
    uint32_t pad1c;
    uint32_t f20;
    uint16_t f24;
    uint8_t f26;
    uint8_t f27;
    __forceinline ScatterVal(const ScatterVal& o)
        : f00(o.f00), f08(o.f08), f10(o.f10), f14(o.f14), f18(o.f18),
          f20(o.f20), f24(o.f24), f26(o.f26), f27(o.f27) {}
    __forceinline ScatterVal& operator=(const ScatterVal& o) {
        f00 = o.f00; f08 = o.f08; f10 = o.f10; f14 = o.f14; f18 = o.f18;
        f20 = o.f20; f24 = o.f24; f26 = o.f26; f27 = o.f27;
        return *this;
    }
};
struct ScatterEntry {
    ScatterKey key;
    uint32_t pad04;
    ScatterVal val;
    ScatterEntry* next;
    __forceinline ScatterEntry(ScatterKey k, const ScatterVal& v, ScatterEntry* n)
        : key(k), val(v), next(n) {}
};

extern "C" {
ScatterEntry* __fastcall FUN_141112d00(void* table, ScatterEntry* entries);
void __fastcall FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
void __fastcall FUN_141111140(ScatterEntry* dst, ScatterEntry* next, const ScatterKey& key, const ScatterVal& val);
}

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // src: PC_PDB_2019 0x14110bf80
    bool FUN_14110bf80(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor);
};

bool ScatterTable::FUN_14110bf80(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor) {
    (void)functor;
    bool inserted = false;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & hash];
        ScatterKey k = key;
        if (!slot->next) {
            new (slot) ScatterEntry(k, val, sentinel);
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry* cur = slot;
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
                ScatterEntry* spare = FUN_141112d00(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    FUN_141b107a0(&homeHash, slot->key, 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        FUN_141111140(spare, slot->next, key, val);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        FUN_141111140(slot, sentinel, key, val);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_14110bf80
