// src/f4staging/f4blk_140780000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <atomic>
#include <intrin.h>

// @f4 0x1407820f0
namespace f4m_1407820f0 {
// BSTArrayBase::SetAllocSize  // src: PDB 1.10.155
void FUN_141b10f40(BSTArrayBase* base, void* functor, uint32_t capacity, uint32_t minCount, uint32_t itemSize);

// Reverse<BSFastNavmeshTriLocation,BSScrapArrayAllocator>  // src: PDB 1.10.155
void FUN_1407828c0(void* array);
// Reverse<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator>  // src: PDB 1.10.155
void FUN_140782860(void* array);
// BSTArray<BSFastNavmeshTriLocation,BSScrapArrayAllocator>::Add  // src: PDB 1.10.155
void FUN_140783c10(void* array, const void* value);

// `vftable' of BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
extern const unsigned char DAT_142c49db8[];
// `vftable' of BSTArrayBase::IAllocatorFunctor  // src: PDB 1.10.155
extern const unsigned char DAT_142c496c8[];

struct ScrapHeap;  // src: PDB 1.10.155

// BSTArray<BSFastNavmeshTriLocation,BSScrapArrayAllocator> : BSScrapArrayAllocator, BSTArrayBase  // src: PDB 1.10.155
struct TriLocationArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// BSTArray<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator> : BSScrapArrayAllocator, BSTArrayBase  // src: PDB 1.10.155
struct EdgeHandleArray : BSScrapArrayAllocator, BSTArrayBase
{
};

struct BSNavmesh;  // src: PDB 1.10.155

// BSFastNavmeshTriHandle  // src: PDB 1.10.155
struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

// BSFastNavmeshTriLocation  // src: PDB 1.10.155
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Location;
};

// BSFastNavmeshEdgeHandle  // src: PDB 1.10.155
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    int32_t iEdgeIndex;
};

// AStarNode<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandle>  // src: PDB 1.10.155
struct AStarNode
{
    float fCost;
    float fHeuristic;
    BSFastNavmeshTriLocation NodeData;
    BSFastNavmeshEdgeHandle ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapArrayFunctor
{
    const void* vftable;
    BSScrapArrayAllocator* allocator;
};

// AStarSearch<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandle,3>::GetPathToNode<BSScrapArrayAllocator>  // src: PDB 1.10.155
void FUN_1407820f0(void*, const AStarNode* apFinalNode, TriLocationArray* arReturnArray, EdgeHandleArray* arReturnLinkArray)
{
    if (apFinalNode != nullptr)
    {
        const AStarNode* pNode = apFinalNode;

        if (arReturnArray->data != nullptr)
            arReturnArray->size = 0;
        if (arReturnLinkArray->data != nullptr)
            arReturnLinkArray->size = 0;

        uint32_t needed = arReturnArray->size + 0x20;
        if (needed > arReturnArray->capacity)
        {
            ScrapArrayFunctor functor;
            functor.vftable = DAT_142c49db8;
            functor.allocator = arReturnArray;
            FUN_141b10f40(arReturnArray, &functor, arReturnArray->capacity, needed, 0x20);
        }

        needed = arReturnLinkArray->size + 0x20;
        if (needed > arReturnLinkArray->capacity)
        {
            ScrapArrayFunctor functor;
            functor.vftable = DAT_142c49db8;
            functor.allocator = arReturnLinkArray;
            FUN_141b10f40(arReturnLinkArray, &functor, arReturnLinkArray->capacity, needed, 0x18);
        }

        if (pNode->pParentAStarNode != nullptr)
        {
            do
            {
                ScrapArrayFunctor locationFunctor;
                ScrapArrayFunctor linkFunctor;

                locationFunctor.vftable = DAT_142c49db8;
                locationFunctor.allocator = arReturnArray;
                uint32_t locationIndex = arReturnArray->AddUninitialized(
                    *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&locationFunctor),
                    arReturnArray->capacity, sizeof(BSFastNavmeshTriLocation));
                locationFunctor.vftable = DAT_142c496c8;
                if (locationIndex != 0xFFFFFFFF)
                {
                    BSFastNavmeshTriLocation* pLocation =
                        (BSFastNavmeshTriLocation*)arReturnArray->data + locationIndex;
                    if (pLocation != nullptr)
                    {
                        pLocation->pNavMesh = pNode->NodeData.pNavMesh;
                        pLocation->usTriangle = pNode->NodeData.usTriangle;
                        pLocation->Location.x = pNode->NodeData.Location.x;
                        pLocation->Location.y = pNode->NodeData.Location.y;
                        pLocation->Location.z = pNode->NodeData.Location.z;
                    }
                }

                linkFunctor.vftable = DAT_142c49db8;
                linkFunctor.allocator = arReturnLinkArray;
                uint32_t linkIndex = arReturnLinkArray->AddUninitialized(
                    *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&linkFunctor),
                    arReturnLinkArray->capacity, sizeof(BSFastNavmeshEdgeHandle));
                linkFunctor.vftable = DAT_142c496c8;
                if (linkIndex != 0xFFFFFFFF)
                {
                    BSFastNavmeshEdgeHandle* pLink =
                        (BSFastNavmeshEdgeHandle*)arReturnLinkArray->data + linkIndex;
                    if (pLink != nullptr)
                    {
                        pLink->pNavMesh = pNode->ParentLink.pNavMesh;
                        pLink->usTriangle = pNode->ParentLink.usTriangle;
                        pLink->iEdgeIndex = pNode->ParentLink.iEdgeIndex;
                    }
                }

                pNode = pNode->pParentAStarNode;
            } while (pNode->pParentAStarNode != nullptr);
        }

