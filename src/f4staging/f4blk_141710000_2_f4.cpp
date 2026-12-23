// src/f4staging/f4blk_141710000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>

// @f4 0x141712170
namespace f4m_141712170 {
extern void FUN_141b41e60(void* str);
extern void FUN_141b0f450(void* mgr, uint32_t* initState);
extern void FUN_141b0f2e0(void* mgr, void* ptr, bool aligned);

extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

__forceinline void BSFree_141712170(void* p) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, p, false);
}

struct FixedStr_141712170 {
    uint64_t data;
    __forceinline ~FixedStr_141712170() {
        FUN_141b41e60(this);
    }
};

struct HkObj_141712170 {
    virtual ~HkObj_141712170();
    virtual void vf1();
    virtual void vf2();
    virtual void OnZeroRef();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        volatile long memAndRef;
    };
};

struct HkPtr_141712170 {
    HkObj_141712170* ptr;

    __forceinline ~HkPtr_141712170() {
        HkObj_141712170* p = ptr;
        if (p && p->memSizeAndFlags != 0) {
            long prev;
            long nextVal;
            do {
                prev = p->memAndRef;
                nextVal = prev ^ ((prev ^ (prev - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&p->memAndRef, nextVal, prev) != prev);
            if ((uint16_t)nextVal == 0) {
                p->OnZeroRef();
            }
        }
    }
};

struct ScatterEntry_141712170 {
    FixedStr_141712170 key;
    HkPtr_141712170 value;
    ScatterEntry_141712170* next;

    __forceinline ~ScatterEntry_141712170() {
        next = 0;
    }
};

typedef void (*Callback_141712170)(const FixedStr_141712170&, const HkPtr_141712170&);

struct ScatterTableBase_141712170 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141712170* sentinel;
    uint64_t unk18;
    ScatterEntry_141712170* entries;

    void KillTable(Callback_141712170 fn, bool freeMem);
};

// src: PC_PDB_2019 0x141712170
void ScatterTableBase_141712170::KillTable(Callback_141712170 fn, bool freeMem) {
    ScatterEntry_141712170* cur = entries;
    if (cur) {
        uint32_t rem = capacity;
        while (rem) {
            --rem;
            if (cur->next) {
                fn(cur->key, cur->value);
                cur->~ScatterEntry_141712170();
            }
            ++cur;
        }
        if (freeMem) {
            BSFree_141712170(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    freeCount = capacity;
    lastFreeIndex = capacity;
}
}   // namespace f4m_141712170

// @f4 0x141712710
namespace f4m_141712710 {
struct FixedStr_141712710 { void* pData; };
struct ValPtr_141712710 { void* ptr; };
struct ScatterEntry_141712710;

extern "C" {
void FUN_141712c50(ScatterEntry_141712710* dst, ScatterEntry_141712710* next, const FixedStr_141712710* key, const ValPtr_141712710* value);
void FUN_1416f9220(ValPtr_141712710* dst, const ValPtr_141712710* src);
}

struct ScatterEntry_141712710 {
    FixedStr_141712710 key;
    ValPtr_141712710 value;
    ScatterEntry_141712710* next;
    __forceinline ScatterEntry_141712710(ScatterEntry_141712710* nextEntry, const FixedStr_141712710& newKey, const ValPtr_141712710& newValue) {
        FUN_141712c50(this, nextEntry, &newKey, &newValue);
    }
};

struct ScatterTable_141712710;
extern ScatterEntry_141712710* FUN_141715b80(ScatterTable_141712710* table, ScatterEntry_141712710* entries);
extern void FUN_141b10830(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_141712710 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141712710* sentinel;
    bool SetAt(ScatterEntry_141712710* entries, uint32_t hash, const FixedStr_141712710* key, const ValPtr_141712710* value);
};

// src: PC_PDB_2019 0x141712710
bool ScatterTable_141712710::SetAt(ScatterEntry_141712710* entries, uint32_t hash, const FixedStr_141712710* key, const ValPtr_141712710* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_141712710* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141712710(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141712710* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    FUN_1416f9220(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_141712710* freeEntry = FUN_141715b80(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_141712710* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_141712710(entry->next, *key, *value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141712710), entry, sizeof(ScatterEntry_141712710));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_141712710(sentinel, *key, *value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141712710
