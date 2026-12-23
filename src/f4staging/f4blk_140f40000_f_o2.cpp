// src/f4staging/f4blk_140f40000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include <float.h>
#include "Setting.h"

// @f4 0x140f4f000
namespace f4m_140f4f000 {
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

// Heap object holding a non-owning pointer at 0x10.
struct PointerHolder
{
    void* vtable;
    uint64_t unk08;
    void* target;  // 0x10

    PointerHolder* FUN_140f4f000(uint32_t flags);
};

// Deleting destructor: clears the pointer and frees the object when asked to.
PointerHolder* PointerHolder::FUN_140f4f000(uint32_t flags)
{
    target = 0;
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_140f4f000

// @f4 0x140f4f050
namespace f4m_140f4f050 {
struct MenuShaderTarget;
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_142501090(MenuShaderTarget* target);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

MenuShaderTarget* FUN_140f4f050(MenuShaderTarget* target, uint32_t flags)
{
    FUN_142501090(target);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, target, false);
    }
    return target;
}
}   // namespace f4m_140f4f050

// @f4 0x140f4f0b0
namespace f4m_140f4f0b0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b10fc0(void* object);
void FUN_141b11250(void* object);
void FUN_141b0f450(void* context, void* kind);
void FUN_141b0f2e0(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* FUN_140f4f0b0(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    FUN_141b10fc0(&object->size);
    FUN_141b11250(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140f4f0b0

// @f4 0x140f4f130
namespace f4m_140f4f130 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// StaticAvoidNodeManager (src: RTTI)
struct StaticAvoidNodeManager {
    const void* const* vtable;
    const void* const* vtable08;
    char unknown10[0x10];
    char member20[8];
};

// src: RTTI vtable ??_7?$BSTEventSink@UCellAttachDetachEvent@@@@6B@
extern const void* const DAT_142cff5b8[];
// src: RTTI vtable ??_7StaticAvoidNodeManager@@6B@
extern const void* const DAT_142d49f78[];
// src: RTTI vtable ??_7StaticAvoidNodeManager@@6B?$BSTSingletonExplicit@VIStaticAvoidNodeManager@@@@@
extern const void* const DAT_142d49fa0[];
extern void* DAT_145a5cd60;
void FUN_140f4ed60(void* object);
void FUN_142501090(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the StaticAvoidNodeManager vtable)
StaticAvoidNodeManager* StaticAvoidNodeManager_ScalarDeletingDestructor(StaticAvoidNodeManager* object, uint32_t flags)
{
    object->vtable = DAT_142d49f78;
    object->vtable08 = DAT_142d49fa0;
    FUN_140f4ed60(object->member20);
    DAT_145a5cd60 = 0;
    object->vtable08 = DAT_142cff5b8;
    FUN_142501090(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140f4f130

// @f4 0x140f4f1c0
namespace f4m_140f4f1c0 {
// StaticAvoidNode
struct StaticAvoidNode {
    StaticAvoidNode(const StaticAvoidNode& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
        value3 = other.value3;
        value4 = other.value4;
    }

    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
    uint32_t value4;
};
class ScrapHeap;

// BSTArray<StaticAvoidNode, BSScrapArrayAllocator>
struct StaticAvoidNodeArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const StaticAvoidNode& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t StaticAvoidNodeArrayScrap::Add(const StaticAvoidNode& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(StaticAvoidNode));
    if (index != (uint32_t)-1) {
        new (&static_cast<StaticAvoidNode*>(data)[index]) StaticAvoidNode(item);
    }
    return index;
}
}   // namespace f4m_140f4f1c0

// @f4 0x140f4f250
namespace f4m_140f4f250 {
struct ArrayRecord
{
    uint32_t key;
    uint32_t value;
    uint32_t flags;
    uint32_t firstIndex;
    uint32_t lastIndex;
};

struct RecordArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase count;

    uint32_t FUN_140f4f250(const ArrayRecord& record);
};

uint32_t RecordArray::FUN_140f4f250(const ArrayRecord& record)
{
    const uint32_t capacity = storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&storage);
    const uint32_t index = count.AddUninitialized(functor, capacity, sizeof(ArrayRecord));
    if (index != uint32_t(-1)) {
        ArrayRecord* slot = static_cast<ArrayRecord*>(storage.data) + index;
        if (slot) {
            slot->key = record.key;
            slot->value = record.value;
            slot->flags = record.flags;
            slot->firstIndex = record.firstIndex;
            slot->lastIndex = record.lastIndex;
        }
    }
    return index;
}
}   // namespace f4m_140f4f250

// @f4 0x140f4f2d0
namespace f4m_140f4f2d0 {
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
    uint32_t FUN_140f4f2d0();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_140f4f2d0()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 20);
}
}   // namespace f4m_140f4f2d0

