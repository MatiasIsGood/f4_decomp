// src/f4staging/f4blk_141340000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <string.h>

// @f4 0x141345190
namespace f4m_141345190 {
struct ScatterTableEntry141345190
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry141345190* next;
};

struct ScatterTable141345190
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141345190* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_141345190(ScatterTable141345190* table, ScatterTableEntry141345190* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141345190* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141345190* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry141345190* next = entry->next;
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
}   // namespace f4m_141345190

// @f4 0x141345260
namespace f4m_141345260 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/dtor names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ScatterTableEntry141345260
{
    BSFixedString key;
    uint64_t value;
    ScatterTableEntry141345260* next;
};

struct ScatterTable141345260
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141345260* sentinel;
};

// src: reasoned name (BSTScatterTable remove keyed by BSFixedString: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_141345260(ScatterTable141345260* table, ScatterTableEntry141345260* entries, uint32_t hash, const BSFixedString* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141345260* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141345260* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry141345260* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        entry->key.~BSFixedString();
                    } else {
                        entry->next = 0;
                        entry->key.~BSFixedString();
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
}   // namespace f4m_141345260

// @f4 0x141345360
namespace f4m_141345360 {
// One slot of a scatter table whose key and value are 8 bytes each.
struct ScatterTableEntry
{
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next; // NULL when the slot is free, the table's sentinel at the end of a chain
};

// The part of the engine's scatter table (hash map) that does not depend on the allocator.
// Layout src: modding community (BSTScatterTable).
struct ScatterTableBase
{
    bool FUN_141345360(ScatterTableEntry* entries, uint32_t hash, const uint64_t& key);

