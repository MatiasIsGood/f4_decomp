// src/f4staging/f4blk_142870000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include <stdint.h>
#include <stddef.h>
#include <utility>

// @f4 0x142870090
namespace f4m_142870090 {
// FUN_142870090: runs FUN_14286ff90 on its part at +0x38, then FUN_14286fe90 on itself.
// src: reasoned (name unknown)
struct Inner_142870090 {
    uint64_t unk00;  // 00

    void FUN_14286ff90();
};

struct Object_142870090 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    Inner_142870090 part;  // 38

    void FUN_14286fe90();
    void FUN_142870090();
};

void Object_142870090::FUN_142870090()
{
    part.FUN_14286ff90();
    FUN_14286fe90();
}
}   // namespace f4m_142870090

// @f4 0x1428700b0
namespace f4m_1428700b0 {
struct PtrArray : BSTArrayHeapAllocator, BSTArrayBase {};

void FUN_141b10fc0(void* base);
void FUN_141b11250(void* allocator);
void FUN_14286ff90(void* member);
void FUN_14286fe90(void* self);

static inline void ReleaseArray(PtrArray* array)
{
    if (array->data) {
        array->Deallocate();
        array->size = 0;
    }
    FUN_141b10fc0(static_cast<BSTArrayBase*>(array));
    FUN_141b11250(static_cast<BSTArrayHeapAllocator*>(array));
}

// Teardown of an object holding two pointer arrays and a sub-object, then its base part.
void FUN_1428700b0(uint8_t* self)
{
    ReleaseArray((PtrArray*)(self + 0x88));
    ReleaseArray((PtrArray*)(self + 0x70));
    FUN_14286ff90(self + 0x38);
    FUN_14286fe90(self);
}
}   // namespace f4m_1428700b0

// @f4 0x142870180
namespace f4m_142870180 {
struct ScrapEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct ScrapEntryArray : BSScrapArrayAllocator, BSTArrayBase
{
    uint32_t FUN_142870180(const ScrapEntry& item);
};

uint32_t ScrapEntryArray::FUN_142870180(const ScrapEntry& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, currentCapacity, sizeof(ScrapEntry));
    new (static_cast<ScrapEntry*>(data) + index) ScrapEntry(item);
    return index;
}
}   // namespace f4m_142870180

// @f4 0x142870210
namespace f4m_142870210 {
struct BSDynamicObjectQueryManager_QueryData;  // BSDynamicObjectQueryManager::QueryData
class ScrapHeap;

// BSTArray<BSDynamicObjectQueryManager::QueryData, BSScrapArrayAllocator>
struct BSDynamicObjectQueryManager_QueryDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSDynamicObjectQueryManager_QueryDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(BSDynamicObjectQueryManager::QueryData) */);
}
}   // namespace f4m_142870210

// @f4 0x142870250
namespace f4m_142870250 {
struct BSPreCulledObjects_ObjectRecord;  // BSPreCulledObjects::ObjectRecord

// BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>
struct BSPreCulledObjects_ObjectRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPreCulledObjects_ObjectRecordArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_142870250

// @f4 0x142870280
namespace f4m_142870280 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void SetCurrentCamera(bool enable);
};

