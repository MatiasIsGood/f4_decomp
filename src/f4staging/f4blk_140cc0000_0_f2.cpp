// src/f4staging/f4blk_140cc0000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140cc0ed0
namespace f4m_140cc0ed0 {
// One slot of the float set: the key and the next slot of its chain (null while the slot is free).
struct FloatSetEntry {
    float key;
    uint32_t pad04;
    FloatSetEntry* next;

    void Set(float newKey, FloatSetEntry* newNext)
    {
        key = newKey;
        next = newNext;
    }
};

void FUN_141b107a0(uint32_t* hash, uint32_t data, uint32_t seed);

// A scatter-table set of floats.
struct FloatSet {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    FloatSetEntry* sentinel;
    uint64_t unk18;
    FloatSetEntry* entries;

    void FUN_140cd3d50();

    // CRC32 of a key's bits.
    static uint32_t Hash(const float& key)
    {
        uint32_t hash;
        FUN_141b107a0(&hash, reinterpret_cast<const uint32_t&>(key), 0);
        return hash;
    }

    // Adds value unless it is already present, growing the table when it has no free slot.
    void Insert(const float& value)
    {
        size_t hash = Hash(value);
        for (;;) {
            FloatSetEntry* table = entries;
            if (table) {
                uint32_t mask = capacity - 1;
                FloatSetEntry* bucket = &table[mask & hash];
                if (!bucket->next) {
                    bucket->Set(value, sentinel);
                    --freeCount;
                    return;
                }
                FloatSetEntry* end = sentinel;
                FloatSetEntry* entry = bucket;
                do {
                    if (value == entry->key) {
                        return;
                    }
                    entry = entry->next;
                } while (entry != end);
                FloatSetEntry* freeEntry = 0;
                if (freeCount) {
                    do {
                        lastFree = (lastFree - 1) & mask;
                        FloatSetEntry* candidate = &table[lastFree];
                        if (!candidate->next) {
                            freeEntry = candidate;
                        }
                    } while (!freeEntry);
                    --freeCount;
                    FloatSetEntry* home = &table[Hash(bucket->key) & (capacity - 1)];
                    if (bucket == home) {
                        FloatSetEntry* next = bucket->next;
                        float key = value;
                        freeEntry->next = next;
                        freeEntry->key = key;
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(FloatSetEntry), bucket, sizeof(FloatSetEntry));
                        home->next = freeEntry;
                        bucket->Set(value, sentinel);
                    }
                    return;
                }
            }
            FUN_140cd3d50();
        }
    }
};

extern FloatSet DAT_143789698;

struct LoadStream;

uint32_t FUN_140d06dc0(LoadStream* stream);
void FUN_140d06e20(LoadStream* stream, void* buffer, uint32_t size, uint32_t count);

// Reads a count and that many floats from the stream into the global float set.
void FUN_140cc0ed0(LoadStream* stream)
{
    uint32_t count = FUN_140d06dc0(stream);
    for (uint32_t i = 0; i < count; ++i) {
        float value;
        FUN_140d06e20(stream, &value, 4, 4);
        DAT_143789698.Insert(value);
    }
}
}   // namespace f4m_140cc0ed0
