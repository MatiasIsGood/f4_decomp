// src/f4staging/f4blk_140360000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>
#include <emmintrin.h>

// @f4 0x140368150
namespace f4m_140368150 {
struct StorageBlock
{
    uint8_t data[0x400];
    uint8_t* continuation;
};

struct Cursor
{
    const uint8_t* position;
    const StorageBlock* block;

    explicit Cursor(const uint8_t* end) : position(end), block(nullptr) {}
    Cursor(const uint8_t* begin, const StorageBlock* storage)
        : position(storage ? begin : nullptr), block(storage) {}
};

struct SegmentedStorage
{
    void* allocator;
    StorageBlock* firstBlock;
    StorageBlock* writeBlock;
    StorageBlock* lastBlock;
    size_t size;
    uint8_t* end;
    uint8_t* begin;

    Cursor FUN_140368150() const;
};

inline const uint8_t* EndPosition(const StorageBlock* block, const uint8_t* position)
{
    if (block && position >= block->data + sizeof(block->data))
    {
        const uint8_t* continuation = block->continuation;
        if (continuation)
            position = continuation;
    }
    return position;
}

Cursor SegmentedStorage::FUN_140368150() const
{
    const uint8_t* first = begin;
    const uint8_t* last = end;
    return first == last ? Cursor(EndPosition(lastBlock, last)) : Cursor(first, firstBlock);
}
}   // namespace f4m_140368150

// @f4 0x1403681c0
namespace f4m_1403681c0 {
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
        char* limit = container->field_18 + 0x400;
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
Cursor* FUN_1403681c0(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1403681c0

// @f4 0x140368230
namespace f4m_140368230 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary300(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x300) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x300);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_140368230

// @f4 0x1403682e0
namespace f4m_1403682e0 {
struct Geometry;
struct GeometryTask;
struct GeometryHandle
{
    Geometry* geometry;
};
struct GeometryQueue
{
    uint32_t state;
};
struct GeometryWorker
{
    uint8_t workerState[0x180];
    GeometryQueue queue;
};

Geometry* FUN_140366fb0(GeometryQueue* queue, GeometryTask* task);
Geometry* FUN_140366e80(GeometryQueue* queue, GeometryTask* task);
void FUN_140365c10(GeometryHandle* handle, Geometry* geometry);

bool FUN_1403682e0(GeometryWorker* worker, GeometryTask* task, GeometryHandle* handle, bool synchronized)
{
    GeometryQueue* queue = &worker->queue;
    Geometry* geometry = synchronized ? FUN_140366fb0(queue, task) : FUN_140366e80(queue, task);
    const bool found = geometry != 0;
    if (handle->geometry == geometry)
    {
        FUN_140365c10(handle, 0);
    }
    FUN_140365c10(handle, geometry);
    return found;
}
}   // namespace f4m_1403682e0

// @f4 0x140368350
namespace f4m_140368350 {
// FUN_140368350: finds the object for a key in the owner's table (FUN_140366fb0 or, when the flag is clear,
// FUN_140366e80), stores it through the given pointer and returns whether there is one. The owner, its table and the
// object are private stand-ins in own words.

struct FoundObject;

struct ObjectTable
{
    FoundObject* FUN_140366fb0(void* key);
    FoundObject* FUN_140366e80(void* key);

    uint8_t unknown000[0x8];
};

struct TableOwner
{
    bool FUN_140368350(void* key, FoundObject*& found, bool second);

