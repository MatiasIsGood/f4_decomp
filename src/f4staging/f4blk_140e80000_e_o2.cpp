// src/f4staging/f4blk_140e80000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x140e8e0b0
namespace f4m_140e8e0b0 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void FUN_140e8e0b0(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140e8e0b0

// @f4 0x140e8e280
namespace f4m_140e8e280 {
class BSFixedString {
    const char* data;
public:
    ~BSFixedString();
};

struct SubgraphIdentifier { size_t identifier; };
struct SubGraphIdleRootData {
    SubgraphIdentifier subGraphID;
    BSFixedString idleRootName;
    signed char count;
    signed char activeCount;
    bool forFirstPerson;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    void Remove(unsigned aiIndex, unsigned aiHowMany);
};

template <>
// src: PC_PDB_2019 0x140e8e280
void BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator>::Remove(unsigned aiIndex, unsigned aiHowMany)
{
    if (aiHowMany == size) {
        SubGraphIdleRootData* item = static_cast<SubGraphIdleRootData*>(data);
        if (item) {
            const unsigned total = size;
            for (unsigned i = 0; i < total; ++i)
                item[i].~SubGraphIdleRootData();
            size = 0;
        }
    } else {
        SubGraphIdleRootData* item = static_cast<SubGraphIdleRootData*>(data) + aiIndex;
        if (aiHowMany) {
            size_t count = aiHowMany;
            do {
                item->~SubGraphIdleRootData();
                ++item;
            } while (--count);
        }
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(SubGraphIdleRootData));
        size -= aiHowMany;
    }
}
}   // namespace f4m_140e8e280

// @f4 0x140e8e350
namespace f4m_140e8e350 {
struct Element_140e8e350
{
    uint64_t a, b, c;
};

struct Vector_140e8e350
{
    Element_140e8e350* first;   // 0x00
    Element_140e8e350* last;    // 0x08
    uint32_t count;             // 0x10

    void FUN_140e8e280(uint32_t index, uint32_t n);
    Element_140e8e350** FUN_140e8e350(Element_140e8e350** out, Element_140e8e350** where);
};

Element_140e8e350** Vector_140e8e350::FUN_140e8e350(Element_140e8e350** out, Element_140e8e350** where)
{
    uint32_t index = (uint32_t)(*where - first);
    FUN_140e8e280(index, 1);
    if (count == 0)
    {
        *out = 0;
        return out;
    }
    *out = first + index;
    return out;
}
}   // namespace f4m_140e8e350

// @f4 0x140e8e3e0
namespace f4m_140e8e3e0 {
void FUN_140e8e3e0(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140e8e3e0

// @f4 0x140e8e440
namespace f4m_140e8e440 {
void FUN_140e8e440(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 16);
    array->elements.size -= count;
}
}   // namespace f4m_140e8e440

// @f4 0x140e8e4a0
namespace f4m_140e8e4a0 {
// An element of 24 bytes.
struct Entry18
{
	uint64_t m_value00;
	uint64_t m_value08;
	uint64_t m_value10;
};

// An iterator over the array: a pointer to the element.
struct EntryIterator
{
	EntryIterator(Entry18* a_entry) : m_entry(a_entry) {}

	Entry18* m_entry;
};

// A BSTArray of 24-byte elements.
struct EntryArray_140e8e4a0 : public BSTArrayHeapAllocator, public BSTArrayBase
{

