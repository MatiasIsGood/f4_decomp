// src/f4staging/f4blk_140c40000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTEventSink.h"
#include <type_traits>
#include "MemoryManager.h"
#include <string.h>

// @f4 0x140c432ac
namespace f4m_140c432ac {
struct PipboyStatsDataPrimaryBase_140c432ac {
    virtual ~PipboyStatsDataPrimaryBase_140c432ac();
    char pad[0x90];
};

struct PipboyStatsDataSecondaryBase_140c432ac {
    virtual ~PipboyStatsDataSecondaryBase_140c432ac();
};

class PipboyStatsData : public PipboyStatsDataPrimaryBase_140c432ac, public PipboyStatsDataSecondaryBase_140c432ac {
public:
    // src: RTTI 0x140c432ac
    virtual ~PipboyStatsData();
};


template <class T>
void InstantiateVtable_140c432ac() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c432ac<PipboyStatsData>();
}   // namespace f4m_140c432ac

// @f4 0x140c432b8
namespace f4m_140c432b8 {
// src: RTTI PipboyStatsData
class PipboyThrottleManager;
class PipboyObject;
namespace BGSInventoryListEvent { struct Event; }

// src: reasoned from the secondary base position. The preceding base
// subobjects are opaque to the deleting destructor.
class PipboyStatsPrimaryBases
{
public:
    virtual ~PipboyStatsPrimaryBases();

private:
    std::aligned_storage<0xA0 - sizeof(void*), 8>::type state;
};

class PipboyStatsData : public PipboyStatsPrimaryBases, public BSTEventSink<BGSInventoryListEvent::Event>
{
public:
    PipboyStatsData(PipboyThrottleManager&, PipboyObject&);
    virtual ~PipboyStatsData();
};

PipboyStatsData::PipboyStatsData(PipboyThrottleManager&, PipboyObject&)
{
}
}   // namespace f4m_140c432b8

// @f4 0x140c432c4
namespace f4m_140c432c4 {
struct PipboyStatsDataPrimaryBase_140c432c4 {
    virtual ~PipboyStatsDataPrimaryBase_140c432c4();
    char pad[0xa0];
};

struct PipboyStatsDataSecondaryBase_140c432c4 {
    virtual ~PipboyStatsDataSecondaryBase_140c432c4();
};

class PipboyStatsData : public PipboyStatsDataPrimaryBase_140c432c4, public PipboyStatsDataSecondaryBase_140c432c4 {
public:
    // src: RTTI 0x140c432c4
    virtual ~PipboyStatsData();
};


template <class T>
void InstantiateVtable_140c432c4() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c432c4<PipboyStatsData>();
}   // namespace f4m_140c432c4

// @f4 0x140c432d0
namespace f4m_140c432d0 {
struct PipboyStatsDataPrimaryBase_140c432d0 {
    virtual ~PipboyStatsDataPrimaryBase_140c432d0();
    char pad[0xa8];
};

struct PipboyStatsDataSecondaryBase_140c432d0 {
    virtual ~PipboyStatsDataSecondaryBase_140c432d0();
};

class PipboyStatsData : public PipboyStatsDataPrimaryBase_140c432d0, public PipboyStatsDataSecondaryBase_140c432d0 {
public:
    // src: RTTI 0x140c432d0
    virtual ~PipboyStatsData();
};


template <class T>
void InstantiateVtable_140c432d0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c432d0<PipboyStatsData>();
}   // namespace f4m_140c432d0

// @f4 0x140c432dc
namespace f4m_140c432dc {
struct PipboyStatsDataPrimaryBase_140c432dc {
    virtual ~PipboyStatsDataPrimaryBase_140c432dc();
    char pad[0xb0];
};

struct PipboyStatsDataSecondaryBase_140c432dc {
    virtual ~PipboyStatsDataSecondaryBase_140c432dc();
};

class PipboyStatsData : public PipboyStatsDataPrimaryBase_140c432dc, public PipboyStatsDataSecondaryBase_140c432dc {
public:
    // src: RTTI 0x140c432dc
    virtual ~PipboyStatsData();
};


template <class T>
void InstantiateVtable_140c432dc() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c432dc<PipboyStatsData>();
}   // namespace f4m_140c432dc

