// src/f4staging/f4blk_141c80000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x141c89100
namespace f4m_141c89100 {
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
Cursor* FUN_141c89100(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_141c89100

// @f4 0x141c89180
namespace f4m_141c89180 {
struct Slot_141c89180
{
    unsigned __int64 data;
};

struct ReleaseQueue {
    Slot_141c89180 Slots[1536];
    volatile unsigned int uiStep; // src: PDB 1.10.155
};

struct EntryDBBase {
    char pad[0x240600];
    ReleaseQueue ReleaseQueue;
};

extern "C" int FUN_141b6e370(void* apEntry); // src: PDB 1.10.155 (TryFailEntryAction)
extern "C" void FUN_140005140(void* apBucket, void* apEntry); // src: PDB 1.10.155 (EntryQueue::Push)

void FUN_141c89180(EntryDBBase* thisPtr, void* apEntry) // src: PC_PDB_2019 0x141c89180 (CancelEntry)
{
    if (FUN_141b6e370(apEntry) == 1)
    {
        ReleaseQueue* pQueue = &thisPtr->ReleaseQueue;
        unsigned __int64 uiIndex = pQueue->uiStep + 511;
        uiIndex &= 511;
        FUN_140005140(&pQueue->Slots[uiIndex * 3], apEntry);
    }
}
}   // namespace f4m_141c89180

// @f4 0x141c891e0
namespace f4m_141c891e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void FUN_141c8a7c0(void*);

void FUN_141c891e0(Object* apArg1)
{
    FUN_141c8a7c0(&apArg1->m100);
}
}   // namespace f4m_141c891e0

// @f4 0x141c891f0
namespace f4m_141c891f0 {
struct BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent;  // BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>

// BSTArray<BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141c891f0

// @f4 0x141c89300
namespace f4m_141c89300 {
struct QueuePage_141c89300 {
    uint64_t items[1024];
    QueuePage_141c89300* next;
};

struct PagedQueue_141c89300 {
    QueuePage_141c89300* headPage;
    QueuePage_141c89300** tailNextPtr;
    QueuePage_141c89300* tailPage;
    QueuePage_141c89300* freePages;
    uint64_t* writePtr;
    uint64_t* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_141c89300* queue, QueuePage_141c89300* page);

inline void PagedQueue_141c89300::ReleaseHeadPage(bool freeMem) {
    QueuePage_141c89300* next = headPage->next;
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
void ClearPagedQueue_141c89300(PagedQueue_141c89300* q, bool freeAll) {
    while (q->count != 0) {
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 1024) {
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
            QueuePage_141c89300* next = q->freePages->next;
            FUN_141b137e0(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_141c89300

// @f4 0x141c89430
namespace f4m_141c89430 {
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
void FUN_141c89430(ObjectArena* arena, bool release)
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
}   // namespace f4m_141c89430

// @f4 0x141c89580
namespace f4m_141c89580 {
// Large fixed-size storage cleared on construction: a 0x40000-byte block of bytes
// followed by four dword members spaced 0x80 bytes apart.
struct FUN_141c89580_Storage {
    unsigned char buffer[0x40000]; // 0x00000: bulk storage
    unsigned int unk40000;         // 0x40000: first dword of the first trailing block
    unsigned int unk40004[31];     // 0x40004: rest of the first trailing block
    unsigned int unk40080;         // 0x40080: first dword of the second trailing block
    unsigned int unk40084[31];     // 0x40084: rest of the second trailing block
    unsigned int unk40100;         // 0x40100: first dword of the third trailing block
    unsigned int unk40104[31];     // 0x40104: rest of the third trailing block
    unsigned int unk40180;         // 0x40180: first dword of the fourth trailing block
};

void FUN_141c89580(FUN_141c89580_Storage* self)
{
    memset(self, 0, 0x40000);
    self->unk40000 = 0;
    self->unk40100 = 0;
    self->unk40080 = 0;
    self->unk40180 = 0;
}
}   // namespace f4m_141c89580

// @f4 0x141c895c0
namespace f4m_141c895c0 {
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

void FUN_141c895c0(Cache* apThis)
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
}   // namespace f4m_141c895c0

// @f4 0x141c89680
namespace f4m_141c89680 {
extern "C" void FUN_141b137e0(void* q, void* page);

struct Page_141c89680 {
    uint64_t items[1024];
    Page_141c89680* next;
};

struct ChunkQueue_141c89680 {
    Page_141c89680* head;
    Page_141c89680** tailNext;
    Page_141c89680* tail;
    Page_141c89680* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_141c89680(ChunkQueue_141c89680* q, bool freePages)
{
    unsigned char take = freePages;
    q->curItem += 1;
    Page_141c89680* cur = q->head;
    uint64_t* pageEnd = cur->items + 1024;
    if (q->curItem < pageEnd) {
        q->count -= 1;
        return;
    }
    Page_141c89680* next = cur->next;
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
        Page_141c89680* oldHead = q->head;
        q->head = next;
        q->freeList = oldHead;
    }
    q->count -= 1;
}
}   // namespace f4m_141c89680

// @f4 0x141c89710
namespace f4m_141c89710 {
// One page of a paged arena: 0x400 bytes of 8-byte slots followed by the link
// that joins the pages of a single arena.
struct ArenaPage
{
    uint64_t slots[0x80];  // 0x000
    ArenaPage* next;       // 0x400
};

// Bump allocator over a chain of 0x400-byte pages. Allocation hands out one
// 8-byte slot at a time from m_allocCursor; releasing walks m_cursor forward
// and returns a page to the free list (or the owning heap) once it is passed.
class PagedArena
{
public:
    void FUN_141c89710(bool releasePage);

private:
    void* m_heap;             // 0x000
    ArenaPage* m_page;        // 0x008
    ArenaPage** m_pageSlot;   // 0x010
    ArenaPage* m_lastPage;    // 0x018
    ArenaPage* m_freePages;   // 0x020
    char* m_allocCursor;      // 0x028
    char* m_cursor;           // 0x030
    uint32_t m_live;          // 0x038
};

void FUN_141b138c0(PagedArena* arena, ArenaPage* page);

void PagedArena::FUN_141c89710(bool releasePage)
{
    m_cursor += 8;

    ArenaPage* page = m_page;
    if (m_cursor >= (char*)&page->next)
    {
        ArenaPage* next = page->next;
        if (page == m_lastPage)
        {
            m_pageSlot = &m_page;
            m_allocCursor = 0;
            m_cursor = 0;
            m_lastPage = 0;
        }
        else
        {
            m_cursor = (char*)next;
        }

        if (releasePage)
        {
            FUN_141b138c0(this, page);
        }
        else
        {
            page->next = m_freePages;
            m_freePages = m_page;
        }

        m_page = next;
    }

    --m_live;
}
}   // namespace f4m_141c89710

// @f4 0x141c897a0
namespace f4m_141c897a0 {
extern void FUN_141c84e90(void* self, void* a2, uint32_t* a3, bool flag);
extern void FUN_141b137e0(void* self, void* node);

void FUN_141c897a0(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    FUN_141c84e90(self, base + 0x8, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x10); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x320);
            FUN_141b137e0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x0) = 0;
}
}   // namespace f4m_141c897a0

// @f4 0x141c89820
namespace f4m_141c89820 {
struct HeapObject {
    uint8_t field_00[0x18];
    void* field_18;
    void* field_20;
    uint32_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(char* heap, int* state);
void* FUN_141b0efd0(char* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b6cfb0(HeapObject* object, void* argument);

// Allocates a heap object, initialises its base and clears its trailing fields.
HeapObject* FUN_141c89820(void* owner, void* argument)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    HeapObject* object = static_cast<HeapObject*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(HeapObject), 0, false));
    if (object) {
        FUN_141b6cfb0(object, argument);
        object->field_18 = 0;
        object->field_20 = 0;
        object->field_28 = 0;
        return object;
    }
    return 0;
}
}   // namespace f4m_141c89820

// @f4 0x141c898a0
namespace f4m_141c898a0 {
struct IndexBuilder;
struct IndexTrack;
struct IndexEntry;
struct IndexOutput;

extern bool FUN_141c8a040(IndexBuilder* builder, IndexTrack* track, const IndexEntry* entry,
                          IndexOutput* output, uint32_t channel, uint32_t index);
extern bool FUN_141c89cb0(IndexBuilder* builder, IndexTrack* track, const IndexEntry* entry,
                          IndexOutput* output, uint32_t channel, uint32_t index);

bool FUN_141c898a0(IndexBuilder* builder, IndexTrack* track, const IndexEntry* entry,
                   IndexOutput* output, uint32_t channel, uint32_t index) {
    bool handled = FUN_141c8a040(builder, track, entry, output, channel, index);
    if (!handled)
        handled = FUN_141c89cb0(builder, track, entry, output, channel, index);
    return handled;
}
}   // namespace f4m_141c898a0

// @f4 0x141c89930
namespace f4m_141c89930 {
void FUN_141c87e60(void* ctx, void* elem);

bool FUN_141c89930(const unsigned int* owner, unsigned char* table, void* ctx)
{
    bool found = false;
    unsigned char* slab;
    unsigned int idx;
    unsigned int count = owner[0x1c / 4];
    if (*(unsigned int*)(table + 0x3c) == count) {
        size_t last = count - 1;
        slab = *(unsigned char**)(table + last * 16);
        idx = *(unsigned int*)(table + 0x30 + last * 4);
        found = idx < (*(unsigned int*)(slab + 0xffc) & 0x7fffffffu);
    }
    if (found) {
        FUN_141c87e60(ctx, slab + (size_t)idx * 40);
        return true;
    }
    return false;
}
}   // namespace f4m_141c89930

// @f4 0x141c89990
namespace f4m_141c89990 {
// The static tri-shape DB.  src: PC_PDB_2019
class BSStaticTriShapeDB
{
public:
    class Index
    {
    public:
        // One B-tree entry (40 bytes).  src: PC_PDB_2019
        struct Entry
        {
            const Entry& operator=(const Entry& aRhs);   // 0x141c87e60
            char m_pad000[0x28];
        };

        // A traversal cursor position.  src: PC_PDB_2019 (BPTree<...,3>::Cursor)
        class Cursor
        {
        public:
            struct StackEntry
            {
                void* m_pPage;    // 0x00
                void* m_pad008;   // 0x08
            };

            StackEntry m_akStack[3];   // 0x00
            uint32_t m_aiOffsets[3];   // 0x30
            uint32_t m_iLevel;         // 0x3c
        };

        // A cursor with room for the entry it points at.  src: PC_PDB_2019
        class CursorWithEntry : public Cursor
        {
        public:
            Entry E;   // 0x40
        };

        struct Tree
        {
            char m_pad000[0x1c];
            uint32_t m_uLevel;   // 0x1c
        };

        struct Lock
        {
            char m_pad000[8];
        };

        Tree Tr;      // 0x00
        Lock Lock;    // 0x20

        bool CursorGetAt(CursorWithEntry& arCursor) const;
    };
};

// src: PC_PDB_2019 0x141c89990
bool BSStaticTriShapeDB::Index::CursorGetAt(CursorWithEntry& arCursor) const
{
    if (arCursor.m_iLevel == Tr.m_uLevel)
    {
        uint32_t i = Tr.m_uLevel - 1;
        void* pPage = arCursor.m_akStack[i].m_pPage;
        uint32_t uiOffset = arCursor.m_aiOffsets[i];
        uint32_t uiCount = *(uint32_t*)((char*)pPage + 0xffc) & 0x7fffffffu;

        bool bInRange = uiOffset < uiCount;
        if (!bInRange)
            return false;

        uint32_t uiIndex = bInRange ? uiOffset : 0;
        arCursor.E = ((Entry*)pPage)[uiIndex];
        return true;
    }
    return false;
}
}   // namespace f4m_141c89990

// @f4 0x141c899f0
namespace f4m_141c899f0 {
namespace BSResource {
struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID : public FileID {
    uint32_t uiDir;
};
}

namespace BSBTreeFile {
template <class Key, uint32_t PAGE_SIZE>
struct PageBasics {
    typedef Key KeyType;

    struct InteriorNode;

    // Any page of the tree; the top bit of the last word marks a leaf.
    struct Page {
        const InteriorNode* AsInterior() const {
            return (uiFlags & 0x80000000) ? nullptr : reinterpret_cast<const InteriorNode*>(this);
        }

        uint8_t Data[PAGE_SIZE - 4];
        uint32_t uiFlags;
    };

    // An interior page: the separating keys, then the indices of the child pages.
    struct InteriorNode {
        Key KeyA[204];
        uint64_t ChildA[205];
        uint32_t uiReserved;
        uint32_t uiFlags;
    };

    static uint32_t QPosForKey(const InteriorNode* apNode, const Key& arKey);
};

template <class Entry, class Key, uint32_t PAGE_SIZE>
struct PGFSEDL : public PageBasics<Key, PAGE_SIZE> {
    struct LeafNode {
        uint8_t Data[PAGE_SIZE];
    };

    static bool Search(const LeafNode* apNode, const Key& arKey, uint32_t& aruiPos);
};

template <class Pager, class Policy, uint32_t MAX_DEPTH>
class BPTree : public Policy {
public:
    typedef typename Policy::Page Page;
    typedef typename Policy::InteriorNode InteriorNode;
    typedef typename Policy::LeafNode LeafNode;
    typedef const Page* PagePtr;

    struct Cursor {
        struct PageEntry {
            PagePtr pPage;
            uint64_t uiPage;
        };

        PageEntry PageA[MAX_DEPTH];
        uint32_t uiPosA[MAX_DEPTH];
        uint32_t uiDepth;
    };

    typedef typename Policy::KeyType KeyType;

    bool CursorGoto(Cursor& arCursor, const KeyType& arKey) const;

    Pager* pFPol;
    PagePtr pRoot;
    uint64_t uiRootPageIndex;
    uint32_t uiActive;
    uint32_t uiDepth;
};
}

class BSStaticTriShapeDB {
public:
    struct Index {
        struct Entry {
            BSResource::ID Key;
        };
        class Pager;
    };
};

typedef BSBTreeFile::BPTree<BSStaticTriShapeDB::Index::Pager,
                            BSBTreeFile::PGFSEDL<BSStaticTriShapeDB::Index::Entry, BSResource::ID, 4096>, 3>
    IndexTree;

// src: PC_PDB_2019 0x141c899f0
// Walks the cursor down from the root to the leaf that holds the key; true when the leaf has it.
template <class Pager, class Policy, uint32_t MAX_DEPTH>
bool BSBTreeFile::BPTree<Pager, Policy, MAX_DEPTH>::CursorGoto(Cursor& arCursor, const KeyType& arKey) const {
    bool bFound = false;
    uint32_t uiLevel = 0;
    if (arCursor.PageA[0].pPage != pRoot) {
        arCursor.PageA[0].pPage = pRoot;
        arCursor.PageA[0].uiPage = uiRootPageIndex;
    }
    do {
        const InteriorNode* pInterior = arCursor.PageA[uiLevel].pPage->AsInterior();
        if (pInterior) {
            uint32_t uiPos = Policy::QPosForKey(pInterior, arKey);
            arCursor.uiPosA[uiLevel] = uiPos;
            ++uiLevel;
            if (arCursor.PageA[uiLevel].uiPage != pInterior->ChildA[uiPos]) {
                arCursor.PageA[uiLevel].pPage = reinterpret_cast<PagePtr>(pInterior->ChildA[uiPos]);
                arCursor.PageA[uiLevel].uiPage = pInterior->ChildA[uiPos];
            }
        } else {
            bFound = Policy::Search(reinterpret_cast<const LeafNode*>(arCursor.PageA[uiLevel].pPage), arKey,
                                    arCursor.uiPosA[uiLevel]);
            ++uiLevel;
        }
    } while (uiLevel < uiDepth);
    arCursor.uiDepth = uiLevel;
    return bFound;
}

template bool IndexTree::CursorGoto(Cursor& arCursor, const BSResource::ID& arKey) const;
}   // namespace f4m_141c899f0

// @f4 0x141c89ae0
namespace f4m_141c89ae0 {
extern "C" bool FUN_141c899f0(void* self);
extern "C" void FUN_141c89b30(void* self, void* a, void* b, void* c, uint8_t flag);

extern "C" void FUN_141c89ae0(void* self, void* a, void* b)
{
    uint8_t flag = static_cast<uint8_t>(FUN_141c899f0(self));
    FUN_141c89b30(self, a, b, reinterpret_cast<uint8_t*>(a) + 0x40, flag);
}
}   // namespace f4m_141c89ae0

// @f4 0x141c89b30
namespace f4m_141c89b30 {
template<int Value> struct BSIntToType {};

namespace BSResource
{
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };
    struct ID : FileID
    {
        unsigned int uiDir;
    };
}

namespace BSBTreeFile
{
    class MemoryPager
    {
    public:
        bool AllocatePage(void*& page, unsigned __int64& pageIndex);
    };

    template<class Entry, class Key, int PageSize>
    struct PGFSEDL
    {
        typedef Entry EntryType;
        struct LeafNode;
        static bool TryReplaceAt(LeafNode*, const Entry&, unsigned int, Entry&);
        static bool TryInsertAt(LeafNode*, const Entry&, unsigned int);
        static void InsertSplit(LeafNode* __restrict, LeafNode* __restrict, const Entry&, unsigned int, Key&);
    };

    template<class Pager, class Policy, int MaxDepth>
    class BPTree : public Policy
    {
        typedef typename Policy::EntryType Entry;
        typedef typename Policy::LeafNode Leaf;
    public:
        class PagePtr
        {
        public:
            void* pV;
        };

        struct Cursor
        {
            struct PageEntry
            {
                PagePtr pPage;
                unsigned __int64 uiPageIndex;
            };
            PageEntry PageA[MaxDepth];
            unsigned int uiPosA[MaxDepth];
            unsigned int uiDepth;
        };
        bool CursorInsertAt(Cursor& arCursor, const Entry& arEntry, Entry& arPrevious, bool abKeyFound);
    private:
        bool CursorBalancedInsert(Cursor&, Leaf*, const Entry&, unsigned int, unsigned int, BSIntToType<1>);
        void NewRoot(const BSResource::ID&, unsigned __int64);

        Pager* pFPol;
        PagePtr pRoot;
        unsigned __int64 uiRootPageIndex;
        unsigned int uiActive;
        unsigned int uiDepth;
    };
}

namespace BSStaticTriShapeDB
{
    class Index
    {
    public:
        struct Entry;
        class Pager : public BSBTreeFile::MemoryPager {};
    };
}

typedef BSStaticTriShapeDB::Index::Entry TriShapeEntry;
typedef BSBTreeFile::PGFSEDL<TriShapeEntry, BSResource::ID, 4096> TriShapePolicy;
typedef BSBTreeFile::BPTree<BSStaticTriShapeDB::Index::Pager, TriShapePolicy, 3> TriShapeTree;

// src: PC_PDB_2019 0x141c89b30
template<> bool TriShapeTree::CursorInsertAt(Cursor& arCursor, const TriShapeEntry& arEntry,
                                             TriShapeEntry& arPrevious, bool abKeyFound)
{
    bool inserted = false;
    if (arCursor.uiDepth == uiDepth)
    {
        unsigned int level = arCursor.uiDepth - 1;
        unsigned int pos = arCursor.uiPosA[level];
        PagePtr page = arCursor.PageA[level].pPage;
        if (!abKeyFound || (inserted = TryReplaceAt(static_cast<Leaf*>(page.pV), arEntry, pos, arPrevious)) != true)
        {
            if (!(inserted = TryInsertAt(static_cast<Leaf*>(page.pV), arEntry, pos)))
            {
                if (level)
                    inserted = CursorBalancedInsert(arCursor, static_cast<Leaf*>(page.pV), arEntry, pos, level - 1, BSIntToType<1>());
                else
                {
                    BSResource::ID keysplit;
                    keysplit.uiFile = 0;
                    keysplit.uiExt = 0;
                    keysplit.uiDir = 0;
                    unsigned __int64 uinewPage = 0;
                    PagePtr newPage = {};
                    if (pFPol->AllocatePage(newPage.pV, uinewPage))
                    {
                        InsertSplit(static_cast<Leaf*>(newPage.pV), static_cast<Leaf*>(page.pV), arEntry, pos, keysplit);
                        NewRoot(keysplit, uinewPage);
                        inserted = true;
                    }
                }
            }
            if (inserted)
                ++uiActive;
        }
    }
    return inserted;
}
}   // namespace f4m_141c89b30

// @f4 0x141c89c90
namespace f4m_141c89c90 {
struct Arg1;

struct Member40_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x40];
	Member40_Arg1 k40;
};

void FUN_141c89b30(unsigned __int64, Arg1*, unsigned __int64, void*, unsigned char);

void FUN_141c89c90(unsigned __int64 auiArg0, Arg1* apArg1, unsigned __int64 auiArg2, unsigned char auiArg3)
{
	FUN_141c89b30(auiArg0, apArg1, auiArg2, &apArg1->k40, (unsigned char)((unsigned char)auiArg3));
}
}   // namespace f4m_141c89c90

// @f4 0x141c89cb0
namespace f4m_141c89cb0 {
// src: PDB 1.10.155
namespace BSResource {
struct FileID {
    unsigned int uiFile;
    unsigned int uiExt;

