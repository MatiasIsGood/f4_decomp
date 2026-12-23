// src/f4staging/f4blk_140bb0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include <stdint.h>

// @f4 0x140bb5020
namespace f4m_140bb5020 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* object, int mode);

void* FUN_140bb5020(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140bb5020

// @f4 0x140bb5070
namespace f4m_140bb5070 {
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

void* FUN_140bb5070(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140bb5070

// @f4 0x140bb50c0
namespace f4m_140bb50c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVICallback@ExamineConfirmMenu@@)
class ExamineConfirmMenu {
public:
    class ICallback {
    public:
        virtual ~ICallback() {}
    };
};

// src: RTTI (.?AVBaseBotConfirmCallback@?A0x3f9d3bca@@; in an anonymous namespace in the original)
class BaseBotConfirmCallback : public ExamineConfirmMenu::ICallback {
public:
    virtual ~BaseBotConfirmCallback() {}
};

// src: RTTI (slot 0 of BaseBotConfirmCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BaseBotConfirmCallback* object, unsigned int flags)
{
    object->BaseBotConfirmCallback::~BaseBotConfirmCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140bb50c0

// @f4 0x140bb5110
namespace f4m_140bb5110 {
// The callback's vtable is ??_7ICallback@ExamineConfirmMenu@@6B@ (src: RTTI), at 0x142c632e0.
extern "C" {
extern int32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c632e0[];
void FUN_141b0f2e0(void* allocator, void* item, uint32_t flags);
void FUN_141b0f450(void* allocator, void* state);
void FUN_141b10fc0(void* object);
void FUN_141b11250(void* object);
}

// Callback object whose queue lives in a BSTArray at +0x10.
struct FavoriteMissingComponentsConfirmCallback {
    void* vptr;                       // +0x00
    uint64_t unk08;                   // +0x08
    BSTArrayHeapAllocator queue;      // +0x10: data / capacity
    uint32_t count;                   // +0x20
};

FavoriteMissingComponentsConfirmCallback* FUN_140bb5110(
    FavoriteMissingComponentsConfirmCallback* self, uint32_t flags)
{
    if (self->queue.data) {
        self->queue.Deallocate();
        self->count = 0;
    }
    FUN_141b10fc0(&self->count);
    FUN_141b11250(&self->queue);
    self->vptr = DAT_142c632e0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140bb5110

// @f4 0x140bb51a0
namespace f4m_140bb51a0 {
extern "C" void FUN_140baa5b0(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_140bb51a0(unsigned int flag);
};

void *ObjectStub::FUN_140bb51a0(unsigned int flag)
{
    FUN_140baa5b0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_140bb51a0

// @f4 0x140bb51e0
namespace f4m_140bb51e0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140bb51e0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140bb51e0

// @f4 0x140bb5240
namespace f4m_140bb5240 {
// BSTTuple<uint,float>
struct BSTTupleUintFloat {
    BSTTupleUintFloat(const BSTTupleUintFloat& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};
class ScrapHeap;

// BSTArray<BSTTuple<uint,float>, BSScrapArrayAllocator>
struct BSTTupleUintFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(BSTTupleUintFloat&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BSTTupleUintFloatArrayScrap::Add(BSTTupleUintFloat&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleUintFloat));
    new (&static_cast<BSTTupleUintFloat*>(data)[index]) BSTTupleUintFloat(static_cast<BSTTupleUintFloat&&>(item));
    return index;
}
}   // namespace f4m_140bb5240

// @f4 0x140bb52a0
namespace f4m_140bb52a0 {
// The same machine code as BSTArray<TESObjectARMO::ArmorAddon,BSTArrayHeapAllocator>::Add(TESObjectARMO::ArmorAddon&&) (0x140335240); the declarations below are named after that copy's types.

// TESObjectARMO::ArmorAddon
struct TESObjectARMO_ArmorAddon {
    TESObjectARMO_ArmorAddon(const TESObjectARMO_ArmorAddon& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint64_t value1;
};

// BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>
struct TESObjectARMO_ArmorAddonArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140bb52a0(TESObjectARMO_ArmorAddon&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t TESObjectARMO_ArmorAddonArray::FUN_140bb52a0(TESObjectARMO_ArmorAddon&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESObjectARMO_ArmorAddon));
    new (&static_cast<TESObjectARMO_ArmorAddon*>(data)[index]) TESObjectARMO_ArmorAddon(static_cast<TESObjectARMO_ArmorAddon&&>(item));
    return index;
}
}   // namespace f4m_140bb52a0

// @f4 0x140bb5300
namespace f4m_140bb5300 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** FUN_140bb6510(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t FUN_140bb5300(PointerBlockPool* pool, void* const* value)
{
    void** slot = FUN_140bb6510(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_140bb5300

// @f4 0x140bb5330
namespace f4m_140bb5330 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FUN_140bb5330(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_140bb5330

// @f4 0x140bb5370
namespace f4m_140bb5370 {
struct BSTTupleUintFloat;  // BSTTuple<uint,float>
class ScrapHeap;

// BSTArray<BSTTuple<uint,float>, BSScrapArrayAllocator>
struct BSTTupleUintFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleUintFloatArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<uint,float>) */);
}
}   // namespace f4m_140bb5370

// @f4 0x140bb53b0
namespace f4m_140bb53b0 {
struct BSTTupleTESObjectWEAPUint;  // BSTTuple<TESObjectWEAP*,uint>

// BSTArray<BSTTuple<TESObjectWEAP*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESObjectWEAPUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleTESObjectWEAPUintArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<TESObjectWEAP*,uint>) */);
}
}   // namespace f4m_140bb53b0

// @f4 0x140bb53f0
namespace f4m_140bb53f0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140bb53f0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140bb53f0

// @f4 0x140bb5440
namespace f4m_140bb5440 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140bb5440(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140bb5440

// @f4 0x140bb5490
namespace f4m_140bb5490 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_140bb5490(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_140bb5490

// @f4 0x140bb5500
namespace f4m_140bb5500 {
struct BSTTupleTESObjectWEAPUint;  // BSTTuple<TESObjectWEAP*,uint>

// BSTArray<BSTTuple<TESObjectWEAP*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESObjectWEAPUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleTESObjectWEAPUintArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140bb5500

// @f4 0x140bb5550
namespace f4m_140bb5550 {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void FUN_141b138c0(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        FUN_141b138c0(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void FUN_140bb5550(BlockList* list, bool release)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, release);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, release);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (release) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            FUN_141b138c0(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace f4m_140bb5550

// @f4 0x140bb56a0
namespace f4m_140bb56a0 {
// FUN_140bb56a0: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void FUN_140bb56a0(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void FUN_141b138c0(SlotPool* pool, SlotBlock* block);

void SlotPool::FUN_140bb56a0(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            FUN_141b138c0(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_140bb56a0

// @f4 0x140bb5800
namespace f4m_140bb5800 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140bb5800(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140bb5800

// @f4 0x140bb5840
namespace f4m_140bb5840 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140bb5840(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140bb5840

// @f4 0x140bb5920
namespace f4m_140bb5920 {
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

    TableEntry* FUN_140bb5920(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140bb5920(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_140bb5920

// @f4 0x140bb5980
namespace f4m_140bb5980 {
struct ArenaEntry
{
    const void* key;
    void* value;
    ArenaEntry* next;
};

struct ArenaTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ArenaEntry* chainEnd;
};

ArenaEntry* FUN_140bb5980(const ArenaTable* table, ArenaEntry* entries, uint32_t hash,
                          const void* const& key)
{
    ArenaEntry* found = 0;
    if (entries)
    {
        ArenaEntry* entry = entries + (static_cast<size_t>(table->capacity - 1) & hash);
        if (entry && entry->next)
        {
            const void* searchKey = key;
            do
            {
                if (entry->key == searchKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    return found;
}
}   // namespace f4m_140bb5980

// @f4 0x140bb59e0
namespace f4m_140bb59e0 {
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

bool FUN_140bb59e0(HashTable *table, const void **key, uint64_t *out)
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
}   // namespace f4m_140bb59e0

// @f4 0x140bb5a80
namespace f4m_140bb5a80 {
extern "C" {
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool FUN_140bb5a80(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    FUN_141b10830(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace f4m_140bb5a80

// @f4 0x140bb5b20
namespace f4m_140bb5b20 {
class RobotModMenu;

bool FUN_140bb5b20(const RobotModMenu*)
{
    return true;
}
}   // namespace f4m_140bb5b20

// @f4 0x140bb5b30
namespace f4m_140bb5b30 {
// FUN_140bb5b30: whether the signed value at +0x08 is negative (its sign bit, as 0 or 1).
// src: reasoned (name unknown)
struct Object_140bb5b30 {
    uint64_t unk00;  // 00
    int32_t  value;  // 08

    uint32_t FUN_140bb5b30();
};

uint32_t Object_140bb5b30::FUN_140bb5b30()
{
    return static_cast<uint32_t>(value) >> 31;
}
}   // namespace f4m_140bb5b30

// @f4 0x140bb5b40
namespace f4m_140bb5b40 {
// src: REASONED compares the selected unsigned field with zero.
bool IsDwordAt30Positive(const uint32_t* fields) {
    return fields[12] > 0;
}
}   // namespace f4m_140bb5b40

// @f4 0x140bb5b50
namespace f4m_140bb5b50 {
// BSTScatterTableEntry<NiAVObject*, BuildABot::ModTreeNode*>: one slot of the hash table.
struct NiAVObjectBuildABot_ModTreeNodeEntry {
    void* key;
    void* value;
    NiAVObjectBuildABot_ModTreeNodeEntry* next;
};

// BSTScatterTableKernel for keys NiAVObject* and values BuildABot::ModTreeNode*: the counts of a hash table.
struct NiAVObjectBuildABot_ModTreeNodeEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    NiAVObjectBuildABot_ModTreeNodeEntry* GetNewEntry(NiAVObjectBuildABot_ModTreeNodeEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
NiAVObjectBuildABot_ModTreeNodeEntry* NiAVObjectBuildABot_ModTreeNodeEntryKernel::GetNewEntry(NiAVObjectBuildABot_ModTreeNodeEntry* entries)
{
    NiAVObjectBuildABot_ModTreeNodeEntry* entry = nullptr;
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
}   // namespace f4m_140bb5b50

// @f4 0x140bb5bb0
namespace f4m_140bb5bb0 {
// BSTScatterTableEntry<BGSKeyword*, uint>: one slot of the hash table.
struct BGSKeywordUintEntry {
    void* key;
    uint32_t value;
    BGSKeywordUintEntry* next;
};

// BSTScatterTableKernel for keys BGSKeyword* and values uint: the counts of a hash table.
struct BGSKeywordUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::FUN_140bb5bb0  // src: modding community (Buffout 4 PDB)
    BGSKeywordUintEntry* FUN_140bb5bb0(BGSKeywordUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSKeywordUintEntry* BGSKeywordUintEntryKernel::FUN_140bb5bb0(BGSKeywordUintEntry* entries)
{
    BGSKeywordUintEntry* entry = nullptr;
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
}   // namespace f4m_140bb5bb0

// @f4 0x140bb5c10
namespace f4m_140bb5c10 {
extern char DAT_142c4bb83;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140bb5c10() const;
};

const void* BGSProcedureRangeExecState::FUN_140bb5c10() const
{
    return &DAT_142c4bb83;
}
}   // namespace f4m_140bb5c10

// @f4 0x140bb5c20
namespace f4m_140bb5c20 {
// Hash-table bucket lookup: masks the hash with (capacity - 1), so capacity is a power of two,
// and returns the matching 24-byte entry of the caller's entry array.
// src: reasoned name unknown; kept as the placeholder.

struct HashTableHeader140bb5c20 {
    uint32_t unk00;
    uint32_t capacity;   // power of two
};

struct HashEntry140bb5c20 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

HashEntry140bb5c20* FUN_140bb5c20(HashTableHeader140bb5c20* table, HashEntry140bb5c20* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}
}   // namespace f4m_140bb5c20

// @f4 0x140bb5c40
namespace f4m_140bb5c40 {
extern "C" uint64_t FUN_140bb5c40(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_140bb5c40

// @f4 0x140bb5c60
namespace f4m_140bb5c60 {
extern "C" uint64_t FUN_140bb5c60(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_140bb5c60

// @f4 0x140bb5c80
namespace f4m_140bb5c80 {
extern "C" uint64_t FUN_140bb5c80(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_140bb5c80

// @f4 0x140bb5ca0
namespace f4m_140bb5ca0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_140bb5ca0(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_140bb5ca0

// @f4 0x140bb5cb0
namespace f4m_140bb5cb0 {
class DecrementAndMask {
public:
    uint32_t FUN_140bb5cb0(uint32_t mask) const;

    uint32_t value;
    uint32_t count;
};

uint32_t DecrementAndMask::FUN_140bb5cb0(uint32_t mask) const
{
    return (count - 1) & mask;
}
}   // namespace f4m_140bb5cb0

// @f4 0x140bb5cc0
namespace f4m_140bb5cc0 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void FUN_140bb5cc0(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace f4m_140bb5cc0

// @f4 0x140bb5ce0
namespace f4m_140bb5ce0 {
// FUN_140bb5ce0: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry_140bb5ce0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table_140bb5ce0 {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void FUN_140bb5ce0(Entry_140bb5ce0* a_entries);
};

void Table_140bb5ce0::FUN_140bb5ce0(Entry_140bb5ce0* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace f4m_140bb5ce0

// @f4 0x140bb5d00
namespace f4m_140bb5d00 {
// addr: 0x1409b90d0
// src: PC_PDB_2019 0x1409b90d0
// src: public symbol name BSTArray<BSTTuple<BSPointerHandle<Actor>,float>, BSScrapArrayAllocator>::Insert

class BSScrapArrayAllocator;

// BSTArrayBase::InsertUninitialized
bool FUN_141b10e10(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& allocator, void* items, uint32_t capacity, uint32_t index, uint32_t itemSize);

struct ActorHandle_1409b90d0
{
    ActorHandle_1409b90d0(const ActorHandle_1409b90d0& rhs) { handle = rhs.handle; }
    uint32_t handle;
};

struct HandleFloat_1409b90d0
{
    ActorHandle_1409b90d0 first;
    float second;
};

// inline forwarder for the uninitialized-slot insert
inline bool InsertUninit_1409b90d0(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, void* d, uint32_t c, uint32_t i, uint32_t sz)
{
    return FUN_141b10e10(self, f, d, c, i, sz);
}

struct HandleFloatScrapArray_1409b90d0
{
    bool FUN_140bb5d00(uint32_t aiIndex, const HandleFloat_1409b90d0& aValue);

    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
    BSTArrayBase base;
};

bool HandleFloatScrapArray_1409b90d0::FUN_140bb5d00(uint32_t aiIndex, const HandleFloat_1409b90d0& aValue)
{
    bool inserted = InsertUninit_1409b90d0(&base, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(reinterpret_cast<BSScrapArrayAllocator*>(this)), data, capacity, aiIndex, sizeof(HandleFloat_1409b90d0));
    if (inserted)
        new (&static_cast<HandleFloat_1409b90d0*>(data)[aiIndex]) HandleFloat_1409b90d0(aValue);
    return inserted;
}
}   // namespace f4m_140bb5d00

// @f4 0x140bb5d80
namespace f4m_140bb5d80 {
// addr: 0x140bb5d80
// src: PC_PDB_2019 0x140bb5d80
// src: public symbol name BSTArray<BSTTuple<unsigned int,float>, BSTArrayHeapAllocator>::Insert

// BSTArrayBase::InsertUninitialized
bool FUN_141b10e10(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& allocator, void* items, uint32_t capacity, uint32_t index, uint32_t itemSize);

struct UIntFloat_140bb5d80
{
    UIntFloat_140bb5d80(const UIntFloat_140bb5d80& rhs)
    {
        key = rhs.key;
        value = rhs.value;
    }

    uint32_t key;
    float value;
};

struct UIntFloatArray_140bb5d80
{
    bool FUN_140bb5d80(uint32_t aiIndex, const UIntFloat_140bb5d80& aValue);

    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

bool UIntFloatArray_140bb5d80::FUN_140bb5d80(uint32_t aiIndex, const UIntFloat_140bb5d80& aValue)
{
    bool inserted = FUN_141b10e10(&base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&alloc), alloc.data, alloc.capacity, aiIndex, sizeof(UIntFloat_140bb5d80));
    if (inserted)
        new (&((UIntFloat_140bb5d80*)alloc.data)[aiIndex]) UIntFloat_140bb5d80(aValue);
    return inserted;
}
}   // namespace f4m_140bb5d80

// @f4 0x140bb5e00
namespace f4m_140bb5e00 {
uint32_t FUN_141b10e10(char*, void*, char*, uint32_t, uint32_t, uint32_t);
extern char DAT_142c49db8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140bb5e00(char* arg0, uint32_t arg1)
{
    struct Local30 {
        char* f0;
        char* f8;
    };
    Local30 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x10));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = DAT_142c49db8;
    uint32_t result3 = FUN_141b10e10((arg0 + 0x18), &out1, value2, value1, arg1, 0x8);
    return result3;
}
}   // namespace f4m_140bb5e00

// @f4 0x140bb5e40
namespace f4m_140bb5e40 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140bb5e40(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_140bb5e40(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_140bb5e40

// @f4 0x140bb5e80
namespace f4m_140bb5e80 {
struct BSTEventSinkActorCPMEvent;  // BSTEventSink<ActorCPMEvent>

// BSTArray<BSTEventSink<ActorCPMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorCPMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkActorCPMEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkActorCPMEvent*));
}
}   // namespace f4m_140bb5e80

// @f4 0x140bb5eb0
namespace f4m_140bb5eb0 {
// Does nothing (an empty override or callback).
void FUN_140bb5eb0()
{
}
}   // namespace f4m_140bb5eb0

// @f4 0x140bb5ec0
namespace f4m_140bb5ec0 {
// Does nothing (an empty override or callback).
void FUN_140bb5ec0()
{
}
}   // namespace f4m_140bb5ec0

// @f4 0x140bb5ed0
namespace f4m_140bb5ed0 {
class PinnedArrayAllocator;
void FUN_140baa7a0(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_140bb5ed0();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_140bb5ed0()
{
    FUN_140baa7a0(allocator);
}
}   // namespace f4m_140bb5ed0

// @f4 0x140bb5ee0
namespace f4m_140bb5ee0 {
extern void* DAT_145a5fc90;

bool FUN_141270710(void* manager, void* item);
void FUN_1412704b0(void* manager, void* item);

struct Entry_140bb5ee0
{
    void* item;
    uint64_t unk08;
};

struct Container_140bb5ee0
{
    uint64_t unk00;
    uint64_t unk08;
    Entry_140bb5ee0* entries; 
    uint64_t unk18;
    uint32_t count;           
};

void FUN_140bb5ee0(Container_140bb5ee0* container)
{
    Entry_140bb5ee0* end = 0;
    Entry_140bb5ee0* begin = end;
    if (container->count != 0)
    {
        begin = container->entries;
        end = begin + container->count;
    }
    for (Entry_140bb5ee0* entry = begin; entry != end; ++entry)
    {
        void* item = entry->item;
        if (!FUN_141270710(DAT_145a5fc90, item))
            FUN_1412704b0(DAT_145a5fc90, item);
    }
}
}   // namespace f4m_140bb5ee0

// @f4 0x140bb5f80
namespace f4m_140bb5f80 {
class RobotModMenu;

bool FUN_140bb5f80(const RobotModMenu*)
{
    return true;
}
}   // namespace f4m_140bb5f80

// @f4 0x140bb5f90
namespace f4m_140bb5f90 {
class StartMenuBase;

// Returns the menu object it was handed unchanged.
StartMenuBase* FUN_140bb5f90(StartMenuBase* self)
{
    return self;
}
}   // namespace f4m_140bb5f90

// @f4 0x140bb5fa0
namespace f4m_140bb5fa0 {
// Returns the object pointer handed to it.
// src: reasoned name from the instruction sequence (returns its first argument)
struct UnkObject_140bb5fa0;

UnkObject_140bb5fa0* FUN_140bb5fa0(UnkObject_140bb5fa0* self)
{
    return self;
}
}   // namespace f4m_140bb5fa0

// @f4 0x140bb5fb0
namespace f4m_140bb5fb0 {
struct UnkObject_140bb5fa0;

// Returns the object it was called on.
UnkObject_140bb5fa0* FUN_140bb5fb0(UnkObject_140bb5fa0* self)
{
    return self;
}
}   // namespace f4m_140bb5fb0

// @f4 0x140bb5fc0
namespace f4m_140bb5fc0 {
// src: reasoned name: the pointer is returned unchanged.
void *FUN_140bb5fc0(void *value) { return value; }
}   // namespace f4m_140bb5fc0

// @f4 0x140bb5fd0
namespace f4m_140bb5fd0 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int FUN_140bb5fd0(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_140bb5fd0

// @f4 0x140bb5fe0
namespace f4m_140bb5fe0 {
struct ObjectWithValue38 {
  void *unk00;
  void *unk08;
  void *unk10;
  void *unk18;
  void *unk20;
  void *unk28;
  void *unk30;
  uint32_t value38;
};

// src: reasoned name: reads the 32-bit value at offset 0x38.
uint32_t ReadValue38(const ObjectWithValue38 *object) {
  return object->value38;
}
}   // namespace f4m_140bb5fe0

// @f4 0x140bb5ff0
namespace f4m_140bb5ff0 {
// FUN_140bb5ff0: the value at +0x04 minus the value at +0x08.
// src: reasoned (name unknown)
struct Object_140bb5ff0 {
    uint32_t unk00;  // 00
    uint32_t total;  // 04
    uint32_t used;   // 08

    uint32_t FUN_140bb5ff0();
};

uint32_t Object_140bb5ff0::FUN_140bb5ff0()
{
    return total - used;
}
}   // namespace f4m_140bb5ff0
