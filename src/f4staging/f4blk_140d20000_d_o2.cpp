// src/f4staging/f4blk_140d20000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140d2d0a0
namespace f4m_140d2d0a0 {
void FUN_14010ec30(char*, char*);
extern char* DAT_1458cf080;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140d2d0a0(char* arg0, char* arg1)
{
    char* value1 = DAT_1458cf080;
    char* value2 = *reinterpret_cast<char**>(arg1);
    FUN_14010ec30(value1, value2);
    char* value4 = *reinterpret_cast<char**>(arg1);
    if (value4 != 0) {
        char* value5 = *reinterpret_cast<char**>(value4);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value4))[0](value4, 1);
    }
    return true;
}
}   // namespace f4m_140d2d0a0

// @f4 0x140d2d0e0
namespace f4m_140d2d0e0 {
// src: reasoned name (a rate-limited update check)

extern "C" unsigned int DAT_14378e3a8;

extern "C" void FUN_1424854f0(void* object);

// What the check looks at: the object to update and the tick it was last touched.
struct TimedUpdate {
    void* object;
    unsigned int lastTick;
};

// Runs the update when at least two ticks have passed since the object was last touched.
bool FUN_140d2d0e0(void* self, TimedUpdate* update)
{
    if (DAT_14378e3a8 - update->lastTick >= 2) {
        FUN_1424854f0(update->object);
        return true;
    }
    return false;
}
}   // namespace f4m_140d2d0e0

// @f4 0x140d2d110
namespace f4m_140d2d110 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_140fc7180(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140d2d110(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    if (value1 != 0) {
        FUN_140fc7180(value1);
        int value3 = DAT_1438cce00;
        if (value3 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value1, false);
    }
    return true;
}
}   // namespace f4m_140d2d110

// @f4 0x140d2d340
namespace f4m_140d2d340 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);

class Shared_FUN_1401bdc10
{
public:
	~Shared_FUN_1401bdc10() throw();

	static void operator delete(void* memory)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
	}

	volatile long refCount;
	char data[28];
};

struct Scope_140d2d340 {
	uint32_t saved;
	Scope_140d2d340() throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x56; }
	~Scope_140d2d340() throw() { DAT_146a8c9c0 = saved; }
};

struct Handle_140d2d340
{
	Handle_140d2d340(const Handle_140d2d340& o) throw() : p(o.p)
	{
		if (p)
			_InterlockedIncrement(&p->refCount);
	}
	~Handle_140d2d340() throw()
	{
		Shared_FUN_1401bdc10* s = p;
		if (s && _InterlockedDecrement(&s->refCount) == 0)
			delete s;
	}
	Shared_FUN_1401bdc10* p;
};

void FUN_140d2d340(void* unused, Handle_140d2d340* src)
{
	Scope_140d2d340 scope;
	Shared_FUN_1401bdc10* p = src->p;
	if (p)
	{
		_InterlockedIncrement(&p->refCount);
		if (_InterlockedDecrement(&p->refCount) == 0)
			delete p;
	}
}
}   // namespace f4m_140d2d340

// @f4 0x140d2d430
namespace f4m_140d2d430 {
extern __declspec(thread) int32_t DAT_146a8c9c0;
extern uint32_t DAT_14378e3a8;

struct BINKTEXTURESET;

struct MovieResource
{
    BINKTEXTURESET* pTextureSet;
    uint32_t uiQueueFrame;
    uint32_t pad0c;
};

class Movie
{
public:
    static void HandleDelete(BINKTEXTURESET* apTextureSet);
};

template <typename T, int N>
class QueueWithOverflow
{
public:
    void Push(const T& arItem);
};

struct AllocContext
{
    int32_t previous;

    void Enter(int32_t aContext)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = aContext;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

struct CleanupQueue_140d2d430
{
    uint64_t unk00[16];
    QueueWithOverflow<MovieResource, 4> ItemQueue;

    void FUN_140d2d430(const MovieResource& aItem);
};

void CleanupQueue_140d2d430::FUN_140d2d430(const MovieResource& aItem)
{
    AllocContext allocContext;
    allocContext.Enter(0x46);

    MovieResource aprocessedItem = aItem;
    if (DAT_14378e3a8 - aprocessedItem.uiQueueFrame >= 2)
    {
        Movie::HandleDelete(aprocessedItem.pTextureSet);
    }
    else
    {
        ItemQueue.Push(aprocessedItem);
    }

    allocContext.Leave();
}
}   // namespace f4m_140d2d430

// @f4 0x140d2d4b0
namespace f4m_140d2d4b0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    void Deallocate(void* apMemory, bool abAligned);

