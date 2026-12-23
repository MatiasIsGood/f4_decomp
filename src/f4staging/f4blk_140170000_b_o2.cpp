// src/f4staging/f4blk_140170000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"

// @f4 0x14017b070
namespace f4m_14017b070 {
struct Entry {
    void* field_00;
    void* data;
    void* flag;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

extern void FUN_1401777a0(void* object);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void FUN_141b0f450(void* heap, void* state);
extern void FUN_141b0f2e0(void* heap, void* memory, bool flag);

// Releases the data of every entry in a container and optionally the entry storage.
void FUN_14017b070(Container* container, int unused, bool freeStorage)
{
    Entry* entries = container->entries;
    if (entries) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                --remaining;
                if (entry->flag) {
                    void* data = entry->data;
                    if (data) {
                        FUN_1401777a0(data);
                        if (DAT_1438cce00 != 2)
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        FUN_141b0f2e0(&DAT_1438cc980, data, false);
                    }
                    entry->flag = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* storage = container->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, storage, false);
            container->count = 0;
            container->entries = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_14017b070

// @f4 0x14017b170
namespace f4m_14017b170 {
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

extern HashEntry* FUN_14017e720(HashTable* table, HashEntry* entries);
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
bool FUN_14017b170(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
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
                HashEntry* freeEntry = FUN_14017e720(table, entries);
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
}   // namespace f4m_14017b170

// @f4 0x14017b2e0
namespace f4m_14017b2e0 {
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

extern HashEntry* FUN_14017e780(HashTable* table, HashEntry* entries);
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
bool FUN_14017b2e0(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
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
                HashEntry* freeEntry = FUN_14017e780(table, entries);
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
}   // namespace f4m_14017b2e0

// @f4 0x14017b450
namespace f4m_14017b450 {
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

extern HashEntry* FUN_14017e7e0(HashTable* table, HashEntry* entries);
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
bool FUN_14017b450(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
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
                HashEntry* freeEntry = FUN_14017e7e0(table, entries);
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
}   // namespace f4m_14017b450

// @f4 0x14017b5c0
namespace f4m_14017b5c0 {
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

extern HashEntry* FUN_14017e840(HashTable* table, HashEntry* entries);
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
bool FUN_14017b5c0(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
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
                HashEntry* freeEntry = FUN_14017e840(table, entries);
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
}   // namespace f4m_14017b5c0

// @f4 0x14017b730
namespace f4m_14017b730 {
typedef uint32_t _Key_14017b730;
struct _Val_14017b730 { uint64_t a; uint64_t b; };
struct _Entry_14017b730 { _Key_14017b730 key; uint32_t pad04; _Val_14017b730 val; _Entry_14017b730* next; };

extern "C" {
    _Entry_14017b730* FUN_14017e8a0(void* table, _Entry_14017b730* entries);
    void FUN_141b107a0(uint32_t* outHash, _Key_14017b730 key, uint32_t seed);
}

static inline void FillEntry_14017b730(_Entry_14017b730* dst, _Key_14017b730 key, const _Val_14017b730& val, _Entry_14017b730* nxt) {
    dst->key = key;
    dst->val = val;
    dst->next = nxt;
}

struct _Table_14017b730 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    _Entry_14017b730* sentinel;

    // Inserts key-value entry into scatter table, resolving bucket collisions via free-list.
    // src: reasoned name
    bool Insert_14017b730(_Entry_14017b730* entries, uint32_t hash, const _Key_14017b730& key, const _Val_14017b730& val);
};

bool _Table_14017b730::Insert_14017b730(_Entry_14017b730* entries, uint32_t hash, const _Key_14017b730& key, const _Val_14017b730& val) {
    bool inserted = false;
    if (entries) {
        _Entry_14017b730* slot = &entries[(capacity - 1) & hash];
        _Key_14017b730 k = key;
        if (!slot->next) {
            FillEntry_14017b730(slot, k, val, sentinel);
            --freeCount;
            inserted = true;
        } else {
            _Entry_14017b730* cur = slot;
            bool found = false;
            do {
                if (cur->key == k) {
                    cur->val = val;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                _Entry_14017b730* spare = FUN_14017e8a0(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    FUN_141b107a0(&homeHash, slot->key, 0);
                    _Entry_14017b730* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        FillEntry_14017b730(spare, key, val, slot->next);
                        slot->next = spare;
                    } else {
                        _Entry_14017b730* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(_Entry_14017b730), slot, sizeof(_Entry_14017b730));
                        prev->next = spare;
                        FillEntry_14017b730(slot, key, val, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_14017b730

// @f4 0x14017b8d0
namespace f4m_14017b8d0 {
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

extern "C" ScatterTableEntry* FUN_14017e8f0(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_14017b8d0(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_14017b8d0(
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
                ScatterTableEntry* freeEntry = FUN_14017e8f0(this, entries);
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
}   // namespace f4m_14017b8d0

// @f4 0x14017ba40
namespace f4m_14017ba40 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_14017b170(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_14017f010(Object* object);

// Retries an operation until it succeeds.
void FUN_14017ba40(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_14017b170(object, object->field_20, value, id, arg, extra))
        FUN_14017f010(object);
}
}   // namespace f4m_14017ba40

// @f4 0x14017bad0
namespace f4m_14017bad0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_14017b2e0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_14017f120(Object* object);

// Retries an operation until it succeeds.
void FUN_14017bad0(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_14017b2e0(object, object->field_20, value, id, arg, extra))
        FUN_14017f120(object);
}
}   // namespace f4m_14017bad0

// @f4 0x14017bb60
namespace f4m_14017bb60 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_14017b450(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_14017f230(Object* object);

// Retries an operation until it succeeds.
void FUN_14017bb60(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_14017b450(object, object->field_20, value, id, arg, extra))
        FUN_14017f230(object);
}
}   // namespace f4m_14017bb60

// @f4 0x14017bbf0
namespace f4m_14017bbf0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_14017b5c0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_14017f340(Object* object);

// Retries an operation until it succeeds.
void FUN_14017bbf0(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_14017b5c0(object, object->field_20, value, id, arg, extra))
        FUN_14017f340(object);
}
}   // namespace f4m_14017bbf0

// @f4 0x14017bc80
namespace f4m_14017bc80 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_14017b730(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_14017f450(Object* object);

// Retries an operation until it succeeds.
void FUN_14017bc80(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_14017b730(object, object->field_20, value, id, arg, extra))
        FUN_14017f450(object);
}
}   // namespace f4m_14017bc80

// @f4 0x14017bd10
namespace f4m_14017bd10 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_14017f560(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_14017b8d0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_14017bd10(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14017b8d0(table, table->entries, keyHash, key, value, extra)) {
        FUN_14017f560(table);
    }
}
}   // namespace f4m_14017bd10

// @f4 0x14017bda0
namespace f4m_14017bda0 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void FUN_141b10d00(void* field);
void FUN_14017ec40(Object* object, uint32_t count, uint32_t flags);

Object* FUN_14017bda0(Object* object, uint32_t count, uint32_t flags)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    FUN_141b10d00(field);
    FUN_14017ec40(object, count, flags);
    return object;
}
}   // namespace f4m_14017bda0

// @f4 0x14017bdf0
namespace f4m_14017bdf0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_14017bdf0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_14017bdf0

// @f4 0x14017be10
namespace f4m_14017be10 {
struct ScrapHeap;
struct ArrayEntry;

struct BSTArrayCount
{
    uint32_t count;
};

struct BSScrapArrayAllocator
{
    ScrapHeap* heap;
    ArrayEntry* entries;
    uint32_t capacity;
};

struct ScrapArray : BSScrapArrayAllocator
{
    BSTArrayCount count;
};

void FUN_141b10d00(BSTArrayCount* count);
void FUN_14017ec40(ScrapArray* array, uint32_t minimumCapacity, uint32_t initialCount);

ScrapArray* FUN_14017be10(ScrapArray* array, uint32_t minimumCapacity, uint32_t initialCount)
{
    array->heap = 0;
    array->entries = 0;
    array->capacity = 0;
    FUN_141b10d00(&array->count);
    FUN_14017ec40(array, minimumCapacity, initialCount);
    return array;
}
}   // namespace f4m_14017be10
