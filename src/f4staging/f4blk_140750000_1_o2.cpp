// src/f4staging/f4blk_140750000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <string.h>

// @f4 0x1407511c0
namespace f4m_1407511c0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407511c0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407511c0

// @f4 0x140751240
namespace f4m_140751240 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140751240(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140751240

// @f4 0x1407512f0
namespace f4m_1407512f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407512f0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407512f0

// @f4 0x140751340
namespace f4m_140751340 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140751340(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140751340

// @f4 0x1407513c0
namespace f4m_1407513c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1407513c0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407513c0

// @f4 0x1407513e0
namespace f4m_1407513e0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1407513e0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407513e0

// @f4 0x140751470
namespace f4m_140751470 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_140751470(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140751470

// @f4 0x1407514d0
namespace f4m_1407514d0 {
struct Element;

// An engine array of pointers laid out as the engine's arrays are.
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends the element unless an equal pointer is already present; returns its index.
uint32_t FUN_1407514d0(ElementArray* array, Element* const& element)
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<Element**>(array->allocator.data)[i] == element) {
            index = i;
        }
    }
    uint32_t result = index;
    if (index == 0xFFFFFFFF) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
        uint32_t slot = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(Element*));
        if (slot != 0xFFFFFFFF) {
            Element** entry = &static_cast<Element**>(array->allocator.data)[slot];
            if (entry) {
                *entry = element;
            }
        }
        result = slot;
    }
    return result;
}
}   // namespace f4m_1407514d0

// @f4 0x140751580
namespace f4m_140751580 {
struct Element;

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element** begin() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data); }
    Element** end() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data) + base.size; }
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_14250e300(Element* element);
void FUN_141b0f450(char* heap, int* state);
void FUN_141b0f2e0(char* heap, void* memory, bool aligned);

// Destroys and frees every element, then optionally releases the array's storage.
void FUN_140751580(ElementList* list, bool freeStorage)
{
    for (Element* element : *list) {
        if (element) {
            FUN_14250e300(element);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, element, false);
        }
    }
    if (list->allocator.data) {
        if (freeStorage)
            list->allocator.Deallocate();
        list->base.size = 0;
    }
}
}   // namespace f4m_140751580

// @f4 0x140751650
namespace f4m_140751650 {
struct ScatterTableEntry140751650
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry140751650* next;
};

struct ScatterTable140751650
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140751650* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_140751650(ScatterTable140751650* table, ScatterTableEntry140751650* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140751650* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140751650* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry140751650* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140751650

// @f4 0x140751720
namespace f4m_140751720 {
struct ScatterTableEntry140751720
{
    uint64_t key;
    uint64_t value;
    ScatterTableEntry140751720* next;
};

struct ScatterTable140751720
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140751720* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_140751720(ScatterTable140751720* table, ScatterTableEntry140751720* entries, uint32_t hash, const uint64_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140751720* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140751720* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry140751720* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140751720

// @f4 0x140751920
namespace f4m_140751920 {
int32_t FUN_140751920(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_140751920

// @f4 0x140751970
namespace f4m_140751970 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140751970(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140751970

// @f4 0x1407519c0
namespace f4m_1407519c0 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int FUN_1407519c0(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_1407519c0

// @f4 0x140751a10
namespace f4m_140751a10 {
struct Resource;
struct ResourceArray
{
    Resource** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    int32_t FUN_140751a10(Resource* const& resource) const;
};

int32_t ResourceArray::FUN_140751a10(Resource* const& resource) const
{
    int32_t found = -1;
    for (uint32_t index = 0; index < count && found == -1; ++index)
    {
        if (entries[index] == resource)
            found = index;
    }
    return found;
}
}   // namespace f4m_140751a10

// @f4 0x140751a60
namespace f4m_140751a60 {
// FUN_140751a60: destroys every item an array points to with FUN_14250e300 and returns its memory to the heap;
// empty slots are passed over. Returns 1. The array and its items are private stand-ins; MemoryManager::Deallocate is
// bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class Item;

void FUN_14250e300(Item* item);

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t FUN_140751a60(ItemArray* items)
{
    for (Item* item : *items)
    {
        if (item)
        {
            FUN_14250e300(item);
            GetMemoryManager().Deallocate(item, false);
        }
    }
    return 1;
}
}   // namespace f4m_140751a60

// @f4 0x140751af0
namespace f4m_140751af0 {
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

    bool FUN_140751af0(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::FUN_140751af0(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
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
}   // namespace f4m_140751af0

// @f4 0x140751b60
namespace f4m_140751b60 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_140751b60(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140751b60

// @f4 0x140751bd0
namespace f4m_140751bd0 {
// Releases one tracked element and, when requested, frees the element array.
extern "C" void FUN_141b0f450(void* a1, void* a2);
extern "C" void FUN_141b0f2e0(void* a1, void* a2, uint32_t a3);

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980[];

struct TrackedElement {
    uint32_t field00;
    uint32_t field04;
    void* field08;
    void* field10;
};

struct ElementContainer {
    uint32_t field00;
    uint32_t count;
    uint32_t field08;
    uint32_t field0c;
    uint64_t field10;
    uint64_t field18;
    TrackedElement* elements;
};

void FUN_140751bd0(ElementContainer* self, void (*release)(TrackedElement*, void*), bool clearAll)
{
    TrackedElement* elements = self->elements;
    if (elements) {
        uint32_t remaining = self->count;
        if (remaining) {
            TrackedElement* element = elements;
            do {
                --remaining;
                if (!element->field10) {
                    ++element;
                    continue;
                }
                release(element, &element->field08);
                element->field10 = 0;
                ++element;
            } while (remaining);
        }
        if (clearAll) {
            TrackedElement* block = self->elements;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            self->count = 0;
            self->elements = nullptr;
        }
    } else {
        self->count = 0;
    }
    uint32_t count = self->count;
    self->field08 = count;
    self->field0c = count;
}
}   // namespace f4m_140751bd0

// @f4 0x140751c90
namespace f4m_140751c90 {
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

void FUN_140751c90(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_140751c90

// @f4 0x140751d50
namespace f4m_140751d50 {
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

extern HashEntry* FUN_140753bd0(HashTable* table, HashEntry* entries);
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
bool FUN_140751d50(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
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
                HashEntry* freeEntry = FUN_140753bd0(table, entries);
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
}   // namespace f4m_140751d50

// @f4 0x140751ec0
namespace f4m_140751ec0 {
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

extern "C" ScatterTableEntry* FUN_140753c30(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_140751ec0(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_140751ec0(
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
                ScatterTableEntry* freeEntry = FUN_140753c30(this, entries);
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
}   // namespace f4m_140751ec0
