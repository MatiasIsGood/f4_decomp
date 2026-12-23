// src/f4staging/f4blk_141ad0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x141adaaa0
namespace f4m_141adaaa0 {
struct Vec3_141adaaa0 {
    float x;
    float y;
    float z;
    Vec3_141adaaa0(const Vec3_141adaaa0& o) : x(o.x), y(o.y), z(o.z) {}
    Vec3_141adaaa0& operator=(const Vec3_141adaaa0& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

struct ScatterEntry_141adaaa0 {
    const void* key;
    Vec3_141adaaa0 value;
    uint32_t unk14;
    ScatterEntry_141adaaa0* next;

    ScatterEntry_141adaaa0(const void* newKey, const Vec3_141adaaa0& newVal, ScatterEntry_141adaaa0* nextEntry)
        : key(newKey), value(newVal), next(nextEntry) {}
};

struct ScatterTable_141adaaa0;
extern "C" ScatterEntry_141adaaa0* FUN_141ae4920(ScatterTable_141adaaa0* table, ScatterEntry_141adaaa0* entries);
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_141adaaa0 {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141adaaa0* sentinel;

    bool SetAt(ScatterEntry_141adaaa0* entries, uint32_t hash, const void* const* key, const Vec3_141adaaa0* val);
};

// src: PC_PDB_2019 0x141adaaa0
bool ScatterTable_141adaaa0::SetAt(ScatterEntry_141adaaa0* entries, uint32_t hash, const void* const* key, const Vec3_141adaaa0* val) {
    bool result = false;
    if (entries) {
        ScatterEntry_141adaaa0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141adaaa0(*key, *val, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141adaaa0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *val;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_141adaaa0* freeEntry = FUN_141ae4920(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, reinterpret_cast<uint64_t>(entry->key), 0);
                    ScatterEntry_141adaaa0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_141adaaa0(*key, *val, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141adaaa0), entry, sizeof(ScatterEntry_141adaaa0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_141adaaa0(*key, *val, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141adaaa0