// @f4 0x140f4f310
namespace f4m_140f4f310 {
struct StaticAvoidNode;  // StaticAvoidNode

// BSTArray<StaticAvoidNode, BSTArrayHeapAllocator>
struct StaticAvoidNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t StaticAvoidNodeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 20  /* sizeof(StaticAvoidNode) */);
}
}   // namespace f4m_140f4f310

// @f4 0x140f4f350
namespace f4m_140f4f350 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140f4f350(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140f4f350

// @f4 0x140f4f420
namespace f4m_140f4f420 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140f4f420(bool enable);
};

void NiCamera::FUN_140f4f420(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140f4f420

// @f4 0x140f4f450
namespace f4m_140f4f450 {
struct StaticAvoidNode;  // StaticAvoidNode

// BSTArray<StaticAvoidNode, BSTArrayHeapAllocator>
struct StaticAvoidNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void StaticAvoidNodeArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140f4f450

// @f4 0x140f4f4e0
namespace f4m_140f4f4e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140f4f4e0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140f4f4e0

// @f4 0x140f4f5e0
namespace f4m_140f4f5e0 {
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

    TableEntry* FUN_140f4f5e0(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140f4f5e0(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_140f4f5e0

// @f4 0x140f4f660
namespace f4m_140f4f660 {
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

bool FUN_140f4f660(HashTable *table, const void **key, uint64_t *out)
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
}   // namespace f4m_140f4f660

// @f4 0x140f4f700
namespace f4m_140f4f700 {
// BSTScatterTableEntry<BSNavmeshInfo*, StaticAvoidNodeArray*>: one slot of the hash table.
struct BSNavmeshInfoStaticAvoidNodeArrayEntry {
    void* key;
    void* value;
    BSNavmeshInfoStaticAvoidNodeArrayEntry* next;
};

// BSTScatterTableKernel for keys BSNavmeshInfo* and values StaticAvoidNodeArray*: the counts of a hash table.
struct BSNavmeshInfoStaticAvoidNodeArrayEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSNavmeshInfoStaticAvoidNodeArrayEntry* GetNewEntry(BSNavmeshInfoStaticAvoidNodeArrayEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSNavmeshInfoStaticAvoidNodeArrayEntry* BSNavmeshInfoStaticAvoidNodeArrayEntryKernel::GetNewEntry(BSNavmeshInfoStaticAvoidNodeArrayEntry* entries)
{
    BSNavmeshInfoStaticAvoidNodeArrayEntry* entry = nullptr;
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
}   // namespace f4m_140f4f700

// @f4 0x140f4f7a0
namespace f4m_140f4f7a0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_140f4f7a0(Context* context, Key** key)
{
    Handle handle;
    FUN_141b10830(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_140f4f7a0

// @f4 0x140f4f830
namespace f4m_140f4f830 {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize14(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(reinterpret_cast<BSTArrayHeapAllocator*>(array)->data, dest, source, count, 0x14);
}
}   // namespace f4m_140f4f830

// @f4 0x140f4f860
namespace f4m_140f4f860 {
// Does nothing (an empty override or callback).
void FUN_140f4f860()
{
}
}   // namespace f4m_140f4f860

// @f4 0x140f4f870
namespace f4m_140f4f870 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
int FUN_140f4f870(const UnknownRecord* record)
{
    return record->unk10;
}
}   // namespace f4m_140f4f870

// @f4 0x140f4f880
namespace f4m_140f4f880 {
extern char DAT_14379ae80;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140f4f880() const;
};

const void* BGSProcedureRangeExecState::FUN_140f4f880() const
{
    return &DAT_14379ae80;
}
}   // namespace f4m_140f4f880

// @f4 0x140f4f890
namespace f4m_140f4f890 {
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
extern "C" void FUN_140f4fb40(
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
    void FUN_140f4f890();
};

void BSTScatterTable::FUN_140f4f890() {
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
                FUN_140f4fb40(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140f4f890

// @f4 0x140f4f9a0
namespace f4m_140f4f9a0 {
void FUN_140f4f9a0(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x0) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x0), index, index + count, base->size - index - count, 0x14);
        base->size -= count;
    }
}
}   // namespace f4m_140f4f9a0

// @f4 0x140f4fa00
namespace f4m_140f4fa00 {
// FUN_140f4fa00: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_140f4fa00
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140f4dfb0(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_140f4fa00
{
	void*           vtbl;   // 00
	Table_140f4fa00 table;  // 08

	void FUN_140f4fa00(void* const& a_key, void* a_value);
};
void Owner_140f4fa00::FUN_140f4fa00(void* const& a_key, void* a_value)
{
	Table_140f4fa00* t = &table;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_140f4dfb0(t->entries, hash, a_key, value);
}
}   // namespace f4m_140f4fa00

// @f4 0x140f4fa60
namespace f4m_140f4fa60 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_140f4dfb0(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_140f4fa60(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_140f4dfb0(a, b, c, d, &value);
}
}   // namespace f4m_140f4fa60

// @f4 0x140f4fa90
namespace f4m_140f4fa90 {
// The lookup owner keeps its bucket table at offset 0x20.  src: reasoned name
struct LookupOwner {
    void* owner;
    uint64_t generation;
    uint64_t reserved;
    uint64_t checksum;
    void* table;
};

// Hashes the key into the 32-bit value written through out.  src: modding community
void FUN_141b10830(uint32_t* out, const void* key, int flags, uint64_t seed);

// One table operation using the precomputed hash and an in/out result slot.  src: reasoned name
void FUN_140f4dfb0(LookupOwner* self, void* table, uint32_t hash, const void* key, uint64_t* slot);

// Hash the key, then run one table operation with the hash and caller-supplied slot.
// src: reasoned name (no RTTI or string binds this address, Q9)
void FUN_140f4fa90(LookupOwner* self, const void** key, uint64_t initial, uint64_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0, seed);

    uint64_t slot = initial;
    FUN_140f4dfb0(self, self->table, hash, key, &slot);
}
}   // namespace f4m_140f4fa90

// @f4 0x140f4faf0
namespace f4m_140f4faf0 {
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
    void FUN_140f4faf0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140f4faf0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 20);
}
}   // namespace f4m_140f4faf0

// @f4 0x140f4fb40
namespace f4m_140f4fb40 {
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

extern ScatterEntry* FUN_140f4f700(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_140f4fb40(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_140f4f700(table, entries);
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
}   // namespace f4m_140f4fb40

// @f4 0x140f4fc90
namespace f4m_140f4fc90 {
struct HashMap_140f4fc90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140f4e810(HashMap_140f4fc90* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140f4f890(HashMap_140f4fc90* map);

void FUN_140f4fc90(HashMap_140f4fc90* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140f4e810(map, map->entries, keyHash, key, value, &result))
        FUN_140f4f890(map);
}
}   // namespace f4m_140f4fc90

// @f4 0x140f4fd20
namespace f4m_140f4fd20 {
struct StaticAvoidNode;  // StaticAvoidNode
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b112d0(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11360(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<StaticAvoidNode, BSScrapArrayAllocator>
struct StaticAvoidNodeArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool StaticAvoidNodeArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b112d0(this, newSize, 20  /* sizeof(StaticAvoidNode) */);
        } else {
            result = FUN_141b11360(this, newSize, size, 0, 0, 20  /* sizeof(StaticAvoidNode) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140f4fd20

// @f4 0x140f4fea0
namespace f4m_140f4fea0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f4fea0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f4fea0

// @f4 0x140f4fef0
namespace f4m_140f4fef0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140f4fef0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140f4fef0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140f4fef0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140f4fef0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140f4fef0(void* context, Entry140f4fef0** item)
{
    EntryManager140f4fef0* manager = DAT_1458cd0a0;
    Entry140f4fef0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140f4fef0

// @f4 0x140f4ff40
namespace f4m_140f4ff40 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern void FUN_141b10d00(BSTArrayBase*);
struct ConstructedHeapAllocator : BSTArrayHeapAllocator { ConstructedHeapAllocator() { FUN_141b10fd0(this); } };
struct ConstructedArrayBase : BSTArrayBase { ConstructedArrayBase() { FUN_141b10d00(this); } };
struct CrimeWitnessArray : ConstructedHeapAllocator, ConstructedArrayBase {};
struct ActorHandle
{
    unsigned int value;
    ActorHandle() : value(0) {}
};
class BSReadWriteLock
{
    unsigned int uiWriterThread;
    volatile unsigned int uiLock;
public:
    BSReadWriteLock();
};
struct AITimeStamp
{
    float m_time;
    AITimeStamp() : m_time(-FLT_MAX) {}
};
class Calendar { public: unsigned int GetDaysPassed() const; };
extern Calendar* DAT_1458d0ac0;
class Crime
{
public:
    unsigned int iRefCount;
    int ecrime;
    ActorHandle hCrimetarget, hCriminal;
    bool breported;
    void* pObjectStolen;
    unsigned int iNumberstolen;
    CrimeWitnessArray pActorsknowofCrime;
    void* pOwnership;
    unsigned int iCrimeNumber;
    bool bguardrespond;
    unsigned int iCrimeStamp;
    AITimeStamp fCrimeTimeStamp;
    unsigned int iCrimeGoldAdded;
    void* pCrimeFaction;
    bool bCanNotRemove;
    unsigned short iNumberComments;
    unsigned int iValue;
    float fWeight;
    bool bProcessed;
    unsigned int iCrimeDay;
    BSReadWriteLock Lock;
    Crime();
};
// src: PC_PDB_2019 0x140f4ff40
Crime::Crime() : Lock(BSReadWriteLock())
{
    iRefCount = 0;
    ecrime = -1;
    hCrimetarget.value = hCriminal.value = 0;
    breported = false;
    pObjectStolen = 0;
    iNumberstolen = 0;
    pOwnership = 0;
    iCrimeNumber = 0;
    iCrimeStamp = 0;
    fCrimeTimeStamp.m_time = -FLT_MAX;
    bguardrespond = false;
    iCrimeGoldAdded = 0;
    pCrimeFaction = 0;
    bCanNotRemove = false;
    iNumberComments = 0;
    iValue = 1;
    fWeight = 0.0f;
    bProcessed = false;
    iCrimeDay = DAT_1458d0ac0->GetDaysPassed();
}
}   // namespace f4m_140f4ff40

// @f4 0x140f4fff0
namespace f4m_140f4fff0 {
// The handle value types.  src: PC_PDB_2019 (BSPointerHandle<T,BSUntypedPointerHandle<21,5> >, 4 bytes)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& aRhs) : Handle(aRhs) {}
};

class TESObjectREFR;
class Actor;
class TESFaction;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
class TESFile;
struct TESFileContainer {
    TESFile** files;
};
// src: PC_PDB_2019 (layout)
class TESForm : public BaseFormComponent {
public:
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class TESBoundObject : public TESForm {
};

// Form type 0x2D: an actor base (NPC_).  src: modding community (form type list)
enum { FORM_TYPE_NPC = 0x2D };

// Instance data of an object; virtual names are from the modding community.
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    virtual void* GetKeywordData() const;
    virtual void DeleteKeywordData();
    virtual void CreateKeywordData();
    virtual void* GetBlockBashData() const;
    virtual void DeleteBlockBashData();
    virtual void CreateBlockBashData();
    virtual void* GetEnchantmentArray() const;
    virtual void DeleteEnchantmentArray();
    virtual void CreateEnchantmentArray();
    virtual void* GetMaterialSwapArray() const;
    virtual void DeleteMaterialSwapArray();
    virtual void CreateMaterialSwapArray();
    virtual float GetWeight() const;
    virtual int GetValue() const;
};

template <class T> class BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

// src: PC_PDB_2019 (layout)
class BGSObjectInstance {
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

class TESValueForm {
public:
    static int GetFormValue(const TESForm* apForm, const TBO_InstanceData* apInstanceData);
};
class TESWeightForm {
public:
    static float GetFormWeight(const TESForm* apForm, const TBO_InstanceData* apInstanceData);
};

enum CALENDAR_MONTH : int;
class Calendar {
public:
    static Calendar* pinstanceS;   // DAT_1458d0ac0

    unsigned int GetYear() const;
    CALENDAR_MONTH GetMonth() const;
    unsigned int GetDaysPassed() const;
};
// The day of the month (reasoned: not in the symbols; reads the day global, 17 by default).
char FUN_140d1dac0(const Calendar* apCalendar);
extern Calendar* DAT_1458d0ac0;   // Calendar::pinstanceS

// src: PC_PDB_2019 (name only); the field is reasoned: the next crime number.
class ProcessLists {
public:
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    unsigned int iCrimeNumber;   // name is a guess
};
extern ProcessLists* DAT_1458cee98;   // ProcessLists::pinstanceS

// The current game time (placeholder name).
extern float DAT_145ac7a08;

extern SettingT<GameSettingCollection> iCrimeGoldStealHorse;

// src: PC_PDB_2019 (BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator>); the allocator and the count are
// modelled as members (the constructors are not in the shared header yet).
void FUN_141b10fd0(BSTArrayHeapAllocator*);
void FUN_141b10d00(BSTArrayBase*);
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    BSTArray()
    {
        FUN_141b10fd0(&kAllocator);
        FUN_141b10d00(&kBase);
    }

    Allocator kAllocator;
    BSTArrayBase kBase;
};

// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes; the field names are reasoned).
class BSReadWriteLock {
public:
    BSReadWriteLock();

    uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

// src: PC_PDB_2019 (AITimeStamp, 4 bytes)
class AITimeStamp {
public:
    AITimeStamp() : fTime(-FLT_MAX) {}

    float fTime;   // name is a guess
};

namespace PackageNS {
enum CRIME_TYPE : int;
}

// src: PC_PDB_2019 (layout and names)
class Crime {
public:
    Crime(PackageNS::CRIME_TYPE aeCrime, BSPointerHandle<TESObjectREFR> ahTarget, BSPointerHandle<Actor> ahActor,
          BGSObjectInstance* apObject, int ainumb, TESForm* apownership);

    unsigned int iRefCount;
    PackageNS::CRIME_TYPE ecrime;
    BSPointerHandle<TESObjectREFR> hCrimetarget;
    BSPointerHandle<Actor> hCriminal;
    bool breported;
    TESBoundObject* pObjectStolen;
    unsigned int iNumberstolen;
    BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator> pActorsknowofCrime;
    TESForm* pOwnership;
    unsigned int iCrimeNumber;
    bool bguardrespond;
    unsigned int iCrimeStamp;
    AITimeStamp fCrimeTimeStamp;
    unsigned int iCrimeGoldAdded;
    TESFaction* pCrimeFaction;
    bool bCanNotRemove;
    unsigned short iNumberComments;
    unsigned int iValue;
    float fWeight;
    bool bProcessed;
    unsigned int iCrimeDay;
    BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x140f4fff0
Crime::Crime(PackageNS::CRIME_TYPE aeCrime, BSPointerHandle<TESObjectREFR> ahTarget, BSPointerHandle<Actor> ahActor,
             BGSObjectInstance* apObject, int ainumb, TESForm* apownership)
{
    ecrime = aeCrime;
    iRefCount = 0;
    hCriminal = ahActor;
    hCrimetarget = ahTarget;
    breported = false;
    if (apObject) {
        pObjectStolen = static_cast<TESBoundObject*>(apObject->pObject);
    } else {
        pObjectStolen = 0;
    }
    iNumberstolen = ainumb;
    pOwnership = apownership;
    unsigned int uiNumber = DAT_1458cee98->iCrimeNumber++;
    iCrimeNumber = uiNumber;
    bguardrespond = false;
    iCrimeGoldAdded = 0;
    pCrimeFaction = 0;
    Calendar* pCalendar = DAT_1458d0ac0;
    unsigned int uiYear = pCalendar->GetYear();
    char cDay = FUN_140d1dac0(pCalendar);
    iCrimeStamp = ((uiYear << 4 | pCalendar->GetMonth()) << 9) | cDay;
    fCrimeTimeStamp.fTime = DAT_145ac7a08;
    bCanNotRemove = false;
    iNumberComments = 0;
    if (pObjectStolen) {
        if (pObjectStolen->cFormType == FORM_TYPE_NPC) {
            iValue = iCrimeGoldStealHorse.uValue.i;
        } else {
            if (apObject && apObject->spInstanceData.pPtr) {
                iValue = apObject->spInstanceData.pPtr->GetValue() * iNumberstolen;
                fWeight = apObject->spInstanceData.pPtr->GetWeight() * iNumberstolen;
            } else {
                iValue = TESValueForm::GetFormValue(pObjectStolen, 0) * iNumberstolen;
                fWeight = TESWeightForm::GetFormWeight(pObjectStolen, 0) * iNumberstolen;
            }
        }
    } else {
        iValue = 1;
        fWeight = 0.0f;
    }
    bProcessed = false;
    iCrimeDay = DAT_1458d0ac0->GetDaysPassed();
}
}   // namespace f4m_140f4fff0