        FUN_140783c10(arReturnArray, &pNode->NodeData);
        FUN_1407828c0(arReturnArray);
        FUN_140782860(arReturnLinkArray);
    }
}
}   // namespace f4m_1407820f0

// @f4 0x1407822d0
namespace f4m_1407822d0 {
typedef unsigned __int64 Key;
typedef unsigned __int64 Value;
struct TreeEntry {
  Key key;
  Value value;
  TreeEntry() {}
  TreeEntry(const TreeEntry &rhs) : key(rhs.key), value(rhs.value) {}
};
struct Promotion;
struct TreePage {
  void putEntry(unsigned index, const Promotion &p);
  TreeEntry records[84];
  TreePage *children[85];
  unsigned count;
};
struct Tree;
struct Promotion {
  TreeEntry entry;
  TreePage *right;
  Promotion() : right(0) {}
};
struct InsertResult {
  TreeEntry *record;
  unsigned added;
};
extern void FUN_1407841d0(Promotion *, TreePage *, unsigned);
extern void FUN_140784f80(TreePage *, unsigned, TreePage *, unsigned, unsigned);
extern TreePage *FUN_140785020(Tree *);
inline void TreePage::putEntry(unsigned index, const Promotion &p) {
  new (records + index) TreeEntry(p.entry);
  children[index + 1] = p.right;
}
extern void FUN_1407856d0(TreePage *, unsigned, unsigned);
// src: the key length, paired records, child array, and median split.
bool FUN_1407822d0(Tree *tree, TreePage *page, unsigned &split,
                   Promotion &promoted, const Key &key, const Value &value,
                   InsertResult &result, bool unique) {
  unsigned index = 0;
  unsigned count = page->count;
  unsigned first = 0, last = count;
  if (count) {
    do {
      unsigned mid = (first + last) / 2;
      if (key <= page->records[mid].key)
        last = mid;
      else
        first = mid + 1;
    } while (first < last);
    if (last < count && page->records[last].key == key) {
      result.added = 0;
      if (!unique) {
        page->records[last].value = value;
        return true;
      }
      return false;
    }
  }
  Promotion next;
  if (page->children[last]) {
    bool success = FUN_1407822d0(tree, page->children[last], split, next, key,
                                 value, result, unique);
    if (!split)
      return success;
  } else {
    next.entry.key = key;
    next.entry.value = value;
    split = 1;
  }
  if (count < 84) {
    FUN_1407856d0(page, last, count);
    page->putEntry(last, next);
    page->count = count + 1;
    split = 0;
  } else {
    TreePage *right = FUN_140785020(tree);
    if (last < 42) {
      FUN_1407841d0(&promoted, page, 41);
      FUN_1407856d0(page, last, 41);
      page->putEntry(last, next);
      memcpy_s(right->records, 42 * sizeof(TreeEntry), page->records + 42,
               42 * sizeof(TreeEntry));
      memcpy_s(right->children + 1, 42 * sizeof(TreePage *),
               page->children + 43, 42 * sizeof(TreePage *));
    } else {
      unsigned distance = last - 42;
      if (distance) {
        FUN_1407841d0(&promoted, page, 42);
        FUN_140784f80(right, 0, page, 43, distance - 1);
        right->putEntry(distance - 1, next);
        index = distance;
      } else
        promoted = next;
      if (index < 42)
        FUN_140784f80(right, index, page, 42 + index, 42 - index);
    }
    page->count = 42;
    right->count = 42;
    right->children[0] = promoted.right;
    promoted.right = right;
  }
  return true;
}
}   // namespace f4m_1407822d0

