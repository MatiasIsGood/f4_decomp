// src/f4staging/f4blk_1409f0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>

// @f4 0x1409f24d0
namespace f4m_1409f24d0 {
// A dynamically grown array of pointers with a heap allocator.  src: PDB 1.10.155
struct ArrayHeapBase {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// One slot of the weapon/robot mod tree.  src: PDB 1.10.155
struct ModTreeNode {
    char Name[8];                 // BSFixedString
    ArrayHeapBase ChildrenA;      // 0x08
    ArrayHeapBase AvailableModA;  // 0x20
    ModTreeNode* pParent;         // 0x38
    const void* pKeyword;         // 0x40
    uint32_t SelectedModIdx;      // 0x48
    unsigned char ucIndex;        // 0x4c
};

void FUN_141b41ca0(void* fixedString);
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* arrayBase);

// BuildABot::ModTreeNode::ModTreeNode  // src: PDB 1.10.155
ModTreeNode* FUN_1409f24d0(ModTreeNode* self)
{
    ArrayHeapBase* pChildren = &self->ChildrenA;
    FUN_141b41ca0(&self->Name);
    FUN_141b10fd0(&pChildren->allocator);
    FUN_141b10d00(&pChildren->base);
    FUN_141b10fd0(&self->AvailableModA.allocator);
    FUN_141b10d00(&self->AvailableModA.base);
    self->pParent = nullptr;
    self->pKeyword = nullptr;
    self->SelectedModIdx = 0;
    self->ucIndex = 0;
    return self;
}
}   // namespace f4m_1409f24d0

