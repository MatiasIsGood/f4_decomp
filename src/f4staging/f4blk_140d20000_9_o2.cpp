// src/f4staging/f4blk_140d20000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140d29030
namespace f4m_140d29030 {
struct Slot_140d29030 {
    uint64_t f0;
};

struct Block_140d29030 {
    Slot_140d29030 slots[256];
    Block_140d29030* next;
};

struct BlockQueue_140d29030 {
    Block_140d29030* head;
    Block_140d29030** tailPtr;
    Block_140d29030* tail;
    Block_140d29030* freeList;
    Slot_140d29030* writeCur;
    Slot_140d29030* readCur;
    uint32_t count;

    void FUN_141b137e0(Block_140d29030* blk);
    void FUN_140d29030();
};

// src: reasoned name (BlockQueue destructor)
void BlockQueue_140d29030::FUN_140d29030() {
    while (count != 0) {
        ++readCur;
        Slot_140d29030* end = reinterpret_cast<Slot_140d29030*>(&head->next);
        if (readCur >= end) {
            Block_140d29030* next = *reinterpret_cast<Block_140d29030**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            FUN_141b137e0(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block_140d29030* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        FUN_141b137e0(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block_140d29030* next = freeList->next;
        FUN_141b137e0(freeList);
        freeList = next;
    }
}
}   // namespace f4m_140d29030

// @f4 0x140d29130
namespace f4m_140d29130 {
struct Slot_140d29130 {
    uint64_t f0, f1;
};

struct Block_140d29130 {
    Slot_140d29130 slots[256];
    Block_140d29130* next;
};

struct BlockQueue_140d29130 {
    Block_140d29130* head;
    Block_140d29130** tailPtr;
    Block_140d29130* tail;
    Block_140d29130* freeList;
    Slot_140d29130* writeCur;
    Slot_140d29130* readCur;
    uint32_t count;

    void FUN_141b137e0(Block_140d29130* blk);
    void FUN_140d29130();
};

// src: reasoned name (BlockQueue destructor)
void BlockQueue_140d29130::FUN_140d29130() {
    while (count != 0) {
        ++readCur;
        Slot_140d29130* end = reinterpret_cast<Slot_140d29130*>(&head->next);
        if (readCur >= end) {
            Block_140d29130* next = *reinterpret_cast<Block_140d29130**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            FUN_141b137e0(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block_140d29130* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        FUN_141b137e0(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block_140d29130* next = freeList->next;
        FUN_141b137e0(freeList);
        freeList = next;
    }
}
}   // namespace f4m_140d29130

// @f4 0x140d29230
namespace f4m_140d29230 {
struct QueuePage_140d29230 {
    uint32_t items[256];
    QueuePage_140d29230* next;
};

struct PagedQueue_140d29230 {
    QueuePage_140d29230* headPage;
    QueuePage_140d29230** tailNextPtr;
    QueuePage_140d29230* tailPage;
    QueuePage_140d29230* freePages;
    uint32_t* writePtr;
    uint32_t* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_140d29230* queue, QueuePage_140d29230* page);

inline void PagedQueue_140d29230::ReleaseHeadPage(bool freeMem) {
    QueuePage_140d29230* next = headPage->next;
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

// src: reasoned name (destroy POD paged queue entries and release all pages)
void DestroyPagedQueue_140d29230(PagedQueue_140d29230* q) {
    while (q->count != 0) {
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage_140d29230* next = q->freePages->next;
        FUN_141b137e0(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace f4m_140d29230

// @f4 0x140d29330
namespace f4m_140d29330 {
struct RefObj_140d29330 {
    virtual void DeleteObj(int freeMem);
    volatile long refCount;
    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteObj(1);
        }
    }
};
struct QueueElem_140d29330 {
    RefObj_140d29330* ptr;
    ~QueueElem_140d29330() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_140d29330 {
    QueueElem_140d29330 items[256];
    QueuePage_140d29330* next;
};

struct PagedQueue_140d29330 {
    QueuePage_140d29330* headPage;
    QueuePage_140d29330** tailNextPtr;
    QueuePage_140d29330* tailPage;
    QueuePage_140d29330* freePages;
    QueueElem_140d29330* writePtr;
    QueueElem_140d29330* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_140d29330* queue, QueuePage_140d29330* page);

inline void PagedQueue_140d29330::ReleaseHeadPage(bool freeMem) {
    QueuePage_140d29330* next = headPage->next;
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

// src: reasoned name (destroy refcounted smart-pointer paged queue entries and release all pages)
void DestroyPagedQueue_140d29330(PagedQueue_140d29330* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_140d29330();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage_140d29330* next = q->freePages->next;
        FUN_141b137e0(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace f4m_140d29330

// @f4 0x140d29450
namespace f4m_140d29450 {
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

    ~BSTObjectArena();

    // Removes the front item; frees its page when it was the page's last item.  src: PC_PDB_2019 (method name)
    void ClearFront(bool freePages)
    {
        front->~T();
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<T*>(link)) {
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

    // Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 (method name)
    void Clear(bool freePages)
    {
        while (size) {
            ClearFront(freePages);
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

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Frees every item and page.  src: PC_PDB_2019 0x140d29450
template <>
BSTObjectArena<BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaHeapAlloc, 256>::~BSTObjectArena()
{
    Clear(true);
}
}   // namespace f4m_140d29450

// @f4 0x140d295a0
namespace f4m_140d295a0 {
struct RefObj_140d295a0 {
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
struct QueueElem_140d295a0 {
    RefObj_140d295a0* ptr;
    ~QueueElem_140d295a0() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_140d295a0 {
    QueueElem_140d295a0 items[256];
    QueuePage_140d295a0* next;
};

struct PagedQueue_140d295a0 {
    QueuePage_140d295a0* headPage;
    QueuePage_140d295a0** tailNextPtr;
    QueuePage_140d295a0* tailPage;
    QueuePage_140d295a0* freePages;
    QueueElem_140d295a0* writePtr;
    QueueElem_140d295a0* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_140d295a0* queue, QueuePage_140d295a0* page);

inline void PagedQueue_140d295a0::ReleaseHeadPage(bool freeMem) {
    QueuePage_140d295a0* next = headPage->next;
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

// src: reasoned name (destroy refcounted smart-pointer paged queue entries and release all pages)
void DestroyPagedQueue_140d295a0(PagedQueue_140d295a0* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_140d295a0();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage_140d295a0* next = q->freePages->next;
        FUN_141b137e0(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace f4m_140d295a0

// @f4 0x140d296b0
namespace f4m_140d296b0 {
struct RefObj_140d296b0 {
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
struct QueueElem_140d296b0 {
    RefObj_140d296b0* ptr;
    ~QueueElem_140d296b0() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_140d296b0 {
    QueueElem_140d296b0 items[256];
    QueuePage_140d296b0* next;
};

struct PagedQueue_140d296b0 {
    QueuePage_140d296b0* headPage;
    QueuePage_140d296b0** tailNextPtr;
    QueuePage_140d296b0* tailPage;
    QueuePage_140d296b0* freePages;
    QueueElem_140d296b0* writePtr;
    QueueElem_140d296b0* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_140d296b0* queue, QueuePage_140d296b0* page);

inline void PagedQueue_140d296b0::ReleaseHeadPage(bool freeMem) {
    QueuePage_140d296b0* next = headPage->next;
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

// src: reasoned name (destroy refcounted smart-pointer paged queue entries and release all pages)
void DestroyPagedQueue_140d296b0(PagedQueue_140d296b0* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_140d296b0();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage_140d296b0* next = q->freePages->next;
        FUN_141b137e0(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace f4m_140d296b0

// @f4 0x140d297c0
namespace f4m_140d297c0 {
struct RefObj_140d297c0 {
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
struct QueueElem_140d297c0 {
    RefObj_140d297c0* ptr;
    ~QueueElem_140d297c0() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_140d297c0 {
    QueueElem_140d297c0 items[256];
    QueuePage_140d297c0* next;
};

struct PagedQueue_140d297c0 {
    QueuePage_140d297c0* headPage;
    QueuePage_140d297c0** tailNextPtr;
    QueuePage_140d297c0* tailPage;
    QueuePage_140d297c0* freePages;
    QueueElem_140d297c0* writePtr;
    QueueElem_140d297c0* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_140d297c0* queue, QueuePage_140d297c0* page);

inline void PagedQueue_140d297c0::ReleaseHeadPage(bool freeMem) {
    QueuePage_140d297c0* next = headPage->next;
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

// src: reasoned name (destroy refcounted smart-pointer paged queue entries and release all pages)
void DestroyPagedQueue_140d297c0(PagedQueue_140d297c0* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_140d297c0();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage_140d297c0* next = q->freePages->next;
        FUN_141b137e0(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace f4m_140d297c0

// @f4 0x140d298d0
namespace f4m_140d298d0 {
struct RefObj_140d298d0 {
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
struct QueueElem_140d298d0 {
    RefObj_140d298d0* ptr;
    ~QueueElem_140d298d0() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_140d298d0 {
    QueueElem_140d298d0 items[256];
    QueuePage_140d298d0* next;
};

struct PagedQueue_140d298d0 {
    QueuePage_140d298d0* headPage;
    QueuePage_140d298d0** tailNextPtr;
    QueuePage_140d298d0* tailPage;
    QueuePage_140d298d0* freePages;
    QueueElem_140d298d0* writePtr;
    QueueElem_140d298d0* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_140d298d0* queue, QueuePage_140d298d0* page);

inline void PagedQueue_140d298d0::ReleaseHeadPage(bool freeMem) {
    QueuePage_140d298d0* next = headPage->next;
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

// src: reasoned name (destroy refcounted smart-pointer paged queue entries and release all pages)
void DestroyPagedQueue_140d298d0(PagedQueue_140d298d0* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_140d298d0();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage_140d298d0* next = q->freePages->next;
        FUN_141b137e0(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace f4m_140d298d0

// @f4 0x140d29c10
namespace f4m_140d29c10 {
struct Ref {
    virtual void s0();
    virtual void s1();
};

extern unsigned char DAT_142d3b428[];
extern unsigned char DAT_142d3b6c8[];
extern unsigned char DAT_145a73d10[];
extern unsigned char DAT_145a73d38[];

__int64 FUN_140d297c0(__int64);
unsigned char FUN_140d321f0(__int64, __int64);
int FUN_141b66da0(__int64, __int64);

__int64 FUN_140d29c10(__int64 a0)
{
    __int64 zero;
    union {
        Ref* item;
        unsigned char pad_1[4];
    };
    long refs;
    Ref** p;
    int i;
    unsigned char popped;
    __int64 coll;
    __int64 vt;

    zero = 0;
    *(__int64*)a0 = (__int64)DAT_142d3b6c8;

    do {
        item = (Ref*)zero;
        popped = FUN_140d321f0(a0 + 0x80, (__int64)&item);
        if (item != 0) {
            refs = _InterlockedDecrement((long*)((char*)item + 8));
            if (refs == 0)
                item->s1();
        }
    } while (popped != 0);

    coll = *(__int64*)DAT_145a73d10;
    if (coll != 0)
        FUN_141b66da0(coll, a0);

    FUN_140d297c0(a0 + 0xe88);

    p = (Ref**)((char*)a0 + 0x280);
    i = 63;
    do {
        Ref* obj = *--p;
        if (obj != 0) {
            refs = _InterlockedDecrement((long*)((char*)obj + 8));
            if (refs == 0)
                obj->s1();
        }
    } while (--i >= 0);

    vt = (__int64)DAT_142d3b428;
    *(__int64*)DAT_145a73d38 = zero;
    *(__int64*)a0 = vt;
    return vt;
}
}   // namespace f4m_140d29c10

// @f4 0x140d29e70
namespace f4m_140d29e70 {
extern const unsigned char DAT_142d3b428[];
extern const unsigned char DAT_142d3b708[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern unsigned __int64 DAT_145a73d10;
extern unsigned __int64 DAT_145a73d40;

void FUN_141b0f450(void* cbuffer, unsigned* initFence);
void FUN_141b0f2e0(void* cbuffer, void* block, int flags);
void FUN_140d29450(void* arena);
void FUN_140d2a860(void* queue);
bool FUN_140d31b90(void* queue, void* out);
void FUN_141b66da0(void* collection, void* queue);
void FUN_1401bdc10(void* biped);

// BipedAnim instance drained from the queue; first field is the intrusive ref count.
struct RefCountedBiped
{
    volatile long m_refCount;
};

// BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>: the item the queue hands out.
struct BipedAnimPtr
{
    RefCountedBiped* m_pPointer;
};

// Item queue of the cleanup queue: lockless item queue plus its overflow arena.
struct QueueWithOverflow
{
    char m_ItemQueue[0xE08];   // 0x080 BSTLocklessQueue::ObjQueueBase
    char m_OverflowA[0xF8];    // 0xE88 BSTObjectArena

    ~QueueWithOverflow()
    {
        FUN_140d29450(m_OverflowA);
        FUN_140d2a860(m_ItemQueue);
    }
};

struct BipedAnimQueueBlock
{
    const void* m_vfptr;       // 0x000 IGCQueue vtable slot
    char m_pad08[0x78];        // 0x008
    QueueWithOverflow m_ItemQueue; // 0x080 (3968 bytes total)
};

// src: PC_PDB_2019 0x140d29e70 CleanupQueue<BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::~CleanupQueue
void FUN_140d29e70(BipedAnimQueueBlock* a_queue)
{
    a_queue->m_vfptr = DAT_142d3b708;

    BipedAnimPtr item;
    bool popped;
    do
    {
        item.m_pPointer = nullptr;
        popped = FUN_140d31b90(&a_queue->m_ItemQueue, &item);
        if (item.m_pPointer != nullptr && _InterlockedDecrement(&item.m_pPointer->m_refCount) == 0)
        {
            RefCountedBiped* biped = item.m_pPointer;
            FUN_1401bdc10(biped);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, biped, 0);
        }
    } while (popped);

    void* collection = (void*)DAT_145a73d10;
    if (collection != nullptr)
        FUN_141b66da0(collection, a_queue);

    a_queue->m_ItemQueue.~QueueWithOverflow();

    DAT_145a73d40 = 0;
    a_queue->m_vfptr = DAT_142d3b428;
}
}   // namespace f4m_140d29e70

// @f4 0x140d29f50
namespace f4m_140d29f50 {
struct Ref {
    virtual void s0();
    virtual void s1();
};

extern unsigned char DAT_142d3b428[];
extern unsigned char DAT_142d3b7e8[];
extern unsigned char DAT_145a73d10[];
extern unsigned char DAT_145a73d58[];

__int64 FUN_140d295a0(__int64);
unsigned char FUN_140d31d40(__int64, __int64);
int FUN_141b66da0(__int64, __int64);

__int64 FUN_140d29f50(__int64 a0)
{
    __int64 zero;
    union {
        Ref* item;
        unsigned char pad_1[4];
    };
    long refs;
    Ref** p;
    int i;
    unsigned char popped;
    __int64 coll;
    __int64 vt;

    zero = 0;
    *(__int64*)a0 = (__int64)DAT_142d3b7e8;

    do {
        item = (Ref*)zero;
        popped = FUN_140d31d40(a0 + 0x80, (__int64)&item);
        if (item != 0) {
            refs = _InterlockedDecrement((long*)((char*)item + 8));
            if (refs == 0)
                item->s1();
        }
    } while (popped != 0);

    coll = *(__int64*)DAT_145a73d10;
    if (coll != 0)
        FUN_141b66da0(coll, a0);

    FUN_140d295a0(a0 + 0xe88);

    p = (Ref**)((char*)a0 + 0x280);
    i = 63;
    do {
        Ref* obj = *--p;
        if (obj != 0) {
            refs = _InterlockedDecrement((long*)((char*)obj + 8));
            if (refs == 0)
                obj->s1();
        }
    } while (--i >= 0);

    vt = (__int64)DAT_142d3b428;
    *(__int64*)DAT_145a73d58 = zero;
    *(__int64*)a0 = vt;
    return vt;
}
}   // namespace f4m_140d29f50
