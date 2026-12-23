// src/f4staging/f4blk_141dd0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"

// @f4 0x141dd5050
namespace f4m_141dd5050 {
// The allocator base is not declared in the shared headers yet; declare the layout
// needed to construct the three deferred-command arrays.
// src: PC_PDB_2019 0x141dd5050
struct BSTAlignedHeapArrayAllocatorBase {
    BSTAlignedHeapArrayAllocatorBase();
    char data[0x10];
};

void FUN_141b10d00(BSTArrayBase*);

struct bhkCharRigidBodyManager {
    struct ThreadLocalCharRBDeferredCmds {
        ThreadLocalCharRBDeferredCmds();

        struct ArrayStorage {
            BSTAlignedHeapArrayAllocatorBase allocator;
            BSTArrayBase array;
            char padding[4];
            ArrayStorage() { FUN_141b10d00(&array); }
        };

        ArrayStorage setCharRBLinVelCmdA;
        ArrayStorage addConstraintImmCmdA;
        ArrayStorage handleBumpedCharacterCmdA;
    };
};

// src: PC_PDB_2019 0x141dd5050
bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds::ThreadLocalCharRBDeferredCmds() {}
}   // namespace f4m_141dd5050

// @f4 0x141dd50f0
namespace f4m_141dd50f0 {
extern const void* const DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI CharRigidBodyBetweenCollideAndSolveTask; REASONED destroys the object and conditionally releases its storage.
void* DeleteCharRigidBodyBetweenCollideAndSolveTask(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 48 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141dd50f0

// @f4 0x141dd5150
namespace f4m_141dd5150 {
struct BhkCharRigidBodyController;  // bhkCharRigidBodyController

// BSTArray<bhkCharRigidBodyController*, BSTArrayHeapAllocator>
struct BhkCharRigidBodyControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BhkCharRigidBodyController* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BhkCharRigidBodyControllerPtrArray::Add(BhkCharRigidBodyController* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BhkCharRigidBodyController*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BhkCharRigidBodyController**>(data)[index]) BhkCharRigidBodyController*(item);
    }
    return index;
}
}   // namespace f4m_141dd5150

// @f4 0x141dd51b0
namespace f4m_141dd51b0 {
struct BhkCharRigidBodyController;  // bhkCharRigidBodyController

// BSTArray<bhkCharRigidBodyController*, BSTArrayHeapAllocator>
struct BhkCharRigidBodyControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BhkCharRigidBodyControllerPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BhkCharRigidBodyController*));
}
}   // namespace f4m_141dd51b0

// @f4 0x141dd51f0
namespace f4m_141dd51f0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141dd51f0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141dd51f0

// @f4 0x141dd5270
namespace f4m_141dd5270 {
extern "C" void FUN_141b114f0(void* alloc);
extern "C" void FUN_141b10d00(BSTArrayBase* base);

namespace bst_cdi_141dd5270 {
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
};
struct Arr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};
} // namespace bst_cdi_141dd5270

extern "C" void FUN_141dd5270(bst_cdi_141dd5270::Arr* self, uint32_t startIdx, uint32_t count) {
    using namespace bst_cdi_141dd5270;
    Elem* p = static_cast<Elem*>(self->alloc.data) + startIdx;
    for (uint32_t i = 0; i < count; ++i, ++p) {
        if (p) {
            ::new (p) Elem();
        }
    }
}
}   // namespace f4m_141dd5270

// @f4 0x141dd5310
namespace f4m_141dd5310 {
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

