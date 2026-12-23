// src/f4staging/f4blk_140f10000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSSimpleList.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <type_traits>
#include <intrin.h>
#include <string.h>
#include <stdint.h>

// @f4 0x140f1a030
namespace f4m_140f1a030 {
extern "C" uint64_t DAT_1438cc980;
extern "C" int DAT_1438cce00;

extern "C" void* FUN_141b0f450(uint64_t* heap, int* state);
void* FUN_141b0efd0(uint64_t* heap, size_t size, int alignment, int flags);

struct Node_140f1a030
{
    uint32_t value;                      
    uint32_t unk04;                      
    Node_140f1a030* next;                
};

struct SourceValue_140f1a030
{
    uint32_t value;                      
};

typedef Node_140f1a030* (*Callback_140f1a030)(uint32_t* value, void* arg);

void FUN_140f1a030(Node_140f1a030* object, SourceValue_140f1a030* source, Callback_140f1a030 callback, void* arg)
{
    uint32_t initial = source->value;

    if (initial == 0)
        return;

    uint32_t currentValue = object->value;
    if (currentValue == 0)
    {
        object->value = source->value;
        return;
    }

    Node_140f1a030* node;
    if (callback != 0)
    {
        uint32_t local = currentValue;
        node = callback(&local, arg);
    }
    else
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        node = (Node_140f1a030*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, 0);
        if (node != 0)
        {
            node->value = object->value;
            (&node->next)[0] = 0;
        }
        else
            node = 0;
    }

    node->next = object->next;
    object->next = node;
    object->value = source->value;
}
}   // namespace f4m_140f1a030

// @f4 0x140f1a0d0
namespace f4m_140f1a0d0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode140f1a0d0 {
    explicit ListNode140f1a0d0(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode140f1a0d0* next;  // 08

    void FUN_140f1a0d0(void* const& value, ListNode140f1a0d0* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode140f1a0d0::FUN_140f1a0d0(void* const& value, ListNode140f1a0d0* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode140f1a0d0* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (createNode != NULL)
        {
            node->next = createNode(value, context);
            return;
        }
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(DAT_1438cc980, sizeof(ListNode140f1a0d0), 0, false);
        node->next = memory ? new (memory) ListNode140f1a0d0(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace f4m_140f1a0d0

// @f4 0x140f1a1a0
namespace f4m_140f1a1a0 {
extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// A handle to an actor (BSPointerHandle<Actor>).  src: PC_PDB_2019 (class name)
class ActorHandle {
public:
    ActorHandle() {}
    ActorHandle(const ActorHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

    operator bool() const { return uiHandle != 0; }

    uint32_t uiHandle;
};

typedef BSSimpleList<ActorHandle> ActorHandleList;
typedef ActorHandleList* (*ActorHandleListCreateFunc)(ActorHandle aItem, void* apArg);

// A list node made here for a new tail item: BSSimpleList<BSPointerHandle<Actor>>'s layout with its item constructor.
struct ActorHandleNode {
    explicit ActorHandleNode(const ActorHandle& arItem) : m_item(arItem), m_pkNext(nullptr) {}

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    ActorHandle m_item;
    ActorHandleList* m_pkNext;
};

// BSSimpleList<BSPointerHandle<Actor>>::AddTail
// src: PC_PDB_2019 0x140f1a1a0
void FUN_140f1a1a0(ActorHandleList* apList, const ActorHandle& arItem, ActorHandleListCreateFunc apCreate, void* apArg)
{
    if (!arItem) {
        return;
    }

    ActorHandleList* pTail = apList;
    while (pTail->m_pkNext) {
        pTail = pTail->m_pkNext;
    }

    if (pTail->m_item) {
        if (apCreate) {
            pTail->m_pkNext = apCreate(arItem, apArg);
        } else {
            pTail->m_pkNext = reinterpret_cast<ActorHandleList*>(new ActorHandleNode(arItem));
        }
    } else {
        pTail->m_item = arItem;
    }
}
}   // namespace f4m_140f1a1a0

// @f4 0x140f1a280
namespace f4m_140f1a280 {
struct BSTTupleActorFloat;  // BSTTuple<Actor*,float>
class ScrapHeap;

// BSTArray<BSTTuple<Actor*,float>, BSScrapArrayAllocator>
struct BSTTupleActorFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleActorFloatArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<Actor*,float>) */);
}
}   // namespace f4m_140f1a280

// @f4 0x140f1a2c0
namespace f4m_140f1a2c0 {
struct BSTTupleActorBhkNPCollisionObject;  // BSTTuple<Actor*,bhkNPCollisionObject*>
class ScrapHeap;

// BSTArray<BSTTuple<Actor*,bhkNPCollisionObject*>, BSScrapArrayAllocator>
struct BSTTupleActorBhkNPCollisionObjectArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleActorBhkNPCollisionObjectArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<Actor*,bhkNPCollisionObject*>) */);
}
}   // namespace f4m_140f1a2c0

