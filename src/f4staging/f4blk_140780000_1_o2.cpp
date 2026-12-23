// src/f4staging/f4blk_140780000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140781a10
namespace f4m_140781a10 {
// BSFastNavmeshTriHandle  // src: PDB 1.10.155
struct BSFastNavmeshTriHandle
{
    const void* pNavMesh;
    unsigned __int16 usTriangle;
    unsigned __int16 pad0A;
    unsigned int pad0C;
};

// BSFastNavmeshTriLocation  // src: PDB 1.10.155
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Location;
};

// BSFastNavmeshEdgeHandle  // src: PDB 1.10.155
struct BSFastNavmeshEdgeHandle
{
    const void* pHandle;
    unsigned __int64 uiData1;
    unsigned __int64 uiData2;
};

// AStarNode  // src: PDB 1.10.155
struct AStarNode
{
    float fCost;
    float fHeuristic;
    BSFastNavmeshTriLocation NodeData;
    BSFastNavmeshEdgeHandle ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

void* FUN_140785390(void* arena);

// src: PC_PDB_2019 0x140781a10
AStarNode* FUN_140781a10(void* arena, const BSFastNavmeshTriLocation* arU0)
{
    AStarNode* result = (AStarNode*)FUN_140785390(arena);
    if (result)
    {
        result->fCost = 0.0f;
        result->fHeuristic = 0.0f;
        result->NodeData.pNavMesh = arU0->pNavMesh;
        result->NodeData.usTriangle = arU0->usTriangle;
        (&result->NodeData.Location)[0] = arU0->Location;
        result->iKey = 0;
        result->pParentAStarNode = nullptr;
        result->ppPrevNode = nullptr;
        result->pNextNode = nullptr;
    }
    else
    {
        result = nullptr;
    }
    return result;
}
}   // namespace f4m_140781a10

// @f4 0x140781a80
namespace f4m_140781a80 {
struct BSFastNavmeshEdgeHandle;  // BSFastNavmeshEdgeHandle
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>
struct BSFastNavmeshEdgeHandleArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    
};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void AllocateSufficient(BSFastNavmeshEdgeHandleArrayScrap& array, uint32_t count)
{
    uint32_t needed = array.size + count;
    if (needed > array.capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array);
        FUN_141b10f40(array, allocator, array.capacity, needed, 24  /* sizeof(BSFastNavmeshEdgeHandle) */);
    }
}
}   // namespace f4m_140781a80

// @f4 0x140781ac0
namespace f4m_140781ac0 {
struct BSFastNavmeshTriLocation;  // BSFastNavmeshTriLocation
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>
struct BSFastNavmeshTriLocationArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    
};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void AllocateSufficient(BSFastNavmeshTriLocationArrayScrap& array, uint32_t count)
{
    uint32_t needed = array.size + count;
    if (needed > array.capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array);
        FUN_141b10f40(array, allocator, array.capacity, needed, 32  /* sizeof(BSFastNavmeshTriLocation) */);
    }
}
}   // namespace f4m_140781ac0

// @f4 0x140781b00
namespace f4m_140781b00 {
// Swap helper: exchanges two 24-byte records through a scratch buffer.
void FUN_141b11260(void* a, void* b, void* scratch, uint32_t size);

// 24-byte element stored in the owner's array.
struct ReverseItem {
    char bytes[0x18];
};

// Owner whose element array pointer sits at offset 8.
struct ReverseOwner {
    void* unk00;
    ReverseItem* items;
};

// Reverses the half-open range [first, last) of the owner's element array.
// src: reasoned name - two-pointer swap loop over 24-byte BSTArray elements
void ReverseItems(ReverseOwner* owner, uint32_t first, uint32_t last)
{
    if (first < last) {
        uint32_t lo = first;
        uint32_t hi = last;
        while (lo < hi) {
            char scratch[0x18];
            FUN_141b11260(&owner->items[lo], &owner->items[hi], scratch, 0x18);
            ++lo;
            --hi;
        }
    }
}
}   // namespace f4m_140781b00