// @f4 0x140c432e8
namespace f4m_140c432e8 {
struct PipboyStatsDataPrimaryBase_140c432e8 {
    virtual ~PipboyStatsDataPrimaryBase_140c432e8();
    char pad[0xb8];
};

struct PipboyStatsDataSecondaryBase_140c432e8 {
    virtual ~PipboyStatsDataSecondaryBase_140c432e8();
};

class PipboyStatsData : public PipboyStatsDataPrimaryBase_140c432e8, public PipboyStatsDataSecondaryBase_140c432e8 {
public:
    // src: RTTI 0x140c432e8
    virtual ~PipboyStatsData();
};


template <class T>
void InstantiateVtable_140c432e8() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c432e8<PipboyStatsData>();
}   // namespace f4m_140c432e8

// @f4 0x140c43300
namespace f4m_140c43300 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class PipboyStatsData;

void FUN_140c08c40(PipboyStatsData* object);  // PipboyStatsData's destructor

// src: RTTI (slot 0 of PipboyStatsData's vtable, .?AVPipboyStatsData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyStatsData* object, unsigned int flags)
{
    FUN_140c08c40(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c43300

// @f4 0x140c43360
namespace f4m_140c43360 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140c43360(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c43360

// @f4 0x140c433b0
namespace f4m_140c433b0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140c433b0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c433b0

// @f4 0x140c434d0
namespace f4m_140c434d0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140c434d0(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140c434d0(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140c434d0

// @f4 0x140c43530
namespace f4m_140c43530 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140c43530(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140c43530(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140c43530

// @f4 0x140c43590
namespace f4m_140c43590 {
void FUN_141b10830(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool FUN_140c43590(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_140c43590

// @f4 0x140c43630
namespace f4m_140c43630 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_140c43630
{
    uint64_t key;
    uint64_t value;
    HashEntry_140c43630* next;
};

struct HashMap_140c43630
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_140c43630* sentinel;
    uint64_t unk18;
    HashEntry_140c43630* entries;
};

bool FUN_140c43630(HashMap_140c43630* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_140c43630* found = nullptr;
    if (map->entries) {
        HashEntry_140c43630* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_140c43630

// @f4 0x140c436d0
namespace f4m_140c436d0 {
// BSTScatterTableEntry<MagicItem*, PipboyObject*>: one slot of the hash table.
struct MagicItemPipboyObjectEntry {
    void* key;
    void* value;
    MagicItemPipboyObjectEntry* next;
};

// BSTScatterTableKernel for keys MagicItem* and values PipboyObject*: the counts of a hash table.
struct MagicItemPipboyObjectEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    MagicItemPipboyObjectEntry* GetNewEntry(MagicItemPipboyObjectEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
MagicItemPipboyObjectEntry* MagicItemPipboyObjectEntryKernel::GetNewEntry(MagicItemPipboyObjectEntry* entries)
{
    MagicItemPipboyObjectEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140c436d0

// @f4 0x140c43730
namespace f4m_140c43730 {
// BSTScatterTableEntry<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>, PipboyObject*>: one slot of the hash table.
struct BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountPipboyObjectEntry {
    void* key;
    void* value;
    BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountPipboyObjectEntry* next;
};

// BSTScatterTableKernel for keys BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount> and values PipboyObject*: the counts of a hash table.
struct BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountPipboyObjectEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountPipboyObjectEntry* GetNewEntry(BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountPipboyObjectEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountPipboyObjectEntry* BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountPipboyObjectEntryKernel::GetNewEntry(BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountPipboyObjectEntry* entries)
{
    BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountPipboyObjectEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140c43730

// @f4 0x140c43790
namespace f4m_140c43790 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_140c43790(Context* context, Key** key)
{
    Handle handle;
    FUN_141b10830(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_140c43790

// @f4 0x140c437b0
namespace f4m_140c437b0 {
struct Result_140c437b0
{
    Result_140c437b0(const Result_140c437b0& o) : value(o.value) {}
    uint32_t value;
};

Result_140c437b0 FUN_141b10830(void* object, uint32_t flag);

uint32_t FUN_140c437b0(void* unused, void** object)
{
    Result_140c437b0 r = FUN_141b10830(*object, 0);
    return r.value;
}
}   // namespace f4m_140c437b0

// @f4 0x140c438d0
namespace f4m_140c438d0 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_140c438d0
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool FUN_140c438d0(HashTableHeader_140c438d0* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140c438d0

// @f4 0x140c43940
namespace f4m_140c43940 {
struct HashEntry_140c43940
{
    uint64_t key;                     // 0x00
    void* value;                      // 0x08
    HashEntry_140c43940* next;        // 0x10: null when the slot is empty
};

struct HashTable_140c43940
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04: power of two
    char pad08[0x8];
    HashEntry_140c43940* sentinel;    // 0x10
    char pad18[0x8];
    HashEntry_140c43940* entries;     // 0x20
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

static inline HashEntry_140c43940* Find_140c43940(HashTable_140c43940* table, HashEntry_140c43940* entries, uint32_t hash, const uint64_t* key)
{
    HashEntry_140c43940* result = 0;
    if (entries)
    {
        HashEntry_140c43940* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

bool FUN_140c43940(HashTable_140c43940* table, const uint64_t* key)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_140c43940* entry = Find_140c43940(table, table->entries, hash, key);
    return entry ? true : false;
}
}   // namespace f4m_140c43940

// @f4 0x140c439e0
namespace f4m_140c439e0 {
// FUN_140c439e0: the pointer at +0xC8 of the object FUN_14006b1f0 returns.
// src: reasoned (name unknown)
struct Inner_140c439e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    void*    value;  // C8
};

Inner_140c439e0* FUN_14006b1f0();

void* FUN_140c439e0()
{
    return FUN_14006b1f0()->value;
}
}   // namespace f4m_140c439e0

// @f4 0x140c43a20
namespace f4m_140c43a20 {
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

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void FUN_140c43e40(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_140c43a20();
};

void BSTScatterTable::FUN_140c43a20() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_140c43e40(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140c43a20

// @f4 0x140c43b30
namespace f4m_140c43b30 {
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

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void FUN_140c43f90(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_140c43b30();
};

void BSTScatterTable::FUN_140c43b30() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_140c43f90(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140c43b30

// @f4 0x140c43c40
namespace f4m_140c43c40 {
// FUN_140c43c40: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_140c43c40
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140c42720(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_140c43c40
{
	void*           vtbl;   // 00
	Table_140c43c40 table;  // 08

	void FUN_140c43c40(void* const& a_key, void* a_value);
};
void Owner_140c43c40::FUN_140c43c40(void* const& a_key, void* a_value)
{
	Table_140c43c40* t = &table;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_140c42720(t->entries, hash, a_key, value);
}
}   // namespace f4m_140c43c40

// @f4 0x140c43ca0
namespace f4m_140c43ca0 {
// FUN_140c43ca0: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_140c43ca0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140c42800(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_140c43ca0
{
	void*           vtbl;   // 00
	Table_140c43ca0 table;  // 08

	void FUN_140c43ca0(void* const& a_key, void* a_value);
};
void Owner_140c43ca0::FUN_140c43ca0(void* const& a_key, void* a_value)
{
	Table_140c43ca0* t = &table;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_140c42800(t->entries, hash, a_key, value);
}
}   // namespace f4m_140c43ca0

// @f4 0x140c43d00
namespace f4m_140c43d00 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_140c42720(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_140c43d00(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_140c42720(a, b, c, d, &value);
}
}   // namespace f4m_140c43d00

// @f4 0x140c43d30
namespace f4m_140c43d30 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_140c42800(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_140c43d30(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_140c42800(a, b, c, d, &value);
}
}   // namespace f4m_140c43d30

// @f4 0x140c43d60
namespace f4m_140c43d60 {
// FUN_140c43d60: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_140c43d60
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140c42720(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void FUN_140c43d60(void* const& a_key, void* a_value);
};

void Table_140c43d60::FUN_140c43d60(void* const& a_key, void* a_value)
{
	Table_140c43d60* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_140c42720(t->entries, hash, a_key, value);
}
}   // namespace f4m_140c43d60

// @f4 0x140c43dc0
namespace f4m_140c43dc0 {
// FUN_140c43dc0: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_140c43dc0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140c42800(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void FUN_140c43dc0(void* const& a_key, void* a_value);
};

void Table_140c43dc0::FUN_140c43dc0(void* const& a_key, void* a_value)
{
	Table_140c43dc0* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_140c42800(t->entries, hash, a_key, value);
}
}   // namespace f4m_140c43dc0

// @f4 0x140c43e40
namespace f4m_140c43e40 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool FUN_140c43e40(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* FUN_140c436d0(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::FUN_140c43e40(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = FUN_140c436d0(this, entries);
            uint32_t existingHash;
            FUN_141b10830(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_140c43e40

// @f4 0x140c43f90
namespace f4m_140c43f90 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool FUN_140c43f90(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* FUN_140c43730(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::FUN_140c43f90(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = FUN_140c43730(this, entries);
            uint32_t existingHash;
            FUN_141b10830(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_140c43f90
