// src/f4staging/f4blk_140780000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <string.h>

// @f4 0x14078c0c0
namespace f4m_14078c0c0 {
extern "C" void FUN_14251f7e0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14078c0c0 {
    uint8_t unk00[0x70];
    volatile long refCount;
};

extern "C" void FUN_14078c0c0(Cls_14078c0c0* self)
{
    if (self == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&self->refCount) == 0) {
        FUN_14251f7e0(self);
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
}
}   // namespace f4m_14078c0c0

// @f4 0x14078c130
namespace f4m_14078c130 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_14078c130(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_14078c130(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 24);
}
}   // namespace f4m_14078c130

// @f4 0x14078c170
namespace f4m_14078c170 {
struct Entry
{
    uint8_t unknown000[0x18];
};

struct Container
{
    Entry* entries;
};

void FUN_141b11260(const Entry* first, const Entry* second, uint8_t* result, uint32_t size);

void FUN_14078c170(Container* object, uint32_t firstIndex, uint32_t secondIndex)
{
    uint8_t result[0x18];
    FUN_141b11260(&object->entries[firstIndex], &object->entries[secondIndex], result, 0x18);
}
}   // namespace f4m_14078c170

// @f4 0x14078c1b0
namespace f4m_14078c1b0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x1b0];
	unsigned __int64 u1b8;
	unsigned __int64 u1c0;
	unsigned __int64 u1c8;
	unsigned int u1d0;
	unsigned char u1d4;
};

extern void* DAT_142d00380[];
void FUN_14251a590();

Object* FUN_14078c1b0(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_14251a590();
	apThis->u1b8 = auiArg1;
	apThis->u1c0 = auiArg3;
	apThis->pVtable = DAT_142d00380;
	apThis->u1c8 = auiArg2;
	apThis->u1d0 = 0;
	apThis->u1d4 = 0;
	return apThis;
}
}   // namespace f4m_14078c1b0

// @f4 0x14078c230
namespace f4m_14078c230 {
struct DispatchObject14078c230 { const void* dispatch; };
extern const char DAT_142d00380[];
void FUN_14251a5e0(DispatchObject14078c230* self);

void FUN_14078c230(DispatchObject14078c230* self)
{
    self->dispatch = DAT_142d00380;
    FUN_14251a5e0(self);
}
}   // namespace f4m_14078c230

// @f4 0x14078ca10
namespace f4m_14078ca10 {
// Reasoned: the check runs only when enabled (0x1d4).
struct FUN_14078ca10_Object
{
    bool FUN_14251adb0();
    bool FUN_14078ca10();

    uint8_t unk000[0x1d4];
    bool    enabled; // 0x1d4
};

bool FUN_14078ca10_Object::FUN_14078ca10()
{
    if (!enabled)
        return false;
    return FUN_14251adb0();
}
}   // namespace f4m_14078ca10

