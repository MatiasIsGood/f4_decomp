// src/f4staging/f4blk_141710000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>

// @f4 0x141716010
namespace f4m_141716010 {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct RingQueue_141716010 {
    void* slots[128];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop_141716010(RingQueue_141716010* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x7f);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x7f] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace f4m_141716010

// @f4 0x1417160c0
namespace f4m_1417160c0 {
// Does nothing (an empty override or callback).
void FUN_1417160c0()
{
}
}   // namespace f4m_1417160c0

// @f4 0x1417160d0
namespace f4m_1417160d0 {
// Does nothing (an empty override or callback).
void FUN_1417160d0()
{
}
}   // namespace f4m_1417160d0

// @f4 0x141716890
namespace f4m_141716890 {
extern __declspec(thread) volatile int DAT_146a8c9c0;

// src: reasoned; touches the thread-local value (reads it and writes it back). Name unknown.
void FUN_141716890()
{
    DAT_146a8c9c0 = DAT_146a8c9c0;
}
}   // namespace f4m_141716890

// @f4 0x1417168b0
namespace f4m_1417168b0 {
// Always false (a trivial override).
bool FUN_1417168b0()
{
    return false;
}
}   // namespace f4m_1417168b0

// @f4 0x1417168c0
namespace f4m_1417168c0 {
struct RefObject
{
    virtual void unknown000(uint32_t decrement) = 0;
    uint8_t unknown008[0x28];
    long refCount;
};

struct RefPointerSlot
{
    RefObject* pointer;
};

uint32_t FUN_1417168c0(RefPointerSlot* self, RefPointerSlot* source, RefPointerSlot* target)
{
    RefObject* oldPointer = target->pointer;
    RefObject* newPointer = source->pointer;
    if (oldPointer != newPointer)
    {
        if (newPointer != NULL)
            _InterlockedIncrement(&newPointer->refCount);
        target->pointer = newPointer;
        if (oldPointer != NULL)
        {
            if (_InterlockedDecrement(&oldPointer->refCount) == 0)
                oldPointer->unknown000(1);
        }
    }
    return 0;
}
}   // namespace f4m_1417168c0

// @f4 0x1417169c0
namespace f4m_1417169c0 {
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

bool FUN_1417151b0(PointerQueue* queue) throw();
CountedPtr* FUN_1417171b0(PointerPool* pool) throw();

// Queues a copy of the pointer unless the queue is shut down.
void FUN_1417169c0(PointerQueue* queue, const CountedPtr* item)
{
    if (FUN_1417151b0(queue))
        return;
    AutoLock guard(&queue->lock);
    CountedPtr* slot = FUN_1417171b0(&queue->pool);
    if (slot)
        new (slot) CountedPtr(*item);
}
}   // namespace f4m_1417169c0

// @f4 0x141716b90
namespace f4m_141716b90 {
// Returns the fixed value 0x40; what the value means is not known yet.
int FUN_141716b90()
{
    return 0x40;
}
}   // namespace f4m_141716b90

// @f4 0x141716ba0
namespace f4m_141716ba0 {
// src: reasoned; a stub that reports no value.
int FUN_141716ba0()
{
    return 0;
}
}   // namespace f4m_141716ba0

// @f4 0x141716bb0
namespace f4m_141716bb0 {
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
void FUN_141717390(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_141716bb0(ScatterTable* table)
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
			FUN_141717390(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141716bb0

// @f4 0x141716cc0
namespace f4m_141716cc0 {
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
void FUN_1417174e0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_141716cc0(ScatterTable* table)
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
			FUN_1417174e0(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141716cc0

// @f4 0x141716e50
namespace f4m_141716e50 {
struct UnkTable_141716e50
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_141716e50
{
    uint64_t unk00;
    UnkTable_141716e50 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_141711bc0(UnkTable_141716e50* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_141716e50(UnkOwner_141716e50* owner, uint64_t* key)
{
    UnkTable_141716e50* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_141711bc0(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_141716e50

// @f4 0x141716ea0
namespace f4m_141716ea0 {
uintptr_t FUN_141711bc0(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_141716ea0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_141711bc0(self, a, b, c, scratch);
}
}   // namespace f4m_141716ea0

// @f4 0x141716ec0
namespace f4m_141716ec0 {
struct QueuePage2048141716ec0 {
    void* entries[256];
    QueuePage2048141716ec0* next;
};

struct PagedPointerQueue2048141716ec0 {
    QueuePage2048141716ec0* first;
    QueuePage2048141716ec0** tailLink;
    QueuePage2048141716ec0* last;
    QueuePage2048141716ec0* recycled;
    void** writeCursor;
    QueuePage2048141716ec0* readPage;
};

void FUN_141b137e0(PagedPointerQueue2048141716ec0* queue, QueuePage2048141716ec0* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048_141716ec0(PagedPointerQueue2048141716ec0* queue, bool releaseMemory)
{
    QueuePage2048141716ec0* page = queue->first;
    QueuePage2048141716ec0* next = page->next;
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
        QueuePage2048141716ec0* recycledPage = queue->first;
        queue->first = next;
        queue->recycled = recycledPage;
    }
}
}   // namespace f4m_141716ec0

// @f4 0x141716f40
namespace f4m_141716f40 {
// Header of the key hash table; the 0x18-byte entries themselves sit in the
// block at 0x20 and are chained per bucket.
// src: reasoned name (field use taken from the routine that walks the chains)
struct ScatterTable {
    uint32_t unk00;
    uint32_t bucketMask;  // 0x04: bucket count - 1
    uint32_t entryCount;  // 0x08
    uint32_t unk0C;
    void* chainEnd;  // 0x10: ends every bucket chain
    uint64_t unk18;
    void* buckets;  // 0x20
};

void FUN_141b10830(uint64_t* outHash, uint64_t keyValue, uint32_t seed);
bool FUN_141711bc0(ScatterTable* table, void* buckets, uint32_t hash, void* key, uint32_t& entryIndex);

// Adds the key to the table: hashes the key's id, then inserts it into the
// bucket chain that the hash selects.
void FUN_141716f40(ScatterTable* self, void* key)
{
    uint32_t entryIndex;
    uint64_t hash;
    FUN_141b10830(&hash, *(uint64_t*)key, 0);
    FUN_141711bc0(self, self->buckets, static_cast<uint32_t>(hash), key, entryIndex);
}
}   // namespace f4m_141716f40