// @f4 0x1409f25b0
namespace f4m_1409f25b0 {
struct BSTTupleBGSMod_Attachment_ModUchar;  // BSTTuple<BGSMod::Attachment::Mod*,uchar>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BSTTuple<BGSMod::Attachment::Mod*,uchar>, BSScrapArrayAllocator>
struct BSTTupleBGSMod_Attachment_ModUcharArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1409f25b0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleBGSMod_Attachment_ModUcharArrayScrap::FUN_1409f25b0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1409f25b0

// @f4 0x1409f25e0
namespace f4m_1409f25e0 {
struct BuildABot_ModTreeNode;  // BuildABot::ModTreeNode
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BuildABot::ModTreeNode*, BSTArrayHeapAllocator>
struct BuildABot_ModTreeNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1409f25e0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BuildABot_ModTreeNodePtrArray::FUN_1409f25e0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1409f25e0

// @f4 0x1409f2620
namespace f4m_1409f2620 {
struct BGSMod_Attachment_Mod;  // BGSMod::Attachment::Mod
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSMod::Attachment::Mod*, BSTArrayHeapAllocator>
struct BGSMod_Attachment_ModPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1409f2620();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSMod_Attachment_ModPtrArray::FUN_1409f2620()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1409f2620

// @f4 0x1409f2660
namespace f4m_1409f2660 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1409f2660();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1409f2660()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1409f2660

// @f4 0x1409f2690
namespace f4m_1409f2690 {
struct BSTTupleBGSMod_Attachment_ModUchar;  // BSTTuple<BGSMod::Attachment::Mod*,uchar>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<BGSMod::Attachment::Mod*,uchar>, BSTArrayHeapAllocator>
struct BSTTupleBGSMod_Attachment_ModUcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1409f2690();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleBGSMod_Attachment_ModUcharArray::FUN_1409f2690()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1409f2690

// @f4 0x1409f2740
namespace f4m_1409f2740 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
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
void FUN_141b13890(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    FUN_141b138c0(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void FUN_1409f2740(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    FUN_141b13890(arena);
}
}   // namespace f4m_1409f2740

// @f4 0x1409f2860
namespace f4m_1409f2860 {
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
void FUN_141b13890(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    FUN_141b138c0(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void FUN_1409f2860(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    FUN_141b13890(arena);
}
}   // namespace f4m_1409f2860

// @f4 0x1409f2980
namespace f4m_1409f2980 {
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct RefObj_1409f2980 {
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

struct Item_1409f2980 {
    RefObj_1409f2980* ptr;

    ~Item_1409f2980() {
        if (ptr) {
            ptr->DecRef();
        }
    }
};

struct Page_1409f2980 {
    Item_1409f2980 items[32];
    Page_1409f2980* next;
};

struct ChunkQueue_1409f2980 {
    uint64_t unk00;
    Page_1409f2980* head;
    Page_1409f2980** tailNext;
    Page_1409f2980* tail;
    Page_1409f2980* freeList;
    Item_1409f2980* headPtr;
    Item_1409f2980* curItem;
    uint32_t count;

    void PopFrontPage(Page_1409f2980* cur, Page_1409f2980* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        FUN_141b138c0(this, cur);
        head = next;
    }

    ~ChunkQueue_1409f2980();
};

// Releases remaining smart-pointer items and frees active and free-list pages.
// src: reasoned name
ChunkQueue_1409f2980::~ChunkQueue_1409f2980() {
    while (count != 0) {
        curItem->~Item_1409f2980();
        Page_1409f2980* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_1409f2980* next = freeList->next;
        FUN_141b138c0(this, freeList);
        freeList = next;
    }
    FUN_141b13890(this);
}
}   // namespace f4m_1409f2980

// @f4 0x1409f2ab0
namespace f4m_1409f2ab0 {
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct RefObj_1409f2ab0 {
    virtual void Unused() {}
    virtual void ReleaseThis() = 0;
    long refCount;
    uint32_t DecRef() {
        uint32_t r = (uint32_t)_InterlockedDecrement(&refCount);
        if (r == 0) ReleaseThis();
        return r;
    }
};
struct SmartPtr_1409f2ab0 {
    RefObj_1409f2ab0* ptr;
    ~SmartPtr_1409f2ab0() {
        if (ptr) ptr->DecRef();
    }
};
struct Page_1409f2ab0 { SmartPtr_1409f2ab0 items[32]; Page_1409f2ab0* next; };
struct ChunkQueue_1409f2ab0 {
    uint64_t unk00; Page_1409f2ab0* head; Page_1409f2ab0** tailNext; Page_1409f2ab0* tail;
    Page_1409f2ab0* freeList; SmartPtr_1409f2ab0* headPtr; SmartPtr_1409f2ab0* curItem; uint32_t count;
    void PopFront() {
        Page_1409f2ab0* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        FUN_141b138c0(this, head);
        head = next;
    }
    ~ChunkQueue_1409f2ab0();
};

// Releases remaining smart pointers and frees active and free-list pages.
// src: reasoned name
ChunkQueue_1409f2ab0::~ChunkQueue_1409f2ab0() {
    while (count != 0) { curItem->~SmartPtr_1409f2ab0(); ++curItem; if (curItem >= &head->items[32]) PopFront(); --count; }
    while (head != NULL) { PopFront(); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page_1409f2ab0* next = freeList->next; FUN_141b138c0(this, freeList); freeList = next; }
    FUN_141b13890(this);
}
}   // namespace f4m_1409f2ab0

// @f4 0x1409f2c20
namespace f4m_1409f2c20 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_1409f5800(void* key, void* val);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_1409f2c20(uint8_t* self) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                FUN_1409f5800(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(*reinterpret_cast<void**>(self + 0x20));
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 4) = 0;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
}
}   // namespace f4m_1409f2c20

// @f4 0x1409f2ce0
namespace f4m_1409f2ce0 {
struct MemoryManager;
struct TableEntry
{
    void* key;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t state;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    TableEntry* chainEnd;
    void* allocator;
    TableEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1409f5810(TableEntry* entry, void** key);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

void FUN_1409f2ce0(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry)
    {
        for (uint32_t remaining = table->capacity; remaining; ++entry)
        {
            --remaining;
            if (entry->next)
            {
                FUN_1409f5810(entry, &entry->key);
                entry->next = 0;
            }
        }

        TableEntry* allocation = table->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, allocation, false);

        table->capacity = 0;
        table->freeCount = 0;
        table->entries = 0;
        table->lastFreeIndex = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFreeIndex = 0;
    }
}
}   // namespace f4m_1409f2ce0

// @f4 0x1409f2da0
namespace f4m_1409f2da0 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void FUN_1409f5820(Entry* entry, Entry* source);
void FUN_141b0f450(void* heap, void* guard);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void FUN_1409f2da0(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    FUN_1409f5820(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace f4m_1409f2da0

// @f4 0x1409f2e60
namespace f4m_1409f2e60 {
struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object2
{
    Object3* m0;
    void* m8;
};

struct Object
{
    uint8_t pad0[0x4];
    int m4;
    uint8_t pad8[0x4];
    int mc;
    uint8_t pad10[0x10];
    void* m20;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1409f5830(void*, void*);
void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, int);

void FUN_1409f2e60(Object* apArg1)
{
    Object2* pTable = (Object2*)apArg1->m20;
    void* zero = nullptr;
    if (pTable != nullptr)
    {
        uint32_t count = (uint32_t)apArg1->m4;
        if (count != 0)
        {
            do
            {
                --count;
                if (pTable->m8 != zero)
                {
                    FUN_1409f5830(pTable, pTable);
                    Object3* value = pTable->m0;
                    pTable->m8 = zero;
                    if (value != nullptr)
                    {
                        long refCount = _InterlockedDecrement((long*)&value->m8);
                        if (refCount == 0)
                        {
                            value->vf1();
                        }
                    }
                }
                pTable = (Object2*)((uint8_t*)pTable + 0x10);
            } while (count != 0);
        }
        Object2* block = (Object2*)apArg1->m20;
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, block, 0);
        *(void**)((uint8_t*)apArg1 + 4) = zero;
        apArg1->m20 = zero;
        apArg1->mc = 0;
        return;
    }
    *(void**)((uint8_t*)apArg1 + 4) = zero;
    apArg1->mc = 0;
}
}   // namespace f4m_1409f2e60
