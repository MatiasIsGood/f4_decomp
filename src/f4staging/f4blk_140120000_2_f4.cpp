// src/f4staging/f4blk_140120000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140122130
namespace f4m_140122130 {
extern void FUN_141b41e60(void* str);
extern void FUN_141b0f450(void* mgr, uint32_t* initState);
extern void FUN_141b0f2e0(void* mgr, void* ptr, bool aligned);

extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

__forceinline void BSFree_140122130(void* p) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, p, false);
}

struct FixedStr_140122130 {
    uint64_t data;
    __forceinline ~FixedStr_140122130() {
        FUN_141b41e60(this);
    }
};

struct StreamObj_140122130 {
    virtual ~StreamObj_140122130();
    uint32_t unk08;
    volatile long refFlags;
};

struct StreamPtr_140122130 {
    StreamObj_140122130* ptr;

    __forceinline ~StreamPtr_140122130() {
        StreamObj_140122130* p = ptr;
        if (p) {
            long cur = p->refFlags;
            long prev;
            long nextVal;
            do {
                prev = cur;
                nextVal = cur - 0x1000;
                cur = _InterlockedCompareExchange(&p->refFlags, nextVal, cur);
            } while (cur != prev);
            if ((nextVal & 0xFFFFF000) == 0) {
                delete p;
            }
        }
    }
};

struct ScatterEntry_140122130 {
    FixedStr_140122130 key;
    StreamPtr_140122130 value;
    ScatterEntry_140122130* next;

    __forceinline ~ScatterEntry_140122130() {
        next = 0;
    }
};

typedef void (*Callback_140122130)(const FixedStr_140122130&, const StreamPtr_140122130&);

struct ScatterTableBase_140122130 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140122130* sentinel;
    uint64_t unk18;
    ScatterEntry_140122130* entries;

    void KillTable(Callback_140122130 fn, bool freeMem);
};

// src: PC_PDB_2019 0x140122130
void ScatterTableBase_140122130::KillTable(Callback_140122130 fn, bool freeMem) {
    ScatterEntry_140122130* cur = entries;
    if (cur) {
        uint32_t rem = capacity;
        while (rem) {
            --rem;
            if (cur->next) {
                fn(cur->key, cur->value);
                cur->~ScatterEntry_140122130();
            }
            ++cur;
        }
        if (freeMem) {
            BSFree_140122130(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    freeCount = capacity;
    lastFreeIndex = capacity;
}
}   // namespace f4m_140122130
