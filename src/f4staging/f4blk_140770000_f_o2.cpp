// src/f4staging/f4blk_140770000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <atomic>
#include <stdint.h>
#include <string.h>

// @f4 0x14077f020
namespace f4m_14077f020 {
extern "C" void FUN_14077f080(void* self);
extern "C" bool FUN_14077f100(void* self);
extern "C" int64_t FUN_141b158f0();

struct FUN_14077f020_Struct
{
    uint8_t unk000[0x110];
    void* unk110;
    void* unk118;
    uint8_t unk120[0x8];
    void* unk128;
    void* unk130;
};

extern "C" void* FUN_14077f020(FUN_14077f020_Struct* self)
{
    FUN_14077f080(self);
    for (;;)
    {
        if (self->unk118 == nullptr)
            break;
        if (self->unk130 != nullptr)
        {
            int64_t diff = FUN_141b158f0() - (int64_t)self->unk128;
            if (diff > (int64_t)self->unk130)
                break;
        }
        if (!FUN_14077f100(self))
            continue;
        return self->unk110;
    }
    return nullptr;
}
}   // namespace f4m_14077f020

// @f4 0x14077f080
namespace f4m_14077f080 {
// addr: 0x1407881e0
// src: public PC_PDB_2019 0x1407881e0
// AStarSearch<BSFastNavmeshTriLocation,void *,3>::BuildPathStart

struct AStarNode_1407881e0 {
    char pad00[0x48];
    void* prev;
    AStarNode_1407881e0* next;
};

struct AStarSearch_1407881e0 {
    char pad00[0x70];
    AStarNode_1407881e0* buckets[20];
    AStarNode_1407881e0* current;
    AStarNode_1407881e0* start;
};

void FUN_14077f080(AStarSearch_1407881e0* self) {
    if (self->start) return;
    AStarNode_1407881e0* e = 0;
    AStarNode_1407881e0** p = self->buckets;
    for (unsigned int i = 0; i < 20; ++i, ++p) {
        if (*p) {
            e = *p;
            if ((*p)->next) {
                (*p)->next->prev = p;
                *p = (*p)->next;
            } else {
                *p = 0;
            }
            e->prev = 0;
            e->next = 0;
            break;
        }
    }
    self->start = e;
    self->current = e;
}
}   // namespace f4m_14077f080

