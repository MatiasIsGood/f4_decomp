// src/f4staging/f4blk_141dd0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x141dd3040
namespace f4m_141dd3040 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b114f0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_141dd3040(RecordArray* self)
{
    FUN_141b114f0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_141dd3040

// @f4 0x141dd3060
namespace f4m_141dd3060 {
extern "C" {
void FUN_141b114f0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141dd3060: construct the array allocator and base, then return it.
void* FUN_141dd3060(void* array)
{
    FUN_141b114f0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141dd3060

// @f4 0x141dd3080
namespace f4m_141dd3080 {
extern "C" {
void FUN_141b114f0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141dd3080: construct the array allocator and base, then return it.
void* FUN_141dd3080(void* array)
{
    FUN_141b114f0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141dd3080

// @f4 0x141dd30a0
namespace f4m_141dd30a0 {
extern "C" {
void FUN_141b114f0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141dd30a0: construct the array allocator and base, then return it.
void* FUN_141dd30a0(void* array)
{
    FUN_141b114f0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141dd30a0

// @f4 0x141dd3170
namespace f4m_141dd3170 {
class BSScrapArrayAllocator {
public:
    void* heap;
    void* data;
};

void FUN_141b114f0(BSScrapArrayAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

struct ScrapArray {
    __forceinline void Construct() {
        FUN_141b114f0(&allocator);
        FUN_141b10d00(&base);
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct ScrapArraySet {
    ScrapArraySet* FUN_141dd3170();

    ScrapArray arrays[4];
};

// Constructs the four scrap arrays in place.
ScrapArraySet* ScrapArraySet::FUN_141dd3170() {
    arrays[0].Construct();
    arrays[1].Construct();
    arrays[2].Construct();
    arrays[3].Construct();
    return this;
}
}   // namespace f4m_141dd3170

// @f4 0x141dd3270
namespace f4m_141dd3270 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct HavokAllocator
{
    virtual void* Allocate(int32_t size);
    virtual void* AllocateAligned(int32_t size);
    virtual void Free(void* memory, int32_t size);
};

struct HavokMemoryRouter
{
    struct AllocatorState { void* allocator; void* start; void* cursor; void* end; };
    AllocatorState stack;
    AllocatorState temporary;
    HavokAllocator* debugAllocator;
    HavokAllocator* solverAllocator;
    HavokAllocator* timerAllocator;
    HavokAllocator* heap;
};

struct CharProxyBeforeWholePhysicsUpdateTask
{
    void* dispatch;
    uint16_t references;
    uint16_t allocationSize;
    CharProxyBeforeWholePhysicsUpdateTask* FUN_141dd3270(uint32_t flags);
};

extern unsigned long DAT_145b02960;
extern void* DAT_142c4a7c0[];

CharProxyBeforeWholePhysicsUpdateTask* CharProxyBeforeWholePhysicsUpdateTask::FUN_141dd3270(uint32_t flags)
{
    dispatch = DAT_142c4a7c0;
    if (flags & 1)
    {
        const uint16_t allocation = allocationSize;
        int32_t size = 0x30;
        if (allocation != 0xffff)
            size = allocation;
        HavokMemoryRouter* router = static_cast<HavokMemoryRouter*>(TlsGetValue(DAT_145b02960));
        router->heap->Free(this, size);
    }
    return this;
}
}   // namespace f4m_141dd3270

// @f4 0x141dd32d0
namespace f4m_141dd32d0 {
extern const void* const DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI CharProxyBeforeWholePhysicsUpdateTriggerSeenTask; REASONED destroys the object and conditionally releases its storage.
void* DeleteCharProxyBeforeWholePhysicsUpdateTriggerSeenTask(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 32 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141dd32d0

// @f4 0x141dd3330
namespace f4m_141dd3330 {
struct BhkCharProxyController;  // bhkCharProxyController

// BSTArray<bhkCharProxyController*, BSTArrayHeapAllocator>
struct BhkCharProxyControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BhkCharProxyController* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BhkCharProxyControllerPtrArray::Add(BhkCharProxyController* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BhkCharProxyController*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BhkCharProxyController**>(data)[index]) BhkCharProxyController*(item);
    }
    return index;
}
}   // namespace f4m_141dd3330

// @f4 0x141dd3390
namespace f4m_141dd3390 {
struct BhkCharProxyController;  // bhkCharProxyController

// BSTArray<bhkCharProxyController*, BSTArrayHeapAllocator>
struct BhkCharProxyControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BhkCharProxyControllerPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BhkCharProxyController*));
}
}   // namespace f4m_141dd3390

// @f4 0x141dd33d0
namespace f4m_141dd33d0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141dd33d0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141dd33d0

// @f4 0x141dd3450
namespace f4m_141dd3450 {
extern "C" void FUN_141b114f0(void* alloc);
extern "C" void FUN_141b10d00(BSTArrayBase* base);

namespace bst_cdi_141dd3450 {
struct SubArr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    __forceinline SubArr() {
        FUN_141b114f0(&alloc);
        FUN_141b10d00(&base);
    }
};
struct Elem {
    SubArr a0;
    SubArr a1;
    SubArr a2;
    SubArr a3;
};
struct Arr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};
} // namespace bst_cdi_141dd3450

extern "C" void FUN_141dd3450(bst_cdi_141dd3450::Arr* self, uint32_t startIdx, uint32_t count) {
    using namespace bst_cdi_141dd3450;
    Elem* p = static_cast<Elem*>(self->alloc.data) + startIdx;
    for (uint32_t i = 0; i < count; ++i, ++p) {
        if (p) {
            ::new (p) Elem();
        }
    }
}
}   // namespace f4m_141dd3450

// @f4 0x141dd3510
namespace f4m_141dd3510 {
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

    TableEntry* FUN_141dd3510(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_141dd3510(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_141dd3510

// @f4 0x141dd3580
namespace f4m_141dd3580 {
// BSTScatterTableEntry<bhkCharProxyController*, uint>: one slot of the hash table.
struct BhkCharProxyControllerUintEntry {
    void* key;
    uint32_t value;
    BhkCharProxyControllerUintEntry* next;
};

// BSTScatterTableKernel for keys bhkCharProxyController* and values uint: the counts of a hash table.
struct BhkCharProxyControllerUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BhkCharProxyControllerUintEntry* GetNewEntry(BhkCharProxyControllerUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BhkCharProxyControllerUintEntry* BhkCharProxyControllerUintEntryKernel::GetNewEntry(BhkCharProxyControllerUintEntry* entries)
{
    BhkCharProxyControllerUintEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_141dd3580

// @f4 0x141dd35e0
namespace f4m_141dd35e0 {
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t FUN_141dd35e0(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_141dd35e0

// @f4 0x141dd3670
namespace f4m_141dd3670 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void FUN_141dd3670(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_141dd3670

// @f4 0x141dd36b0
namespace f4m_141dd36b0 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_141dd36b0
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool FUN_141dd36b0(HashTableHeader_141dd36b0* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_141dd36b0

// @f4 0x141dd3720
namespace f4m_141dd3720 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_141dd3720 { uint64_t key; void* value; ScatterEntry_141dd3720* next; };

struct ScatterTable_141dd3720 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_141dd3720* sentinel;
    uint8_t pad18[8];
    ScatterEntry_141dd3720* entries;

    __forceinline ScatterEntry_141dd3720* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_141dd3720* result = 0;
        if (entries) {
            ScatterEntry_141dd3720* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table membership test)
bool ScatterTableContains_141dd3720(ScatterTable_141dd3720* table, const uint64_t& key)
{
    return table->find(key) ? true : false;
}
}   // namespace f4m_141dd3720

// @f4 0x141dd37b0
namespace f4m_141dd37b0 {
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
void FUN_141dd3a20(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_141dd37b0(ScatterTable* table)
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
			FUN_141dd3a20(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141dd37b0

// @f4 0x141dd38c0
namespace f4m_141dd38c0 {
// FUN_141dd38c0: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_141dd38c0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_141dd29c0(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_141dd38c0
{
	void*           vtbl;   // 00
	Table_141dd38c0 table;  // 08

	void FUN_141dd38c0(void* const& a_key, void* a_value);
};
void Owner_141dd38c0::FUN_141dd38c0(void* const& a_key, void* a_value)
{
	Table_141dd38c0* t = &table;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_141dd29c0(t->entries, hash, a_key, value);
}
}   // namespace f4m_141dd38c0

// @f4 0x141dd3920
namespace f4m_141dd3920 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_141dd29c0(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_141dd3920(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_141dd29c0(a, b, c, d, &value);
}
}   // namespace f4m_141dd3920

// @f4 0x141dd3950
namespace f4m_141dd3950 {
// FUN_141dd3950: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_141dd3950
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_141dd29c0(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void FUN_141dd3950(void* const& a_key, void* a_value);
};

void Table_141dd3950::FUN_141dd3950(void* const& a_key, void* a_value)
{
	Table_141dd3950* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_141dd29c0(t->entries, hash, a_key, value);
}
}   // namespace f4m_141dd3950

// @f4 0x141dd39b0
namespace f4m_141dd39b0 {
void FUN_141dd39b0(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_141dd39b0

// @f4 0x141dd3a20
namespace f4m_141dd3a20 {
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

extern ScatterEntry* FUN_141dd3580(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_141dd3a20(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_141dd3580(table, entries);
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
}   // namespace f4m_141dd3a20

// @f4 0x141dd3b80
namespace f4m_141dd3b80 {
struct Owner_141dd3b80
{
    char pad[0x20];
    void* table;        // 0x20

    int FUN_141dd2d40(void* table, uint32_t hash, void* key, void* extra, void* out);
    void FUN_141dd37b0();
    bool FUN_141dd3b80(void** key, void* extra);
};

void FUN_141b10830(uint32_t* hash, void* name, int seed);

bool Owner_141dd3b80::FUN_141dd3b80(void** key, void* extra)
{
    bool found;
    uint32_t hashValue;
    FUN_141b10830(&hashValue, *key, 0);
    uint32_t hash = hashValue;
    int result = FUN_141dd2d40(table, hash, key, extra, &found);
    while (result == 0)
    {
        FUN_141dd37b0();
        result = FUN_141dd2d40(table, hash, key, extra, &found);
    }
    return result == 1;
}
}   // namespace f4m_141dd3b80

// @f4 0x141dd3c20
namespace f4m_141dd3c20 {
struct ScatterEntry;
struct PointerIndex
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ScatterEntry* endOfChain;
    void* allocator;
    ScatterEntry* entries;
};

void FUN_141b10830(uint32_t* hash, const void* key, uint32_t seed);
bool FUN_141dd2bd0(PointerIndex* table, ScatterEntry* entries, uint32_t hash,
                   const void* const& key, const uint32_t& index, bool* replaced);
void FUN_141dd37b0(PointerIndex* table);

void FUN_141dd3c20(PointerIndex* table, const void* const& key, const uint32_t& index)
{
    bool replaced;
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    const uint32_t keyHash = hash;
    if (!FUN_141dd2bd0(table, table->entries, keyHash, key, index, &replaced))
    {
        do
        {
            FUN_141dd37b0(table);
        } while (!FUN_141dd2bd0(table, table->entries, keyHash, key, index, &replaced));
    }
}
}   // namespace f4m_141dd3c20

// @f4 0x141dd3cb0
namespace f4m_141dd3cb0 {
struct Item60;
void FUN_141d787c0(Item60* item);

struct Item60 {
    __forceinline ~Item60() {
        FUN_141d787c0(this);
    }

    uint8_t unk00[0x60];
};

struct ItemArray;
bool FUN_141b11510(ItemArray* array, uint8_t alignment, uint32_t count, uint32_t itemSize);
bool FUN_141b115a0(ItemArray* array, uint8_t alignment, uint32_t count, uint32_t oldCount, uint32_t frontCount, uint32_t shiftCount, uint32_t itemSize);
void FUN_141d7b510(ItemArray* array, uint32_t index, uint32_t count);
void FUN_141dd3450(ItemArray* array, uint32_t index, uint32_t count);

struct ItemArray {
    bool FUN_141dd3cb0(uint32_t newSize);

    __forceinline void Clear() {
        Item60* items = data;
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~Item60();
            }
            size = 0;
        }
    }

    Item60* data;
    uint32_t capacity;
    uint32_t unk0c;
    uint32_t size;
};

// Resizes the array, constructing or destroying items as needed.
bool ItemArray::FUN_141dd3cb0(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = FUN_141b11510(this, 0x10, newSize, sizeof(Item60));
        } else {
            ok = FUN_141b115a0(this, 0x10, newSize, size, 0, 0, sizeof(Item60));
        }
        if (!ok) {
            goto done;
        }
        FUN_141dd3450(this, size, newSize - size);
    } else if (newSize < size) {
        FUN_141d7b510(this, newSize, size - newSize);
    } else {
        FUN_141dd3450(this, size, newSize - size);
    }
    size = newSize;
done:
    return ok;
}
}   // namespace f4m_141dd3cb0

// @f4 0x141dd3ec0
namespace f4m_141dd3ec0 {
void FUN_14175bb70(void*, const char*);

void FUN_141dd3ec0(void* apArg1, void* apArg2)
{
    FUN_14175bb70(apArg2, "Character Proxy BetweenCollideAndSolve");
}
}   // namespace f4m_141dd3ec0

// @f4 0x141dd3ed0
namespace f4m_141dd3ed0 {
void FUN_14175bb70(void*, const char*);

void FUN_141dd3ed0(void* apArg1, void* apArg2)
{
    FUN_14175bb70(apArg2, "Character Proxy BetweenCollideAndSolve ( Update Triggers Seen Only )");
}
}   // namespace f4m_141dd3ed0

// @f4 0x141dd3ee0
namespace f4m_141dd3ee0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long DAT_145b02f18;
extern "C" char DAT_142e44e90[];
extern "C" char DAT_142c630d0[];
extern "C" unsigned long FUN_141774f30();
extern "C" void FUN_141dc4350(void* owner, void* element);
extern __declspec(thread) unsigned char DAT_146a8d539[];

struct ProfileEvent {
    void* vftable;
    unsigned int ticks;
};

struct ProfileLog {
    unsigned __int64 unk00;
    ProfileEvent* current;
    unsigned __int64 unk10;
    ProfileEvent* end;
};

struct PhysicsRecord {
    unsigned char data[96];
};

struct ProxyRecord {
    unsigned char data[24];
};

struct TaskOwner {
    unsigned char unk00[0x8b8];
    void* activeElement;
};

struct CharProxyTask {
    unsigned char unk00[0x10];
    TaskOwner* owner;
    PhysicsRecord** physicsRecords;
    ProxyRecord** proxyRecords;
};

void FUN_141dd3ee0(CharProxyTask* self)
{
    ProfileLog* log = (ProfileLog*)TlsGetValue(DAT_145b02f18);
    if (log->current < log->end) {
        ProfileEvent* event = log->current;
        event->vftable = DAT_142e44e90;
        event->ticks = (unsigned int)__rdtsc();
        log->current = event + 1;
    }

    DAT_146a8d539[0] = 1;

    unsigned long index = FUN_141774f30();
    self->owner->activeElement = &(*self->physicsRecords)[index];
    FUN_141dc4350(self->owner, &(*self->proxyRecords)[index]);
    self->owner->activeElement = 0;

    DAT_146a8d539[0] = 0;

    if (log->current < log->end) {
        ProfileEvent* event = log->current;
        event->vftable = DAT_142c630d0;
        event->ticks = (unsigned int)__rdtsc();
        log->current = event + 1;
    }
}
}   // namespace f4m_141dd3ee0

// @f4 0x141dd3fd0
namespace f4m_141dd3fd0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned int DAT_145b02f18;              // TLS index of the monitor stream
extern __declspec(thread) bool DAT_146a8d539;   // thread flag at TLS offset 0x1539
extern const char DAT_142e44f40[];              // timer begin tag
extern const char DAT_142c630d0[];              // timer end tag

struct hkTimerCommand {
    const char* m_commandAndMonitor;
    unsigned int m_time0;
};

struct hkMonitorStream {
    // Field names follow the Havok monitor stream layout (assumed).
    char* m_start;                              // +0x00
    char* m_end;                                // +0x08
    char* m_capacity;                           // +0x10
    char* m_capacityMinus16;                    // +0x18

    void addTimer(const char* apTag)
    {
        if (m_end < m_capacityMinus16) {
            hkTimerCommand* pCommand = (hkTimerCommand*)m_end;
            pCommand->m_commandAndMonitor = apTag;
            pCommand->m_time0 = (unsigned int)__rdtsc();
            m_end = (char*)(pCommand + 1);
        }
    }
};

struct hknpSimulationContext { static int getCurrentThreadNumber(); };

struct hknpThreadData { char unknown00[0x60]; };

struct bhkCharProxyController {
    char unknown00[0x8B8];
    hknpThreadData* pThreadData;                // +0x8B8
    void BeforeWholePhysicsUpdate_UpdateTriggersSeen();
};

struct hknpThreadDataArray { hknpThreadData* pFirst; };

namespace {
class CharProxyBeforeWholePhysicsUpdateTriggerSeenTask {
public:
    unsigned long long uiUnknown08;      // meaning unknown
    bhkCharProxyController* pController;        // +0x10
    hknpThreadDataArray* pThreadDatas;          // +0x18

    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void process();
};

// src: PC_PDB_2019 0x141dd3fd0
void CharProxyBeforeWholePhysicsUpdateTriggerSeenTask::process()
{
    hkMonitorStream* pStream = (hkMonitorStream*)TlsGetValue(DAT_145b02f18);
    pStream->addTimer(DAT_142e44f40);
    DAT_146a8d539 = true;
    pController->pThreadData = pThreadDatas->pFirst + (unsigned int)hknpSimulationContext::getCurrentThreadNumber();
    pController->BeforeWholePhysicsUpdate_UpdateTriggersSeen();
    pController->pThreadData = 0;
    DAT_146a8d539 = false;
    pStream->addTimer(DAT_142c630d0);
}
}
}   // namespace f4m_141dd3fd0
