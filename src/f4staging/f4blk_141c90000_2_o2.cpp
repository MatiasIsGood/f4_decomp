// src/f4staging/f4blk_141c90000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x141c920e0
namespace f4m_141c920e0 {
// A value described by a one-letter type code.
struct TypedValue {
    uint32_t FUN_141c920e0() const;

    uint64_t unk00;
    const char* text;
    const char* typeCode;
};

// The number of bytes the value takes when stored: 1 for the byte-sized codes, 4 for the four-byte codes, the
// length with its terminator for strings, and 0 for anything else.
uint32_t TypedValue::FUN_141c920e0() const
{
    uint32_t size = 0;
    if (typeCode) {
        switch (*typeCode) {
        case 'b':
        case 'c':
        case 'h':
            size = 1;
            break;
        case 'a':
        case 'f':
        case 'i':
        case 'r':
        case 'u':
            size = 4;
            break;
        case 'S':
        case 's':
            if (text) {
                size = static_cast<uint32_t>(strlen(text)) + 1;
            }
            break;
        }
    }
    return size;
}
}   // namespace f4m_141c920e0

// @f4 0x141c92250
namespace f4m_141c92250 {
class Setting;

bool FUN_141c92250(const Setting*)
{
    return false;
}
}   // namespace f4m_141c92250

// @f4 0x141c92260
namespace f4m_141c92260 {
struct ResourceCache
{
    void* entries;
    uint32_t entryCount;
    uint32_t pendingRead;
    uint32_t pendingWrite;
    uint32_t pendingCount;
    const uint32_t* defaultKey;
    void* resourceOwner;
    void* pendingEntries;

    void Initialize(const uint32_t* key)
    {
        pendingRead = 0;
        pendingWrite = 0;
        pendingCount = 0;
        defaultKey = key;
        pendingEntries = 0;
    }
};

extern ResourceCache DAT_145edb4e8;
extern uint32_t DAT_145edb518;
extern const uint32_t DAT_14384d494;
void DAT_142bfe350();
int FUN_142936bcc(void (*cleanup)());

ResourceCache* FUN_141c92260()
{
    if (!(DAT_145edb518 & 1))
    {
        DAT_145edb518 |= 1;
        DAT_145edb4e8.Initialize(&DAT_14384d494);
        FUN_142936bcc(DAT_142bfe350);
    }
    return &DAT_145edb4e8;
}
}   // namespace f4m_141c92260

// @f4 0x141c922c0
namespace f4m_141c922c0 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_141c922c0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141c922c0

