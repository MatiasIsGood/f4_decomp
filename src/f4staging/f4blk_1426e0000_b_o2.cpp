// src/f4staging/f4blk_1426e0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <stddef.h>
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"

// @f4 0x1426eb000
namespace f4m_1426eb000 {
uintptr_t FUN_1426e69f0(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_1426eb000(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_1426e69f0(self, a, b, c, scratch);
}
}   // namespace f4m_1426eb000

// @f4 0x1426eb020
namespace f4m_1426eb020 {
// CRC-32 of a 64-bit key, written through the first argument.
void FUN_141b10830(uint32_t& crc, uint64_t key, uint32_t seed);

struct ScatterEntry1426eb020;

// Hash table keyed by a 64-bit value: capacity at +0x04, sentinel at +0x10, entries at +0x20.
struct ScatterTable1426eb020 {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    void* sentinel;
    void* unk18;
    ScatterEntry1426eb020* entries;

    // Removes the entry for the key, handing its value to the receiver first.
    bool FUN_1426e68d0(ScatterEntry1426eb020* table, uint32_t hash, const uint64_t& key, void* const* receiver);
};

// Stand-in: the table sits at +0x08.
struct Stand1426eb020 {
    void* unk00;
    ScatterTable1426eb020 table;

    bool FUN_1426eb020(const uint64_t& key, void* receiver);
};

bool Stand1426eb020::FUN_1426eb020(const uint64_t& key, void* receiver)
{
    ScatterTable1426eb020& map = table;
    uint32_t crc;
    FUN_141b10830(crc, key, 0);
    void* target = receiver;
    return map.FUN_1426e68d0(map.entries, crc, key, &target);
}
}   // namespace f4m_1426eb020

// @f4 0x1426eb080
namespace f4m_1426eb080 {
void FUN_1426e68d0(void* object, void* source, void* count, void* context, void*& value);

void FUN_1426eb080(void* object, void* source, void* count, void* context, void* value)
{
    void* copy = value;
    FUN_1426e68d0(object, source, count, context, copy);
}
}   // namespace f4m_1426eb080

// @f4 0x1426eb0b0
namespace f4m_1426eb0b0 {
// FUN_1426eb0b0: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1426eb0b0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_1426e68d0(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void FUN_1426eb0b0(void* const& a_key, void* a_value);
};

void Table_1426eb0b0::FUN_1426eb0b0(void* const& a_key, void* a_value)
{
	Table_1426eb0b0* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_1426e68d0(t->entries, hash, a_key, value);
}
}   // namespace f4m_1426eb0b0