// @f4 0x140f1a300
namespace f4m_140f1a300 {
struct ProcessListJobs_ActorProcessData;  // ProcessListJobs::ActorProcessData

// BSTArray<ProcessListJobs::ActorProcessData, BSTArrayHeapAllocator>
struct ProcessListJobs_ActorProcessDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ProcessListJobs_ActorProcessDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(ProcessListJobs::ActorProcessData) */);
}
}   // namespace f4m_140f1a300

// @f4 0x140f1a340
namespace f4m_140f1a340 {
struct ProcessListJobs_MFJobData;  // ProcessListJobs::MFJobData

// BSTArray<ProcessListJobs::MFJobData, BSTArrayHeapAllocator>
struct ProcessListJobs_MFJobDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ProcessListJobs_MFJobDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(ProcessListJobs::MFJobData) */);
}
}   // namespace f4m_140f1a340

// @f4 0x140f1a380
namespace f4m_140f1a380 {
struct Anonymous_namespace_PackageLocationsAwaitingPaths;  // `anonymous_namespace'::PackageLocationsAwaitingPaths

// BSTArray<`anonymous_namespace'::PackageLocationsAwaitingPaths, BSTArrayHeapAllocator>
struct Anonymous_namespace_PackageLocationsAwaitingPathsArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_PackageLocationsAwaitingPathsArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(`anonymous_namespace'::PackageLocationsAwaitingPaths) */);
}
}   // namespace f4m_140f1a380

// @f4 0x140f1a3c0
namespace f4m_140f1a3c0 {
struct BSTSmartPointerSyncQueueObjBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerSyncQueueObjBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerSyncQueueObjBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_140f1a3c0

// @f4 0x140f1a400
namespace f4m_140f1a400 {
struct Message
{
    uint32_t value;
};

struct __declspec(align(128)) QueueCursor
{
    uint32_t position;
};

struct MessageQueue
{
    Message* slots[2048];
    QueueCursor reservedRead;
    QueueCursor completedRead;
    QueueCursor publishedWrite;
    QueueCursor reservedWrite;
};

struct Dispatcher
{
    std::aligned_storage<0x1000, 128>::type dispatcherState;
    MessageQueue pendingMessages;
    MessageQueue freeMessages;
};

Message* FUN_140f1afa0(MessageQueue* queue);
void FUN_140f19ec0(MessageQueue* queue, Message* message);

bool FUN_140f1a400(Dispatcher* dispatcher, const Message& message)
{
    Message* slot = FUN_140f1afa0(&dispatcher->freeMessages);
    if (!slot)
        return false;

    *slot = message;
    FUN_140f19ec0(&dispatcher->pendingMessages, slot);
    return true;
}
}   // namespace f4m_140f1a400

// @f4 0x140f1a460
namespace f4m_140f1a460 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary80_140f1a460(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x80) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x80);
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
}   // namespace f4m_140f1a460

// @f4 0x140f1a4d0
namespace f4m_140f1a4d0 {
extern "C" uint64_t FUN_141b158f0();
extern "C" uint64_t DAT_145ac92f0;
extern "C" uint64_t DAT_145ac92f8;
extern "C" uint8_t DAT_145ac8e9d;

extern "C" uint8_t FUN_140f1a4d0(uint8_t flag)
{
    if (flag) {
        int64_t delta = (int64_t)(FUN_141b158f0() - DAT_145ac92f0);
        DAT_145ac8e9d = (delta > (int64_t)DAT_145ac92f8) ? 1 : 0;
    }
    return DAT_145ac8e9d;
}
}   // namespace f4m_140f1a4d0

// @f4 0x140f1a510
namespace f4m_140f1a510 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140f1a510(bool enable);
};

void NiCamera::FUN_140f1a510(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140f1a510

// @f4 0x140f1a540
namespace f4m_140f1a540 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140f1a540(bool enable);
};

void NiCamera::FUN_140f1a540(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140f1a540

// @f4 0x140f1a570
namespace f4m_140f1a570 {
// A handle-counted object: the low ten bits of the count at +8 are the references.
struct HandleRefObject
{
	virtual ~HandleRefObject();
	virtual void DeleteThis();

	volatile long refCount;

	void DecRef()
	{
		if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
			DeleteThis();
	}
};

// The object the array points at; its handle-counted base sits at +0x20.
struct FormBase
{
	virtual ~FormBase();

	void* unk08;
	void* unk10;
	void* unk18;
};

struct Reference : FormBase, HandleRefObject
{
};

// A counted pointer to a reference.
struct ReferencePtr
{
	~ReferencePtr()
	{
		if (object)
			object->DecRef();
	}

	Reference* object;
};

// A 16-byte entry: a counted pointer to a reference and an 8-byte value.
struct ReferenceEntry
{
	ReferencePtr object;
	uint64_t value;
};

// An array of 16-byte entries led by a counted pointer (the allocator's block at +0, the count at +0x10).
struct ReferencePtrArray_140f1a570
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	void FUN_140f1a570(bool a_freeMemory);
};

// Drops every element and empties the array; frees the block too when asked.
void ReferencePtrArray_140f1a570::FUN_140f1a570(bool a_freeMemory)
{
	ReferenceEntry* items = static_cast<ReferenceEntry*>(allocator.data);
	if (items)
	{
		uint32_t count = base.size;
		for (uint32_t i = 0; i < count; ++i)
			items[i].~ReferenceEntry();
		if (a_freeMemory)
			allocator.Deallocate();
		base.size = 0;
	}
}
}   // namespace f4m_140f1a570

// @f4 0x140f1a600
namespace f4m_140f1a600 {
struct ProcessListJobs_MFJobData;  // ProcessListJobs::MFJobData

// BSTArray<ProcessListJobs::MFJobData, BSTArrayHeapAllocator>
struct ProcessListJobs_MFJobDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ProcessListJobs_MFJobDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140f1a600

// @f4 0x140f1a630
namespace f4m_140f1a630 {
// FUN_140f1a630: empties a heap array: when it has a buffer, destroys its elements (FUN_140f1aa10 over the whole
// range), gives the buffer back when asked, and sets the size to 0. The array uses include/ BSTArray.h; the owning
// struct is a private stand-in in own words.

struct ElementArray
{
    void FUN_140f1a630(bool release);
    void FUN_140f1aa10(uint32_t first, uint32_t count);   // destroys a range of elements

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void ElementArray::FUN_140f1a630(bool release)
{
    if (allocator.data)
    {
        FUN_140f1aa10(0, base.size);
        if (release)
            allocator.Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_140f1a630

// @f4 0x140f1a670
namespace f4m_140f1a670 {
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);
    uint32_t refCount;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140f1a670(RefCountedArray* array, bool freeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedObject** entry = static_cast<RefCountedObject**>(array->allocator.data);
            do {
                RefCountedObject* object = *entry;
                if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_140f1a670

// @f4 0x140f1a6f0
namespace f4m_140f1a6f0 {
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
void FUN_140f1a6f0(ObjectArena* arena, bool release)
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
}   // namespace f4m_140f1a6f0

// @f4 0x140f1a840
namespace f4m_140f1a840 {
// FUN_140f1a840: clears the object's 0x4000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_140f1a840 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_140f1a840 {
    void FUN_140f1a840();

    uint64_t       table[0x800];  // 0
    Bucket_140f1a840 buckets[4];    // 4000
};

void Object_140f1a840::FUN_140f1a840()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_140f1a840

// @f4 0x140f1a880
namespace f4m_140f1a880 {
struct Page_140f1a880 {
    uint32_t items[32];
    Page_140f1a880* next;
};

struct ChunkQueue_140f1a880 {
    uint64_t unk00;
    Page_140f1a880* head;
    Page_140f1a880** tailNext;
    Page_140f1a880* tail;
    Page_140f1a880* freeList;
    uint32_t* headPtr;
    uint32_t* curItem;
    uint32_t count;
};

extern "C" void FUN_141b138c0(void* q, void* page);

// src: reasoned name
void ChunkQueue_PopFrontItem_140f1a880(ChunkQueue_140f1a880* q, bool freePages)
{
    q->curItem += 1;
    Page_140f1a880* cur = q->head;
    if (q->curItem >= reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(cur) + 0x80)) {
        Page_140f1a880* next = cur->next;
        if (cur == q->tail) {
            q->tailNext = &q->head;
            q->headPtr = 0;
            q->curItem = 0;
            q->tail = 0;
        } else {
            q->curItem = next->items;
        }
        if (freePages) {
            FUN_141b138c0(q, cur);
        } else {
            cur->next = q->freeList;
            q->freeList = q->head;
        }
        q->head = next;
    }
    --q->count;
}
}   // namespace f4m_140f1a880

// @f4 0x140f1a9a0
namespace f4m_140f1a9a0 {
class Iface_140f1a9a0 {
public:
    virtual void Unk00();
    virtual void Destroy();
    volatile long refs;     // 0x08
    void Release() { if ((_InterlockedExchangeAdd(&refs, -1) - 1 & 0x3ff) == 0) Destroy(); }
};

struct Holder_140f1a9a0 {
    char pad[0x20];
    Iface_140f1a9a0 iface;
};

struct Slot_140f1a9a0 {
    Holder_140f1a9a0* holder;
    void* extra;
    ~Slot_140f1a9a0() { if (holder) holder->iface.Release(); }
};

struct Arr_140f1a9a0 {
    Slot_140f1a9a0* data;
};

void FUN_140f1a9a0(Arr_140f1a9a0* arr, uint32_t index, uint32_t count) {
    Slot_140f1a9a0* it = arr->data + index;
    for (uint32_t i = 0; i < count; ++i, ++it)
        it->~Slot_140f1a9a0();
}
}   // namespace f4m_140f1a9a0

// @f4 0x140f1aa00
namespace f4m_140f1aa00 {
// Does nothing (an empty override or callback).
void FUN_140f1aa00()
{
}
}   // namespace f4m_140f1aa00

// @f4 0x140f1ab10
namespace f4m_140f1ab10 {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct RefObjectPtrArray_140f1ab10
{
    NiRefObject** data;  // 00
};

void FUN_140f1ab10(RefObjectPtrArray_140f1ab10* a_array, uint32_t a_start, uint32_t a_count)
{
    NiRefObject** iter = a_array->data + a_start;
    for (uint32_t i = 0; i < a_count; ++i) {
        NiRefObject* object = iter[i];
        if (object) {
            object->DecRefCount();
        }
    }
}
}   // namespace f4m_140f1ab10

// @f4 0x140f1abb0
namespace f4m_140f1abb0 {
// The movement controller global.  src: reasoned name
extern "C" void* DAT_1458cee98;

// The adapter's virtual table.  src: symbol map
extern "C" char DAT_142d46b10[];

// Applies the adapter to the controller.  src: reasoned name
extern "C" void FUN_140f10c20(void* aController, void* aAdapter);

// The AI adapter record.  src: reasoned name
struct Adapter
{
    void* m_pVtbl;  // 0x00
    void* m_pArg;   // 0x08
};

// Applies the movement controller adapter.
// src: reasoned name
void FUN_140f1abb0(void* a1, void* a2)
{
    Adapter adapter;
    adapter.m_pVtbl = DAT_142d46b10;
    adapter.m_pArg = a2;
    FUN_140f10c20(DAT_1458cee98, &adapter);
}
}   // namespace f4m_140f1abb0

// @f4 0x140f1abe0
namespace f4m_140f1abe0 {
extern void* DAT_1458cee98;
void FUN_140f10b50(void*);

void FUN_140f1abe0()
{
    FUN_140f10b50(DAT_1458cee98);
}
}   // namespace f4m_140f1abe0

// @f4 0x140f1abf0
namespace f4m_140f1abf0 {
struct Obj {
    char m_pad[0x478];
    int m_value;
};

void FUN_140f1abf0(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_140f1abf0

// @f4 0x140f1ac00
namespace f4m_140f1ac00 {
struct Object;

struct Object
{
    uint8_t pad0[0x5200];
    unsigned char m8; // +0x8
};

void FUN_140f19ec0(void*);

void FUN_140f1ac00(Object* apArg1)
{
    FUN_140f19ec0(&apArg1->m8);
}
}   // namespace f4m_140f1ac00

// @f4 0x140f1ac10
namespace f4m_140f1ac10 {
uint32_t *FUN_140f1ac10(const void *object, uint32_t *destination) {
  const char *bytes = static_cast<const char *>(object);
  *destination = *reinterpret_cast<const uint32_t *>(bytes + 0x54);
  return destination;
}
}   // namespace f4m_140f1ac10

// @f4 0x140f1ac20
namespace f4m_140f1ac20 {
// src: reasoned - read qword at offset 0x98
long long FUN_140f1ac20(void* self)
{
    return *(long long*)((char*)self + 0x98);
}
}   // namespace f4m_140f1ac20

// @f4 0x140f1ac30
namespace f4m_140f1ac30 {
typedef uint8_t Entry[24];

// src: REASONED counts the entries between the two referenced pointers.
ptrdiff_t Count18ByteEntriesFrom0To0_140f1ac30(const Entry* const* start, const Entry* const* finish) {
    return finish[0] - start[0];
}
}   // namespace f4m_140f1ac30

// @f4 0x140f1ac60
namespace f4m_140f1ac60 {
int64_t FUN_140f1ac60(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace f4m_140f1ac60

// @f4 0x140f1ac70
namespace f4m_140f1ac70 {
void* FUN_140f1ac70(void* value)
{
    return value;
}
}   // namespace f4m_140f1ac70

// @f4 0x140f1ac80
namespace f4m_140f1ac80 {
void* FUN_140f1ac80(void* value)
{
    return value;
}
}   // namespace f4m_140f1ac80

// @f4 0x140f1ac90
namespace f4m_140f1ac90 {
class RefBase_140f1ac90
{
public:
	virtual void v0();
	virtual void Destroy();

	volatile long refCount;     // 0x08
};

struct Object_140f1ac90
{
	char pad00[0x1a];
	uint8_t type;               // 0x1a
	char pad1b[0x20 - 0x1b];
	RefBase_140f1ac90 ref;      // 0x20
	char pad30[0x128 - 0x30];
	char payload[1];            // 0x128
};

Object_140f1ac90* FUN_140152c90(uint32_t id) throw();

void* FUN_140f1ac90(void* self, uint32_t id)
{
	void* result = 0;
	Object_140f1ac90* object = FUN_140152c90(id);
	if (object && object->type == 0x41)
	{
		_InterlockedIncrement((long*)&object->ref.refCount);
		result = object->payload;
		RefBase_140f1ac90* ref = &object->ref;
		if (((_InterlockedExchangeAdd(&ref->refCount, -1) - 1) & 0x3ff) == 0)
			ref->Destroy();
	}
	return result;
}
}   // namespace f4m_140f1ac90

// @f4 0x140f1ad70
namespace f4m_140f1ad70 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_140f1ad70(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_140f1ad70(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 16);
}
}   // namespace f4m_140f1ad70

// @f4 0x140f1adb0
namespace f4m_140f1adb0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_140f1adb0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_140f1adb0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 16);
}
}   // namespace f4m_140f1adb0

// @f4 0x140f1adf0
namespace f4m_140f1adf0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_140f1adf0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_140f1adf0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 16);
}
}   // namespace f4m_140f1adf0

// @f4 0x140f1ae30
namespace f4m_140f1ae30 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_140f1ae30(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_140f1ae30(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 16);
}
}   // namespace f4m_140f1ae30

// @f4 0x140f1aed0
namespace f4m_140f1aed0 {
extern void* DAT_145aa4388;
void FUN_140e99520(void*);

void FUN_140f1aed0()
{
    FUN_140e99520(DAT_145aa4388);
}
}   // namespace f4m_140f1aed0

// @f4 0x140f1aee0
namespace f4m_140f1aee0 {
struct ListEntry {
    void* data;
    ListEntry* next;
};

int FUN_140f1aee0(ListEntry* entry)
{
    int count = 0;
    while (entry != nullptr)
    {
        if (entry->data != nullptr)
        {
            count++;
        }
        entry = entry->next;
    }
    return count;
}
}   // namespace f4m_140f1aee0

// @f4 0x140f1af00
namespace f4m_140f1af00 {
struct Anonymous_namespace_PackageLocationsAwaitingPaths;  // `anonymous_namespace'::PackageLocationsAwaitingPaths

// BSTArray<`anonymous_namespace'::PackageLocationsAwaitingPaths, BSTArrayHeapAllocator>
struct Anonymous_namespace_PackageLocationsAwaitingPathsArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Anonymous_namespace_PackageLocationsAwaitingPathsArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 24  /* sizeof(`anonymous_namespace'::PackageLocationsAwaitingPaths) */);
}
}   // namespace f4m_140f1af00

