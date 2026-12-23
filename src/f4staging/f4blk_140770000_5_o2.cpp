// src/f4staging/f4blk_140770000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x140775010
namespace f4m_140775010 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_140775010(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_140775010(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 32);
}
}   // namespace f4m_140775010

// @f4 0x140775050
namespace f4m_140775050 {
extern const void* const DAT_142c49db8[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveScrapArrayFor4ByteEntries(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    entries->size = 0;
    const void* callback[] = {DAT_142c49db8, fields};
    if (FUN_141b10d50(entries, callback, capacity, 0x4) && count) {
        entries->size = count;
    }
}
}   // namespace f4m_140775050

// @f4 0x1407750b0
namespace f4m_1407750b0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vftable, addressed directly
// (the checker compares resolved addresses).
extern char DAT_142c49db8;

// Stand-ins (Q5 flagged until include/ has the classes).
struct Base1407750b0 {
    uint32_t size;          // +0x00
};

class Cls1407750b0 {
public:
    void* unk00;            // +0x00
    void* unk08;            // +0x08
    void* unk10;            // +0x10
    Base1407750b0 f18;      // +0x18

    void FUN_1407750b0(uint32_t a2, uint32_t a3);
};

struct FunctorF_1407750b0 {
    void* vtbl;
    void* owner;
};

extern bool FUN_141b10d50(Base1407750b0*, FunctorF_1407750b0*, uint32_t, uint32_t);

void Cls1407750b0::FUN_1407750b0(uint32_t a2, uint32_t a3)
{
    FunctorF_1407750b0 functor;
    functor.owner = this;
    f18.size = 0;
    functor.vtbl = &DAT_142c49db8;
    uint32_t m = a2 > a3 ? a2 : a3;
    bool ok = FUN_141b10d50(&f18, &functor, m, 0x18);
    if (ok && a3 != 0) {
        f18.size = a3;
    }
}
}   // namespace f4m_1407750b0

// @f4 0x140775110
namespace f4m_140775110 {
extern const void* const DAT_142c49db8[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveScrapArrayFor20ByteEntries(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    entries->size = 0;
    const void* callback[] = {DAT_142c49db8, fields};
    if (FUN_141b10d50(entries, callback, capacity, 0x20) && count) {
        entries->size = count;
    }
}
}   // namespace f4m_140775110

// @f4 0x1407751b0
namespace f4m_1407751b0 {
// addr: 0x1407751b0
// src: PC_PDB_2019 0x1407751b0
// src: public symbol name BSTArray<float, BSScrapArrayAllocator>::Insert

class BSScrapArrayAllocator;

// BSTArrayBase::InsertUninitialized
bool FUN_141b10e10(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& allocator, void* items, uint32_t capacity, uint32_t index, uint32_t itemSize);

struct FloatScrapArray_1407751b0
{
    bool FUN_1407751b0(uint32_t aiIndex, const float& aValue);

    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
    BSTArrayBase base;
};

bool FloatScrapArray_1407751b0::FUN_1407751b0(uint32_t aiIndex, const float& aValue)
{
    bool inserted = FUN_141b10e10(&base, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(reinterpret_cast<BSScrapArrayAllocator*>(this)), data, capacity, aiIndex, sizeof(float));
    if (inserted)
        new (&static_cast<float*>(data)[aiIndex]) float(aValue);
    return inserted;
}
}   // namespace f4m_1407751b0

// @f4 0x140775220
namespace f4m_140775220 {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// The engine's array whose storage comes from a scrap heap.  src: reasoned name
class ScrapArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void** items,
                   uint32_t capacity, uint32_t position, uint32_t itemSize);

bool FUN_140775220(ScrapArray* array, uint32_t position, void* const& entry)
{
    ScrapArrayAllocatorFunctor allocator(array);
    bool inserted = FUN_141b10e10(&array->base, allocator, static_cast<void**>(array->items),
                                  array->capacity, position, sizeof(void*));
    if (inserted)
    {
        void** slot = static_cast<void**>(array->items) + position;
        if (slot)
            *slot = entry;
    }
    return inserted;
}
}   // namespace f4m_140775220

// @f4 0x1407752a0
namespace f4m_1407752a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c49db8[];
void* FUN_14076df00(void*, int, int, void*);
unsigned char FUN_141b10e10(void*, void*, void*, int, int, int);

