// src/f4staging/f4blk_140780000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <new>
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include <atomic>

// @f4 0x1407861e0
namespace f4m_1407861e0 {
// Reasoned: a 32-bit key: virtual 0x08 in the high half, the given 16 bits in the low half.
class FUN_1407861e0_Object
{
public:
    virtual void     Unk00();
    virtual uint32_t GetHigh(); // 0x08

    uint32_t FUN_1407861e0(uint16_t low);
};

uint32_t FUN_1407861e0_Object::FUN_1407861e0(uint16_t low)
{
    return (GetHigh() << 16) | low;
}
}   // namespace f4m_1407861e0

// @f4 0x140786200
namespace f4m_140786200 {
// The key an entry is found by.
struct EntryKey {
    EntryKey(const EntryKey& other) : id(other.id), kind(other.kind) {}

    uint64_t id;
    uint16_t kind;
};

// What a new entry is made from.
struct EntryData {
    EntryKey key;
    NiPoint3 position;
};

// One entry of the pool.
struct Entry {
    Entry(const EntryData& data) : next(0), key(data.key), position(data.position)
    {
        links[0] = 0;
        links[1] = 0;
        links[2] = 0;
        links[3] = 0;
    }

    Entry* next;
    EntryKey key;
    NiPoint3 position;
    uint32_t unknown24;
    uint64_t unknown28;
    void* links[4];
};

struct EntryPool {
    Entry* FUN_140786200(const EntryData& data);
};

Entry* FUN_140788d60(EntryPool* pool);

// Takes an entry from the pool and fills it from data.
Entry* EntryPool::FUN_140786200(const EntryData& data)
{
    Entry* entry = FUN_140788d60(this);
    return entry ? new (entry) Entry(data) : 0;
}
}   // namespace f4m_140786200

// @f4 0x140786270
namespace f4m_140786270 {
struct Void;  // void
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<void*, BSTArrayHeapAllocator>
struct VoidPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    
};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void AllocateSufficient(VoidPtrArray& array, uint32_t count)
{
    uint32_t needed = array.size + count;
    if (needed > array.capacity) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array);
        FUN_141b10f40(array, allocator, array.capacity, needed, sizeof(Void*));
    }
}
}   // namespace f4m_140786270

// @f4 0x1407862b0
namespace f4m_1407862b0 {
uint64_t FUN_141b10f40(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char DAT_142c4a948[];

void FUN_1407862b0(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    if ((value1 + static_cast<uint32_t>(arg2)) <= value2) {
        return;
    }
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c4a948);
    FUN_141b10f40((arg1 + 16), reinterpret_cast<uintptr_t>(&localState1), value2, (value1 + static_cast<uint32_t>(arg2)), 0x20);
    return;
}
}   // namespace f4m_1407862b0

// @f4 0x140786330
namespace f4m_140786330 {
extern "C" void FUN_141b11260(void* dest, void* src, void* tmp, uint32_t size);

struct Cls_140786330 {
    void* data;
};

extern "C" void FUN_140786330(Cls_140786330* self, uint32_t first, uint32_t last)
{
    if (first >= last) {
        return;
    }
    uint8_t tmp[0x20];
    uint32_t i = first;
    uint32_t j = last;
    do {
        uint8_t* base = static_cast<uint8_t*>(self->data);
        FUN_141b11260(base + (static_cast<uint64_t>(i) << 5), base + (static_cast<uint64_t>(j) << 5), tmp, 0x20);
        ++i;
        --j;
    } while (i < j);
}
}   // namespace f4m_140786330

