// src/f4staging/f4blk_1424d0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <stdint.h>
#include <stddef.h>

// @f4 0x1424d40f0
namespace f4m_1424d40f0 {
// FUN_1424d40f0: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1424d40f0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1424d40f0 {
    void FUN_1424d40f0();

    SmallArrayAllocator_1424d40f0 allocator;  // 00
    BSTArrayBase              base;       // 68
};

void SmallArray_1424d40f0::FUN_1424d40f0()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_1424d40f0

// @f4 0x1424d4140
namespace f4m_1424d4140 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_1424d4140(size_t bytes)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_1424d4140

// @f4 0x1424d4190
namespace f4m_1424d4190 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_1424d4190(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_1424d4190

// @f4 0x1424d43a0
namespace f4m_1424d43a0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);
void FUN_141b14580(void*, void*);

uint32_t FUN_1424d43a0(void*, void* object)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b14580(FUN_141b0e470(DAT_1438cc980), object);
    return 1;
}
}   // namespace f4m_1424d43a0

// @f4 0x1424d4420
namespace f4m_1424d4420 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1424d4420(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_1424d4420

// @f4 0x1424d4470
namespace f4m_1424d4470 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1424d3bb0(void*, int);

void* FUN_1424d4470(void* apArg1, int apArg2)
{
    FUN_1424d3bb0(apArg1, apArg2);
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
}   // namespace f4m_1424d4470

// @f4 0x1424d44d0
namespace f4m_1424d44d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1424cc940(void*, int);

void* FUN_1424d44d0(void* apArg1, int apArg2)
{
    FUN_1424cc940(apArg1, apArg2);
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
}   // namespace f4m_1424d44d0

// @f4 0x1424d4530
namespace f4m_1424d4530 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t FUN_1424d4530(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_1424d4530

// @f4 0x1424d4590
namespace f4m_1424d4590 {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<96> SmallPointerStorage_1424d4590;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage_1424d4590> SmallPointerAllocator_1424d4590;

// An array of up to 12 pointers held inline, growing to a heap block as needed.
class SmallPointerArray_1424d4590 : public SmallPointerStorage_1424d4590
{
public:
    BSTArrayBase base;  // 0x68
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_1424d4590(SmallPointerArray_1424d4590* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator_1424d4590 allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace f4m_1424d4590

// @f4 0x1424d4610
namespace f4m_1424d4610 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t FUN_1424d4610(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_1424d4610

// @f4 0x1424d4670
namespace f4m_1424d4670 {
class BSScrapArrayAllocator;
uint64_t FUN_1424d1e70(uint64_t, uint32_t, uint32_t, uint64_t);

uint32_t FUN_1424d4670(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value281 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocatorFunctor1(reinterpret_cast<BSScrapArrayAllocator*>(arg1));
    const uint32_t callResult571 = reinterpret_cast<BSTArrayBase*>((arg1 + 0x18))->AddUninitialized(allocatorFunctor1, static_cast<uint32_t>(value281), static_cast<uint32_t>(0x60));
    if (!(callResult571 == 0xffffffffu)) {
        FUN_1424d1e70(arg1, callResult571, 1, arg2);
    }
    return callResult571;
}
}   // namespace f4m_1424d4670

// @f4 0x1424d46e0
namespace f4m_1424d46e0 {
// BSPathSmootherPOVNode
struct BSPathSmootherPOVNode {
    BSPathSmootherPOVNode(const BSPathSmootherPOVNode& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint32_t value1;
};
class ScrapHeap;

// BSTArray<BSPathSmootherPOVNode, BSScrapArrayAllocator>
struct BSPathSmootherPOVNodeArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BSPathSmootherPOVNode& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSPathSmootherPOVNodeArrayScrap::Add(const BSPathSmootherPOVNode& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPathSmootherPOVNode));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSPathSmootherPOVNode*>(data)[index]) BSPathSmootherPOVNode(item);
    }
    return index;
}
}   // namespace f4m_1424d46e0

// @f4 0x1424d4750
namespace f4m_1424d4750 {
struct BSPathSmootherPOVNode;
struct BSPathSmootherPOVLink;

// src: PC_PDB_2019 (AStarNode<Node, Link>, reduced to the fields used here)
template <class Node, class Link>
class AStarNode
{
public:
    float fCost;                     // 00
    float fHeuristic;                // 04
    char NodeData[0x78 - 0x08];      // 08 NodeData, ParentLink
    unsigned __int64 iKey;           // 78
    AStarNode* pParentAStarNode;     // 80
    AStarNode** ppPrevNode;          // 88
    AStarNode* pNextNode;            // 90
};

// src: PC_PDB_2019 (AStarQueue<Node, Link>): open list bucketed by fitness (cost + heuristic), each bucket sorted.
template <class Node, class Link>
class AStarQueue
{
public:
    enum { kNumBuckets = 20 };

    void AddNode(AStarNode<Node, Link>* apNode);

    float fMaxFitness;                               // 00
    AStarNode<Node, Link>* Buckets[kNumBuckets];     // 08
};

// src: PC_PDB_2019 0x1424d4750
template <class Node, class Link>
void AStarQueue<Node, Link>::AddNode(AStarNode<Node, Link>* apNode)
{
    float fFitness = apNode->fHeuristic + apNode->fCost;
    unsigned int uiBucket;
    if (fFitness >= fMaxFitness)
        uiBucket = kNumBuckets - 1;
    else
        uiBucket = (unsigned int)(fFitness * (float)(kNumBuckets - 1) / fMaxFitness);

    AStarNode<Node, Link>** ppNode = &Buckets[uiBucket];
    while (*ppNode) {
        if ((*ppNode)->fHeuristic + (*ppNode)->fCost >= fFitness)
            break;
        ppNode = &(*ppNode)->pNextNode;
    }

    if (*ppNode)
        (*ppNode)->ppPrevNode = &apNode->pNextNode;
    apNode->pNextNode = *ppNode;
    apNode->ppPrevNode = ppNode;
    *ppNode = apNode;
}

template void AStarQueue<BSPathSmootherPOVNode, BSPathSmootherPOVLink>::AddNode(
    AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>* apNode);
}   // namespace f4m_1424d4750

// @f4 0x1424d47e0
namespace f4m_1424d47e0 {
// Looks up or inserts an entry for a_key; a newly inserted entry gets a_value stored at +4 and is linked into the list
// at +0x68. Returns the entry, or null when the lookup fails.

struct Entry
{
	uint32_t unk00;  // 00
	float value;     // 04
};

struct EntryList
{
	void FUN_1424d4750(Entry* a_entry);
};

struct LookupContext
{
	void* storage;  // 00
	void* data;     // 08
};

struct Table1424d47e0
{
	int32_t FUN_1424d2560(uint64_t a_key, float a_weight, LookupContext* a_context, Entry** a_entry);
	Entry* FUN_1424d47e0(uint64_t a_key, void* a_data, float a_weight, float a_value);

	uint64_t unk00;     // 00
	uint64_t unk08;     // 08
	uint64_t unk10;     // 10
	uint64_t unk18;     // 18
	uint64_t unk20;     // 20
	uint64_t unk28;     // 28
	uint64_t unk30;     // 30
	uint64_t unk38;     // 38
	uint64_t unk40;     // 40
	uint64_t unk48;     // 48
	uint64_t unk50;     // 50
	uint64_t unk58;     // 58
	uint64_t unk60;     // 60
	EntryList unk68;    // 68
};

Entry* Table1424d47e0::FUN_1424d47e0(uint64_t a_key, void* a_data, float a_weight, float a_value)
{
	Entry* entry = 0;
	LookupContext context = { &unk10, a_data };
	switch (FUN_1424d2560(a_key, a_weight, &context, &entry)) {
	case 0:
		entry->value = a_value;
		unk68.FUN_1424d4750(entry);
		return entry;
	case 1:
		return entry;
	case 2:
		return 0;
	default:
		return 0;
	}
}
}   // namespace f4m_1424d47e0

// @f4 0x1424d4860
namespace f4m_1424d4860 {
void FUN_1424d4880(void* object, void* first, void* second, float start, float value);

// Calls FUN_1424d4880 with a start of 0 and the given value, passing the other arguments through.
void FUN_1424d4860(void* object, void* first, void* second, float value)
{
    FUN_1424d4880(object, first, second, 0.0f, value);
}
}   // namespace f4m_1424d4860

// @f4 0x1424d4880
namespace f4m_1424d4880 {
struct TreeNode {
    uint32_t unk00;
    float value;
};

struct NodeSearch {
    void* nodes;
    void* data;
};

struct WeightedTree;
uint32_t FUN_1424d2560(WeightedTree* tree, void* key, float weight, NodeSearch* search, TreeNode** node);

struct NodeHeap;
void FUN_1424d4750(NodeHeap* heap, TreeNode* node);

struct WeightedTree {
    TreeNode* FUN_1424d4880(void* key, void* data, float weight, float value);

    uint8_t unk000[0x10];
    uint8_t nodes[0x58];
    uint8_t heap[0xb8];
    TreeNode* root;
};

// Finds or inserts the node for the key; a new node takes the value and joins the heap.
TreeNode* WeightedTree::FUN_1424d4880(void* key, void* data, float weight, float value) {
    TreeNode* result = 0;
    TreeNode* node = 0;
    NodeSearch search;
    search.nodes = nodes;
    search.data = data;
    switch (FUN_1424d2560(this, key, weight, &search, &node)) {
    case 0:
        node->value = value;
        FUN_1424d4750(reinterpret_cast<NodeHeap*>(heap), node);
    case 1:
        result = node;
        break;
    case 2:
        result = 0;
        break;
    }
    if (!root) {
        root = result;
    }
    return result;
}
}   // namespace f4m_1424d4880

// @f4 0x1424d4910
namespace f4m_1424d4910 {
struct BSPathSmootherPOV;  // BSPathSmootherPOV
class ScrapHeap;

// BSTArray<BSPathSmootherPOV*, BSScrapArrayAllocator>
struct BSPathSmootherPOVPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathSmootherPOVPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPathSmootherPOV*));
}
}   // namespace f4m_1424d4910

