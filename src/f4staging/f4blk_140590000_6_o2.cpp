// src/f4staging/f4blk_140590000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>

// @f4 0x140596060
namespace f4m_140596060 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// src: reasoned
struct ActorRefSecondaryMapTag;

// BSTScatterTable  // src: modding community
template <typename Key, typename Value, typename Tag>
struct BSTScatterTable {
    // src: reasoned
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const Entry* sentinel;
    uint64_t allocatorTag;
    Entry* entries;

    // src: reasoned
    void Grow();
};

// src: reasoned
typedef BSTScatterTable<uint64_t, uint64_t, ActorRefSecondaryMapTag> ActorRefSecondaryScatterTable;

// src: reasoned
extern "C" void FUN_140596780(
    ActorRefSecondaryScatterTable* table,
    ActorRefSecondaryScatterTable::Entry* entries,
    uint32_t hash,
    ActorRefSecondaryScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, ActorRefSecondaryMapTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, ActorRefSecondaryMapTag>::Grow() {
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    Entry* newEntries = static_cast<Entry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(Entry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        Entry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_140596780(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140596060

// @f4 0x140596170
namespace f4m_140596170 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// src: reasoned
struct ActorRefTertiaryMapTag;

// BSTScatterTable  // src: modding community
template <typename Key, typename Value, typename Tag>
struct BSTScatterTable {
    // src: reasoned
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const Entry* sentinel;
    uint64_t allocatorTag;
    Entry* entries;

    // src: reasoned
    void Grow();
};

// src: reasoned
typedef BSTScatterTable<uint64_t, uint64_t, ActorRefTertiaryMapTag> ActorRefTertiaryScatterTable;

// src: reasoned
extern "C" void FUN_1405968d0(
    ActorRefTertiaryScatterTable* table,
    ActorRefTertiaryScatterTable::Entry* entries,
    uint32_t hash,
    ActorRefTertiaryScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, ActorRefTertiaryMapTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, ActorRefTertiaryMapTag>::Grow() {
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    Entry* newEntries = static_cast<Entry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(Entry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        Entry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_1405968d0(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140596170

// @f4 0x140596280
namespace f4m_140596280 {
void FUN_140596280(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_140596280

// @f4 0x1405962e0
namespace f4m_1405962e0 {
void FUN_1405962e0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1405962e0

// @f4 0x140596340
namespace f4m_140596340 {
struct UnkTable_140596340
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_140596340
{
    uint64_t unk00;
    UnkTable_140596340 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_140592140(UnkTable_140596340* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_140596340(UnkOwner_140596340* owner, uint64_t* key)
{
    UnkTable_140596340* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_140592140(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_140596340

// @f4 0x140596390
namespace f4m_140596390 {
struct UnkTable_140596390
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_140596390
{
    uint64_t unk00;
    UnkTable_140596390 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_140592210(UnkTable_140596390* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_140596390(UnkOwner_140596390* owner, uint64_t* key)
{
    UnkTable_140596390* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_140592210(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_140596390

// @f4 0x1405963e0
namespace f4m_1405963e0 {
struct UnkTable_1405963e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1405963e0
{
    uint64_t unk00;
    UnkTable_1405963e0 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_1405922e0(UnkTable_1405963e0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_1405963e0(UnkOwner_1405963e0* owner, uint64_t* key)
{
    UnkTable_1405963e0* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_1405922e0(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1405963e0

// @f4 0x140596430
namespace f4m_140596430 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_140592140(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_140596430(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_140592140(table, entries, count, key, &removed);
}
}   // namespace f4m_140596430

// @f4 0x140596450
namespace f4m_140596450 {
uintptr_t FUN_140592210(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_140596450(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_140592210(self, a, b, c, scratch);
}
}   // namespace f4m_140596450

// @f4 0x140596470
namespace f4m_140596470 {
uintptr_t FUN_1405922e0(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_140596470(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_1405922e0(self, a, b, c, scratch);
}
}   // namespace f4m_140596470

// @f4 0x140596490
namespace f4m_140596490 {
struct HashMap_140596490
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_140592140(HashMap_140596490* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_140596490(HashMap_140596490* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_140592140(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_140596490

// @f4 0x1405964e0
namespace f4m_1405964e0 {
struct HashMap_1405964e0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_140592210(HashMap_1405964e0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_1405964e0(HashMap_1405964e0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_140592210(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_1405964e0

// @f4 0x140596530
namespace f4m_140596530 {
struct HashMap_140596530
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_1405922e0(HashMap_140596530* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_140596530(HashMap_140596530* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_1405922e0(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_140596530

// @f4 0x140596580
namespace f4m_140596580 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    int m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual int vf5(int, void*);
};

struct StackObj30
{
    uint8_t m0;
    uint8_t m0_hi; // +0x0
    unsigned char m2; // +0x2
};

unsigned char FUN_1404340c0(void*, void*);
void* FUN_140cff4e0(void*, int);

bool FUN_140596580(Object* apArg1, Object2* apArg2)
{
    StackObj30 tmp;
    unsigned char result = FUN_1404340c0(apArg1, apArg2);
    int value2 = apArg1->m10;
    tmp.m0 = 0x0; tmp.m0_hi = 0x0;
    tmp.m2 = 0;
    FUN_140cff4e0(&tmp, value2);
    if (result != 0)
    {
        int result3 = apArg2->vf5(3, &tmp);
        if (result3 == 0)
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140596580

// @f4 0x140596630
namespace f4m_140596630 {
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

extern HashEntry* FUN_140595760(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_140596630(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_140595760(table, entries);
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
}   // namespace f4m_140596630

// @f4 0x140596780
namespace f4m_140596780 {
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

extern HashEntry* FUN_1405957c0(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_140596780(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1405957c0(table, entries);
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
}   // namespace f4m_140596780

// @f4 0x1405968d0
namespace f4m_1405968d0 {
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

extern HashEntry* FUN_140595820(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_1405968d0(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_140595820(table, entries);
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
}   // namespace f4m_1405968d0

// @f4 0x140596a20
namespace f4m_140596a20 {
struct HashMap_140596a20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140593700(HashMap_140596a20* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140595f50(HashMap_140596a20* map);

void FUN_140596a20(HashMap_140596a20* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140593700(map, map->entries, keyHash, key, value, &result))
        FUN_140595f50(map);
}
}   // namespace f4m_140596a20

// @f4 0x140596ab0
namespace f4m_140596ab0 {
struct HashMap_140596ab0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140593870(HashMap_140596ab0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140596060(HashMap_140596ab0* map);

void FUN_140596ab0(HashMap_140596ab0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140593870(map, map->entries, keyHash, key, value, &result))
        FUN_140596060(map);
}
}   // namespace f4m_140596ab0

// @f4 0x140596b40
namespace f4m_140596b40 {
struct BGSScene;

// SCENE_QUESTSTAGEDATA  // src: PDB 1.10.155
struct SCENE_QUESTSTAGEDATA
{
    uint16_t usBeginStageID;
    uint16_t usEndStageID;
};

// BSTScatterTableEntry<BGSScene const*, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage>  // src: PDB 1.10.155
struct ScatterTableEntry
{
    const BGSScene* Key;
    SCENE_QUESTSTAGEDATA Value;
    ScatterTableEntry* pNext;
};

// BSTScatterTableKernel<...>::NoOpPreviousValueFunctor  // src: PDB 1.10.155
struct NoOpPreviousValueFunctor
{
};

// BSTScatterTableBase<BSTScatterTableTraits<BGSScene const*, SCENE_QUESTSTAGEDATA, ...>>  // src: PDB 1.10.155
struct BSTScatterTableBase
{
    uint8_t pad0;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterTableEntry* pTerminator;
    uint8_t pad18[8];
    ScatterTableEntry* pTable;
};

// BSTScatterTableKernel<...>::SetAt  // src: PDB 1.10.155
bool FUN_1405939e0(BSTScatterTableBase* self, ScatterTableEntry* pTable, uint32_t uiHash, const BGSScene** aKey,
                   const SCENE_QUESTSTAGEDATA* aValue, NoOpPreviousValueFunctor& previousValue);
// BSTScatterTableBase<...>::Rehash  // src: PDB 1.10.155
void FUN_140596170(BSTScatterTableBase* self);
// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void FUN_141b10830(uint32_t* pcrc, uint64_t uiKey, uint32_t uiHash);

// BSTScatterTableBase<...>::SetAtImpl  // src: PDB 1.10.155
// Inserts the key/value pair; while the insertion fails the table is rehashed and the insert retried.
bool FUN_140596b40(BSTScatterTableBase* self, const BGSScene** aKey, const SCENE_QUESTSTAGEDATA* aValue)
{
    uint32_t aiCRC;
    FUN_141b10830(&aiCRC, (uint64_t)*aKey, 0);
    uint32_t uiHash = aiCRC;

    NoOpPreviousValueFunctor previousValue;
    bool result = FUN_1405939e0(self, self->pTable, uiHash, aKey, aValue, previousValue);
    while (!result)
    {
        FUN_140596170(self);
        result = FUN_1405939e0(self, self->pTable, uiHash, aKey, aValue, previousValue);
    }
    return result;
}
}   // namespace f4m_140596b40

// @f4 0x140596c00
namespace f4m_140596c00 {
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
    uint64_t gap;
    HashEntry* entries;
};

extern HashTable DAT_143714660;
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);
extern bool FUN_140593700(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const float& amount, void* result);
extern void FUN_140595f50(HashTable* table);

// Adds a key to a global scatter table when the amount is positive, otherwise removes it.
void FUN_140596c00(uint64_t key, float amount)
{
    if (!(amount > 0.0f)) {
        uint32_t& hash = *reinterpret_cast<uint32_t*>(&amount);
        FUN_141b10830(&hash, key, 0);
        HashEntry* entries = DAT_143714660.entries;
        if (entries) {
            HashEntry* entry = &entries[size_t(hash) & (DAT_143714660.capacity - 1)];
            if (entry->next) {
                HashEntry* previous = 0;
                do {
                    if (entry->key == key) {
                        HashEntry* following = entry->next;
                        if (following == DAT_143714660.chainEnd) {
                            if (previous)
                                previous->next = DAT_143714660.chainEnd;
                            entry->next = 0;
                            ++DAT_143714660.freeCount;
                            return;
                        }
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), following, sizeof(*following));
                        following->next = 0;
                        ++DAT_143714660.freeCount;
                        return;
                    }
                    previous = entry;
                    entry = entry->next;
                } while (entry != DAT_143714660.chainEnd);
            }
        }
    } else {
        uint64_t keyCopy = key;
        uint32_t insertHash;
        uint8_t result;
        FUN_141b10830(&insertHash, key, 0);
        uint32_t hashValue = insertHash;
        if (!FUN_140593700(&DAT_143714660, DAT_143714660.entries, hashValue, &keyCopy, amount, &result)) {
            do {
                FUN_140595f50(&DAT_143714660);
            } while (!FUN_140593700(&DAT_143714660, DAT_143714660.entries, hashValue, &keyCopy, amount, &result));
        }
    }
}
}   // namespace f4m_140596c00

// @f4 0x140596df0
namespace f4m_140596df0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class BGSScene;

typedef BSTScatterTableTraits<BGSScene*, float, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BGSScene*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene*, float,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSTScatterTable<OverrideTraits> DAT_143714690;        // BGSScene -> max dialogue distance

// src: PC_PDB_2019
class BGSScene
{
public:
    void SetMaxDialogueDistance(float afDistance);
};

// src: PC_PDB_2019 0x140596df0
void BGSScene::SetMaxDialogueDistance(float afDistance)
{
    if (!(afDistance > 0.0f))
        DAT_143714690.Remove(this);
    else
        DAT_143714690.SetAt(this, afDistance);
}
}   // namespace f4m_140596df0

// @f4 0x140596f60
namespace f4m_140596f60 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class BGSScene;

typedef BSTScatterTableTraits<BGSScene*, float, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BGSScene*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene*, float,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSTScatterTable<OverrideTraits> DAT_1437146c0;        // BGSScene -> max dialogue FOV

// src: PC_PDB_2019
class BGSScene
{
public:
    void SetMaxDialogueFOV(float afFOV);
};

// src: PC_PDB_2019 0x140596f60
void BGSScene::SetMaxDialogueFOV(float afFOV)
{
    if (!(afFOV > 0.0f))
        DAT_1437146c0.Remove(this);
    else
        DAT_1437146c0.SetAt(this, afFOV);
}
}   // namespace f4m_140596f60