// @f4 0x140786390
namespace f4m_140786390 {
struct TraversalNode
{
    uint8_t nodeData[0x540];
    TraversalNode* next;
};

struct TraversalState
{
    uint32_t status;
    TraversalNode* root;
    TraversalNode* allocatedNodes;
};

struct TraversalVisitor;

void FUN_1407863f0(TraversalState* state, TraversalNode** root, TraversalVisitor* visitor, bool releaseNodes);
void FUN_141b137e0(TraversalState* state, TraversalNode* node);

void FUN_140786390(TraversalState* state, TraversalVisitor* visitor, bool releaseNodes)
{
    FUN_1407863f0(state, &state->root, visitor, releaseNodes);
    if (releaseNodes)
    {
        TraversalNode* pending = state->allocatedNodes;
        while (pending)
        {
            TraversalNode* node = pending;
            pending = node->next;
            FUN_141b137e0(state, node);
        }
    }
    state->status = 0;
}
}   // namespace f4m_140786390

// @f4 0x1407863f0
namespace f4m_1407863f0 {
struct TreeEntry_1407863f0
{
	uint64_t key;
	uint64_t value;
};

struct TreeNode
{
	TreeEntry_1407863f0 entries[84];
	TreeNode* children[85];   // children[0] doubles as the free-list link
	uint32_t count;
};

struct TreePool_1407863f0
{
	uint32_t unk00;
	uint32_t unk04;
	uint64_t unk08;
	TreeNode* freeList;
};

void FUN_141b137e0(TreePool_1407863f0* pool, TreeNode* node);

void FUN_1407863f0(TreePool_1407863f0* pool, TreeNode** nodePtr, void* context, bool release)
{
	TreeNode* node = *nodePtr;
	if (node)
	{
		uint32_t count = node->count;
		if (count)
		{
			TreeNode** child = node->children;
			do
			{
				FUN_1407863f0(pool, child, context, release);
				++child;
			} while (--count);
			FUN_1407863f0(pool, child, context, release);
		}
		if (release)
		{
			FUN_141b137e0(pool, node);
			pool->unk04 -= 84;
		}
		else
		{
			node->children[0] = pool->freeList;
			node->count = 0;
			pool->freeList = node;
		}
	}
	*nodePtr = 0;
}
}   // namespace f4m_1407863f0

// @f4 0x140786550
namespace f4m_140786550 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
};

class BSNavmesh;
struct BSFastNavmeshTriHandle {
    const BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other)
        : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle) {}
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140786550
void BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>::ConstructItems<const BSFastNavmeshTriLocation&>(
    unsigned aiStartIndex, unsigned aiCount, const BSFastNavmeshTriLocation& aP0)
{
    BSFastNavmeshTriLocation* next = static_cast<BSFastNavmeshTriLocation*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSFastNavmeshTriLocation(aP0);
}
}   // namespace f4m_140786550

// @f4 0x140786690
namespace f4m_140786690 {
struct TimedNode {
    float time;
    char pad[0x2c];
    uint64_t key;
    char pad2[8];
    TimedNode** slot;
    TimedNode* link;
};

struct TimedMap {
    char pad[0x50];
    char table[1];
};

struct Pool;

bool FUN_1407888d0(void* table, uint64_t* key, TimedNode** out);
TimedNode* FUN_140788750(Pool* pool);
void FUN_140788ea0(void* table, uint64_t* key, TimedNode** out);

// Records a timestamp for a key; returns 0 if new, 1 if updated, 2 if not newer.
int FUN_140786690(TimedMap* self, uint64_t key, float time, Pool* pool, TimedNode** out)
{
    void* table = self->table;
    int result;
    if (FUN_1407888d0(table, &key, out)) {
        TimedNode* node = *out;
        if (time >= node->time) {
            result = 2;
        } else {
            if (node->slot) {
                *node->slot = node->link;
            }
            if (node->link) {
                node->link->slot = node->slot;
            }
            node->slot = 0;
            node->link = 0;
            (*out)->time = time;
            result = 1;
        }
    } else {
        *out = FUN_140788750(pool);
        (*out)->key = key;
        (*out)->time = time;
        FUN_140788ea0(table, &key, out);
        result = 0;
    }
    return result;
}
}   // namespace f4m_140786690

