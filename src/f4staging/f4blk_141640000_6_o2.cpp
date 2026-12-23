// src/f4staging/f4blk_141640000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>

// @f4 0x141646020
namespace f4m_141646020 {
extern "C" uint32_t __fastcall FUN_141b10830(uint32_t* hashOut, uint64_t key, uint32_t seed);

struct _141646020_Entry {
    uint64_t key;
    uint8_t data[0x50];
    _141646020_Entry* next;
};


class _141646020_Table {
public:
    uint32_t unk0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t freeCursor;
    _141646020_Entry* sentinel;

    // src: reasoned name
    bool InsertEntry(_141646020_Entry* entries, uint32_t hash, const _141646020_Entry* src);
};


// Inserts a 48-byte scatter-table entry with Robin-Hood-style chain relocation.
bool _141646020_Table::InsertEntry(_141646020_Entry* entries, uint32_t hash, const _141646020_Entry* src) {
    if (entries) {
        uint32_t mask = cap - 1;
        _141646020_Entry* slot = entries + (hash & mask);
        if (!slot->next) {
            memcpy_s(slot, sizeof(*slot), src, sizeof(*slot));
            slot->next = sentinel;
            --freeCount;
            return true;
        }
        _141646020_Entry* freeSlot = 0;
        if (freeCount) {
            do {
                freeCursor = (freeCursor - 1) & mask;
                _141646020_Entry* cand = entries + freeCursor;
                if (!cand->next) {
                    freeSlot = cand;
                }
            } while (!freeSlot);
            --freeCount;
        }
        uint32_t bh;
        FUN_141b10830(&bh, slot->key, 0);
        _141646020_Entry* head = entries + (bh & (cap - 1));
        if (slot == head) {
            memcpy_s(freeSlot, sizeof(*slot), src, sizeof(*slot));
            freeSlot->next = slot->next;
            slot->next = freeSlot;
        } else {
            _141646020_Entry* prev = head;
            while (prev->next != slot) {
                prev = prev->next;
            }
            memcpy_s(freeSlot, sizeof(*slot), slot, sizeof(*slot));
            prev->next = freeSlot;
            memcpy_s(slot, sizeof(*slot), src, sizeof(*slot));
            slot->next = sentinel;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_141646020

// @f4 0x1416461c0
namespace f4m_1416461c0 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool FUN_1416461c0(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    FUN_141b10830(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_1416461c0

// @f4 0x141646360
namespace f4m_141646360 {
struct HashEntry
{
    uint64_t key;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_141641a60(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts an entry into a chained scatter table, moving the resident entry when it is not in its home bucket.
bool FUN_141646360(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_141641a60(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_141646360

// @f4 0x1416464b0
namespace f4m_1416464b0 {
extern "C" uint32_t __fastcall FUN_141b10830(uint32_t* hashOut, uint64_t key, uint32_t seed);

struct _1416464b0_Entry {
    uint64_t key;
    uint8_t data[0x20];
    _1416464b0_Entry* next;
};


class _1416464b0_Table {
public:
    uint32_t unk0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t freeCursor;
    _1416464b0_Entry* sentinel;

    // src: reasoned name
    bool InsertEntry(_1416464b0_Entry* entries, uint32_t hash, const _1416464b0_Entry* src);
};


// Inserts a 48-byte scatter-table entry with Robin-Hood-style chain relocation.
bool _1416464b0_Table::InsertEntry(_1416464b0_Entry* entries, uint32_t hash, const _1416464b0_Entry* src) {
    if (entries) {
        uint32_t mask = cap - 1;
        _1416464b0_Entry* slot = entries + (hash & mask);
        if (!slot->next) {
            memcpy_s(slot, sizeof(*slot), src, sizeof(*slot));
            slot->next = sentinel;
            --freeCount;
            return true;
        }
        _1416464b0_Entry* freeSlot = 0;
        if (freeCount) {
            do {
                freeCursor = (freeCursor - 1) & mask;
                _1416464b0_Entry* cand = entries + freeCursor;
                if (!cand->next) {
                    freeSlot = cand;
                }
            } while (!freeSlot);
            --freeCount;
        }
        uint32_t bh;
        FUN_141b10830(&bh, slot->key, 0);
        _1416464b0_Entry* head = entries + (bh & (cap - 1));
        if (slot == head) {
            memcpy_s(freeSlot, sizeof(*slot), src, sizeof(*slot));
            freeSlot->next = slot->next;
            slot->next = freeSlot;
        } else {
            _1416464b0_Entry* prev = head;
            while (prev->next != slot) {
                prev = prev->next;
            }
            memcpy_s(freeSlot, sizeof(*slot), slot, sizeof(*slot));
            prev->next = freeSlot;
            memcpy_s(slot, sizeof(*slot), src, sizeof(*slot));
            slot->next = sentinel;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1416464b0

// @f4 0x141646650
namespace f4m_141646650 {
struct ScatterEntry_141646650 {
    uint64_t key;
    uint8_t val[152];
    ScatterEntry_141646650* next;
};

struct ScatterTable_141646650;

extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_141646650 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141646650* sentinel;

    __forceinline ScatterEntry_141646650* GetNewEntry(ScatterEntry_141646650* entries) {
        ScatterEntry_141646650* freeEntry = 0;
        if (freeCount) {
            uint32_t mask = capacity - 1;
            do {
                lastFreeIndex = (lastFreeIndex - 1) & mask;
                ScatterEntry_141646650* cand = &entries[lastFreeIndex];
                if (!cand->next) {
                    freeEntry = cand;
                }
            } while (!freeEntry);
            --freeCount;
        }
        return freeEntry;
    }
    bool SetAt(ScatterEntry_141646650* entries, uint32_t hash, ScatterEntry_141646650* srcEntry);
};

// src: PC_PDB_2019 0x141646650
bool ScatterTable_141646650::SetAt(ScatterEntry_141646650* entries, uint32_t hash, ScatterEntry_141646650* srcEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry_141646650* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(ScatterEntry_141646650), srcEntry, sizeof(ScatterEntry_141646650));
            entry->next = sentinel;
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141646650* freeEntry = GetNewEntry(entries);
            uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
            ScatterEntry_141646650* home = &entries[existingHash & (capacity - 1)];
            if (entry == home) {
                memcpy_s(freeEntry, sizeof(ScatterEntry_141646650), srcEntry, sizeof(ScatterEntry_141646650));
                freeEntry->next = entry->next;
                entry->next = freeEntry;
            } else {
                while (home->next != entry) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(ScatterEntry_141646650), entry, sizeof(ScatterEntry_141646650));
                home->next = freeEntry;
                memcpy_s(entry, sizeof(ScatterEntry_141646650), srcEntry, sizeof(ScatterEntry_141646650));
                entry->next = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_141646650

// @f4 0x141646810
namespace f4m_141646810 {
struct ScatterEntry_141646810 {
    uint64_t key;
    uint8_t val[104];
    ScatterEntry_141646810* next;
};

struct ScatterTable_141646810;

extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_141646810 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141646810* sentinel;

    __forceinline ScatterEntry_141646810* GetNewEntry(ScatterEntry_141646810* entries) {
        ScatterEntry_141646810* freeEntry = 0;
        if (freeCount) {
            uint32_t mask = capacity - 1;
            do {
                lastFreeIndex = (lastFreeIndex - 1) & mask;
                ScatterEntry_141646810* cand = &entries[lastFreeIndex];
                if (!cand->next) {
                    freeEntry = cand;
                }
            } while (!freeEntry);
            --freeCount;
        }
        return freeEntry;
    }
    bool SetAt(ScatterEntry_141646810* entries, uint32_t hash, ScatterEntry_141646810* srcEntry);
};

// src: PC_PDB_2019 0x141646810
bool ScatterTable_141646810::SetAt(ScatterEntry_141646810* entries, uint32_t hash, ScatterEntry_141646810* srcEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry_141646810* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(ScatterEntry_141646810), srcEntry, sizeof(ScatterEntry_141646810));
            entry->next = sentinel;
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141646810* freeEntry = GetNewEntry(entries);
            uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
            ScatterEntry_141646810* home = &entries[existingHash & (capacity - 1)];
            if (entry == home) {
                memcpy_s(freeEntry, sizeof(ScatterEntry_141646810), srcEntry, sizeof(ScatterEntry_141646810));
                freeEntry->next = entry->next;
                entry->next = freeEntry;
            } else {
                while (home->next != entry) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(ScatterEntry_141646810), entry, sizeof(ScatterEntry_141646810));
                home->next = freeEntry;
                memcpy_s(entry, sizeof(ScatterEntry_141646810), srcEntry, sizeof(ScatterEntry_141646810));
                entry->next = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_141646810

// @f4 0x1416469b0
namespace f4m_1416469b0 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_141641bd0(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_1416469b0(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_141641bd0(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1416469b0

// @f4 0x141646b00
namespace f4m_141646b00 {
struct Object;
struct Object2;

struct Object
{
    unsigned short m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

unsigned char FUN_14162c790(void*, void*, int, void*, void*, void*);
void FUN_141643870(void*);
void FUN_141b107a0(void*, int, int);

void FUN_141646b00(Object2* apArg1, Object* apArg2, void* apArg3)
{
    int tmp;
    char tmp2;
    FUN_141b107a0(&tmp, apArg2->m0, 0);
    int value = tmp;
    if ((FUN_14162c790(apArg1, apArg1->m20, tmp, apArg2, apArg3, &tmp2)) == 0)
    {
        do
        {
            FUN_141643870(apArg1);
        } while ((FUN_14162c790(apArg1, apArg1->m20, value, apArg2, apArg3, &tmp2)) == 0);
    }
}
}   // namespace f4m_141646b00

// @f4 0x141646b90
namespace f4m_141646b90 {
// Inserts a key and its value into a scatter table keyed by 64-bit values, growing the table until the
// insertion succeeds.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

// BSTScatterTable<uint64_t, uint64_t, ...> (src: the symbol map's name of the grow function); a private stand-in
// until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag that
    // this callee leaves unset.
    bool FUN_14162c920(Entry* table, uint32_t hash, const uint64_t& key, const uint64_t& value, bool& flag);
    void FUN_141643940();  // grows the table
    void FUN_141646b90(const uint64_t& key, const uint64_t& value);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::FUN_141646b90(const uint64_t& key, const uint64_t& value)
{
    uint32_t hash = HashKey(key);
    bool flag;
    while (!FUN_14162c920(entries, hash, key, value, flag))
        FUN_141643940();
}
}   // namespace f4m_141646b90

// @f4 0x141646c20
namespace f4m_141646c20 {
struct HashMap_141646c20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_14162ca90(HashMap_141646c20* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141643a10(HashMap_141646c20* map);

void FUN_141646c20(HashMap_141646c20* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14162ca90(map, map->entries, keyHash, key, value, &result))
        FUN_141643a10(map);
}
}   // namespace f4m_141646c20

// @f4 0x141646cb0
namespace f4m_141646cb0 {
struct Result {
    unsigned char flag;
};

struct Hash {
    unsigned int value;
};

struct Container {
    char padding[0xd8];
    void* field_d8;
};

extern void FUN_141b10830(Hash* out, void* value, int flag);
extern bool FUN_14162cc00(Container* self, void* table, unsigned int hash, void** key, void* extra, Result* result);
extern void FUN_141643ae0(Container* self);

// Looks a key up, refreshing the container until the lookup succeeds.
bool FUN_141646cb0(Container* self, void** key, void* extra)
{
    Hash hashed;
    Result result;
    FUN_141b10830(&hashed, *key, 0);
    unsigned int hash = hashed.value;
    bool found = FUN_14162cc00(self, self->field_d8, hash, key, extra, &result);
    while (!found) {
        FUN_141643ae0(self);
        found = FUN_14162cc00(self, self->field_d8, hash, key, extra, &result);
    }
    return found;
}
}   // namespace f4m_141646cb0

// @f4 0x141646d40
namespace f4m_141646d40 {
struct HashMap_141646d40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_14162cd70(HashMap_141646d40* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141643b90(HashMap_141646d40* map);

void FUN_141646d40(HashMap_141646d40* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14162cd70(map, map->entries, keyHash, key, value, &result))
        FUN_141643b90(map);
}
}   // namespace f4m_141646d40

// @f4 0x141646dd0
namespace f4m_141646dd0 {
struct HashMap_141646dd0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_14162cee0(HashMap_141646dd0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141643c60(HashMap_141646dd0* map);

void FUN_141646dd0(HashMap_141646dd0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14162cee0(map, map->entries, keyHash, key, value, &result))
        FUN_141643c60(map);
}
}   // namespace f4m_141646dd0

// @f4 0x141646e60
namespace f4m_141646e60 {
struct HashMap_141646e60
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_14162d0e0(HashMap_141646e60* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141643d40(HashMap_141646e60* map);

void FUN_141646e60(HashMap_141646e60* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14162d0e0(map, map->entries, keyHash, key, value, &result))
        FUN_141643d40(map);
}
}   // namespace f4m_141646e60

// @f4 0x141646ef0
namespace f4m_141646ef0 {
struct HashMap_141646ef0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_14162d250(HashMap_141646ef0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141643e10(HashMap_141646ef0* map);

void FUN_141646ef0(HashMap_141646ef0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14162d250(map, map->entries, keyHash, key, value, &result))
        FUN_141643e10(map);
}
}   // namespace f4m_141646ef0

// @f4 0x141646f80
namespace f4m_141646f80 {
struct HashMap_141646f80
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_14162d3f0(HashMap_141646f80* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141643ee0(HashMap_141646f80* map);

void FUN_141646f80(HashMap_141646f80* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14162d3f0(map, map->entries, keyHash, key, value, &result))
        FUN_141643ee0(map);
}
}   // namespace f4m_141646f80
