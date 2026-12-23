// src/f4staging/f4blk_142760000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x142769020
namespace f4m_142769020 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b10830(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_FUN_142769020
{
    unsigned __int64 key;
    void* value;
    void* value2;
    Entry_FUN_142769020* next;
};

struct Table_FUN_142769020
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_142769020* entries;
};

void FUN_14276b260(Table_FUN_142769020* table, Entry_FUN_142769020* entries, unsigned int hash, Entry_FUN_142769020* source);

void FUN_142769020(Table_FUN_142769020* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_142769020* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_142769020* entries = (Entry_FUN_142769020*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_142769020), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_142769020* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b10830(&hash, e->key, 0);
                FUN_14276b260(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_142769020

// @f4 0x142769130
namespace f4m_142769130 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b10830(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_FUN_142769130
{
    unsigned __int64 key;
    void* value;
    void* value2;
    Entry_FUN_142769130* next;
};

struct Table_FUN_142769130
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_142769130* entries;
};

void FUN_14276b400(Table_FUN_142769130* table, Entry_FUN_142769130* entries, unsigned int hash, Entry_FUN_142769130* source);

void FUN_142769130(Table_FUN_142769130* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_142769130* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_142769130* entries = (Entry_FUN_142769130*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_142769130), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_142769130* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b10830(&hash, e->key, 0);
                FUN_14276b400(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_142769130

// @f4 0x142769240
namespace f4m_142769240 {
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
void FUN_14276b5a0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_142769240(ScatterTable* table)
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
			FUN_14276b5a0(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_142769240

// @f4 0x142769350
namespace f4m_142769350 {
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
void FUN_14276b6f0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_142769350(ScatterTable* table)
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
			FUN_14276b6f0(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_142769350

// @f4 0x142769460
namespace f4m_142769460 {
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
void FUN_14276b840(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_142769460(ScatterTable* table)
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
			FUN_14276b840(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_142769460

// @f4 0x142769570
namespace f4m_142769570 {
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
void FUN_14276b990(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_142769570(ScatterTable* table)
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
			FUN_14276b990(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_142769570

// @f4 0x142769680
namespace f4m_142769680 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Clear the contents, calling `destroy` for each item.
void FUN_142753550(void* contents, void (*destroy)(void* item), bool release);
// The per-item destroy callback.
void DAT_142767c00(void* item);

// A BSIntrusiveRefCounted container.
struct Shared142769680 {
    long refCount;      // 00
    char pad04[0xc];
    char contents[8];   // 10
};

// Drop a reference to `shared`; the last one clears and frees it.
void FUN_142769680(Shared142769680* shared)
{
    if (shared != NULL && _InterlockedDecrement(&shared->refCount) == 0)
    {
        FUN_142753550(shared->contents, DAT_142767c00, true);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, shared, false);
    }
}
}   // namespace f4m_142769680

// @f4 0x1427696e0
namespace f4m_1427696e0 {
class MemoryManager;

struct ReferencedResourceStorag1427696e0 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_14275cb80(ReferencedResourceStorag1427696e0* resource);
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_1427696e0(ReferencedResourceStorag1427696e0* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        FUN_14275cb80(resource);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_1427696e0

// @f4 0x142769730
namespace f4m_142769730 {
// Drops one reference to a shared block; the last reference clears the block's contents (destroying each entry with
// FUN_1413033a0) and frees it to the heap.

struct MemoryManager
{
	void FUN_141b0f450(int32_t* a_state);
	void FUN_141b0f2e0(void* a_memory, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1413033a0(void* a_entry);

struct EntryTable
{
	void FUN_1412f9a60(void (*a_destroy)(void*), bool a_freeMemory);

	uint64_t unk00;  // 00
};

struct SharedBlock
{
	long refCount;     // 00
	uint32_t unk04;    // 04
	uint64_t unk08;    // 08
	EntryTable table;  // 10
};

void FUN_142769730(SharedBlock* a_block)
{
	if (a_block && _InterlockedDecrement(&a_block->refCount) == 0) {
		a_block->table.FUN_1412f9a60(FUN_1413033a0, true);
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
		DAT_1438cc980.FUN_141b0f2e0(a_block, false);
	}
}
}   // namespace f4m_142769730

// @f4 0x142769790
namespace f4m_142769790 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

struct ScriptObject
{
    uint32_t FUN_1426ed210();
    void FUN_1426ebfa0();
};

// 16-byte array entry holding a counted reference to a script object.
struct ObjectEntry
{
    ScriptObject* object;
    uint64_t unk08;

    void Release()
    {
        ScriptObject* current = object;
        if (current && current->FUN_1426ed210() == 0)
        {
            current->FUN_1426ebfa0();
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(current, false);
        }
    }
};

struct ObjectEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void FUN_142763f50(uint32_t index, uint32_t count);
    void FUN_142769790(uint32_t index, uint32_t count);
};

// Removes count entries starting at index; removing every entry releases them all in place.
void ObjectEntryArray::FUN_142769790(uint32_t index, uint32_t count)
{
    if (count == size)
    {
        ObjectEntry* entries = static_cast<ObjectEntry*>(data);
        if (entries)
        {
            uint32_t entryCount = size;
            for (uint32_t i = 0; i < entryCount; ++i)
            {
                entries->Release();
                ++entries;
            }
            size = 0;
        }
    }
    else
    {
        FUN_142763f50(index, count);
        MoveItems(data, index, index + count, size - index - count, sizeof(ObjectEntry));
        size -= count;
    }
}
}   // namespace f4m_142769790

// @f4 0x142769870
namespace f4m_142769870 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();
void FUN_142764080();

void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

struct SharedData_FUN_142703a20 {
    volatile long refCount;

    ~SharedData_FUN_142703a20() throw();

    static void operator delete(void* memory) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }
};

class RefObject_142769870 {
public:
    virtual ~RefObject_142769870() throw();

    volatile long refCount;
};

struct Entry_142769870 {
    SharedData_FUN_142703a20* data;
    RefObject_142769870* object;

};

class EntryArray_142769870
{
public:
    Entry_142769870* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    BSTArrayBase base;          // 0x10

    void FUN_142769870(uint32_t index, uint32_t count);
};

void EntryArray_142769870::FUN_142769870(uint32_t index, uint32_t count)
{
    if (count == base.size)
    {
        if (data)
        {
            Entry_142769870* it = data;
            if (base.size)
            {
                uint64_t i = base.size;
                do
                {
                    RefObject_142769870* o = it->object;
                    if (o && _InterlockedDecrement(&o->refCount) == 0)
                        delete o;
                    SharedData_FUN_142703a20* d = it->data;
                    if (d && _InterlockedDecrement(&d->refCount) == 0)
                        delete d;
                    ++it;
                    --i;
                } while (i != 0);
            }
            base.size = 0;
        }
        return;
    }
    FUN_142764080();
    base.MoveItems(data, index, index + count, base.size - index - count, 16);
    base.size -= count;
}
}   // namespace f4m_142769870

// @f4 0x142769970
namespace f4m_142769970 {
struct UnkMap_142769970
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_142769970
{
    uint64_t unk00;
    UnkMap_142769970 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_14274f120(UnkMap_142769970* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_142769970(UnkOwner_142769970* a_this, const uint32_t* a_key)
{
    UnkMap_142769970* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_14274f120(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_142769970

// @f4 0x1427699c0
namespace f4m_1427699c0 {
struct UnkTable_1427699c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1427699c0
{
    uint64_t unk00;
    UnkTable_1427699c0 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_14274f210(UnkTable_1427699c0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_1427699c0(UnkOwner_1427699c0* owner, uint64_t* key)
{
    UnkTable_1427699c0* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_14274f210(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1427699c0

// @f4 0x142769a10
namespace f4m_142769a10 {
struct UnkTable_142769a10
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_142769a10
{
    uint64_t unk00;
    UnkTable_142769a10 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_14274f310(UnkTable_142769a10* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_142769a10(UnkOwner_142769a10* owner, uint64_t* key)
{
    UnkTable_142769a10* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_14274f310(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_142769a10

// @f4 0x142769a60
namespace f4m_142769a60 {
uintptr_t FUN_14274f120(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_142769a60(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_14274f120(self, a, b, c, scratch);
}
}   // namespace f4m_142769a60

// @f4 0x142769a80
namespace f4m_142769a80 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_14274f210(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_142769a80(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_14274f210(table, entries, count, key, &removed);
}
}   // namespace f4m_142769a80

// @f4 0x142769aa0
namespace f4m_142769aa0 {
uintptr_t FUN_14274f310(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_142769aa0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_14274f310(self, a, b, c, scratch);
}
}   // namespace f4m_142769aa0

// @f4 0x142769ac0
namespace f4m_142769ac0 {
// BSTArrayIterator<BSScript::Internal::SuspendedStack>  // src: PDB 1.10.155
struct SuspendedStackIterator { void* pCurrent; };

// BSTArray<BSScript::Internal::SuspendedStack,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct SuspendedStackArray
{
    void* pBuffer;
    unsigned int allocSize;
    unsigned int pad;
    BSTArrayBase base;
};

struct ElementIndex
{
    __int64 value;
    ElementIndex(const SuspendedStackIterator& where, const SuspendedStackArray* array)
        : value(((char*)where.pCurrent - (char*)array->pBuffer) >> 4) {}
};

// BSTArray<BSScript::Internal::SuspendedStack,BSTArrayHeapAllocator>::Remove  // src: PDB 1.10.155
void FUN_142769870(SuspendedStackArray* array, unsigned int index, unsigned int count);

// Removes the element at the iterator's position and returns the iterator for that index.  // src: PDB 1.10.155
SuspendedStackIterator* FUN_142769ac0(
    SuspendedStackArray* array,
    SuspendedStackIterator* result,
    const SuspendedStackIterator& where)
{
    ElementIndex idx(where, array);
    FUN_142769870(array, (unsigned int)idx.value, 1u);
    if (array->base.size == 0)
        result->pCurrent = nullptr;
    else
        result->pCurrent = (char*)array->pBuffer + 16 * (uint64_t)(uint32_t)idx.value;
    return result;
}
}   // namespace f4m_142769ac0

// @f4 0x142769b30
namespace f4m_142769b30 {
void FUN_142769d20(void*, void*);

void* FUN_142769b30(void* apArg1, void* apArg2)
{
    FUN_142769d20(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace f4m_142769b30

// @f4 0x142769b50
namespace f4m_142769b50 {
// FUN_142769b50: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_142769b50
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_14274ed90(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_142769b50
{
	void*           vtbl;   // 00
	Table_142769b50 table;  // 08

	void FUN_142769b50(const uint32_t& a_key, void* a_value);
};
void Owner_142769b50::FUN_142769b50(const uint32_t& a_key, void* a_value)
{
	Table_142769b50* t = &table;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_14274ed90(t->entries, hash, a_key, value);
}
}   // namespace f4m_142769b50

// @f4 0x142769bb0
namespace f4m_142769bb0 {
void FUN_142769e80(void*, void*);

void* FUN_142769bb0(void* apArg1, void* apArg2)
{
    FUN_142769e80(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace f4m_142769bb0

// @f4 0x142769bd0
namespace f4m_142769bd0 {
// FUN_142769bd0: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_142769bd0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_14274eef0(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_142769bd0
{
	void*           vtbl;   // 00
	Table_142769bd0 table;  // 08

	void FUN_142769bd0(void* const& a_key, void* a_value);
};
void Owner_142769bd0::FUN_142769bd0(void* const& a_key, void* a_value)
{
	Table_142769bd0* t = &table;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_14274eef0(t->entries, hash, a_key, value);
}
}   // namespace f4m_142769bd0

// @f4 0x142769c30
namespace f4m_142769c30 {
// FUN_142769c30: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_142769c30
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_14274f010(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_142769c30
{
	void*           vtbl;   // 00
	Table_142769c30 table;  // 08

	void FUN_142769c30(void* const& a_key, void* a_value);
};
void Owner_142769c30::FUN_142769c30(void* const& a_key, void* a_value)
{
	Table_142769c30* t = &table;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_14274f010(t->entries, hash, a_key, value);
}
}   // namespace f4m_142769c30

// @f4 0x142769c90
namespace f4m_142769c90 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_14274ed90(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_142769c90(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_14274ed90(a, b, c, d, &value);
}
}   // namespace f4m_142769c90

// @f4 0x142769cc0
namespace f4m_142769cc0 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_14274eef0(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_142769cc0(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_14274eef0(a, b, c, d, &value);
}
}   // namespace f4m_142769cc0

// @f4 0x142769cf0
namespace f4m_142769cf0 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_14274f010(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_142769cf0(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_14274f010(a, b, c, d, &value);
}
}   // namespace f4m_142769cf0

// @f4 0x142769d20
namespace f4m_142769d20 {
// BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSScript::Stack>, ...> // src: PDB 1.10.155
struct StackEntry
{
    unsigned int Key;      // +0
    void* Value;           // +8
    StackEntry* pNext;     // +0x10
};

// BSTScatterTableBase for stacks // src: PDB 1.10.155
struct StackTable
{
    unsigned char gap0;
    unsigned int uiSize;               // +4
    unsigned int uiFree;               // +8
    unsigned int uiLastFree;           // +0xC
    StackEntry* pTerminator;           // +0x10
    unsigned char gap18;
    StackEntry* pTable;                // +0x20
};

// Iterator of the same table // src: PDB 1.10.155
struct StackIterator
{
    StackEntry* pCurr;
    StackEntry* pEnd;
};

static bool IsEmpty(const StackEntry* entry, const StackEntry* end)
{
    return entry < end && entry->pNext == nullptr;
}

extern "C" void FUN_141b107a0(unsigned int* aiCRC, unsigned int key, int seed);
extern "C" void FUN_14275d2c0(void* destination, const void* source);
extern "C" void FUN_14275fa30(StackEntry* entry, int flags);

// BSTScatterTableBase<...>::RemoveAtImpl // src: PDB 1.10.155
StackIterator* FUN_142769d20(StackTable* table, StackIterator* result, const StackIterator* where)
{
    StackEntry* pCurr = where->pCurr;
    if (pCurr != nullptr)
    {
        StackEntry* pNext = pCurr->pNext;
        if (pNext != nullptr)
        {
            if (pNext == table->pTerminator)
            {
                unsigned int aiCRC;
                FUN_141b107a0(&aiCRC, pCurr->Key, 0);
                StackEntry* bucket = &table->pTable[aiCRC & (table->uiSize - 1)];
                if (bucket != pCurr)
                {
                    StackEntry* predecessor = bucket;
                    StackEntry** link = &bucket->pNext;
                    if (predecessor->pNext != pCurr)
                    {
                        do
                        {
                            predecessor = *link;
                            link = &predecessor->pNext;
                        } while (predecessor->pNext != pCurr);
                    }
                    predecessor->pNext = table->pTerminator;
                }
                pNext = pCurr;
                ++pCurr;
            }
            else
            {
                pCurr->Key = pNext->Key;
                FUN_14275d2c0(&pCurr->Value, &pNext->Value);
                pCurr->pNext = pNext->pNext;
                if (pNext < pCurr)
                    ++pCurr;
            }
            FUN_14275fa30(pNext, 0);
            ++table->uiFree;
        }
        while (IsEmpty(pCurr, where->pEnd))
            ++pCurr;
    }
    StackEntry* pEnd = where->pEnd;
    result->pCurr = pCurr;
    result->pEnd = pEnd;
    return result;
}
}   // namespace f4m_142769d20

// @f4 0x142769e20
namespace f4m_142769e20 {
// FUN_142769e20: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_142769e20
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_14274ed90(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void FUN_142769e20(const uint32_t& a_key, void* a_value);
};

void Table_142769e20::FUN_142769e20(const uint32_t& a_key, void* a_value)
{
	Table_142769e20* t = this;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_14274ed90(t->entries, hash, a_key, value);
}
}   // namespace f4m_142769e20

// @f4 0x142769e80
namespace f4m_142769e80 {
extern "C" {
    void __fastcall FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
    void __fastcall FUN_14275cef0(void* dst, const void* src);
    void __fastcall FUN_142761180(void* str, uint32_t flag);
}

struct Val_142769e80 {
    uint32_t tag;
    uint32_t pad04;
    void* ptr;
    __forceinline ~Val_142769e80() {
        if (tag == 1) {
            FUN_142761180(&ptr, 0);
        }
    }
};

struct Entry_142769e80 {
    uint64_t key;
    Val_142769e80 val;
    Entry_142769e80* next;
    __forceinline ~Entry_142769e80() {}
};

struct Iter_142769e80 {
    Entry_142769e80* cur;
    Entry_142769e80* end;
    __forceinline Iter_142769e80(Entry_142769e80* c, Entry_142769e80* e) : cur(c), end(e) {}
};

struct Table_142769e80 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry_142769e80* sentinel;
    uint64_t pad18;
    Entry_142769e80* entries;

    // Removes the scatter-table entry at the given iterator, destroys its tagged value, and returns the next valid iterator.
    // src: PC_PDB_2019 0x142769e80
    Iter_142769e80 RemoveAtImpl(const Iter_142769e80& it);
};

Iter_142769e80 Table_142769e80::RemoveAtImpl(const Iter_142769e80& it) {
    Entry_142769e80* cur = it.cur;
    if (cur) {
        Entry_142769e80* next = cur->next;
        if (next) {
            Entry_142769e80* toFree;
            if (next == sentinel) {
                uint32_t h;
                FUN_141b10830(&h, cur->key, 0);
                Entry_142769e80* bucket = &entries[h & (capacity - 1)];
                if (bucket != cur) {
                    while (bucket->next != cur) {
                        bucket = bucket->next;
                    }
                    bucket->next = sentinel;
                }
                toFree = cur;
                ++cur;
            } else {
                cur->key = next->key;
                FUN_14275cef0(&cur->val, &next->val);
                cur->next = next->next;
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            toFree->next = 0;
            toFree->~Entry_142769e80();
            ++freeCount;
        }
        Entry_142769e80* end = it.end;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    return Iter_142769e80(cur, it.end);
}
}   // namespace f4m_142769e80

// @f4 0x142769f90
namespace f4m_142769f90 {
struct InternedName;
struct ResourceValue;
struct NameEntry;

struct RemovedValue
{
    ResourceValue* destination;
};

struct NameMap
{
    uint32_t settings;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    NameEntry* chainEnd;
    void* allocator;
    NameEntry* entries;

    bool FUN_14274eef0(NameEntry* entries, uint32_t hash, const InternedName* const& key, RemovedValue& output);
    bool FUN_142769f90(const InternedName* const& key, ResourceValue* value);
};

void FUN_141b10830(uint32_t* hash, const InternedName* key, uint32_t seed);

bool NameMap::FUN_142769f90(const InternedName* const& key, ResourceValue* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    RemovedValue output = { value };
    return FUN_14274eef0(entries, hash, key, output);
}
}   // namespace f4m_142769f90

// @f4 0x142769ff0
namespace f4m_142769ff0 {
struct Value
{
    uint64_t data;
};

struct HashEntry
{
    uint64_t key;
    Value value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

struct HashIterator
{
    HashEntry* current;
    HashEntry* end;
};

extern void FUN_14275bba0(HashEntry* entry);
extern void FUN_14275d0e0(Value* destination, Value* source);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

static inline bool IsEmpty(const HashEntry* current, const HashEntry* end)
{
    return current < end && current->next == 0;
}

// Removes the entry an iterator refers to and returns an iterator at the next occupied entry.
HashIterator* FUN_142769ff0(HashTable* table, HashIterator* result, HashIterator* position)
{
    HashEntry* entry = position->current;
    if (entry) {
        HashEntry* next = entry->next;
        if (next) {
            HashEntry* removed;
            if (next == table->chainEnd) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                HashEntry* bucket = &table->entries[size_t(hash) & (table->capacity - 1)];
                if (bucket != entry) {
                    HashEntry* previous = bucket;
                    while (previous->next != entry)
                        previous = previous->next;
                    previous->next = table->chainEnd;
                }
                removed = entry;
                ++entry;
            } else {
                entry->key = next->key;
                FUN_14275d0e0(&entry->value, &next->value);
                entry->next = next->next;
                if (next < entry)
                    ++entry;
                removed = next;
            }
            FUN_14275bba0(removed);
            ++table->freeCount;
        }
        while (IsEmpty(entry, position->end))
            ++entry;
    }
    HashEntry* last = position->end;
    result->current = entry;
    result->end = last;
    return result;
}
}   // namespace f4m_142769ff0