// @f4 0x1424d4950
namespace f4m_1424d4950 {
// The inline-buffer block of a BSTArray: bit 31 of the first field marks the inline buffer.  src: RTTI (the functor's
// class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;
    uint32_t unused4;
    union {
        void* heap;
        char local[N];
    };
    uint32_t GetCapacity() const
    {
        return capacityAndFlag & 0x7FFFFFFF;
    }
};

struct Array_1424d4950 : public BSTSmallArrayHeapAllocator<0x60>, public BSTArrayBase {
};

// Adds one uninitialised 8-byte item to an array with a 0x60-byte inline buffer; returns its index.
uint32_t FUN_1424d4950(Array_1424d4950* array)
{
    uint32_t capacity = array->GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x60> > functor(array);
    return array->AddUninitialized(functor, capacity, 8);
}
}   // namespace f4m_1424d4950

// @f4 0x1424d4990
namespace f4m_1424d4990 {
struct BSNavmesh;  // BSNavmesh
class ScrapHeap;

// BSTArray<BSNavmesh*, BSScrapArrayAllocator>
struct BSNavmeshPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSNavmesh*));
}
}   // namespace f4m_1424d4990

// @f4 0x1424d49d0
namespace f4m_1424d49d0 {
struct AngleSinCosArc;  // AngleSinCosArc
class ScrapHeap;

// BSTArray<AngleSinCosArc, BSScrapArrayAllocator>
struct AngleSinCosArcArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t AngleSinCosArcArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 20  /* sizeof(AngleSinCosArc) */);
}
}   // namespace f4m_1424d49d0

