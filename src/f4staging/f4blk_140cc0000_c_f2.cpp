// src/f4staging/f4blk_140cc0000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x140ccc440
namespace f4m_140ccc440 {
struct ScatterEntry_140ccc440 {
    union {
        float key;
        uint32_t keyBits;
    };
    uint32_t unk04;
    ScatterEntry_140ccc440* next;

    ScatterEntry_140ccc440(const float& newKey, ScatterEntry_140ccc440* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_140ccc440;
extern "C" ScatterEntry_140ccc440* FUN_140cd1f50(ScatterTable_140ccc440* table, ScatterEntry_140ccc440* entries);
extern "C" void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140ccc440 {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140ccc440* sentinel;

    bool SetAt(ScatterEntry_140ccc440* entries, uint32_t hash, const float* key, const float* unusedVal);
};

// src: PC_PDB_2019 0x140ccc440
bool ScatterTable_140ccc440::SetAt(ScatterEntry_140ccc440* entries, uint32_t hash, const float* key, const float* unusedVal) {
    bool result = false;
    if (entries) {
        ScatterEntry_140ccc440* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140ccc440(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140ccc440* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140ccc440* freeEntry = FUN_140cd1f50(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->keyBits, 0);
                    ScatterEntry_140ccc440* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140ccc440(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140ccc440), entry, sizeof(ScatterEntry_140ccc440));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140ccc440(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140ccc440

// @f4 0x140ccccf0
namespace f4m_140ccccf0 {
struct ScatterEntry_140ccccf0 {
    union {
        float key;
        uint32_t keyBits;
    };
    uint32_t unk04;
    ScatterEntry_140ccccf0* next;

    ScatterEntry_140ccccf0(const float& newKey, ScatterEntry_140ccccf0* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_140ccccf0;
extern "C" ScatterEntry_140ccccf0* FUN_140cd1f50(ScatterTable_140ccccf0* table, ScatterEntry_140ccccf0* entries);
extern "C" void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140ccccf0 {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140ccccf0* sentinel;

    int32_t SetAtIfNotPresent(ScatterEntry_140ccccf0* entries, uint32_t hash, const float* key, const float* unusedVal);
};

// src: PC_PDB_2019 0x140ccccf0
int32_t ScatterTable_140ccccf0::SetAtIfNotPresent(ScatterEntry_140ccccf0* entries, uint32_t hash, const float* key, const float* unusedVal) {
    int32_t result = 0;
    if (entries) {
        ScatterEntry_140ccccf0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140ccccf0(*key, sentinel);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry_140ccccf0* cur = entry;
            do {
                if (cur->key == *key) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140ccccf0* freeEntry = FUN_140cd1f50(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->keyBits, 0);
                    ScatterEntry_140ccccf0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140ccccf0(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140ccccf0), entry, sizeof(ScatterEntry_140ccccf0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140ccccf0(*key, sentinel);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140ccccf0
