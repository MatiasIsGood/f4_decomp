// src/f4staging/f4blk_141ad0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include <new>

// @f4 0x141ad9020
namespace f4m_141ad9020 {
extern MemoryManager DAT_1438cc980;  // the memory manager
extern int DAT_1438cce00;            // its initialisation state (2 once set up)
void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

// The memory manager, set up on first use.
inline MemoryManager& GetMemoryManager_141ad9020()
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return DAT_1438cc980;
}

// A reference-counted object (count at +8) that deletes itself through its second virtual.
class RefObject_141ad9020
{
public:
	virtual ~RefObject_141ad9020();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;  // 08
};

// A counted pointer that releases its object when destroyed.
struct RefPointer_141ad9020
{
	RefObject_141ad9020* m_object;

	~RefPointer_141ad9020()
	{
		if (m_object)
			m_object->DecRefCount();
	}
};

// One entry of the hash map: key, counted value, next entry in its chain (null when the slot is free).
struct HashMapEntry_141ad9020
{
	void* m_key;                        // 00
	RefPointer_141ad9020 m_value;       // 08
	HashMapEntry_141ad9020* m_next;     // 10
};

// A hash map of counted values whose entries come from the memory manager.
struct HashMap_141ad9020
{
	uint32_t m_unk00;                   // 00
	uint32_t m_capacity;                // 04
	uint32_t m_free;                    // 08
	uint32_t m_good;                    // 0C
	const void* m_sentinel;             // 10
	void* m_allocator;                  // 18
	HashMapEntry_141ad9020* m_entries;  // 20

	void FUN_141ad9020(void (*a_visit)(HashMapEntry_141ad9020*, RefPointer_141ad9020*), bool a_freeEntries);
};

// Empties the map: every used entry is handed to a_visit, unlinked and its value released; with a_freeEntries the
// entry array goes back to the memory manager and the capacity becomes zero. The free and good counts are reset.
void HashMap_141ad9020::FUN_141ad9020(void (*a_visit)(HashMapEntry_141ad9020*, RefPointer_141ad9020*), bool a_freeEntries)
{
	if (m_entries)
	{
		HashMapEntry_141ad9020* entry = m_entries;
		for (uint32_t count = m_capacity; count; ++entry)
		{
			--count;
			if (entry->m_next)
			{
				a_visit(entry, &entry->m_value);
				RefObject_141ad9020* object = entry->m_value.m_object;
				entry->m_next = 0;
				if (object)
					object->DecRefCount();
			}
		}
		if (a_freeEntries)
		{
			HashMapEntry_141ad9020* entries = m_entries;
			GetMemoryManager_141ad9020().Deallocate(entries, false);
			m_capacity = 0;
			m_entries = 0;
		}
	}
	else
		m_capacity = 0;
	m_free = m_capacity;
	m_good = m_capacity;
}
}   // namespace f4m_141ad9020

// @f4 0x141ad90f0
namespace f4m_141ad90f0 {
extern char FUN_141ae5850;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141ad94f0(void* object, void* table, bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);

struct SharedBlock {
    long refCount;
    long field_04;
    void* field_08;
    char payload;
};

struct Entry {
    void* field_00;
    SharedBlock* shared;
    void* active;
};

typedef void (*EntryCallback)(Entry* entry, SharedBlock** shared);

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

static inline void HeapFree(void* memory) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Runs a callback over every live entry, releases its shared block, and optionally frees the storage.
void FUN_141ad90f0(EntryTable* table, EntryCallback callback, bool freeStorage) {
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->active) {
                    callback(entry, &entry->shared);
                    SharedBlock* shared = entry->shared;
                    entry->active = 0;
                    if (shared) {
                        if (_InterlockedDecrement(&shared->refCount) == 0) {
                            FUN_141ad94f0(&shared->payload, &FUN_141ae5850, true);
                            HeapFree(shared);
                        }
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            HeapFree(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_141ad90f0

// @f4 0x141ad9210
namespace f4m_141ad9210 {
struct MemoryManager;
struct TableValue;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int32_t*);
void FUN_141b0f2e0(MemoryManager*, void*, bool);

struct TableEntry {
    uint64_t key;
    TableValue* value;
    TableEntry* next;
};

typedef void (*EntryVisitor)(const uint64_t& key, TableValue*& value);

struct EntryTable {
    uint32_t hashSeed;
    uint32_t capacity;
    uint32_t freeSlots;
    uint32_t freeHint;
    TableEntry* chainEnd;
    void* allocator;
    TableEntry* entries;
};

static inline void ReleaseStorage(TableEntry* entries)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, entries, false);
}

void FUN_141ad9210(EntryTable* table, EntryVisitor visit, bool releaseStorage)
{
    TableEntry* entry = table->entries;
    if (entry) {
        for (uint32_t remaining = table->capacity; remaining; ++entry) {
            --remaining;
            if (entry->next) {
                visit(entry->key, entry->value);
                entry->next = 0;
            }
        }
        if (releaseStorage) {
            ReleaseStorage(table->entries);
            table->capacity = 0;
            table->entries = 0;
        }
    } else {
        table->capacity = 0;
    }
    table->freeHint = table->freeSlots = table->capacity;
}
}   // namespace f4m_141ad9210

// @f4 0x141ad92d0
namespace f4m_141ad92d0 {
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

void FUN_141ad92d0(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_141ad92d0

// @f4 0x141ad9390
namespace f4m_141ad9390 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_141ad9390(uint8_t* self, void (*fn)(void*, void*), bool freeTable) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 24) != nullptr) {
                fn(table, table + 8);
                *reinterpret_cast<void**>(table + 24) = nullptr;
            }
            table += 32;
        }
        if (freeTable) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace f4m_141ad9390