// @f4 0x1424d4a10
namespace f4m_1424d4a10 {
struct BSPathSmootherPOVLink;  // BSPathSmootherPOVLink
class ScrapHeap;

// BSTArray<BSPathSmootherPOVLink, BSScrapArrayAllocator>
struct BSPathSmootherPOVLinkArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathSmootherPOVLinkArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 96  /* sizeof(BSPathSmootherPOVLink) */);
}
}   // namespace f4m_1424d4a10

// @f4 0x1424d4a50
namespace f4m_1424d4a50 {
struct BSPathSmootherPOVNode;  // BSPathSmootherPOVNode
class ScrapHeap;

// BSTArray<BSPathSmootherPOVNode, BSScrapArrayAllocator>
struct BSPathSmootherPOVNodeArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathSmootherPOVNodeArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSPathSmootherPOVNode) */);
}
}   // namespace f4m_1424d4a50

// @f4 0x1424d4a90
namespace f4m_1424d4a90 {
struct PathEdgeVert;  // PathEdgeVert
class ScrapHeap;

// BSTArray<PathEdgeVert, BSScrapArrayAllocator>
struct PathEdgeVertArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t PathEdgeVertArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(PathEdgeVert) */);
}
}   // namespace f4m_1424d4a90

// @f4 0x1424d4ad0
namespace f4m_1424d4ad0 {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Dest
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

struct Record
{
    uint8_t unknown000[0x10];
};

struct SourceTable
{
    Record unknown000[0x54];
    uint64_t unknown540[1];
};

void FUN_1424d4ad0(Dest* object, SourceTable* source, uint32_t index)
{
    memcpy_s(object, 16, &source->unknown000[index], 16);
    object->unknown010 = source->unknown540[index + 1];
}
}   // namespace f4m_1424d4ad0

