// src/f4staging/f4blk_1405f0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x1405f6030
namespace f4m_1405f6030 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void FUN_1405f6030(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	FUN_1400244d0(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_1405f6030

// @f4 0x1405f61e0
namespace f4m_1405f61e0 {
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
extern "C" void FUN_1405f7510(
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
    void FUN_1405f61e0();
};

void BSTScatterTable::FUN_1405f61e0() {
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
                FUN_1405f7510(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1405f61e0

// @f4 0x1405f62f0
namespace f4m_1405f62f0 {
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
extern "C" void FUN_1405f7660(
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
    void FUN_1405f62f0();
};

void BSTScatterTable::FUN_1405f62f0() {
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
                FUN_1405f7660(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1405f62f0

// @f4 0x1405f6400
namespace f4m_1405f6400 {
extern unsigned int DAT_1438cce00;      // pool state word
extern unsigned char DAT_1438cc980[];   // pool lock storage

// Private stand-ins (Q5 debt): scatter table cells — 24 bytes, the chain
// link at +0x10, the entry stored tagged in the first word.
struct ScatterCell {
    unsigned long long entry;    // 0x00
    char pad0008[0x08];
    ScatterCell* next;           // 0x10
};

// Private stand-in (Q5 debt): scatter table header.
struct ScatterMap {
    char pad0000[4];
    unsigned int bucketCount;   // 0x04
    unsigned int field8;        // 0x08
    unsigned int growAt;        // 0x0C
    char pad0010[0x10];
    ScatterCell* buckets;       // 0x20
};

void  FUN_141b0f450(void* lock, void* state);
void* FUN_141b0efd0(void* lock, unsigned long long size, void* a3, void* a4);
void  FUN_141b0f2e0(void* lock, void* data, unsigned int flags);
void  FUN_1405f77b0(ScatterMap* self, ScatterCell* table,
                    unsigned long long key, ScatterCell* cell);

// Doubles the bucket table (minimum 8 cells of 24 bytes), taking it from the
// guarded pool, clears the chain links, re-inserts the still-linked cells of
// the old table under their untagged key, then hands the old block back.
void FUN_1405f6400(ScatterMap* self)
{
    unsigned int oldCount = self->bucketCount;
    ScatterCell* oldTable = self->buckets;
    unsigned int newCount;
    if (oldCount != 0) {
        newCount = oldCount + oldCount;
    } else {
        newCount = 8;
    }

    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    ScatterCell* newTable = (ScatterCell*)FUN_141b0efd0(
        &DAT_1438cc980, static_cast<unsigned long long>(newCount) * 0x18,
        NULL, NULL);

    self->bucketCount = newCount;
    self->field8 = newCount;
    self->buckets = newTable;
    self->growAt = newCount;

    if (newTable != NULL && newCount != 0) {
        ScatterCell* cell = newTable;
        do {
            cell->next = NULL;
            ++cell;
            --newCount;
        } while (newCount != 0);
    }

    if (oldTable != NULL) {
        ScatterCell* s = oldTable;
        if (oldCount != 0) {
            while (oldCount != 0) {
                --oldCount;
                if (s->next != NULL) {
                    FUN_1405f77b0(self, self->buckets, s->entry >> 3, s);
                }
                ++s;
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, oldTable, 0);
    }
}
}   // namespace f4m_1405f6400

// @f4 0x1405f6530
namespace f4m_1405f6530 {
void FUN_1405f6530(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_1405f6530

// @f4 0x1405f6590
namespace f4m_1405f6590 {
void FUN_1405f6590(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_1405f6590

// @f4 0x1405f65f0
namespace f4m_1405f65f0 {
void FUN_1405f65f0(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_1405f65f0

// @f4 0x1405f6650
namespace f4m_1405f6650 {
void FUN_1405f6650(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_1405f6650

// @f4 0x1405f66b0
namespace f4m_1405f66b0 {
extern "C" void FUN_141b10d10(void* self, void* items, uint32_t destIndex, uint32_t srcIndex, uint32_t count, uint32_t itemSize);

struct Array_1405f66b0 {
    uint32_t flags;
    uint32_t pad04;
    void* data;
    uint32_t size;
};

extern "C" void FUN_1405f66b0(Array_1405f66b0* self, uint32_t destIndex, uint32_t count)
{
    uint32_t size = self->size;
    if (count == size) {
        void* data;
        if ((self->flags & 0x80000000U) != 0) {
            data = &self->data;
        } else {
            data = self->data;
        }
        if (data != nullptr) {
            self->size = 0;
        }
        return;
    }

    uint32_t remaining = size - destIndex - count;
    void* items;
    if ((self->flags & 0x80000000U) != 0) {
        items = &self->data;
    } else {
        items = self->data;
    }
    FUN_141b10d10(&self->size, items, destIndex, destIndex + count, remaining, 4);
    self->size -= count;
}
}   // namespace f4m_1405f66b0

// @f4 0x1405f6730
namespace f4m_1405f6730 {
struct UnkMap_1405f6730
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_1405f6730
{
    uint64_t unk00;
    UnkMap_1405f6730 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_1405e63c0(UnkMap_1405f6730* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_1405f6730(UnkOwner_1405f6730* a_this, const uint32_t* a_key)
{
    UnkMap_1405f6730* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_1405e63c0(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_1405f6730

// @f4 0x1405f6780
namespace f4m_1405f6780 {
void FUN_1405e6480(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void FUN_1405f6780(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	char* pBase = apThis + 8;
	FUN_1405e6480(pBase, *reinterpret_cast<void**>(pBase + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_1405f6780

// @f4 0x1405f67b0
namespace f4m_1405f67b0 {
uintptr_t FUN_1405e63c0(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_1405f67b0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_1405e63c0(self, a, b, c, scratch);
}
}   // namespace f4m_1405f67b0

// @f4 0x1405f67d0
namespace f4m_1405f67d0 {
uintptr_t FUN_1405e6480(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_1405f67d0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_1405e6480(self, a, b, c, scratch);
}
}   // namespace f4m_1405f67d0

// @f4 0x1405f67f0
namespace f4m_1405f67f0 {
struct Entry_1405f67f0 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
};

struct Owner_1405f67f0 {
    uint8_t unk00[0xb8];         
    Entry_1405f67f0* entries;    
    uint8_t unkC0[0x2b0 - 0xc0]; 
    int32_t pendingCount;        
};

void FUN_1405f66b0(Entry_1405f67f0* entry, uint32_t value, int flag);

void FUN_1405f67f0(Owner_1405f67f0* owner, uint32_t index, uint32_t value)
{
    FUN_1405f66b0(&owner->entries[index], value, 1);
    owner->pendingCount--;
}
}   // namespace f4m_1405f67f0

// @f4 0x1405f6830
namespace f4m_1405f6830 {
struct SmallArray_1405f6830
{
    uint32_t flags;             // 0x00
    uint32_t pad04;
    union
    {
        void* heapData;         // 0x08
        char inlineData[8];
    };
    BSTArrayBase base;          // 0x10
};

class Owner_1405f6830
{
public:
    void FUN_1405f6830(uint32_t listIndex, uint32_t index);

    char pad000[0xb8];
    SmallArray_1405f6830* lists;    // 0xb8
    char padc0[0x2b0 - 0xc0];
    uint32_t total;                 // 0x2b0
};

void Owner_1405f6830::FUN_1405f6830(uint32_t listIndex, uint32_t index)
{
    SmallArray_1405f6830& list = lists[listIndex];
    uint32_t count = 1;
    uint32_t tail = list.base.size - index - 1;
    if (tail < count) count = tail;
    uint32_t newEnd = list.base.size - count;
    void* data = (list.flags & 0x80000000) ? (void*)list.inlineData : list.heapData;
    list.base.MoveItems(data, index, newEnd, count, 4);
    --list.base.size;
    --total;
}
}   // namespace f4m_1405f6830

// @f4 0x1405f68b0
namespace f4m_1405f68b0 {
// Runs the per-element check and returns its result.  src: traced callee
extern "C" bool FUN_1405ec3a0(void* pElement, void* pArgument);

// The array element.  src: reasoned name
struct Element {
    uint8_t m_pad00[0x18];
};

// The object holding the element array and the counter.  src: reasoned name
struct Self {
    uint8_t m_pad000[0xb8];
    Element* m_pArrayB8;    // +0xb8
    uint8_t m_pad0c0[0x1f0];
    int32_t m_iCounter2b0;  // +0x2b0
};

// Checks one element and decrements the counter by the result.
// src: reasoned name
//
// Returning the same bool that is subtracted keeps the result in eax for the
// return and makes cl zero-extend it into edx for the subtraction.
bool FUN_1405f68b0(Self* self, uint32_t uIndex, void* pArgument)
{
    Element* pArray = self->m_pArrayB8;

    bool bResult = FUN_1405ec3a0(pArray + uIndex, pArgument);
    self->m_iCounter2b0 -= bResult;

    return bResult;
}
}   // namespace f4m_1405f68b0

// @f4 0x1405f68f0
namespace f4m_1405f68f0 {
struct ArrayEntry;

class EntryIterator
{
public:
    ArrayEntry** position;

    explicit EntryIterator(ArrayEntry** position) : position(position) {}
    EntryIterator(const EntryIterator& other) : position(other.position) {}
};

void FUN_141b10d10(uint32_t* count, ArrayEntry** entries, uint32_t destination,
                   uint32_t source, uint32_t length, uint32_t entrySize);

struct EntryArray
{
    ArrayEntry** entries;
    uint32_t capacity;
    uint32_t growBy;
    uint32_t count;

    uint32_t IndexOf(EntryIterator position) const
    {
        return static_cast<uint32_t>(position.position - entries);
    }

    EntryIterator FUN_1405f68f0(const EntryIterator& position);
};

EntryIterator EntryArray::FUN_1405f68f0(const EntryIterator& position)
{
    const uint32_t index = IndexOf(position);
    if (count == 1)
    {
        if (entries)
        {
            count = 0;
        }
    }
    else
    {
        FUN_141b10d10(&count, entries, index, index + 1, count - index - 1, sizeof(*entries));
        --count;
    }
    if (count == 0)
    {
        return EntryIterator(0);
    }
    return EntryIterator(entries + index);
}
}   // namespace f4m_1405f68f0

// @f4 0x1405f6990
namespace f4m_1405f6990 {
// FUN_1405f6990: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_1405f6990
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_1405e6210(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_1405f6990
{
	void*           vtbl;   // 00
	Table_1405f6990 table;  // 08

	void FUN_1405f6990(const uint32_t& a_key, void* a_value);
};
void Owner_1405f6990::FUN_1405f6990(const uint32_t& a_key, void* a_value)
{
	Table_1405f6990* t = &table;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_1405e6210(t->entries, hash, a_key, value);
}
}   // namespace f4m_1405f6990

// @f4 0x1405f69f0
namespace f4m_1405f69f0 {
struct Entry;
struct RemovalVisitor;

struct RemovalHandler
{
    RemovalVisitor* visitor;
};

struct Table
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    Entry* sentinel;
    void* allocatorState;
    Entry* entries;

    bool Remove(const uint64_t& key, RemovalVisitor* visitor);
};

struct ResourceCache
{
    void* owner;
    Table table;

    bool FUN_1405f69f0(const uint64_t& key, RemovalVisitor* visitor);
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
bool FUN_1405e62e0(Table* table, Entry* entries, uint32_t hash, const uint64_t& key,
                   const RemovalHandler& handler);

inline bool Table::Remove(const uint64_t& key, RemovalVisitor* visitor)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    const RemovalHandler handler = { visitor };
    return FUN_1405e62e0(this, entries, hash, key, handler);
}

bool ResourceCache::FUN_1405f69f0(const uint64_t& key, RemovalVisitor* visitor)
{
    return table.Remove(key, visitor);
}
}   // namespace f4m_1405f69f0

// @f4 0x1405f6a50
namespace f4m_1405f6a50 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_1405e6210(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_1405f6a50(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_1405e6210(a, b, c, d, &value);
}
}   // namespace f4m_1405f6a50

// @f4 0x1405f6a80
namespace f4m_1405f6a80 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_1405e62e0(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_1405f6a80(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_1405e62e0(a, b, c, d, &value);
}
}   // namespace f4m_1405f6a80

// @f4 0x1405f6ab0
namespace f4m_1405f6ab0 {
// FUN_1405f6ab0: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_1405f6ab0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_1405e6210(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void FUN_1405f6ab0(const uint32_t& a_key, void* a_value);
};

void Table_1405f6ab0::FUN_1405f6ab0(const uint32_t& a_key, void* a_value)
{
	Table_1405f6ab0* t = this;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_1405e6210(t->entries, hash, a_key, value);
}
}   // namespace f4m_1405f6ab0

// @f4 0x1405f6b10
namespace f4m_1405f6b10 {
// FUN_1405f6b10: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1405f6b10
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_1405e62e0(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void FUN_1405f6b10(void* const& a_key, void* a_value);
};

void Table_1405f6b10::FUN_1405f6b10(void* const& a_key, void* a_value)
{
	Table_1405f6b10* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_1405e62e0(t->entries, hash, a_key, value);
}
}   // namespace f4m_1405f6b10

// @f4 0x1405f6b70
namespace f4m_1405f6b70 {
void FUN_1405f6b70(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_1405f6b70

// @f4 0x1405f6bd0
namespace f4m_1405f6bd0 {
void FUN_1405f6bd0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_1405f6bd0

// @f4 0x1405f6c30
namespace f4m_1405f6c30 {
void FUN_1405f6c30(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_1405f6c30

// @f4 0x1405f6c90
namespace f4m_1405f6c90 {
void FUN_1405f6c90(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, base->size - moveCount, moveCount, 0x8);
    base->size -= count;
}
}   // namespace f4m_1405f6c90

// @f4 0x1405f6cf0
namespace f4m_1405f6cf0 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator FUN_1405f6cf0(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::FUN_1405f6cf0(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_1405f6cf0

// @f4 0x1405f6d80
namespace f4m_1405f6d80 {
void FUN_1405f6d80(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_1405f6d80

// @f4 0x1405f6de0
namespace f4m_1405f6de0 {
void FUN_1405f6de0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 32);
    array->elements.size -= count;
}
}   // namespace f4m_1405f6de0

// @f4 0x1405f6e40
namespace f4m_1405f6e40 {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseInlineRangeByMovingTailOfItemSize4(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t oldCount = entries->size;
    uint32_t remaining = oldCount - first - count;
    uint32_t moved = remaining < count ? remaining : count;
    uint32_t from = oldCount - moved;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, from, moved, 0x4);
    entries->size -= count;
}
}   // namespace f4m_1405f6e40

// @f4 0x1405f6ea0
namespace f4m_1405f6ea0 {
void FUN_1405f6ea0(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, base->size - moveCount, moveCount, 0x4);
    base->size -= count;
}
}   // namespace f4m_1405f6ea0

// @f4 0x1405f6f00
namespace f4m_1405f6f00 {
struct Entry
{
    uint8_t unknown000[0x400];
    Entry* parent;
};

struct List
{
    uint8_t unknown000[0x8];
    Entry* head;
    Entry** headLink;
    Entry* tail;
    Entry* unknown020;
    Entry* unknown028;
    Entry* unknown030;
};

void FUN_141b138c0(List* list, Entry* entry);

void FUN_1405f6f00(List* list, bool removeNow)
{
    Entry** headLink = &list->head;
    Entry* head = *headLink;
    Entry* parent = head->parent;
    if (head == list->tail)
    {
        list->headLink = headLink;
        list->unknown028 = NULL;
        list->unknown030 = NULL;
        list->tail = NULL;
    }
    else
    {
        list->unknown030 = parent;
    }
    if (removeNow)
    {
        FUN_141b138c0(list, head);
        *headLink = parent;
    }
    else
    {
        Entry* stored = list->unknown020;
        head->parent = stored;
        Entry* previousHead = *headLink;
        *headLink = parent;
        list->unknown020 = previousHead;
    }
}
}   // namespace f4m_1405f6f00

// @f4 0x1405f6f80
namespace f4m_1405f6f80 {
struct UnkMap_1405f6f80
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_1405e63c0(UnkMap_1405f6f80* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_1405f6f80(UnkMap_1405f6f80* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_1405e63c0(map, map->entries, hash, key, &found);
}
}   // namespace f4m_1405f6f80

// @f4 0x1405f6fd0
namespace f4m_1405f6fd0 {
void FUN_1405e6480(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void FUN_1405f6fd0(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	FUN_1405e6480(apThis, *reinterpret_cast<void**>(apThis + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_1405f6fd0