    // The heap manager lives in a static buffer and is set up on first use.
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

class MuzzleFlash
{
public:
    ~MuzzleFlash();

    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

    bool bEnabled;            // 0x00
    bool bMPSEnabled;         // 0x01
    bool bUpdateLight;        // 0x02
    float fEnableTimer;       // 0x04
    float fDurationTimer;     // 0x08
    void* spAVObject;         // 0x10
    void* spFireNode;         // 0x18
    void* spLight;            // 0x20
    void* pProjectile;        // 0x28
    void* pWeaponSource;      // 0x30
    uint32_t hParentReference;   // 0x38
};

// The memory context id of the calling thread, saved and restored around the cleanup.
struct SavedContext
{
    uint32_t value;
};

class MuzzleFlashCleanupQueue
{
public:
    void FUN_140d2d4b0(const MuzzleFlash* const& aItem);
};

// Deletes a queued muzzle flash right away, under the muzzle-flash memory context.
// src: PC_PDB_2019 0x140d2d4b0 (CleanupQueue<MuzzleFlashQueuePolicy, PointerCleanupPolicy, ...>::CleanupNow)
void MuzzleFlashCleanupQueue::FUN_140d2d4b0(const MuzzleFlash* const& aItem)
{
    SavedContext saved = { DAT_146a8c9c0 };
    DAT_146a8c9c0 = 0x56;
    delete aItem;
    DAT_146a8c9c0 = saved.value;
}
}   // namespace f4m_140d2d4b0

