// src/f4staging/f4blk_141380000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include <new>
#include <windows.h>
#include <cstdlib>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x141383040
namespace f4m_141383040 {
struct LockedCaller_141383040;
typedef bool (*Fn_141383040)(LockedCaller_141383040* self, void* arg);
struct LockedCaller_141383040 { Fn_141383040* vtable; volatile long lock; bool CallLocked(void* arg); };
bool LockedCaller_141383040::CallLocked(void* arg) { for (;;) { bool got = _InterlockedCompareExchange(&lock, 1, 0) == 0; if (got) break; } _mm_mfence(); bool r = vtable[6](this, arg); _mm_mfence(); _InterlockedCompareExchange(&lock, 0, 1); return r; }
}   // namespace f4m_141383040

// @f4 0x141383090
namespace f4m_141383090 {
// BSTCommonMessageQueue<T>::Push(const T&): locks, forwards to the virtual
// PushInternal (slot 5) and unlocks.
class Queue_141383090
{
public:
	virtual void v00();
	virtual bool Push(const void* item);
	virtual void v10();
	virtual void v18();
	virtual void v20();
	virtual bool PushInternal(const void* item);
	bool FUN_141383090(const void* item);

	long lock;		// 0x08
};

bool Queue_141383090::FUN_141383090(const void* item)
{
	bool acquired;
	do {
		acquired = _InterlockedCompareExchange(&lock, 1, 0) == 0;
	} while (!acquired);
	_mm_mfence();
	bool result = PushInternal(item);
	_mm_mfence();
	_InterlockedCompareExchange(&lock, 0, 1);
	return result;
}
}   // namespace f4m_141383090

// @f4 0x1413831f0
namespace f4m_1413831f0 {
extern const unsigned int DAT_1436f1284;
extern long DAT_145add360;
extern unsigned int DAT_145add3b0;
extern const void* DAT_142d92988;
void FUN_142bf81f0();

class ScriptMap
{
public:
    ScriptMap()
        : m_size(0), m_freeCount(0), m_growThreshold(0), m_chainEnd(&DAT_1436f1284), m_table(0)
    {
    }

    ~ScriptMap();

    void* m_pAllocator;             // 0x00
    unsigned int m_pad08;           // 0x08
    unsigned int m_size;            // 0x0C
    unsigned int m_freeCount;       // 0x10
    unsigned int m_growThreshold;   // 0x14
    const void* m_chainEnd;         // 0x18
    void* m_pad20;                  // 0x20
    void* m_table;                  // 0x28
};

namespace
{
    struct CallbackLock : BSSpinLock
    {
        CallbackLock()
        {
            owningThread = 0;
            lockCount = 0;
        }
    };

    class ScriptFoundCallback
    {
    public:
        ScriptFoundCallback()
            : m_vftable(&DAT_142d92988), m_lock(CallbackLock())
        {
        }

    private:
        const void* m_vftable;      // 0x00
        CallbackLock m_lock;        // 0x08
        ScriptMap m_scripts;        // 0x10
    };
}

extern ScriptFoundCallback DAT_145add370;

// src: PC_PDB_2019 0x1413831f0
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance()
    {
        long& initBarrier = DAT_145add360;

        long state = initBarrier;
        if (state != 2)
        {
            state = _InterlockedCompareExchange(&initBarrier, 1, 0);
            if (state == 1)
            {
                unsigned int spin = 0;
                for (;;)
                {
                    if (spin < 10000)
                    {
                        ++spin;
                        Sleep(0);
                    }
                    else
                        Sleep(1);
                    const long newState = initBarrier;
                    state = newState;
                    if (newState != 1)
                        break;
                }
            }
        }

        if ((DAT_145add3b0 & 1) == 0)
        {
            DAT_145add3b0 |= 1;
            new (&DAT_145add370) T();
            atexit(FUN_142bf81f0);
        }

        if (state == 0)
        {
            _mm_mfence();
            initBarrier = 2;
        }
        return DAT_145add370;
    }
};

template class BSTSingletonImplicit<ScriptFoundCallback>;
}   // namespace f4m_1413831f0