    FileID(unsigned int auiFile, unsigned int auiExt) : uiFile(auiFile), uiExt(auiExt) {}
    FileID(const FileID& arFile) : uiFile(arFile.uiFile), uiExt(arFile.uiExt) {}
};

struct ID : FileID {
    unsigned int uiDir;

    ID() : FileID(0, 0), uiDir(0) {}
    ID(const ID& arID) : FileID(arID), uiDir(arID.uiDir) {}
};
}

// src: PC_PDB_2019 0x141b59dd0
namespace BSBTreeFile {
class MemoryPager {
public:
    bool AllocatePage(void*& arpPage, unsigned __int64& aruiPageIndex);
};
}

// src: PC_PDB_2019 0x141c89cb0
namespace BSStaticTriShapeDB {
namespace Index {
struct Entry;
class Pager : public BSBTreeFile::MemoryPager {};
}
}

namespace BSBTreeFile {
// src: PC_PDB_2019 0x141b78ff0
template <class Key, unsigned int PageSize>
struct PageBasics {
    typedef unsigned __int64 PageIndex;
    enum { KeyCapacity = (PageSize - sizeof(PageIndex) - 2 * sizeof(unsigned int)) /
                         (sizeof(Key) + sizeof(PageIndex)) };

    struct InteriorNode {
        Key KeyA[KeyCapacity];
        PageIndex uiPageIndexA[KeyCapacity + 1];
        unsigned int uiPageMetadata; // src: reasoned name for the page header word
        unsigned int uiCount; // src: reasoned name for the occupied key count
    };