// @f4 0x140f1af30
namespace f4m_140f1af30 {
struct BSTSmartPointerSyncQueueObjBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerSyncQueueObjBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerSyncQueueObjBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_140f1af30

// @f4 0x140f1afa0
namespace f4m_140f1afa0 {
struct RingQueueCursor140f1afa0 {
    __declspec(align(128)) volatile long sequence;
};

struct PointerRingQueue140f1afa0 {
    static const uint32_t capacity = 2048;
    void* slots[capacity];
    RingQueueCursor140f1afa0 readClaimed;
    RingQueueCursor140f1afa0 readCompleted;
    RingQueueCursor140f1afa0 writeCompleted;
};

// src: reasoned name from claiming a readable ring slot and advancing the completed reads.
void* PopPointerRingQueue_140f1afa0(PointerRingQueue140f1afa0* queue)
{
    const uint32_t slotMask = PointerRingQueue140f1afa0::capacity - 1;
    long claimed = queue->readClaimed.sequence;
    while (claimed != queue->writeCompleted.sequence) {
        const long next = static_cast<long>(static_cast<uint32_t>(claimed) + 1);
        if (_InterlockedCompareExchange(&queue->readClaimed.sequence, next, claimed) == claimed) {
            const uint32_t index = static_cast<uint32_t>(claimed) & slotMask;
            void*& slot = queue->slots[index];
            void* item = slot;
            slot = nullptr;

            long completed = queue->readCompleted.sequence;
            while (!queue->slots[static_cast<uint32_t>(queue->readCompleted.sequence) & slotMask]) {
                if (queue->readCompleted.sequence == queue->readClaimed.sequence) {
                    break;
                }
                const long nextCompleted = static_cast<long>(static_cast<uint32_t>(completed) + 1);
                if (_InterlockedCompareExchange(&queue->readCompleted.sequence, nextCompleted, completed) != completed) {
                    break;
                }
                completed = queue->readCompleted.sequence;
            }
            return item;
        }
        claimed = queue->readClaimed.sequence;
    }

    return nullptr;
}
}   // namespace f4m_140f1afa0