// @f4 0x140782600
namespace f4m_140782600 {
struct Block {
    void* word0;
    void* word8;
    char pad10[0x530];
    Block* next;
    void* word548;
    char pad550[0x298];
    int state;
};

struct Pool {
    int total;
    int used;
    void* field_8;
    Block* freeList;
};

struct Result {
    void* first;
    void* second;
    void* third;
};

struct Item {
    void* value;
    int count;
};

bool FUN_1407822d0(Pool* pool, Block* base, int* count, Result* result, void* first, void* second, Item* item, bool flag);
Block* FUN_141b13790(Pool* pool, int size);

// Runs a lookup; when it reports new content, takes a block from the free list or allocates one, fills it and stores it in the slot.
bool FUN_140782600(Pool* pool, Block** slot, void* first, void* second, void* value, bool flag)
{
    Block* base = *slot;
    Result result;
    result.third = 0;
    int count = 0;
    Item item;
    item.value = value;
    item.count = 1;
    bool found = FUN_1407822d0(pool, base, &count, &result, first, second, &item, flag);
    if (count != 0) {
        Block* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = FUN_141b13790(pool, 0x800);
            pool->used += 0x54;
        }
        block->state = 1;
        block->next = base;
        block->word0 = result.first;
        block->word8 = result.second;
        block->word548 = result.third;
        *slot = block;
    }
    pool->total += item.count;
    return found;
}
}   // namespace f4m_140782600

// @f4 0x1407826f0
namespace f4m_1407826f0 {
struct FUN_1407826f0_Block {
    uint8_t data[0x540];
    FUN_1407826f0_Block* next;
    uint8_t reserved[0x2a0];
    uint32_t count;
};

struct FUN_1407826f0_Pool {
    uint32_t reserved;
    uint32_t total;
    FUN_1407826f0_Block* current;
    FUN_1407826f0_Block* freeList;
};

FUN_1407826f0_Block* FUN_141b13790(FUN_1407826f0_Pool* pool, uint32_t size);
void FUN_140782600(FUN_1407826f0_Pool* pool, FUN_1407826f0_Block** current, void* first, void* second, void* third, bool flag);

// Makes sure the pool has a current block (reusing a free one or allocating a new one), then forwards the request.
void FUN_1407826f0(FUN_1407826f0_Pool* pool, void* first, void* second, void* third, bool flag)
{
    if (!pool->current) {
        FUN_1407826f0_Block* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = FUN_141b13790(pool, 0x800);
            pool->total += 0x54;
        }
        block->count = 0;
        pool->current = block;
        block->next = 0;
    }
    FUN_140782600(pool, &pool->current, first, second, third, flag);
}
}   // namespace f4m_1407826f0

// @f4 0x1407827a0
namespace f4m_1407827a0 {
// A holder with a pointer array at +0x08 (BSTArray<T*> layout).
struct PointerArrayHolder_1407827a0 {
    void* header;
    BSTArrayHeapAllocator items;
    BSTArrayBase count;

