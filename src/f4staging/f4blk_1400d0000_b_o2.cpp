// src/f4staging/f4blk_1400d0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <type_traits>

// @f4 0x1400db360
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1400db360 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool FUN_1400dc940(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void FUN_1400db360(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(FUN_141b0efd0(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                FUN_141b10830(&hash, slot->key, 0);
                FUN_1400dc940(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1400db360
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1400db470
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1400db470 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool FUN_1400dca90(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void FUN_1400db470(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(FUN_141b0efd0(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                FUN_141b10830(&hash, slot->key, 0);
                FUN_1400dca90(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1400db470
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1400db5c0
namespace f4m_1400db5c0 {
struct EntryNode_1400db5c0 {
    uint64_t fields[4];
};

extern "C" bool FUN_141b6e100(EntryNode_1400db5c0* apEntry);
extern "C" void FUN_140011ed0(void* apQueue, EntryNode_1400db5c0* apEntry);

struct QueueSlot_1400db5c0 {
    EntryNode_1400db5c0* pHead;
    EntryNode_1400db5c0** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1400db5c0* apEntry) {
        FUN_140011ed0(this, apEntry);
    }
};

struct BucketQueue_1400db5c0 {
    QueueSlot_1400db5c0 Buckets[2];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1400db5c0* apEntry) {
        uint32_t s = uiStep + 1U;
        Buckets[s & 1U].Push(apEntry);
    }
};

struct EntryDBBase_1400db5c0 {
    uint64_t aHeader[1216];
    BucketQueue_1400db5c0 Queue;

    void Release(EntryNode_1400db5c0* apEntry);
};

// src: PC_PDB_2019 0x1400db5c0
void EntryDBBase_1400db5c0::Release(EntryNode_1400db5c0* apEntry) {
    if (FUN_141b6e100(apEntry)) {
        Queue.Push(apEntry);
    }
}
}   // namespace f4m_1400db5c0

// @f4 0x1400db650
namespace f4m_1400db650 {
struct EntryNode_1400db650 {
    uint64_t fields[4];
};

extern "C" bool FUN_141b6e100(EntryNode_1400db650* apEntry);
extern "C" void FUN_140011ed0(void* apQueue, EntryNode_1400db650* apEntry);

struct QueueSlot_1400db650 {
    EntryNode_1400db650* pHead;
    EntryNode_1400db650** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1400db650* apEntry) {
        FUN_140011ed0(this, apEntry);
    }
};

struct BucketQueue_1400db650 {
    QueueSlot_1400db650 Buckets[2];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1400db650* apEntry) {
        uint32_t s = uiStep + (2U - 1U);
        Buckets[s & (2U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_1400db650 {
    uint64_t aHeader[1248];
    BucketQueue_1400db650 ReleaseQueue;
};

extern "C" EntryDBMgr_1400db650* DAT_1458d0790;

// src: PC_PDB_2019 0x1400db650
void ReleaseHandle_1400db650(EntryNode_1400db650* apEntry) {
    if (apEntry) {
        EntryDBMgr_1400db650* db = DAT_1458d0790;
        if (FUN_141b6e100(apEntry)) {
            db->ReleaseQueue.Push(apEntry);
        }
    }
}
}   // namespace f4m_1400db650

// @f4 0x1400db6a0
namespace f4m_1400db6a0 {
void FUN_1400db6a0(void* storage, uint32_t first, uint32_t count)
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
                                  array->elements.size - first - count, 16);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1400db6a0

// @f4 0x1400db7e0
namespace f4m_1400db7e0 {
void FUN_1400db7e0(void* storage, uint32_t first, uint32_t count)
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
                                  array->elements.size - first - count, 40);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1400db7e0

// @f4 0x1400db840
namespace f4m_1400db840 {
struct Buf {
    void* data;
    uint8_t unknown8[8];
    int count;
};

void FUN_141b10d10(int* count, void* data, int start, int end, int remaining, int elemSize);

// Erases len elements starting at start, compacting the buffer or clearing it when fully consumed.
void FUN_1400db840(Buf* buf, int start, int len)
{
    if (len == buf->count) {
        if (buf->data)
            buf->count = 0;
        return;
    }
    FUN_141b10d10(&buf->count, buf->data, start, start + len, buf->count - start - len, 0x18);
    buf->count -= len;
}
}   // namespace f4m_1400db840

// @f4 0x1400db8a0
namespace f4m_1400db8a0 {
void FUN_1400db8a0(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_1400db8a0

// @f4 0x1400db900
namespace f4m_1400db900 {
// src: reasoned name; removes a range of 16-byte elements from an array with inline storage.
void RemoveInlineArrayRange(void* array, uint32_t index, uint32_t count)
{
    unsigned char* storage = static_cast<unsigned char*>(array);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(storage + 0x18);

    if (count == base->size) {
        void* items = (*reinterpret_cast<uint32_t*>(storage) & 0x80000000u)
            ? static_cast<void*>(storage + 8)
            : *reinterpret_cast<void**>(storage + 8);
        if (items)
            base->size = 0;
        return;
    }

    uint32_t remaining = base->size - index - count;
    void* items = (*reinterpret_cast<uint32_t*>(storage) & 0x80000000u)
        ? static_cast<void*>(storage + 8)
        : *reinterpret_cast<void**>(storage + 8);
    base->MoveItems(items, index, index + count, remaining, 16);
    base->size -= count;
}
}   // namespace f4m_1400db900

// @f4 0x1400db980
namespace f4m_1400db980 {
struct ListNode
{
    void* value;
    ListNode* next;
};

struct OwnedList
{
    ListNode* tail;
    ListNode* head;
};

void FUN_1400d5370(ListNode* node, uint32_t deleting);

void FUN_1400db980(OwnedList* list, void (*destroy)(ListNode*, void*), void* context)
{
    if (list->head)
    {
        do
        {
            ListNode* next = list->head->next;
            list->head->next = 0;
            if (destroy)
                destroy(list->head, context);
            else if (list->head)
                FUN_1400d5370(list->head, 1);
            list->head = next;
        } while (list->head);
    }
    list->tail = 0;
}
}   // namespace f4m_1400db980

// @f4 0x1400dba10
namespace f4m_1400dba10 {
struct Entry {
    void* key;
    void* value;
};

struct Iterator {
    Iterator(Entry* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    Entry* ptr;
};

struct EntryArray {
    Iterator Erase(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void FUN_1400db700(uint32_t index, uint32_t count);

    Entry* Data() { return static_cast<Entry*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator EntryArray::Erase(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    FUN_1400db700(index, 1);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_1400dba10

// @f4 0x1400dba80
namespace f4m_1400dba80 {
struct BSMagicShaderParticles;

// BreakableFXManager::ActiveFX.  src: PDB 1.10.155
struct __declspec(align(8)) ActiveFX
{
    BSMagicShaderParticles* pBreakableParticles;  // 0x00
    const void* pMaterialType;                    // 0x08
    unsigned __int64 ullExpireTime;               // 0x10
    unsigned __int64 ullStopTime;                 // 0x18
    bool bStopped;                                // 0x20
};

// BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>.  src: PDB 1.10.155
struct FXArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// BSTArrayIterator<BreakableFXManager::ActiveFX>.  src: PDB 1.10.155
struct FXIterator
{
    const ActiveFX* pCurrent;
};

// BSTArray<BreakableFXManager::ActiveFX,BSTArrayHeapAllocator>::RemoveAt.  src: PDB 1.10.155
// Removes the element at the iterator and returns an iterator to the element that took its place.
FXIterator* FUN_1400dba80(FXArray* array, FXIterator* result, volatile ActiveFX* where)
{
    __int64 index = ((const char*)where->pBreakableParticles - (const char*)array->data) / 40;
    uint32_t iSize = array->size;
    if (iSize == 1)
    {
        if (array->data)
            array->size = 0;
    }
    else
    {
        array->MoveItems(array->data, (uint32_t)index, (uint32_t)index + 1u, iSize - (uint32_t)index - 1u, 40u);
        --array->size;
    }
    if (array->size == 0)
        result->pCurrent = nullptr;
    else
        result->pCurrent = (const ActiveFX*)((const char*)array->data + 40 * (uint64_t)(uint32_t)index);
    return result;
}
}   // namespace f4m_1400dba80

// @f4 0x1400dbb40
namespace f4m_1400dbb40 {
struct ColorValue {
    uint32_t a; // +0x0
    uint32_t b; // +0x4
    uint32_t c; // +0x8
    uint32_t d; // +0xc
    uint32_t e; // +0x10
    uint32_t f; // +0x14
};

struct VoltIter {
    __int64 volatile ptr; // +0x0
};

struct Iter {
    ColorValue* ptr; // +0x0
    Iter(ColorValue* p) : ptr(p) {}
};

class NodeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Iter FUN_1400dbb40(const VoltIter& it);
};

Iter NodeArray::FUN_1400dbb40(const VoltIter& it)
{
    uint32_t index = (uint32_t)(((__int64)it.ptr - (__int64)data) / (__int64)sizeof(ColorValue));
    if (size == 1) {
        if (data) size = 0;
    } else {
        MoveItems(data, index, index + 1, size - index - 1, sizeof(ColorValue));
        --size;
    }
    return Iter(size == 0 ? 0 : (ColorValue*)data + index);
}
}   // namespace f4m_1400dbb40

// @f4 0x1400dbc00
namespace f4m_1400dbc00 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator FUN_1400dbc00(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::FUN_1400dbc00(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_1400dbc00

// @f4 0x1400dbca0
namespace f4m_1400dbca0 {
struct LinkedRef_1400dbca0
{
    uint64_t unk00;
    uint64_t unk08;
};

struct BSTArrayIterator_1400dbca0
{
    explicit BSTArrayIterator_1400dbca0(LinkedRef_1400dbca0* p) : ptr(p) {}
    BSTArrayIterator_1400dbca0(const BSTArrayIterator_1400dbca0& other) : ptr(other.ptr) {}
    LinkedRef_1400dbca0* ptr;
};

struct SmallArray_1400dbca0
{
    uint32_t flags;
    uint32_t pad04;
    LinkedRef_1400dbca0* heapData;
    uint64_t inlineSlot1;
    BSTArrayBase base;

    LinkedRef_1400dbca0* Data()
    {
        if (flags & 0x80000000)
            return (LinkedRef_1400dbca0*)&heapData;
        return heapData;
    }
    BSTArrayIterator_1400dbca0 FUN_1400dbca0(BSTArrayIterator_1400dbca0 aWhere);
};

void FUN_1400db900(SmallArray_1400dbca0* self, uint32_t index, uint32_t count);

BSTArrayIterator_1400dbca0 SmallArray_1400dbca0::FUN_1400dbca0(BSTArrayIterator_1400dbca0 aWhere)
{
    BSTArrayIterator_1400dbca0 where(aWhere);
    uint32_t index = (uint32_t)(where.ptr - Data());
    FUN_1400db900(this, index, 1);
    if (base.size == 0)
        return BSTArrayIterator_1400dbca0(0);
    return BSTArrayIterator_1400dbca0(Data() + index);
}
}   // namespace f4m_1400dbca0

// @f4 0x1400dbd30
namespace f4m_1400dbd30 {
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Uint;  // BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>

// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>, BSTArrayHeapAllocator>
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1400dbd30(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray::FUN_1400dbd30(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 8  /* sizeof(BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>) */);
    size -= count;
}
}   // namespace f4m_1400dbd30

// @f4 0x1400dbd90
namespace f4m_1400dbd90 {
struct Entry {
    void* key;
    void* value;
};

struct Iterator {
    Iterator(Entry* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    Entry* ptr;
};

struct EntryArray {
    Iterator FUN_1400dbd90(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void FUN_1400dbe00(uint32_t index, uint32_t count);

    Entry* Data() { return static_cast<Entry*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator EntryArray::FUN_1400dbd90(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    FUN_1400dbe00(index, 1);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_1400dbd90

// @f4 0x1400dbe00
namespace f4m_1400dbe00 {
// One of the two reference-counted members an element owns.
// src: reasoned name
struct Member {
    void* pointer;    // +0
    ~Member();
};

extern "C" void FUN_141b41e60(Member* member);

Member::~Member()
{
    FUN_141b41e60(this);
}

// One 0x10-byte element: two smart pointers destroyed in reverse order.
// src: reasoned name
struct Element {
    Member first;     // +0x00
    Member second;    // +0x08
};

// The array: data at +0x00, capacity at +0x08, size at +0x10.
// src: reasoned name
struct Array {
    void*         data;       // +0x00
    uint32_t      capacity;   // +0x08
    uint32_t      pad0c;
    BSTArrayBase  base;       // +0x10
};

// Erases `count` elements starting at `first`, compacting the tail.
// src: reasoned name
void FUN_1400dbe00(Array* self, uint32_t first, uint32_t count)
{
    uint32_t tail = self->base.size - first - count;
    uint32_t move = count;
    if (tail < count)
        move = tail;

    Element* element = &((Element*)self->data)[first];
    for (uint32_t i = 0; i < count; ++i)
        element[i].~Element();

    self->base.MoveItems(self->data, first, self->base.size - move, move, sizeof(Element));
    self->base.size -= count;
}
}   // namespace f4m_1400dbe00

// @f4 0x1400dbec0
namespace f4m_1400dbec0 {
typedef std::aligned_storage<40, 8>::type ArrayEntry;

class EntryIterator
{
public:
    ArrayEntry* position;

    explicit EntryIterator(ArrayEntry* position) : position(position) {}
    EntryIterator(const EntryIterator& other) : position(other.position) {}
};

void FUN_141b10d10(uint32_t* count, ArrayEntry* entries, uint32_t destination,
                   uint32_t source, uint32_t length, uint32_t entrySize);

struct EntryArray
{
    ArrayEntry* entries;
    uint32_t capacity;
    uint32_t growBy;
    uint32_t count;

    uint32_t IndexOf(EntryIterator position) const
    {
        return static_cast<uint32_t>(position.position - entries);
    }

    EntryIterator FUN_1400dbec0(const EntryIterator& position);
};

EntryIterator EntryArray::FUN_1400dbec0(const EntryIterator& position)
{
    const uint32_t index = IndexOf(position);
    const uint32_t following = count - index - 1;
    const uint32_t replacementCount = following < 1 ? following : 1;
    FUN_141b10d10(&count, entries, index, count - replacementCount, replacementCount, sizeof(*entries));
    if (!--count)
    {
        return EntryIterator(0);
    }
    return EntryIterator(entries + index);
}
}   // namespace f4m_1400dbec0

// @f4 0x1400dbf70
namespace f4m_1400dbf70 {
struct BreakableFXManager_ActiveFX;  // BreakableFXManager::ActiveFX

// BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>
struct BreakableFXManager_ActiveFXArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1400dbf70(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BreakableFXManager_ActiveFXArray::FUN_1400dbf70(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 40  /* sizeof(BreakableFXManager::ActiveFX) */);
    size -= count;
}
}   // namespace f4m_1400dbf70

// @f4 0x1400dbfd0
namespace f4m_1400dbfd0 {
struct Elem {
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

struct Iter {
    Elem* ptr;
    Iter(Elem* p) : ptr(p) {}
};

class ElemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Elem* begin() const { return empty() ? 0 : (Elem*)data; }
    Iter erase(const Iter& it);
};

Iter ElemArray::erase(const Iter& it)
{
    uint32_t index = (uint32_t)(it.ptr - (Elem*)data);
    uint32_t count = 1;
    uint32_t tail = size - index - count;
    uint32_t moveCount = tail < count ? tail : count;
    for (Elem* p = (Elem*)data + index, *e = p + count; p != e; ++p) {
        p->~Elem();
    }
    MoveItems(data, index, size - moveCount, moveCount, sizeof(Elem));
    size -= count;
    return Iter(empty() ? 0 : (Elem*)data + index);
}
}   // namespace f4m_1400dbfd0
