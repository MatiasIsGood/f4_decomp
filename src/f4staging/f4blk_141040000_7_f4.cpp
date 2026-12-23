// src/f4staging/f4blk_141040000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x141047090
namespace f4m_141047090 {
struct RefObj_141047090 {
    virtual ~RefObj_141047090();
    volatile long refCount;
};

struct SmartPtr_141047090 {
    RefObj_141047090* ptr;
    __forceinline ~SmartPtr_141047090() {
        RefObj_141047090* p = ptr;
        if (p && (_InterlockedExchangeAdd(&p->refCount, -1) - 1) == 0) {
            delete p;
        }
    }
};

struct ObjInst_141047090 {
    uint64_t form;
    SmartPtr_141047090 data;
};

struct ScatterEntry_141047090 {
    ObjInst_141047090 key;
    ScatterEntry_141047090* next;
    __forceinline ~ScatterEntry_141047090() { next = 0; }
};

struct AlwaysMatch_141047090 {};

struct ScatterTable_141047090 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141047090* sentinel;
    bool ConditionalRemoveAt(ScatterEntry_141047090* entries, uint32_t hash, const ObjInst_141047090* key, AlwaysMatch_141047090* pred);
};

// src: PC_PDB_2019 0x141047090
bool ScatterTable_141047090::ConditionalRemoveAt(ScatterEntry_141047090* entries, uint32_t hash, const ObjInst_141047090* key, AlwaysMatch_141047090* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_141047090* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_141047090* prev = 0;
            do {
                if (key->form == cur->key.form && key->data.ptr == cur->key.data.ptr) {
                    ScatterEntry_141047090* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) prev->next = sentinel;
                        cur->~ScatterEntry_141047090();
                    } else {
                        cur->~ScatterEntry_141047090();
                        memcpy_s(cur, sizeof(ScatterEntry_141047090), next, sizeof(ScatterEntry_141047090));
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
}   // namespace f4m_141047090
