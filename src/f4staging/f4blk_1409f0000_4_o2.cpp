// src/f4staging/f4blk_1409f0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x1409f4020
namespace f4m_1409f4020 {
// src: reasoned name. A block of a chunked queue: 0x200 bytes of items, then the link to the next block.
struct QueueBlock200 {
    char items[0x200];    // 000
    QueueBlock200* next;  // 200
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition200 {
    QueuePosition200(char* item, QueueBlock200* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock200* block;  // 08
};

// src: reasoned name. A chunked queue of 0x200-byte blocks.
struct ChunkedQueue200 {
    void* unk00;           // 00
    QueueBlock200* first;  // 08
    void* unk10;           // 10
    QueueBlock200* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueue200Reader_1409f4020 : public ChunkedQueue200 {
public:
    QueuePosition200 FUN_1409f4020();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition200 ChunkedQueue200Reader_1409f4020::FUN_1409f4020()
{
    return writePosition == readPosition ? QueuePosition200(ReadStart(), 0)
                                         : QueuePosition200(first ? writePosition : 0, first);
}
}   // namespace f4m_1409f4020

// @f4 0x1409f4090
namespace f4m_1409f4090 {
// src: reasoned name. A block of a chunked queue: 0x100 bytes of items, then the link to the next block.
struct QueueBlock100 {
    char items[0x100];    // 000
    QueueBlock100* next;  // 100
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition {
    QueuePosition(char* item, QueueBlock100* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock100* block;  // 08
};

// src: reasoned name. A chunked queue of 0x100-byte blocks.
struct ChunkedQueue100 {
    void* unk00;           // 00
    QueueBlock100* first;  // 08
    void* unk10;           // 10
    QueueBlock100* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueueReader_1409f4090 : public ChunkedQueue100 {
public:
    QueuePosition FUN_1409f4090();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition ChunkedQueueReader_1409f4090::FUN_1409f4090()
{
    return writePosition == readPosition ? QueuePosition(ReadStart(), 0)
                                         : QueuePosition(first ? writePosition : 0, first);
}
}   // namespace f4m_1409f4090

// @f4 0x1409f4100
namespace f4m_1409f4100 {
// src: reasoned name. A block of a chunked queue: 0x100 bytes of items, then the link to the next block.
struct QueueBlock100 {
    char items[0x100];    // 000
    QueueBlock100* next;  // 100
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition {
    QueuePosition(char* item, QueueBlock100* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock100* block;  // 08
};

// src: reasoned name. A chunked queue of 0x100-byte blocks.
struct ChunkedQueue100 {
    void* unk00;           // 00
    QueueBlock100* first;  // 08
    void* unk10;           // 10
    QueueBlock100* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueueReader_1409f4100 : public ChunkedQueue100 {
public:
    QueuePosition FUN_1409f4100();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition ChunkedQueueReader_1409f4100::FUN_1409f4100()
{
    return writePosition == readPosition ? QueuePosition(ReadStart(), 0)
                                         : QueuePosition(first ? writePosition : 0, first);
}
}   // namespace f4m_1409f4100

// @f4 0x1409f4230
namespace f4m_1409f4230 {
struct BuildABot_ModTreeNode;  // BuildABot::ModTreeNode

// BSTArray<BuildABot::ModTreeNode*, BSTArrayHeapAllocator>
struct BuildABot_ModTreeNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BuildABot_ModTreeNodePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1409f4230

// @f4 0x1409f4260
namespace f4m_1409f4260 {
struct BGSMod_Attachment_Mod;  // BGSMod::Attachment::Mod

// BSTArray<BGSMod::Attachment::Mod*, BSTArrayHeapAllocator>
struct BGSMod_Attachment_ModPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSMod_Attachment_ModPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1409f4260

// @f4 0x1409f4290
namespace f4m_1409f4290 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1409f4290(bool enable);
};

void NiCamera::FUN_1409f4290(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1409f4290

// @f4 0x1409f42c0
namespace f4m_1409f42c0 {
struct BSTTupleBGSMod_Attachment_ModUchar;  // BSTTuple<BGSMod::Attachment::Mod*,uchar>

// BSTArray<BSTTuple<BGSMod::Attachment::Mod*,uchar>, BSTArrayHeapAllocator>
struct BSTTupleBGSMod_Attachment_ModUcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBGSMod_Attachment_ModUcharArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1409f42c0

// @f4 0x1409f42f0
namespace f4m_1409f42f0 {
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
void FUN_1409f42f0(BlockList* list, bool release)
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
}   // namespace f4m_1409f42f0

// @f4 0x1409f4440
namespace f4m_1409f4440 {
typedef uint64_t ArenaSlot[2];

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
void FUN_1409f4440(ObjectArena* arena, bool release)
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
}   // namespace f4m_1409f4440

// @f4 0x1409f4590
namespace f4m_1409f4590 {
extern "C" void FUN_141b138c0(void* q, void* page);

struct RefObj_1409f4590 {
    virtual void Unused() = 0;
    virtual void ReleaseThis() = 0;
    volatile long refCount;

    uint32_t DecRef() {
        uint32_t r = (uint32_t)_InterlockedDecrement(&refCount);
        if (r == 0) {
            ReleaseThis();
        }
        return r;
    }
};

struct Item_1409f4590 {
    RefObj_1409f4590* ptr;

    ~Item_1409f4590() {
        RefObj_1409f4590* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page_1409f4590 {
    Item_1409f4590 items[32];
    Page_1409f4590* next;
};

struct ChunkQueue_1409f4590 {
    uint64_t unk00;
    Page_1409f4590* head;
    Page_1409f4590** tailNext;
    Page_1409f4590* tail;
    Page_1409f4590* freeList;
    Item_1409f4590* headPtr;
    Item_1409f4590* curItem;
    uint32_t count;

    void PopFrontPage(Page_1409f4590* cur, Page_1409f4590* next, bool freePages) {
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

// Releases queued reference-counted entries and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue_1409f4590::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_1409f4590();
        Page_1409f4590* cur = head;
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
            Page_1409f4590* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_1409f4590

// @f4 0x1409f46f0
namespace f4m_1409f46f0 {
extern "C" void FUN_141b138c0(void* q, void* page);

struct RefObj_1409f46f0 {
    virtual void Unused() {}
    virtual void ReleaseThis() = 0;
    long refCount;

    uint32_t DecRef() {
        uint32_t r = _InterlockedDecrement(&refCount);
        if (r == 0) {
            ReleaseThis();
        }
        return r;
    }
};

struct Item_1409f46f0 {
    RefObj_1409f46f0* ptr;

    ~Item_1409f46f0() {
        RefObj_1409f46f0* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page_1409f46f0 {
    Item_1409f46f0 items[32];
    Page_1409f46f0* next;
};

struct ChunkQueue_1409f46f0 {
    uint64_t unk00;
    Page_1409f46f0* head;
    Page_1409f46f0** tailNext;
    Page_1409f46f0* tail;
    Page_1409f46f0* freeList;
    Item_1409f46f0* headPtr;
    Item_1409f46f0* curItem;
    uint32_t count;

    void PopFrontPage(Page_1409f46f0* cur, Page_1409f46f0* next, bool freePages) {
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

// Releases remaining smart-pointer items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue_1409f46f0::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_1409f46f0();
        Page_1409f46f0* cur = head;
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
            Page_1409f46f0* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_1409f46f0

// @f4 0x1409f4890
namespace f4m_1409f4890 {
// FUN_1409f4890: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void FUN_1409f4890(bool releaseBlock);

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

void SlotPool::FUN_1409f4890(bool releaseBlock)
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
}   // namespace f4m_1409f4890

// @f4 0x1409f4920
namespace f4m_1409f4920 {
// The page allocator of an object arena: pages from the scrap heap.  src: modding community (Buffout 4 PDB)
class BSTObjectArenaScrapAlloc {
public:
    // BSTObjectArenaScrapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b138c0(void* block);

    void* heap;  // src: reasoned (8 bytes before the arena's fields)
};

// A stand-in for BSTTuple<BGSMod::Attachment::Mod*,uchar> (16 bytes, read from the page size).  src: reasoned
struct BSTTupleBGSMod_Attachment_ModUcharItem {
    uint8_t bytes[0x10];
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
void BSTObjectArena<BSTTupleBGSMod_Attachment_ModUcharItem, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool freePage)
{
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<BSTTupleBGSMod_Attachment_ModUcharItem*>(link)) {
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
}   // namespace f4m_1409f4920

// @f4 0x1409f49b0
namespace f4m_1409f49b0 {
// NiRefObject (reasoned name: the engine base of reference-counted objects): the count at +8, deleted through its second virtual when the count reaches zero.
struct NiRefObject
{
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;
};

struct SmartPointerQueue_1409f49b0;
void FUN_1409f6610(SmartPointerQueue_1409f49b0* a_queue, bool a_flag);

// A queue of smart pointers kept in blocks of 32 entries; the read cursor at +0x30, the count at +0x38.
struct SmartPointerQueue_1409f49b0
{
	void* m_unk00;
	NiRefObject** m_block;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	NiRefObject** m_cursor;
	int m_count;

	void FUN_1409f49b0(bool a_flag);
};

// Pops the front entry: releases the object it holds, advances the cursor (moving to the next block when this one is
// used up) and lowers the count.
void SmartPointerQueue_1409f49b0::FUN_1409f49b0(bool a_flag)
{
	NiRefObject* object = *m_cursor;
	if (object)
		object->DecRefCount();

	++m_cursor;
	if (m_cursor >= m_block + 32)
		FUN_1409f6610(this, a_flag);
	--m_count;
}
}   // namespace f4m_1409f49b0

// @f4 0x1409f4a10
namespace f4m_1409f4a10 {
// NiRefObject (reasoned name: the engine base of reference-counted objects): the count at +8, deleted through its second virtual when the count reaches zero.
struct NiRefObject
{
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;
};

struct SmartPointerQueue_1409f4a10;
void FUN_1409f6690(SmartPointerQueue_1409f4a10* a_queue, bool a_flag);

// A queue of smart pointers kept in blocks of 32 entries; the read cursor at +0x30, the count at +0x38.
struct SmartPointerQueue_1409f4a10
{
	void* m_unk00;
	NiRefObject** m_block;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	NiRefObject** m_cursor;
	int m_count;

	void FUN_1409f4a10(bool a_flag);
};

// Pops the front entry: releases the object it holds, advances the cursor (moving to the next block when this one is
// used up) and lowers the count.
void SmartPointerQueue_1409f4a10::FUN_1409f4a10(bool a_flag)
{
	NiRefObject* object = *m_cursor;
	if (object)
		object->DecRefCount();

	++m_cursor;
	if (m_cursor >= m_block + 32)
		FUN_1409f6690(this, a_flag);
	--m_count;
}
}   // namespace f4m_1409f4a10

// @f4 0x1409f4b20
namespace f4m_1409f4b20 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1409f4b20(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1409f4b20

// @f4 0x1409f4b60
namespace f4m_1409f4b60 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1409f4b60(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1409f4b60

// @f4 0x1409f4ba0
namespace f4m_1409f4ba0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1409f4ba0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1409f4ba0

// @f4 0x1409f4be0
namespace f4m_1409f4be0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1409f4be0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1409f4be0

// @f4 0x1409f4ca0
namespace f4m_1409f4ca0 {
// Does nothing (an empty override or callback).
void FUN_1409f4ca0()
{
}
}   // namespace f4m_1409f4ca0

// @f4 0x1409f4cb0
namespace f4m_1409f4cb0 {
struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

struct PagedBuffer
{
    uint8_t unknown000[0x18];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;

    Position FUN_1409f4cb0() const;
};

Position PagedBuffer::FUN_1409f4cb0() const
{
    unsigned char* where = start;
    if (page && where >= page->data + 0x100 && page->next)
        where = page->next->data;
    return Position(where, 0);
}
}   // namespace f4m_1409f4cb0

// @f4 0x1409f4cf0
namespace f4m_1409f4cf0 {
// src: REASONED builds the current iterator state, following the next chunk when needed.
uintptr_t* GetCurrentChunkIteratorAtBoundary200_1409f4cf0(const uintptr_t* fields, uintptr_t* result) {
    const uintptr_t chunk = fields[3];
    uintptr_t current = fields[5];
    if (chunk && current >= chunk + 0x200) {
        const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x200);
        current = next ? next : current;
    }
    result[0] = current;
    result[1] = 0;
    return result;
}
}   // namespace f4m_1409f4cf0

// @f4 0x1409f4d30
namespace f4m_1409f4d30 {
struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

struct PagedBuffer
{
    uint8_t unknown000[0x18];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;

    Position FUN_1409f4d30() const;
};

Position PagedBuffer::FUN_1409f4d30() const
{
    unsigned char* where = start;
    if (page && where >= page->data + 0x100 && page->next)
        where = page->next->data;
    return Position(where, 0);
}
}   // namespace f4m_1409f4d30

// @f4 0x1409f4d70
namespace f4m_1409f4d70 {
struct Page_1409f4d70
{
    uint8_t unk000[0x100];
    void**  overflow; // 0x100
};

struct Position_1409f4d70
{
    Position_1409f4d70(void** item, void* owner) : item(item), owner(owner) {}

    void** item;  // 0x00
    void*  owner; // 0x08
};

struct Container_1409f4d70
{
    Position_1409f4d70 FUN_1409f4d70();

    uint8_t         unk00[0x18];
    Page_1409f4d70* page;  // 0x18
    uint64_t        unk20;
    void**          first; // 0x28
};

// Returns the position of the start of the storage in use, with no owner.
Position_1409f4d70 Container_1409f4d70::FUN_1409f4d70()
{
    void** item = first;
    if (page && item >= reinterpret_cast<void**>(&page->overflow) && page->overflow)
    {
        item = page->overflow;
    }
    return Position_1409f4d70(item, NULL);
}
}   // namespace f4m_1409f4d70

// @f4 0x1409f4db0
namespace f4m_1409f4db0 {
// src: modding community (BSTScatterTable entry, 0x10 bytes).
struct ScatterEntry10 {
    char bytes[0x10];
};

// src: reasoned name. A BSTScatterTable iterator: the current entry and the end of the entries.
struct ScatterIterator10 {
    ScatterIterator10(ScatterEntry10* entry, ScatterEntry10* end) : entry(entry), end(end) {}

    ScatterEntry10* entry;  // 00
    ScatterEntry10* end;    // 08
};

// src: modding community (BSTScatterTable with 0x10-byte entries).
struct ScatterTable10 {
    uint32_t unk00;            // 00
    uint32_t capacity;         // 04
    char unk08[0x18];          // 08
    ScatterEntry10* entries;   // 20
};

class ScatterTable10Ends_1409f4db0 : public ScatterTable10 {
public:
    ScatterIterator10 FUN_1409f4db0();
};

// src: reasoned name (BSTScatterTable::end, one instance of the template; the class exists only to make it a
// member). The past-the-end iterator, or a null one when no entries are allocated.
ScatterIterator10 ScatterTable10Ends_1409f4db0::FUN_1409f4db0()
{
    if (entries) {
        ScatterEntry10* end = entries + capacity;
        return ScatterIterator10(end, end);
    }
    return ScatterIterator10(0, 0);
}
}   // namespace f4m_1409f4db0

// @f4 0x1409f4de0
namespace f4m_1409f4de0 {
// src: modding community (BSTScatterTable entry, 0x10 bytes).
struct ScatterEntry10 {
    char bytes[0x10];
};

// src: reasoned name. A BSTScatterTable iterator: the current entry and the end of the entries.
struct ScatterIterator10 {
    ScatterIterator10(ScatterEntry10* entry, ScatterEntry10* end) : entry(entry), end(end) {}

    ScatterEntry10* entry;  // 00
    ScatterEntry10* end;    // 08
};

// src: modding community (BSTScatterTable with 0x10-byte entries).
struct ScatterTable10 {
    uint32_t unk00;            // 00
    uint32_t capacity;         // 04
    char unk08[0x18];          // 08
    ScatterEntry10* entries;   // 20
};

class ScatterTable10Ends_1409f4de0 : public ScatterTable10 {
public:
    ScatterIterator10 FUN_1409f4de0();
};

// src: reasoned name (BSTScatterTable::end, one instance of the template; the class exists only to make it a
// member). The past-the-end iterator, or a null one when no entries are allocated.
ScatterIterator10 ScatterTable10Ends_1409f4de0::FUN_1409f4de0()
{
    if (entries) {
        ScatterEntry10* end = entries + capacity;
        return ScatterIterator10(end, end);
    }
    return ScatterIterator10(0, 0);
}
}   // namespace f4m_1409f4de0

// @f4 0x1409f4e10
namespace f4m_1409f4e10 {
// src: modding community (BSTScatterTable entry, 0x10 bytes).
struct ScatterEntry10 {
    char bytes[0x10];
};

// src: reasoned name. A BSTScatterTable iterator: the current entry and the end of the entries.
struct ScatterIterator10 {
    ScatterIterator10(ScatterEntry10* entry, ScatterEntry10* end) : entry(entry), end(end) {}

    ScatterEntry10* entry;  // 00
    ScatterEntry10* end;    // 08
};

// src: modding community (BSTScatterTable with 0x10-byte entries).
struct ScatterTable10 {
    uint32_t unk00;            // 00
    uint32_t capacity;         // 04
    char unk08[0x18];          // 08
    ScatterEntry10* entries;   // 20
};

class ScatterTable10Ends_1409f4e10 : public ScatterTable10 {
public:
    ScatterIterator10 FUN_1409f4e10();
};

// src: reasoned name (BSTScatterTable::end, one instance of the template; the class exists only to make it a
// member). The past-the-end iterator, or a null one when no entries are allocated.
ScatterIterator10 ScatterTable10Ends_1409f4e10::FUN_1409f4e10()
{
    if (entries) {
        ScatterEntry10* end = entries + capacity;
        return ScatterIterator10(end, end);
    }
    return ScatterIterator10(0, 0);
}
}   // namespace f4m_1409f4e10

// @f4 0x1409f4e40
namespace f4m_1409f4e40 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1409f4ef0(void*);

void FUN_1409f4e40(Object* apArg1)
{
    FUN_1409f4ef0(&apArg1->m8);
}
}   // namespace f4m_1409f4e40

// @f4 0x1409f4e50
namespace f4m_1409f4e50 {
struct HashEntry1581f0 {
    uint32_t key;                  
    uint32_t unk04;                
    HashEntry1581f0* next;         
};

struct HashTable1581f0 {
    uint32_t unk00;                
    uint32_t bucketCount;          
    uint32_t unk08;                
    uint32_t unk0c;                
    HashEntry1581f0* end;          
};

HashEntry1581f0* FUN_1409f4e50(HashTable1581f0* table, HashEntry1581f0* buckets, uint32_t hash, uint32_t* key)
{
    HashEntry1581f0* found = 0;
    if (buckets != 0) {
        HashEntry1581f0* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            uint32_t wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    return found;
}
}   // namespace f4m_1409f4e50

// @f4 0x1409f4ea0
namespace f4m_1409f4ea0 {
namespace BGSMod { namespace Attachment { class Mod; } }

struct BSTSetKeyValuePolicy {};

template <class T>
struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value, class Policy>
struct BSTScatterTableEntry {
    Key key;
    BSTScatterTableEntry* next;
};

template <class T>
struct BSTScatterTableHeapAllocator {};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Entry Entry;

    Entry const* GetAt(Entry const* apTable, unsigned int aHashValue,
                       BGSMod::Attachment::Mod const* const& aKey) const;
};

template <class KeyT, class ValueT, class Policy, class HashPolicy, class Allocator, unsigned int Buckets>
struct BSTScatterTableTraits {
    typedef KeyT Key;
    typedef ValueT Value;
    typedef BSTScatterTableEntry<KeyT, ValueT, Policy> Entry;
};

// src: PC_PDB_2019 0x1409f4ea0
BSTScatterTableEntry<BGSMod::Attachment::Mod const*, BGSMod::Attachment::Mod const*, BSTSetKeyValuePolicy> const*
BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const*, BGSMod::Attachment::Mod const*, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const*>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMod::Attachment::Mod const*, BGSMod::Attachment::Mod const*, BSTSetKeyValuePolicy> >, 8> >::GetAt(
    BSTScatterTableEntry<BGSMod::Attachment::Mod const*, BGSMod::Attachment::Mod const*, BSTSetKeyValuePolicy> const* apTable,
    unsigned int aHashValue,
    BGSMod::Attachment::Mod const* const& aKey) const
{
    typedef BSTScatterTableEntry<BGSMod::Attachment::Mod const*, BGSMod::Attachment::Mod const*, BSTSetKeyValuePolicy> Entry;

    Entry const* result = nullptr;
    BSTScatterTableKernel const* table = this;
    if (apTable) {
        uint64_t index = (uint64_t)(*(uint32_t*)((uint8_t*)table + 4) - 1) & (uint64_t)aHashValue;
        Entry const* entry = apTable + index;
        if (entry && entry->next) {
            BGSMod::Attachment::Mod const* key = aKey;
            do {
                if (entry->key == key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != *(Entry const**)((uint8_t*)table + 0x10));
        }
    }
    return result;
}
}   // namespace f4m_1409f4ea0

// @f4 0x1409f4ef0
namespace f4m_1409f4ef0 {
struct HashEntry {
    int key;
    uint8_t value;
    uint8_t unk_05[3];
    HashEntry* next;
};

struct HashTable {
    uint8_t unk_00[4];
    uint32_t bucketCount;
    uint8_t unk_08[8];
    HashEntry* end;
    uint8_t unk_18[8];
    HashEntry* buckets;
};

void FUN_141b107a0(uint32_t* hash, int key, int seed);

// FUN_1409f4ef0: finds the entry for a key in the bucket table and copies its byte value out.
bool FUN_1409f4ef0(HashTable* table, const int* keyRef, uint8_t* valueOut)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *keyRef, 0);
    HashEntry* match = 0;
    if (table->buckets) {
        HashEntry* node = table->buckets + ((table->bucketCount - 1) & hash);
        if (node && node->next) {
            int key = *keyRef;
            do {
                if (node->key == key) {
                    match = node;
                    break;
                }
                node = node->next;
            } while (node && node != table->end);
        }
    }
    bool found = match != 0;
    if (found) {
        *valueOut = match->value;
    }
    return found;
}
}   // namespace f4m_1409f4ef0

// @f4 0x1409f4f80
namespace f4m_1409f4f80 {
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct _1409f4f80_Entry {
    uint64_t val;
    _1409f4f80_Entry* next;
};

struct _1409f4f80_Table {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    _1409f4f80_Entry* sentinel;
    uint64_t f18;
    _1409f4f80_Entry* entries;

    // Looks up a 64-bit key in the scatter table and stores it on hit.
    // src: reasoned name
    bool Find_1409f4f80(const uint64_t* key, uint64_t* out);
};

bool _1409f4f80_Table::Find_1409f4f80(const uint64_t* key, uint64_t* out) {
    uint32_t h;
    FUN_141b10830(&h, *key, 0);
    _1409f4f80_Entry* found = 0;
    if (entries) {
        _1409f4f80_Entry* cur = &entries[h & (capacity - 1)];
        if (cur && cur->next) {
            uint64_t k = *key;
            do {
                if (cur->val == k) {
                    found = cur;
                    break;
                }
                cur = cur->next;
            } while (cur && cur != sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *out = found->val;
    }
    return ok;
}
}   // namespace f4m_1409f4f80