void NiCamera::SetCurrentCamera(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_142870280

// @f4 0x1428702b0
namespace f4m_1428702b0 {
struct Umbra_Vector3;  // Umbra::Vector3

// BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>
struct Umbra_Vector3Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Umbra_Vector3Array::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1428702b0

// @f4 0x1428702e0
namespace f4m_1428702e0 {
struct _1428702e0_Item {
    uint8_t data[0x10];
};

struct _1428702e0_Page {
    _1428702e0_Item items[512];
    _1428702e0_Page* next;
};


struct _1428702e0_ChunkQueue {
    _1428702e0_Page* head;
    _1428702e0_Page** tailNext;
    _1428702e0_Page* tail;
    _1428702e0_Page* freeList;
    _1428702e0_Item* headPtr;
    _1428702e0_Item* tailEnd;
    uint32_t count;

    // src: reasoned name
    void Clear(bool freeChunks);
};


extern "C" void __fastcall FUN_141b137e0(_1428702e0_ChunkQueue* q, _1428702e0_Page* page);

// Drains remaining items and releases or recycles queued pages.
void _1428702e0_ChunkQueue::Clear(bool freeChunks) {
    while (count != 0) {
        ++tailEnd;
        if (tailEnd >= head->items + 512) {
            _1428702e0_Page* nxt = head->next;
            if (head == tail) {
                headPtr = NULL;
                tailEnd = NULL;
                tailNext = &head;
                tail = NULL;
            } else {
                tailEnd = (_1428702e0_Item*)nxt;
            }
            if (freeChunks) {
                FUN_141b137e0(this, head);
            } else {
                head->next = freeList;
                freeList = head;
            }
            head = nxt;
        }
        --count;
    }
    while (head) {
        _1428702e0_Page* nxt = head->next;
        if (head == tail) {
            headPtr = NULL;
            tailEnd = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            tailEnd = (_1428702e0_Item*)nxt;
        }
        if (freeChunks) {
            FUN_141b137e0(this, head);
        } else {
            head->next = freeList;
            freeList = head;
        }
        head = nxt;
    }
    tail = NULL;
    headPtr = NULL;
    tailEnd = NULL;
    tailNext = &head;
    if (freeChunks) {
        while (freeList) {
            _1428702e0_Page* nxt = freeList->next;
            FUN_141b137e0(this, freeList);
            freeList = nxt;
        }
    }
}
}   // namespace f4m_1428702e0

// @f4 0x142870410
namespace f4m_142870410 {
struct _142870410_Item {
    uint8_t data[0x8];
};

struct _142870410_Page {
    _142870410_Item items[512];
    _142870410_Page* next;
};


struct _142870410_ChunkQueue {
    _142870410_Page* head;
    _142870410_Page** tailNext;
    _142870410_Page* tail;
    _142870410_Page* freeList;
    _142870410_Item* headPtr;
    _142870410_Item* tailEnd;
    uint32_t count;

    // src: reasoned name
    void Clear(bool freeChunks);
};


extern "C" void __fastcall FUN_141b137e0(_142870410_ChunkQueue* q, _142870410_Page* page);

// Drains remaining items and releases or recycles queued pages.
void _142870410_ChunkQueue::Clear(bool freeChunks) {
    while (count != 0) {
        ++tailEnd;
        if (tailEnd >= head->items + 512) {
            _142870410_Page* nxt = head->next;
            if (head == tail) {
                headPtr = NULL;
                tailEnd = NULL;
                tailNext = &head;
                tail = NULL;
            } else {
                tailEnd = (_142870410_Item*)nxt;
            }
            if (freeChunks) {
                FUN_141b137e0(this, head);
            } else {
                head->next = freeList;
                freeList = head;
            }
            head = nxt;
        }
        --count;
    }
    while (head) {
        _142870410_Page* nxt = head->next;
        if (head == tail) {
            headPtr = NULL;
            tailEnd = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            tailEnd = (_142870410_Item*)nxt;
        }
        if (freeChunks) {
            FUN_141b137e0(this, head);
        } else {
            head->next = freeList;
            freeList = head;
        }
        head = nxt;
    }
    tail = NULL;
    headPtr = NULL;
    tailEnd = NULL;
    tailNext = &head;
    if (freeChunks) {
        while (freeList) {
            _142870410_Page* nxt = freeList->next;
            FUN_141b137e0(this, freeList);
            freeList = nxt;
        }
    }
}
}   // namespace f4m_142870410

// @f4 0x142870540
namespace f4m_142870540 {
extern "C" void FUN_141b137e0(void* q, void* page);

struct Item_142870540 {
    char data[16];
};

struct Page_142870540 {
    Item_142870540 items[512];
    Page_142870540* next;
};

struct ChunkQueue_142870540 {
    Page_142870540* head;
    Page_142870540** tailNext;
    Page_142870540* tail;
    Page_142870540* freeList;
    Item_142870540* headPtr;
    Item_142870540* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_142870540(ChunkQueue_142870540* q, bool freePages)
{
    unsigned char take = freePages;
    q->curItem += 1;
    Page_142870540* cur = q->head;
    Item_142870540* pageEnd = cur->items + 512;
    if (q->curItem < pageEnd) {
        q->count -= 1;
        return;
    }
    Page_142870540* next = cur->next;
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
        Page_142870540* oldHead = q->head;
        q->head = next;
        q->freeList = oldHead;
    }
    q->count -= 1;
}
}   // namespace f4m_142870540

// @f4 0x1428705d0
namespace f4m_1428705d0 {
extern "C" void FUN_141b137e0(void* q, void* page);

struct Page_1428705d0 {
    uint64_t items[512];
    Page_1428705d0* next;
};

struct ChunkQueue_1428705d0 {
    Page_1428705d0* head;
    Page_1428705d0** tailNext;
    Page_1428705d0* tail;
    Page_1428705d0* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_1428705d0(ChunkQueue_1428705d0* q, bool freePages)
{
    unsigned char take = freePages;
    q->curItem += 1;
    Page_1428705d0* cur = q->head;
    uint64_t* pageEnd = cur->items + 512;
    if (q->curItem < pageEnd) {
        q->count -= 1;
        return;
    }
    Page_1428705d0* next = cur->next;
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
        Page_1428705d0* oldHead = q->head;
        q->head = next;
        q->freeList = oldHead;
    }
    q->count -= 1;
}
}   // namespace f4m_1428705d0

// @f4 0x142870660
namespace f4m_142870660 {
// Does nothing (an empty override or callback).
void FUN_142870660()
{
}
}   // namespace f4m_142870660

// @f4 0x142870670
namespace f4m_142870670 {
// Does nothing (an empty override or callback).
void FUN_142870670()
{
}
}   // namespace f4m_142870670

// @f4 0x142870680
namespace f4m_142870680 {
// Does nothing (an empty override or callback).
void FUN_142870680()
{
}
}   // namespace f4m_142870680

// @f4 0x142870690
namespace f4m_142870690 {
struct Object_142870690 {
    void* first;   // 00
    void* second;  // 08
};
void FUN_14285b6b0(void* first, void* second);

// Calls FUN_14285b6b0 with the object's two pointers.
void FUN_142870690(Object_142870690* object)
{
    FUN_14285b6b0(object->first, object->second);
}
}   // namespace f4m_142870690

// @f4 0x1428706a0
namespace f4m_1428706a0 {
struct Inner_1428706a0 {
    char pad00[0x140];
    char member[1];  // 140
};
void FUN_1428b9c10(void* member, Inner_1428706a0* inner);

// Calls FUN_1428b9c10 with the member at +0x140 of the inner object and the inner object.
void FUN_1428706a0(Inner_1428706a0** holder)
{
    Inner_1428706a0* inner = *holder;
    FUN_1428b9c10(inner->member, inner);
}
}   // namespace f4m_1428706a0

// @f4 0x1428706b0
namespace f4m_1428706b0 {
struct ObjectRecord_1428706b0 { char pad[0x10]; };
struct Vector3_1428706b0 { float x, y, z; };

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t newCapacity, uint32_t itemSize);

template <class T>
struct HeapArray_1428706b0 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;

    void SetAllocSize(uint32_t newCapacity)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        FUN_141b10f40(&base, functor, capacity, newCapacity, sizeof(T));
    }
};


