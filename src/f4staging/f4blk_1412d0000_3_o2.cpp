// src/f4staging/f4blk_1412d0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x1412d3040
namespace f4m_1412d3040 {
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
void FUN_1412d3c80(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_1412d3040(ScatterTable* table)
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
			FUN_1412d3c80(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_1412d3040

// @f4 0x1412d3150
namespace f4m_1412d3150 {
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
void FUN_1412d3dd0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_1412d3150(ScatterTable* table)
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
			FUN_1412d3dd0(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_1412d3150

// @f4 0x1412d3280
namespace f4m_1412d3280 {
class MemoryManager;

struct ReferencedResourceStorage1412d3280 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_1412d02f0(ReferencedResourceStorage1412d3280* resource);
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_1412d3280(ReferencedResourceStorage1412d3280* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        FUN_1412d02f0(resource);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_1412d3280

// @f4 0x1412d32f0
namespace f4m_1412d32f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412d32f0(char* arg0)
{
    if (arg0 != 0) {
        long value1 = _InterlockedDecrement(reinterpret_cast<long*>(arg0));
        if (value1 == 0) {
            char* value2 = *reinterpret_cast<char**>((arg0 + 0x10));
            if (value2 != 0) {
                long value3 = _InterlockedDecrement(reinterpret_cast<long*>((value2 + 0x8)));
                if (value3 == 0) {
                    char* value4 = *reinterpret_cast<char**>(value2);
                    (*reinterpret_cast<void (***)(char*, uint32_t)>(value2))[0](value2, 1);
                }
            }
            int value6 = DAT_1438cce00;
            if (value6 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(arg0, false);
        }
    }
}
}   // namespace f4m_1412d32f0

// @f4 0x1412d3350
namespace f4m_1412d3350 {
struct UnkMap_1412d3350
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_1412d3350
{
    uint64_t unk00;
    UnkMap_1412d3350 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_1412cce20(UnkMap_1412d3350* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_1412d3350(UnkOwner_1412d3350* a_this, const uint32_t* a_key)
{
    UnkMap_1412d3350* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_1412cce20(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_1412d3350

// @f4 0x1412d33a0
namespace f4m_1412d33a0 {
struct UnkTable_1412d33a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1412d33a0
{
    uint64_t unk00;
    UnkTable_1412d33a0 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_1412ccf40(UnkTable_1412d33a0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_1412d33a0(UnkOwner_1412d33a0* owner, uint64_t* key)
{
    UnkTable_1412d33a0* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_1412ccf40(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1412d33a0

// @f4 0x1412d33f0
namespace f4m_1412d33f0 {
struct UnkTable_1412d33f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1412d33f0
{
    uint64_t unk00;
    UnkTable_1412d33f0 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_1412cd030(UnkTable_1412d33f0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_1412d33f0(UnkOwner_1412d33f0* owner, uint64_t* key)
{
    UnkTable_1412d33f0* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_1412cd030(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1412d33f0

// @f4 0x1412d3440
namespace f4m_1412d3440 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_1412cce20(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_1412d3440(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_1412cce20(table, entries, count, key, &removed);
}
}   // namespace f4m_1412d3440

// @f4 0x1412d3460
namespace f4m_1412d3460 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_1412ccf40(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_1412d3460(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_1412ccf40(table, entries, count, key, &removed);
}
}   // namespace f4m_1412d3460

// @f4 0x1412d3480
namespace f4m_1412d3480 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_1412cd030(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_1412d3480(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_1412cd030(table, entries, count, key, &removed);
}
}   // namespace f4m_1412d3480

// @f4 0x1412d34a0
namespace f4m_1412d34a0 {
void FUN_1412d35c0(void*, void*);

void* FUN_1412d34a0(void* apArg1, void* apArg2)
{
    FUN_1412d35c0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace f4m_1412d34a0

// @f4 0x1412d34c0
namespace f4m_1412d34c0 {
// src: PC_PDB_2019 0x1412d34c0
// BSTScatterTableBase<...>::RemoveAtImpl - erase the entry an iterator points at:
// unlink it from its hash chain (or move the following entry down into its slot),
// release the entry's value, then step the iterator forward over the free slots.

struct Entry
{
    unsigned int key;   // 0x00
    unsigned int pad;   // 0x04
    void* value;        // 0x08  BSTSmartPointer<AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>
    Entry* next;        // 0x10  next entry in the hash chain, null when the slot is free
};

struct AnimationCallbacks
{
    virtual ~AnimationCallbacks();  // vtable slot 0, the deleting destructor

    long refCount;                  // 0x08  intrusive reference count
};

struct Iterator
{
    Entry* first;   // 0x00  entry the iterator points at
    Entry* second;  // 0x08  one past the end of the table
};

// A cursor over the slot array that knows whether the slot it sits on is free.
struct Cursor
{
    Entry* cur;
    Entry* end;

    bool AtFree() const { return cur < end && cur->next == 0; }
};

struct Table
{
    unsigned int unk00;     // 0x00
    unsigned int capacity;  // 0x04  slot count, a power of two
    unsigned int freeCount; // 0x08
    unsigned int unk0c;     // 0x0c
    Entry* chainEnd;        // 0x10  value a hash chain's last entry points at
    unsigned __int64 unk18; // 0x18
    Entry* table;           // 0x20  slot array

    Iterator RemoveAtImpl(const Iterator& where);
};

void FUN_1412d04f0(Entry* dst, const Entry* src);
void FUN_141b107a0(unsigned int& crc, unsigned int value, unsigned int init);

Iterator Table::RemoveAtImpl(const Iterator& where)
{
    Entry* entry = where.first;
    if (entry)
    {
        Entry* next = entry->next;
        if (next)
        {
            Entry* removed;
            if (next == chainEnd)
            {
                unsigned int crc;
                FUN_141b107a0(crc, entry->key, 0);
                Entry* slot = table + ((unsigned __int64)crc & (unsigned __int64)(capacity - 1));
                if (slot != entry)
                {
                    Entry* prev = slot;
                    while (prev->next != entry)
                        prev = prev->next;
                    prev->next = chainEnd;
                }
                removed = entry;
                entry += 1;
            }
            else
            {
                FUN_1412d04f0(entry, next);
                if (next < entry)
                    entry += 1;
                removed = next;
            }

            AnimationCallbacks* value = (AnimationCallbacks*)removed->value;
            removed->next = 0;
            if (value && _InterlockedDecrement(&value->refCount) == 0)
                delete value;
            freeCount += 1;
        }

        Cursor cursor;
        cursor.cur = entry;
        cursor.end = where.second;
        while (cursor.AtFree())
            cursor.cur += 1;
        entry = cursor.cur;
    }

    Iterator result;
    result.first = entry;
    result.second = where.second;
    return result;
}
}   // namespace f4m_1412d34c0

// @f4 0x1412d35c0
namespace f4m_1412d35c0 {
// One slot of a chained scatter table: key, value and the chain link.
// The link is null for a free slot and points at a sentinel for a chain tail.
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

// Position in the table: the current slot and the one-past-end limit.
struct Iterator {
    Entry* entry;
    Entry* end;
    Iterator(Entry* e, Entry* l) : entry(e), end(l) {}
};

extern "C" {
void FUN_141b10830(uint32_t& out, uint64_t key, uint32_t init);
void FUN_1412d0550(Entry* dst, const Entry* src);
void* FUN_1412d1420(void* object, unsigned int flags);
void FUN_141b41e60(Entry* object);
}

struct Table {
    uint32_t field0;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t fieldC;
    void* sentinel;
    uint64_t field18;
    Entry* entries;

    // src: reasoned name; remove the slot at aWhere and return the next occupied slot.
    Iterator FUN_1412d35c0(const Iterator& aWhere);
};

Iterator Table::FUN_1412d35c0(const Iterator& aWhere)
{
    Entry* entry = aWhere.entry;
    if (entry)
    {
        Entry* freed = entry->next;
        if (freed)
        {
            if (freed == this->sentinel)
            {
                uint32_t crc;
                FUN_141b10830(crc, (uint64_t)entry->key, 0);
                Entry* slot = &this->entries[crc & (this->capacity - 1)];
                if (slot != entry)
                {
                    Entry* node = slot;
                    while (node->next != entry)
                        node = node->next;
                    node->next = (Entry*)this->sentinel;
                }
                freed = entry;
                ++entry;
            }
            else
            {
                FUN_1412d0550(entry, freed);
                if (freed < entry)
                    ++entry;
            }

            void* value = freed->value;
            freed->next = 0;
            if (value)
            {
                if (_InterlockedDecrement((long*)value) == 0)
                    FUN_1412d1420(value, 1);
            }
            FUN_141b41e60(freed);
            ++this->freeCount;
        }

        while (true)
        {
            bool stop = entry >= aWhere.end || entry->next != 0;
            if (stop)
                break;
            ++entry;
        }
    }
    return Iterator(entry, aWhere.end);
}
}   // namespace f4m_1412d35c0

// @f4 0x1412d37e0
namespace f4m_1412d37e0 {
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
void FUN_1412d37e0(NodeQueue* queue, bool release)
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
}   // namespace f4m_1412d37e0

// @f4 0x1412d3860
namespace f4m_1412d3860 {
struct UnkMap_1412d3860
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_1412cce20(UnkMap_1412d3860* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_1412d3860(UnkMap_1412d3860* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_1412cce20(map, map->entries, hash, key, &found);
}
}   // namespace f4m_1412d3860

// @f4 0x1412d38b0
namespace f4m_1412d38b0 {
struct HashMap_1412d38b0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_1412ccf40(HashMap_1412d38b0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_1412d38b0(HashMap_1412d38b0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_1412ccf40(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_1412d38b0

// @f4 0x1412d3900
namespace f4m_1412d3900 {
struct HashMap_1412d3900
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_1412cd030(HashMap_1412d3900* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_1412d3900(HashMap_1412d3900* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_1412cd030(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_1412d3900

// @f4 0x1412d3950
namespace f4m_1412d3950 {
struct PoolBlock_1412d3950
{
    void* items[32];
    PoolBlock_1412d3950* next;
};

struct BlockPool_1412d3950
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_1412d3950** tailLink;
    PoolBlock_1412d3950* current;
    PoolBlock_1412d3950* freeList;
    void** cursor;
    PoolBlock_1412d3950* first;
    uint32_t count;
};

void* FUN_141b138a0(BlockPool_1412d3950* pool, size_t size);

void** FUN_1412d3950(BlockPool_1412d3950* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_1412d3950* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_1412d3950*)FUN_141b138a0(pool, sizeof(PoolBlock_1412d3950));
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
}   // namespace f4m_1412d3950

// @f4 0x1412d3a60
namespace f4m_1412d3a60 {
extern "C" void FUN_141b41ed0(void* self);
extern "C" void FUN_1412d1420(void* self, int flags);

struct FUN_1412d3a60_Struct
{
    uint64_t unk00;
    long* refCount;
};

extern "C" void FUN_1412d3a60(FUN_1412d3a60_Struct* self, FUN_1412d3a60_Struct* other)
{
    FUN_141b41ed0(self);

    long* newRef = other->refCount;
    long* oldRef = self->refCount;

    if (newRef != oldRef)
    {
        if (newRef != nullptr)
        {
            _InterlockedIncrement(newRef);
        }
        self->refCount = newRef;
        if (oldRef != nullptr)
        {
            if (_InterlockedDecrement(oldRef) == 0)
            {
                FUN_1412d1420(oldRef, 1);
            }
        }
    }
}
}   // namespace f4m_1412d3a60

// @f4 0x1412d3ab0
namespace f4m_1412d3ab0 {
struct RefCounted
{
    long refCount;
};

struct SourceSlot
{
    RefCounted* pointer;
};

struct TargetObject
{
    uint8_t unknown000[0x8];
    RefCounted* pointer;
};

void FUN_141b41ed0(TargetObject* object, uint32_t count, SourceSlot* source);
void FUN_1412d1420(RefCounted* object, int flags);

void FUN_1412d3ab0(TargetObject* object, uint32_t count, SourceSlot* source)
{
    FUN_141b41ed0(object, count, source);
    RefCounted* next = source->pointer;
    RefCounted* previous = object->pointer;
    if (next != previous)
    {
        if (next != NULL)
            _InterlockedIncrement(&next->refCount);
        object->pointer = next;
        if (previous != NULL)
        {
            if (_InterlockedDecrement(&previous->refCount) == 0)
                FUN_1412d1420(previous, 1);
        }
    }
}
}   // namespace f4m_1412d3ab0

// @f4 0x1412d3b30
namespace f4m_1412d3b30 {
struct ScatterEntry
{
    uint32_t key;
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

extern ScatterEntry* FUN_1412d2940(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1412d3b30(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_1412d2940(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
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
}   // namespace f4m_1412d3b30

// @f4 0x1412d3c80
namespace f4m_1412d3c80 {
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

extern ScatterEntry* FUN_1412d29a0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1412d3c80(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_1412d29a0(table, entries);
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
}   // namespace f4m_1412d3c80

// @f4 0x1412d3dd0
namespace f4m_1412d3dd0 {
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

extern ScatterEntry* FUN_1412d2a00(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1412d3dd0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_1412d2a00(table, entries);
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
}   // namespace f4m_1412d3dd0

// @f4 0x1412d3f20
namespace f4m_1412d3f20 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1412d3f20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1412ce960(HashMap_1412d3f20* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_1412d2f30(HashMap_1412d3f20* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_1412d3f20(HashMap_1412d3f20* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1412ce960(map, map->entries, hash, key, value, &existed))
    {
        FUN_1412d2f30(map);
    }
}
}   // namespace f4m_1412d3f20

// @f4 0x1412d3fb0
namespace f4m_1412d3fb0 {
// FUN_1412d3fb0: inserts a_value under a pointer key, growing the table until the insert
// succeeds.

struct HashCode
{
    unsigned int value;
};

void FUN_141b10830(HashCode* a_out, void* a_key, int a_unk);

struct PointerKeyMap
{
    unsigned char pad00[0x20];
    void* entries;
};

bool FUN_1412ceb20(PointerKeyMap* a_map, void* a_entries, unsigned int a_hash, void** a_key,
                   void* a_value, bool* a_inserted);
void FUN_1412d3040(PointerKeyMap* a_map);

void FUN_1412d3fb0(PointerKeyMap* a_map, void** a_key, void* a_value)
{
    HashCode hash;
    FUN_141b10830(&hash, *a_key, 0);
    unsigned int hashValue = hash.value;
    bool inserted;
    while (!FUN_1412ceb20(a_map, a_map->entries, hashValue, a_key, a_value, &inserted)) {
        FUN_1412d3040(a_map);
    }
}
}   // namespace f4m_1412d3fb0
