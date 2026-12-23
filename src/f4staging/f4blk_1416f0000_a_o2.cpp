// src/f4staging/f4blk_1416f0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "Setting.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1416fa0b0
namespace f4m_1416fa0b0 {
struct ChunkedQueueOwner;

// Position in a chunked queue; a position without an owner is a raw chunk cursor.
struct ChunkedQueueCursor {
    explicit ChunkedQueueCursor(uint8_t* position) : position(position), owner(nullptr) {}
    ChunkedQueueCursor(uint8_t* position, ChunkedQueueOwner* owner) : position(owner ? position : nullptr), owner(owner) {}
    ChunkedQueueCursor(const ChunkedQueueCursor& other) : position(other.position), owner(other.owner) {}

    uint8_t* position;
    ChunkedQueueOwner* owner;
};

struct ChunkedQueue {
    ChunkedQueueCursor Begin_1416fa0b0();

    // The read position; at the end of the first chunk it moves on to the linked chunk.
    uint8_t* HeadPosition() const
    {
        uint8_t* position = head;
        if (firstChunk) {
            uint8_t** link = reinterpret_cast<uint8_t**>(firstChunk + 0x80);
            if (position >= reinterpret_cast<uint8_t*>(link) && *link) {
                position = *link;
            }
        }
        return position;
    }

    uint8_t unknown00[0x8];
    ChunkedQueueOwner* owner;
    uint8_t unknown10[0x8];
    uint8_t* firstChunk;
    uint8_t unknown20[0x8];
    uint8_t* head;
    uint8_t* tail;
};

// src: reasoned name (cursor at the queue's current position; when empty, steps past a full first chunk)
ChunkedQueueCursor ChunkedQueue::Begin_1416fa0b0()
{
    return tail == head ? ChunkedQueueCursor(HeadPosition()) : ChunkedQueueCursor(tail, owner);
}
}   // namespace f4m_1416fa0b0