// @f4 0x140781b70
namespace f4m_140781b70 {
extern "C" void FUN_141b11260(void* dst, void* src, void* tmp, uint32_t size);

struct Cls_140781b70 {
    uint8_t unk00[8];
    void* data;
};

extern "C" void FUN_140781b70(Cls_140781b70* self, uint32_t first, uint32_t last)
{
    if (first >= last) {
        return;
    }
    uint32_t i = first;
    uint32_t j = last;
    do {
        uint8_t tmp[0x20];
        uint8_t* base = static_cast<uint8_t*>(self->data);
        FUN_141b11260(base + (static_cast<uint64_t>(i) << 5), base + (static_cast<uint64_t>(j) << 5), tmp, 0x20);
        ++i;
        --j;
    } while (i < j);
}
}   // namespace f4m_140781b70

// @f4 0x140781bd0
namespace f4m_140781bd0 {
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

void FUN_140781c30(TraversalState* state, TraversalNode** root, TraversalVisitor* visitor, bool releaseNodes);
void FUN_141b137e0(TraversalState* state, TraversalNode* node);

void FUN_140781bd0(TraversalState* state, TraversalVisitor* visitor, bool releaseNodes)
{
    FUN_140781c30(state, &state->root, visitor, releaseNodes);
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
}   // namespace f4m_140781bd0

// @f4 0x140781c30
namespace f4m_140781c30 {
struct TreeEntry_140781c30
{
	uint64_t key;
	uint64_t value;
};

struct TreeNode
{
	TreeEntry_140781c30 entries[84];
	TreeNode* children[85];   // children[0] doubles as the free-list link
	uint32_t count;
};

struct TreePool_140781c30
{
	uint32_t unk00;
	uint32_t unk04;
	uint64_t unk08;
	TreeNode* freeList;
};

void FUN_141b137e0(TreePool_140781c30* pool, TreeNode* node);

void FUN_140781c30(TreePool_140781c30* pool, TreeNode** nodePtr, void* context, bool release)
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
				FUN_140781c30(pool, child, context, release);
				++child;
			} while (--count);
			FUN_140781c30(pool, child, context, release);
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
}   // namespace f4m_140781c30

// @f4 0x140781da0
namespace f4m_140781da0 {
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

class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140781da0
void BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::ConstructItems<const BSFastNavmeshTriLocation&>(
    unsigned aiStartIndex, unsigned aiCount, const BSFastNavmeshTriLocation& aP0)
{
    BSFastNavmeshTriLocation* next = static_cast<BSFastNavmeshTriLocation*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSFastNavmeshTriLocation(aP0);
}
}   // namespace f4m_140781da0

// @f4 0x140781ee0
namespace f4m_140781ee0 {
int32_t FUN_140781ee0(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_140781ee0

// @f4 0x140781f30
namespace f4m_140781f30 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    float m0;
    uint8_t pad4[0x4c];
    Object4* m50;
    Object5* m58;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    uint8_t pad0[0x50];
    void* m50;
};

struct Object6
{
    uint8_t pad0[0x40];
    void* m40;
};

extern "C" Object6* FUN_140784b90(void*);
extern "C" unsigned char FUN_140784d40(void*, void*, void*);
extern "C" void FUN_1407854d0(void*, void*, void*);

int FUN_140781f30(Object* aiKey, void* afCost, float arHelper, void* arpRetNode, Object2* apArg5)
{
    int value7;
    if ((FUN_140784d40(&aiKey->m50, &afCost, apArg5)) != 0)
    {
        if (arHelper >= apArg5->m0->m0)
        {
            value7 = 2;
        }
        else
        {
            Object3* value3 = apArg5->m0;
            if (value3->m50 != 0)
            {
                value3->m50->m0 = value3->m58;
            }
            if (value3->m58 != 0)
            {
                value3->m58->m50 = value3->m50;
            }
            value3->m50 = 0;
            value3->m58 = 0;
            apArg5->m0->m0 = arHelper;
            value7 = 1;
        }
    }
    else
    {
        Object6* value = FUN_140784b90(arpRetNode);
        apArg5->m0 = (Object3*)value;
        value->m40 = afCost;
        apArg5->m0->m0 = arHelper;
        FUN_1407854d0(&aiKey->m50, &afCost, apArg5);
        value7 = 0;
    }
    return value7;
}
}   // namespace f4m_140781f30
