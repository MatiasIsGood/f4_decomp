// src/f4staging/f4blk_140380000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include <new>

// @f4 0x140386040
namespace f4m_140386040 {
struct BSTEventSinkLocationCleared_Event;  // BSTEventSink<LocationCleared::Event>

// BSTArray<BSTEventSink<LocationCleared::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationCleared_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<LocationCleared::Event>*, BSTEventSink<LocationCleared::Event>*>: tells whether two items are the same.
struct BSTEventSinkLocationCleared_EventEqualFunctor {
    bool operator()(const BSTEventSinkLocationCleared_Event* a, const BSTEventSinkLocationCleared_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140386040(BSTEventSinkLocationCleared_EventPtrArray& array, BSTEventSinkLocationCleared_Event*& key, BSTEventSinkLocationCleared_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkLocationCleared_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140386040

// @f4 0x1403860a0
namespace f4m_1403860a0 {
struct BSTEventSinkLocationCleared_Event;  // BSTEventSink<LocationCleared::Event>

// BSTArray<BSTEventSink<LocationCleared::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationCleared_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_1403860a0(BSTEventSinkLocationCleared_EventPtrArray& array, BSTEventSinkLocationCleared_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkLocationCleared_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1403860a0

// @f4 0x140386100
namespace f4m_140386100 {
struct BSTEventSinkLocationLinked_Event;  // BSTEventSink<LocationLinked::Event>

// BSTArray<BSTEventSink<LocationLinked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationLinked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<LocationLinked::Event>*, BSTEventSink<LocationLinked::Event>*>: tells whether two items are the same.
struct BSTEventSinkLocationLinked_EventEqualFunctor {
    bool operator()(const BSTEventSinkLocationLinked_Event* a, const BSTEventSinkLocationLinked_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140386100(BSTEventSinkLocationLinked_EventPtrArray& array, BSTEventSinkLocationLinked_Event*& key, BSTEventSinkLocationLinked_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkLocationLinked_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140386100

// @f4 0x140386160
namespace f4m_140386160 {
struct BSTEventSinkLocationLinked_Event;  // BSTEventSink<LocationLinked::Event>

// BSTArray<BSTEventSink<LocationLinked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationLinked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_140386160(BSTEventSinkLocationLinked_EventPtrArray& array, BSTEventSinkLocationLinked_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkLocationLinked_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140386160

// @f4 0x1403861c0
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1403861c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void FUN_1403861c0(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_1403861c0
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140386280
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140386280 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void FUN_140386280(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 4);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_140386280
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140386340
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140386340 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void FUN_140386340(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 4);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_140386340
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140386400
namespace f4m_140386400 {
struct OwnedObject;

// One chained hash-table slot.
struct HashEntry_140386400
{
    uint32_t key;               // 0x00
    uint32_t value;             // 0x04
    HashEntry_140386400* next;  // 0x08
};

// The table: bucket array at 0x20.
struct HashTable_140386400
{
    int unk00;
    uint32_t count;      // 0x04
    uint32_t limit;      // 0x08
    uint32_t unk0C;      // 0x0C
    void* end;           // 0x10
    int unk18;
    HashEntry_140386400* buckets;   // 0x20
};

typedef void (*ReleaseEntryFn_140386400)(uint32_t* key, uint32_t* value);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(uint64_t*,int*);
void FUN_141b0f2e0(uint64_t*,OwnedObject*,int);

// Releases every node of the table with the given callback and optionally frees its bucket array.
void FUN_140386400(HashTable_140386400* table, ReleaseEntryFn_140386400 release, bool freeBuckets)
{
    HashEntry_140386400* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->next != 0)
            {
                uint32_t key = entry->key;
                release(&key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (freeBuckets)
        {
            HashEntry_140386400* block = table->buckets;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, (OwnedObject*)block, 0);
            table->count = 0;
            table->buckets = 0;
        }
    }
    else
    {
        table->count = 0;
    }
    table->limit = table->count;
    table->unk0C = table->count;
}
}   // namespace f4m_140386400

// @f4 0x1403864c0
namespace f4m_1403864c0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

struct ArrayHolder {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct TableEntry {
    uint64_t field_00;
    ArrayHolder* holder;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    TableEntry* entries;
};

// Releases the arrays owned by the table's entries and optionally the entry storage.
void FUN_1403864c0(Table* table, int unused, bool freeEntries) {
    TableEntry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            TableEntry* entry = entries;
            do {
                --remaining;
                if (entry->field_10) {
                    ArrayHolder* holder = entry->holder;
                    if (holder) {
                        if (holder->allocator.data) {
                            holder->allocator.Deallocate();
                            holder->base.size = 0;
                        }
                        FUN_141b10fc0(&holder->base);
                        FUN_141b11250(&holder->allocator);
                        if (DAT_1438cce00 != 2)
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        FUN_141b0f2e0(&DAT_1438cc980, holder, false);
                    }
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeEntries) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1403864c0

// @f4 0x1403865e0
namespace f4m_1403865e0 {
// FUN_1403865e0: removes the given value from an array of 32-bit values and says whether it was there: the first
// equal element is found, and the elements after it move down one place (an array of one element is just emptied).
// The array uses include/ BSTArray.h; the owning struct is a private stand-in in own words.

struct ValueArray
{
    bool FUN_1403865e0(const uint32_t& value);

    uint32_t Find(const uint32_t& value) const
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t size = base.size;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<uint32_t*>(allocator.data)[i] == value)
                index = i;
        }
        return index;
    }

    void Clear()
    {
        if (allocator.data)
            base.size = 0;
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1)
            Clear();
        else
        {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(uint32_t));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool ValueArray::FUN_1403865e0(const uint32_t& value)
{
    uint32_t index = Find(value);
    if (index != 0xFFFFFFFF)
        RemoveAt(index);
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1403865e0

// @f4 0x140386680
namespace f4m_140386680 {
void FUN_141b10d10(uint32_t* count, uint32_t* entries, uint32_t destination,
                   uint32_t source, uint32_t amount, uint32_t elementSize);

struct IdArray
{
    uint32_t* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t Find(const uint32_t& value) const
    {
        uint32_t found = uint32_t(-1);
        const uint32_t size = count;
        uint32_t index = 0;
        if (size)
        {
            size_t byteOffset = 0;
            do
            {
                if (found != uint32_t(-1))
                    break;
                const uint32_t* entry = reinterpret_cast<const uint32_t*>(
                    reinterpret_cast<const uint8_t*>(entries) + byteOffset);
                if (*entry == value)
                    found = index;
                ++index;
                byteOffset += sizeof(*entry);
            }
            while (index < size);
        }
        return found;
    }

    void Erase(uint32_t index)
    {
        if (count == 1)
        {
            if (entries)
                count = 0;
        }
        else
        {
            FUN_141b10d10(&count, entries, index, index + 1, count - index - 1, sizeof(*entries));
            --count;
        }
    }
};

bool FUN_140386680(IdArray* array, const uint32_t& value)
{
    const uint32_t index = array->Find(value);
    if (index != uint32_t(-1))
        array->Erase(index);
    return index != uint32_t(-1);
}
}   // namespace f4m_140386680

// @f4 0x140386720
namespace f4m_140386720 {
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

extern HashEntry* FUN_14038a1e0(HashTable* table, HashEntry* entries);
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
bool FUN_140386720(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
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
                HashEntry* freeEntry = FUN_14038a1e0(table, entries);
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
}   // namespace f4m_140386720

// @f4 0x140386a20
namespace f4m_140386a20 {
struct Val8_140386a20 { uint32_t lo; uint32_t hi; };

struct ScatterEntry_140386a20 {
    uint32_t key;
    Val8_140386a20 value;
    ScatterEntry_140386a20* next;

    void Set(const uint32_t& newKey, const Val8_140386a20& newValue, ScatterEntry_140386a20* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_140386a20;
extern ScatterEntry_140386a20* FUN_14038a2a0(ScatterTable_140386a20* table, ScatterEntry_140386a20* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140386a20 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140386a20* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_140386a20* entries, uint32_t hash, const uint32_t* key, const Val8_140386a20* value);
};

bool ScatterTable_140386a20::InsertEntry(ScatterEntry_140386a20* entries, uint32_t hash, const uint32_t* key, const Val8_140386a20* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140386a20* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140386a20* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value.lo = value->lo;
                    cur->value.hi = value->hi;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_140386a20* freeEntry = FUN_14038a2a0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_140386a20* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140386a20), entry, sizeof(ScatterEntry_140386a20));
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
}   // namespace f4m_140386a20

// @f4 0x140386ba0
namespace f4m_140386ba0 {
struct HandleKey_140386ba0 {
    uint32_t raw;
    HandleKey_140386ba0() : raw(0) {}
    HandleKey_140386ba0(const HandleKey_140386ba0& o) : raw(o.raw) {}
};


struct ScatterEntry_140386ba0 {
    HandleKey_140386ba0 key;
    uint32_t value;
    ScatterEntry_140386ba0* next;

    ScatterEntry_140386ba0(const HandleKey_140386ba0& newKey, const uint32_t& newValue, ScatterEntry_140386ba0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140386ba0;
extern ScatterEntry_140386ba0* FUN_14038a300(ScatterTable_140386ba0* table, ScatterEntry_140386ba0* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140386ba0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140386ba0* sentinel;

    bool SetAt(ScatterEntry_140386ba0* entries, uint32_t hash, const HandleKey_140386ba0* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x140386ba0
bool ScatterTable_140386ba0::SetAt(ScatterEntry_140386ba0* entries, uint32_t hash, const HandleKey_140386ba0* key, const uint32_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140386ba0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140386ba0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140386ba0* cur = entry;
            do {
                if (cur->key.raw == key->raw) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_140386ba0* freeEntry = FUN_14038a300(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key.raw, 0);
                    ScatterEntry_140386ba0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140386ba0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140386ba0), entry, sizeof(ScatterEntry_140386ba0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140386ba0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140386ba0

// @f4 0x140386d10
namespace f4m_140386d10 {
struct ScatterEntry_140386d10 {
    uint32_t key;
    ScatterEntry_140386d10* next;
    ScatterEntry_140386d10(const uint32_t& newKey, ScatterEntry_140386d10* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_140386d10;
extern ScatterEntry_140386d10* FUN_1400b30b0(ScatterTable_140386d10* table, ScatterEntry_140386d10* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140386d10 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140386d10* sentinel;
    int SetAtIfNotPresent(ScatterEntry_140386d10* entries, uint32_t hash, const uint32_t* key);
};

// src: PC_PDB_2019 0x140386d10
int ScatterTable_140386d10::SetAtIfNotPresent(ScatterEntry_140386d10* entries, uint32_t hash, const uint32_t* key) {
    int result = 0;
    if (entries) {
        ScatterEntry_140386d10* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140386d10(*key, sentinel);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry_140386d10* cur = entry;
            do {
                if (cur->key == *key) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140386d10* freeEntry = FUN_1400b30b0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_140386d10* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140386d10(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140386d10), entry, sizeof(ScatterEntry_140386d10));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140386d10(*key, sentinel);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140386d10

// @f4 0x140386e60
namespace f4m_140386e60 {
// src: PDB 1.10.155 (BSTScatterTableBase for unsigned key/value pairs)
struct LocationScatterTable
{
    char reserved[0x20];
    void* pTable; // src: PDB 1.10.155, +0x20
};

struct NoOpPreviousValueFunctor {};       // src: PDB 1.10.155

unsigned int FUN_141b107a0(unsigned int* out, unsigned int value, unsigned int seed); // src: PDB 1.10.155 (BSCRC32::GenerateCRC)
int FUN_140386d10(LocationScatterTable* self, void* table, unsigned int crc, unsigned int* key,
                  const unsigned int* value, NoOpPreviousValueFunctor* functor); // src: PDB 1.10.155 (SetAtIfNotPresent)
void FUN_1400b3e50(LocationScatterTable* self); // src: PDB 1.10.155 (Rehash)

// BSTScatterTableBase<...>::SetAtIfNotPresentImpl  // src: PDB 1.10.155
bool FUN_140386e60(LocationScatterTable* self, unsigned int* aKey, const unsigned int* aValue,
                   NoOpPreviousValueFunctor* arPreviousValue)
{
    unsigned int aiCRC;
    FUN_141b107a0(&aiCRC, *aKey, 0);
    unsigned int v6 = aiCRC;
    int i = FUN_140386d10(self, self->pTable, v6, aKey, aValue, arPreviousValue);
    while ( i == 0 )
    {
        FUN_1400b3e50(self);
        i = FUN_140386d10(self, self->pTable, v6, aKey, aValue, arPreviousValue);
    }
    return i == 1;
}
}   // namespace f4m_140386e60

// @f4 0x140386f00
namespace f4m_140386f00 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140386720(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_14038b330(Object* object);

// Retries an operation until it succeeds.
void FUN_140386f00(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140386720(object, object->field_20, value, id, arg, extra))
        FUN_14038b330(object);
}
}   // namespace f4m_140386f00

// @f4 0x140386f90
namespace f4m_140386f90 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140386890(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_14038b440(Object* object);

// Retries an operation until it succeeds.
void FUN_140386f90(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140386890(object, object->field_20, value, id, arg, extra))
        FUN_14038b440(object);
}
}   // namespace f4m_140386f90