    uint8_t unknown000[0x80];
    ObjectTable table;
};

bool TableOwner::FUN_140368350(void* key, FoundObject*& found, bool second)
{
    found = second ? table.FUN_140366fb0(key) : table.FUN_140366e80(key);
    return found != 0;
}
}   // namespace f4m_140368350

// @f4 0x1403683c0
namespace f4m_1403683c0 {
struct EntryNode_1403683c0 {
    uint64_t fields[4];
};

struct RHandle_1403683c0 {
    EntryNode_1403683c0* pEntry;
};

extern "C" int32_t FUN_141b6e370(EntryNode_1403683c0* apEntry);
extern "C" void FUN_1400f0440(void* apQueue, EntryNode_1403683c0* apEntry);
extern "C" void FUN_140365c10(RHandle_1403683c0* apHandle, EntryNode_1403683c0* apVal);

struct QueueSlot_1403683c0 {
    EntryNode_1403683c0* pHead;
    EntryNode_1403683c0** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1403683c0* apEntry) {
        FUN_1400f0440(this, apEntry);
    }
};

struct BucketQueue_1403683c0 {
    QueueSlot_1403683c0 Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1403683c0* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDB_1403683c0 {
    uint64_t aHeader[304];
    BucketQueue_1403683c0 CancelQueue;

    void Cancel(RHandle_1403683c0& arHandle);
};

// src: PC_PDB_2019 0x1403683c0
void EntryDB_1403683c0::Cancel(RHandle_1403683c0& arHandle) {
    EntryNode_1403683c0* pEntry = arHandle.pEntry;
    if (pEntry) {
        if (FUN_141b6e370(pEntry) == 1) {
            CancelQueue.Push(pEntry);
        }
        FUN_140365c10(&arHandle, 0);
    }
}
}   // namespace f4m_1403683c0

// @f4 0x140368430
namespace f4m_140368430 {
namespace BSResource
{
    struct EntryBase
    {
        char pad00[0x10];
    };

    class EntryDBBaseUtil
    {
    public:
        enum TryFailAction
        {
            TFA_NONE = 0,
            TFA_RELEASE = 1
        };

        static TryFailAction TryFailEntryAction(EntryBase* apEntry);

        char pad00[0x10];
    };

    template <class T, class CArgs>
    class Entry : public EntryBase
    {
    };

    template <class Traits>
    class EntryDB;

    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class E>
    class EntryQueue
    {
    public:
        void Push(E* apEntry);

        E* pHead;
        E* pTail;
        uint32_t uiCount;
    };

    template <class E, int N>
    class EntryBucketQueue
    {
    public:
        void PushPrevious(E* apEntry)
        {
            uint32_t uiBucket = uiCurrentBucket + N - 1;
            uiBucket %= N;
            Buckets[uiBucket].Push(apEntry);
        }

        EntryQueue<E> Buckets[N];
        volatile uint32_t uiCurrentBucket;
    };
}

struct BGSCombinedCellGeometryDB
{
    class Data;
    struct DBTraits
    {
        char pad00[0x70];
    };
};

namespace BSResource
{
    template <class Traits>
    struct EntryDBBase;
}

namespace BSResource
{
    typedef EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::DBTraits> > CCGTraits;
    typedef Entry<BGSCombinedCellGeometryDB::Data*, CCGTraits::CArgs> CCGEntry;

    template <>
    struct EntryDBBase<CCGTraits> : public EntryDBBaseUtil, public BGSCombinedCellGeometryDB::DBTraits
    {
        void CancelEntry(CCGEntry* apEntry);

        char pad80[0x800];                              // 0x080 ECache, EStreamer
        EntryBucketQueue<CCGEntry, 128> ReleaseQueue;   // 0x880
    };
}

// src: PC_PDB_2019 0x140368430
void BSResource::EntryDBBase<BSResource::CCGTraits>::CancelEntry(CCGEntry* apEntry)
{
    if (TryFailEntryAction(apEntry) == TFA_RELEASE)
        ReleaseQueue.PushPrevious(apEntry);
}
}   // namespace f4m_140368430

// @f4 0x140368480
namespace f4m_140368480 {
struct QueuedTask
{
    int FUN_141b6e370();
};

// One frame's queue of pending tasks (lock word first).
struct FrameTaskQueue
{
    uint32_t lock;
    uint32_t unk04;
    void* unk08;
    void* unk10;

    void FUN_1400f04e0(QueuedTask* task);
};

// The four per-frame task queues and the current frame's index.
struct FrameTaskQueues
{
    FrameTaskQueue queues[4];
    uint32_t frame;
};

struct TaskQueueOwner
{
    FrameTaskQueues& GetFrameQueues()
    {
        return *reinterpret_cast<FrameTaskQueues*>(reinterpret_cast<uint8_t*>(this) + 0x90600);
    }

