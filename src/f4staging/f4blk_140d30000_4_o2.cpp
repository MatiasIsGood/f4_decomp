// src/f4staging/f4blk_140d30000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include <cstdint>

// @f4 0x140d34000
namespace f4m_140d34000 {
// Takes the spin lock (0: no timeout).  src: reasoned name
void FUN_1400244d0(BSSpinLock* lock, uint32_t spins) throw();

// Releases one hold of the lock; the last hold clears the owner first.  src: modding community (BSSpinLock::Unlock)
inline void UnlockSpin(BSSpinLock* lock)
{
    lock->Unlock();
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { FUN_1400244d0(lock, 0); }
    ~AutoLock() { if (lock) UnlockSpin(lock); }
};

// A reference-counted object.  src: reasoned name
struct Counted {
    char unknown000[0x30];
    volatile long refCount;
};

// A counted pointer.  src: reasoned name
struct CountedPtr {
    Counted* object;
    static Counted* Acquire(Counted* o)
    {
        if (o)
            _InterlockedIncrement(&o->refCount);
        return o;
    }
    CountedPtr(const CountedPtr& other) : object(other.object)
    {
        object = Acquire(other.object);
    }
};

// A pool of queued pointers.  src: reasoned name
struct PointerPool {
    char unknown000[8];
};

// A queue of pointers guarded by a lock.  src: reasoned name
struct PointerQueue {
    char unknown000[0xe00];
    BSSpinLock lock;
    PointerPool pool;
};

bool FUN_140d2caa0(PointerQueue* queue) throw();
CountedPtr* FUN_140d353b0(PointerPool* pool) throw();

// Queues a copy of the pointer unless the queue is shut down.
void FUN_140d34000(PointerQueue* queue, const CountedPtr* item)
{
    if (FUN_140d2caa0(queue))
        return;
    AutoLock guard(&queue->lock);
    CountedPtr* slot = FUN_140d353b0(&queue->pool);
    if (slot)
        new (slot) CountedPtr(*item);
}
}   // namespace f4m_140d34000

// @f4 0x140d34630
namespace f4m_140d34630 {
// Reports the fixed block size of 64 bytes.
int FUN_140d34630()
{
    return 0x40;
}
}   // namespace f4m_140d34630

// @f4 0x140d34640
namespace f4m_140d34640 {
// Reports the fixed block size of 64 bytes.
int FUN_140d34640()
{
    return 0x40;
}
}   // namespace f4m_140d34640

// @f4 0x140d34650
namespace f4m_140d34650 {
// Reports the fixed block size of 64 bytes.
int FUN_140d34650()
{
    return 0x40;
}
}   // namespace f4m_140d34650

// @f4 0x140d34660
namespace f4m_140d34660 {
// src: reasoned — constant 0x40
int FUN_140d34660()
{
    return 0x40;
}
}   // namespace f4m_140d34660

// @f4 0x140d34670
namespace f4m_140d34670 {
// src: reasoned name - the queue's element capacity, a compile-time policy value.
int FUN_140d34670()
{
    return 0x40;
}
}   // namespace f4m_140d34670

// @f4 0x140d34680
namespace f4m_140d34680 {
// Reports the fixed element size of 4 bytes.
int FUN_140d34680()
{
    return 4;
}
}   // namespace f4m_140d34680

// @f4 0x140d34690
namespace f4m_140d34690 {
// src: reasoned name - the queue's element capacity, a compile-time policy value.
int FUN_140d34690()
{
    return 0x20;
}
}   // namespace f4m_140d34690

// @f4 0x140d346a0
namespace f4m_140d346a0 {
// src: reasoned name - the queue's element capacity, a compile-time policy value.
int FUN_140d346a0()
{
    return 0x40;
}
}   // namespace f4m_140d346a0

// @f4 0x140d346b0
namespace f4m_140d346b0 {
// src: reasoned name - the queue's element capacity, a compile-time policy value.
int FUN_140d346b0()
{
    return 0x840;
}
}   // namespace f4m_140d346b0

