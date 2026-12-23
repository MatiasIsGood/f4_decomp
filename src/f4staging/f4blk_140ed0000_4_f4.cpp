// src/f4staging/f4blk_140ed0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x140ed42a0
namespace f4m_140ed42a0 {
struct ValT_140ed42a0 { uint32_t a, b, c, d; ValT_140ed42a0(const ValT_140ed42a0& o) : a(o.a), b(o.b), c(o.c), d(o.d) {} ValT_140ed42a0& operator=(const ValT_140ed42a0& o) { a=o.a; b=o.b; c=o.c; d=o.d; return *this; } };

struct ScatterEntry_140ed42a0 {
    uint64_t key;
    ValT_140ed42a0 value;
    ScatterEntry_140ed42a0* next;
    ScatterEntry_140ed42a0(const uint64_t& newKey, const ValT_140ed42a0& newValue, ScatterEntry_140ed42a0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140ed42a0;
extern ScatterEntry_140ed42a0* FUN_140ee33d0(ScatterTable_140ed42a0* table, ScatterEntry_140ed42a0* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_140ed42a0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140ed42a0* sentinel;
    bool SetAt(ScatterEntry_140ed42a0* entries, uint32_t hash, const uint64_t* key, const ValT_140ed42a0* value);
};

// src: PC_PDB_2019 0x140ed42a0
bool ScatterTable_140ed42a0::SetAt(ScatterEntry_140ed42a0* entries, uint32_t hash, const uint64_t* key, const ValT_140ed42a0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140ed42a0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140ed42a0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140ed42a0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140ed42a0* freeEntry = FUN_140ee33d0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_140ed42a0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140ed42a0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140ed42a0), entry, sizeof(ScatterEntry_140ed42a0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140ed42a0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140ed42a0

// @f4 0x140ed4470
namespace f4m_140ed4470 {
struct ScatterValue
{
    uint16_t first;
    uint16_t second;
    uint16_t third;
    uint16_t fourth;

    ScatterValue(const ScatterValue& other)
        : first(other.first), second(other.second), third(other.third), fourth(other.fourth)
    {
    }
};

struct ScatterEntry
{
    uint64_t key;
    ScatterValue value;
    ScatterEntry* next;

    ScatterEntry(uint64_t entryKey, const ScatterValue& entryValue, ScatterEntry* entryNext)
        : key(entryKey), value(entryValue), next(entryNext)
    {
    }
};

struct ScatterTable
{
    uint32_t field_0;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* sentinel;
};

ScatterEntry* FUN_140ee3420(ScatterTable* table, ScatterEntry* entries);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

bool FUN_140ed4470(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const uint64_t* key,
                   const ScatterValue* value)
{
    bool inserted = false;
    if (entries)
    {
        ScatterEntry* bucket = &entries[hash & (table->capacity - 1)];
        if (!bucket->next)
        {
            new (bucket) ScatterEntry(*key, *value, table->sentinel);
            --table->freeCount;
            inserted = true;
        }
        else
        {
            ScatterEntry* entry = bucket;
            do
            {
                if (entry->key == *key)
                {
                    entry->value = *value;
                    inserted = true;
                    break;
                }
                entry = entry->next;
            } while (entry != table->sentinel);

            if (!inserted)
            {
                ScatterEntry* freeEntry = FUN_140ee3420(table, entries);
                if (freeEntry)
                {
                    uint32_t occupantHash;
                    FUN_141b10830(&occupantHash, bucket->key, 0);
                    ScatterEntry* home = &entries[occupantHash & (table->capacity - 1)];
                    if (bucket == home)
                    {
                        new (freeEntry) ScatterEntry(*key, *value, bucket->next);
                        bucket->next = freeEntry;
                    }
                    else
                    {
                        while (home->next != bucket)
                            home = home->next;
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        new (bucket) ScatterEntry(*key, *value, table->sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140ed4470

// @f4 0x140ed4630
namespace f4m_140ed4630 {
struct ValT_140ed4630 { uint32_t a; uint32_t b; ValT_140ed4630(const ValT_140ed4630& o) : a(o.a), b(o.b) {} };

struct ScatterEntry_140ed4630 {
    uint64_t key;
    ValT_140ed4630 value;
    ScatterEntry_140ed4630* next;
    ScatterEntry_140ed4630(const uint64_t& newKey, const ValT_140ed4630& newValue, ScatterEntry_140ed4630* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140ed4630;
extern ScatterEntry_140ed4630* FUN_140ee3480(ScatterTable_140ed4630* table, ScatterEntry_140ed4630* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_140ed4630 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140ed4630* sentinel;
    bool SetAt(ScatterEntry_140ed4630* entries, uint32_t hash, const uint64_t* key, const ValT_140ed4630* value);
};

// src: PC_PDB_2019 0x140ed4630
bool ScatterTable_140ed4630::SetAt(ScatterEntry_140ed4630* entries, uint32_t hash, const uint64_t* key, const ValT_140ed4630* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140ed4630* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140ed4630(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140ed4630* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140ed4630* freeEntry = FUN_140ee3480(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_140ed4630* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140ed4630(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140ed4630), entry, sizeof(ScatterEntry_140ed4630));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140ed4630(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140ed4630