    static void InsertSplit(InteriorNode* __restrict apNewPage, InteriorNode* __restrict apPage,
        Key& arSplitKey, PageIndex auiNewPage, unsigned int auiPos);
    static bool TryOverflowRight(InteriorNode* __restrict apRight, InteriorNode* __restrict apPage,
        const Key& arKey, PageIndex auiNewPage, unsigned int auiPos,
        InteriorNode* __restrict apParent, unsigned int auiParentPos);
    static bool TryOverflowLeft(InteriorNode* __restrict apLeft, InteriorNode* __restrict apPage,
        const Key& arKey, PageIndex auiNewPage, unsigned int auiPos,
        InteriorNode* __restrict apParent, unsigned int auiParentPos);

    // src: PC_PDB_2019 0x141b7ba90
    static void ShiftRight(InteriorNode* apPage, unsigned int auiPos, unsigned int auiEnd)
    {
        unsigned int moved = auiEnd - auiPos;
        if (moved) {
            unsigned int keyBytes = moved * sizeof(Key);
            unsigned int childBytes = moved * sizeof(PageIndex);
            memmove_s(apPage->KeyA + auiPos + 1, keyBytes, apPage->KeyA + auiPos, keyBytes);
            memmove_s(apPage->uiPageIndexA + auiPos + 2, childBytes,
                apPage->uiPageIndexA + auiPos + 1, childBytes);
        }
    }