// @f4 0x141ad9450
namespace f4m_141ad9450 {
struct SlotEntry {
    void* field_0;
    char field_8[8];
    void* payload;
};

struct SlotTable {
    char field_0[4];
    uint32_t count;
    uint32_t field_8;
    uint32_t field_c;
    char field_10[200];
    SlotEntry* entries;
};

typedef void (*SlotCallback)(SlotEntry* entry, void* data);

extern void FUN_141b41e60(SlotEntry* entry);

void FUN_141ad9450(SlotTable* table, SlotCallback callback, bool release)
{
    SlotEntry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                remaining--;
                if (entry->payload != 0) {
                    callback(entry, entry->field_8);
                    entry->payload = 0;
                    FUN_141b41e60(entry);
                }
                entry++;
            } while (remaining != 0);
        }
        if (release) {
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_8 = table->count;
    table->field_c = table->count;
}
}   // namespace f4m_141ad9450

// @f4 0x141ad94f0
namespace f4m_141ad94f0 {
// Empties a scatter table, handing every live entry to a functor and releasing
// its value, then optionally returning the entry storage to the memory manager.
// BSTScatterTableBase<BSTScatterTableTraits<BSISoundCategoryUtils::FadeType,
// BSTSmartPointer<CategoryFadeDesc,BSTSmartPointerIntrusiveRefCount>,...>,8>::KillTable  // src: PDB 1.10.155

extern unsigned char DAT_1438cc980[];   // MemoryManager::Instance::`2'::cbuffer  // src: PDB 1.10.155
extern unsigned DAT_1438cce00;          // MemoryManager::Instance::`2'::uiinitFence  // src: PDB 1.10.155

void FUN_141b0f2e0(unsigned char* pool, void* pPtr, bool abFree);   // MemoryManager::Deallocate  // src: PDB 1.10.155
void FUN_141b0f450(unsigned char* pool, unsigned* pInitFence);      // MemoryManager::UpdateInitState  // src: PDB 1.10.155

namespace BSISoundCategoryUtils {
enum FadeType {
};
}

// Fading description stored as the table value.
struct CategoryFadeDesc {
    long uiRefCount;                    // +0x00  // src: PDB 1.10.155
};

// Intrusive-reference-counted owning pointer.
template <class T>
struct BSTSmartPointer {
    T* pPtr;                            // +0x00
};

template <class TKey, class TValue>
struct BSTScatterTableEntry {
    TKey Key;                           // +0x00
    TValue Value;                       // +0x08
    BSTScatterTableEntry<TKey, TValue>* pNext;  // +0x10
};

typedef BSTScatterTableEntry<BSISoundCategoryUtils::FadeType, BSTSmartPointer<CategoryFadeDesc> > FadeEntry;

struct FadeTable {
    unsigned int uiUnused00;            // +0x00
    unsigned int uiSize;                // +0x04
    unsigned int uiFree;                // +0x08
    unsigned int uiLastFree;            // +0x0C
    unsigned char aucUnused10[0x10];    // +0x10
    FadeEntry* pTable;                  // +0x20
};

typedef void (__fastcall *FadeFunctor)(const BSISoundCategoryUtils::FadeType* pKey,
                                       const BSTSmartPointer<CategoryFadeDesc>* pValue);

void FUN_141ad94f0(FadeTable* table, FadeFunctor functor, bool abFreeMemory)
{
    FadeEntry* pEntry = table->pTable;
    if (pEntry != nullptr)
    {
        unsigned int i = table->uiSize;
        for (; i != 0; ++pEntry)
        {
            --i;
            if (pEntry->pNext != nullptr)
            {
                functor(&pEntry->Key, &pEntry->Value);
                CategoryFadeDesc* pPtr = pEntry->Value.pPtr;
                pEntry->pNext = nullptr;
                if (pPtr != nullptr && _InterlockedDecrement(&pPtr->uiRefCount) == 0)
                {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(DAT_1438cc980, pPtr, false);
                }
            }
        }
        if (abFreeMemory)
        {
            FadeEntry* pTable = table->pTable;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, pTable, false);
            table->uiSize = 0;
            table->pTable = nullptr;
        }
    }
    else
    {
        table->uiSize = 0;
    }
    unsigned int uiSize = table->uiSize;
    table->uiFree = uiSize;
    table->uiLastFree = uiSize;
}
}   // namespace f4m_141ad94f0

