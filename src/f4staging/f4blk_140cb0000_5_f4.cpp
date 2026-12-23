// src/f4staging/f4blk_140cb0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x140cb51c0
namespace f4m_140cb51c0 {
struct FixedStr_140cb51c0 { void* pData; };

struct ScatterEntry_140cb51c0 {
    const FixedStr_140cb51c0* key;
    uint32_t value;
    ScatterEntry_140cb51c0* next;
    ScatterEntry_140cb51c0(const FixedStr_140cb51c0* newKey, const uint32_t& newValue, ScatterEntry_140cb51c0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140cb51c0;
extern ScatterEntry_140cb51c0* FUN_140cb9700(ScatterTable_140cb51c0* table, ScatterEntry_140cb51c0* entries);
extern void FUN_141b10830(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_140cb51c0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140cb51c0* sentinel;
    bool SetAt(ScatterEntry_140cb51c0* entries, uint32_t hash, const FixedStr_140cb51c0* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x140cb51c0
bool ScatterTable_140cb51c0::SetAt(ScatterEntry_140cb51c0* entries, uint32_t hash, const FixedStr_140cb51c0* key, const uint32_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140cb51c0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140cb51c0(key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140cb51c0* cur = entry;
            do {
                if (cur->key->pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140cb51c0* freeEntry = FUN_140cb9700(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key->pData, 0);
                    ScatterEntry_140cb51c0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140cb51c0(key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140cb51c0), entry, sizeof(ScatterEntry_140cb51c0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140cb51c0(key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140cb51c0

// @f4 0x140cb5620
namespace f4m_140cb5620 {
struct AxisRemap_140cb5620 {
    uint32_t a, b, c, d, e, f;
};

struct ScatterEntry_140cb5620;
extern "C" void FUN_140cb8910(ScatterEntry_140cb5620* dst, ScatterEntry_140cb5620* next, const uint32_t* key, const AxisRemap_140cb5620* value);

struct ScatterEntry_140cb5620 {
    uint32_t key;
    AxisRemap_140cb5620 value;
    ScatterEntry_140cb5620* next;
    __forceinline ScatterEntry_140cb5620(ScatterEntry_140cb5620* nextEntry, const uint32_t& newKey, const AxisRemap_140cb5620& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140cb5620;
extern ScatterEntry_140cb5620* FUN_140cb9820(ScatterTable_140cb5620* table, ScatterEntry_140cb5620* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140cb5620 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140cb5620* sentinel;
    bool SetAt(ScatterEntry_140cb5620* entries, uint32_t hash, const uint32_t* key, const AxisRemap_140cb5620* value);
};

// src: PC_PDB_2019 0x140cb5620
bool ScatterTable_140cb5620::SetAt(ScatterEntry_140cb5620* entries, uint32_t hash, const uint32_t* key, const AxisRemap_140cb5620* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140cb5620* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140cb5620(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140cb5620* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140cb5620* freeEntry = FUN_140cb9820(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_140cb5620* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_140cb8910(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140cb5620), entry, sizeof(ScatterEntry_140cb5620));
                        home->next = freeEntry;
                        FUN_140cb8910(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140cb5620