// @f4 0x140d346c0
namespace f4m_140d346c0 {
// Returns the fixed value 0x810; what the value means is not known yet.
int FUN_140d346c0()
{
    return 0x810;
}
}   // namespace f4m_140d346c0

// @f4 0x140d346d0
namespace f4m_140d346d0 {
// Returns zero.
int FUN_140d346d0() { return 0; }
}   // namespace f4m_140d346d0

// @f4 0x140d346e0
namespace f4m_140d346e0 {
// Returns zero.
int FUN_140d346e0() { return 0; }
}   // namespace f4m_140d346e0

// @f4 0x140d346f0
namespace f4m_140d346f0 {
// Returns zero.
int FUN_140d346f0() { return 0; }
}   // namespace f4m_140d346f0

// @f4 0x140d34700
namespace f4m_140d34700 {
// Returns zero.
int FUN_140d34700() { return 0; }
}   // namespace f4m_140d34700

// @f4 0x140d34710
namespace f4m_140d34710 {
// Returns zero.
int FUN_140d34710() { return 0; }
}   // namespace f4m_140d34710

// @f4 0x140d34720
namespace f4m_140d34720 {
// Returns zero.
int FUN_140d34720() { return 0; }
}   // namespace f4m_140d34720

// @f4 0x140d34730
namespace f4m_140d34730 {
// Returns zero.
int FUN_140d34730() { return 0; }
}   // namespace f4m_140d34730

// @f4 0x140d34740
namespace f4m_140d34740 {
// Returns zero.
int FUN_140d34740() { return 0; }
}   // namespace f4m_140d34740

// @f4 0x140d34750
namespace f4m_140d34750 {
// Returns the fixed size 0x800.
int FUN_140d34750()
{
    return 0x800;
}
}   // namespace f4m_140d34750

// @f4 0x140d34760
namespace f4m_140d34760 {
// Returns the fixed size 0x800.
int FUN_140d34760()
{
    return 0x800;
}
}   // namespace f4m_140d34760

// @f4 0x140d34770
namespace f4m_140d34770 {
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
void FUN_140d34770(EventSinkLists* source, void* sink)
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
}   // namespace f4m_140d34770