// @f4 0x140d2d6a0
namespace f4m_140d2d6a0 {
struct BSTEventSinkDeferredDeleter_QueueStatusEvent;  // BSTEventSink<DeferredDeleter::QueueStatusEvent>

// BSTArray<BSTEventSink<DeferredDeleter::QueueStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d2d6a0

// @f4 0x140d2d6d0
namespace f4m_140d2d6d0 {
struct IGCQueue;  // IGCQueue

// BSTArray<IGCQueue*, BSTArrayHeapAllocator>
struct IGCQueuePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void IGCQueuePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d2d6d0

// @f4 0x140d2d700
namespace f4m_140d2d700 {
struct QueuePage_140d2d700 {
    uint64_t items[256];
    QueuePage_140d2d700* next;
};

struct PagedQueue_140d2d700 {
    QueuePage_140d2d700* headPage;
    QueuePage_140d2d700** tailNextPtr;
    QueuePage_140d2d700* tailPage;
    QueuePage_140d2d700* freePages;
    uint64_t* writePtr;
    uint64_t* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_140d2d700* queue, QueuePage_140d2d700* page);

inline void PagedQueue_140d2d700::ReleaseHeadPage(bool freeMem) {
    QueuePage_140d2d700* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        FUN_141b137e0(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear POD paged queue entries and optionally release page pool)
void ClearPagedQueue_140d2d700(PagedQueue_140d2d700* q, bool freeAll) {
    while (q->count != 0) {
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_140d2d700* next = q->freePages->next;
            FUN_141b137e0(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_140d2d700

// @f4 0x140d2d830
namespace f4m_140d2d830 {
struct QueuePage_140d2d830 {
    uint64_t items[256];
    QueuePage_140d2d830* next;
};

struct PagedQueue_140d2d830 {
    QueuePage_140d2d830* headPage;
    QueuePage_140d2d830** tailNextPtr;
    QueuePage_140d2d830* tailPage;
    QueuePage_140d2d830* freePages;
    uint64_t* writePtr;
    uint64_t* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_140d2d830* queue, QueuePage_140d2d830* page);

inline void PagedQueue_140d2d830::ReleaseHeadPage(bool freeMem) {
    QueuePage_140d2d830* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        FUN_141b137e0(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear POD paged queue entries and optionally release page pool)
void ClearPagedQueue_140d2d830(PagedQueue_140d2d830* q, bool freeAll) {
    while (q->count != 0) {
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_140d2d830* next = q->freePages->next;
            FUN_141b137e0(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_140d2d830

// @f4 0x140d2d960
namespace f4m_140d2d960 {
// src: reasoned - releases a raw block of memory to the shared memory pool.
void FUN_141b137e0(void* apOwner, void* apBlock);

// A block holds 0x1000 bytes of fixed-size entries; the entry just past the
// payload links to the first entry of the next block.  // src: reasoned
struct EntryBlock16
{
    unsigned char data[0x1000];
    EntryBlock16* pNextEntry;   // +0x1000
};

// A chain of entry blocks handed out front to back.  // src: reasoned
struct EntryStore16
{
    EntryBlock16* pBlock;       // 0x00 block that holds the front entry
    void* pSelf;                // 0x08
    EntryBlock16* pLastBlock;   // 0x10 last block of the chain
    EntryBlock16* pFreeBlock;   // 0x18 blocks kept for reuse
    void* pReserved;            // 0x20
    unsigned char* pCursor;     // 0x28 next entry to release
    int numEntries;             // 0x30 entries still held in the front block

    void Release(bool a_releaseBlocks);
};

// Drops the front entries of the chain and then releases every block of the
// chain, recycling the blocks when a_releaseBlocks is false.
void EntryStore16::Release(bool a_releaseBlocks)
{
    while (this->numEntries != 0)
    {
        EntryBlock16* block = this->pBlock;
        this->pCursor += 0x10;
        unsigned char* end = block->data + 0x1000;
        if (this->pCursor >= end)
        {
            EntryBlock16* next = block->pNextEntry;
            if (block == this->pLastBlock)
            {
                this->pReserved = 0;
                this->pCursor = 0;
                this->pSelf = this;
                this->pLastBlock = 0;
            }
            else
            {
                this->pCursor = (unsigned char*)next;
            }
            if (a_releaseBlocks)
                FUN_141b137e0(this, block);
            else
            {
                *(EntryBlock16**)end = this->pFreeBlock;
                this->pFreeBlock = this->pBlock;
            }
            this->pBlock = next;
        }
        --this->numEntries;
    }

    while (this->pBlock != 0)
    {
        EntryBlock16* next = this->pBlock->pNextEntry;
        if (this->pBlock == this->pLastBlock)
        {
            this->pReserved = 0;
            this->pCursor = 0;
            this->pSelf = this;
            this->pLastBlock = 0;
        }
        else
        {
            this->pCursor = (unsigned char*)next;
        }
        if (a_releaseBlocks)
            FUN_141b137e0(this, this->pBlock);
        else
        {
            this->pBlock->pNextEntry = this->pFreeBlock;
            this->pFreeBlock = this->pBlock;
        }
        this->pBlock = next;
    }

    this->pLastBlock = 0;
    this->pReserved = 0;
    this->pCursor = 0;
    this->pSelf = this;

    if (a_releaseBlocks && this->pFreeBlock != 0)
    {
        do
        {
            EntryBlock16* next = this->pFreeBlock->pNextEntry;
            FUN_141b137e0(this, this->pFreeBlock);
            this->pFreeBlock = next;
        } while (this->pFreeBlock != 0);
    }
}
}   // namespace f4m_140d2d960

// @f4 0x140d2da90
namespace f4m_140d2da90 {
struct QueuePage_140d2da90 {
    uint32_t items[256];
    QueuePage_140d2da90* next;
};

struct PagedQueue_140d2da90 {
    QueuePage_140d2da90* headPage;
    QueuePage_140d2da90** tailNextPtr;
    QueuePage_140d2da90* tailPage;
    QueuePage_140d2da90* freePages;
    uint32_t* writePtr;
    uint32_t* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_140d2da90* queue, QueuePage_140d2da90* page);

inline void PagedQueue_140d2da90::ReleaseHeadPage(bool freeMem) {
    QueuePage_140d2da90* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        FUN_141b137e0(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear POD paged queue entries and optionally release page pool)
void ClearPagedQueue_140d2da90(PagedQueue_140d2da90* q, bool freeAll) {
    while (q->count != 0) {
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_140d2da90* next = q->freePages->next;
            FUN_141b137e0(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_140d2da90

// @f4 0x140d2dbc0
namespace f4m_140d2dbc0 {
struct RefObj_140d2dbc0 {
    virtual void DeleteObj(int freeMem);
    volatile long refCount;
    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteObj(1);
        }
    }
};
struct QueueElem_140d2dbc0 {
    RefObj_140d2dbc0* ptr;
    ~QueueElem_140d2dbc0() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_140d2dbc0 {
    QueueElem_140d2dbc0 items[256];
    QueuePage_140d2dbc0* next;
};

struct PagedQueue_140d2dbc0 {
    QueuePage_140d2dbc0* headPage;
    QueuePage_140d2dbc0** tailNextPtr;
    QueuePage_140d2dbc0* tailPage;
    QueuePage_140d2dbc0* freePages;
    QueueElem_140d2dbc0* writePtr;
    QueueElem_140d2dbc0* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_140d2dbc0* queue, QueuePage_140d2dbc0* page);

inline void PagedQueue_140d2dbc0::ReleaseHeadPage(bool freeMem) {
    QueuePage_140d2dbc0* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        FUN_141b137e0(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue_140d2dbc0(PagedQueue_140d2dbc0* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_140d2dbc0();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_140d2dbc0* next = q->freePages->next;
            FUN_141b137e0(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_140d2dbc0

// @f4 0x140d2dd10
namespace f4m_140d2dd10 {
// The page allocator of an object arena: pages from the game heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaHeapAlloc {
    // BSTObjectArenaHeapAlloc::Deallocate  // src: PC_PDB_2019 0x141b137e0
    void Deallocate(void* block) const;
};

// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

// A reference count kept inside the object.  src: PC_PDB_2019 (class name)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

// The release policy of BSTSmartPointer for objects with their own reference count.  src: PC_PDB_2019 (class name)
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            object->~T();
            T::operator delete(object);
        }
    }
};

// A pointer that holds a reference to its object.  src: PC_PDB_2019 (class name)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        if (object) {
            RefManager::Release(object);
        }
    }
    T* object;
};

// The biped animation data of an actor.  src: PC_PDB_2019 (class name)
class BipedAnim : public BSIntrusiveRefCounted {
public:
    // BipedAnim::~BipedAnim  // src: PC_PDB_2019 0x1401bdc10
    ~BipedAnim();
    void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 0x140d2dd10
template <>
void BSTObjectArena<BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaHeapAlloc, 256>::Clear(bool freePages)
{
    while (size) {
        front->~BSTSmartPointer();
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(page);
                head = next;
            } else {
                *link = this->freePages;
                this->freePages = head;
                head = next;
            }
        }
        --size;
    }
    while (head) {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(head);
        } else {
            head->next = this->freePages;
            this->freePages = head;
        }
        head = next;
    }
    last = 0;
    back = 0;
    front = 0;
    tail = &head;
    if (freePages) {
        while (this->freePages) {
            Page* next = this->freePages->next;
            this->Deallocate(this->freePages);
            this->freePages = next;
        }
    }
}
}   // namespace f4m_140d2dd10

// @f4 0x140d2dea0
namespace f4m_140d2dea0 {
struct RefObj_140d2dea0 {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem_140d2dea0 {
    RefObj_140d2dea0* ptr;
    ~QueueElem_140d2dea0() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_140d2dea0 {
    QueueElem_140d2dea0 items[256];
    QueuePage_140d2dea0* next;
};

struct PagedQueue_140d2dea0 {
    QueuePage_140d2dea0* headPage;
    QueuePage_140d2dea0** tailNextPtr;
    QueuePage_140d2dea0* tailPage;
    QueuePage_140d2dea0* freePages;
    QueueElem_140d2dea0* writePtr;
    QueueElem_140d2dea0* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_140d2dea0* queue, QueuePage_140d2dea0* page);

inline void PagedQueue_140d2dea0::ReleaseHeadPage(bool freeMem) {
    QueuePage_140d2dea0* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        FUN_141b137e0(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue_140d2dea0(PagedQueue_140d2dea0* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_140d2dea0();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_140d2dea0* next = q->freePages->next;
            FUN_141b137e0(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_140d2dea0

// @f4 0x140d2dff0
namespace f4m_140d2dff0 {
struct RefObj_140d2dff0 {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem_140d2dff0 {
    RefObj_140d2dff0* ptr;
    ~QueueElem_140d2dff0() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_140d2dff0 {
    QueueElem_140d2dff0 items[256];
    QueuePage_140d2dff0* next;
};

struct PagedQueue_140d2dff0 {
    QueuePage_140d2dff0* headPage;
    QueuePage_140d2dff0** tailNextPtr;
    QueuePage_140d2dff0* tailPage;
    QueuePage_140d2dff0* freePages;
    QueueElem_140d2dff0* writePtr;
    QueueElem_140d2dff0* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_140d2dff0* queue, QueuePage_140d2dff0* page);

inline void PagedQueue_140d2dff0::ReleaseHeadPage(bool freeMem) {
    QueuePage_140d2dff0* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        FUN_141b137e0(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue_140d2dff0(PagedQueue_140d2dff0* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_140d2dff0();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_140d2dff0* next = q->freePages->next;
            FUN_141b137e0(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_140d2dff0
