// src/f4staging/f4blk_140c10000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>
#include <stdint.h>

// @f4 0x140c17030
namespace f4m_140c17030 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140c17030 { uint64_t key; void* value; ScatterEntry_140c17030* next; };

struct ScatterTable_140c17030 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140c17030* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140c17030* entries;

    __forceinline ScatterEntry_140c17030* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_140c17030* result = 0;
        if (entries) {
            ScatterEntry_140c17030* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140c17030 {
    uint8_t pad0[0x20];
    ScatterTable_140c17030 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140c17030(Owner_140c17030* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140c17030* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140c17030

// @f4 0x140c170c0
namespace f4m_140c170c0 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140c170c0 { uint64_t key; void* value; ScatterEntry_140c170c0* next; };

struct ScatterTable_140c170c0 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140c170c0* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140c170c0* entries;

    __forceinline ScatterEntry_140c170c0* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_140c170c0* result = 0;
        if (entries) {
            ScatterEntry_140c170c0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140c170c0 {
    uint8_t pad0[0x20];
    ScatterTable_140c170c0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140c170c0(Owner_140c170c0* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140c170c0* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140c170c0

// @f4 0x140c17150
namespace f4m_140c17150 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140c17150 { uint64_t key; void* value; ScatterEntry_140c17150* next; };

struct ScatterTable_140c17150 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140c17150* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140c17150* entries;

    __forceinline ScatterEntry_140c17150* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_140c17150* result = 0;
        if (entries) {
            ScatterEntry_140c17150* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140c17150 {
    uint8_t pad0[0x20];
    ScatterTable_140c17150 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140c17150(Owner_140c17150* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140c17150* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140c17150

// @f4 0x140c171e0
namespace f4m_140c171e0 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140c171e0 { uint64_t key; void* value; ScatterEntry_140c171e0* next; };

struct ScatterTable_140c171e0 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140c171e0* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140c171e0* entries;

    __forceinline ScatterEntry_140c171e0* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_140c171e0* result = 0;
        if (entries) {
            ScatterEntry_140c171e0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140c171e0 {
    uint8_t pad0[0x20];
    ScatterTable_140c171e0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140c171e0(Owner_140c171e0* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140c171e0* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140c171e0

// @f4 0x140c17270
namespace f4m_140c17270 {
struct BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEvent;  // BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>

// BSTArray<BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>*, BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>*>: tells whether two items are the same.
struct BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEventEqualFunctor {
    bool operator()(const BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEvent* a, const BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEventPtrArray& array, BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEvent*& key, BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140c17270

// @f4 0x140c172d0
namespace f4m_140c172d0 {
struct BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEvent;  // BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>

// BSTArray<BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEventPtrArray& array, BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140c172d0

// @f4 0x140c17330
namespace f4m_140c17330 {
struct BSTEventSinkActorEquipManagerEvent_Event;  // BSTEventSink<ActorEquipManagerEvent::Event>

// BSTArray<BSTEventSink<ActorEquipManagerEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorEquipManagerEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ActorEquipManagerEvent::Event>*, BSTEventSink<ActorEquipManagerEvent::Event>*>: tells whether two items are the same.
struct BSTEventSinkActorEquipManagerEvent_EventEqualFunctor {
    bool operator()(const BSTEventSinkActorEquipManagerEvent_Event* a, const BSTEventSinkActorEquipManagerEvent_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkActorEquipManagerEvent_EventPtrArray& array, BSTEventSinkActorEquipManagerEvent_Event*& key, BSTEventSinkActorEquipManagerEvent_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkActorEquipManagerEvent_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140c17330

// @f4 0x140c17390
namespace f4m_140c17390 {
struct BSTEventSinkActorEquipManagerEvent_Event;  // BSTEventSink<ActorEquipManagerEvent::Event>

// BSTArray<BSTEventSink<ActorEquipManagerEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorEquipManagerEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkActorEquipManagerEvent_EventPtrArray& array, BSTEventSinkActorEquipManagerEvent_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkActorEquipManagerEvent_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140c17390

// @f4 0x140c173f0
namespace f4m_140c173f0 {
struct BSTEventSinkPerkValueEvents_PerkValueChangedEvent;  // BSTEventSink<PerkValueEvents::PerkValueChangedEvent>

// BSTArray<BSTEventSink<PerkValueEvents::PerkValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkValueEvents_PerkValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PerkValueEvents::PerkValueChangedEvent>*, BSTEventSink<PerkValueEvents::PerkValueChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkPerkValueEvents_PerkValueChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkPerkValueEvents_PerkValueChangedEvent* a, const BSTEventSinkPerkValueEvents_PerkValueChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkPerkValueEvents_PerkValueChangedEventPtrArray& array, BSTEventSinkPerkValueEvents_PerkValueChangedEvent*& key, BSTEventSinkPerkValueEvents_PerkValueChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkPerkValueEvents_PerkValueChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140c173f0

// @f4 0x140c17450
namespace f4m_140c17450 {
struct BSTEventSinkPerkValueEvents_PerkValueChangedEvent;  // BSTEventSink<PerkValueEvents::PerkValueChangedEvent>

// BSTArray<BSTEventSink<PerkValueEvents::PerkValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkValueEvents_PerkValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkPerkValueEvents_PerkValueChangedEventPtrArray& array, BSTEventSinkPerkValueEvents_PerkValueChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPerkValueEvents_PerkValueChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140c17450

// @f4 0x140c174b0
namespace f4m_140c174b0 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void FUN_140c174b0(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_140c174b0

// @f4 0x140c17580
namespace f4m_140c17580 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_140c14d10(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_140c14e00(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_140c17580(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_140c14d10(list, key, 0, last);
            if (found != 0) {
                FUN_140c14e00(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_140c14e00(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140c17580

// @f4 0x140c17600
namespace f4m_140c17600 {
void FUN_141b0a730(void* target, void* argument, uint32_t mode);

// src: reasoned name (passes the object held at offset 0 and its argument to FUN_141b0a730 with mode 4, then answers 4).
uint32_t FUN_140c17600(void** holder, void* argument)
{
    FUN_141b0a730(*holder, argument, 4);
    return 4;
}
}   // namespace f4m_140c17600

// @f4 0x140c17620
namespace f4m_140c17620 {
void FUN_141b0a730(void* target, void* argument, uint32_t mode);

// src: reasoned name (passes the object held at offset 0 and its argument to FUN_141b0a730 with mode 4, then answers 4).
uint32_t FUN_140c17620(void** holder, void* argument)
{
    FUN_141b0a730(*holder, argument, 4);
    return 4;
}
}   // namespace f4m_140c17620

// @f4 0x140c17640
namespace f4m_140c17640 {
void FUN_141b0a730(void* target, void* argument, uint32_t mode);

// src: reasoned name (passes the object held at offset 0 and its argument to FUN_141b0a730 with mode 1, then answers 1).
uint32_t FUN_140c17640(void** holder, void* argument)
{
    FUN_141b0a730(*holder, argument, 1);
    return 1;
}
}   // namespace f4m_140c17640

// @f4 0x140c17660
namespace f4m_140c17660 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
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

extern HashEntry* FUN_140c1a430(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_140c17660(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_140c1a430(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b107a0(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140c17660

// @f4 0x140c177d0
namespace f4m_140c177d0 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* FUN_140c1a490(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_140c177d0(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_140c177d0(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = FUN_140c1a490(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140c177d0

// @f4 0x140c17940
namespace f4m_140c17940 {
struct ScatterEntry_140c17940 {
    uint64_t key;
    ScatterEntry_140c17940* next;

    ScatterEntry_140c17940(const uint64_t& newKey, ScatterEntry_140c17940* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_140c17940;
extern ScatterEntry_140c17940* FUN_140c1a4f0(ScatterTable_140c17940* table, ScatterEntry_140c17940* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_140c17940 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140c17940* sentinel;

    // src: reasoned name (insert 8-byte key into scatter set without growing)
    bool InsertEntry(ScatterEntry_140c17940* entries, uint32_t hash, const uint64_t* key);
};

bool ScatterTable_140c17940::InsertEntry(ScatterEntry_140c17940* entries, uint32_t hash, const uint64_t* key) {
    bool result = false;
    if (entries) {
        ScatterEntry_140c17940* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140c17940(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140c17940* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_140c17940* freeEntry = FUN_140c1a4f0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_140c17940* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140c17940(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140c17940), entry, sizeof(ScatterEntry_140c17940));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140c17940(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140c17940

// @f4 0x140c17a70
namespace f4m_140c17a70 {
struct ScatterEntry_140c17a70 {
    uint32_t key;
    ScatterEntry_140c17a70* next;
    ScatterEntry_140c17a70(const uint32_t& newKey, ScatterEntry_140c17a70* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_140c17a70;
extern ScatterEntry_140c17a70* FUN_140c1a540(ScatterTable_140c17a70* table, ScatterEntry_140c17a70* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140c17a70 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140c17a70* sentinel;
    int SetAtIfNotPresent(ScatterEntry_140c17a70* entries, uint32_t hash, const uint32_t* key);
};

// src: PC_PDB_2019 0x140c17a70
int ScatterTable_140c17a70::SetAtIfNotPresent(ScatterEntry_140c17a70* entries, uint32_t hash, const uint32_t* key) {
    int result = 0;
    if (entries) {
        ScatterEntry_140c17a70* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140c17a70(*key, sentinel);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry_140c17a70* cur = entry;
            do {
                if (cur->key == *key) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140c17a70* freeEntry = FUN_140c1a540(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_140c17a70* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140c17a70(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140c17a70), entry, sizeof(ScatterEntry_140c17a70));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140c17a70(*key, sentinel);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140c17a70

// @f4 0x140c17bc0
namespace f4m_140c17bc0 {
// FUN_140c17bc0: inserts a 32-bit key into a scatter table: the key is hashed (FUN_141b107a0), then the insert at that
// hash (FUN_140c17a70, with the two given values) is tried; while it reports the table full (0), the table grows
// (FUN_140c1bba0) and the insert is tried again. The answer is whether the insert answered 1. The table is a private
// stand-in of BSTScatterTable (CommonLibF4 BSTHashMap.h) with field names in own words until include/ has it.

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

class ScatterTable
{
public:
    struct Entry;

    bool FUN_140c17bc0(const uint32_t& key, void* first, void* second);
    uint32_t FUN_140c17a70(Entry* entries, uint32_t hash, const uint32_t& key, void* first, void* second);
    void FUN_140c1bba0();   // grows the table

    uint8_t unknown000[0x20];
    Entry* entries;
};

bool ScatterTable::FUN_140c17bc0(const uint32_t& key, void* first, void* second)
{
    uint32_t hash = HashKey(key);
    uint32_t result = FUN_140c17a70(entries, hash, key, first, second);
    while (result == 0)
    {
        FUN_140c1bba0();
        result = FUN_140c17a70(entries, hash, key, first, second);
    }
    return result == 1;
}
}   // namespace f4m_140c17bc0

// @f4 0x140c17c60
namespace f4m_140c17c60 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140c17660(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_140c1b870(Object* object);

// Retries an operation until it succeeds.
void FUN_140c17c60(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140c17660(object, object->field_20, value, id, arg, extra))
        FUN_140c1b870(object);
}
}   // namespace f4m_140c17c60

// @f4 0x140c17cf0
namespace f4m_140c17cf0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_140c1b980(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140c177d0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140c17cf0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140c177d0(table, table->entries, keyHash, key, value, extra)) {
        FUN_140c1b980(table);
    }
}
}   // namespace f4m_140c17cf0

// @f4 0x140c17d80
namespace f4m_140c17d80 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_140c1ba90(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140c17940(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140c17d80(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140c17940(table, table->entries, keyHash, key, value, extra)) {
        FUN_140c1ba90(table);
    }
}
}   // namespace f4m_140c17d80