// @f4 0x140d34940
namespace f4m_140d34940 {
void FUN_140d34940(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140d34940

// @f4 0x140d349a0
namespace f4m_140d349a0 {
struct Node
{
    uint8_t unknown000[0x800];
    Node* unknown800;
};

struct Object
{
    Node* unknown000;
    Object* unknown008;
    Node* unknown010;
    Node* unknown018;
    Node* unknown020;
    Node* unknown028;
};

void FUN_141b137e0(Object* object, Node* node);

void FUN_140d349a0(Object* object, bool flag)
{
    Node* node = object->unknown000;
    Node* next = node->unknown800;
    if (node == object->unknown010)
    {
        object->unknown008 = object;
        object->unknown020 = NULL;
        object->unknown028 = NULL;
        object->unknown010 = NULL;
    }
    else
    {
        object->unknown028 = next;
    }
    if (flag)
    {
        FUN_141b137e0(object, node);
        object->unknown000 = next;
    }
    else
    {
        Node* previous = object->unknown018;
        node->unknown800 = previous;
        Node* current = object->unknown000;
        object->unknown000 = next;
        object->unknown018 = current;
    }
}
}   // namespace f4m_140d349a0

// @f4 0x140d34a20
namespace f4m_140d34a20 {
struct QueuePage2048140d34a20 {
    void* entries[256];
    QueuePage2048140d34a20* next;
};

struct PagedPointerQueue2048140d34a20 {
    QueuePage2048140d34a20* first;
    QueuePage2048140d34a20** tailLink;
    QueuePage2048140d34a20* last;
    QueuePage2048140d34a20* recycled;
    void** writeCursor;
    QueuePage2048140d34a20* readPage;
};

void FUN_141b137e0(PagedPointerQueue2048140d34a20* queue, QueuePage2048140d34a20* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048_140d34a20(PagedPointerQueue2048140d34a20* queue, bool releaseMemory)
{
    QueuePage2048140d34a20* page = queue->first;
    QueuePage2048140d34a20* next = page->next;
    if (page == queue->last) {
        queue->tailLink = &queue->first;
        queue->writeCursor = nullptr;
        queue->readPage = nullptr;
        queue->last = nullptr;
    } else {
        queue->readPage = next;
    }

    if (releaseMemory) {
        FUN_141b137e0(queue, page);
        queue->first = next;
    } else {
        page->next = queue->recycled;
        QueuePage2048140d34a20* recycledPage = queue->first;
        queue->first = next;
        queue->recycled = recycledPage;
    }
}
}   // namespace f4m_140d34a20

// @f4 0x140d34aa0
namespace f4m_140d34aa0 {
extern "C" void FUN_141b137e0(void* q, void* blk);
struct Block {
    char data[0x1000];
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
void FUN_140d34aa0(Queue* q, bool freeBlk) {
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
}   // namespace f4m_140d34aa0

// @f4 0x140d34b20
namespace f4m_140d34b20 {
extern "C" void FUN_141b137e0(void* q, void* blk);
struct Block {
    char data[0x400];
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
void FUN_140d34b20(Queue* q, bool freeBlk) {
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
}   // namespace f4m_140d34b20

// @f4 0x140d34ba0
namespace f4m_140d34ba0 {
struct QueuePage2048 {
    void* entries[256];
    QueuePage2048* next;
};

struct PagedPointerQueue2048 {
    QueuePage2048* first;
    QueuePage2048** tailLink;
    QueuePage2048* last;
    QueuePage2048* recycled;
    void** writeCursor;
    QueuePage2048* readPage;
};

void FUN_141b137e0(PagedPointerQueue2048* queue, QueuePage2048* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048(PagedPointerQueue2048* queue, bool releaseMemory)
{
    QueuePage2048* page = queue->first;
    QueuePage2048* next = page->next;
    if (page == queue->last) {
        queue->tailLink = &queue->first;
        queue->writeCursor = nullptr;
        queue->readPage = nullptr;
        queue->last = nullptr;
    } else {
        queue->readPage = next;
    }

    if (releaseMemory) {
        FUN_141b137e0(queue, page);
        queue->first = next;
    } else {
        page->next = queue->recycled;
        QueuePage2048* recycledPage = queue->first;
        queue->first = next;
        queue->recycled = recycledPage;
    }
}
}   // namespace f4m_140d34ba0

// @f4 0x140d34c20
namespace f4m_140d34c20 {
struct QueuePage2048140d34c20 {
    void* entries[256];
    QueuePage2048140d34c20* next;
};

struct PagedPointerQueue2048140d34c20 {
    QueuePage2048140d34c20* first;
    QueuePage2048140d34c20** tailLink;
    QueuePage2048140d34c20* last;
    QueuePage2048140d34c20* recycled;
    void** writeCursor;
    QueuePage2048140d34c20* readPage;
};

void FUN_141b137e0(PagedPointerQueue2048140d34c20* queue, QueuePage2048140d34c20* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048_140d34c20(PagedPointerQueue2048140d34c20* queue, bool releaseMemory)
{
    QueuePage2048140d34c20* page = queue->first;
    QueuePage2048140d34c20* next = page->next;
    if (page == queue->last) {
        queue->tailLink = &queue->first;
        queue->writeCursor = nullptr;
        queue->readPage = nullptr;
        queue->last = nullptr;
    } else {
        queue->readPage = next;
    }

    if (releaseMemory) {
        FUN_141b137e0(queue, page);
        queue->first = next;
    } else {
        page->next = queue->recycled;
        QueuePage2048140d34c20* recycledPage = queue->first;
        queue->first = next;
        queue->recycled = recycledPage;
    }
}
}   // namespace f4m_140d34c20

// @f4 0x140d34ca0
namespace f4m_140d34ca0 {
// BSTObjectArena<NiPointer<BSCloneReserver>,BSTObjectArenaHeapAlloc,256>::RemoveHeadPage  // src: PDB 1.10.155

void FUN_141b137e0(__int64, __int64);  // BSTObjectArenaHeapAlloc::Deallocate

struct BSTObjectArenaHeapAlloc
{
    void FUN_141b137e0(void* page);
};

// Arena of 256 NiPointer<BSCloneReserver> objects per page; the page links its next page after the buffer.
struct BSTObjectArena : public BSTObjectArenaHeapAlloc
{
    struct Page
    {
        char cBuffer[0x800];
        Page* pNext;
    };

    Page* pHead;          // 00
    Page** ppTail;        // 08
    Page* pCurr;          // 10
    Page* pAvail;         // 18
    char* pCurrAddPos;    // 20
    char* pCurrHeadPos;   // 28
    unsigned int Size;    // 30

    void FUN_140d34ca0(bool abFreeMemory);
};

void BSTObjectArena::FUN_140d34ca0(bool abFreeMemory)
{
    Page* pHead = this->pHead;
    Page* pNext = pHead->pNext;
    if (pHead == this->pCurr)
    {
        this->ppTail = (Page**)this;
        this->pCurrAddPos = nullptr;
        this->pCurrHeadPos = nullptr;
        this->pCurr = nullptr;
    }
    else
    {
        this->pCurrHeadPos = (char*)pNext;
    }
    if (abFreeMemory)
    {
        this->FUN_141b137e0(pHead);
        this->pHead = pNext;
    }
    else
    {
        pHead->pNext = this->pAvail;
        Page* oldHead = this->pHead;
        this->pHead = pNext;
        this->pAvail = oldHead;
    }
}
}   // namespace f4m_140d34ca0

// @f4 0x140d34d20
namespace f4m_140d34d20 {
struct QueuePage2048140d34d20 {
    void* entries[256];
    QueuePage2048140d34d20* next;
};

struct PagedPointerQueue2048140d34d20 {
    QueuePage2048140d34d20* first;
    QueuePage2048140d34d20** tailLink;
    QueuePage2048140d34d20* last;
    QueuePage2048140d34d20* recycled;
    void** writeCursor;
    QueuePage2048140d34d20* readPage;
};

void FUN_141b137e0(PagedPointerQueue2048140d34d20* queue, QueuePage2048140d34d20* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048_140d34d20(PagedPointerQueue2048140d34d20* queue, bool releaseMemory)
{
    QueuePage2048140d34d20* page = queue->first;
    QueuePage2048140d34d20* next = page->next;
    if (page == queue->last) {
        queue->tailLink = &queue->first;
        queue->writeCursor = nullptr;
        queue->readPage = nullptr;
        queue->last = nullptr;
    } else {
        queue->readPage = next;
    }

    if (releaseMemory) {
        FUN_141b137e0(queue, page);
        queue->first = next;
    } else {
        page->next = queue->recycled;
        QueuePage2048140d34d20* recycledPage = queue->first;
        queue->first = next;
        queue->recycled = recycledPage;
    }
}
}   // namespace f4m_140d34d20

// @f4 0x140d34da0
namespace f4m_140d34da0 {
struct QueuePage2048140d34da0 {
    void* entries[256];
    QueuePage2048140d34da0* next;
};

struct PagedPointerQueue2048140d34da0 {
    QueuePage2048140d34da0* first;
    QueuePage2048140d34da0** tailLink;
    QueuePage2048140d34da0* last;
    QueuePage2048140d34da0* recycled;
    void** writeCursor;
    QueuePage2048140d34da0* readPage;
};

void FUN_141b137e0(PagedPointerQueue2048140d34da0* queue, QueuePage2048140d34da0* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048_140d34da0(PagedPointerQueue2048140d34da0* queue, bool releaseMemory)
{
    QueuePage2048140d34da0* page = queue->first;
    QueuePage2048140d34da0* next = page->next;
    if (page == queue->last) {
        queue->tailLink = &queue->first;
        queue->writeCursor = nullptr;
        queue->readPage = nullptr;
        queue->last = nullptr;
    } else {
        queue->readPage = next;
    }

    if (releaseMemory) {
        FUN_141b137e0(queue, page);
        queue->first = next;
    } else {
        page->next = queue->recycled;
        QueuePage2048140d34da0* recycledPage = queue->first;
        queue->first = next;
        queue->recycled = recycledPage;
    }
}
}   // namespace f4m_140d34da0

// @f4 0x140d34e20
namespace f4m_140d34e20 {
struct QueuePage2048140d34e20 {
    void* entries[256];
    QueuePage2048140d34e20* next;
};

struct PagedPointerQueue2048140d34e20 {
    QueuePage2048140d34e20* first;
    QueuePage2048140d34e20** tailLink;
    QueuePage2048140d34e20* last;
    QueuePage2048140d34e20* recycled;
    void** writeCursor;
    QueuePage2048140d34e20* readPage;
};

void FUN_141b137e0(PagedPointerQueue2048140d34e20* queue, QueuePage2048140d34e20* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048_140d34e20(PagedPointerQueue2048140d34e20* queue, bool releaseMemory)
{
    QueuePage2048140d34e20* page = queue->first;
    QueuePage2048140d34e20* next = page->next;
    if (page == queue->last) {
        queue->tailLink = &queue->first;
        queue->writeCursor = nullptr;
        queue->readPage = nullptr;
        queue->last = nullptr;
    } else {
        queue->readPage = next;
    }

    if (releaseMemory) {
        FUN_141b137e0(queue, page);
        queue->first = next;
    } else {
        page->next = queue->recycled;
        QueuePage2048140d34e20* recycledPage = queue->first;
        queue->first = next;
        queue->recycled = recycledPage;
    }
}
}   // namespace f4m_140d34e20

// @f4 0x140d34ea0
namespace f4m_140d34ea0 {
extern "C" void* FUN_141b13790(void*, uint32_t sz);
struct Block {
    char data[0x800];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* FUN_140d34ea0(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x800) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)FUN_141b13790(q, 0x808);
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
    q->cur += 0x8;
    return slot;
}
}   // namespace f4m_140d34ea0

// @f4 0x140d34f30
namespace f4m_140d34f30 {
extern "C" void* FUN_141b13790(void*, uint32_t sz);
struct Block {
    char data[0x800];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* FUN_140d34f30(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x800) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)FUN_141b13790(q, 0x808);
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
    q->cur += 0x8;
    return slot;
}
}   // namespace f4m_140d34f30

// @f4 0x140d34fc0
namespace f4m_140d34fc0 {
extern "C" uint8_t* FUN_141b13790(void* alloc, uint32_t sz);

void* FUN_140d34fc0(uint8_t* pool)
{
    uint8_t* cur_blk = *reinterpret_cast<uint8_t**>(pool + 0x10);
    if (!cur_blk || *reinterpret_cast<uint8_t**>(pool + 0x20) == cur_blk + 4096) {
        uint8_t* blk = *reinterpret_cast<uint8_t**>(pool + 0x18);
        if (blk) {
            *reinterpret_cast<uint8_t**>(pool + 0x18) = *reinterpret_cast<uint8_t**>(blk + 4096);
        } else {
            blk = FUN_141b13790(pool, 4104);
        }
        if (blk) {
            *reinterpret_cast<uint8_t**>(blk + 4096) = nullptr;
            **reinterpret_cast<uint8_t***>(pool + 8) = blk;
            *reinterpret_cast<uint8_t**>(pool + 8) = blk + 4096;
        }
        *reinterpret_cast<uint8_t**>(pool + 0x10) = blk;
        *reinterpret_cast<uint8_t**>(pool + 0x20) = blk;
        if (!*reinterpret_cast<uint8_t**>(pool + 0x28)) {
            *reinterpret_cast<uint8_t**>(pool + 0x28) = blk;
        }
    }
    void* res = *reinterpret_cast<void**>(pool + 0x20);
    ++(*reinterpret_cast<uint32_t*>(pool + 0x30));
    *reinterpret_cast<uint8_t**>(pool + 0x20) = static_cast<uint8_t*>(res) + 16;
    return res;
}
}   // namespace f4m_140d34fc0
