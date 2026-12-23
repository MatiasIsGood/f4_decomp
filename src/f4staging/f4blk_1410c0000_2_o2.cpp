// src/f4staging/f4blk_1410c0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <stdint.h>

// @f4 0x1410c2010
namespace f4m_1410c2010 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void FUN_1410c2bd0(TableEntry* entry, void** value);
void FUN_141b41e60(TableEntry* entry);
void FUN_141b0f450(MemoryPool* pool, int* initState);
void FUN_141b0f2e0(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void FUN_1410c2010(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                FUN_1410c2bd0(entry, &entry->value);
                entry->next = NULL;
                FUN_141b41e60(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_1410c2010

// @f4 0x1410c2170
namespace f4m_1410c2170 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_1410c2170(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1410c2170

// @f4 0x1410c2250
namespace f4m_1410c2250 {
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

void* FUN_1410c2250(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1410c2250

// @f4 0x1410c22a0
namespace f4m_1410c22a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_1410c22a0(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1410c22a0

// @f4 0x1410c2310
namespace f4m_1410c2310 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t FUN_1410c2310(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_1410c2310

// @f4 0x1410c2370
namespace f4m_1410c2370 {
struct CombatBehaviorThread;  // CombatBehaviorThread

// BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator>
struct CombatBehaviorThreadPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(CombatBehaviorThread* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t CombatBehaviorThreadPtrArray::Add(CombatBehaviorThread* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(CombatBehaviorThread*));
    if (index != (uint32_t)-1) {
        new (&static_cast<CombatBehaviorThread**>(data)[index]) CombatBehaviorThread*(item);
    }
    return index;
}
}   // namespace f4m_1410c2370

// @f4 0x1410c23d0
namespace f4m_1410c23d0 {
struct CombatBehaviorThread;  // CombatBehaviorThread
class ScrapHeap;

// BSTArray<CombatBehaviorThread*, BSScrapArrayAllocator>
struct CombatBehaviorThreadPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatBehaviorThreadPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CombatBehaviorThread*));
}
}   // namespace f4m_1410c23d0

// @f4 0x1410c2410
namespace f4m_1410c2410 {
struct CombatBehaviorThread;  // CombatBehaviorThread

// BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator>
struct CombatBehaviorThreadPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatBehaviorThreadPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CombatBehaviorThread*));
}
}   // namespace f4m_1410c2410

// @f4 0x1410c2450
namespace f4m_1410c2450 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1410c2450(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1410c2450

// @f4 0x1410c2500
namespace f4m_1410c2500 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1410c2500(bool enable);
};

void NiCamera::FUN_1410c2500(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1410c2500

// @f4 0x1410c2530
namespace f4m_1410c2530 {
struct CombatBehaviorThread;  // CombatBehaviorThread

// BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator>
struct CombatBehaviorThreadPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatBehaviorThreadPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1410c2530

// @f4 0x1410c2590
namespace f4m_1410c2590 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_14060ee40 {
    void* data;
};

struct Target_14060ee40 {
    BSFixedString_14060ee40 str;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_1410c2590(Target_14060ee40* self, uint64_t a2, const void* a3, const uint64_t* a4)
{
    if (self == nullptr) {
        return;
    }
    FUN_141b41d70(&self->str, a3);
    uint64_t v = *a4;
    self->unk10 = a2;
    self->unk08 = v;
}
}   // namespace f4m_1410c2590

// @f4 0x1410c25e0
namespace f4m_1410c25e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1410c25e0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1410c25e0

// @f4 0x1410c26e0
namespace f4m_1410c26e0 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_1410c26e0(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1410c26e0(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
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
}   // namespace f4m_1410c26e0

// @f4 0x1410c2740
namespace f4m_1410c2740 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t state;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    TableEntry* sentinel;

    TableEntry* FUN_1410c2740(TableEntry* entries, uint32_t hash, void* const& key);
};

TableEntry* EntryTable::FUN_1410c2740(TableEntry* entries, uint32_t hash, void* const& key)
{
    TableEntry* found = 0;
    if (entries)
    {
        TableEntry* entry = entries + (size_t(capacity - 1) & hash);
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return found;
}
}   // namespace f4m_1410c2740

// @f4 0x1410c27a0
namespace f4m_1410c27a0 {
void FUN_141b107a0(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_1410c27a0
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_1410c27a0* next;
};

struct HashMap_1410c27a0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_1410c27a0* sentinel;
    uint64_t unk18;
    HashMapEntry_1410c27a0* entries;
};

bool FUN_1410c27a0(const HashMap_1410c27a0* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, a_key, 0);

    const HashMapEntry_1410c27a0* found = 0;
    if (a_map->entries) {
        const HashMapEntry_1410c27a0* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_1410c27a0

// @f4 0x1410c2830
namespace f4m_1410c2830 {
struct Key;
struct Value;

struct Entry
{
    const Key* key;
    Value* value;
    Entry* next;
};

struct EntryTable
{
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    void Find(Entry*& found, Entry* buckets, uint32_t hash, const Key* const& key) const
    {
        found = 0;
        if (buckets)
        {
            Entry* entry = buckets + (size_t(capacity - 1) & size_t(hash));
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != chainEnd);
            }
        }
    }
};

void FUN_141b10830(uint32_t* hash, const Key* key, uint32_t seed);

bool FUN_1410c2830(const EntryTable* table, const Key* const& key, Value*& value)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    Entry* entry;
    table->Find(entry, table->entries, hash, key);
    bool found = entry != 0;
    if (found)
        value = entry->value;
    return found;
}
}   // namespace f4m_1410c2830

// @f4 0x1410c28e0
namespace f4m_1410c28e0 {
// BSTScatterTableEntry<uint, CombatBehaviorThread*>: one slot of the hash table.
struct UintCombatBehaviorThreadEntry {
    uint32_t key;
    void* value;
    UintCombatBehaviorThreadEntry* next;
};

// BSTScatterTableKernel for keys uint and values CombatBehaviorThread*: the counts of a hash table.
struct UintCombatBehaviorThreadEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintCombatBehaviorThreadEntry* GetNewEntry(UintCombatBehaviorThreadEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintCombatBehaviorThreadEntry* UintCombatBehaviorThreadEntryKernel::GetNewEntry(UintCombatBehaviorThreadEntry* entries)
{
    UintCombatBehaviorThreadEntry* entry = nullptr;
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
}   // namespace f4m_1410c28e0

// @f4 0x1410c2940
namespace f4m_1410c2940 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t entryCount;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;

    ScatterEntry* FUN_1410c2940(ScatterEntry* entries);
};

ScatterEntry* ScatterTable::FUN_1410c2940(ScatterEntry* entries)
{
    ScatterEntry* entry = 0;
    if (freeCount)
    {
        const uint32_t mask = capacity - 1;
        do
        {
            freeHint = (freeHint - 1) & mask;
            ScatterEntry* candidate = &entries[freeHint];
            if (!candidate->next)
            {
                entry = candidate;
            }
        }
        while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1410c2940

// @f4 0x1410c2a60
namespace f4m_1410c2a60 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_1410c2a60(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_1410c2a60(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 8);
}
}   // namespace f4m_1410c2a60

// @f4 0x1410c2ae0
namespace f4m_1410c2ae0 {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool FUN_1410c2ae0(ItemArray* array, uint32_t index, void* const* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = FUN_141b10e10(&array->base, functor, array->allocator.data, array->allocator.capacity, index, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + index;
        if (element != nullptr) {
            *element = *value;
        }
    }
    return grown;
}
}   // namespace f4m_1410c2ae0

// @f4 0x1410c2b50
namespace f4m_1410c2b50 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1410c2b50(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_1410c2b50(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_1410c2b50

// @f4 0x1410c2b90
namespace f4m_1410c2b90 {
struct CombatBehaviorThread;  // CombatBehaviorThread

// BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator>
struct CombatBehaviorThreadPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void CombatBehaviorThreadPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(CombatBehaviorThread*));
}
}   // namespace f4m_1410c2b90

// @f4 0x1410c2bc0
namespace f4m_1410c2bc0 {
// Does nothing (an empty override or callback).
void FUN_1410c2bc0()
{
}
}   // namespace f4m_1410c2bc0

// @f4 0x1410c2bd0
namespace f4m_1410c2bd0 {
// Does nothing (an empty override or callback).
void FUN_1410c2bd0()
{
}
}   // namespace f4m_1410c2bd0

// @f4 0x1410c2be0
namespace f4m_1410c2be0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_1410c2be0(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1410c2be0

// @f4 0x1410c2bf0
namespace f4m_1410c2bf0 {
struct Object {
    uint8_t pad0[0x168];
    uint32_t flags;
    uint32_t pad2;
    void* inlineData;
};

void* FUN_1410c2bf0(Object* obj, uint32_t index)
{
    void** base;
    if (obj->flags & 0x80000000) {
        base = &obj->inlineData;
    } else {
        base = (void**)obj->inlineData;
    }
    return base[index];
}
}   // namespace f4m_1410c2bf0

// @f4 0x1410c2c20
namespace f4m_1410c2c20 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    long long unk178;
    long long unk180;
    long long unk188;
    unsigned int unk190;
};

unsigned int FUN_1410c2c20(C* self)
{
    return self->unk190;
}
}   // namespace f4m_1410c2c20

// @f4 0x1410c2c30
namespace f4m_1410c2c30 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* FUN_1410c2c30(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_1410c2c30

// @f4 0x1410c2c40
namespace f4m_1410c2c40 {
void* FUN_1410c2c40(void* value)
{
    return value;
}
}   // namespace f4m_1410c2c40

// @f4 0x1410c2c50
namespace f4m_1410c2c50 {
void* FUN_1410c2c50(void* value)
{
    return value;
}
}   // namespace f4m_1410c2c50

// @f4 0x1410c2c60
namespace f4m_1410c2c60 {
void* FUN_1410c2c60(void* value)
{
    return value;
}
}   // namespace f4m_1410c2c60

// @f4 0x1410c2c70
namespace f4m_1410c2c70 {
void* FUN_1410c2c70(void* value)
{
    return value;
}
}   // namespace f4m_1410c2c70

// @f4 0x1410c2c80
namespace f4m_1410c2c80 {
// FUN_1410c2c80: qword getter at far offset 0x140.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long FUN_1410c2c80(void* self) { return *(long long*)((char*)self + 0x140); }
}   // namespace f4m_1410c2c80

// @f4 0x1410c2c90
namespace f4m_1410c2c90 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_1410c2c90(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_1410c2c90

// @f4 0x1410c2ca0
namespace f4m_1410c2ca0 {
struct Record_1410c2ca0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_1410c2ca0(const Record_1410c2ca0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1410c2ca0

// @f4 0x1410c2cb0
namespace f4m_1410c2cb0 {
extern char DAT_1437cd2b0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1410c2cb0() const;
};

const void* BGSProcedureRangeExecState::FUN_1410c2cb0() const
{
    return &DAT_1437cd2b0;
}
}   // namespace f4m_1410c2cb0

// @f4 0x1410c2cc0
namespace f4m_1410c2cc0 {
extern char DAT_1437cd2b4;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1410c2cc0() const;
};

const void* BGSProcedureRangeExecState::FUN_1410c2cc0() const
{
    return &DAT_1437cd2b4;
}
}   // namespace f4m_1410c2cc0

// @f4 0x1410c2cd0
namespace f4m_1410c2cd0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    unsigned char pad150;
    unsigned char pad151;
    unsigned char pad152;
    unsigned char pad153;
    unsigned int unk154;
};

unsigned int FUN_1410c2cd0(C* self)
{
    return self->unk154;
}
}   // namespace f4m_1410c2cd0

// @f4 0x1410c2ce0
namespace f4m_1410c2ce0 {
extern __declspec(thread) uint64_t DAT_146a8c8f0;

bool FUN_1410c2ce0()
{
    const uint64_t value261 = DAT_146a8c8f0;
    return value261 != static_cast<uint64_t>(0);
}
}   // namespace f4m_1410c2ce0

// @f4 0x1410c2d10
namespace f4m_1410c2d10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1410c2d10(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1410c2d10

// @f4 0x1410c2d20
namespace f4m_1410c2d20 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1410c2d20(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1410c2d20

// @f4 0x1410c2d30
namespace f4m_1410c2d30 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1410c2d30(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1410c2d30

// @f4 0x1410c2d40
namespace f4m_1410c2d40 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1410c2d40(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1410c2d40

// @f4 0x1410c2d50
namespace f4m_1410c2d50 {
struct Entry_1410c2d50 {
    uint32_t key;
    uint8_t pad_key[12];
    Entry_1410c2d50* next;
};

extern "C" Entry_1410c2d50* FUN_141b13f70(void* alloc, size_t size, size_t align);
extern "C" void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" void FUN_1410c30c0(void* table, Entry_1410c2d50* entries, uint32_t hash, Entry_1410c2d50* src);
extern "C" void FUN_141b14580(void* alloc, void* ptr);

struct ScatterTable_1410c2d50 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    void* sentinel;
    void* alloc;
    Entry_1410c2d50* entries;
    void Rehash();
};

static inline Entry_1410c2d50* AllocEntries_1410c2d50(void* alloc, uint32_t n) {
    return FUN_141b13f70(alloc, sizeof(Entry_1410c2d50) * n, 0x10);
}

// Doubles scatter table capacity, clears buckets, and re-inserts active entries.
// src: reasoned name
void ScatterTable_1410c2d50::Rehash()
{
    uint32_t oldCap = capacity;
    Entry_1410c2d50* oldEntries = entries;
    uint32_t newCap = oldCap ? oldCap * 2 : 8;
    Entry_1410c2d50* newEntries = AllocEntries_1410c2d50(alloc, newCap);
    capacity = newCap;
    freeCount = newCap;
    entries = newEntries;
    lastFree = newCap;
    if (newEntries != NULL && newCap != 0) {
        Entry_1410c2d50* p = newEntries;
        uint32_t n = newCap;
        do {
            p->next = NULL;
            ++p;
            --n;
        } while (n != 0);
    }
    if (oldEntries != NULL) {
        Entry_1410c2d50* cur = oldEntries;
        while (oldCap != 0) {
            --oldCap;
            if (cur->next != NULL) {
                uint32_t h;
                FUN_141b107a0(&h, cur->key, 0);
                FUN_1410c30c0(this, entries, h, cur);
            }
            ++cur;
        }
        FUN_141b14580(alloc, oldEntries);
    }
}
}   // namespace f4m_1410c2d50

// @f4 0x1410c2e20
namespace f4m_1410c2e20 {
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
void FUN_1410c3210(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_1410c2e20(ScatterTable* table)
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
			FUN_1410c3210(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_1410c2e20

// @f4 0x1410c2f30
namespace f4m_1410c2f30 {
void FUN_1410c2f30(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_1410c2f30

// @f4 0x1410c2f90
namespace f4m_1410c2f90 {
struct UnkTable_1410c2f90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1410c2f90
{
    uint64_t unk00;
    UnkTable_1410c2f90 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_1410c1140(UnkTable_1410c2f90* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_1410c2f90(UnkOwner_1410c2f90* owner, uint64_t* key)
{
    UnkTable_1410c2f90* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_1410c1140(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1410c2f90

// @f4 0x1410c2fe0
namespace f4m_1410c2fe0 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_1410c1140(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_1410c2fe0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_1410c1140(table, entries, count, key, &removed);
}
}   // namespace f4m_1410c2fe0