// @f4 0x1426eb110
namespace f4m_1426eb110 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void FUN_141b138c0(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void FUN_1426eb110(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		FUN_141b138c0(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_1426eb110

// @f4 0x1426eb190
namespace f4m_1426eb190 {
struct HashMap_1426eb190
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_1426e69f0(HashMap_1426eb190* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_1426eb190(HashMap_1426eb190* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_1426e69f0(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_1426eb190

// @f4 0x1426eb1e0
namespace f4m_1426eb1e0 {
struct PoolBlock_1426eb1e0
{
    void* items[32];
    PoolBlock_1426eb1e0* next;
};

struct BlockPool_1426eb1e0
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_1426eb1e0** tailLink;
    PoolBlock_1426eb1e0* current;
    PoolBlock_1426eb1e0* freeList;
    void** cursor;
    PoolBlock_1426eb1e0* first;
    uint32_t count;
};

void* FUN_141b138a0(BlockPool_1426eb1e0* pool, size_t size);

void** FUN_1426eb1e0(BlockPool_1426eb1e0* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_1426eb1e0* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_1426eb1e0*)FUN_141b138a0(pool, sizeof(PoolBlock_1426eb1e0));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_1426eb1e0

// @f4 0x1426eb300
namespace f4m_1426eb300 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void FUN_1426eb300(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1426eb300(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 16);
}
}   // namespace f4m_1426eb300

// @f4 0x1426eb380
namespace f4m_1426eb380 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_1426ea640(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1426eb380(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_1426ea640(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1426eb380

// @f4 0x1426eb4d0
namespace f4m_1426eb4d0 {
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
bool FUN_1426eb4d0(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
}   // namespace f4m_1426eb4d0

// @f4 0x1426eb670
namespace f4m_1426eb670 {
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

extern HashEntry* FUN_1426ea6f0(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts an entry into a chained scatter table, moving the resident entry when it is not in its home bucket.
bool FUN_1426eb670(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1426ea6f0(table, entries);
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
}   // namespace f4m_1426eb670

// @f4 0x1426eb7c0
namespace f4m_1426eb7c0 {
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
bool FUN_1426eb7c0(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
}   // namespace f4m_1426eb7c0

// @f4 0x1426eb960
namespace f4m_1426eb960 {
struct ScriptObject;
struct ScriptReference
{
    ScriptObject* object;
};
struct FixedString
{
    const char* text;
};
struct Entry
{
    FixedString name;
    ScriptReference value;
    Entry* next;
};

void FUN_141b10830(uint32_t* hash, const void* key, uint32_t seed);

struct ScriptTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    bool FUN_1426e7c30(Entry* storage, uint32_t hash, const char* const& name,
                       const ScriptReference& value, bool* inserted);
    void FUN_1426eac30();
    void FUN_1426eb960(const char* const& name, const ScriptReference& value);
};

void ScriptTable::FUN_1426eb960(const char* const& name, const ScriptReference& value)
{
    uint32_t hashValue;
    FUN_141b10830(&hashValue, name, 0);
    const uint32_t hash = hashValue;
    bool inserted;
    while (!FUN_1426e7c30(entries, hash, name, value, &inserted))
        FUN_1426eac30();
}
}   // namespace f4m_1426eb960

// @f4 0x1426eb9f0
namespace f4m_1426eb9f0 {
struct HashMap_1426eb9f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1426e7db0(HashMap_1426eb9f0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1426ead00(HashMap_1426eb9f0* map);

void FUN_1426eb9f0(HashMap_1426eb9f0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1426e7db0(map, map->entries, keyHash, key, value, &result))
        FUN_1426ead00(map);
}
}   // namespace f4m_1426eb9f0

// @f4 0x1426eba80
namespace f4m_1426eba80 {
struct HashMap_1426eba80
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1426e7f30(HashMap_1426eba80* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1426eadd0(HashMap_1426eba80* map);

void FUN_1426eba80(HashMap_1426eba80* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1426e7f30(map, map->entries, keyHash, key, value, &result))
        FUN_1426eadd0(map);
}
}   // namespace f4m_1426eba80

// @f4 0x1426ebb10
namespace f4m_1426ebb10 {
struct HashMap_1426ebb10
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1426e80a0(HashMap_1426ebb10* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1426eaea0(HashMap_1426ebb10* map);

void FUN_1426ebb10(HashMap_1426ebb10* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1426e80a0(map, map->entries, keyHash, key, value, &result))
        FUN_1426eaea0(map);
}
}   // namespace f4m_1426ebb10

// @f4 0x1426ebbc0
namespace f4m_1426ebbc0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980[];
void __fastcall FUN_141b0f450(char*, uint32_t*);
void __fastcall FUN_141b0f2e0(void*, void*, bool);
void __fastcall FUN_1426ff320(void*);
void __fastcall FUN_141b41e60(void*);
bool __fastcall FUN_141b112d0(void*, uint32_t, uint32_t);
bool __fastcall FUN_141b11360(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void __fastcall FUN_141325100(void*, uint32_t, uint32_t);
}

struct RefObj {
    volatile long refCount;
};

struct SmartPtr {
    RefObj* ptr;
    __forceinline SmartPtr() : ptr(0) {}
    __forceinline ~SmartPtr() {
        RefObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                FUN_1426ff320(p);
                FUN_141b41e60(reinterpret_cast<char*>(p) + 0x8);
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(DAT_1438cc980, p, false);
            }
        }
    }
};

struct BSScrapArrayAllocator {
    void* scrapHeap;
    SmartPtr* data;
    uint32_t capacity;
    uint32_t pad;
};

struct SmartPtrArray : public BSScrapArrayAllocator {
    uint32_t size;

    __forceinline void ConstructItems(uint32_t start, uint32_t count) {
        SmartPtr* p = &data[start];
        if (count != 0) {
            size_t i = count;
            do {
                new (p) SmartPtr();
                ++p;
            } while (--i);
        }
    }

    __forceinline void Clear() {
        if (data) {
            SmartPtr* p = data;
            uint32_t count = size;
            if (count != 0) {
                size_t i = count;
                do {
                    p->~SmartPtr();
                    ++p;
                } while (--i);
            }
            size = 0;
        }
    }

    // src: // src: PC_PDB_2019 0x1426ebbc0
    bool SetSize(uint32_t newSize);
};

bool SmartPtrArray::SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = FUN_141b112d0(this, newSize, sizeof(SmartPtr));
        } else {
            ok = FUN_141b11360(this, newSize, size, 0, 0, sizeof(SmartPtr));
        }
        if (ok) {
            ConstructItems(size, newSize - size);
        }
    } else if (newSize < size) {
        FUN_141325100(this, newSize, size - newSize);
    } else {
        ConstructItems(size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_1426ebbc0

// @f4 0x1426ebd40
namespace f4m_1426ebd40 {
// 0x18-byte element with an out-of-line destructor body.
struct ScriptArrayEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;

    void FUN_1426fd350();
};

struct ScriptEntryArray : BSScrapArrayAllocator {
    uint32_t size;

    void FUN_1426ea1e0(uint32_t index, uint32_t count);
    void FUN_141325190(uint32_t index, uint32_t count);
    bool FUN_1426ebd40(uint32_t newSize);
};

// Resizes the array, constructing or destroying entries as needed.
bool ScriptEntryArray::FUN_1426ebd40(uint32_t newSize) {
    bool result = true;
    if (newSize == 0) {
        ScriptArrayEntry* items = static_cast<ScriptArrayEntry*>(data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items->FUN_1426fd350();
                ++items;
            }
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0)
            result = Allocate(newSize, sizeof(ScriptArrayEntry));
        else
            result = Reallocate(newSize, size, 0, 0, sizeof(ScriptArrayEntry));
        if (result)
            FUN_1426ea1e0(size, newSize - size);
    } else if (newSize < size) {
        FUN_141325190(newSize, size - newSize);
    } else {
        FUN_1426ea1e0(size, newSize - size);
    }
    if (result)
        size = newSize;
    return result;
}
}   // namespace f4m_1426ebd40

// @f4 0x1426ebe80
namespace f4m_1426ebe80 {
extern "C" {
    void FUN_1412dcc10(void* param_rcx, void* param_rdx);
}

void FUN_1426ebe80(void* param_rcx, void* param_rdx) {
    void* rbx = (uint8_t*)param_rcx + 8;
    void* rdi = param_rdx;

    FUN_1412dcc10(rbx, rdi);

    FUN_1412dcc10((uint8_t*)rbx + 8, (uint8_t*)rdi + 8);
}
}   // namespace f4m_1426ebe80

// @f4 0x1426ebee0
namespace f4m_1426ebee0 {
extern "C" {
    void FUN_1412dcc10(void* param_rcx, void* param_rdx);
}

void FUN_1426ebee0(void* param_rcx, void* param_rdx) {
    void* rbx = (uint8_t*)param_rcx + 8;
    void* rdi = param_rdx;

    FUN_1412dcc10(rbx, rdi);

    FUN_1412dcc10((uint8_t*)rbx + 8, (uint8_t*)rdi + 8);
}
}   // namespace f4m_1426ebee0

// @f4 0x1426ebfa0
namespace f4m_1426ebfa0 {
// FUN_1426ebfa0: destructor body of a script struct instance. When its variables were
// constructed, clears each of them (the count comes from the struct type) and drops the
// constructed flags; then releases the lock handle, the name and the type.

struct ScriptVariable
{
    unsigned char pad00[0x10];
};

class ScriptStructType
{
public:
    virtual ~ScriptStructType() throw();

    volatile long refCount;
};

uint32_t FUN_1426f4290(ScriptStructType* a_type) throw();
void FUN_1426f0960(ScriptVariable* a_variable) throw();

struct NameString
{
    ~NameString() throw();

    void* data;
};

void FUN_141b41e60(NameString* a_name) throw();

inline NameString::~NameString() throw()
{
    FUN_141b41e60(this);
}

struct TypeRef
{
    ~TypeRef() throw()
    {
        ScriptStructType* counted = type;
        if (counted && _InterlockedDecrement(&counted->refCount) == 0) {
            delete counted;
        }
    }

    ScriptStructType* type;
};

struct LockCount
{
    volatile long count;
};

struct TaggedLockRef
{
    ~TaggedLockRef() throw()
    {
        LockCount* lock = reinterpret_cast<LockCount*>(bits & ~static_cast<uint64_t>(1));
        if (lock) {
            _InterlockedDecrement(&lock->count);
        }
    }

    uint64_t bits;
};

struct ScriptStructInstance
{
    void FUN_1426ebfa0();

    uint32_t flags;
    uint32_t pad04;
    TypeRef type;
    NameString name;
    TaggedLockRef lock;
    unsigned char pad20[0x10];
    ScriptVariable variables[1];
};

void ScriptStructInstance::FUN_1426ebfa0()
{
    if (flags & 1) {
        uint32_t count = FUN_1426f4290(type.type);
        for (uint32_t i = 0; i < count; ++i) {
            FUN_1426f0960(&variables[i]);
        }
        flags &= ~3u;
    }
    lock.~TaggedLockRef();
    name.~NameString();
    type.~TypeRef();
}
}   // namespace f4m_1426ebfa0