// @f4 0x140786760
#pragma push_macro("AStarNode_140786760")
#pragma push_macro("AStarSearch_140786760")
#pragma push_macro("BSFastNavmeshTriLocation_140786760")
#pragma push_macro("BSTBTreePolicy_140786760")
#pragma push_macro("BSTObjectArenaHeapAlloc_140786760")
#pragma push_macro("BSTObjectArena_140786760")
namespace f4m_140786760 {
// addr: 0x140786760
// src: Fallout AStarSearch::GetOrCreateAStarNode (PC_PDB_2019 0x140786760)
// AStarSearch<BSFastNavmeshTriLocation,void*,3>::GetOrCreateAStarNode<DefaultConstructNodeHelper<BSFastNavmeshTriLocation,void*> >
// Shared/Pathfinding/Searches/NavMeshSearchFitSphere.cpp
// Looks up the node for a key; lowers the cost of an existing node and unlinks it
// from its open list, or creates a fresh node and inserts it into the map.

#define BSFastNavmeshTriLocation_140786760 BSFastNavmeshTriLocation
struct BSFastNavmeshTriLocation_140786760
{
    char pad00[0x28];
};

#define AStarNode_140786760 AStarNode
template <class T, class Edge>
class AStarNode_140786760
{
public:
    float fCost;                             // +0x00
    float fHeuristic;                        // +0x04
    T NodeData;                              // +0x08
    unsigned __int64 iKey;                   // +0x30
    AStarNode_140786760* pParentAStarNode;   // +0x38
    AStarNode_140786760** ppPrevNode;        // +0x40
    AStarNode_140786760* pNextNode;          // +0x48

    AStarNode_140786760()
        : fCost(0.0f), fHeuristic(0.0f), iKey(0),
          pParentAStarNode(nullptr), ppPrevNode(nullptr), pNextNode(nullptr) // unlinked
    { }

    static void* operator new(unsigned __int64, void* apWhere) // placement
    { return apWhere; }
    static void operator delete(void*, void*) // placement
    { }
};

typedef AStarNode_140786760<BSFastNavmeshTriLocation_140786760, void*> NavNode_140786760;

#define BSTObjectArenaHeapAlloc_140786760 BSTObjectArenaHeapAlloc
struct BSTObjectArenaHeapAlloc_140786760
{
};

enum CREATE_ASTARNODE_RESULT_140786760
{
    CAR_NEW_140786760 = 0,
    CAR_UPDATED_140786760 = 1,
    CAR_EXISTING_140786760 = 2
};

#define AStarSearch_140786760 AStarSearch
template <class T, class Data, int N>
class AStarSearch_140786760;

struct DefaultConstructNodeHelper_140786760;

#define BSTObjectArena_140786760 BSTObjectArena
template <class T, class Alloc, int Size>
class BSTObjectArena_140786760
{
    friend CREATE_ASTARNODE_RESULT_140786760 FUN_140786760(AStarSearch_140786760<BSFastNavmeshTriLocation_140786760, void*, 3>* apThis, unsigned __int64 aiKey, float afCost,
        const DefaultConstructNodeHelper_140786760& arHelper, NavNode_140786760*& arpRetNode);

private:
    void* Reserve();
};

struct DefaultConstructNodeHelper_140786760
{
    BSTObjectArena_140786760<NavNode_140786760, BSTObjectArenaHeapAlloc_140786760, 512>& rHeap;  // +0x00

};

#define BSTBTreePolicy_140786760 BSTBTreePolicy
template <class K, class V, class Entry, class Alloc, int Order, int Flags>
class BSTBTreePolicy_140786760
{
public:
    bool GetAtImpl(const K& arKey, V& arValue) const;
    bool SetAtImpl(const K& arKey, const V& arValue);
};

#define AStarSearch_140786760 AStarSearch
template <class T, class Data, int N>
class AStarSearch_140786760
{
public:
    struct MapEntry;
    char pad00[0x50];
    BSTBTreePolicy_140786760<unsigned __int64, NavNode_140786760*, MapEntry, BSTObjectArenaHeapAlloc_140786760, 2048, 0> NodeMap;  // +0x50
};

typedef AStarSearch_140786760<BSFastNavmeshTriLocation_140786760, void*, 3> NavSearch_140786760;


CREATE_ASTARNODE_RESULT_140786760 FUN_140786760(NavSearch_140786760* apThis, unsigned __int64 aiKey, float afCost,
    const DefaultConstructNodeHelper_140786760& arHelper, NavNode_140786760*& arpRetNode)
{
    CREATE_ASTARNODE_RESULT_140786760 eResult;
    if (apThis->NodeMap.GetAtImpl(aiKey, arpRetNode))
    {
        if (afCost >= arpRetNode->fCost)
        {
            eResult = CAR_EXISTING_140786760;
        }
        else
        {
            NavNode_140786760* pNode = arpRetNode;
            if (pNode->ppPrevNode)
                *pNode->ppPrevNode = pNode->pNextNode;
            if (pNode->pNextNode)
                pNode->pNextNode->ppPrevNode = pNode->ppPrevNode;
            pNode->ppPrevNode = nullptr;
            pNode->pNextNode = nullptr;
            arpRetNode->fCost = afCost;
            eResult = CAR_UPDATED_140786760;
        }
    }
    else
    {
        arpRetNode = new (arHelper.rHeap.Reserve()) NavNode_140786760();
        arpRetNode->iKey = aiKey;
        arpRetNode->fCost = afCost;
        apThis->NodeMap.SetAtImpl(aiKey, arpRetNode);
        eResult = CAR_NEW_140786760;
    }
    return eResult;
}
}   // namespace f4m_140786760
#pragma pop_macro("AStarNode_140786760")
#pragma pop_macro("AStarSearch_140786760")
#pragma pop_macro("BSFastNavmeshTriLocation_140786760")
#pragma pop_macro("BSTBTreePolicy_140786760")
#pragma pop_macro("BSTObjectArenaHeapAlloc_140786760")
#pragma pop_macro("BSTObjectArena_140786760")