    bool FUN_1407827a0(void* const& item);
};

// src: reasoned name (linear search of the pointer array, true when found)
bool PointerArrayHolder_1407827a0::FUN_1407827a0(void* const& item)
{
    uint32_t size = count.size;
    int32_t index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i) {
        if (static_cast<void**>(items.data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1407827a0

// @f4 0x140782800
namespace f4m_140782800 {
// A holder with a pointer array at +0x08 (BSTArray<T*> layout).
struct PointerArrayHolder_140782800 {
    void* header;
    BSTArrayHeapAllocator items;
    BSTArrayBase count;

    bool FUN_140782800(void* const& item);
};

// src: reasoned name (linear search of the pointer array, true when found)
bool PointerArrayHolder_140782800::FUN_140782800(void* const& item)
{
    uint32_t size = count.size;
    int32_t index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i) {
        if (static_cast<void**>(items.data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140782800

// @f4 0x140782860
namespace f4m_140782860 {
struct Element
{
    uint8_t unknown000[0x18];
};

struct Object
{
    uint8_t unknown000[0x8];
    Element* elements;
    uint8_t unknown010[0x8];
    uint32_t count;
};

void FUN_141b11260(Element* first, Element* second, Element* result, uint32_t size);

void FUN_140782860(Object* object)
{
    uint32_t count = object->count;
    if (count <= 1)
        return;
    Element result;
    uint32_t low = 0;
    uint32_t high = count - 1;
    for (; low < high; ++low, --high)
        FUN_141b11260(&object->elements[low], &object->elements[high], &result, sizeof(Element));
}
}   // namespace f4m_140782860

// @f4 0x1407828c0
namespace f4m_1407828c0 {
extern "C" void FUN_141b11260(void* dest, void* src, void* tmp, uint32_t size);

struct Cls_1407828c0 {
    uint8_t unk00[8];
    uint8_t* data;
    uint8_t unk10[8];
    uint32_t count;
};

extern "C" void FUN_1407828c0(Cls_1407828c0* self)
{
    uint32_t n = self->count;
    if (n <= 1) {
        return;
    }
    uint32_t i = 0;
    uint32_t remaining = n - 1;
    if (remaining == 0) {
        return;
    }
    uint8_t tmp[0x20];
    do {
        uint8_t* dest = self->data + (static_cast<uint64_t>(i) << 5);
        uint8_t* src = self->data + (static_cast<uint64_t>(remaining) << 5);
        FUN_141b11260(dest, src, tmp, 0x20);
        ++i;
        --remaining;
    } while (i < remaining);
}
}   // namespace f4m_1407828c0

// @f4 0x140782920
namespace f4m_140782920 {
struct BTreeEntry
{
    unsigned __int64 First;
    unsigned __int64 Second;
};

struct BTreeNode_140782920
{
    BTreeEntry Entries[84];
    BTreeNode_140782920* pNodes[85];
    unsigned int uiUsedEntries;

    bool Search(const unsigned __int64& arKey, unsigned __int64** out);
};

// src: PC_PDB_2019 0x140782920
bool BTreeNode_140782920::Search(const unsigned __int64& arKey, unsigned __int64** out)
{
    const unsigned __int64* key = &arKey;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    BTreeNode_140782920* node = this;
    unsigned int count;
    unsigned int low;
    unsigned int high;
    unsigned int middle;
    unsigned __int64 searchKey;

    do
    {
        count = node->uiUsedEntries;
        low = 0;
        high = count;
        if (count != 0)
        {
            searchKey = *key;
            do
            {
                middle = (low + high) >> 1;
                if (searchKey <= node->Entries[middle].First)
                    high = middle;
                else
                    low = middle + 1;
            } while (low < high);

            if (high < count && node->Entries[high].First == searchKey)
            {
                **out = node->Entries[high].Second;
                return true;
            }
        }
        node = node->pNodes[high];
    } while (node != nullptr);

    return false;
}
}   // namespace f4m_140782920

// @f4 0x1407829c0
namespace f4m_1407829c0 {
struct TargetObj {
    unsigned char pad000[0x110];
    void*        field_110;
    int64_t      field_118;
    unsigned char pad120[0x8];
    int64_t      field_128;
    int64_t      field_130;
    unsigned char pad138[0x28];
    bool         field_160;
};

bool   FUN_1424a4370(TargetObj*, void*, void*, bool);
void   FUN_140784390(TargetObj*);
bool   FUN_140784410(TargetObj*);
int64_t FUN_141b158f0();
void   FUN_1407820f0(TargetObj*, void*, void*, void*);

bool FUN_1407829c0(TargetObj* self, void* a2, void* a3, bool a4)
{
    bool flag = a4;
    self->field_160 = FUN_1424a4370(self, a2, a3, a4);
    FUN_140784390(self);

    bool ok = false;
    void* p = nullptr;
    for (;;)
    {
        if (self->field_118 == 0) break;
        if (self->field_130 != 0 && FUN_141b158f0() - self->field_128 > self->field_130) break;
        if (!FUN_140784410(self)) continue;
        p = self->field_110;
        if (p == 0) break;
        flag = true;
        ok = true;
        break;
    }

    if (ok)
    {
        // the successful path has already set the return flag
    }
    else if (flag)
    {
        p = self->field_110;
        flag = false;
    }
    else
    {
        return false;
    }

    if (p != 0 && self->field_118 == 0)
        FUN_1407820f0(self, p, a2, a3);
    return flag;
}
}   // namespace f4m_1407829c0

// @f4 0x140782aa0
namespace f4m_140782aa0 {
struct Arg;
void FUN_1407826f0(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void FUN_140782aa0(Arg* a, Arg* b, Arg* c, Arg* d)
{
    FUN_1407826f0(a, b, c, d, false);
}
}   // namespace f4m_140782aa0

// @f4 0x140782b40
namespace f4m_140782b40 {
extern "C" {
    void FUN_142936d38(void* dest, void* src, size_t count);
}









void* FUN_140782b40(void* self) {
    struct Target {
        float first_float;
        uint64_t unk_field_1;
        uint64_t unk_field_2;
        uint64_t unk_field_3;
        uint64_t unk_field_4;
        uint64_t unk_field_5;
        uint64_t unk_field_6;
        uint64_t unk_field_7;
        uint64_t unk_field_8;
        uint64_t unk_field_9;
        uint64_t unk_field_10;
        uint64_t unk_field_11;
        uint64_t unk_field_12;
        uint64_t unk_field_13;
        uint64_t unk_field_14;
        uint64_t unk_field_15;
        uint64_t unk_field_16;
        uint64_t unk_field_17;
        uint64_t unk_field_18;
        uint64_t unk_field_19;
        uint64_t unk_field_20;
    };

    Target* target = (Target*)self;
    target->first_float = -1.0f;
    
    FUN_142936d38((uint8_t*)self + 8, nullptr, 0xa0);

    return self;
}
}   // namespace f4m_140782b40

// @f4 0x140782b70
namespace f4m_140782b70 {
struct BSTArrayBase_FUN_141b10d00 : BSTArrayBase { BSTArrayBase_FUN_141b10d00() throw(); };
struct BSFastNavmeshTriLocation;
struct BSFastNavmeshEdgeHandle;

class BSTObjectArenaHeapAlloc
{
public:
    void* Allocate(uint32_t size) const;
};

// AStarNodeHeap<..., 512>
struct NodeHeapType
{
    NodeHeapType() : pHead(0), pSelf(this), p2(0), p3(0), p4(0), p5(0), n(0) {}
    void* pHead;
    void* pSelf;
    void* p2;
    void* p3;
    void* p4;
    void* p5;
    uint32_t n;
    char pad[12];
};

struct ArenaBlock
{
    char pad[0x540];
    void* head;
    char pad2[0x7e8 - 0x548];
    uint32_t count;
};

// BSTBTree<unsigned __int64, AStarNode*, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>
struct NodeMapType : public BSTObjectArenaHeapAlloc
{
    NodeMapType() : size(0), cap(0x54), pRoot(0), pFree(0)
    {
        ArenaBlock* block = (ArenaBlock*)Allocate(0x800);
        block->count = 0;
        block->head = 0;
        pRoot = block;
    }
    uint32_t size;
    uint32_t cap;
    void* pRoot;
    void* pFree;
};

struct SearchQueueType
{
    SearchQueueType() : best(-1.0f) { memset(data, 0, sizeof(data)); }
    float best;
    char pad[4];
    char data[0xa0];
};

class AStarSearchBase
{
public:
    AStarSearchBase() : state(0) {}
    uint32_t state;
};

struct SmallArrayType
{
    SmallArrayType() throw() : smallCap(0x80000000) {}
    uint32_t smallCap;
    char pad13c[0x1c];
    BSTArrayBase_FUN_141b10d00 arr;
    uint32_t pad15c;
};

template <class L, class E, int N>
class AStarSearch : public AStarSearchBase
{
public:
    AStarSearch() throw();
    virtual ~AStarSearch();

    NodeHeapType NodeHeap;                  // 0x10
    NodeMapType AStarNodeMap;               // 0x50
    SearchQueueType SearchQueue;            // 0x68
    void* pBestNodeSoFar;                   // 0x110
    void* pLastSearchedNode;                // 0x118
    void* pStartAStarNode;                  // 0x120
    void* timer0;                           // 0x128
    void* timer1;                           // 0x130
    SmallArrayType ConnectedNodes;          // 0x138
    bool bIsRunningInTasklet;               // 0x160
};

// src: PC_PDB_2019 0x140782b70
template <>
AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::AStarSearch() throw()
    : pBestNodeSoFar(0), pLastSearchedNode(0), pStartAStarNode(0), timer0(0), timer1(0)
{
    bIsRunningInTasklet = false;
}
}   // namespace f4m_140782b70

// @f4 0x140782c50
namespace f4m_140782c50 {
void FUN_141b10d00(void*);

void* FUN_140782c50(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace f4m_140782c50

// @f4 0x140782c80
namespace f4m_140782c80 {
void FUN_141b10d00(void*);

void* FUN_140782c80(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x48);
    return apArg1;
}
}   // namespace f4m_140782c80

// @f4 0x140782cd0
namespace f4m_140782cd0 {
// Sets up a block pool holding 84 entries per block, takes its first block and resets it.

struct PoolBlock_140782cd0
{
    void* entries[168];
    PoolBlock_140782cd0* next;
    void* entryOwners[84];
    unsigned int count;
};

struct BlockPool;

PoolBlock_140782cd0* FUN_141b13790(BlockPool* pool, unsigned int size);

struct BlockPool
{
    unsigned int used;
    unsigned int entriesPerBlock;
    PoolBlock_140782cd0* current;
    void* spare;

    void Init(unsigned int perBlock)
    {
        entriesPerBlock = perBlock;
        used = 0;
        current = 0;
        spare = 0;
        PoolBlock_140782cd0* block = FUN_141b13790(this, 0x800);
        block->count = 0;
        block->next = 0;
        current = block;
    }
};

struct PoolOwner_140782cd0
{
    void* header;
    BlockPool pool;
};

PoolOwner_140782cd0* FUN_140782cd0(PoolOwner_140782cd0* self)
{
    self->pool.Init(0x54);
    return self;
}
}   // namespace f4m_140782cd0

// @f4 0x140782d30
namespace f4m_140782d30 {
struct PooledBlockHeader {
    char data[0x540];
    void* next;
    char reserved[0x7e8 - 0x548];
    uint32_t count;
};

struct PooledBlockList {
    uint32_t used;
    uint32_t tag;
    PooledBlockHeader* head;
    void* tail;
};

PooledBlockHeader* FUN_141b13790(PooledBlockList* list, uint32_t size);

// Initializes an empty block list and allocates its first block.  src: reasoned name
PooledBlockList* FUN_140782d30(PooledBlockList* list)
{
    list->used = 0;
    list->head = 0;
    list->tail = 0;
    list->tag = 0x54;
    PooledBlockHeader* block = FUN_141b13790(list, 0x800);
    block->count = 0;
    block->next = 0;
    list->head = block;
    return list;
}
}   // namespace f4m_140782d30

// @f4 0x140782d80
namespace f4m_140782d80 {
// Sets up a block pool holding 84 entries per block, takes its first block and resets it.

struct PoolBlock_140782d80
{
    void* entries[168];
    PoolBlock_140782d80* next;
    void* entryOwners[84];
    unsigned int count;
};

struct BlockPool;

PoolBlock_140782d80* FUN_141b13790(BlockPool* pool, unsigned int size);

struct BlockPool
{
    unsigned int used;
    unsigned int entriesPerBlock;
    PoolBlock_140782d80* current;
    void* spare;

    void Init(unsigned int perBlock)
    {
        entriesPerBlock = perBlock;
        used = 0;
        current = 0;
        spare = 0;
        PoolBlock_140782d80* block = FUN_141b13790(this, 0x800);
        block->count = 0;
        block->next = 0;
        current = block;
    }
};

struct PoolOwner_140782d80
{
    void* header;
    BlockPool pool;
};

PoolOwner_140782d80* FUN_140782d80(PoolOwner_140782d80* self)
{
    self->pool.Init(0x54);
    return self;
}
}   // namespace f4m_140782d80

// @f4 0x140782e00
namespace f4m_140782e00 {
void FUN_141b10d00(void*);

void* FUN_140782e00(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace f4m_140782e00

// @f4 0x140782e30
namespace f4m_140782e30 {
void FUN_141b10d00(void*);

void* FUN_140782e30(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x48);
    return apArg1;
}
}   // namespace f4m_140782e30

// @f4 0x140782f30
namespace f4m_140782f30 {
// Constructs the array base.  src: reasoned name
extern "C" void* FUN_141b10d00(void* aBase);

// The object being constructed.  src: reasoned name
struct Owner
{
    unsigned int m_uFlags;          // 0x00
    char pad004[0x44];
    BSTArrayBase m_base;            // 0x48
    void* m_p50;                    // 0x50
};

// Constructs the object.  src: reasoned name
Owner* FUN_140782f30(Owner* self)
{
    self->m_uFlags = 0x80000000;
    FUN_141b10d00(&self->m_base);
    memset(&self->m_p50, 0, sizeof(self->m_p50));
    return self;
}
}   // namespace f4m_140782f30

// @f4 0x140782fb0
namespace f4m_140782fb0 {
// src: PC_PDB_2019 0x140782fb0
class BSNavmeshInfo;
template <class T> class BSScrapArray { public: char data[0x20]; };

class BSNavmeshArrayLock
{
public:
    BSNavmeshArrayLock(const BSScrapArray<const BSNavmeshInfo*>& arNavmeshes);
    char data[0x110];
};

class NavmeshSearchTriangleFlagFilter
{
public:
    NavmeshSearchTriangleFlagFilter(float afA, float afB, bool ab0, bool ab1, bool ab2, bool ab3, float afC, float afD, bool abLarge);
    char data[0x60];
};

struct Setting_140782fb0
{
    float GetFloat() const { return fValue; }
    float fValue;
};
extern Setting_140782fb0 DAT_1438a6ab8;
extern Setting_140782fb0 DAT_1438a6ad0;

class BSPathingObject
{
public:
    virtual ~BSPathingObject();
    volatile long iRefCount;   // +0x08
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& rhs) : pPtr(rhs.pPtr) { if (rhs.pPtr) _InterlockedIncrement(&rhs.pPtr->iRefCount); }
    void CopyFrom(const BSTSmartPointer& rhs) { pPtr = rhs.pPtr; if (rhs.pPtr) _InterlockedIncrement(&rhs.pPtr->iRefCount); }
    T* pPtr;
};

class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    bool GetLargeCreature() const;
    bool GetFlag0() const { return bFlag0; }
    bool GetFlag1() const { return bFlag1; }
    bool GetFlag2() const { return bFlag2; }
    bool GetFlag3() const { return bFlag3; }
    char pad08[0xc8];
    BSTSmartPointer<BSPathingObject> spObject;   // +0xd0
    unsigned int uiPad0 : 2;                     // +0xd8
    unsigned int eMode : 2;
    unsigned int uiRest : 28;
    bool bFlag0 : 1;                             // +0xdc
    bool bFlag1 : 1;
    bool bFlag2 : 1;
    bool bFlag3 : 1;
};

struct NavmeshSearchClosePointFilters
{
    NavmeshSearchClosePointFilters(const BSPathingRequest& arRequest, const BSScrapArray<const BSNavmeshInfo*>& arNavmeshes);
    const BSScrapArray<const BSNavmeshInfo*>* pNavmeshes;    // +0x00
    BSNavmeshArrayLock kLock;                                // +0x08
    NavmeshSearchTriangleFlagFilter kTriangleFilter;         // +0x118
    struct { BSPathingObject* pPtr; } spObjectRaw;            // +0x178
    bool bModeFlag;                                          // +0x180
    bool bField181;                                          // +0x181
};

NavmeshSearchClosePointFilters::NavmeshSearchClosePointFilters(const BSPathingRequest& arRequest, const BSScrapArray<const BSNavmeshInfo*>& arNavmeshes)
    : pNavmeshes(&arNavmeshes),
      kLock(arNavmeshes),
      kTriangleFilter(1.0f, 1.0f, arRequest.GetFlag0(), arRequest.GetFlag1(), arRequest.GetFlag3(), arRequest.GetFlag2(), DAT_1438a6ab8.GetFloat(), DAT_1438a6ad0.GetFloat(), arRequest.GetLargeCreature())
{
    bool bMode = arRequest.eMode != 2;
    ((BSTSmartPointer<BSPathingObject>*)&spObjectRaw)->CopyFrom(arRequest.spObject);
    bModeFlag = bMode;
    bField181 = false;
}
}   // namespace f4m_140782fb0