struct JobData_1428706b0
{
    char Deferred[0x70];
    HeapArray_1428706b0<ObjectRecord_1428706b0> DynamicObjectA;     // 0x70
    HeapArray_1428706b0<Vector3_1428706b0> DynamicBoundsA;          // 0x88

    void Init();
};

// src: PC_PDB_2019 0x1428706b0
void JobData_1428706b0::Init()
{
    DynamicObjectA.SetAllocSize(0x1000);
    DynamicBoundsA.SetAllocSize(0x1000);
}
}   // namespace f4m_1428706b0

// @f4 0x142870730
namespace f4m_142870730 {
class BSTObjectArenaHeapAlloc {
public:
  void Deallocate(void *apBlock) const;
};

template <class T, class Allocator, unsigned N>
class BSTObjectArena : public Allocator {
public:
  struct Page {
    char buffer[sizeof(T) * N];
    Page *pNext;
    char *begin() { return buffer; }
    char *end() { return buffer + sizeof(buffer); }
  };

  __forceinline void FreeHeadPage() {
    Page *pNextPage = pHead->pNext;
    if (pHead == pTail) {
      pEnd = 0;
      pBegin = 0;
      ppNext = &pHead;
      pTail = 0;
    } else {
      pBegin = pNextPage->begin();
    }
    this->Deallocate(pHead);
    pHead = pNextPage;
  }