int FUN_1407752a0(Object* apArg1, int apArg2, void* apArg3)
{
    StackObj30 tmp;
    int value = apArg1->m10;
    void* value2 = apArg1->m8;
    tmp.m8 = apArg1;
    tmp.m0 = DAT_142c49db8;
    unsigned char result = FUN_141b10e10(&apArg1->m18, &tmp, value2, value, apArg2, 0x68);
    if (result != 0)
    {
        FUN_14076df00(apArg1, apArg2, 1, apArg3);
    }
    return result;
}
}   // namespace f4m_1407752a0

// @f4 0x140775330
namespace f4m_140775330 {
uint64_t FUN_141b10e10(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char DAT_142c49db8[];

uint64_t FUN_140775330(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c49db8);
    const uint64_t callResult1 = FUN_141b10e10((arg1 + 0x18), reinterpret_cast<uintptr_t>(&localState1), value2, value1, static_cast<uint32_t>(arg2), 4);
    return callResult1;
}
}   // namespace f4m_140775330

// @f4 0x140775370
namespace f4m_140775370 {
uint64_t FUN_141b10e10(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char DAT_142c49db8[];

uint64_t FUN_140775370(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c49db8);
    const uint64_t callResult1 = FUN_141b10e10((arg1 + 0x18), reinterpret_cast<uintptr_t>(&localState1), value2, value1, static_cast<uint32_t>(arg2), 8);
    return callResult1;
}
}   // namespace f4m_140775370

// @f4 0x1407753b0
namespace f4m_1407753b0 {
uint64_t FUN_141b10e10(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char DAT_142c49db8[];

uint64_t FUN_1407753b0(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c49db8);
    const uint64_t callResult1 = FUN_141b10e10((arg1 + 0x18), reinterpret_cast<uintptr_t>(&localState1), value2, value1, static_cast<uint32_t>(arg2), 0x68);
    return callResult1;
}
}   // namespace f4m_1407753b0

// @f4 0x1407753f0
namespace f4m_1407753f0 {
struct BSTTupleUInt64BSTSmartPointerPathingCellBSTSmartPointerIntrusiveRefCount;  // BSTTuple<unsigned___int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>>

// BSTArray<BSTTuple<unsigned___int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator>
struct BSTTupleUInt64BSTSmartPointerPathingCellBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleUInt64BSTSmartPointerPathingCellBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BSTTuple<unsigned___int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>>) */);
}
}   // namespace f4m_1407753f0

// @f4 0x140775420
namespace f4m_140775420 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_140775420()
{
}
}   // namespace f4m_140775420

// @f4 0x1407755b0
namespace f4m_1407755b0 {
struct Entry_1407755b0 {
    uint32_t key;
    uint8_t pad_key[12];
    Entry_1407755b0* next;
};

extern "C" Entry_1407755b0* FUN_141b13f70(void* alloc, size_t size, size_t align);
extern "C" void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" void FUN_140775b50(void* table, Entry_1407755b0* entries, uint32_t hash, Entry_1407755b0* src);
extern "C" void FUN_141b14580(void* alloc, void* ptr);

struct ScatterTable_1407755b0 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    void* sentinel;
    void* alloc;
    Entry_1407755b0* entries;
    void Rehash();
};

static inline Entry_1407755b0* AllocEntries_1407755b0(void* alloc, uint32_t n) {
    return FUN_141b13f70(alloc, sizeof(Entry_1407755b0) * n, 0x10);
}

// Doubles scatter table capacity, clears buckets, and re-inserts active entries.
// src: reasoned name
void ScatterTable_1407755b0::Rehash()
{
    uint32_t oldCap = capacity;
    Entry_1407755b0* oldEntries = entries;
    uint32_t newCap = oldCap ? oldCap * 2 : 8;
    Entry_1407755b0* newEntries = AllocEntries_1407755b0(alloc, newCap);
    capacity = newCap;
    freeCount = newCap;
    entries = newEntries;
    lastFree = newCap;
    if (newEntries != NULL && newCap != 0) {
        Entry_1407755b0* p = newEntries;
        uint32_t n = newCap;
        do {
            p->next = NULL;
            ++p;
            --n;
        } while (n != 0);
    }
    if (oldEntries != NULL) {
        Entry_1407755b0* cur = oldEntries;
        while (oldCap != 0) {
            --oldCap;
            if (cur->next != NULL) {
                uint32_t h;
                FUN_141b107a0(&h, cur->key, 0);
                FUN_140775b50(this, entries, h, cur);
            }
            ++cur;
        }
        FUN_141b14580(alloc, oldEntries);
    }
}
}   // namespace f4m_1407755b0