	void FUN_140e8e530(uint32_t a_index, uint32_t a_count);
	EntryIterator FUN_140e8e4a0(const EntryIterator& a_where);
};

// Removes the element the iterator points at and returns an iterator to the element that took its place.
EntryIterator EntryArray_140e8e4a0::FUN_140e8e4a0(const EntryIterator& a_where)
{
	uint32_t index = (uint32_t)(a_where.m_entry - (Entry18*)data);
	FUN_140e8e530(index, 1);
	if (size == 0)
		return EntryIterator(0);
	return EntryIterator((Entry18*)data + index);
}
}   // namespace f4m_140e8e4a0

// @f4 0x140e8e530
namespace f4m_140e8e530 {
class BSFixedString;
extern void FUN_141b41e60(BSFixedString*);

class BSFixedString {
    const char* data;
public:
    ~BSFixedString() { FUN_141b41e60(this); }
};

struct SubgraphIdentifier { size_t identifier; };
struct SubGraphIdleRootData {
    SubgraphIdentifier subGraphID;
    BSFixedString idleRootName;
    signed char count;
    signed char activeCount;
    bool forFirstPerson;
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void RemoveFast(unsigned aiIndex, unsigned aiHowMany);
};

template<>
// src: PC_PDB_2019 0x140e8e530
void BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator>::RemoveFast(unsigned aiIndex, unsigned aiHowMany)
{
    unsigned remaining = size - aiIndex - aiHowMany;
    unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    SubGraphIdleRootData* first = static_cast<SubGraphIdleRootData*>(data) + aiIndex;
    for (unsigned i = 0; i < aiHowMany; ++i)
        first[i].~SubGraphIdleRootData();
    MoveItems(data, aiIndex, size - moved, moved, sizeof(SubGraphIdleRootData));
    size -= aiHowMany;
}
}   // namespace f4m_140e8e530

// @f4 0x140e8e5e0
namespace f4m_140e8e5e0 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void FUN_141b138c0(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void FUN_140e8e5e0(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		FUN_141b138c0(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_140e8e5e0

// @f4 0x140e8e660
namespace f4m_140e8e660 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void FUN_141b138c0(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void FUN_140e8e660(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		FUN_141b138c0(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_140e8e660

// @f4 0x140e8e6e0
namespace f4m_140e8e6e0 {
struct PoolBlock_140e8e6e0
{
    void* items[32];
    PoolBlock_140e8e6e0* next;
};

struct BlockPool_140e8e6e0
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_140e8e6e0** tailLink;
    PoolBlock_140e8e6e0* current;
    PoolBlock_140e8e6e0* freeList;
    void** cursor;
    PoolBlock_140e8e6e0* first;
    uint32_t count;
};

void* FUN_141b138a0(BlockPool_140e8e6e0* pool, size_t size);

void** FUN_140e8e6e0(BlockPool_140e8e6e0* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_140e8e6e0* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_140e8e6e0*)FUN_141b138a0(pool, sizeof(PoolBlock_140e8e6e0));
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
}   // namespace f4m_140e8e6e0

// @f4 0x140e8e770
namespace f4m_140e8e770 {
extern "C" void* FUN_141b138a0(void*, uint32_t sz);
struct Block {
    char data[0x400];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* FUN_140e8e770(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x400) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)FUN_141b138a0(q, 0x408);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x20;
    return slot;
}
}   // namespace f4m_140e8e770

// @f4 0x140e8e800
namespace f4m_140e8e800 {
struct PoolBlock_140e8e800
{
    void* items[32];
    PoolBlock_140e8e800* next;
};

struct BlockPool_140e8e800
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_140e8e800** tailLink;
    PoolBlock_140e8e800* current;
    PoolBlock_140e8e800* freeList;
    void** cursor;
    PoolBlock_140e8e800* first;
    uint32_t count;
};

void* FUN_141b138a0(BlockPool_140e8e800* pool, size_t size);

void** FUN_140e8e800(BlockPool_140e8e800* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_140e8e800* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_140e8e800*)FUN_141b138a0(pool, sizeof(PoolBlock_140e8e800));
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
}   // namespace f4m_140e8e800

// @f4 0x140e8e8a0
namespace f4m_140e8e8a0 {
int32_t FUN_140d09eb0(void* a, void* b, void* c, uint32_t size, uint32_t d);   // the general form

// src: the function's name is not known. FUN_140d09eb0 with a size of 4.
int32_t FUN_140e8e8a0(void* a, void* b, void* c, uint32_t d)
{
    return FUN_140d09eb0(a, b, c, 4, d);
}
}   // namespace f4m_140e8e8a0

// @f4 0x140e8e910
namespace f4m_140e8e910 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140e8e910(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140e8e910(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_140e8e910

// @f4 0x140e8e950
namespace f4m_140e8e950 {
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
    void FUN_140e8e950(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140e8e950(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_140e8e950

// @f4 0x140e8ea50
namespace f4m_140e8ea50 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_140e8ea50 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool FUN_140e8ea50(PointerArray_140e8ea50* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = FUN_141b10ff0(&array->allocator, count, 8);
        } else {
            ok = FUN_141b11070(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_140e8ea50

// @f4 0x140e8eaf0
namespace f4m_140e8eaf0 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140e8e3e0(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void FUN_140e8eaf0(BSTEventSink* sink);
};

void BSTEventSource::FUN_140e8eaf0(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_140e8e3e0(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140e8eaf0

// @f4 0x140e8ec90
namespace f4m_140e8ec90 {
struct Allocator_140e8ec90;

// A 0x70-byte element.
struct Item_140e8ec90
{
    Item_140e8ec90() { FUN_1417225a0(); }
    void FUN_1417225a0() throw(); // constructor

    uint8_t unk00[0x70];
};

// A Havok-style array: capacityAndFlags is negative when the storage is not owned.
struct Array_140e8ec90
{
    Item_140e8ec90& FUN_140e8ec90(Allocator_140e8ec90* allocator);

    Item_140e8ec90* data;             // 0x00
    int32_t         size;             // 0x08
    int32_t         capacityAndFlags; // 0x0C
};

void FUN_1414d7200(Allocator_140e8ec90* allocator, Array_140e8ec90* array, int32_t itemSize); // grows the array

// Appends a default-constructed item and returns it.
Item_140e8ec90& Array_140e8ec90::FUN_140e8ec90(Allocator_140e8ec90* allocator)
{
    if (size == (capacityAndFlags & 0x3FFFFFFF))
    {
        FUN_1414d7200(allocator, this, sizeof(Item_140e8ec90));
    }
    new (&data[size]) Item_140e8ec90();
    return data[size++];
}
}   // namespace f4m_140e8ec90

// @f4 0x140e8eda0
namespace f4m_140e8eda0 {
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
Cursor* FUN_140e8eda0(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_140e8eda0

// @f4 0x140e8ee10
namespace f4m_140e8ee10 {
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
Cursor* FUN_140e8ee10(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_140e8ee10

// @f4 0x140e8eff0
namespace f4m_140e8eff0 {
extern "C" void FUN_1414d7200(void* a, void* b, uint32_t c);
extern "C" void FUN_1417225a0(void* self);
extern "C" char DAT_14382a4d0;

struct Cls_140e8eff0 {
    void* data;
    int32_t size;
    uint32_t flags;
};

extern "C" void* FUN_140e8eff0(Cls_140e8eff0* self)
{
    uint32_t cap = self->flags & 0x3FFFFFFF;
    if (static_cast<uint32_t>(self->size) == cap) {
        FUN_1414d7200(&DAT_14382a4d0, self, 0x70);
    }
    void* item = reinterpret_cast<uint8_t*>(self->data) + static_cast<int64_t>(self->size) * 0x70;
    if (item != nullptr) {
        FUN_1417225a0(item);
    }
    void* result = reinterpret_cast<uint8_t*>(self->data) + static_cast<int64_t>(self->size) * 0x70;
    self->size = self->size + 1;
    return result;
}
}   // namespace f4m_140e8eff0