  __forceinline void Kill() {
    for (; uiSize; --uiSize) {
      pBegin += sizeof(T);
      if (pBegin >= pHead->end())
        FreeHeadPage();
    }
    while (pHead)
      FreeHeadPage();
    ppNext = &pHead;
    pTail = 0;
    pEnd = 0;
    pBegin = 0;
    while (pFree) {
      Page *pNextPage = pFree->pNext;
      this->Deallocate(pFree);
      pFree = pNextPage;
    }
  }

  Page *pHead;
  Page **ppNext;
  Page *pTail;
  Page *pFree;
  char *pEnd;
  char *pBegin;
  unsigned int uiSize;
};

class BSDynamicObjectQueryManager {
public:
  struct AddFadeNodeToLightTask {
    void *pFadeNode;
    void *pLight;
  };
  struct RemoveFencedLightsTask {
    void *pLight;
  };
  class DeferredTasks {
  public:
    void Kill();
    BSTObjectArena<AddFadeNodeToLightTask, BSTObjectArenaHeapAlloc, 512> AddFadeNodeToLightTaskArena;
    BSTObjectArena<RemoveFencedLightsTask, BSTObjectArenaHeapAlloc, 512> RemoveFencedLightsTaskArena;
  };
};

// src: PC_PDB_2019 0x142870730
void BSDynamicObjectQueryManager::DeferredTasks::Kill() {
  AddFadeNodeToLightTaskArena.Kill();
  RemoveFencedLightsTaskArena.Kill();
}
}   // namespace f4m_142870730

// @f4 0x1428708f0
namespace f4m_1428708f0 {
// A heap-backed array of the owner's records.  src: reasoned name
struct HeapArray {
    BSTArrayHeapAllocator allocator;   // +0x00
    BSTArrayBase base;                 // +0x10
};

// The object that owns two record arrays.  src: reasoned name
struct CleanupObject {
    char pad00[0x70];
    HeapArray primary;    // +0x70
    HeapArray secondary;  // +0x88
};

extern "C" void FUN_142870730(void* self);

// Frees the owner's record arrays.  src: reasoned name
void FUN_1428708f0(CleanupObject* self)
{
    HeapArray* primary = &self->primary;
    FUN_142870730(self);

    if (primary->allocator.data != NULL) {
        primary->allocator.Deallocate();
        primary->base.size = 0;
    }

    HeapArray* secondary = &self->secondary;
    if (secondary->allocator.data != NULL) {
        secondary->allocator.Deallocate();
        secondary->base.size = 0;
    }
}
}   // namespace f4m_1428708f0

// @f4 0x1428709d0
namespace f4m_1428709d0 {
struct PageNode
{
    uint8_t payload[0x2000];
    PageNode* next;
};

struct PagePool;

struct PageList
{
    PageNode* current;
    PageList* sentinel;
    PageNode* first;
    PageNode* recycled;
    uint64_t unk20;
    PageNode* readPage;

    void FUN_1428709d0(bool releasePage);
};

void FUN_141b137e0(PageList* list, PageNode* page);

// Advances past the current page; the page is freed or kept on the recycled list.
void PageList::FUN_1428709d0(bool releasePage)
{
    PageNode* page = current;
    PageNode* next = page->next;

    if (page == first)
    {
        sentinel = this;
        unk20 = 0;
        readPage = 0;
        first = 0;
    }
    else
    {
        readPage = next;
    }

    if (releasePage)
    {
        FUN_141b137e0(this, page);
        current = next;
    }
    else
    {
        page->next = recycled;
        PageNode* removed = next;
        std::swap(current, removed);
        recycled = removed;
    }
}
}   // namespace f4m_1428709d0

