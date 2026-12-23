// src/f4staging/f4blk_142040000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x142046a80
namespace f4m_142046a80 {
struct FixedStr_142046a80 { const void* pData; };
extern "C" {
void FUN_14210ebf0(void* obj);
void FUN_14210ec90(void* obj);
}
struct MenuEntry_142046a80 {
    void* obj;
    uint64_t b;
    uint64_t c;
    __forceinline void Assign(const MenuEntry_142046a80& o) {
        if (o.obj) { FUN_14210ebf0(o.obj); }
        if (obj) { FUN_14210ec90(obj); }
        obj = o.obj;
        b = o.b;
        c = o.c;
    }
};
struct ScatterEntry_142046a80;
struct ScatterTable_142046a80;

extern "C" {
void FUN_1420486b0(ScatterEntry_142046a80* dst, ScatterEntry_142046a80* next, const FixedStr_142046a80* key, const MenuEntry_142046a80* value);
}
extern ScatterEntry_142046a80* FUN_142048a80(ScatterTable_142046a80* table, ScatterEntry_142046a80* entries);
extern void FUN_141b10830(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry_142046a80 {
    FixedStr_142046a80 key;
    MenuEntry_142046a80 value;
    ScatterEntry_142046a80* next;

    __forceinline ScatterEntry_142046a80(ScatterEntry_142046a80* nextEntry, const FixedStr_142046a80& newKey, const MenuEntry_142046a80& newValue) {
        FUN_1420486b0(this, nextEntry, &newKey, &newValue);
    }
};

struct ScatterTable_142046a80 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142046a80* sentinel;

    bool SetAt(ScatterEntry_142046a80* entries, uint32_t hash, const FixedStr_142046a80* key, const MenuEntry_142046a80* value);
};

// src: PC_PDB_2019 0x142046a80
bool ScatterTable_142046a80::SetAt(ScatterEntry_142046a80* entries, uint32_t hash, const FixedStr_142046a80* key, const MenuEntry_142046a80* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_142046a80* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_142046a80(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_142046a80* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value.Assign(*value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_142046a80* freeEntry = FUN_142048a80(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_142046a80* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_1420486b0(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142046a80), entry, sizeof(ScatterEntry_142046a80));
                        home->next = freeEntry;
                        FUN_1420486b0(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142046a80