// @f4 0x140786a30
namespace f4m_140786a30 {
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
extern void FUN_140788040(Promotion *, TreePage *, unsigned);
extern void FUN_140788a40(TreePage *, unsigned, TreePage *, unsigned, unsigned);
extern TreePage *FUN_140788ae0(Tree *);
inline void TreePage::putEntry(unsigned index, const Promotion &p) {
  new (records + index) TreeEntry(p.entry);
  children[index + 1] = p.right;
}
extern void FUN_140789080(TreePage *, unsigned, unsigned);
// src: the key length, paired records, child array, and median split.
bool FUN_140786a30(Tree *tree, TreePage *page, unsigned &split,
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
    bool success = FUN_140786a30(tree, page->children[last], split, next, key,
                                 value, result, unique);
    if (!split)
      return success;
  } else {
    next.entry.key = key;
    next.entry.value = value;
    split = 1;
  }
  if (count < 84) {
    FUN_140789080(page, last, count);
    page->putEntry(last, next);
    page->count = count + 1;
    split = 0;
  } else {
    TreePage *right = FUN_140788ae0(tree);
    if (last < 42) {
      FUN_140788040(&promoted, page, 41);
      FUN_140789080(page, last, 41);
      page->putEntry(last, next);
      memcpy_s(right->records, 42 * sizeof(TreeEntry), page->records + 42,
               42 * sizeof(TreeEntry));
      memcpy_s(right->children + 1, 42 * sizeof(TreePage *),
               page->children + 43, 42 * sizeof(TreePage *));
    } else {
      unsigned distance = last - 42;
      if (distance) {
        FUN_140788040(&promoted, page, 42);
        FUN_140788a40(right, 0, page, 43, distance - 1);
        right->putEntry(distance - 1, next);
        index = distance;
      } else
        promoted = next;
      if (index < 42)
        FUN_140788a40(right, index, page, 42 + index, 42 - index);
    }
    page->count = 42;
    right->count = 42;
    right->children[0] = promoted.right;
    promoted.right = right;
  }
  return true;
}
}   // namespace f4m_140786a30