    // src: PC_PDB_2019 0x141cee880 (another specialization)
    static bool TryInsertAt(InteriorNode* apPage, const Key& arKey, PageIndex auiNewPage, unsigned int auiPos)
    {
        unsigned int count = apPage->uiCount;
        bool fits = count < KeyCapacity;
        if (fits) {
            ShiftRight(apPage, auiPos, count);
            struct KeySlot { Key* p; };
            KeySlot destination = { apPage->KeyA + auiPos };
            if (destination.p)
                new (destination.p) Key(arKey);
            apPage->uiPageIndexA[auiPos + 1] = auiNewPage;
            apPage->uiCount = count + 1;
        }
        return fits;
    }
};

// src: PC_PDB_2019 0x141c8ac90
template <class Entry, class Key, unsigned int PageSize>
struct PGFSEDL : PageBasics<Key, PageSize> {
    typedef Key KeyType;
    typedef Entry EntryType;
    struct LeafNode;

    static void InsertSplit(LeafNode* __restrict apNewPage, LeafNode* __restrict apPage,
        const Entry& arEntry, unsigned int auiPos, Key& arSplitKey);
};

// src: PC_PDB_2019 0x141c89cb0
template <class Pager, class Impl, unsigned int MaxDepth>
class BPTree : public Impl {
    typedef typename Impl::EntryType Entry;
    typedef typename Impl::KeyType Key;
    typedef typename Impl::LeafNode LeafNode;
    typedef typename Impl::InteriorNode InteriorNode;
    typedef typename Impl::PageIndex PageIndex;