    uint32_t                 pad00;
    uint32_t                 capacity; // a power of two
    uint32_t                 free;
    uint32_t                 good;
    const ScatterTableEntry* sentinel;
};

// Removes the entry with the given key from its chain; returns whether it was there.
bool ScatterTableBase::FUN_141345360(ScatterTableEntry* entries, uint32_t hash, const uint64_t& key)
{
    bool removed = false;
    if (entries)
    {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (entry->next)
        {
            ScatterTableEntry* previous = NULL;
            do
            {
                if (entry->key == key)
                {
                    ScatterTableEntry* next = entry->next;
                    removed = true;
                    if (next == sentinel)
                    {
                        if (previous)
                            previous->next = const_cast<ScatterTableEntry*>(sentinel);
                        entry->next = NULL;
                    }
                    else
                    {
                        entry->next = NULL;
                        memcpy_s(entry, sizeof(ScatterTableEntry), next, sizeof(ScatterTableEntry));
                        next->next = NULL;
                    }
                    ++free;
                }
                else
                {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141345360

// @f4 0x141345430
namespace f4m_141345430 {
class BSFixedString;
extern void FUN_141b41d70(BSFixedString* destination, const BSFixedString& source) throw();

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) { FUN_141b41d70(this, other); }
private:
    const char* data;
};

template<class A, class B>
struct BSTTuple {
    A first;
    B second;
};
typedef BSTTuple<BSFixedString, unsigned __int64> ProfileEntry;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<class T, class Allocator>
template<class P>
// src: PC_PDB_2019 0x141345430
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0);
}

template void BSTArray<ProfileEntry, BSTArrayHeapAllocator>::ConstructItems<const ProfileEntry&>(
    unsigned, unsigned, const ProfileEntry&);
}   // namespace f4m_141345430

// @f4 0x141345490
namespace f4m_141345490 {
struct PairKey
{
    uint64_t first;
    uint64_t second;
};

struct PairArray
{
    PairKey* data;      
    uint64_t unk08;
    uint32_t size;      
};

uint32_t FUN_141345490(PairArray* array, const PairKey* key, uint32_t startIndex)
{
    uint32_t found = UINT32_MAX;
    uint32_t size = array->size;
    uint32_t index = startIndex;

    if (startIndex < size)
    {
        uint64_t offset = static_cast<uint64_t>(startIndex) << 4;
        do
        {
            if (found != UINT32_MAX)
                break;

            PairKey* data = array->data;
            if (data[index].first == key->first && data[index].second == key->second)
                found = index;

            ++index;
            offset += 0x10;
        } while (index < size);
    }

    return found;
}
}   // namespace f4m_141345490

// @f4 0x1413454e0
namespace f4m_1413454e0 {
struct PairKey_1413454e0 {
    void* first;   
    void* second;  
};

struct PairArray_1413454e0 {
    PairKey_1413454e0* items;      
    uint32_t unk08;      
    uint32_t unk0c;      
    uint32_t size;       
};

uint32_t FUN_1413454e0(PairArray_1413454e0* array, const PairKey_1413454e0* key)
{
    uint32_t found = UINT32_MAX;
    for (uint32_t index = 0; index < array->size && found == UINT32_MAX; ++index)
    {
        if (array->items[index].first == key->first && array->items[index].second == key->second)
            found = index;
    }
    return found;
}
}   // namespace f4m_1413454e0

// @f4 0x1413455f0
namespace f4m_1413455f0 {
// FUN_1413455f0: walks a sparse array of 0x18-byte entries, calling a
// callback for every occupied entry that has a value.

void FUN_141344b90(void* owner, void* item);

struct Entry {
    uint64_t unk00;
    void* unk08;
    uint64_t unk10;
};

static bool IsEmpty(const Entry* cur, const Entry* end)
{
    return cur < end && cur->unk10 == 0;
}

struct EntryArray {
    uint32_t unk00;
    uint32_t count;
    uint8_t unk08[0x18];
    Entry* data;

    Entry* begin() const { return data ? data : 0; }
    Entry* end() const { return data ? data + count : 0; }
};

void FUN_1413455f0(EntryArray* array, void** context)
{
    Entry* it = 0;
    Entry* end = 0;
    if (array->data) {
        it = array->data;
        end = array->data + array->count;
        while (IsEmpty(it, end)) {
            ++it;
        }
    }
    Entry* last = array->end();
    while (it != last) {
        if (it->unk08) {
            FUN_141344b90(*context, it->unk08);
        }
        do {
            ++it;
        } while (IsEmpty(it, end));
    }
}
}   // namespace f4m_1413455f0

// @f4 0x141345690
namespace f4m_141345690 {
// FUN_141345690: walks a sparse array of 0x18-byte entries, calling a
// callback for every occupied entry that has a value.

void FUN_141344b90(void* owner, void* item);

struct Entry {
    uint64_t unk00;
    void* unk08;
    uint64_t unk10;
};

static bool IsEmpty(const Entry* cur, const Entry* end)
{
    return cur < end && cur->unk10 == 0;
}

struct EntryArray {
    uint32_t unk00;
    uint32_t count;
    uint8_t unk08[0x18];
    Entry* data;

    Entry* begin() const { return data ? data : 0; }
    Entry* end() const { return data ? data + count : 0; }
};

void FUN_141345690(EntryArray* array, void** context)
{
    Entry* it = 0;
    Entry* end = 0;
    if (array->data) {
        it = array->data;
        end = array->data + array->count;
        while (IsEmpty(it, end)) {
            ++it;
        }
    }
    Entry* last = array->end();
    while (it != last) {
        if (it->unk08) {
            FUN_141344b90(*context, it->unk08);
        }
        do {
            ++it;
        } while (IsEmpty(it, end));
    }
}
}   // namespace f4m_141345690

// @f4 0x141345730
namespace f4m_141345730 {
// FUN_141345730: walks a sparse array of 0x18-byte entries, calling a
// callback for every occupied entry that has a value.

void FUN_141344b90(void* owner, void* item);

struct Entry {
    uint64_t unk00;
    void* unk08;
    uint64_t unk10;
};

static bool IsEmpty(const Entry* cur, const Entry* end)
{
    return cur < end && cur->unk10 == 0;
}

struct EntryArray {
    uint32_t unk00;
    uint32_t count;
    uint8_t unk08[0x18];
    Entry* data;

    Entry* begin() const { return data ? data : 0; }
    Entry* end() const { return data ? data + count : 0; }
};

void FUN_141345730(EntryArray* array, void** context)
{
    Entry* it = 0;
    Entry* end = 0;
    if (array->data) {
        it = array->data;
        end = array->data + array->count;
        while (IsEmpty(it, end)) {
            ++it;
        }
    }
    Entry* last = array->end();
    while (it != last) {
        if (it->unk08) {
            FUN_141344b90(*context, it->unk08);
        }
        do {
            ++it;
        } while (IsEmpty(it, end));
    }
}
}   // namespace f4m_141345730

// @f4 0x1413457d0
namespace f4m_1413457d0 {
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
bool FUN_1413457d0(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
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
}   // namespace f4m_1413457d0

// @f4 0x141345840
namespace f4m_141345840 {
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

    bool FUN_141345840(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::FUN_141345840(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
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
}   // namespace f4m_141345840

// @f4 0x1413458b0
namespace f4m_1413458b0 {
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

    bool FUN_1413458b0(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::FUN_1413458b0(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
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
}   // namespace f4m_1413458b0

// @f4 0x141345920
namespace f4m_141345920 {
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

void FUN_141345920(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_141345920

// @f4 0x1413459e0
namespace f4m_1413459e0 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b41e60(Slot* slot);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void FUN_1413459e0(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    FUN_141b41e60(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_1413459e0

// @f4 0x141345aa0
namespace f4m_141345aa0 {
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

void FUN_141345aa0(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_141345aa0

// @f4 0x141345b60
namespace f4m_141345b60 {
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

extern void FUN_141cf38f0(void* object);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void FUN_141b0f450(void* heap, void* state);
extern void FUN_141b0f2e0(void* heap, void* memory, bool flag);

// Releases the data of every entry in a container and optionally the entry storage.
void FUN_141345b60(Container* container, int unused, bool freeStorage)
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
                        FUN_141cf38f0(data);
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
}   // namespace f4m_141345b60

// @f4 0x141345c60
namespace f4m_141345c60 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

class BSFixedString
{
public:
    ~BSFixedString();

    void* data;
};

struct EntryData;
void FUN_141cf38f0(EntryData* a_data);

inline void HeapFree(void* a_ptr)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(a_ptr, false);
}

// A named slot; the slot is in use while unk10 is set.
struct Entry
{
    BSFixedString name;
    EntryData* data;
    uint64_t unk10;
};

struct EntryTable
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    Entry* entries;
};

void FUN_141345c60(EntryTable* a_this, void* a_unused, bool a_freeMemory)
{
    Entry* entry = a_this->entries;
    if (entry) {
        for (uint32_t remaining = a_this->count; remaining; ) {
            --remaining;
            if (entry->unk10) {
                EntryData* data = entry->data;
                if (data) {
                    FUN_141cf38f0(data);
                    HeapFree(data);
                }
                entry->unk10 = 0;
                entry->name.~BSFixedString();
            }
            ++entry;
        }
        if (a_freeMemory) {
            HeapFree(a_this->entries);
            a_this->count = 0;
            a_this->entries = 0;
        }
    } else {
        a_this->count = 0;
    }
    a_this->unk08 = a_this->count;
    a_this->unk0C = a_this->count;
}
}   // namespace f4m_141345c60

// @f4 0x141345d60
namespace f4m_141345d60 {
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

extern void FUN_141cf38f0(void* object);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void FUN_141b0f450(void* heap, void* state);
extern void FUN_141b0f2e0(void* heap, void* memory, bool flag);

// Releases the data of every entry in a container and optionally the entry storage.
void FUN_141345d60(Container* container, int unused, bool freeStorage)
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
                        FUN_141cf38f0(data);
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
}   // namespace f4m_141345d60

// @f4 0x141345e60
namespace f4m_141345e60 {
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

extern HashEntry* FUN_141347d30(HashTable* table, HashEntry* entries);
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
bool FUN_141345e60(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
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
                HashEntry* freeEntry = FUN_141347d30(table, entries);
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
}   // namespace f4m_141345e60

// @f4 0x141345fd0
namespace f4m_141345fd0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_141345fd0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_141345fd0* m_next;     // 10

	ScatterEntry_141345fd0(const BSFixedString& a_key, void* const& a_value, ScatterEntry_141345fd0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_1413476c0(ScatterEntry_141345fd0* a_entry, ScatterEntry_141345fd0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_141345fd0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_141345fd0* m_eolPtr;   // 10

	ScatterEntry_141345fd0* FUN_141347d90(ScatterEntry_141345fd0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_141345fd0* Find(ScatterEntry_141345fd0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_141345fd0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_141345fd0(ScatterEntry_141345fd0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_141345fd0::FUN_141345fd0(ScatterEntry_141345fd0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_141345fd0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_141345fd0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_141345fd0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_141345fd0* freeEntry = FUN_141347d90(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_141345fd0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_1413476c0(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_141345fd0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_141345fd0), entry, sizeof(ScatterEntry_141345fd0));
						prev->m_next = freeEntry;
						FUN_1413476c0(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_141345fd0