// @f4 0x14078ca30
namespace f4m_14078ca30 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_14078ca30(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_14078ca30

// @f4 0x14078ca50
namespace f4m_14078ca50 {
extern const void *DAT_142d003a0[];
struct BSNavmeshSearchMaxCostFilters {
  const void *vtable;
  uint8_t baseState[0x1B8];
  float maximumCost;
};
extern void *FUN_142519dd0(void *storage, const void *settings,
                          void *context, void *policy);
// src: RTTI BSNavmeshSearchMaxCostFilters; reasoned maximum-cost initialization.
BSNavmeshSearchMaxCostFilters *InitializeNavmeshMaximumCost(
    BSNavmeshSearchMaxCostFilters *filters, const void *settings,
    void *context, void *policy, float maximumCost) {
  float* tail = &filters->maximumCost;
  FUN_142519dd0(filters, settings, context, policy);
  filters->vtable = DAT_142d003a0;
  *tail = maximumCost;
  return filters;
}
}   // namespace f4m_14078ca50

// @f4 0x14078ca90
namespace f4m_14078ca90 {
struct BSFastNavmeshEdgeHandle;  // BSFastNavmeshEdgeHandle
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>
struct BSFastNavmeshEdgeHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14078ca90();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSFastNavmeshEdgeHandleArray::FUN_14078ca90()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14078ca90

// @f4 0x14078cae0
namespace f4m_14078cae0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14078a560(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14078cae0(void* apArg1, int apArg2)
{
    FUN_14078a560(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14078cae0

// @f4 0x14078cb40
namespace f4m_14078cb40 {
struct NavMeshSearchMaxCost
{
    const void* vtable;
};
struct MemoryManager;

extern const void* const DAT_142d00380[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_14251a5e0(NavMeshSearchMaxCost* search);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

NavMeshSearchMaxCost* FUN_14078cb40(NavMeshSearchMaxCost* search, uint32_t deleteFlags)
{
    search->vtable = DAT_142d00380;
    FUN_14251a5e0(search);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, search, false);
    }
    return search;
}
}   // namespace f4m_14078cb40

// @f4 0x14078cc40
namespace f4m_14078cc40 {
struct PoolBlock
{
    uint8_t unknown000[0x540];
    PoolBlock* next;
};

struct PoolRoot
{
    uint8_t unknown000[0x8];
};

struct BlockPool
{
    uint32_t count;
    uint8_t unknown004[0x4];
    PoolRoot root;
    PoolBlock* blocks;
};

struct Outer
{
    uint8_t unknown000[0x8];
    BlockPool pool;
};

void FUN_140781c30(BlockPool* pool, PoolRoot* root, uint32_t* scratch, bool release);
void FUN_141b137e0(BlockPool* pool, PoolBlock* block);

void FUN_14078cc40(Outer* object, bool release)
{
    BlockPool* pool = &object->pool;
    uint32_t scratch;
    FUN_140781c30(pool, &pool->root, &scratch, release);
    if (release)
    {
        PoolBlock* block = pool->blocks;
        if (block)
        {
            do
            {
                PoolBlock* freed = block;
                block = block->next;
                FUN_141b137e0(pool, freed);
            } while (block);
        }
    }
    pool->count = 0;
}
}   // namespace f4m_14078cc40

// @f4 0x14078cca0
namespace f4m_14078cca0 {
struct BSFastNavmeshTriLocation;
struct BSFastNavmeshEdgeHandle;

template <class L, class E>
class AStarNode;

struct BSTObjectArenaHeapAlloc
{
    void Deallocate(void* apMem) const;
};

template <class K, class V, class E, class A, int PAGE_SIZE, int FLAGS>
class BSTBTreePolicy : public A
{
public:
    enum { kMaxEntries = (PAGE_SIZE - 16) / (sizeof(E) + sizeof(void*)) };

    struct Node
    {
        E EntryA[kMaxEntries];
        Node* ChildA[kMaxEntries + 1];
        uint32_t uiCount;
    };

    struct NoOpFunctor
    {
    };

    void Clear(bool abFree = false)
    {
        NoOpFunctor functor;
        ClearNode(&pRoot, functor, abFree);
        uiSize = 0;
    }

private:
    template <class F>
    void ClearNode(Node** appNode, F& arFunctor, bool abFree);

public:
    uint32_t uiSize;
    uint32_t uiCapacity;
    Node* pRoot;
    Node* pFreeList;
};

// The complete header body of BSTBTreePolicy::ClearNode (bound out of line at 0x140781c30; the target inlines one level).
template <class K, class V, class E, class A, int PAGE_SIZE, int FLAGS>
template <class F>
void BSTBTreePolicy<K, V, E, A, PAGE_SIZE, FLAGS>::ClearNode(Node** appNode, F& arFunctor, bool abFree)
{
    Node* pNode = *appNode;
    if (pNode)
    {
        uint32_t uiCount = pNode->uiCount;
        if (uiCount)
        {
            Node** ppChild = pNode->ChildA;
            for (; uiCount; --uiCount)
            {
                ClearNode(ppChild, arFunctor, abFree);
                ++ppChild;
            }
            ClearNode(ppChild, arFunctor, abFree);
        }
        if (abFree)
        {
            this->Deallocate(pNode);
            uiCapacity -= kMaxEntries;
        }
        else
        {
            pNode->ChildA[0] = pFreeList;
            pNode->uiCount = 0;
            pFreeList = pNode;
        }
    }
    *appNode = 0;
}

template <class L, class E, int N>
class AStarSearch
{
public:
    struct MapEntry
    {
        uint64_t uiKey;
        AStarNode<L, E>* pNode;
    };

    typedef BSTBTreePolicy<uint64_t, AStarNode<L, E>*, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> NodeMapPolicy;

    void ClearSearchData();

    virtual ~AStarSearch();

    uint32_t uiSearchState;                 // 0x08 (AStarSearchBase)
    char NodeHeap[0x38];                    // 0x10 AStarNodeHeap<L,E,512>
    void* pNodeMapUnknown;                  // 0x48 BSTBTree (8 bytes before its policy; not modelled)
    NodeMapPolicy AStarNodeMap;             // 0x50
    float fSearchQueueBest;                 // 0x68 AStarQueue<L,E>
    uint32_t uiSearchQueuePad;
    char SearchQueueData[0xa0];             // 0x70
    AStarNode<L, E>* pBestNodeSoFar;        // 0x110
    AStarNode<L, E>* pLastSearchedNode;     // 0x118
    AStarNode<L, E>* pStartAStarNode;       // 0x120
};

// src: PC_PDB_2019 0x14078cca0
template <>
void AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::ClearSearchData()
{
    AStarNodeMap.Clear();
    memset(SearchQueueData, 0, sizeof(SearchQueueData));
    pBestNodeSoFar = 0;
    pLastSearchedNode = 0;
    pStartAStarNode = 0;
}
}   // namespace f4m_14078cca0

// @f4 0x14078cd80
namespace f4m_14078cd80 {
// Stand-in for the search base class; its constructor is FUN_14251a590.
class NavMeshSearchBase_FUN_14251a590
{
public:
    NavMeshSearchBase_FUN_14251a590() throw();
    virtual ~NavMeshSearchBase_FUN_14251a590();

    char pad08[0x1b8 - 8];
};

// Stand-in for an embedded member; its constructor is FUN_141b10d00.
class GoalSet_FUN_141b10d00
{
public:
    GoalSet_FUN_141b10d00() throw();

    void* data;
};

// src: RTTI (class name)
class NavMeshSearchMultipleGoals : public NavMeshSearchBase_FUN_14251a590
{
public:
    NavMeshSearchMultipleGoals() throw();

    void* field1b8;                 // 0x1b8
    void* field1c0;                 // 0x1c0
    uint32_t field1c8;              // 0x1c8
    GoalSet_FUN_141b10d00 goals;    // 0x1d0
    int32_t field1d8;               // 0x1d8
};

NavMeshSearchMultipleGoals::NavMeshSearchMultipleGoals() throw()
    : field1b8(0), field1c0(0), field1c8(0)
{
    field1d8 = -1;
}
}   // namespace f4m_14078cd80