// @f4 0x1416fa120
namespace f4m_1416fa120 {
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
Cursor* FUN_1416fa120(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1416fa120

// @f4 0x1416fa210
namespace f4m_1416fa210 {
// src: PC_PDB_2019 0x141719aa0

class hkbBehaviorGraph;

class BSTSmartPointerHavokRefCount {};

union RefCountWord {
    uint32_t value;
    struct Halves {
        uint16_t count;
        uint16_t lockFlag;
    } halves;
};

typedef volatile long InterlockedLong;

class hkbBehaviorGraphImpl {
public:
    void** vtable;
    RefCountWord refCount;
};

template <class T, class Policy>
struct BSTSmartPointer {
    T* pPtr;

    void release()
    {
        hkbBehaviorGraphImpl* graph = reinterpret_cast<hkbBehaviorGraphImpl*>(pPtr);
        if (graph != 0 && graph->refCount.halves.lockFlag != 0) {
            uint32_t newCount = 0;
            for (;;) {
                const uint32_t oldCount = graph->refCount.value;
                newCount = (((oldCount - 1) ^ oldCount) & 0xffffu) ^ oldCount;
                if (_InterlockedCompareExchange(reinterpret_cast<InterlockedLong*>(&graph->refCount.value),
                                                static_cast<long>(newCount), static_cast<long>(oldCount))
                    == static_cast<long>(oldCount))
                    break;
            }
            if ((newCount & 0xffffu) == 0) {
                typedef void(__fastcall* DestroyFn)(hkbBehaviorGraphImpl*);
                hkbBehaviorGraphImpl* target = reinterpret_cast<hkbBehaviorGraphImpl*>(pPtr);
                (reinterpret_cast<DestroyFn>(target->vtable[3]))(target);
            }
        }
    }
};

template <class T, size_t N>
struct QueueWithOverflow {};

class CleanupQueue {
public:
    uint8_t padding[128];
    QueueWithOverflow<BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount>, 64> ItemQueue;

    bool CleanNextItem();
};

bool FUN_1416fb740(void* queue, void* item);

// src: PC_PDB_2019 0x141719aa0
bool FUN_1416fa210(CleanupQueue* self)
{
    BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount> topItem;
    topItem.pPtr = 0;
    const bool popped = FUN_1416fb740(&self->ItemQueue, &topItem);
    topItem.release();
    return popped;
}
}   // namespace f4m_1416fa210

// @f4 0x1416fa2a0
namespace f4m_1416fa2a0 {
// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

class hkbBehaviorGraph {
public:
    class GlobalTransitionData : public hkReferencedObject {
    };
};

// The no-op policies of a cleanup queue.
class DoNothingCleanupPolicy {
public:
    template <class T> void Cleanup(T& arItem) {}
};
class DoNothingProcessPolicy {
public:
    template <class T> void Process(T& arItem) {}
};
class DoNothingPostCleanupPolicy {
public:
    void PostCleanup() {}
};

namespace {
// The queue policy of the behavior-graph swap singleton: its items are global transition data.
struct GlobalTransitionDataQueuePolicy {
    typedef hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> ItemType;
};
}

// A queue of items to clean up later, built from four policies.
template <class QueuePolicy, class CleanupPolicy, class ProcessPolicy, class PostCleanupPolicy>
class CleanupQueue {
public:
    typedef typename QueuePolicy::ItemType ItemType;

    ProcessPolicy ItemProcessPolicy;
    PostCleanupPolicy ItemPostCleanupPolicy;

private:
    void CleanupNow(const ItemType& aItem);
    __declspec(nothrow) __forceinline void ProcessItem(const ItemType& aItem)
    {
        // An empty item that is then assigned, not a copy: the assignment's release of the old (null) pointer is
        // what leaves the game's padding before the pointer is stored.
        ItemType aprocessedItem;
        aprocessedItem = aItem;
        ItemType& rItem = aprocessedItem;
        ItemProcessPolicy.Process(rItem);
    }
};

// src: PC_PDB_2019 0x1416fa2a0
template <class QueuePolicy, class CleanupPolicy, class ProcessPolicy, class PostCleanupPolicy>
void CleanupQueue<QueuePolicy, CleanupPolicy, ProcessPolicy, PostCleanupPolicy>::CleanupNow(const ItemType& aItem)
{
    MemoryContextScope Context(0x73);
    ProcessItem(aItem);
}

template class CleanupQueue<GlobalTransitionDataQueuePolicy, DoNothingCleanupPolicy, DoNothingProcessPolicy, DoNothingPostCleanupPolicy>;
}   // namespace f4m_1416fa2a0

// @f4 0x1416fa370
namespace f4m_1416fa370 {
struct ReferencedObject;
struct EntryReferences
{
    ReferencedObject* first;
    ReferencedObject* second;
    ReferencedObject* third;
};

struct ReferenceEntry
{
    uint64_t key;
    EntryReferences references;
};

union ReferenceStorage
{
    ReferenceEntry inlineEntry;
    ReferenceEntry* allocation;
};

struct ReferenceArray
{
    uint32_t capacityAndFlags;
    ReferenceStorage storage;
    uint32_t count;

    ReferenceEntry* Data(uint32_t usesInlineStorage)
    {
        ReferenceEntry* data = &storage.inlineEntry;
        if (!usesInlineStorage)
            data = storage.allocation;
        return data;
    }
};

void FUN_1416f8f60(EntryReferences* references);
void FUN_141b11be0(ReferenceArray* array);

void FUN_1416fa370(ReferenceArray* array, bool releaseStorage)
{
    const uint32_t usesInlineStorage = array->capacityAndFlags >> 31;
    if (array->Data(usesInlineStorage))
    {
        const uint32_t count = array->count;
        ReferenceEntry* entry = array->Data(usesInlineStorage);
        if (count)
        {
            size_t remaining = count;
            do
            {
                FUN_1416f8f60(&entry->references);
                ++entry;
            }
            while (--remaining);
        }
        if (releaseStorage)
            FUN_141b11be0(array);
        array->count = 0;
    }
}
}   // namespace f4m_1416fa370

// @f4 0x1416fa400
namespace f4m_1416fa400 {
// FUN_1416fa400: empties a heap array: when it has a buffer, destroys its elements (FUN_1416fabe0 over the whole
// range), gives the buffer back when asked, and sets the size to 0. The array uses include/ BSTArray.h; the owning
// struct is a private stand-in in own words.

struct ElementArray
{
    void FUN_1416fa400(bool release);
    void FUN_1416fabe0(uint32_t first, uint32_t count);   // destroys a range of elements

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void ElementArray::FUN_1416fa400(bool release)
{
    if (allocator.data)
    {
        FUN_1416fabe0(0, base.size);
        if (release)
            allocator.Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_1416fa400

// @f4 0x1416fa440
namespace f4m_1416fa440 {
typedef uint32_t ArenaSlot;

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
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
void FUN_1416fa440(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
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
}   // namespace f4m_1416fa440

// @f4 0x1416fa590
namespace f4m_1416fa590 {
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
void FUN_1416fa590(BlockList* list, bool release)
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
}   // namespace f4m_1416fa590

// @f4 0x1416fa6e0
namespace f4m_1416fa6e0 {
struct BSTObjectArenaHeapAlloc {
	void Deallocate(void* apBlock) const;
};

struct hkbBehaviorGraph {
	class GlobalTransitionData : public hkReferencedObject {};
};

template <class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
public:
	struct Page {
		T items[N];
		Page* next;
	};
	Page* head;
	Page** nextLink;
	Page* tail;
	Page* freePages;
	T* pEnd;
	T* pBegin;
	unsigned size;

	void Clear(bool abFreeMemory);

	__forceinline void PopPage(bool abFreeMemory)
	{
		Page* n = head->next;
		if (head == tail) {
			pEnd = 0;
			pBegin = 0;
			nextLink = &head;
			tail = 0;
		} else {
			pBegin = reinterpret_cast<T*>(n);
		}
		if (abFreeMemory) {
			this->Deallocate(head);
		} else {
			head->next = freePages;
			freePages = head;
		}
		head = n;
	}
};

typedef BSTObjectArena<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, BSTObjectArenaHeapAlloc, 256> GlobalTransitionArena;

// src: PC_PDB_2019 0x1416fa6e0
template <>
void GlobalTransitionArena::Clear(bool abFreeMemory)
{
	for (; size; --size) {
		pBegin->~hkRefPtr();
		++pBegin;
		if (pBegin >= head->items + 256)
			PopPage(abFreeMemory);
	}
	while (head)
		PopPage(abFreeMemory);
	nextLink = &head;
	tail = 0;
	pEnd = 0;
	pBegin = 0;
	if (abFreeMemory) {
		while (freePages) {
			Page* n = freePages->next;
			this->Deallocate(freePages);
			freePages = n;
		}
	}
}
}   // namespace f4m_1416fa6e0

// @f4 0x1416fa870
namespace f4m_1416fa870 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void FUN_1416fa870(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace f4m_1416fa870

// @f4 0x1416fa8b0
namespace f4m_1416fa8b0 {
// src: PC_PDB_2019 0x1416fa8b0
// void (anonymous)::BehaviorGraphSwapData::Clear() (BSAnimation/BSBehaviorGraphSwapSingleton.cpp): removes the swapped
// sub-graph from the sub-behaviour graph singleton, forgets it, clears the symbol maps and the active flag.

class hkbBehaviorGraph;

// src: PC_PDB_2019 (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// The swap singleton's symbol map set (anonymous namespace in the original; its destructor is FUN_1416f8f60).
struct SymbolMapCollection1416f8440
{
    ~SymbolMapCollection1416f8440() { FUN_1416f8f60(); }
    void FUN_1416f8f60();

    char data[0x18];
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (SubgraphHandle)
struct SubgraphHandle
{
    uint64_t uiHandle;
};

// src: PC_PDB_2019 (BSSubBehaviorGraphSingleton)
class BSSubBehaviorGraphSingleton
{
public:
    void RemoveSubGraph(const SubgraphHandle& arHandle);
};

extern BSSubBehaviorGraphSingleton* DAT_145b03590;   // BSSubBehaviorGraphSingleton::pinstanceS

// The swap data (anonymous namespace in the original; reduced).
struct BehaviorGraphSwapData1416fa8b0
{
    void FUN_1416fa8b0();   // Clear

    SubgraphHandle hSubGraph;                                                                            // 00
    void* pGraph;                                                                                         // 08
    BSTArray<BSTTuple<const hkbBehaviorGraph*, SymbolMapCollection1416f8440>, BSTSmallArrayHeapAllocator<32> > SymbolMapsA;   // 10
    bool bLoaded;                                                                                         // 40
    bool bActive;                                                                                         // 41
};

void BehaviorGraphSwapData1416fa8b0::FUN_1416fa8b0()
{
    DAT_145b03590->RemoveSubGraph(hSubGraph);
    hSubGraph.uiHandle = 0;
    pGraph = 0;
    SymbolMapsA.Clear(true);
    bActive = false;
}
}   // namespace f4m_1416fa8b0

// @f4 0x1416fa970
namespace f4m_1416fa970 {
// The page allocator of an object arena: pages from the scrap heap.  src: modding community (Buffout 4 PDB)
class BSTObjectArenaScrapAlloc {
public:
    // BSTObjectArenaScrapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b138c0(void* block);

    void* heap;  // src: reasoned (8 bytes before the arena's fields)
};

// A stand-in for uint (4 bytes, read from the page size).  src: reasoned
struct UintItem {
    uint8_t bytes[0x4];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void ClearFront(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Drops the front item (it needs no destructor); past the end of the first page, removes that page (RemoveHeadPage,
// with the page's link address kept).  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<UintItem, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool freePage)
{
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<UintItem*>(link)) {
        Page* next = *link;
        if (page == last) {
            tail = &head;
            back = 0;
            front = 0;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePage) {
            FUN_141b138c0(page);
            head = next;
        } else {
            *link = freePages;
            freePages = head;
            head = next;
        }
    }
    --size;
}
}   // namespace f4m_1416fa970

// @f4 0x1416faa00
namespace f4m_1416faa00 {
// FUN_1416faa00: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void FUN_1416faa00(bool releaseBlock);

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

void SlotPool::FUN_1416faa00(bool releaseBlock)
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
}   // namespace f4m_1416faa00

// @f4 0x1416faa90
namespace f4m_1416faa90 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    uint8_t pad8[0x20];
    Object2* m28; // +0x28
    int m30; // +0x30
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x800];
    unsigned char m800; // +0x800
};


void* FUN_1416fbee0(Object*, int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_1416faa90(Object* apArg1, unsigned char apArg2)
{
    Object2* value2 = apArg1->m28;
    if (apArg1->m28->m0 != 0)
    {
        void* value = apArg1->m28;
        HkRemoveReference(apArg1->m28->m0);
        value2 = (Object2*)value;
    }
    value2->m0 = 0;
    Object3* value3 = apArg1->m0;
    (*(__int64*)&apArg1->m28) += 8;
    if ((void*)apArg1->m28 >= (void*)&value3->m800)
    {
        FUN_1416fbee0(apArg1, apArg2);
    }
    --apArg1->m30;
}
}   // namespace f4m_1416faa90

// @f4 0x1416fab90
namespace f4m_1416fab90 {
struct SlotEntry_1416fab90
{
    uint64_t unk00;                   
    uint64_t unk08;                   
    uint64_t unk10;                   
    uint64_t unk18;                   
};

struct SlotArrayHeader_1416fab90
{
    uint32_t flags;                   
    uint32_t unk04;                   
    SlotEntry_1416fab90* heapEntries; 
};

static inline SlotEntry_1416fab90* GetSlotEntries_1416fab90(SlotArrayHeader_1416fab90* header)
{
    if (header->flags & 0x80000000u)
        return reinterpret_cast<SlotEntry_1416fab90*>(reinterpret_cast<uint8_t*>(header) + 8);
    return header->heapEntries;
}

void FUN_1416f8f60(uint64_t* value);

void FUN_1416fab90(SlotArrayHeader_1416fab90* header, uint32_t index, uint32_t count)
{
    SlotEntry_1416fab90* entry = &GetSlotEntries_1416fab90(header)[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        FUN_1416f8f60(&entry->unk08);
        ++entry;
    }
}
}   // namespace f4m_1416fab90

// @f4 0x1416fabe0
namespace f4m_1416fabe0 {
struct SubgraphHandle {
    uint64_t handleLow;
    uint64_t handleHigh;
};

struct BSSubBehaviorGraphSingleton {
    void RemoveSubGraph(const SubgraphHandle& aHandle);
};

struct SymbolMapEntry {
    uint64_t key;
    uint8_t symbolMap[0x18];
};

struct BSTSmallArrayHeapAllocatorCore {
    void Deallocate();

    uint32_t capacityAndFlags;
    uint32_t pad04;
    SymbolMapEntry* data;
    uint8_t inlineStorage[0x18];
};

extern BSSubBehaviorGraphSingleton* DAT_145b03590;
void FUN_1416f8f60(void* apSymbolMap);
void FUN_141b10fc0(BSTArrayBase* apBase);

namespace {
struct BehaviorGraphSwapData {
    SubgraphHandle handle;                      // 0x00
    BSTSmallArrayHeapAllocatorCore allocator;   // 0x10
    BSTArrayBase arrayBase;                     // 0x38
    uint32_t pad3C;                             // 0x3C
    uint8_t swapState;                          // 0x40
    uint8_t swapFlag;                           // 0x41
    uint8_t pad42[6];                           // 0x42

    void Destroy()
    {
        if (swapState > 0 || swapFlag != 0) {
            DAT_145b03590->RemoveSubGraph(handle);
        }
        SymbolMapEntry* block = (allocator.capacityAndFlags >> 31)
            ? reinterpret_cast<SymbolMapEntry*>(&allocator.data)
            : allocator.data;
        if (block) {
            uint32_t count = arrayBase.size;
            SymbolMapEntry* entry = (allocator.capacityAndFlags >> 31)
                ? reinterpret_cast<SymbolMapEntry*>(&allocator.data)
                : allocator.data;
            for (uint32_t i = 0; i < count; ++i) {
                FUN_1416f8f60(entry[i].symbolMap);
            }
            allocator.Deallocate();
            arrayBase.size = 0;
        }
        FUN_141b10fc0(&arrayBase);
    }
};
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x1416fabe0
void BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    BehaviorGraphSwapData* item = static_cast<BehaviorGraphSwapData*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        item->Destroy();
        ++item;
    }
}
}   // namespace f4m_1416fabe0

// @f4 0x1416fadf0
namespace f4m_1416fadf0 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* FUN_1416fadf0(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_1416fadf0

// @f4 0x1416fae50
namespace f4m_1416fae50 {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_1416f9220(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool FUN_1416fae50(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        FUN_1416f9220(destination, &found->value);
    return result;
}
}   // namespace f4m_1416fae50

// @f4 0x1416faf30
namespace f4m_1416faf30 {
extern char DAT_142dc1840;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1416faf30() const;
};

const void* BGSProcedureRangeExecState::FUN_1416faf30() const
{
    return &DAT_142dc1840;
}
}   // namespace f4m_1416faf30

// @f4 0x1416faf40
namespace f4m_1416faf40 {
uint32_t FUN_1416faf40(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x500);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x400);
    if (!(static_cast<int32_t>((value1 & 0x7f)) < static_cast<int32_t>((value2 & 0x7f)))) {
        return ((value1 & 0x7f) - (value2 & 0x7f));
    }
    return (((value1 & 0x7f) - (value2 & 0x7f)) - 0xffffff80u);
}
}   // namespace f4m_1416faf40

// @f4 0x1416faf60
namespace f4m_1416faf60 {
uint32_t FUN_1416faf60(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x700);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x600);
    if (!(static_cast<int32_t>((value1 & 0x7f)) < static_cast<int32_t>((value2 & 0x7f)))) {
        return ((value1 & 0x7f) - (value2 & 0x7f));
    }
    return (((value1 & 0x7f) - (value2 & 0x7f)) - 0xffffff80u);
}
}   // namespace f4m_1416faf60

// @f4 0x1416faf80
namespace f4m_1416faf80 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* FUN_1416faf80(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_1416faf80

// @f4 0x1416fafa0
namespace f4m_1416fafa0 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* FUN_1416fafa0(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_1416fafa0

// @f4 0x1416fafc0
namespace f4m_1416fafc0 {
__int64 FUN_1416fafc0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1416fafc0

// @f4 0x1416fafd0
namespace f4m_1416fafd0 {
struct Node
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

void FUN_1416f9220(void* target, uint8_t* field);

void FUN_1416fafd0(void* object, Node* const& node, void* target)
{
    if (node == nullptr)
        return;
    FUN_1416f9220(target, &node->unknown008);
}
}   // namespace f4m_1416fafd0

// @f4 0x1416faff0
namespace f4m_1416faff0 {
struct Node
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

void FUN_1416f9220(void* target, uint8_t* field);

void FUN_1416faff0(void* object, Node* const& node, void* target)
{
    if (node == nullptr)
        return;
    FUN_1416f9220(target, &node->unknown008);
}
}   // namespace f4m_1416faff0
