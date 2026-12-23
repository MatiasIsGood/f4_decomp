// src/f4staging/f4blk_141b20000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <stddef.h>
#include <emmintrin.h>

// @f4 0x141b25170
namespace f4m_141b25170 {
extern "C" void FUN_1400244d0(BSSpinLock* lock, const char* name);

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
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void FUN_141b25170(BSTEventSink* sink);
};

void BSTEventSource::FUN_141b25170(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(sink);
        }
    } else {
        if (sinks.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(sink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(sink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_141b25170

// @f4 0x141b25320
namespace f4m_141b25320 {
void FUN_141b25320(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_141b25320

// @f4 0x141b25380
namespace f4m_141b25380 {
void FUN_141b25380(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_141b25380

// @f4 0x141b253e0
namespace f4m_141b253e0 {
void FUN_141b253e0(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_141b253e0

// @f4 0x141b25440
namespace f4m_141b25440 {
struct Arena;

struct QueueEntry
{
    void* callback;
    void* context;
    void* argument;
};

struct EntryBlock
{
    QueueEntry entries[32];
    EntryBlock* next;
};

struct EntryPool
{
    Arena* arena;
    EntryBlock* firstBlock;
    EntryBlock** appendLink;
    EntryBlock* currentBlock;
    EntryBlock* freeBlocks;
    QueueEntry* nextEntry;
    QueueEntry* readCursor;
    uint32_t entryCount;
};

EntryBlock* FUN_141b138a0(EntryPool* pool, uint32_t size);

QueueEntry* FUN_141b25440(EntryPool* pool)
{
    if (!pool->currentBlock || pool->nextEntry == pool->currentBlock->entries + 32)
    {
        EntryBlock* block = pool->freeBlocks;
        if (block)
            pool->freeBlocks = block->next;
        else
            block = FUN_141b138a0(pool, sizeof(EntryBlock));

        if (block)
        {
            block->next = 0;
            *pool->appendLink = block;
            pool->appendLink = &block->next;
        }

        pool->currentBlock = block;
        pool->nextEntry = block ? block->entries : 0;
        if (!pool->readCursor)
            pool->readCursor = pool->nextEntry;
    }

    ++pool->entryCount;
    return pool->nextEntry++;
}
}   // namespace f4m_141b25440

// @f4 0x141b254f0
namespace f4m_141b254f0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980[];
void __fastcall FUN_141b0f450(char*, uint32_t*);
void __fastcall FUN_141b0f2e0(void*, void*, bool);
extern void* DAT_1458d0780;
void __fastcall FUN_141b21d70(void*, uint32_t);
bool __fastcall FUN_141b10ff0(void*, uint32_t, uint32_t);
bool __fastcall FUN_141b11070(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void __fastcall FUN_140d4cce0(void*, uint32_t, uint32_t);
}

struct RefObj {
    uint32_t index;
    volatile long refCount;
};

struct SmartPtr {
    RefObj* ptr;
    __forceinline SmartPtr() : ptr(0) {}
    __forceinline ~SmartPtr() {
        RefObj* p = ptr;
        if (p) {
            long rc = _InterlockedDecrement(&p->refCount);
            if (rc == 1) {
                FUN_141b21d70(DAT_1458d0780, p->index);
            } else if (rc == 0) {
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(DAT_1438cc980, p, false);
            }
        }
    }
};

struct SmartPtrHeapAlloc {
    SmartPtr* data;
    uint32_t capacity;
    uint32_t pad;
};

struct SmartPtrArray : public SmartPtrHeapAlloc {
    uint32_t size;

    __forceinline void ConstructItems(uint32_t start, uint32_t count) {
        SmartPtr* p = &data[start];
        if (count != 0) {
            size_t i = count;
            do {
                new (p) SmartPtr();
                ++p;
            } while (--i);
        }
    }

    __forceinline void Clear() {
        if (data) {
            SmartPtr* p = data;
            uint32_t count = size;
            if (count != 0) {
                size_t i = count;
                do {
                    p->~SmartPtr();
                    ++p;
                } while (--i);
            }
            size = 0;
        }
    }

    // src: PC_PDB_2019 0x141b254f0
    bool FUN_141b254f0(uint32_t newSize);
};

bool SmartPtrArray::FUN_141b254f0(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = FUN_141b10ff0(this, newSize, sizeof(SmartPtr));
        } else {
            ok = FUN_141b11070(this, newSize, size, 0, 0, sizeof(SmartPtr));
        }
        if (ok) {
            ConstructItems(size, newSize - size);
        }
    } else if (newSize < size) {
        FUN_140d4cce0(this, newSize, size - newSize);
    } else {
        ConstructItems(size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_141b254f0

// @f4 0x141b25670
namespace f4m_141b25670 {
struct Array_141b25670 : BSTArrayHeapAllocator, BSTArrayBase {
    void clear() {
        if (data) {
            size = 0;
        }
    }

    // src: reasoned name
    bool __fastcall Resize(uint32_t a_newSize);
};

extern "C" {
    bool __fastcall FUN_141b10ff0(void* a_alloc, uint32_t a_cap, uint32_t a_elemSz);
    bool __fastcall FUN_141b11070(void* a_alloc, uint32_t a_cap, uint32_t a_oldSize, uint32_t a_copyIdx, uint32_t a_zero, uint32_t a_elemSz);
}

static __forceinline void ConstructRange_141b25670(uint64_t* a_start, uint32_t a_count) {
    if (a_count != 0) {
        size_t i = a_count;
        do {
            new (a_start) uint64_t();
            ++a_start;
        } while (--i);
    }
}

bool __fastcall Array_141b25670::Resize(uint32_t a_newSize) {
    bool ok = true;
    if (a_newSize == 0) {
        clear();
    } else if (a_newSize == size) {
        ok = true;
    } else if (a_newSize > capacity) {
        if (capacity == 0) {
            ok = FUN_141b10ff0(this, a_newSize, sizeof(uint64_t));
        } else {
            ok = FUN_141b11070(this, a_newSize, size, 0, 0, sizeof(uint64_t));
        }
        if (ok) {
            ConstructRange_141b25670(reinterpret_cast<uint64_t*>(data) + size, a_newSize - size);
        }
    } else if (a_newSize >= size) {
        ConstructRange_141b25670(reinterpret_cast<uint64_t*>(data) + size, a_newSize - size);
    }
    if (ok) {
        size = a_newSize;
    }
    return ok;
}
}   // namespace f4m_141b25670

// @f4 0x141b25770
namespace f4m_141b25770 {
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

void FUN_141b25320(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void FUN_141b25770(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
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
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            FUN_141b25320(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_141b25770

// @f4 0x141b25910
namespace f4m_141b25910 {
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

void FUN_141b25380(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void FUN_141b25910(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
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
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            FUN_141b25380(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_141b25910

// @f4 0x141b25ab0
namespace f4m_141b25ab0 {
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

void FUN_141b253e0(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void FUN_141b25ab0(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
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
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            FUN_141b253e0(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_141b25ab0

// @f4 0x141b25df0
namespace f4m_141b25df0 {
extern "C" int32_t DAT_145b5bdbc;
extern "C" void FUN_141b2f5da(void* a, void* b);

// src: reasoned name
struct Self
{
    uint8_t m_auGap00[8];
};

// A one-word state block passed to the initialiser.  src: reasoned name
struct State
{
    int32_t m_nValue;
};

// src: reasoned name
Self* FUN_141b25df0(Self* self)
{
    ++DAT_145b5bdbc;
    State state = {};
    FUN_141b2f5da(NULL, &state);
    return self;
}
}   // namespace f4m_141b25df0

// @f4 0x141b25e20
namespace f4m_141b25e20 {
extern uint32_t DAT_145b5bdbc;

void FUN_141b25e20()
{
    if (DAT_145b5bdbc != 0) {
        DAT_145b5bdbc--;
    }
}
}   // namespace f4m_141b25e20

// @f4 0x141b25e40
namespace f4m_141b25e40 {
extern uint32_t DAT_145b5bdb8;

void FUN_141b25e40()
{
    DAT_145b5bdb8 = 0;
}
}   // namespace f4m_141b25e40

// @f4 0x141b25e60
namespace f4m_141b25e60 {
extern "C" void FUN_1400244d0(BSSpinLock* lock, uint32_t flags);

extern "C" BSSpinLock DAT_145b5be50;
extern "C" BSTArrayHeapAllocator DAT_145b5bdc0;
extern "C" uint32_t DAT_145b5bdd0;
extern "C" BSTArrayHeapAllocator DAT_145b5bdd8;
extern "C" uint32_t DAT_145b5bde8;
extern "C" BSTArrayHeapAllocator DAT_145b5bdf0;
extern "C" uint32_t DAT_145b5be00;
extern "C" BSTArrayHeapAllocator DAT_145b5be08;
extern "C" uint32_t DAT_145b5be18;
extern "C" BSTArrayHeapAllocator DAT_145b5be20;
extern "C" uint32_t DAT_145b5be30;
extern "C" BSTArrayHeapAllocator DAT_145b5be38;
extern "C" uint32_t DAT_145b5be48;
extern "C" volatile long DAT_145b5be54;

extern "C" void FUN_141b25e60()
{
    FUN_1400244d0(&DAT_145b5be50, 0);

    if (DAT_145b5bdc0.data != nullptr) {
        DAT_145b5bdc0.Deallocate();
        DAT_145b5bdd0 = 0;
    }
    if (DAT_145b5bdd8.data != nullptr) {
        DAT_145b5bdd8.Deallocate();
        DAT_145b5bde8 = 0;
    }
    if (DAT_145b5bdf0.data != nullptr) {
        DAT_145b5bdf0.Deallocate();
        DAT_145b5be00 = 0;
    }
    if (DAT_145b5be08.data != nullptr) {
        DAT_145b5be08.Deallocate();
        DAT_145b5be18 = 0;
    }
    if (DAT_145b5be20.data != nullptr) {
        DAT_145b5be20.Deallocate();
        DAT_145b5be30 = 0;
    }
    if (DAT_145b5be38.data != nullptr) {
        DAT_145b5be38.Deallocate();
        DAT_145b5be48 = 0;
    }

    long expected = DAT_145b5be54;
    if (expected - 1 == 0) {
        DAT_145b5be50.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_145b5be54, 0, expected);
    } else {
        _InterlockedDecrement(&DAT_145b5be54);
    }
}
}   // namespace f4m_141b25e60

// @f4 0x141b25f50
namespace f4m_141b25f50 {
struct Entry_1b25f50 {
    float val;
    uint32_t id;
};

struct Arr_1b25f50 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern BSSpinLock DAT_145b5be50;
extern uint32_t DAT_145b5bdb8;
extern Arr_1b25f50 DAT_145b5be08;
extern Arr_1b25f50 DAT_145b5bdf0;

uint32_t __fastcall target_141b25f50(uint32_t kind, float val) {
    DAT_145b5be50.Lock();
    uint32_t id = DAT_145b5bdb8;
    Entry_1b25f50 entry = { val, id };
    Entry_1b25f50* slot = 0;
    if (kind == 1) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&DAT_145b5be08.alloc);
        uint32_t idx = DAT_145b5be08.base.AddUninitialized(functor, DAT_145b5be08.alloc.capacity, sizeof(Entry_1b25f50));
        if (idx != static_cast<uint32_t>(-1)) {
            slot = static_cast<Entry_1b25f50*>(DAT_145b5be08.alloc.data) + idx;
        }
    } else {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&DAT_145b5bdf0.alloc);
        uint32_t idx = DAT_145b5bdf0.base.AddUninitialized(functor, DAT_145b5bdf0.alloc.capacity, sizeof(Entry_1b25f50));
        if (idx != static_cast<uint32_t>(-1)) {
            slot = static_cast<Entry_1b25f50*>(DAT_145b5bdf0.alloc.data) + idx;
        }
    }
    if (slot) {
        *slot = entry;
    }
    ++DAT_145b5bdb8;
    DAT_145b5be50.Unlock();
    return id;
}
}   // namespace f4m_141b25f50