// @f4 0x140786d60
namespace f4m_140786d60 {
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

bool FUN_140786a30(Pool* pool, Block* base, int* count, Result* result, void* first, void* second, Item* item, bool flag);
Block* FUN_141b13790(Pool* pool, int size);

// Runs a lookup; when it reports new content, takes a block from the free list or allocates one, fills it and stores it in the slot.
bool FUN_140786d60(Pool* pool, Block** slot, void* first, void* second, void* value, bool flag)
{
    Block* base = *slot;
    Result result;
    result.third = 0;
    int count = 0;
    Item item;
    item.value = value;
    item.count = 1;
    bool found = FUN_140786a30(pool, base, &count, &result, first, second, &item, flag);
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
}   // namespace f4m_140786d60

// @f4 0x140786e50
namespace f4m_140786e50 {
// FUN_140786e50: makes sure the pool has a current page (a free page when there is one, else a new 0x800-byte page from
// the pool's allocator, which adds 84 slots to its capacity), then inserts through FUN_140786d60. The pool and its pages
// are private stand-ins in own words (the page layout as FUN_14077f800 copies it).

struct Slot
{
    uint8_t unknown000[0x10];
};

struct Page
{
    Slot slots[84];
    Page* next;
    uint64_t values[84];
    uint32_t count;
    uint8_t unknown7ec[0x14];
};

struct Pool
{
    void FUN_140786e50(void* first, void* second, void* third, bool flag);

    uint8_t unknown000[0x4];
    uint32_t capacity;
    Page* current;
    Page* freePages;
};

Page* FUN_141b13790(Pool* pool, uint32_t size);   // allocates a page
void FUN_140786d60(Pool* pool, Page** current, void* first, void* second, void* third, bool flag);

void Pool::FUN_140786e50(void* first, void* second, void* third, bool flag)
{
    if (!current)
    {
        Page* page = freePages;
        if (page)
        {
            freePages = page->next;
        }
        else
        {
            page = FUN_141b13790(this, sizeof(Page));
            capacity += 84;
        }
        page->count = 0;
        current = page;
        page->next = 0;
    }
    FUN_140786d60(this, &current, first, second, third, flag);
}
}   // namespace f4m_140786e50

// @f4 0x140786f50
namespace f4m_140786f50 {
extern "C" void FUN_141b11260(void* dst, void* src, void* tmp, uint32_t size);

struct Cls_140786f50 {
    void* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t count;
};

extern "C" void FUN_140786f50(Cls_140786f50* self)
{
    uint32_t count = self->count;
    if (count <= 1) {
        return;
    }
    uint32_t i = 0;
    uint32_t n = count - 1;
    if (n == 0) {
        return;
    }
    uint8_t tmp[0x20];
    do {
        uint8_t* base = static_cast<uint8_t*>(self->data);
        FUN_141b11260(base + (static_cast<uint64_t>(i) << 5), base + (static_cast<uint64_t>(n) << 5), tmp, 0x20);
        ++i;
        --n;
    } while (i < n);
}
}   // namespace f4m_140786f50

// @f4 0x140786fb0
namespace f4m_140786fb0 {
struct BTreeEntry
{
    unsigned __int64 First;
    unsigned __int64 Second;
};

struct BTreeNode_140786fb0
{
    BTreeEntry Entries[84];
    BTreeNode_140786fb0* pNodes[85];
    unsigned int uiUsedEntries;

    bool Search(const unsigned __int64& arKey, unsigned __int64** out);
};

// src: PC_PDB_2019 0x140786fb0
bool BTreeNode_140786fb0::Search(const unsigned __int64& arKey, unsigned __int64** out)
{
    const unsigned __int64* key = &arKey;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    BTreeNode_140786fb0* node = this;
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
}   // namespace f4m_140786fb0