// @f4 0x142870a50
namespace f4m_142870a50 {
struct Page_142870a50
{
    char data[0x1000];
    Page_142870a50* next;       // 0x1000
};

struct PageList_142870a50
{
    void FUN_142870a50(bool release);

    Page_142870a50* head;       // 0x00
    PageList_142870a50* self;   // 0x08
    Page_142870a50* tail;       // 0x10
    Page_142870a50* freeList;   // 0x18
    void* field20;              // 0x20
    Page_142870a50* cursor;     // 0x28
};

void FUN_141b137e0(PageList_142870a50* list, Page_142870a50* page);

void PageList_142870a50::FUN_142870a50(bool release)
{
    Page_142870a50* page = head;
    Page_142870a50* next = page->next;
    if (page == tail)
    {
        self = this;
        field20 = 0;
        cursor = 0;
        tail = 0;
    }
    else
    {
        cursor = next;
    }
    if (release)
    {
        FUN_141b137e0(this, page);
        head = next;
    }
    else
    {
        page->next = freeList;
        freeList = head;
        head = next;
    }
}
}   // namespace f4m_142870a50

// @f4 0x142870ad0
namespace f4m_142870ad0 {
struct Pool_142870ad0;

extern "C" void* FUN_141b13790(Pool_142870ad0* pool, unsigned int size);

struct Block_142870ad0
{
    unsigned char data[0x2000];
    Block_142870ad0* next;
};

struct Pool_142870ad0
{
    unsigned char pad_0[0x8];
    Block_142870ad0** tail;
    Block_142870ad0* current;
    Block_142870ad0* recycled;
    unsigned char* cursor;
    Block_142870ad0* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc_142870ad0(Pool_142870ad0* pool)
{
    Block_142870ad0* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0x2000)
    {
        Block_142870ad0* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block_142870ad0*)FUN_141b13790(pool, 0x2008);
        }
        if (fresh != 0)
        {
            Block_142870ad0** link = &fresh->next;
            *link = 0;
            Block_142870ad0** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0x10;
    return result;
}
}   // namespace f4m_142870ad0

// @f4 0x142870b60
namespace f4m_142870b60 {
struct Pool_142870b60;

extern "C" void* FUN_141b13790(Pool_142870b60* pool, unsigned int size);

struct Block_142870b60
{
    unsigned char data[0x1000];
    Block_142870b60* next;
};

struct Pool_142870b60
{
    unsigned char pad_0[0x8];
    Block_142870b60** tail;
    Block_142870b60* current;
    Block_142870b60* recycled;
    unsigned char* cursor;
    Block_142870b60* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc_142870b60(Pool_142870b60* pool)
{
    Block_142870b60* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0x1000)
    {
        Block_142870b60* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block_142870b60*)FUN_141b13790(pool, 0x1008);
        }
        if (fresh != 0)
        {
            Block_142870b60** link = &fresh->next;
            *link = 0;
            Block_142870b60** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0x8;
    return result;
}
}   // namespace f4m_142870b60

// @f4 0x142870bf0
namespace f4m_142870bf0 {
struct BSTObjectArenaHeapAlloc {};

template <class T, class Alloc, unsigned N> struct BSTObjectArena : private Alloc {
    struct Page {
        char cBuffer[sizeof(T) * N];
        Page *pNext;
    };
    Page *pHead;
    Page **ppTail;
    Page *pCurr;
    Page *pAvail;
    char *pCurrAddPos;
    char *pCurrHeadPos;
    unsigned Size;

    __forceinline void ReleaseHeadPage() {
        Page *pNext = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else
            pCurrHeadPos = pNext->cBuffer;
        pHead->pNext = pAvail;
        pAvail = pHead;
        pHead = pNext;
    }
    __forceinline void removeFront() {
        pCurrHeadPos += sizeof(T);
        if (pCurrHeadPos >= pHead->cBuffer + sizeof(pHead->cBuffer))
            ReleaseHeadPage();
        --Size;
    }
    __forceinline void Reset() {
        while (Size)
            removeFront();
        while (pHead)
            ReleaseHeadPage();
        ppTail = &pHead;
        pCurr = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
    }
};

class BSDynamicObjectQueryManager {
public:
    struct AddFadeNodeToLightTask {
        void *pFadeNode;
        void *pLight;
    };
    struct RemoveFencedLightsTask {
        void *pFence;
    };
    class DeferredTasks {
    public:
        BSTObjectArena<AddFadeNodeToLightTask, BSTObjectArenaHeapAlloc, 512> AddFadeNodeToLightTaskArena;
        BSTObjectArena<RemoveFencedLightsTask, BSTObjectArenaHeapAlloc, 512> RemoveFencedLightsTaskArena;
        void Reset();
    };
};

// src: PC_PDB_2019 0x142870bf0
void BSDynamicObjectQueryManager::DeferredTasks::Reset()
{
    AddFadeNodeToLightTaskArena.Reset();
    RemoveFencedLightsTaskArena.Reset();
}
}   // namespace f4m_142870bf0

