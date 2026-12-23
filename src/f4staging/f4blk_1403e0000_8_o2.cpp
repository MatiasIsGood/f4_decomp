// src/f4staging/f4blk_1403e0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include <memory>

// @f4 0x1403e80b0
namespace f4m_1403e80b0 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern "C" void FUN_141b0f450(void* cbuffer, unsigned* fence);
extern "C" void* FUN_141b0efd0(void* cbuffer, size_t size, unsigned alignment, bool aligned);

struct TESObjectREFR;

template <unsigned N, unsigned M>
struct BSUntypedPointerHandle
{
    unsigned value;
};

template <class T, class H>
struct BSPointerHandle
{
    H handle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
typedef BSSimpleList<RefHandle> RefList;
typedef RefList* (*RefAllocFn)(const RefHandle*, void*);

static inline RefList* InitRefListNode(RefList* node, const RefHandle& item)
{
    RefList** nodeNext = &node->m_pkNext;
    node->m_item = item;
    *nodeNext = nullptr;
    return node;
}

// src: PC_PDB_2019 0x1403e80b0
void FUN_1403e80b0(RefList* self, const RefHandle& item, RefAllocFn apAllocateFn, void* apArg)
{
    if (item.handle.value != 0)
    {
        RefList* last = self;
        RefList** next = &self->m_pkNext;
        if (*next)
        {
            do
            {
                last = *next;
                next = &last->m_pkNext;
            } while (*next);
        }

        if (last->m_item.handle.value != 0)
        {
            if (apAllocateFn)
            {
                RefHandle copy = item;
                last->m_pkNext = apAllocateFn(&copy, apArg);
            }
            else
            {
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                RefList* node = (RefList*)FUN_141b0efd0(DAT_1438cc980, 0x10, 0, false);
                last->m_pkNext = node ? InitRefListNode(node, item) : node;
            }
        }
        else
            last->m_item = item;
    }
}
}   // namespace f4m_1403e80b0

// @f4 0x1403e8190
namespace f4m_1403e8190 {
// One link of the intrusive list: the chain pointers and the stored value.
// src: reasoned name
struct ListNode {
    ListNode* next;  // +0x00
    ListNode* prev;  // +0x08
    void* value;     // +0x10
};

// The list head, tail and length.  src: reasoned name
struct ValueList {
    ListNode* head;   // +0x00
    ListNode* tail;   // +0x08
    uint32_t count;   // +0x10
};

// Takes a fresh node from the pool.  src: reasoned name
extern "C" ListNode* FUN_141bb7450(void* pool);

// Appends the value to the list.  src: reasoned name
void FUN_1403e8190(ValueList* self, void** value)
{
    ListNode* node = FUN_141bb7450(&self->count);

    node->value = *value;
    node->next = NULL;
    node->prev = self->tail;

    if (self->tail != NULL)
        self->tail->next = node;
    else
        self->head = node;

    ++self->count;
    self->tail = node;
}
}   // namespace f4m_1403e8190

// @f4 0x1403e81f0
namespace f4m_1403e81f0 {
struct RefObject {
    virtual void slot0();
    virtual void DeleteThis();
    long refCount;
};

struct ListNode {
    ListNode* next;
    ListNode* previous;
    RefObject* item;
};

struct List {
    ListNode* head;
    ListNode* tail;
    unsigned int count;
};

extern ListNode* FUN_141bb7450(unsigned int* pool);

// Appends a node holding a counted reference to the list.
void FUN_1403e81f0(List* list, RefObject** value)
{
    ListNode* node = FUN_141bb7450(&list->count);
    RefObject* old = node->item;
    RefObject* item = *value;
    if (old != item) {
        if (item) {
            _InterlockedIncrement(&item->refCount);
        }
        node->item = item;
        if (old) {
            unsigned int newRefCount = _InterlockedDecrement(&old->refCount);
            if (newRefCount == 0) {
                old->DeleteThis();
            }
        }
    }
    node->next = 0;
    node->previous = list->tail;
    if (list->tail) {
        list->tail->next = node;
    } else {
        list->head = node;
    }
    ++list->count;
    list->tail = node;
}
}   // namespace f4m_1403e81f0

// @f4 0x1403e8280
namespace f4m_1403e8280 {
struct LOADED_CELL_DATA_AnimatedRefObject;  // LOADED_CELL_DATA::AnimatedRefObject

// BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator>
struct LOADED_CELL_DATA_AnimatedRefObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t LOADED_CELL_DATA_AnimatedRefObjectArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(LOADED_CELL_DATA::AnimatedRefObject) */);
}
}   // namespace f4m_1403e8280

