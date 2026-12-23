// src/f4staging/f4blk_1412c0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x1412cd030
namespace f4m_1412cd030 {
extern void FUN_1412d1420(void* p, unsigned int flags);
extern void FUN_141b41e60(void* str);

struct FixedStr_1412cd030 {
    uint64_t data;
    __forceinline ~FixedStr_1412cd030() {
        FUN_141b41e60(this);
    }
};

struct RefObj_1412cd030 {
    volatile long refCount;
};

struct SmartPtr_1412cd030 {
    RefObj_1412cd030* ptr;
    __forceinline ~SmartPtr_1412cd030() {
        RefObj_1412cd030* p = ptr;
        if (p && (_InterlockedExchangeAdd(&p->refCount, -1) - 1) == 0) {
            FUN_1412d1420(p, 1);
        }
    }
};

struct ScatterEntry_1412cd030 {
    FixedStr_1412cd030 key;
    SmartPtr_1412cd030 value;
    ScatterEntry_1412cd030* next;
    __forceinline ~ScatterEntry_1412cd030() { next = 0; }
};

struct AlwaysMatch_1412cd030 {};

struct ScatterTable_1412cd030 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1412cd030* sentinel;
    bool ConditionalRemoveAt(ScatterEntry_1412cd030* entries, uint32_t hash, const FixedStr_1412cd030* key, AlwaysMatch_1412cd030* pred);
};

// src: PC_PDB_2019 0x1412cd030
bool ScatterTable_1412cd030::ConditionalRemoveAt(ScatterEntry_1412cd030* entries, uint32_t hash, const FixedStr_1412cd030* key, AlwaysMatch_1412cd030* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_1412cd030* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_1412cd030* prev = 0;
            do {
                if (cur->key.data == key->data) {
                    ScatterEntry_1412cd030* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) prev->next = sentinel;
                        cur->~ScatterEntry_1412cd030();
                    } else {
                        cur->~ScatterEntry_1412cd030();
                        memcpy_s(cur, sizeof(ScatterEntry_1412cd030), next, sizeof(ScatterEntry_1412cd030));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1412cd030