// @f4 0x142870d60
namespace f4m_142870d60 {
struct Object_142870d60 {
    char pad00[0x70];
    void* first;          // 70
    char pad78[8];
    uint32_t firstCount;  // 80
    char pad84[4];
    void* second;         // 88
    char pad90[8];
    uint32_t secondCount; // 98
};
void FUN_142870bf0(Object_142870d60* object);

// Runs FUN_142870bf0, then zeroes the counts of the arrays that exist.
void FUN_142870d60(Object_142870d60* object)
{
    FUN_142870bf0(object);
    if (object->first) {
        object->firstCount = 0;
    }
    if (object->second) {
        object->secondCount = 0;
    }
}
}   // namespace f4m_142870d60

// @f4 0x142870da0
namespace f4m_142870da0 {
struct BSPreCulledObjects_ObjectRecord;  // BSPreCulledObjects::ObjectRecord
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>
struct BSPreCulledObjects_ObjectRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSPreCulledObjects_ObjectRecordArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 16  /* sizeof(BSPreCulledObjects::ObjectRecord) */);
}
}   // namespace f4m_142870da0

// @f4 0x142870de0
namespace f4m_142870de0 {
struct BSDynamicObjectQueryManager_QueryData;  // BSDynamicObjectQueryManager::QueryData
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSDynamicObjectQueryManager::QueryData, BSScrapArrayAllocator>
struct BSDynamicObjectQueryManager_QueryDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSDynamicObjectQueryManager_QueryDataArrayScrap::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 40  /* sizeof(BSDynamicObjectQueryManager::QueryData) */);
}
}   // namespace f4m_142870de0

// @f4 0x142870e20
namespace f4m_142870e20 {
struct Umbra_Vector3;  // Umbra::Vector3
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>
struct Umbra_Vector3Array : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void Umbra_Vector3Array::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 12  /* sizeof(Umbra::Vector3) */);
}
}   // namespace f4m_142870e20

// @f4 0x142870e60
namespace f4m_142870e60 {
struct Object
{
	void** pVtable;
	unsigned char uiValue;
};
extern void* DAT_1430989b8[];
void FUN_1428ce0b0(Object* apThis);

Object* FUN_142870e60(Object* apThis)
{
	FUN_1428ce0b0(apThis);
	apThis->pVtable = DAT_1430989b8;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_142870e60

// @f4 0x142870e90
namespace f4m_142870e90 {
struct Object;
struct Type1_30;
class Type2_8;

struct Object
{
	void** pVtable;
	char pad08[0x28];
	Type1_30* p30;
	char pad38[0x2];
	unsigned short u3a;
	unsigned short u3c;
};

struct Type1_30
{
	char pad00[0x8];
	Type2_8* p8;
};

class Type2_8
{

public:
	virtual void V0(unsigned int);
};

extern void* DAT_1430989b8[];
void FUN_1428ce190(Object*);

void FUN_142870e90(Object* apThis)
{
	apThis->pVtable = DAT_1430989b8;
	Type2_8* v0 = apThis->p30->p8;
	if (v0)
	{
	v0->V0(1);
	if (1 >= apThis->u3a)
	{
	apThis->u3a = 2;
	}
	else
	{
	if (apThis->p30->p8)
	{
	apThis->u3c = apThis->u3c + 0xffff;
	}
	}
	apThis->p30->p8 = 0;
	}
	FUN_1428ce190(apThis);
}
}   // namespace f4m_142870e90