// @f4 0x1403e82c0
namespace f4m_1403e82c0 {
struct Std_unique_ptrAnonymous_namespace_QueuedNodeAttaches;  // std::unique_ptr<`anonymous_namespace'::QueuedNodeAttaches>

// BSTArray<std::unique_ptr<`anonymous_namespace'::QueuedNodeAttaches>, BSTArrayHeapAllocator>
struct Std_unique_ptrAnonymous_namespace_QueuedNodeAttachesArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Std_unique_ptrAnonymous_namespace_QueuedNodeAttachesArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(std::unique_ptr<`anonymous_namespace'::QueuedNodeAttaches>) */);
}
}   // namespace f4m_1403e82c0

// @f4 0x1403e8300
namespace f4m_1403e8300 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSMultiBoundNode*, BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>>: one slot of the hash table.
struct BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry {
    void* key;
    uint32_t value;
    BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSMultiBoundNode*, BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>>>
struct BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215EntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_1403e8300(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215EntryAllocator::FUN_1403e8300(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry), 0, false);
}
}   // namespace f4m_1403e8300

// @f4 0x1403e8350
namespace f4m_1403e8350 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* FUN_1403e8350(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, static_cast<uint64_t>(count) * 16, 0, false);
}
}   // namespace f4m_1403e8350

// @f4 0x1403e83a0
namespace f4m_1403e83a0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool alignmentRequired);

// src: memory manager allocation with a 24-byte element stride.
void* Allocate24ByteEntries_1403e83a0(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, static_cast<size_t>(count) * 24, 0, false);
}
}   // namespace f4m_1403e83a0

// @f4 0x1403e83f0
namespace f4m_1403e83f0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiNode*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiNode*>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_1403e83f0(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntryAllocator::FUN_1403e83f0(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry), 0, false);
}
}   // namespace f4m_1403e83f0

// @f4 0x1403e8440
namespace f4m_1403e8440 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, TESForm*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, TESForm*>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_1403e8440(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntryAllocator::FUN_1403e8440(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry), 0, false);
}
}   // namespace f4m_1403e8440

// @f4 0x1403e8490
namespace f4m_1403e8490 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiPointer<BSMultiBoundNode>>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiPointer<BSMultiBoundNode>>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_1403e8490(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntryAllocator::FUN_1403e8490(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry), 0, false);
}
}   // namespace f4m_1403e8490

// @f4 0x1403e84e0
namespace f4m_1403e84e0 {
struct Page
{
    unsigned char data[0x400];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x400 && page->next)
            where = page->next->data;
        return where;
    }

    Position FUN_1403e84e0() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::FUN_1403e84e0() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_1403e84e0

// @f4 0x1403e8550
namespace f4m_1403e8550 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    Object4* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_1403e7410(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b111f0(Object*);

void FUN_1403e8550(Object* apArg1, unsigned char apArg2)
{
    Object2* value14 = (Object2*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value12 = (Object2*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = apArg1->m0;
            int value2 = apArg1->m10;
            Object2* cur = (Object2*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            void* value11;
            do
            {
                value11 = cur->m0;
                if (cur->m0 != 0)
                {
                    Object3* value5 = cur->m0;
                    FUN_1403e7410(&cur->m0->m10);
                    if (value5->m0 != 0)
                    {
                        Object4* value7 = value5->m0;
                        long count0 = _InterlockedDecrement((long*)&value5->m0->m8);
                        if (count0 == 0)
                        {
                            value7->vf1();
                        }
                    }
                    if (DAT_1438cce00 != 2)
                    {
                        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                    }
                    FUN_141b0f2e0(DAT_1438cc980, value5, 0);
                    value11 = value5;
                }
                cur = (Object2*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value12 = cur;
        }
        if (apArg2 != 0)
        {
            FUN_141b111f0(apArg1);
        }
        apArg1->m10 = 0;
        value14 = value12;
    }
}
}   // namespace f4m_1403e8550

// @f4 0x1403e8630
namespace f4m_1403e8630 {
struct QueuePage_1403e8630 {
    uint64_t items[128];
    QueuePage_1403e8630* next;
};

struct PagedQueue_1403e8630 {
    QueuePage_1403e8630* headPage;
    QueuePage_1403e8630** tailNextPtr;
    QueuePage_1403e8630* tailPage;
    QueuePage_1403e8630* freePages;
    uint64_t* writePtr;
    uint64_t* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_1403e8630* queue, QueuePage_1403e8630* page);

inline void PagedQueue_1403e8630::ReleaseHeadPage(bool freeMem) {
    QueuePage_1403e8630* next = headPage->next;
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
void ClearPagedQueue_1403e8630(PagedQueue_1403e8630* q, bool freeAll) {
    while (q->count != 0) {
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 128) {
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
            QueuePage_1403e8630* next = q->freePages->next;
            FUN_141b137e0(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_1403e8630

// @f4 0x1403e8770
namespace f4m_1403e8770 {
extern "C" void FUN_141b137e0(void* q, void* page);

struct Page_1403e8770 {
    uint64_t items[128];
    Page_1403e8770* next;
};

struct ChunkQueue_1403e8770 {
    Page_1403e8770* head;
    Page_1403e8770** tailNext;
    Page_1403e8770* tail;
    Page_1403e8770* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_1403e8770(ChunkQueue_1403e8770* q, bool freePages)
{
    unsigned char take = freePages;
    q->curItem += 1;
    Page_1403e8770* cur = q->head;
    uint64_t* pageEnd = cur->items + 128;
    if (q->curItem < pageEnd) {
        q->count -= 1;
        return;
    }
    Page_1403e8770* next = cur->next;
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
        Page_1403e8770* oldHead = q->head;
        q->head = next;
        q->freeList = oldHead;
    }
    q->count -= 1;
}
}   // namespace f4m_1403e8770

// @f4 0x1403e88e0
namespace f4m_1403e88e0 {
extern int DAT_1459d6eb4;
extern int DAT_1459d6ed0;
extern unsigned char DAT_1436e8db8[];
extern unsigned char DAT_1459d6e80[];
extern unsigned char DAT_1459d6e88[];
extern unsigned char DAT_1459d6e98[];
extern void* DAT_1459d6e70;
extern void* DAT_1459d6eac;
extern void* DAT_1459d6eb8;
extern void* DAT_1459d6ec8;
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);

void* FUN_1403e88e0()
{
    DAT_1459d6e70 = DAT_1459d6e80;
    FUN_141b10fd0(DAT_1459d6e88);
    FUN_141b10d00(DAT_1459d6e98);
    DAT_1459d6eac = 0;
    DAT_1459d6eb4 = 0;
    DAT_1459d6ec8 = 0;
    DAT_1459d6eb8 = DAT_1436e8db8;
    DAT_1459d6ed0 = 0;
    return DAT_1459d6e80;
}
}   // namespace f4m_1403e88e0

// @f4 0x1403e8940
namespace f4m_1403e8940 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1403e8940(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1403e8940

// @f4 0x1403e89d0
namespace f4m_1403e89d0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);
extern void FUN_141b0f2e0(MemoryManager*, void*, bool);
extern void FUN_1403e7410(void*);

class NiNode {
public:
    virtual ~NiNode();
    virtual void DeleteThis();
    long refCount;
    void DecRefCount()
    {
        unsigned newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
    }
};

namespace {
class QueuedNodeAttaches {
    NiNode* node;
    void* context;
    struct AttachQueue {
        void* data;
    } attaches;
public:
    ~QueuedNodeAttaches() throw()
    {
        FUN_1403e7410(&attaches);
        if (node)
            node->DecRefCount();
    }
    void operator delete(void* storage)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, storage, false);
    }
};
}

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned, unsigned);
};
typedef std::unique_ptr<QueuedNodeAttaches> Attachment;
template<>
// src: PC_PDB_2019 0x1403e89d0
void BSTArray<Attachment, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    Attachment* next = static_cast<Attachment*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~Attachment();
}
}   // namespace f4m_1403e89d0

// @f4 0x1403e8ae0
namespace f4m_1403e8ae0 {
// One bucket-chain entry: key (handle bits + tag), value, and the next entry.
// src: PDB 1.10.155
struct ScatterEntry
{
    unsigned int first;      // key first (handle bits)
    unsigned int second;     // key second (tag)
    unsigned int value;      // stored value
    unsigned int reserved;   // aligns next to its natural boundary
    ScatterEntry* next;      // +0x10
};

struct ScatterKey
{
    unsigned int first;
    unsigned int second;
};

// Per-table kernel state: bucket count at +4, chain terminator at +0x10.
// src: PDB 1.10.155
struct ScatterTable
{
    unsigned char reserved0[4];
    unsigned int uiSize;      // +4
    unsigned int uiFree;      // +8
    unsigned int uiLastFree;  // +0xc
    ScatterEntry* terminator; // +0x10

    // Returns the entry matching aKey in the bucket chain, or null.
    const ScatterEntry* GetAt(const ScatterEntry* apTable, unsigned int hash, const ScatterKey* key) const
    {
        const ScatterEntry* found = nullptr;
        if (apTable)
        {
            const ScatterEntry* entry = &apTable[hash & (uiSize - 1)];
            if (entry && entry->next)
            {
                while (entry->first != key->first || entry->second != key->second)
                {
                    entry = entry->next;
                    if (!entry)
                        return found;
                    if (entry == terminator)
                        return nullptr;
                }
                found = entry;
            }
        }
        return found;
    }
};

// BSTScatterTableKernel<BSTTuple<BSPointerHandle<TESObjectREFR>,unsigned int>,...>::GetAt
// src: PC_PDB_2019 0x1403e8ae0
const ScatterEntry* FUN_1403e8ae0(ScatterTable* table, const ScatterEntry* apTable, unsigned int hash, const ScatterKey* key)
{
    return table->GetAt(apTable, hash, key);
}
}   // namespace f4m_1403e8ae0

// @f4 0x1403e8b50
namespace f4m_1403e8b50 {
void FUN_141b10830(uint32_t *hash, uint64_t key, uint32_t unk);

struct HashEntry_1403e8b50 {
    uint32_t keyLow;    
    uint32_t keyHigh;   
    uint32_t value;     
    uint32_t unk0c;     
    HashEntry_1403e8b50 *next;    
};

struct HashTable_1403e8b50 {
    uint32_t unk000;      
    uint32_t mask;        
    uint32_t unk008;      
    uint32_t unk00c;      
    HashEntry_1403e8b50 *end;       
    uint64_t unk018;      
    HashEntry_1403e8b50 *buckets;   
};

struct HashKey_1403e8b50 {
    uint32_t low;       
    uint32_t high;      
};

bool FUN_1403e8b50(HashTable_1403e8b50 *table, const HashKey_1403e8b50 *key, uint32_t *out)
{
    uint32_t hash;
    FUN_141b10830(&hash, *(const uint64_t *)key, 0);

    HashEntry_1403e8b50 *found = 0;
    HashEntry_1403e8b50 *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry_1403e8b50 *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->keyLow == key->low && entry->keyHigh == key->high) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_1403e8b50

// @f4 0x1403e8c40
namespace f4m_1403e8c40 {
// BSTScatterTableEntry<BSMultiBoundNode*, BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>>: one slot of the hash table.
struct BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry {
    void* key;
    uint32_t value;
    BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* next;
};

// BSTScatterTableKernel for keys BSMultiBoundNode* and values BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>: the counts of a hash table.
struct BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215EntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* FUN_1403e8c40(BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215EntryKernel::FUN_1403e8c40(BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* entries)
{
    BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1403e8c40

// @f4 0x1403e8ca0
namespace f4m_1403e8ca0 {
struct HashEntry_1403e8ca0
{
    uint64_t value;     // 00
    HashEntry_1403e8ca0* next;    // 08
};

struct HashTable_1403e8ca0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1403e8ca0* FUN_1403e8ca0(HashTable_1403e8ca0* table, HashEntry_1403e8ca0* entries)
{
    HashEntry_1403e8ca0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1403e8ca0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1403e8ca0

// @f4 0x1403e8cf0
namespace f4m_1403e8cf0 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* FUN_1403e8cf0(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::FUN_1403e8cf0(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1403e8cf0

// @f4 0x1403e8d50
namespace f4m_1403e8d50 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiNode*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values NiNode*: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry* FUN_1403e8d50(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntryKernel::FUN_1403e8d50(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry* entries)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1403e8d50

// @f4 0x1403e8db0
namespace f4m_1403e8db0 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, TESForm*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values TESForm*: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry* FUN_1403e8db0(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntryKernel::FUN_1403e8db0(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry* entries)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1403e8db0

// @f4 0x1403e8e10
namespace f4m_1403e8e10 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiPointer<BSMultiBoundNode>>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values NiPointer<BSMultiBoundNode>: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry* FUN_1403e8e10(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntryKernel::FUN_1403e8e10(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry* entries)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1403e8e10

// @f4 0x1403e8e70
namespace f4m_1403e8e70 {
struct Object;

struct Object
{
	char pad00[0x154];
	unsigned int u154;
};



unsigned char FUN_1403e8e70(Object* apThis)
{
	unsigned int v0 = apThis->u154;
	if (!((unsigned char)(v0 >> 3) & 1))
	{
	if (!((unsigned char)(v0 >> 6) & 1))
	{
	if (!((unsigned char)(v0 >> 7) & 1))
	{
	if (!((unsigned char)(v0 >> 8) & 1))
	{
	return 1;
	}
	}
	}
	}
	return 0;
}
}   // namespace f4m_1403e8e70

// @f4 0x1403e8ea0
namespace f4m_1403e8ea0 {
struct Record_1403e8ea0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char FUN_1403e8ea0(const Record_1403e8ea0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 28);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_1403e8ea0

// @f4 0x1403e8eb0
namespace f4m_1403e8eb0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1403e8eb0(Obj* self) { return (Obj*)((char*)self + 0x144); }
}   // namespace f4m_1403e8eb0

// @f4 0x1403e8ec0
namespace f4m_1403e8ec0 {
// Hashes one 64-bit value and stores the result through the first pointer.
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t FUN_1403e8ec0(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_1403e8ec0

// @f4 0x1403e8ee0
namespace f4m_1403e8ee0 {
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t FUN_1403e8ee0(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_1403e8ee0