// @f4 0x1413836c0
namespace f4m_1413836c0 {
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
void FUN_141383ab0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_1413836c0(ScatterTable* table)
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
			FUN_141383ab0(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_1413836c0

// @f4 0x1413837f0
namespace f4m_1413837f0 {
struct UnkTable_1413837f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1413837f0
{
    uint64_t unk00;
    UnkTable_1413837f0 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_141379ae0(UnkTable_1413837f0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_1413837f0(UnkOwner_1413837f0* owner, uint64_t* key)
{
    UnkTable_1413837f0* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_141379ae0(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1413837f0

// @f4 0x141383840
namespace f4m_141383840 {
uintptr_t FUN_141379ae0(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_141383840(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_141379ae0(self, a, b, c, scratch);
}
}   // namespace f4m_141383840

// @f4 0x141383860
namespace f4m_141383860 {
void FUN_141383860(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_141383860

// @f4 0x1413838c0
namespace f4m_1413838c0 {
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
void FUN_1413838c0(NodeQueue* queue, bool release)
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
}   // namespace f4m_1413838c0

// @f4 0x141383940
namespace f4m_141383940 {
extern "C" void FUN_141b138c0(void* queue, void* page);

struct Page_141383940 {
    uint8_t items[0x1010];
    Page_141383940* next;
};

struct ChunkQueue_141383940 {
    uint64_t unk00;
    Page_141383940* head;
    Page_141383940** tailNext;
    Page_141383940* tail;
    Page_141383940* freeList;
    uint8_t* headPtr;
    uint8_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_141383940(ChunkQueue_141383940* queue, bool freePages) {
    Page_141383940* cur = queue->head;
    Page_141383940* next = cur->next;
    if (cur == queue->tail) {
        queue->tailNext = &queue->head;
        queue->headPtr = 0;
        queue->curItem = 0;
        queue->tail = 0;
    } else {
        queue->curItem = next->items;
    }
    if (freePages) {
        FUN_141b138c0(queue, cur);
    } else {
        cur->next = queue->freeList;
        queue->freeList = queue->head;
    }
    queue->head = next;
}
}   // namespace f4m_141383940

// @f4 0x1413839c0
namespace f4m_1413839c0 {
struct HashMap_1413839c0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_141379ae0(HashMap_1413839c0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_1413839c0(HashMap_1413839c0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_141379ae0(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_1413839c0

// @f4 0x141383a10
namespace f4m_141383a10 {
// A block of 32 eight-byte slots followed by the link to the next block.
struct SlotBlock
{
    uint64_t slots[32];
    SlotBlock* next;  // 0x100
};

// Grows in fixed blocks; freed blocks are kept on a list for reuse.
struct SlotAllocator
{
    uint8_t unk00[0x10];
    SlotBlock** tailLink;    // 0x10
    SlotBlock* current;      // 0x18
    SlotBlock* freeBlocks;   // 0x20
    uint64_t* cursor;        // 0x28
    SlotBlock* firstBlock;   // 0x30
    uint32_t count;          // 0x38

    uint64_t* FUN_141383a10();
};

SlotBlock* FUN_141b138a0(SlotAllocator* allocator, size_t size);

// Hands out the next slot, starting a new (reused or freshly allocated) block when the current one is full.
uint64_t* SlotAllocator::FUN_141383a10()
{
    if (!current || cursor == current->slots + 32)
    {
        SlotBlock* block = freeBlocks;
        if (block)
            freeBlocks = block->next;
        else
            block = FUN_141b138a0(this, sizeof(SlotBlock));
        if (block)
        {
            block->next = 0;
            *tailLink = block;
            tailLink = &block->next;
        }
        current = block;
        cursor = block->slots;
        if (!firstBlock)
            firstBlock = block;
    }
    uint64_t* slot = cursor;
    ++count;
    cursor = slot + 1;
    return slot;
}
}   // namespace f4m_141383a10

// @f4 0x141383ab0
namespace f4m_141383ab0 {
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

extern ScatterEntry* FUN_1413821d0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_141383ab0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_1413821d0(table, entries);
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
}   // namespace f4m_141383ab0

// @f4 0x141383c00
namespace f4m_141383c00 {
struct HashMap_141383c00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_14137c000(HashMap_141383c00* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1413836c0(HashMap_141383c00* map);

void FUN_141383c00(HashMap_141383c00* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14137c000(map, map->entries, keyHash, key, value, &result))
        FUN_1413836c0(map);
}
}   // namespace f4m_141383c00

// @f4 0x141383cc0
namespace f4m_141383cc0 {
struct SpinLockGuard {
    explicit SpinLockGuard(BSSpinLock* spinLock) : target(spinLock) { target->Lock(); }
    ~SpinLockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};


void FUN_141383cc0(int64_t argument1)
{
  uint32_t *value1;

  value1 = (uint32_t *)(argument1 + 0x10);
  SpinLockGuard guard((BSSpinLock *)(value1));
  *(int *)(argument1 + 0x18) = *(int *)(argument1 + 0x18) + 1;

  return;
}
}   // namespace f4m_141383cc0

// @f4 0x141383e10
namespace f4m_141383e10 {
void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock_141383e10
{
    explicit BSAutoLock_141383e10(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_141383e10() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Data_141383e10
{
    uint32_t pad00;
    uint32_t a;                 // 0x04
    uint32_t b;                 // 0x08
    uint32_t c;                 // 0x0c
    uint64_t d;                 // 0x10
    uint64_t pad18;
    uint64_t e;                 // 0x20
};

struct Other_141383e10
{
    uint64_t pad00;
    Data_141383e10 data;        // 0x08
};

template <class T>
static inline void Swap_141383e10(T& x, T& y)
{
    T tmp = y;
    y = x;
    x = tmp;
}

struct Owner_141383e10
{
    uint64_t pad00;
    BSSpinLock lock;            // 0x08
    char pad10[0x18 - 0x10];
    Data_141383e10 data;        // 0x18

    void FUN_141383e10(Other_141383e10* other);
};

void Owner_141383e10::FUN_141383e10(Other_141383e10* other)
{
    BSAutoLock_141383e10 guard(&lock);
    Data_141383e10* o = other ? &other->data : 0;
    Swap_141383e10(data.a, o->a);
    Swap_141383e10(data.b, o->b);
    Swap_141383e10(data.c, o->c);
    Swap_141383e10(data.d, o->d);
    Swap_141383e10(data.e, o->e);
}
}   // namespace f4m_141383e10

// @f4 0x141383ef0
namespace f4m_141383ef0 {
namespace GameScript {
class DelayFunctor;
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T>
class BSTMessageQueue {
public:
    virtual ~BSTMessageQueue();
    virtual bool Push(const T& aMessage) = 0;
    virtual bool TryPush(const T& aMessage) = 0;
    virtual bool Pop(T& aMessage) = 0;
    virtual bool TryPop(T& aMessage) = 0;
};

template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T> {
public:
    virtual bool Push(const T& aMessage);
    virtual bool TryPush(const T& aMessage);
    virtual bool Pop(T& aMessage);
    virtual bool TryPop(T& aMessage);
    virtual bool DoTryPush(const T& aMessage) = 0;
    virtual bool DoTryPop(T& aMessage) = 0;

    uint32_t uiLock;
};

// src: PC_PDB_2019 0x141383ef0
template <class T>
bool BSTCommonMessageQueue<T>::TryPop(T& aMessage)
{
    bool result = false;
    bool acquired = _InterlockedCompareExchange((long*)&uiLock, 1, 0) == 0;
    if (acquired) {
        _mm_mfence();
        result = DoTryPop(aMessage);
        _mm_mfence();
        _InterlockedCompareExchange((long*)&uiLock, 0, 1);
    }
    return result;
}

template bool BSTCommonMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> >::TryPop(
    BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>& aMessage);
}   // namespace f4m_141383ef0

// @f4 0x141383f50
namespace f4m_141383f50 {
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* pPtr;
};

namespace GameScript {
class DelayFunctor;
}

template <class T>
class BSTMessageQueue {
public:
    virtual ~BSTMessageQueue();
    virtual bool Push(const T& aMessage) = 0;
    virtual bool TryPush(const T& aMessage) = 0;
    virtual bool Pop(T& aMessage) = 0;
    virtual bool TryPop(T& aMessage) = 0;
};

template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T> {
public:
    virtual bool TryPush(const T& aMessage);

protected:
    virtual bool PushImpl(const T& aMessage);

private:
    bool TryLock() {
        const bool acquired = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiLock), 1, 0) == 0;
        if (acquired) {
            _mm_mfence();
        }
        return acquired;
    }

    void Unlock() {
        _mm_mfence();
        _InterlockedCompareExchange(reinterpret_cast<long*>(&uiLock), 0, 1);
    }

    unsigned int uiLock;
};

typedef BSTSmartPointer<GameScript::DelayFunctor> DelayFunctorPtr;

// src: PC_PDB_2019 0x141383f50
template <>
bool BSTCommonMessageQueue<DelayFunctorPtr>::TryPush(const DelayFunctorPtr& aMessage) {
    bool pushed = false;
    if (TryLock()) {
        pushed = PushImpl(aMessage);
        Unlock();
    }
    return pushed;
}
}   // namespace f4m_141383f50

// @f4 0x141383fc0
namespace f4m_141383fc0 {
// Does nothing (an empty override or callback).
void FUN_141383fc0()
{
}
}   // namespace f4m_141383fc0

// @f4 0x141383fd0
namespace f4m_141383fd0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d934b8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_6d02d13e57cb3dd99fefd56472403b09>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_6d02d13e_Copy(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_142d934b8;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_141383fd0