    void FUN_140368480(QueuedTask* task);
};

// Queues the task on the previous frame's queue once it reports state 1.
void TaskQueueOwner::FUN_140368480(QueuedTask* task)
{
    if (task->FUN_141b6e370() == 1)
    {
        FrameTaskQueues& frames = GetFrameQueues();
        unsigned int previous = frames.frame + 3;
        const unsigned int* index = &previous;
        frames.queues[*index & 3].FUN_1400f04e0(task);
    }
}
}   // namespace f4m_140368480

// @f4 0x1403684d0
namespace f4m_1403684d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void FUN_14036a400(void*);

void FUN_1403684d0(Object* apArg1)
{
    FUN_14036a400(&apArg1->m100);
}
}   // namespace f4m_1403684d0

// @f4 0x1403684e0
namespace f4m_1403684e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void FUN_14036a4b0(void*);

void FUN_1403684e0(Object* apArg1)
{
    FUN_14036a4b0(&apArg1->m100);
}
}   // namespace f4m_1403684e0

// @f4 0x1403684f0
namespace f4m_1403684f0 {
// addr: 0x1403684f0
// src: PC_PDB_2019 0x1403684f0
// src: public symbol name, PC_PDB_2019 0x1403684f0

// BSFixedString
struct BSFixedString_1403684f0
{
    const char* pData;

    ~BSFixedString_1403684f0() { FUN_141b41e60(); }

    // release
    void FUN_141b41e60() throw();
};

// BSResource::EntryBase
struct EntryBase_1403684f0;

// BSResource::EntryDBBaseUtil::ReleaseEntryAction
bool FUN_141b6e100(EntryBase_1403684f0* apEntry) throw();

// BSResource::EntryQueue
struct EntryQueue_1403684f0
{
    EntryBase_1403684f0* pHead;
    EntryBase_1403684f0* pTail;
    uint32_t uiCount;
    uint32_t uiPad;

    // Push
    void FUN_1400f04e0(EntryBase_1403684f0* apEntry) throw();
};

// BSResource::EntryDB for combined cell geometry models
struct EntryDB_1403684f0
{
    uint8_t pad00000[0x90700];
    EntryQueue_1403684f0 queues[4];
    uint32_t uiQueueIndex;
};

extern EntryDB_1403684f0* DAT_1458d08a8;

// BSResource::RHandleType
struct RHandle_1403684f0
{
    EntryBase_1403684f0* pEntry;

    ~RHandle_1403684f0()
    {
        EntryBase_1403684f0* pOld = pEntry;
        if (pOld)
        {
            EntryDB_1403684f0* pDB = DAT_1458d08a8;
            if (FUN_141b6e100(pOld))
            {
                uint32_t uiPrev = pDB->uiQueueIndex + 3;
                uint64_t uiSlot = uiPrev ^ (uiPrev & ~3u);
                ((EntryQueue_1403684f0*)&((void**)pDB->queues)[uiSlot + uiSlot * 2])->FUN_1400f04e0(pOld);
            }
        }
    }
};

// BSQueuedResourceCollection::HandleEntry
struct HandleEntry_1403684f0
{
    RHandle_1403684f0 hHandle;
    BSFixedString_1403684f0 name;
    uint64_t uiState;
};

class BSTSmallArrayHeapAllocatorCore_1403684f0
{
public:
    // Deallocate
    void FUN_141b11be0() throw();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator_1403684f0 : public BSTSmallArrayHeapAllocatorCore_1403684f0
{
public:
    union
    {
        void* pHeap;
        char Local[N];
    };
};

template <class T, class Allocator>
class BSTArray_1403684f0 : public Allocator
{
public:
    // Clear
    void FUN_1403684f0(bool abFreeMemory);