// @f4 0x14077f2c0
namespace f4m_14077f2c0 {
extern "C" uint64_t FUN_141b158f0();

struct FUN_14077f2c0_Struct {
    uint8_t unk000[0x128];
    uint64_t unk128;
    uint64_t unk130;
};

extern "C" bool FUN_14077f2c0(FUN_14077f2c0_Struct* self)
{
    if (self->unk130 != 0) {
        uint64_t now = FUN_141b158f0();
        if (static_cast<int64_t>(now - self->unk128) > static_cast<int64_t>(self->unk130)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14077f2c0

// @f4 0x14077f300
namespace f4m_14077f300 {
// FUN_14077f300: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_14077f300 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
};

struct SmallArray_14077f300 {
    void FUN_14077f300(bool a_freeMemory);

    SmallArrayAllocator_14077f300 allocator;  // 00
    BSTArrayBase              base;       // 10
};

void SmallArray_14077f300::FUN_14077f300(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_14077f300

// @f4 0x14077f340
namespace f4m_14077f340 {
struct ParentSpaceNode;  // ParentSpaceNode

// BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>
struct ParentSpaceNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ParentSpaceNodeArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14077f340

// @f4 0x14077f370
namespace f4m_14077f370 {
struct TeleportLink;  // TeleportLink

// BSTArray<TeleportLink, BSTArrayHeapAllocator>
struct TeleportLinkArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TeleportLinkArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14077f370

// @f4 0x14077f3a0
namespace f4m_14077f3a0 {
struct QueueElem_14077f3a0 {
    uint64_t payload[11];
};

struct QueuePage_14077f3a0 {
    QueueElem_14077f3a0 items[512];
    QueuePage_14077f3a0* next;
};

struct PagedQueue_14077f3a0 {
    QueuePage_14077f3a0* headPage;
    QueuePage_14077f3a0** tailNextPtr;
    QueuePage_14077f3a0* tailPage;
    QueuePage_14077f3a0* freePages;
    QueueElem_14077f3a0* writePtr;
    QueueElem_14077f3a0* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_14077f3a0* queue, QueuePage_14077f3a0* page);

inline void PagedQueue_14077f3a0::ReleaseHeadPage(bool freeMem) {
    QueuePage_14077f3a0* next = headPage->next;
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
void ClearPagedQueue_14077f3a0(PagedQueue_14077f3a0* q, bool freeAll) {
    while (q->count != 0) {
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 512) {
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
            QueuePage_14077f3a0* next = q->freePages->next;
            FUN_141b137e0(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_14077f3a0

// @f4 0x14077f4d0
namespace f4m_14077f4d0 {
extern "C" void FUN_14077fa70(void* self);

struct FUN_14077f4d0_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
};

extern "C" void FUN_14077f4d0(FUN_14077f4d0_Struct* self)
{
    uint64_t limit = self->unk00 + 0xB000;
    self->unk28 += 0x58;
    if (self->unk28 >= limit) {
        FUN_14077fa70(self);
    }
    --self->unk30;
}
}   // namespace f4m_14077f4d0

// @f4 0x14077f510
namespace f4m_14077f510 {
extern void FUN_14077d6d0(void* self, void* a2, uint32_t* a3, bool flag);
extern void FUN_141b137e0(void* self, void* node);

void FUN_14077f510(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    FUN_14077d6d0(self, base + 0x8, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x10); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x540);
            FUN_141b137e0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x0) = 0;
}
}   // namespace f4m_14077f510

// @f4 0x14077f570
namespace f4m_14077f570 {
struct F4Pair570
{
    void *first;
    void *second;
};

struct F4Triple570
{
    void *a00;
    void *a08;
    void *a10;
};

struct F4Node570
{
    void *n00;
    void *n08;
    void *n10;
    void *n18;
    void *n20;
    void *n28;
    void *n30;
    void *n38;
    void *n40;
    void *n48;
    void *n50;
};

void *FUN_14077fb20(void *p);

F4Node570 *FUN_14077f570(F4Pair570 *self)
{
    F4Triple570 *src = (F4Triple570 *)self->second;
    F4Node570 *node = (F4Node570 *)FUN_14077fb20(self->first);
    void *zero = 0;
    if (node != 0)
    {
        node->n00 = zero;
        node->n08 = src->a00;
        node->n10 = src->a08;
        void *t = src->a10;
        node->n38 = zero;
        node->n40 = zero;
        node->n48 = zero;
        node->n50 = zero;
        node->n18 = t;
    }
    else
    {
        node = (F4Node570 *)zero;
    }
    return node;
}
}   // namespace f4m_14077f570

// @f4 0x14077f5d0
namespace f4m_14077f5d0 {
// A node of an A* search.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct TeleportNode {
    TeleportNode() : location(0), parent(0), next(0), cost(0), heuristic(0) {}

    void* location;  // src: reasoned
    uint8_t pad08[0x30];
    void* parent;  // src: reasoned
    void* next;  // src: reasoned
    uint64_t cost;  // src: reasoned
    uint64_t heuristic;  // src: reasoned
};

// BSTObjectArena<AStarNode<...>,BSTObjectArenaHeapAlloc,512>: pages of nodes.  src: modding community (Buffout 4 PDB)
class TeleportNodeArena {
public:
    // BSTObjectArena::Reserve  // src: modding community (Buffout 4 PDB)
    void* FUN_14077fb20();
};

// DefaultConstructNodeHelper<...>: builds nodes in an arena.  src: modding community (Buffout 4 PDB)
class TeleportNodeHelper {
public:
    TeleportNode* Create();

    TeleportNodeArena* arena;  // src: reasoned
};

// A new, cleared node.  src: modding community (Buffout 4 PDB, name); body src: reasoned
TeleportNode* TeleportNodeHelper::Create()
{
    void* memory = arena->FUN_14077fb20();
    return memory ? new (memory) TeleportNode : 0;
}
}   // namespace f4m_14077f5d0

// @f4 0x14077f610
namespace f4m_14077f610 {
void FUN_141b137e0(void);

void FUN_14077f610(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        FUN_141b137e0();
        *((int32_t*)((uintptr_t)obj + 4)) -= 0x54;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x10));
        *((int32_t*)((uintptr_t)apArg2 + 0x7e8)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x540)) = value;
        *((void**)((uintptr_t)obj + 0x10)) = apArg2;
    }
}
}   // namespace f4m_14077f610

// @f4 0x14077f690
namespace f4m_14077f690 {
// Look up a key in the teleport-door B-tree and return its associated search node.
// src: PDB 1.10.155 - BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode,TeleportLink>*, AStarSearch<ParentSpaceNode,TeleportLink,1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::GetAtImpl

struct TeleportSearchNode;

struct TeleportBTreeNode
{
    struct Entry
    {
        unsigned __int64 First;
        TeleportSearchNode* Second;
    };

    Entry Entries[84];
    TeleportBTreeNode* pNodes[85];
    unsigned int uiUsedEntries;
};

struct TeleportBTree
{
    void* reserved0;
    TeleportBTreeNode* pRoot;
};

char FUN_14077f690(TeleportBTree* pTree, unsigned __int64* arKey, TeleportSearchNode** arValue)
{
    TeleportBTreeNode* pRoot = pTree->pRoot;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    if (nullptr != pRoot)
    {
        bool found = false;
        for (; 1; ) {
            unsigned long uiUsedEntries = pRoot->uiUsedEntries;
            unsigned long low = 0;
            unsigned int high = uiUsedEntries;
            if (uiUsedEntries != 0)
            {
                unsigned __int64 key = *arKey;
                do
                {
                    unsigned int mid = (high + low) >> 1;
                    if (key <= pRoot->Entries[mid].First)
                        high = mid;
                    else
                        low = mid + 1;
                } while (low < high);

                if (high < uiUsedEntries)
                {
                    if (pRoot->Entries[high].First == key)
                    {
                        *arValue = pRoot->Entries[high].Second;
                        found = true;
                        break;
                    }
                }
            }
            pRoot = pRoot->pNodes[high];
            if (pRoot == nullptr)
                break;
        }
        return found;
    }
    return 0;
}
}   // namespace f4m_14077f690

// @f4 0x14077f790
namespace f4m_14077f790 {
struct Entry
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

void FUN_14077d910(void* object, void* source, void* count, void** results, void* context);

void FUN_14077f790(Entry* object, void* source, void* count, void* context)
{
    void* results[1];
    results[0] = &object->unknown010;
    FUN_14077d910(object, source, count, results, context);
}
}   // namespace f4m_14077f790

// @f4 0x14077f7c0
namespace f4m_14077f7c0 {
struct Entry
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

void FUN_14077d800(void* object, void* source, void* count, void** results, void* context);

void FUN_14077f7c0(Entry* object, void* source, void* count, void* context, void* result)
{
    void* results[2];
    results[0] = &object->unknown010;
    results[1] = context;
    FUN_14077d800(object, source, count, results, result);
}
}   // namespace f4m_14077f7c0

// @f4 0x14077f800
namespace f4m_14077f800 {
// FUN_14077f800: copies a run of slots from one store to another: count entries of the first array (16 bytes each)
// and the matching count of entries of the second array (8 bytes each), from the source index to the destination
// index. The store and its entries are private stand-ins in own words (fields by offset).

struct Slot
{
    uint8_t unknown000[0x10];
};

struct Store
{
    Slot slots[84];
    uint8_t unknown540[0x8];
    uint64_t values[84];
};

void FUN_14077f800(Store* destination, uint32_t destinationIndex, const Store* source, uint32_t sourceIndex,
                   uint32_t count)
{
    if (count)
    {
        memcpy_s(&destination->slots[destinationIndex], count * sizeof(Slot), &source->slots[sourceIndex],
                 count * sizeof(Slot));
        memcpy_s(&destination->values[destinationIndex], count * sizeof(uint64_t), &source->values[sourceIndex],
                 count * sizeof(uint64_t));
    }
}
}   // namespace f4m_14077f800

// @f4 0x14077f8a0
namespace f4m_14077f8a0 {
struct Object
{
    uint8_t unknown000[0x540];
    Object* unknown540;
    uint8_t unknown548[0x2a0];
    uint32_t unknown7e8;
};

struct Container
{
    uint8_t unknown000[4];
    uint32_t unknown004;
    uint8_t unknown008[8];
    Object* unknown010;
};

extern Object* FUN_141b13790(Container* container, uint32_t size);

Object* FUN_14077f8a0(Container* container)
{
    Object* object = container->unknown010;
    if (object != NULL)
    {
        container->unknown010 = object->unknown540;
    }
    else
    {
        Object* allocated = FUN_141b13790(container, 0x800);
        container->unknown004 += 0x54;
        object = allocated;
    }
    object->unknown540 = NULL;
    object->unknown7e8 = 0;
    return object;
}
}   // namespace f4m_14077f8a0

// @f4 0x14077fa70
namespace f4m_14077fa70 {
extern "C" void FUN_141b137e0(void* q, void* blk);
struct Block {
    char data[0xb000];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
};
void FUN_14077fa70(Queue* q, bool freeBlk) {
    Block* h = q->head;
    Block* next = h->next;
    if (h == q->tail) {
        q->tailLink = &q->head;
        q->cur = 0;
        q->first = 0;
        q->tail = 0;
    } else {
        q->first = (char*)next;
    }
    if (freeBlk) {
        FUN_141b137e0(q, h);
        q->head = next;
    } else {
        h->next = q->freeList;
        q->freeList = q->head;
        q->head = next;
    }
}
}   // namespace f4m_14077fa70

// @f4 0x14077fb20
namespace f4m_14077fb20 {
extern "C" void* FUN_141b13790(void*, uint32_t sz);
struct Block {
    char data[0xb000];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* FUN_14077fb20(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0xb000) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)FUN_141b13790(q, 0xb008);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x58;
    return slot;
}
}   // namespace f4m_14077fb20

// @f4 0x14077fbe0
namespace f4m_14077fbe0 {
struct TreeKey_14077fbe0 {
    uint64_t low;
    uint64_t high;
};

struct TreeNode_14077fbe0 {
    TreeKey_14077fbe0 keys[84];
    TreeNode_14077fbe0* children[85];
    uint32_t keyCount;
};

struct TreeSplit_14077fbe0 {
    TreeKey_14077fbe0 key;
    TreeNode_14077fbe0* right;
    TreeSplit_14077fbe0() : right(0) {}
};

struct TreePosition_14077fbe0 {
    uint8_t* slot;
    uint32_t added;
    TreePosition_14077fbe0(uint8_t* where) : slot(where), added(1) {}
};

struct Tree_14077fbe0;
void* FUN_141b13790(Tree_14077fbe0* tree, uint32_t blockSize);
bool FUN_14077dbe0(Tree_14077fbe0* tree, TreeNode_14077fbe0* node, uint32_t& splitNeeded,
                   TreeSplit_14077fbe0& split, const TreeKey_14077fbe0& key, const uint64_t& value,
                   TreePosition_14077fbe0& position, bool replace);

struct Tree_14077fbe0 {
    uint32_t count;
    uint32_t capacity;
    TreeNode_14077fbe0* root;
    TreeNode_14077fbe0* freeList;

    TreeNode_14077fbe0* AllocNode() {
        TreeNode_14077fbe0* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = (TreeNode_14077fbe0*)FUN_141b13790(this, 0x800);
            capacity += 0x54;
        }
        return node;
    }
};

bool FUN_14077fbe0(Tree_14077fbe0* tree, const TreeKey_14077fbe0& key, const uint64_t& value) {
    if (tree->root == 0) {
        TreeNode_14077fbe0* first = tree->AllocNode();
        first->keyCount = 0;
        tree->root = first;
        first->children[0] = 0;
    }
    TreeNode_14077fbe0* oldRoot = tree->root;
    TreeSplit_14077fbe0 split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    TreePosition_14077fbe0 position(&found);
    bool inserted = FUN_14077dbe0(tree, oldRoot, splitNeeded, split, key, value, position, false);
    if (splitNeeded) {
        TreeNode_14077fbe0* newRoot = tree->AllocNode();
        newRoot->keyCount = 1;
        newRoot->children[0] = oldRoot;
        newRoot->keys[0] = split.key;
        newRoot->children[1] = split.right;
        tree->root = newRoot;
    }
    tree->count += position.added;
    return inserted;
}
}   // namespace f4m_14077fbe0

// @f4 0x14077fda0
namespace f4m_14077fda0 {
// Opens a gap at index first in two parallel arrays by shifting [first, last) up one slot.

void FUN_14077fda0(void* owner, unsigned int first, unsigned int last)
{
    struct SlotEntry
    {
        unsigned long long key;
        unsigned long long value;
    };
    struct SlotTable
    {
        SlotEntry entries[84];
        unsigned long long header;
        void* refs[84];
    };

    SlotTable* table = static_cast<SlotTable*>(owner);
    unsigned int count = last - first;
    if (count != 0) {
        memmove_s(table->entries + first + 1, count * sizeof(SlotEntry), table->entries + first, count * sizeof(SlotEntry));
        memmove_s(table->refs + first + 1, count * sizeof(void*), table->refs + first, count * sizeof(void*));
    }
}
}   // namespace f4m_14077fda0

// @f4 0x14077fe20
namespace f4m_14077fe20 {
struct Entry
{
    uint8_t unknown000[0x18];
};

struct Container
{
    Entry* entries;
};

void FUN_141b11260(const Entry* first, const Entry* second, uint8_t* result, uint32_t size);

void FUN_14077fe20(Container* object, uint32_t firstIndex, uint32_t secondIndex)
{
    uint8_t result[0x18];
    FUN_141b11260(&object->entries[firstIndex], &object->entries[secondIndex], result, 0x18);
}
}   // namespace f4m_14077fe20

// @f4 0x14077fe60
namespace f4m_14077fe60 {
struct Entry
{
    uint8_t unknown000[0x18];
};

struct Container
{
    Entry* entries;
};

void FUN_141b11260(const Entry* first, const Entry* second, uint8_t* result, uint32_t size);

void FUN_14077fe60(Container* object, uint32_t firstIndex, uint32_t secondIndex)
{
    uint8_t result[0x18];
    FUN_141b11260(&object->entries[firstIndex], &object->entries[secondIndex], result, 0x18);
}
}   // namespace f4m_14077fe60

// @f4 0x14077fea0
namespace f4m_14077fea0 {
void FUN_141b11260(void* apA, void* apB, void* apBuffer, unsigned int auiSize);

void FUN_14077fea0(void* apA, void* apB)
{
	char acBuffer[24];
	FUN_141b11260(apA, apB, acBuffer, 24);
}
}   // namespace f4m_14077fea0

// @f4 0x14077fec0
namespace f4m_14077fec0 {
void FUN_141b11260(void* apA, void* apB, void* apBuffer, unsigned int auiSize);

void FUN_14077fec0(void* apA, void* apB)
{
	char acBuffer[24];
	FUN_141b11260(apA, apB, acBuffer, 24);
}
}   // namespace f4m_14077fec0

// @f4 0x14077ff40
namespace f4m_14077ff40 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The doors and points of a path that teleports.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class TeleportPath {
public:
    TeleportPath();

    BSTArray doors;
    BSTArray points;
    uint8_t unknown30[0x18];
    bool valid;
};

// src: modding community (Buffout 4 PDB)
TeleportPath::TeleportPath() : valid(false)
{
}
}   // namespace f4m_14077ff40

// @f4 0x14077ff90
namespace f4m_14077ff90 {
extern "C" void FUN_141b10fd0(void* self);
extern "C" void FUN_141b10d00(void* self);
extern "C" void FUN_140780530(void* self, void* src);
extern "C" void FUN_140780690(void* self, void* src);

struct Cls_14077ff90 {
    uint8_t unk00[0x10];
    uint8_t unk10[8];
    uint8_t unk18[0x10];
    uint8_t unk28[8];
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    uint8_t unk48;
};

extern "C" Cls_14077ff90* FUN_14077ff90(Cls_14077ff90* self, Cls_14077ff90* src)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->unk10);
    FUN_141b10fd0(&self->unk18);
    FUN_141b10d00(&self->unk28);
    FUN_140780530(src, self);
    FUN_140780690(&src->unk18, &self->unk18);
    self->unk30 = src->unk30;
    self->unk34 = src->unk34;
    self->unk38 = src->unk38;
    self->unk3c = src->unk3c;
    self->unk40 = src->unk40;
    self->unk44 = src->unk44;
    self->unk48 = src->unk48;
    return self;
}
}   // namespace f4m_14077ff90