// @f4 0x140775680
namespace f4m_140775680 {
struct MemoryManager;
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

extern "C" MemoryManager DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct BSTScatterTable;
extern "C" void FUN_140775ca0(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable::Grow  // src: reasoned
    void Grow();
};

void BSTScatterTable::Grow() {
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
                FUN_140775ca0(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140775680

// @f4 0x140775810
namespace f4m_140775810 {
struct UnkTable_140775810
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_140775810
{
    uint64_t unk00;
    UnkTable_140775810 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_14076da00(UnkTable_140775810* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_140775810(UnkOwner_140775810* owner, uint64_t* key)
{
    UnkTable_140775810* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_14076da00(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_140775810

// @f4 0x140775860
namespace f4m_140775860 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_14076da00(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_140775860(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_14076da00(table, entries, count, key, &removed);
}
}   // namespace f4m_140775860

// @f4 0x140775880
namespace f4m_140775880 {
// A reference-counted object: vtable at +0, count at +8.  src: reasoned name
struct RefObject {
    void** vtable;     // 0x00
    long refCount;     // 0x08
};

// One 0x10-byte element: an unused word and a counted pointer.
// src: reasoned name
struct Element {
    uint8_t pad00[8];   // 0x00
    RefObject* object;  // 0x08
};

// The array: data at +0, capacity at +8, count at +0x10.
// src: reasoned name
struct Array {
    void* data;          // 0x00
    uint32_t capacity;   // 0x08
    uint32_t pad0c;      // 0x0c
    BSTArrayBase base;   // 0x10
};

// Destroys `count` elements at `first` and compacts the tail into the hole.
// src: reasoned name
void FUN_140775880(Array* self, uint32_t first, uint32_t count)
{
    uint32_t tail = self->base.size - first - count;
    uint32_t move = count;
    if (tail < count)
        move = tail;

    Element* element = &((Element*)self->data)[first];
    for (uint32_t i = 0; i < count; ++i) {
        RefObject* object = element[i].object;
        if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
            reinterpret_cast<void (*)(RefObject*, uint32_t)>(object->vtable[0])(object, 1);
    }

    self->base.MoveItems(self->data, first, self->base.size - move, move,
                         sizeof(Element));
    self->base.size -= count;
}
}   // namespace f4m_140775880

// @f4 0x140775940
namespace f4m_140775940 {
struct HashMap_140775940
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_14076da00(HashMap_140775940* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_140775940(HashMap_140775940* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_14076da00(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_140775940

// @f4 0x140775990
namespace f4m_140775990 {
struct PoolBlock_140775990
{
    void* items[32];
    PoolBlock_140775990* next;
};

struct BlockPool_140775990
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_140775990** tailLink;
    PoolBlock_140775990* current;
    PoolBlock_140775990* freeList;
    void** cursor;
    PoolBlock_140775990* first;
    uint32_t count;
};

void* FUN_141b138a0(BlockPool_140775990* pool, size_t size);

void** FUN_140775990(BlockPool_140775990* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_140775990* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_140775990*)FUN_141b138a0(pool, sizeof(PoolBlock_140775990));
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
}   // namespace f4m_140775990

// @f4 0x140775a70
namespace f4m_140775a70 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140775a70(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140775a70(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 24);
}
}   // namespace f4m_140775a70

// @f4 0x140775ab0
namespace f4m_140775ab0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140775ab0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140775ab0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 24);
}
}   // namespace f4m_140775ab0

// @f4 0x140775af0
namespace f4m_140775af0 {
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
    void FUN_140775af0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140775af0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 104);
}
}   // namespace f4m_140775af0

// @f4 0x140775b50
namespace f4m_140775b50 {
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

extern ScatterEntry* FUN_140774da0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_140775b50(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_140774da0(table, entries);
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
}   // namespace f4m_140775b50

// @f4 0x140775ca0
namespace f4m_140775ca0 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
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

extern HashEntry* FUN_140774e00(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_140775ca0(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_140774e00(table, entries);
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
}   // namespace f4m_140775ca0

// @f4 0x140775df0
namespace f4m_140775df0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140775df0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_140771a60(HashMap_140775df0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_1407755b0(HashMap_140775df0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_140775df0(HashMap_140775df0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_140771a60(map, map->entries, hash, key, value, &existed))
    {
        FUN_1407755b0(map);
    }
}
}   // namespace f4m_140775df0

// @f4 0x140775e80
namespace f4m_140775e80 {
struct HashMap_140775e80
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140771c20(HashMap_140775e80* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140775680(HashMap_140775e80* map);

void FUN_140775e80(HashMap_140775e80* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140771c20(map, map->entries, keyHash, key, value, &result))
        FUN_140775680(map);
}
}   // namespace f4m_140775e80