// @f4 0x141c92390
namespace f4m_141c92390 {
struct HashTable;

void FUN_141b10830(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool FUN_141c923f0(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        FUN_141b10830(hash, key, 0);
        return FUN_141c923f0(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool FUN_141c92390(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_141c92390

// @f4 0x141c923f0
namespace f4m_141c923f0 {
struct RmEntry_141c923f0 {
    uint64_t key;
    uint64_t val;
    RmEntry_141c923f0* next;
};

struct MatchFunctor_141c923f0 {
    uint64_t target;
};

struct RmTable_141c923f0 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    RmEntry_141c923f0* sentinel;

    // Conditionally removes a 64-bit keyed entry from the scatter table if its value matches the functor target.
    // src: PC_PDB_2019 0x141c923f0
    bool ConditionalRemoveAt(RmEntry_141c923f0* entries, uint32_t hash, const uint64_t& key, MatchFunctor_141c923f0& matchFn);
};

bool RmTable_141c923f0::ConditionalRemoveAt(RmEntry_141c923f0* entries, uint32_t hash, const uint64_t& key, MatchFunctor_141c923f0& matchFn) {
    bool removed = false;
    if (entries) {
        RmEntry_141c923f0* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            uint64_t k = key;
            RmEntry_141c923f0* prev = 0;
            do {
                if (cur->key == k) {
                    removed = (matchFn.target == cur->val);
                    if (removed) {
                        RmEntry_141c923f0* next = cur->next;
                        if (next == sentinel) {
                            if (prev) {
                                prev->next = sentinel;
                            }
                            cur->next = 0;
                        } else {
                            cur->next = 0;
                            memcpy_s(cur, sizeof(RmEntry_141c923f0), next, sizeof(RmEntry_141c923f0));
                            next->next = 0;
                        }
                        ++freeCount;
                    } else {
                        cur = sentinel;
                    }
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141c923f0

// @f4 0x141c924d0
namespace f4m_141c924d0 {
struct Table141c924d0;
struct Value141c924d0;

struct Map141c924d0 {
    uint8_t unk00[0x20];
    Table141c924d0* table;
};

void FUN_141b10830(uint32_t* hash, const char* key, uint32_t seed);
bool FUN_141c923f0(Map141c924d0* map, Table141c924d0* table, uint32_t hash, const char** key, Value141c924d0* value);

// Hashes the key and looks it up in the map's table.
bool FUN_141c924d0(Map141c924d0* map, const char** key, Value141c924d0* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    return FUN_141c923f0(map, map->table, hash, key, value);
}
}   // namespace f4m_141c924d0

// @f4 0x141c92530
namespace f4m_141c92530 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool FUN_141c92530(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::FUN_141c92530(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_141c92530

// @f4 0x141c925a0
namespace f4m_141c925a0 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_141c925a0(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_141c925a0

// @f4 0x141c92660
namespace f4m_141c92660 {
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

extern "C" ScatterTableEntry* FUN_141c92d00(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_141c92660(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_141c92660(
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
                ScatterTableEntry* freeEntry = FUN_141c92d00(this, entries);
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
}   // namespace f4m_141c92660

// @f4 0x141c927d0
namespace f4m_141c927d0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141c92e30(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_141c92660(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_141c927d0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141c92660(table, table->entries, keyHash, key, value, extra)) {
        FUN_141c92e30(table);
    }
}
}   // namespace f4m_141c927d0

// @f4 0x141c929c0
namespace f4m_141c929c0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Hash map bucket: key, value, then the chain link (null when the bucket is free).
struct MapEntry
{
    uint64_t key;
    uint64_t value;   // 0x08
    MapEntry* next;   // 0x10
};

// Hash map with its bucket block on the game heap.
struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;   // 0x04
    uint32_t freeCount;  // 0x08
    uint32_t lastFree;   // 0x0c
    MapEntry* sentinel;  // 0x10
    uint64_t unk18;
    MapEntry* entries;   // 0x20
};

void FUN_141c92dd0(MapEntry* entry, uint64_t* value);

// clear: destroys every used bucket, frees the block and resets the counts.
void FUN_141c929c0(HashMap* map)
{
    if (map->entries)
    {
        MapEntry* entry = map->entries;
        uint32_t remaining = map->capacity;
        while (remaining--)
        {
            if (entry->next)
            {
                FUN_141c92dd0(entry, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        GameHeapFree(map->entries);
        map->capacity = 0;
        map->freeCount = 0;
        map->entries = 0;
        map->lastFree = 0;
    }
    else
    {
        map->capacity = 0;
        map->freeCount = 0;
        map->lastFree = 0;
    }
}
}   // namespace f4m_141c929c0

// @f4 0x141c92ae0
namespace f4m_141c92ae0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);

// Heap object allocated from the MemoryManager; its destructor clears one pointer.
class HeapObject
{
public:
    ~HeapObject() { owner = 0; }

    void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    void* unk00;    // 00
    void* unk08;    // 08
    void* owner;    // 10
};

void* FUN_141c92ae0(HeapObject* object, unsigned int flags)
{
    object->~HeapObject();
    if (flags & 1)
        HeapObject::operator delete(object);
    return object;
}
}   // namespace f4m_141c92ae0

// @f4 0x141c92b30
namespace f4m_141c92b30 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141c92b30(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141c92b30

// @f4 0x141c92ba0
namespace f4m_141c92ba0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141c92ba0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141c92ba0

// @f4 0x141c92c00
namespace f4m_141c92c00 {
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

    TableEntry* FUN_141c92c00(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_141c92c00(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_141c92c00

// @f4 0x141c92c60
namespace f4m_141c92c60 {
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

bool FUN_141c92c60(HashTable *table, const void **key, uint64_t *out)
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
}   // namespace f4m_141c92c60

// @f4 0x141c92d00
namespace f4m_141c92d00 {
struct Bucket
{
    uintptr_t key;
    uintptr_t value;
    Bucket* next;
};

struct ScatterTable
{
    uint32_t mutationState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchIndex;

    Bucket* FUN_141c92d00(Bucket* buckets);
};

Bucket* ScatterTable::FUN_141c92d00(Bucket* buckets)
{
    Bucket* freeBucket = 0;
    const uint32_t available = freeCount;
    if (available)
    {
        const uint32_t mask = capacity - 1;
        size_t index = freeSearchIndex;
        do
        {
            const uint32_t nextIndex = static_cast<uint32_t>(index - 1) & mask;
            Bucket* candidate = buckets + nextIndex;
            index = nextIndex;
            freeSearchIndex = static_cast<uint32_t>(index);
            if (!candidate->next)
                freeBucket = candidate;
        } while (!freeBucket);
        freeCount = available - 1;
    }
    return freeBucket;
}
}   // namespace f4m_141c92d00

// @f4 0x141c92dd0
namespace f4m_141c92dd0 {
// Does nothing (an empty override or callback).
void FUN_141c92dd0()
{
}
}   // namespace f4m_141c92dd0

// @f4 0x141c92de0
namespace f4m_141c92de0 {
// Returns its argument unchanged.
void* FUN_141c92de0(void* object)
{
    return object;
}
}   // namespace f4m_141c92de0

// @f4 0x141c92df0
namespace f4m_141c92df0 {
void* FUN_141c92df0(void* value)
{
    return value;
}
}   // namespace f4m_141c92df0

// @f4 0x141c92e00
namespace f4m_141c92e00 {
// The scatter table's sentinel entry, filled with the DEADBEEF pattern.
extern unsigned char DAT_14384d494[];

// Returns the address of the static terminator entry used to mark empty
// slots of a scatter table.
// BSTScatterTableKernel<BSTScatterTableTraits<...>>::QTerminatorAddr  // src: PDB 1.10.155
unsigned char* FUN_141c92e00()
{
    return DAT_14384d494;
}
}   // namespace f4m_141c92e00

// @f4 0x141c92e10
namespace f4m_141c92e10 {
// lea rax, [rcx + 8]. // src: reasoned name

void* FUN_141c92e10(void* self)
{
    return (char*)self + 8;
}
}   // namespace f4m_141c92e10

// @f4 0x141c92e20
namespace f4m_141c92e20 {
// lea rax, [rcx + 8]. // src: reasoned name

void* FUN_141c92e20(void* self)
{
    return (char*)self + 8;
}
}   // namespace f4m_141c92e20

// @f4 0x141c92e30
namespace f4m_141c92e30 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
void FUN_141c93010(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_141c92e30(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			FUN_141b10830(&hash, entry->key, 0);
			FUN_141c93010(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141c92e30

// @f4 0x141c92f40
namespace f4m_141c92f40 {
struct UnkTable_141c92f40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_141c92f40
{
    uint64_t unk00;
    UnkTable_141c92f40 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_141c922c0(UnkTable_141c92f40* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_141c92f40(UnkOwner_141c92f40* owner, uint64_t* key)
{
    UnkTable_141c92f40* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_141c922c0(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_141c92f40

// @f4 0x141c92f90
namespace f4m_141c92f90 {
uintptr_t FUN_141c922c0(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_141c92f90(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_141c922c0(self, a, b, c, scratch);
}
}   // namespace f4m_141c92f90

// @f4 0x141c92fb0
namespace f4m_141c92fb0 {
struct HashMap_141c92fb0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_141c922c0(HashMap_141c92fb0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_141c92fb0(HashMap_141c92fb0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_141c922c0(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_141c92fb0