    union PagePtr {
        void* pV;
        InteriorNode* pIN;
        LeafNode* pLN;
    };

public:
    struct Cursor {
        struct PageEntry {
            PagePtr pPage;
            PageIndex uiPageIndex;
        };
        PageEntry PageA[MaxDepth];
        unsigned int uiPosA[MaxDepth];
        unsigned int uiDepth;
    };

private:
    bool CursorInsertSplitNonRoot(Cursor& arCursor, LeafNode* apLeaf, const Entry& arEntry,
        unsigned int auiLeafPos, unsigned int auiParentIndex);

    Pager* pFPol;
    PagePtr pRoot;
    PageIndex uiRootPageIndex;
    unsigned int uiActive;
    unsigned int uiDepth;
};
}

typedef BSBTreeFile::PGFSEDL<BSStaticTriShapeDB::Index::Entry, BSResource::ID, 4096> StaticTriPages;
typedef BSBTreeFile::BPTree<BSStaticTriShapeDB::Index::Pager, StaticTriPages, 3> StaticTriTree;

// src: PC_PDB_2019 0x141c89cb0
template <>
bool StaticTriTree::CursorInsertSplitNonRoot(Cursor& arCursor, LeafNode* apLeaf,
    const Entry& arEntry, unsigned int auiLeafPos, unsigned int auiParentIndex)
{
    PageIndex uinewPage = 0;
    void* newLeaf = nullptr;
    if (pFPol->AllocatePage(newLeaf, uinewPage)) {
        Key keysplit;
        unsigned int pending = 1;
        unsigned int remainingLevels = auiParentIndex + 1;
        PageIndex child = uinewPage;
        StaticTriPages::InsertSplit(static_cast<LeafNode*>(newLeaf), apLeaf, arEntry, auiLeafPos, keysplit);
        do {
            InteriorNode* page = arCursor.PageA[auiParentIndex].pPage.pIN;
            unsigned int index = arCursor.uiPosA[auiParentIndex];
            if (TryInsertAt(page, keysplit, child, index)) {
                pending = false;
            } else {
                if (auiParentIndex) {
                    unsigned int parentLevel = auiParentIndex - 1;
                    InteriorNode* parent = arCursor.PageA[parentLevel].pPage.pIN;
                    unsigned int branch = arCursor.uiPosA[parentLevel];
                    if (branch + 1 <= parent->uiCount &&
                        TryOverflowRight(reinterpret_cast<InteriorNode*>(parent->uiPageIndexA[branch + 1]),
                            page, keysplit, child, index, parent, branch)) {
                        pending = false;
                    }
                    if (pending && branch &&
                        TryOverflowLeft(reinterpret_cast<InteriorNode*>(parent->uiPageIndexA[branch - 1]),
                            page, keysplit, child, index, parent, branch)) {
                        pending = false;
                    }
                }
                if (pending) {
                    void* right = nullptr;
                    if (pFPol->AllocatePage(right, uinewPage)) {
                        BSBTreeFile::PageBasics<Key, 4096>::InsertSplit(
                            static_cast<InteriorNode*>(right), page, keysplit, child, index);
                        child = uinewPage;
                        remainingLevels = auiParentIndex--;
                    }
                }
            }
            if (!remainingLevels) {
                if (pending) {
                    PageIndex left = 0;
                    void* copy = nullptr;
                    if (pFPol->AllocatePage(copy, left)) {
                        memcpy_s(copy, sizeof(InteriorNode), pRoot.pIN, sizeof(InteriorNode));
                        struct ChildHandle { PageIndex v; };
                        PagePtr root = pRoot;
                        ChildHandle leftChild = { left };
                        new (root.pIN->KeyA) Key(keysplit);
                        root.pIN->uiPageIndexA[0] = leftChild.v;
                        root.pIN->uiPageIndexA[1] = child;
                        root.pIN->uiCount = 1;
                        ++uiDepth;
                    }
                }
                return true;
            }
        } while (pending);
        return true;
    }
    return false;
}
}   // namespace f4m_141c89cb0