// @f4 0x1424d4b20
namespace f4m_1424d4b20 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct BSPathSmootherPOV
{
    unsigned __int64 unk00;
};

enum ANGLE_DIRECTION
{
    ANGLE_DIRECTION_NONE = 0
};

struct BSPathSmootherPOVNode
{
    BSPathSmootherPOVNode(const BSPathSmootherPOVNode& arOther)
        : rPOV(arOther.rPOV)
        , eDir(arOther.eDir)
    {
    }

    const BSPathSmootherPOV& rPOV;
    ANGLE_DIRECTION eDir;
};

struct BSPathSmootherPOVLink
{
    unsigned __int64 unk00[12];
};

template <class Node, class Link>
class AStarNode
{
public:
    AStarNode(const Node& arNodeData)
        : fCost(0.0f)
        , fHeuristic(0.0f)
        , NodeData(arNodeData)
        , iKey(0)
        , pParentAStarNode(nullptr)
        , ppPrevNode(nullptr)
        , pNextNode(nullptr)
    {
    }

    float fCost;
    float fHeuristic;
    Node NodeData;
    Link ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

struct BSTObjectArenaHeapAlloc
{
};

template <class T, class Alloc, unsigned int Capacity>
class BSTObjectArena : public Alloc
{
private:
    struct Page
    {
        Page* pNext;
        unsigned __int64 unk08;
    };

    void* Reserve();

public:
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

    template <class U>
    T* Allocate_1424d4b20(const U& arU0);
};

// src: PC_PDB_2019 0x1424d4b20
template <class T, class Alloc, unsigned int Capacity>
template <class U>
T* BSTObjectArena<T, Alloc, Capacity>::Allocate_1424d4b20(const U& arU0)
{
    return new (Reserve()) T(arU0);
}

template AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>*
BSTObjectArena<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>, BSTObjectArenaHeapAlloc, 512>::Allocate_1424d4b20<BSPathSmootherPOVNode>(const BSPathSmootherPOVNode& arU0);
}   // namespace f4m_1424d4b20

// @f4 0x1424d4b80
namespace f4m_1424d4b80 {
struct BSPathSmootherPOVNode
{
    char data[16];
};

struct BSPathSmootherPOVLink
{
    char data[96];
};

template <class N, class L>
class AStarNode
{
public:
    char data[152];
};

template <class N, class L>
class AStarQueue
{
public:
    AStarNode<N, L>* PopFront();
    __int64 data[0x15];
};

class BSPrecisionTimer
{
public:
    static __int64 GetTimer();

    __int64 StartTime;      // 0x00
    __int64 TimeLimit;      // 0x08
};

class AStarSearchBase
{
public:
    unsigned int state;
};

template <class N, class L, int Size>
class AStarSearch : public AStarSearchBase
{
public:
    virtual ~AStarSearch();
    AStarNode<N, L>* BuildNodePath();
    bool BuildPathStep();

    char pad10[0x68 - 0x10];
    AStarQueue<N, L> SearchQueue;           // 0x68
    AStarNode<N, L>* pBestNodeSoFar;        // 0x110
    AStarNode<N, L>* pLastSearchedNode;     // 0x118
    AStarNode<N, L>* pStartAStarNode;       // 0x120
    BSPrecisionTimer SearchTimer;           // 0x128
};

// src: PC_PDB_2019 0x1424d4b80
template <>
AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>* AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::BuildNodePath()
{
    if (!pLastSearchedNode)
        pBestNodeSoFar = pLastSearchedNode = SearchQueue.PopFront();
    AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>* result = 0;
    bool done = false;
    while (!done)
    {
        if (!pLastSearchedNode)
            done = true;
        else if (SearchTimer.TimeLimit && BSPrecisionTimer::GetTimer() - SearchTimer.StartTime > SearchTimer.TimeLimit)
            done = true;
        else if (BuildPathStep())
        {
            result = pBestNodeSoFar;
            done = true;
        }
    }
    return result;
}
}   // namespace f4m_1424d4b80

// @f4 0x1424d4c00
namespace f4m_1424d4c00 {
void* FUN_1424d5990(void* member);

// Creates the object's cached entry from its member at +0x68 (FUN_1424d5990) unless it exists; stores it at +0x118
// and +0x110.
void FUN_1424d4c00(char* object)
{
    if (!*reinterpret_cast<void**>(object + 0x118)) {
        void* entry = FUN_1424d5990(object + 0x68);
        *reinterpret_cast<void**>(object + 0x118) = entry;
        *reinterpret_cast<void**>(object + 0x110) = entry;
    }
}
}   // namespace f4m_1424d4c00

