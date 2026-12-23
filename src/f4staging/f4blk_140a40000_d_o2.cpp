// src/f4staging/f4blk_140a40000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x140a4d0c0
namespace f4m_140a4d0c0 {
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
void FUN_140a4d0c0(EventSinkLists* source, void* sink)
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
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140a4d0c0

// @f4 0x140a4d270
namespace f4m_140a4d270 {
extern const unsigned char DAT_142c4a948[];

void FUN_1400244d0(BSSpinLock* lock, const char* id);  // BSSpinLock::Lock  // src: PDB 1.10.155

struct BSTEventSink  // src: PDB 1.10.155
{
    virtual ~BSTEventSink() throw();
    virtual uint32_t ProcessEvent(const void* arEvent, void* arSource);
};

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase  // src: PDB 1.10.155
{
    uint32_t Find(const T& item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < this->size && index == 0xFFFFFFFF; ++i) {
            if (((const T*)this->data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void QRemove(uint32_t index)
    {
        uint32_t count = 1;
        uint32_t tail = this->size - index - 1;
        if (tail < count) {
            count = tail;
        }
        this->MoveItems(this->data, index, this->size - count, count, sizeof(T));
        --this->size;
    }
};

struct BSTEventSource  // src: PDB 1.10.155
{
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;
};

struct AllocatorFunctorStorage
{
    const void* vftable;
    void* allocator;
};

// BSTEventSource<CanDisplayNextHUDMessage>::RegisterSink  // src: PDB 1.10.155
void FUN_140a4d270(BSTEventSource* this_, BSTEventSink* pSink)
{
    if (pSink == nullptr)
        return;

    FUN_1400244d0(&this_->mLock, nullptr);

    BSTArray<BSTEventSink*>* target;
    if (this_->cNotifying > 0) {
        target = &this_->pPendingRegistersA;
        if (target->Find(pSink) == 0xFFFFFFFF) {
            AllocatorFunctorStorage functor;
            functor.vftable = DAT_142c4a948;
            functor.allocator = target;
            uint32_t index = target->AddUninitialized(
                reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                target->capacity, 8);
            if (index != 0xFFFFFFFF) {
                BSTEventSink** dest = (BSTEventSink**)target->data + index;
                if (dest)
                    *dest = pSink;
            }
        }
    } else {
        target = &this_->pSinksA;
        if (target->Find(pSink) == 0xFFFFFFFF) {
            AllocatorFunctorStorage functor;
            functor.vftable = DAT_142c4a948;
            functor.allocator = target;
            uint32_t index = target->AddUninitialized(
                reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                target->capacity, 8);
            if (index != 0xFFFFFFFF) {
                BSTEventSink** dest = (BSTEventSink**)target->data + index;
                if (dest)
                    *dest = pSink;
            }
        }
    }

    uint32_t unregIndex = this_->pPendingUnregistersA.Find(pSink);
    if (unregIndex != 0xFFFFFFFF) {
        this_->pPendingUnregistersA.QRemove(unregIndex);
    }

    long lockCount = this_->mLock.lockCount;
    if (lockCount - 1 == 0) {
        this_->mLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&this_->mLock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&this_->mLock.lockCount);
    }
}
}   // namespace f4m_140a4d270

// @f4 0x140a4d420
namespace f4m_140a4d420 {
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
void FUN_140a4d420(EventSinkLists* source, void* sink)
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
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140a4d420

// @f4 0x140a4d5d0
namespace f4m_140a4d5d0 {
void FUN_140a4d5d0(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140a4d5d0

// @f4 0x140a4d630
namespace f4m_140a4d630 {
void FUN_140a4d630(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140a4d630

// @f4 0x140a4d690
namespace f4m_140a4d690 {
extern "C" void FUN_141b137e0(void* q, void* blk);
struct Block {
    char data[0xc0];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
};
void FUN_140a4d690(Queue* q, bool freeBlk) {
    Block* h = q->head;
    Block* next = h->next;
    if (h == q->tail) {
        q->tailLink = &q->head;
        q->cur = 0;
        q->first = 0;
        q->tail = 0;
    } else {
        q->first = (char*)next;
    }
    if (freeBlk) {
        FUN_141b137e0(q, h);
        q->head = next;
    } else {
        h->next = q->freeList;
        q->freeList = q->head;
        q->head = next;
    }
}
}   // namespace f4m_140a4d690

// @f4 0x140a4d710
namespace f4m_140a4d710 {
struct Node_140a4d710
{
    char pad000[0xc0];
    Node_140a4d710* next;           // 0xC0
};

struct Pool_140a4d710
{
    Node_140a4d710* head;           // 0x00
    Pool_140a4d710* self;           // 0x08
    Node_140a4d710* tail;           // 0x10
    Node_140a4d710* freeList;       // 0x18
    void* cursor20;                 // 0x20
    Node_140a4d710* cursor28;       // 0x28
};

void FUN_141b137e0(Pool_140a4d710* pool, Node_140a4d710* node);

// Removes the head node; frees it with FUN_141b137e0 when release is set, otherwise keeps it on the free list.
void FUN_140a4d710(Pool_140a4d710* pool, bool release)
{
    Node_140a4d710* node = pool->head;
    Node_140a4d710* next = node->next;
    if (node == pool->tail)
    {
        pool->self = pool;
        pool->cursor20 = 0;
        pool->cursor28 = 0;
        pool->tail = 0;
    }
    else
    {
        pool->cursor28 = next;
    }
    if (release)
    {
        FUN_141b137e0(pool, node);
        pool->head = next;
    }
    else
    {
        node->next = pool->freeList;
        Node_140a4d710* old = pool->head;
        pool->head = next;
        pool->freeList = old;
    }
}
}   // namespace f4m_140a4d710

// @f4 0x140a4d790
namespace f4m_140a4d790 {
// src: reasoned name. The allocator embedded at the start of the pool; 0x141b138a0 is its Allocate(size).
class EmbeddedPoolHeap18 {
public:
    void* FUN_141b13790(size_t size);

    void* unk00;  // 00
};

// src: reasoned name. One pool block: 8 items of 0x18 bytes, then the link to the next block.
struct PoolBlock18 {
    char items[0xc0];   // 00
    PoolBlock18* next;  // c0
};

// src: reasoned name. A pool of 0x18-byte items carved out of linked blocks.
struct ItemPool18 {
    EmbeddedPoolHeap18 heap;   // 00
    PoolBlock18** tail;        // 08  link field of the last block
    PoolBlock18* current;      // 10  block items are taken from
    PoolBlock18* freeBlocks;   // 18  blocks to reuse
    char* cursor;              // 20  next free item in the current block
    PoolBlock18* first;        // 28
    uint32_t count;            // 30
};

// src: reasoned name (one instance of a block-pool template). Returns room for one more item, starting a new
// block (reused or from the embedded allocator) when the current one is full.
void* FUN_140a4d790(ItemPool18* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 0xc0) {
        PoolBlock18* block = pool->freeBlocks;
        if (block) {
            pool->freeBlocks = block->next;
        } else {
            block = static_cast<PoolBlock18*>(pool->heap.FUN_141b13790(sizeof(PoolBlock18)));
        }
        if (block) {
            block->next = 0;
            *pool->tail = block;
            pool->tail = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    char* item = pool->cursor;
    ++pool->count;
    pool->cursor = item + 0x18;
    return item;
}
}   // namespace f4m_140a4d790

// @f4 0x140a4d820
namespace f4m_140a4d820 {
// src: reasoned name. The allocator embedded at the start of the pool; 0x141b138a0 is its Allocate(size).
class EmbeddedPoolHeap18 {
public:
    void* FUN_141b13790(size_t size);

    void* unk00;  // 00
};

// src: reasoned name. One pool block: 8 items of 0x18 bytes, then the link to the next block.
struct PoolBlock18 {
    char items[0xc0];   // 00
    PoolBlock18* next;  // c0
};

// src: reasoned name. A pool of 0x18-byte items carved out of linked blocks.
struct ItemPool18 {
    EmbeddedPoolHeap18 heap;   // 00
    PoolBlock18** tail;        // 08  link field of the last block
    PoolBlock18* current;      // 10  block items are taken from
    PoolBlock18* freeBlocks;   // 18  blocks to reuse
    char* cursor;              // 20  next free item in the current block
    PoolBlock18* first;        // 28
    uint32_t count;            // 30
};

// src: reasoned name (one instance of a block-pool template). Returns room for one more item, starting a new
// block (reused or from the embedded allocator) when the current one is full.
void* FUN_140a4d820(ItemPool18* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 0xc0) {
        PoolBlock18* block = pool->freeBlocks;
        if (block) {
            pool->freeBlocks = block->next;
        } else {
            block = static_cast<PoolBlock18*>(pool->heap.FUN_141b13790(sizeof(PoolBlock18)));
        }
        if (block) {
            block->next = 0;
            *pool->tail = block;
            pool->tail = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    char* item = pool->cursor;
    ++pool->count;
    pool->cursor = item + 0x18;
    return item;
}
}   // namespace f4m_140a4d820

// @f4 0x140a4d8b0
namespace f4m_140a4d8b0 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. A value-event sink or source with a 0x18-byte optional value at +8, a flag at +0x20 and its
// lock at +0x28, seen as its fields.
struct LockedValueFields18 {
    void* vtable;      // 00
    char value[0x18];  // 08  the optional value (its flag is part of it)
    bool changed;      // 20
    char pad21[7];     // 21
    BSSpinLock lock;   // 28
};

void FUN_140a478c0(void* value, const void* event) throw();      // assigns the optional value from the event
void FUN_140a4b750(LockedValueFields18* source) throw();          // sends the new value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, stores the value and sends it to the sinks.
void FUN_140a4d8b0(LockedValueFields18* source, const void* event)
{
    BSAutoSpinLock locker(&source->lock);
    FUN_140a478c0(source->value, event);
    FUN_140a4b750(source);
}
}   // namespace f4m_140a4d8b0

// @f4 0x140a4d950
namespace f4m_140a4d950 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140a4d5d0(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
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

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void FUN_140a4d950(BSTEventSink* sink);
};

void BSTEventSource::FUN_140a4d950(BSTEventSink* sink) {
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
            FUN_140a4d5d0(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a4d950

// @f4 0x140a4daf0
namespace f4m_140a4daf0 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140a4d630(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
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

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void FUN_140a4daf0(BSTEventSink* sink);
};

void BSTEventSource::FUN_140a4daf0(BSTEventSink* sink) {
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
            FUN_140a4d630(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a4daf0

// @f4 0x140a4dc90
namespace f4m_140a4dc90 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140a47560(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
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

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void FUN_140a4dc90(BSTEventSink* sink);
};

void BSTEventSource::FUN_140a4dc90(BSTEventSink* sink) {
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
            FUN_140a47560(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a4dc90

// @f4 0x140a4de30
namespace f4m_140a4de30 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140a476e0(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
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

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void FUN_140a4de30(BSTEventSink* sink);
};

void BSTEventSource::FUN_140a4de30(BSTEventSink* sink) {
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
            FUN_140a476e0(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a4de30

// @f4 0x140a4dfd0
namespace f4m_140a4dfd0 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140a47800(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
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

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void FUN_140a4dfd0(BSTEventSink* sink);
};

void BSTEventSource::FUN_140a4dfd0(BSTEventSink* sink) {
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
            FUN_140a47800(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a4dfd0