// @f4 0x141ad9600
namespace f4m_141ad9600 {
// One chained hash-table slot.
struct Entry_141ad9600
{
    void* key;              // 00
    void* value;            // 08
    Entry_141ad9600* next;  // 10
};

// The table: bucket array at 0x20.
struct Table_141ad9600
{
    int unk00;
    uint32_t count;      // 04
    uint32_t limit;      // 08
    uint32_t unk0C;      // 0C
    void* end;           // 10
    int unk18;
    Entry_141ad9600* buckets;  // 20
};

// Owner of the values the slots point at.
struct Owner_141ad9600
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* value);
};

extern Owner_141ad9600* DAT_145b0d210;
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(void* global, void* flag);
void FUN_141b0f2e0(void* global, void* block, int mode);

// Releases the value of every used slot and optionally frees the bucket array.
void FUN_141ad9600(Table_141ad9600* table, int unused, bool freeBuckets)
{
    Entry_141ad9600* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->next != 0)
            {
                DAT_145b0d210->unk20(entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (freeBuckets)
        {
            entry = table->buckets;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, entry, 0);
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
}   // namespace f4m_141ad9600

// @f4 0x141ad96d0
namespace f4m_141ad96d0 {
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

extern void FUN_141add660(void* object);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void FUN_141b0f450(void* heap, void* state);
extern void FUN_141b0f2e0(void* heap, void* memory, bool flag);

// Releases the data of every entry in a container and optionally the entry storage.
void FUN_141ad96d0(Container* container, int unused, bool freeStorage)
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
                        FUN_141add660(data);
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
}   // namespace f4m_141ad96d0

// @f4 0x141ad97d0
namespace f4m_141ad97d0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);

// Returns the memory manager, initialising it on first use.
inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// One slot of a hash map: key, an owned block and the chain link; a slot with no link is empty.
struct BlockSlot {
    uint64_t key;
    void* block;
    BlockSlot* next;
};

struct BlockMap {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    uint64_t unk10;
    uint64_t unk18;
    BlockSlot* slots;
};

// Frees every block and empties the map; frees the slot table too when release is set.
uint32_t FUN_141ad97d0(BlockMap* map, void* unused, bool release) {
    BlockSlot* slots = map->slots;
    if (slots) {
        uint32_t remaining = map->capacity;
        BlockSlot* slot = slots;
        while (remaining--) {
            if (slot->next) {
                void* block = slot->block;
                GetMemoryManager().Deallocate(block, false);
                slot->next = 0;
            }
            ++slot;
        }
        if (release) {
            BlockSlot* table = map->slots;
            GetMemoryManager().Deallocate(table, false);
            map->capacity = 0;
            map->slots = 0;
        }
    } else {
        map->capacity = 0;
    }
    map->freeCount = map->capacity;
    map->freeOffset = map->capacity;
    return map->capacity;
}
}   // namespace f4m_141ad97d0

// @f4 0x141ad98b0
namespace f4m_141ad98b0 {
unsigned int FUN_141b12c80(unsigned int value);

struct Table_141ad98b0 {
    void* unk00;           // 00
    void** slots;          // 08
    void* unk10;           // 10
    unsigned int key;      // 18
};

// src: reasoned; the address of the slot FUN_141b12c80 maps the key to. Name unknown.
void** FUN_141ad98b0(const Table_141ad98b0* table)
{
    return &table->slots[FUN_141b12c80(table->key)];
}
}   // namespace f4m_141ad98b0