// @f4 0x1424d4e20
namespace f4m_1424d4e20 {
int64_t FUN_141b158f0();  // the current tick count

// Answers whether the timer's limit (+0x130) is set and more ticks than that have passed since its start (+0x128).
bool FUN_1424d4e20(char* object)
{
    int64_t limit = *reinterpret_cast<int64_t*>(object + 0x130);
    if (limit && FUN_141b158f0() - *reinterpret_cast<int64_t*>(object + 0x128) > *reinterpret_cast<int64_t*>(object + 0x130)) {
        return true;
    }
    return false;
}
}   // namespace f4m_1424d4e20

// @f4 0x1424d4e60
namespace f4m_1424d4e60 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1424d4e60(bool enable);
};

void NiCamera::FUN_1424d4e60(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1424d4e60

// @f4 0x1424d4e90
namespace f4m_1424d4e90 {
// FUN_1424d4e90: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1424d4e90 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
};

struct SmallArray_1424d4e90 {
    void FUN_1424d4e90(bool a_freeMemory);

    SmallArrayAllocator_1424d4e90 allocator;  // 00
    BSTArrayBase              base;       // 68
};

void SmallArray_1424d4e90::FUN_1424d4e90(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_1424d4e90

// @f4 0x1424d4ed0
namespace f4m_1424d4ed0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1424d4ed0(bool enable);
};

void NiCamera::FUN_1424d4ed0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1424d4ed0

// @f4 0x1424d4f00
namespace f4m_1424d4f00 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1424d4f00(bool enable);
};

void NiCamera::FUN_1424d4f00(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1424d4f00

// @f4 0x1424d4f30
namespace f4m_1424d4f30 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1424d4f30(bool enable);
};

void NiCamera::FUN_1424d4f30(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1424d4f30

// @f4 0x1424d4f60
namespace f4m_1424d4f60 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1424d4f60(bool enable);
};

void NiCamera::FUN_1424d4f60(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1424d4f60

// @f4 0x1424d4f90
namespace f4m_1424d4f90 {
struct BufferHolder
{
    void* unk00;
    void* buffer;
    int unk10;
    int unk14;
    int count;
    void FUN_141b114b0();
    void FUN_1424d4f90(bool release);
};

// Empties the holder when it has a buffer: frees the buffer first when release is set, then clears the count.
void BufferHolder::FUN_1424d4f90(bool release)
{
    if (buffer)
    {
        if (release)
            FUN_141b114b0();
        count = 0;
    }
}
}   // namespace f4m_1424d4f90

// @f4 0x1424d4fc0
namespace f4m_1424d4fc0 {
struct _1424d4fc0_Item {
    uint8_t data[0x98];
};

struct _1424d4fc0_Page {
    _1424d4fc0_Item items[512];
    _1424d4fc0_Page* next;
};


struct _1424d4fc0_ChunkQueue {
    _1424d4fc0_Page* head;
    _1424d4fc0_Page** tailNext;
    _1424d4fc0_Page* tail;
    _1424d4fc0_Page* freeList;
    _1424d4fc0_Item* headPtr;
    _1424d4fc0_Item* tailEnd;
    uint32_t count;

    // src: reasoned name
    void Clear(bool freeChunks);
};


extern "C" void __fastcall FUN_141b137e0(_1424d4fc0_ChunkQueue* q, _1424d4fc0_Page* page);

// Drains remaining items and releases or recycles queued pages.
void _1424d4fc0_ChunkQueue::Clear(bool freeChunks) {
    while (count != 0) {
        ++tailEnd;
        if (tailEnd >= head->items + 512) {
            _1424d4fc0_Page* nxt = head->next;
            if (head == tail) {
                headPtr = NULL;
                tailEnd = NULL;
                tailNext = &head;
                tail = NULL;
            } else {
                tailEnd = (_1424d4fc0_Item*)nxt;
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
        _1424d4fc0_Page* nxt = head->next;
        if (head == tail) {
            headPtr = NULL;
            tailEnd = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            tailEnd = (_1424d4fc0_Item*)nxt;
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
            _1424d4fc0_Page* nxt = freeList->next;
            FUN_141b137e0(this, freeList);
            freeList = nxt;
        }
    }
}
}   // namespace f4m_1424d4fc0