    uint32_t uiSize;
};

template <class T, class Allocator>
void BSTArray_1403684f0<T, Allocator>::FUN_1403684f0(bool abFreeMemory)
{
    if (this->bLocal ? (void*)this->Local : this->pHeap)
    {
        uint32_t uiCount = uiSize;
        T* pItems = (T*)(this->bLocal ? (void*)this->Local : this->pHeap);
        for (uint32_t i = 0; i < uiCount; ++i)
            pItems[i].~T();
        if (abFreeMemory)
            this->FUN_141b11be0();
        uiSize = 0;
    }
}

template class BSTArray_1403684f0<HandleEntry_1403684f0, BSTSmallArrayHeapAllocator_1403684f0<48> >;
}   // namespace f4m_1403684f0

// @f4 0x1403685c0
namespace f4m_1403685c0 {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        FUN_141b138c0(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void FUN_1403685c0(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_1403685c0

// @f4 0x140368710
namespace f4m_140368710 {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        FUN_141b138c0(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void FUN_140368710(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_140368710

// @f4 0x140368860
namespace f4m_140368860 {
extern "C" void FUN_141b138c0(void* q, void* page);

struct RefObj_140368860 {
    virtual ~RefObj_140368860();
    uint8_t pad08[0x28];
    long refCount;

    uint32_t DecRef() {
        uint32_t r = _InterlockedDecrement(&refCount);
        if (r == 0) {
            delete this;
        }
        return r;
    }
};

struct Item_140368860 {
    uint64_t unk00[2];
    RefObj_140368860* ptr;

    ~Item_140368860() {
        RefObj_140368860* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page_140368860 {
    Item_140368860 items[32];
    Page_140368860* next;
};

struct ChunkQueue_140368860 {
    uint64_t unk00;
    Page_140368860* head;
    Page_140368860** tailNext;
    Page_140368860* tail;
    Page_140368860* freeList;
    Item_140368860* headPtr;
    Item_140368860* curItem;
    uint32_t count;

    void PopFrontPage(Page_140368860* cur, Page_140368860* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            FUN_141b138c0(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys remaining smart-pointer items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue_140368860::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_140368860();
        Page_140368860* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_140368860* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_140368860

// @f4 0x1403689d0
namespace f4m_1403689d0 {
// FUN_1403689d0: clears the object's 0x4000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_1403689d0 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_1403689d0 {
    void FUN_1403689d0();

    uint64_t       table[0x800];  // 0
    Bucket_1403689d0 buckets[4];    // 4000
};

void Object_1403689d0::FUN_1403689d0()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_1403689d0

// @f4 0x140368a10
namespace f4m_140368a10 {
// FUN_140368a10: clears the object's 0x20000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_140368a10 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_140368a10 {
    void FUN_140368a10();

    uint64_t       table[0x4000];  // 0
    Bucket_140368a10 buckets[4];    // 20000
};

void Object_140368a10::FUN_140368a10()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_140368a10

// @f4 0x140368a80
namespace f4m_140368a80 {
// FUN_140368a80: clears the object's 0x10000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_140368a80 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_140368a80 {
    void FUN_140368a80();

    uint64_t       table[0x2000];  // 0
    Bucket_140368a80 buckets[4];    // 10000
};

void Object_140368a80::FUN_140368a80()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_140368a80

// @f4 0x140368ac0
namespace f4m_140368ac0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}

	long Exchange(volatile long aiValue)
	{
		return _InterlockedExchange(&iValue, aiValue);
	}
};

struct Cache
{
	Ctrl kCtrl;
	void** ppEntries;
	unsigned int uiCount;
	unsigned int uiA;
	unsigned int uiB;

	void AcquireWriteCtrl(BSSafeSleep& arSleep)
	{
		while (kCtrl.CompareExchange(0, 0x80000000) != 0)
			arSleep.Wait();
		_mm_mfence();
	}

	void ReleaseWriteCtrl()
	{
		_mm_mfence();
		kCtrl.Exchange(0);
	}
};

void FUN_140368ac0(Cache* apThis)
{
	BSSafeSleep kSleep;
	kSleep.uiCount = 0;
	apThis->AcquireWriteCtrl(kSleep);
	for (unsigned int i = 0; i < apThis->uiCount; ++i)
		apThis->ppEntries[i] = 0;
	apThis->uiA = 0;
	apThis->uiB = 0;
	apThis->ReleaseWriteCtrl();
}
}   // namespace f4m_140368ac0

// @f4 0x140368b80
namespace f4m_140368b80 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Lock word value while a writer holds the lock.
const long kWriteLocked = static_cast<long>(0x80000000u);

// Interlocked helpers on a 32-bit lock word; both operands are read back from memory.
inline long AtomicCompareExchange(volatile long* target, volatile long comparand, volatile long value)
{
    return _InterlockedCompareExchange(target, value, comparand);
}

inline long AtomicExchange(volatile long* target, volatile long value)
{
    return _InterlockedExchange(target, value);
}

// Back-off for a contended lock: yields the time slice 10000 times, then sleeps 1 ms per retry.
struct SpinWait {
    uint32_t count;

    void Wait()
    {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

// Write-locked slot table: lock word, slot array, slot count and two counters.
struct LockedSlotTable {
    volatile long lock; // +0x00
    uint64_t* slots;    // +0x08
    uint32_t slotCount; // +0x10
    uint32_t unk14;     // +0x14
    uint32_t unk18;     // +0x18

    void FUN_140368b80();
};

// Takes the write lock, zeroes every slot and both counters, then releases the lock.
void LockedSlotTable::FUN_140368b80()
{
    SpinWait spin = { 0 };
    if (AtomicCompareExchange(&lock, 0, kWriteLocked) != 0) {
        do {
            spin.Wait();
        } while (AtomicCompareExchange(&lock, 0, kWriteLocked) != 0);
    }
    _mm_mfence();
    for (uint32_t i = 0; i < slotCount; ++i) {
        slots[i] = 0;
    }
    unk14 = 0;
    unk18 = 0;
    _mm_mfence();
    AtomicExchange(&lock, 0);
}
}   // namespace f4m_140368b80

// @f4 0x140368c40
namespace f4m_140368c40 {
// FUN_140368c40: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[128];
    SlotBlock* next;
};

struct SlotPool
{
    void FUN_140368c40(bool releaseBlock);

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

void SlotPool::FUN_140368c40(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 128)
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
}   // namespace f4m_140368c40

// @f4 0x140368cd0
namespace f4m_140368cd0 {
// FUN_140368cd0: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[128];
    SlotBlock* next;
};

struct SlotPool
{
    void FUN_140368cd0(bool releaseBlock);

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

void SlotPool::FUN_140368cd0(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 128)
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
}   // namespace f4m_140368cd0

// @f4 0x140368d60
namespace f4m_140368d60 {
uint64_t FUN_14036ec40(uint64_t, uint32_t);
struct InterlockedWord4At30 {
    uint8_t precedingFields[48];
    volatile long value;
};
class DispatchInterface140368d60_2b {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t FUN_140368d60(uint64_t arg1, uint8_t arg2)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    const uint64_t value201 = *reinterpret_cast<const uint64_t*>(value101 + 0x10);
    if (!(value201 == 0)) {
        const uint32_t atomicValue291 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At30*>(value201)->value));
        if (!(atomicValue291 != 0)) {
            const uint64_t value351 = *reinterpret_cast<const uint64_t*>(value201);
            reinterpret_cast<DispatchInterface140368d60_2b*>(value201)->Invoke(1);
        }
    }
    const uint64_t value451 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x30) + 0x18);
    const uint64_t value601 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (value601 < (value451 + 0x300)) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) - 1);
        return (value451 + 0x300);
    } else {
        const uint64_t callResult731 = FUN_14036ec40(arg1, static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(arg2))));
        *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) - 1);
        return callResult731;
    }
}
}   // namespace f4m_140368d60

// @f4 0x140368dc0
namespace f4m_140368dc0 {
extern void FUN_140360440(void* self, void* a2, uint32_t* a3, bool flag);
extern void FUN_141b138c0(void* self, void* node);

void FUN_140368dc0(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    FUN_140360440(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            FUN_141b138c0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_140368dc0