    TableEntry* FUN_141dd5310(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_141dd5310(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_141dd5310

// @f4 0x141dd5380
namespace f4m_141dd5380 {
// BSTScatterTableEntry<bhkCharRigidBodyController*, uint>: one slot of the hash table.
struct BhkCharRigidBodyControllerUintEntry {
    void* key;
    uint32_t value;
    BhkCharRigidBodyControllerUintEntry* next;
};

// BSTScatterTableKernel for keys bhkCharRigidBodyController* and values uint: the counts of a hash table.
struct BhkCharRigidBodyControllerUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BhkCharRigidBodyControllerUintEntry* GetNewEntry(BhkCharRigidBodyControllerUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BhkCharRigidBodyControllerUintEntry* BhkCharRigidBodyControllerUintEntryKernel::GetNewEntry(BhkCharRigidBodyControllerUintEntry* entries)
{
    BhkCharRigidBodyControllerUintEntry* entry = nullptr;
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
}   // namespace f4m_141dd5380

// @f4 0x141dd53e0
namespace f4m_141dd53e0 {
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t FUN_141dd53e0(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_141dd53e0

// @f4 0x141dd5470
namespace f4m_141dd5470 {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize8(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(reinterpret_cast<BSTArrayHeapAllocator*>(array)->data, dest, source, count, 0x8);
}
}   // namespace f4m_141dd5470

// @f4 0x141dd54c0
namespace f4m_141dd54c0 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_141dd54c0
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool FUN_141dd54c0(HashTableHeader_141dd54c0* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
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
}   // namespace f4m_141dd54c0

// @f4 0x141dd5530
namespace f4m_141dd5530 {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void FUN_141b10830(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table: the key, its value and the next entry of the chain (none marks a free slot).
struct ScatterEntry_141dd5530
{
	unsigned __int64 m_key;           // 00
	unsigned __int64 m_value;         // 08
	ScatterEntry_141dd5530* m_next;   // 10
};

// A scatter (open hash) table keyed by an eight-byte value: the capacity at +4 (a power of two), the chain end marker
// at +0x10 and the entries at +0x20.
struct ScatterTable_141dd5530
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry_141dd5530* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry_141dd5530* m_entries;     // 20

	bool FUN_141dd5530(const unsigned __int64& a_key) const;
};

// Whether the table holds the key.
bool ScatterTable_141dd5530::FUN_141dd5530(const unsigned __int64& a_key) const
{
	unsigned int hash;
	FUN_141b10830(&hash, a_key, 0);
	ScatterEntry_141dd5530* found = 0;
	if (m_entries)
	{
		ScatterEntry_141dd5530* entry = &m_entries[hash & (m_capacity - 1)];
		if (entry && entry->m_next)
		{
			do
			{
				if (entry->m_key == a_key)
				{
					found = entry;
					break;
				}
				entry = entry->m_next;
				if (!entry)
					break;
			} while (entry != m_sentinel);
		}
	}
	return found ? true : false;
}
}   // namespace f4m_141dd5530

// @f4 0x141dd55c0
namespace f4m_141dd55c0 {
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
void FUN_141dd5830(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_141dd55c0(ScatterTable* table)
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
			FUN_141dd5830(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141dd55c0

// @f4 0x141dd56d0
namespace f4m_141dd56d0 {
// FUN_141dd56d0: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_141dd56d0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_141dd4a00(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_141dd56d0
{
	void*           vtbl;   // 00
	Table_141dd56d0 table;  // 08

	void FUN_141dd56d0(void* const& a_key, void* a_value);
};
void Owner_141dd56d0::FUN_141dd56d0(void* const& a_key, void* a_value)
{
	Table_141dd56d0* t = &table;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_141dd4a00(t->entries, hash, a_key, value);
}
}   // namespace f4m_141dd56d0

// @f4 0x141dd5730
namespace f4m_141dd5730 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_141dd4a00(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_141dd5730(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_141dd4a00(a, b, c, d, &value);
}
}   // namespace f4m_141dd5730

// @f4 0x141dd5760
namespace f4m_141dd5760 {
struct InternedName;
struct NameEntry;

struct RemovedValue
{
    uint32_t* destination;
};

struct NameMap
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t freeHint;
    uint32_t entryCount;
    NameEntry* chainEnd;
    void* allocator;
    NameEntry* entries;

    bool FUN_141dd4a00(NameEntry* entries, uint32_t hash, const InternedName* const& key, RemovedValue& output);
    bool FUN_141dd5760(const InternedName* const& key, uint32_t* value);
};

void FUN_141b10830(uint32_t* hash, const InternedName* key, uint32_t seed);

bool NameMap::FUN_141dd5760(const InternedName* const& key, uint32_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    RemovedValue output = { value };
    return FUN_141dd4a00(entries, hash, key, output);
}
}   // namespace f4m_141dd5760

// @f4 0x141dd57c0
namespace f4m_141dd57c0 {
void FUN_141dd57c0(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_141dd57c0

// @f4 0x141dd5830
namespace f4m_141dd5830 {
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

extern ScatterEntry* FUN_141dd5380(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_141dd5830(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_141dd5380(table, entries);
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
}   // namespace f4m_141dd5830

// @f4 0x141dd5990
namespace f4m_141dd5990 {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void FUN_141b10830(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table as far as this function needs it: the key and the next entry of the chain.
struct ScatterEntry_141dd5990
{
	unsigned __int64 m_key;           // 00
	ScatterEntry_141dd5990* m_next;   // 08
};

// A scatter (open hash) table keyed by an eight-byte value, its entries at +0x20.
struct ScatterTable_141dd5990
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry_141dd5990* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry_141dd5990* m_entries;     // 20

	// Places the key in the entries: 0 when the table is full (the table is grown and the call repeated), 1 when
	// inserted, otherwise already present. The value and the flag are not read by this table kind.
	int FUN_141dd4ce0(ScatterEntry_141dd5990* a_entries, unsigned int a_hash, const unsigned __int64& a_key,
		void* a_value, bool* a_inserted);
	void FUN_141dd55c0();  // grows the table

	bool FUN_141dd5990(const unsigned __int64& a_key, void* a_value);
};

// The key's CRC-32 hash.
inline unsigned int HashKey(const unsigned __int64& a_key)
{
	unsigned int hash;
	FUN_141b10830(&hash, a_key, 0);
	return hash;
}

// Inserts the key with its value, growing the table while it is full; true when the key was new.
bool ScatterTable_141dd5990::FUN_141dd5990(const unsigned __int64& a_key, void* a_value)
{
	unsigned int hash = HashKey(a_key);
	bool inserted;
	int result;
	while ((result = FUN_141dd4ce0(m_entries, hash, a_key, a_value, &inserted)) == 0)
		FUN_141dd55c0();
	return result == 1;
}
}   // namespace f4m_141dd5990

// @f4 0x141dd5a30
namespace f4m_141dd5a30 {
struct HashMap_141dd5a30
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_141dd4b70(HashMap_141dd5a30* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141dd55c0(HashMap_141dd5a30* map);

void FUN_141dd5a30(HashMap_141dd5a30* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141dd4b70(map, map->entries, keyHash, key, value, &result))
        FUN_141dd55c0(map);
}
}   // namespace f4m_141dd5a30

// @f4 0x141dd5ac0
namespace f4m_141dd5ac0 {
struct Element_FUN_141d78870
{
    ~Element_FUN_141d78870() throw();
    char pad[0x48];
};

struct Array_141dd5ac0 : BSTArrayHeapAllocator
{
    BSTArrayBase base;                  // 0x10

    bool FUN_141dd5ac0(uint32_t newSize);
};

bool FUN_141b11510(Array_141dd5ac0* self, uint8_t alignment, uint32_t count, uint32_t itemSize);
bool FUN_141b115a0(Array_141dd5ac0* self, uint8_t alignment, uint32_t count, uint32_t oldCount,
                   uint32_t a, uint32_t b, uint32_t itemSize);
void FUN_141dd5270(Array_141dd5ac0* self, uint32_t first, uint32_t count);
void FUN_141d7b550(Array_141dd5ac0* self, uint32_t first, uint32_t count);

bool Array_141dd5ac0::FUN_141dd5ac0(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0)
    {
        Element_FUN_141d78870* e = (Element_FUN_141d78870*)data;
        if (e)
        {
            uint32_t n = base.size;
            for (uint32_t i = 0; i < n; ++i)
                e[i].~Element_FUN_141d78870();
            base.size = 0;
        }
    }
    else if (newSize == base.size)
    {
        result = true;
    }
    else
    {
        if (newSize > capacity)
        {
            if (capacity == 0)
                result = FUN_141b11510(this, 0x10, newSize, 0x48);
            else
                result = FUN_141b115a0(this, 0x10, newSize, base.size, 0, 0, 0x48);
            if (result)
                FUN_141dd5270(this, base.size, newSize - base.size);
        }
        else if (newSize < base.size)
            FUN_141d7b550(this, newSize, base.size - newSize);
        else
            FUN_141dd5270(this, base.size, newSize - base.size);
    }
    if (result)
        base.size = newSize;
    return result;
}
}   // namespace f4m_141dd5ac0

// @f4 0x141dd5be0
namespace f4m_141dd5be0 {
void FUN_14175bb70(void*, const char*);

void FUN_141dd5be0(void* apArg1, void* apArg2)
{
    FUN_14175bb70(apArg2, "Character Rigid Body BetweenCollideAndSolve");
}
}   // namespace f4m_141dd5be0

// @f4 0x141dd5bf0
namespace f4m_141dd5bf0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" unsigned long DAT_145b02f18;
extern __declspec(thread) bool DAT_146a8d539;

template <class T>
class NiPointer
{
public:
    T* object;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index)
    {
        return static_cast<T*>(this->data)[index];
    }
};

class hknpSolverData
{
    uint64_t storage[9];
};

class bhkNPCollisionObject;

struct hknpSimulationContext
{
    static int __cdecl getCurrentThreadNumber();
};

struct bhkCharRigidBodyController
{
    uint64_t unk00[0x470 / 8];
    struct ContextData
    {
        uint64_t unk00[0xb0 / 8];
        hknpSolverData* solverData;
    }* contextData;

    void BetweenPhysicsCollideAndSolve(hknpSolverData& solverData, BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>* collisionObjects);
};

struct MonitorStream
{
    struct TimerCommand
    {
        const char* name;
        uint32_t timer;
        uint32_t secondTimer;

        void SetTime() { timer = static_cast<uint32_t>(__rdtsc()); }
    };

    uint8_t* start;
    uint8_t* current;
    uint8_t* capacity;
    uint8_t* capacityMinusCommandSize;

    bool MemoryAvailable() const { return current < capacityMinusCommandSize; }
    TimerCommand* GetCurrentCommand() const { return reinterpret_cast<TimerCommand*>(current); }
    void SetCurrentCommand(TimerCommand* command) { current = reinterpret_cast<uint8_t*>(command); }
};

namespace {

class CharRigidBodyBetweenCollideAndSolveTask
{
public:
    uint64_t unk08;
    bhkCharRigidBodyController* controller;
    hknpSolverData* solverData;
    BSTArray<hknpSolverData>* solverDataArray;
    BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> >* collisionObjectArray;

    virtual void process();
};

// src: PC_PDB_2019 0x141dd5bf0
void CharRigidBodyBetweenCollideAndSolveTask::process()
{
    MonitorStream* stream = static_cast<MonitorStream*>(TlsGetValue(DAT_145b02f18));
    if (stream->MemoryAvailable()) {
        MonitorStream::TimerCommand* command = stream->GetCurrentCommand();
        command->name = "TtbhkCharRigidBodyManager-CharRigidBodyBetweenCollideAndSolveTask";
        command->SetTime();
        stream->SetCurrentCommand(command + 1);
    }

    DAT_146a8d539 = true;

    bhkCharRigidBodyController::ContextData* ctx = controller->contextData;
    uint32_t threadNum = hknpSimulationContext::getCurrentThreadNumber();
    ctx->solverData = &(*solverDataArray)[threadNum];
    controller->BetweenPhysicsCollideAndSolve(*solverData, &(*collisionObjectArray)[threadNum]);
    ctx->solverData = 0;

    DAT_146a8d539 = false;

    if (stream->MemoryAvailable()) {
        MonitorStream::TimerCommand* command = stream->GetCurrentCommand();
        command->name = "Et";
        command->SetTime();
        stream->SetCurrentCommand(command + 1);
    }
}

}
}   // namespace f4m_141dd5bf0

// @f4 0x141dd5d30
namespace f4m_141dd5d30 {
extern "C" void* DAT_142e42ae8;
extern "C" void* DAT_142e45458;
extern "C" void* DAT_1465434b0;

struct bhkICharOrientationController_141dd5d30 {
    void* vtable;
    uint64_t unk08;
};

extern "C" bhkICharOrientationController_141dd5d30* FUN_141dd5d30(bhkICharOrientationController_141dd5d30* self)
{
    self->vtable = &DAT_142e42ae8;
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 8;
    if (p != nullptr) {
        DAT_1465434b0 = p - 8;
    } else {
        DAT_1465434b0 = nullptr;
    }
    self->vtable = &DAT_142e45458;
    return self;
}
}   // namespace f4m_141dd5d30

// @f4 0x141dd5d80
namespace f4m_141dd5d80 {
struct Object;

struct Object
{
	void** pVtable;
};

extern unsigned __int64 DAT_1465434b0;
extern void* DAT_142e45458[];
void FUN_141d9fa00();

void FUN_141dd5d80(Object* apThis)
{
	apThis->pVtable = DAT_142e45458;
	DAT_1465434b0 = 0;
	FUN_141d9fa00();
}
}   // namespace f4m_141dd5d80

// @f4 0x141dd5e30
namespace f4m_141dd5e30 {
class bhkBipedOrientationController;

// src: RTTI (slot 2 of bhkBipedOrientationController's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141dd5e30(bhkBipedOrientationController* object)
{
}
}   // namespace f4m_141dd5e30

// @f4 0x141dd5e40
namespace f4m_141dd5e40 {
class bhkBipedOrientationController;

// src: RTTI (slot 3 of bhkBipedOrientationController's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141dd5e40(bhkBipedOrientationController* object)
{
}
}   // namespace f4m_141dd5e40

// @f4 0x141dd5e50
namespace f4m_141dd5e50 {
// Always returns -1.
int32_t FUN_141dd5e50()
{
    return -1;
}
}   // namespace f4m_141dd5e50

// @f4 0x141dd5e60
namespace f4m_141dd5e60 {
// src: PC_PDB_2019 0x141dd5e60 (function name, parameter names, the local pos)
// src: PDB 1.10.155 (class, member and virtual slot names and layouts of the stand-in types below); the vector code is
// the Havok 2014.1.0 SDK's hkVector4f (the shared prelude)

class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiAVObject;
class NiCloningProcess;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiNode;
class NiObject;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;
class bhkWorld;
class CFilter;
struct bhkCharacterControllerCinfo;

// src: PDB 1.10.155 (virtual slots 2 to 51, members OutVelocity and fHeight); the controller's bases and other
// members are not touched here
class bhkCharacterController : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;  // slot 2
    virtual NiNode* IsNode();  // slot 4
    virtual const NiNode* IsNode() const;  // slot 3
    virtual NiSwitchNode* IsSwitchNode();  // slot 5
    virtual BSFadeNode* IsFadeNode();  // slot 6
    virtual BSMultiBoundNode* IsMultiBoundNode();  // slot 7
    virtual BSGeometry* IsGeometry();  // slot 8
    virtual NiTriStrips* IsTriStrips();  // slot 9
    virtual BSTriShape* IsTriShape();  // slot 10
    virtual BSDynamicTriShape* IsDynamicTriShape();  // slot 11
    virtual BSSegmentedTriShape* IsSegmentedTriShape();  // slot 12
    virtual BSSubIndexTriShape* IsSubIndexTriShape();  // slot 13
    virtual NiGeometry* IsNiGeometry();  // slot 14
    virtual NiTriBasedGeom* IsNiTriBasedGeom();  // slot 15
    virtual NiTriShape* IsNiTriShape();  // slot 16
    virtual NiParticles* IsParticlesGeom();  // slot 17
    virtual NiParticleSystem* IsParticleSystem();  // slot 18
    virtual BSLines* IsLinesGeom();  // slot 19
    virtual NiLight* IsLight();  // slot 20
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();  // slot 21
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();  // slot 22
    virtual bhkRigidBody* IsBhkRigidBody() const;  // slot 23
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();  // slot 24
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();  // slot 25
    virtual NiObject* CreateClone(NiCloningProcess&);  // slot 26
    virtual void LoadBinary(NiStream&);  // slot 27
    virtual void LinkObject(NiStream&);  // slot 28
    virtual bool RegisterStreamables(NiStream&);  // slot 29
    virtual void SaveBinary(NiStream&);  // slot 30
    virtual bool IsEqual(NiObject*);  // slot 31
    virtual void ProcessClone(NiCloningProcess&);  // slot 32
    virtual void PostLinkObject(NiStream&);  // slot 33
    virtual bool StreamCanSkip();  // slot 34
    virtual const NiRTTI* GetStreamableRTTI() const;  // slot 35
    virtual unsigned int GetBlockAllocationSize() const;  // slot 36
    virtual NiObjectGroup* GetGroup() const;  // slot 37
    virtual void SetGroup(NiObjectGroup*);  // slot 38
    virtual NiControllerManager* IsNiControllerManager();  // slot 39
    virtual void SetSceneGraphObject(NiAVObject*);  // slot 40
    virtual void UpdateWorldData(NiUpdateData&);  // slot 41
    virtual void Initialize(void*);  // slot 42
    virtual void Convert(unsigned int, void*);  // slot 43
    virtual void LockMotionImpl();  // slot 44
    virtual void CreateInstance(bhkWorld&);  // slot 45
    virtual void AddToWorld(bhkWorld&);  // slot 46
    virtual void RemoveFromWorld();  // slot 47
    virtual bool SetCollisionFilterInfo(CFilter);  // slot 48
    virtual float GetKeepDistanceImpl() const = 0;  // slot 49
    virtual void InitPhysicsSystemImpl(const bhkCharacterControllerCinfo&) = 0;  // slot 50
    virtual void GetPositionImpl(hkVector4f&, bool) const = 0;  // slot 51

    unsigned char unknown010[0x150];
    hkVector4f OutVelocity;
    unsigned char unknown170[0x204];
    float fHeight;
    unsigned char unknown378[0xD8];
};

// src: PDB 1.10.155 (class, the virtual AdjustMovingBumpedObjectImpl)
class bhkBipedOrientationController
{
private:
    virtual void AdjustMovingBumpedObjectImpl(bhkCharacterController& arCharCon, const hkVector4f& arPosC,
                                              float afImpulseMag, hkVector4f& arImpulse);
};

// a bumped object whose contact point lies more than nine tenths of the character's height above the character's
// position is pushed along the character's own direction of motion, with the impulse's magnitude
void bhkBipedOrientationController::AdjustMovingBumpedObjectImpl(bhkCharacterController& arCharCon,
                                                                 const hkVector4f& arPosC, float afImpulseMag,
                                                                 hkVector4f& arImpulse)
{
    hkVector4f pos;
    arCharCon.GetPositionImpl(pos, true);

    hkVector4f offset;
    offset.setSub(arPosC, pos);
    if (offset.getComponent<2>().getReal() > arCharCon.fHeight * 0.9f)
    {
        hkVector4f direction = arCharCon.OutVelocity;
        direction.normalize<3>();
        arImpulse.setMul(direction, afImpulseMag);
    }
}
}   // namespace f4m_141dd5e60

// @f4 0x141dd5f30
namespace f4m_141dd5f30 {
class bhkBipedOrientationController;

// src: RTTI (slot 6 of bhkBipedOrientationController's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141dd5f30(bhkBipedOrientationController* object)
{
}
}   // namespace f4m_141dd5f30

// @f4 0x141dd5f40
namespace f4m_141dd5f40 {
class bhkBipedOrientationController;

bool FUN_141dd5f40(const bhkBipedOrientationController*)
{
    return true;
}
}   // namespace f4m_141dd5f40