// @f4 0x141ad98e0
namespace f4m_141ad98e0 {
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

extern HashEntry* FUN_141ae4510(HashTable* table, HashEntry* entries);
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
bool FUN_141ad98e0(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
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
                HashEntry* freeEntry = FUN_141ae4510(table, entries);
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
}   // namespace f4m_141ad98e0

// @f4 0x141ad9a50
namespace f4m_141ad9a50 {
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

extern HashEntry* FUN_141ae4570(HashTable* table, HashEntry* entries);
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
bool FUN_141ad9a50(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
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
                HashEntry* freeEntry = FUN_141ae4570(table, entries);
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
}   // namespace f4m_141ad9a50

// @f4 0x141ad9bc0
namespace f4m_141ad9bc0 {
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

extern HashEntry* FUN_141ae45d0(HashTable* table, HashEntry* entries);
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
bool FUN_141ad9bc0(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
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
                HashEntry* freeEntry = FUN_141ae45d0(table, entries);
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
}   // namespace f4m_141ad9bc0

// @f4 0x141ad9d30
namespace f4m_141ad9d30 {
typedef uint32_t _Key_141ad9d30;
struct _Val_141ad9d30 { uint64_t a; uint64_t b; };
struct _Entry_141ad9d30 { _Key_141ad9d30 key; uint32_t pad04; _Val_141ad9d30 val; _Entry_141ad9d30* next; };

extern "C" {
    _Entry_141ad9d30* FUN_141ae4630(void* table, _Entry_141ad9d30* entries);
    void FUN_141b107a0(uint32_t* outHash, _Key_141ad9d30 key, uint32_t seed);
}

static inline void FillEntry_141ad9d30(_Entry_141ad9d30* dst, _Key_141ad9d30 key, const _Val_141ad9d30& val, _Entry_141ad9d30* nxt) {
    dst->key = key;
    dst->val = val;
    dst->next = nxt;
}

struct _Table_141ad9d30 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    _Entry_141ad9d30* sentinel;

    // Inserts key-value entry into scatter table, resolving bucket collisions via free-list.
    // src: reasoned name
    bool Insert_141ad9d30(_Entry_141ad9d30* entries, uint32_t hash, const _Key_141ad9d30& key, const _Val_141ad9d30& val);
};

bool _Table_141ad9d30::Insert_141ad9d30(_Entry_141ad9d30* entries, uint32_t hash, const _Key_141ad9d30& key, const _Val_141ad9d30& val) {
    bool inserted = false;
    if (entries) {
        _Entry_141ad9d30* slot = &entries[(capacity - 1) & hash];
        _Key_141ad9d30 k = key;
        if (!slot->next) {
            FillEntry_141ad9d30(slot, k, val, sentinel);
            --freeCount;
            inserted = true;
        } else {
            _Entry_141ad9d30* cur = slot;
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
                _Entry_141ad9d30* spare = FUN_141ae4630(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    FUN_141b107a0(&homeHash, slot->key, 0);
                    _Entry_141ad9d30* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        FillEntry_141ad9d30(spare, key, val, slot->next);
                        slot->next = spare;
                    } else {
                        _Entry_141ad9d30* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(_Entry_141ad9d30), slot, sizeof(_Entry_141ad9d30));
                        prev->next = spare;
                        FillEntry_141ad9d30(slot, key, val, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_141ad9d30

// @f4 0x141ad9ed0
namespace f4m_141ad9ed0 {
struct RefObj_141ad9ed0 {
    volatile long refCount;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* mm, uint32_t* state);

}

struct SmartPtr_141ad9ed0 {
    RefObj_141ad9ed0* ptr;

    __forceinline SmartPtr_141ad9ed0& operator=(const SmartPtr_141ad9ed0& other) {
        RefObj_141ad9ed0* old = ptr;
        RefObj_141ad9ed0* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_141ad9ed0(const SmartPtr_141ad9ed0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_141ad9ed0 {
    uint32_t key;
    SmartPtr_141ad9ed0 value;
    ScatterEntry_141ad9ed0* next;

    ScatterEntry_141ad9ed0(const uint32_t& newKey, const SmartPtr_141ad9ed0& newValue, ScatterEntry_141ad9ed0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_141ad9ed0;
extern ScatterEntry_141ad9ed0* FUN_141ae4680(ScatterTable_141ad9ed0* table, ScatterEntry_141ad9ed0* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_141ad9ed0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141ad9ed0* sentinel;

    bool SetAt(ScatterEntry_141ad9ed0* entries, uint32_t hash, const uint32_t* key, const SmartPtr_141ad9ed0* value);
};

// src: PC_PDB_2019 0x141ad9ed0
bool ScatterTable_141ad9ed0::SetAt(ScatterEntry_141ad9ed0* entries, uint32_t hash, const uint32_t* key, const SmartPtr_141ad9ed0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_141ad9ed0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141ad9ed0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141ad9ed0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_141ad9ed0* freeEntry = FUN_141ae4680(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_141ad9ed0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_141ad9ed0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141ad9ed0), entry, sizeof(ScatterEntry_141ad9ed0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_141ad9ed0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141ad9ed0
