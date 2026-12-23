// src/f4staging/f4blk_140d20000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x140d2e140
namespace f4m_140d2e140 {
struct RefObj_140d2e140 {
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
struct QueueElem_140d2e140 {
    RefObj_140d2e140* ptr;
    ~QueueElem_140d2e140() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_140d2e140 {
    QueueElem_140d2e140 items[256];
    QueuePage_140d2e140* next;
};

struct PagedQueue_140d2e140 {
    QueuePage_140d2e140* headPage;
    QueuePage_140d2e140** tailNextPtr;
    QueuePage_140d2e140* tailPage;
    QueuePage_140d2e140* freePages;
    QueueElem_140d2e140* writePtr;
    QueueElem_140d2e140* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_140d2e140* queue, QueuePage_140d2e140* page);

inline void PagedQueue_140d2e140::ReleaseHeadPage(bool freeMem) {
    QueuePage_140d2e140* next = headPage->next;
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
void ClearPagedQueue_140d2e140(PagedQueue_140d2e140* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_140d2e140();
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
            QueuePage_140d2e140* next = q->freePages->next;
            FUN_141b137e0(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_140d2e140

// @f4 0x140d2e290
namespace f4m_140d2e290 {
struct RefObj_140d2e290 {
    virtual void DeleteObj(int freeMem);
    uint64_t headerFields[5];
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteObj(1);
        }
        return remaining;
    }
};
struct QueueElem_140d2e290 {
    RefObj_140d2e290* ptr;
    ~QueueElem_140d2e290() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_140d2e290 {
    QueueElem_140d2e290 items[256];
    QueuePage_140d2e290* next;
};

struct PagedQueue_140d2e290 {
    QueuePage_140d2e290* headPage;
    QueuePage_140d2e290** tailNextPtr;
    QueuePage_140d2e290* tailPage;
    QueuePage_140d2e290* freePages;
    QueueElem_140d2e290* writePtr;
    QueueElem_140d2e290* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_140d2e290* queue, QueuePage_140d2e290* page);

inline void PagedQueue_140d2e290::ReleaseHeadPage(bool freeMem) {
    QueuePage_140d2e290* next = headPage->next;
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
void ClearPagedQueue_140d2e290(PagedQueue_140d2e290* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_140d2e290();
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
            QueuePage_140d2e290* next = q->freePages->next;
            FUN_141b137e0(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_140d2e290

// @f4 0x140d2e3e0
namespace f4m_140d2e3e0 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void FUN_140d2e3e0(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace f4m_140d2e3e0

// @f4 0x140d2e420
namespace f4m_140d2e420 {
// Storage of a lock-free producer/consumer queue: 64 slots followed by the
// cursors, each cursor on its own 128-byte line. // src: PDB 1.10.155
struct PtrMultiProdConsMuzzleFlash
{
    const void* slots[64];          // 0x000
    unsigned int uiQueueStart;      // 0x200
    unsigned int padStart[31];
    unsigned int uiQueueFetched;    // 0x280
    unsigned int padFetched[31];
    unsigned int uiQueueEnd;        // 0x300
    unsigned int padEnd[31];
    unsigned int uiQueueAlloced;    // 0x380
};

void FUN_142936d38(__int64, int, int);

// BSTLocklessQueue::PtrMultiProdCons<MuzzleFlash const *, 64, 0>::Clear
// src: PDB 1.10.155
void FUN_140d2e420(PtrMultiProdConsMuzzleFlash* apQueue)
{
    FUN_142936d38(reinterpret_cast<__int64>(apQueue), 0, sizeof(apQueue->slots));
    apQueue->uiQueueStart = 0;
    apQueue->uiQueueEnd = 0;
    apQueue->uiQueueFetched = 0;
    apQueue->uiQueueAlloced = 0;
}
}   // namespace f4m_140d2e420

// @f4 0x140d2e4a0
namespace f4m_140d2e4a0 {
// FUN_140d2e4a0: clears the object's 0x8000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_140d2e4a0 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_140d2e4a0 {
    void FUN_140d2e4a0();

    uint64_t       table[0x1000];  // 0
    Bucket_140d2e4a0 buckets[4];    // 8000
};

void Object_140d2e4a0::FUN_140d2e4a0()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_140d2e4a0

// @f4 0x140d2e4e0
namespace f4m_140d2e4e0 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void FUN_140d2e4e0(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace f4m_140d2e4e0

// @f4 0x140d2e520
namespace f4m_140d2e520 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void FUN_140d2e520(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace f4m_140d2e520

// @f4 0x140d2e560
namespace f4m_140d2e560 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void FUN_140d2e560(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace f4m_140d2e560

// @f4 0x140d2e5a0
namespace f4m_140d2e5a0 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void FUN_140d2e5a0(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace f4m_140d2e5a0

// @f4 0x140d2e5e0
namespace f4m_140d2e5e0 {
// FUN_140d2e5e0: clears the object's 0x8000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_140d2e5e0 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_140d2e5e0 {
    void FUN_140d2e5e0();

    uint64_t       table[0x1000];  // 0
    Bucket_140d2e5e0 buckets[4];    // 8000
};

void Object_140d2e5e0::FUN_140d2e5e0()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_140d2e5e0

// @f4 0x140d2e620
namespace f4m_140d2e620 {
// FUN_140d2e620: clears the object's 0x100-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_140d2e620 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_140d2e620 {
    void FUN_140d2e620();

    uint64_t       table[0x20];  // 0
    Bucket_140d2e620 buckets[4];    // 100
};

void Object_140d2e620::FUN_140d2e620()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_140d2e620

// @f4 0x140d2e660
namespace f4m_140d2e660 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void FUN_140d2e660(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace f4m_140d2e660

// @f4 0x140d2e6a0
namespace f4m_140d2e6a0 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void FUN_140d2e6a0(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace f4m_140d2e6a0

// @f4 0x140d2e6e0
namespace f4m_140d2e6e0 {
extern "C" void FUN_141b137e0(void* q, void* page);

struct Page_140d2e6e0 {
    uint64_t items[256];
    Page_140d2e6e0* next;
};

struct ChunkQueue_140d2e6e0 {
    Page_140d2e6e0* head;
    Page_140d2e6e0** tailNext;
    Page_140d2e6e0* tail;
    Page_140d2e6e0* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_140d2e6e0(ChunkQueue_140d2e6e0* q, bool freePages)
{
    unsigned char take = freePages;
    q->curItem += 1;
    Page_140d2e6e0* cur = q->head;
    uint64_t* pageEnd = cur->items + 256;
    if (q->curItem < pageEnd) {
        q->count -= 1;
        return;
    }
    Page_140d2e6e0* next = cur->next;
    if (cur == q->tail) {
        q->tailNext = &q->head;
        q->headPtr = 0;
        q->curItem = 0;
        q->tail = 0;
    } else {
        q->curItem = next->items;
    }
    if (take) {
        FUN_141b137e0(q, cur);
        q->head = next;
    } else {
        cur->next = q->freeList;
        Page_140d2e6e0* oldHead = q->head;
        q->head = next;
        q->freeList = oldHead;
    }
    q->count -= 1;
}
}   // namespace f4m_140d2e6e0

// @f4 0x140d2e770
namespace f4m_140d2e770 {
extern "C" void FUN_141b137e0(void* q, void* page);

struct Page_140d2e770 {
    uint64_t items[256];
    Page_140d2e770* next;
};

struct ChunkQueue_140d2e770 {
    Page_140d2e770* head;
    Page_140d2e770** tailNext;
    Page_140d2e770* tail;
    Page_140d2e770* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_140d2e770(ChunkQueue_140d2e770* q, bool freePages)
{
    unsigned char take = freePages;
    q->curItem += 1;
    Page_140d2e770* cur = q->head;
    uint64_t* pageEnd = cur->items + 256;
    if (q->curItem < pageEnd) {
        q->count -= 1;
        return;
    }
    Page_140d2e770* next = cur->next;
    if (cur == q->tail) {
        q->tailNext = &q->head;
        q->headPtr = 0;
        q->curItem = 0;
        q->tail = 0;
    } else {
        q->curItem = next->items;
    }
    if (take) {
        FUN_141b137e0(q, cur);
        q->head = next;
    } else {
        cur->next = q->freeList;
        Page_140d2e770* oldHead = q->head;
        q->head = next;
        q->freeList = oldHead;
    }
    q->count -= 1;
}
}   // namespace f4m_140d2e770

// @f4 0x140d2e800
namespace f4m_140d2e800 {
extern "C" void FUN_141b137e0(void* q, void* page);

struct Item_140d2e800 {
    char data[16];
};

struct Page_140d2e800 {
    Item_140d2e800 items[256];
    Page_140d2e800* next;
};

struct ChunkQueue_140d2e800 {
    Page_140d2e800* head;
    Page_140d2e800** tailNext;
    Page_140d2e800* tail;
    Page_140d2e800* freeList;
    Item_140d2e800* headPtr;
    Item_140d2e800* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_140d2e800(ChunkQueue_140d2e800* q, bool freePages)
{
    unsigned char take = freePages;
    q->curItem += 1;
    Page_140d2e800* cur = q->head;
    Item_140d2e800* pageEnd = cur->items + 256;
    if (q->curItem < pageEnd) {
        q->count -= 1;
        return;
    }
    Page_140d2e800* next = cur->next;
    if (cur == q->tail) {
        q->tailNext = &q->head;
        q->headPtr = 0;
        q->curItem = 0;
        q->tail = 0;
    } else {
        q->curItem = next->items;
    }
    if (take) {
        FUN_141b137e0(q, cur);
        q->head = next;
    } else {
        cur->next = q->freeList;
        Page_140d2e800* oldHead = q->head;
        q->head = next;
        q->freeList = oldHead;
    }
    q->count -= 1;
}
}   // namespace f4m_140d2e800

// @f4 0x140d2e890
namespace f4m_140d2e890 {
// BSTObjectArena<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTObjectArenaHeapAlloc,256>::ClearFront  // src: PDB 1.10.155

extern "C" void FUN_141b137e0(void* apArena, void* apPage);  // BSTObjectArenaHeapAlloc::Deallocate

// Arena of 256 BSPointerHandle objects (4 bytes each) per page; the page links its next page after the buffer.
struct BSTObjectArena
{
    struct Page
    {
        char cBuffer[0x400];
        Page* pNext;
    };

    Page* pHead;          // 00
    Page** ppTail;        // 08
    Page* pCurr;          // 10
    Page* pAvail;         // 18
    char* pCurrAddPos;    // 20
    char* pCurrHeadPos;   // 28
    unsigned int Size;    // 30
};

void FUN_140d2e890(BSTObjectArena* apArena, bool abFreeMemory)
{
    apArena->pCurrHeadPos += 4;
    BSTObjectArena::Page* pHead = apArena->pHead;
    if (apArena->pCurrHeadPos < (char*)&pHead->pNext)
    {
        --apArena->Size;
        return;
    }
    BSTObjectArena::Page* pNext = pHead->pNext;
    if (pHead == apArena->pCurr)
    {
        apArena->ppTail = (BSTObjectArena::Page**)apArena;
        apArena->pCurrAddPos = nullptr;
        apArena->pCurrHeadPos = nullptr;
        apArena->pCurr = nullptr;
    }
    else
    {
        apArena->pCurrHeadPos = (char*)pNext;
    }
    if (abFreeMemory)
    {
        FUN_141b137e0(apArena, pHead);
        --apArena->Size;
        apArena->pHead = pNext;
        return;
    }
    pHead->pNext = apArena->pAvail;
    BSTObjectArena::Page* oldHead = apArena->pHead;
    apArena->pHead = pNext;
    apArena->pAvail = oldHead;
    --apArena->Size;
}
}   // namespace f4m_140d2e890

// @f4 0x140d2e920
namespace f4m_140d2e920 {
extern "C" void FUN_140d34ba0(void* self, uint8_t flag);

struct RefCounted_140d2e920 {
    void* vtable;
    volatile long refCount;
    uint8_t unk0c[4];
};

struct Cls_140d2e920 {
    void* vtable;
    uint8_t unk08[0x20];
    RefCounted_140d2e920** cur;
    uint32_t count;
};

extern "C" void FUN_140d2e920(Cls_140d2e920* self, uint8_t flag)
{
    RefCounted_140d2e920* p = *self->cur;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(__fastcall*)(void*, int)>(vt[0])(p, 1);
        }
    }
    self->cur = self->cur + 1;
    if (self->cur >= reinterpret_cast<RefCounted_140d2e920**>(self->vtable) + 0x100) {
        FUN_140d34ba0(self, flag);
    }
    --self->count;
}
}   // namespace f4m_140d2e920

// @f4 0x140d2e980
namespace f4m_140d2e980 {
extern "C" void FUN_1401bdc10(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool a);
extern "C" void FUN_140d34c20(void* self, bool a);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_140d2e980 {
    volatile long refCount;
};

struct Cls_140d2e980 {
    uint8_t unk00[0x28];
    void** unk28;
    uint32_t unk30;
};

extern "C" void FUN_140d2e980(Cls_140d2e980* self, bool flag)
{
    RefCounted_140d2e980* rdi = static_cast<RefCounted_140d2e980*>(*self->unk28);
    if (rdi != nullptr) {
        if (_InterlockedDecrement(&rdi->refCount) == 0) {
            FUN_1401bdc10(rdi);
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, rdi, false);
        }
    }
    void* base = *reinterpret_cast<void**>(self);
    self->unk28 = reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk28) + 8);
    if (reinterpret_cast<uint8_t*>(self->unk28) >= reinterpret_cast<uint8_t*>(base) + 0x800) {
        FUN_140d34c20(self, flag);
    }
    --self->unk30;
}
}   // namespace f4m_140d2e980

// @f4 0x140d2ea10
namespace f4m_140d2ea10 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// One page of the queue: 256 pointers, then the link to the next page.
struct PointerQueuePageEA10
{
	NiPointer<NiRefObject> m_items[256];  // 000
	PointerQueuePageEA10*  m_next;        // 800
};

struct PointerQueueEA10;

void FUN_140d34ca0(PointerQueueEA10* a_queue, bool a_arg);

// A queue of reference-counted pointers kept in pages; FUN_140d2ea10 drops the front entry.
struct PointerQueueEA10
{
	PointerQueuePageEA10*   m_frontPage;  // 00
	void*                   unk08;        // 08
	void*                   unk10;        // 10
	void*                   unk18;        // 18
	void*                   unk20;        // 20
	NiPointer<NiRefObject>* m_front;      // 28
	int                     m_count;      // 30

	void FUN_140d2ea10(bool a_arg);
};

void PointerQueueEA10::FUN_140d2ea10(bool a_arg)
{
	m_front->Release();
	++m_front;
	if (m_front >= m_frontPage->m_items + 256) {
		FUN_140d34ca0(this, a_arg);
	}
	--m_count;
}
}   // namespace f4m_140d2ea10

// @f4 0x140d2ea70
namespace f4m_140d2ea70 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// One page of the queue: 256 pointers, then the link to the next page.
struct PointerQueuePageEA70
{
	NiPointer<NiRefObject> m_items[256];  // 000
	PointerQueuePageEA70*  m_next;        // 800
};

struct PointerQueueEA70;

void FUN_140d34d20(PointerQueueEA70* a_queue, bool a_arg);

// A queue of reference-counted pointers kept in pages; FUN_140d2ea70 drops the front entry.
struct PointerQueueEA70
{
	PointerQueuePageEA70*   m_frontPage;  // 00
	void*                   unk08;        // 08
	void*                   unk10;        // 10
	void*                   unk18;        // 18
	void*                   unk20;        // 20
	NiPointer<NiRefObject>* m_front;      // 28
	int                     m_count;      // 30

	void FUN_140d2ea70(bool a_arg);
};

void PointerQueueEA70::FUN_140d2ea70(bool a_arg)
{
	m_front->Release();
	++m_front;
	if (m_front >= m_frontPage->m_items + 256) {
		FUN_140d34d20(this, a_arg);
	}
	--m_count;
}
}   // namespace f4m_140d2ea70

// @f4 0x140d2ead0
namespace f4m_140d2ead0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// One page of the queue: 256 pointers, then the link to the next page.
struct PointerQueuePageEAD0
{
	NiPointer<NiRefObject> m_items[256];  // 000
	PointerQueuePageEAD0*  m_next;        // 800
};

struct PointerQueueEAD0;

void FUN_140d34da0(PointerQueueEAD0* a_queue, bool a_arg);

// A queue of reference-counted pointers kept in pages; FUN_140d2ead0 drops the front entry.
struct PointerQueueEAD0
{
	PointerQueuePageEAD0*   m_frontPage;  // 00
	void*                   unk08;        // 08
	void*                   unk10;        // 10
	void*                   unk18;        // 18
	void*                   unk20;        // 20
	NiPointer<NiRefObject>* m_front;      // 28
	int                     m_count;      // 30

	void FUN_140d2ead0(bool a_arg);
};

void PointerQueueEAD0::FUN_140d2ead0(bool a_arg)
{
	m_front->Release();
	++m_front;
	if (m_front >= m_frontPage->m_items + 256) {
		FUN_140d34da0(this, a_arg);
	}
	--m_count;
}
}   // namespace f4m_140d2ead0

// @f4 0x140d2eb30
namespace f4m_140d2eb30 {
template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class RefObjectCountAt30
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         unk08;       // 08
	void*         unk10;       // 10
	void*         unk18;       // 18
	void*         unk20;       // 20
	void*         unk28;       // 28
	volatile long m_refCount;  // 30
};

// One page of the queue: 256 pointers, then the link to the next page.
struct PointerQueuePageEB30
{
	NiPointer<RefObjectCountAt30> m_items[256];  // 000
	PointerQueuePageEB30*  m_next;        // 800
};

struct PointerQueueEB30;

void FUN_140d34e20(PointerQueueEB30* a_queue, bool a_arg);

// A queue of reference-counted pointers kept in pages; FUN_140d2eb30 drops the front entry.
struct PointerQueueEB30
{
	PointerQueuePageEB30*   m_frontPage;  // 00
	void*                   unk08;        // 08
	void*                   unk10;        // 10
	void*                   unk18;        // 18
	void*                   unk20;        // 20
	NiPointer<RefObjectCountAt30>* m_front;      // 28
	int                     m_count;      // 30

	void FUN_140d2eb30(bool a_arg);
};

void PointerQueueEB30::FUN_140d2eb30(bool a_arg)
{
	m_front->Release();
	++m_front;
	if (m_front >= m_frontPage->m_items + 256) {
		FUN_140d34e20(this, a_arg);
	}
	--m_count;
}
}   // namespace f4m_140d2eb30

// @f4 0x140d2eea0
namespace f4m_140d2eea0 {
// src: reasoned name

extern unsigned char DAT_142d3b4e0[];

void* FUN_140d2eea0()
{
    return DAT_142d3b4e0;
}
}   // namespace f4m_140d2eea0

// @f4 0x140d2eeb0
namespace f4m_140d2eeb0 {
// src: reasoned name

extern unsigned char DAT_142d3b490[];

void* FUN_140d2eeb0()
{
    return DAT_142d3b490;
}
}   // namespace f4m_140d2eeb0

// @f4 0x140d2eec0
namespace f4m_140d2eec0 {
// src: reasoned name

extern unsigned char DAT_142d3b4a8[];

void* FUN_140d2eec0()
{
    return DAT_142d3b4a8;
}
}   // namespace f4m_140d2eec0

// @f4 0x140d2eed0
namespace f4m_140d2eed0 {
// src: reasoned name

extern unsigned char DAT_142d3b4f8[];

void* FUN_140d2eed0()
{
    return DAT_142d3b4f8;
}
}   // namespace f4m_140d2eed0

// @f4 0x140d2eee0
namespace f4m_140d2eee0 {
// src: reasoned name

extern unsigned char DAT_142d3b550[];

void* FUN_140d2eee0()
{
    return DAT_142d3b550;
}
}   // namespace f4m_140d2eee0

// @f4 0x140d2eef0
namespace f4m_140d2eef0 {
// src: reasoned name

extern unsigned char DAT_142d3b590[];

void* FUN_140d2eef0()
{
    return DAT_142d3b590;
}
}   // namespace f4m_140d2eef0

// @f4 0x140d2ef00
namespace f4m_140d2ef00 {
// src: reasoned name

extern unsigned char DAT_142d3b570[];

void* FUN_140d2ef00()
{
    return DAT_142d3b570;
}
}   // namespace f4m_140d2ef00

// @f4 0x140d2ef10
namespace f4m_140d2ef10 {
// src: reasoned name

extern unsigned char DAT_142d3b530[];

void* FUN_140d2ef10()
{
    return DAT_142d3b530;
}
}   // namespace f4m_140d2ef10

// @f4 0x140d2ef20
namespace f4m_140d2ef20 {
// src: reasoned name

extern unsigned char DAT_142d3b4c8[];

void* FUN_140d2ef20()
{
    return DAT_142d3b4c8;
}
}   // namespace f4m_140d2ef20

// @f4 0x140d2ef30
namespace f4m_140d2ef30 {
// src: reasoned name

extern unsigned char DAT_142d3b510[];

void* FUN_140d2ef30()
{
    return DAT_142d3b510;
}
}   // namespace f4m_140d2ef30

// @f4 0x140d2ef40
namespace f4m_140d2ef40 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At400And500(const int* fields) {
    const int to = fields[320];
    const int from = fields[256];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace f4m_140d2ef40

// @f4 0x140d2ef60
namespace f4m_140d2ef60 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance64At200And300(const int* fields) {
    const int to = fields[192];
    const int from = fields[128];
    if ((to & 63) >= (from & 63)) {
        return (to & 63) - (from & 63);
    }
    return (to & 63) - (from & 63) + 64;
}
}   // namespace f4m_140d2ef60

// @f4 0x140d2ef80
namespace f4m_140d2ef80 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance8At80And180(const int* fields) {
    const int to = fields[96];
    const int from = fields[32];
    if ((to & 7) >= (from & 7)) {
        return (to & 7) - (from & 7);
    }
    return (to & 7) - (from & 7) + 8;
}
}   // namespace f4m_140d2ef80

// @f4 0x140d2efa0
namespace f4m_140d2efa0 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance4096At8000And8100(const int* fields) {
    const int to = fields[8256];
    const int from = fields[8192];
    if ((to & 4095) >= (from & 4095)) {
        return (to & 4095) - (from & 4095);
    }
    return (to & 4095) - (from & 4095) + 4096;
}
}   // namespace f4m_140d2efa0

// @f4 0x140d2efd0
namespace f4m_140d2efd0 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At400And500_140d2efd0(const int* fields) {
    const int to = fields[320];
    const int from = fields[256];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace f4m_140d2efd0

// @f4 0x140d2eff0
namespace f4m_140d2eff0 {
// BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BSAnimationGraphManager,
// BSTSmartPointerIntrusiveRefCount>,128,0>::GetNumElements  // src: PDB 1.10.155
struct LocklessQueueState
{
    unsigned char pad0[0x400];
    unsigned int uiQueueStart; // 0x400 // src: PDB 1.10.155
    unsigned char pad1[0xFC];
    unsigned int uiQueueEnd;   // 0x500 // src: PDB 1.10.155
};

__int64 __fastcall FUN_140d2eff0(LocklessQueueState* queue)
{
    struct RawIndices { unsigned int end; unsigned int start; };
    RawIndices raw = { queue->uiQueueEnd, queue->uiQueueStart };
    signed int start = (signed int)(raw.start & 0x7F);
    signed int end = (signed int)(raw.end & 0x7F);
    if (end >= start)
        return (unsigned int)(end - start);
    return (unsigned int)(end - start + 128);
}
}   // namespace f4m_140d2eff0
