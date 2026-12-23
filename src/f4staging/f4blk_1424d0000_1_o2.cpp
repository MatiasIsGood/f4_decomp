// src/f4staging/f4blk_1424d0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <stdint.h>

// @f4 0x1424d1540
namespace f4m_1424d1540 {
// src: PC_PDB_2019, direction argument to ComputeTangentPoints
enum ANGLE_DIRECTION
{
    kLeft,
    kRight
};

// src: PC_PDB_2019
struct Sphere
{
    float centerX;
    float centerY;
    float centerZ;
    float radius;
};

// src: PC_PDB_2019, sine and cosine components of a planar angle
struct AngleSinCos
{
    float sine;
    float cosine;

    // src: reasoned from the sine and cosine of the angle
    void Set(float newSine, float newCosine)
    {
        sine = newSine;
        cosine = newCosine;
    }
};

// src: PC_PDB_2019, fields used for tangent selection
struct BSPathSmootherPOV
{
    enum POV_TYPE
    {
        kStart = 0,
        kSphere = 1,
        kCorner = 2,
        kPortal = 3,
        kStartCorner = 8,
        kGoalPortal = 9
    };

    // src: reasoned from the point types requiring an entry turn test
    bool IsCircle() const
    {
        return eType == kStart || eType == kSphere;
    }

    // src: reasoned from the direct corner traversal
    bool IsCorner() const
    {
        return eType == kCorner;
    }

    POV_TYPE eType;
    Sphere SphereData;
};

// src: PC_PDB_2019
struct BSPathSmootherPOVNode
{
    const BSPathSmootherPOV& rPOV;
    ANGLE_DIRECTION eDir;
};

// src: PC_PDB_2019, angular fields of a link
struct BSPathSmootherPOVLink
{
    AngleSinCos ExitAngle;
    AngleSinCos EntryAngle;
};

// src: PC_PDB_2019 0x1424c8ce0
class BSNavmeshMath
{
public:
    // src: reasoned from the tangent directions, angles, and side indices
    struct CCTResult
    {
        unsigned int side;
        float directionX;
        float directionY;
        AngleSinCos angle;
    };

    struct CCTResults
    {
        unsigned int count;
        CCTResult tangents[2];
    };

    static int ComputeTangentPoints(const Sphere& from, const Sphere& to, ANGLE_DIRECTION direction, CCTResults& results);
};

extern const AngleSinCos DAT_1438ad398;

namespace
{
    // src: PC_PDB_2019, output layout of FindValidTangents
    struct BSPathSmootherPOVTangent
    {
        float directionX;
        float directionY;
        AngleSinCos angle;
        unsigned int side;

        // src: reasoned from the start direction of the traversal
        void SetDirection(float x, float y)
        {
            directionX = x;
            directionY = y;
        }
    };

    // src: reasoned from the sine and cosine of the relative turn
    inline unsigned int GetTurnQuadrant(float directionX, float directionY, float sine, float cosine,
        ANGLE_DIRECTION direction)
    {
        float dot = directionX * sine + directionY * cosine;
        float cross = directionY * sine - directionX * cosine;
        unsigned int quadrant = 0;
        if (!(cross >= 0.0f))
            quadrant = 3;
        if (!(dot >= 0.0f))
            quadrant ^= 1;
        if (direction == kRight)
            quadrant -= 2;
        return quadrant;
    }

    // src: PC_PDB_2019 0x1424d1540
    unsigned int FindValidTangents(const BSPathSmootherPOVNode& arParentPOVNode,
        const BSPathSmootherPOVLink& arParentPOVLink, const BSPathSmootherPOV& arThisPOV,
        BSPathSmootherPOVTangent* const apOutTraversals)
    {
        unsigned int validCount = 0;
        if ((arParentPOVNode.rPOV.IsCorner() ||
                arParentPOVNode.rPOV.eType == BSPathSmootherPOV::kStartCorner) &&
            (arThisPOV.eType == BSPathSmootherPOV::kPortal ||
                arThisPOV.eType == BSPathSmootherPOV::kGoalPortal))
        {
            validCount = 1;
            apOutTraversals[0].SetDirection(0.0f, 1.0f);
            apOutTraversals[0].angle.sine = 0.0f;
            apOutTraversals[0].angle.cosine = 1.0f;
            apOutTraversals[0].side = 0;
        }
        else
        {
            BSNavmeshMath::CCTResults tangentResults;
            unsigned int count = BSNavmeshMath::ComputeTangentPoints(
                arParentPOVNode.rPOV.SphereData, arThisPOV.SphereData, arParentPOVNode.eDir, tangentResults);
            for (const BSNavmeshMath::CCTResult* tangent = tangentResults.tangents; count >= 1; ++tangent, --count)
            {
                const AngleSinCos& entry = arParentPOVNode.rPOV.IsCorner()
                    ? DAT_1438ad398
                    : arParentPOVLink.EntryAngle;
                float sine = entry.sine;
                float cosine = entry.cosine;
                float directionX = tangent->directionX;
                float directionY = tangent->directionY;

                if (!arParentPOVNode.rPOV.IsCircle() ||
                    GetTurnQuadrant(directionX, directionY, sine, cosine, arParentPOVNode.eDir) <= 1)
                {
                    BSPathSmootherPOVTangent& out = apOutTraversals[validCount++];
                    out.SetDirection(directionX, directionY);
                    out.angle.Set(tangent->angle.sine, tangent->angle.cosine);
                    out.side = tangent->side;
                }
            }
        }
        return validCount;
    }
}
}   // namespace f4m_1424d1540

// @f4 0x1424d16b0
namespace f4m_1424d16b0 {
// src: PC_PDB_2019 0x1424d16b0

struct AngleSinCos
{
public:
    AngleSinCos(const AngleSinCos& aSrc) : fCos(aSrc.fCos), fSin(aSrc.fSin) {}

    float fCos;    // 0x00
    float fSin;    // 0x04
};

enum ANGLE_DIRECTION : int;

struct AngleSinCosArc
{
    AngleSinCosArc(AngleSinCos aStart, AngleSinCos aEnd, ANGLE_DIRECTION aDirection)
        : start(aStart), end(aEnd), direction(aDirection) {}

    AngleSinCos start;          // 0x00
    AngleSinCos end;            // 0x08
    ANGLE_DIRECTION direction;  // 0x10
};

class BSScrapArrayAllocator
{
public:
    virtual void* Allocate(uint32_t count, uint32_t itemSize);
    virtual void Deallocate();

    void* data;         // 0x08
    uint32_t capacity;  // 0x10
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class P0, class P1, class P2>
    void ConstructItem(unsigned int uiIndex, P0 aP0, P1 aP1, P2 aP2)
    {
        T* pEntry = static_cast<T*>(data) + uiIndex;
        if (pEntry)
            new (pEntry) T(aP0, aP1, aP2);
    }

    template <class P0, class P1, class P2>
    unsigned int Add(P0 aP0, P1 aP1, P2 aP2)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        unsigned int uiIndex = AddUninitialized(kFunctor, capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            ConstructItem(uiIndex, aP0, aP1, aP2);
        return uiIndex;
    }
};

typedef BSTArray<AngleSinCosArc, BSScrapArrayAllocator> AngleSinCosArcArray;

template unsigned int AngleSinCosArcArray::Add<AngleSinCos, AngleSinCos, ANGLE_DIRECTION>(
    AngleSinCos aP0, AngleSinCos aP1, ANGLE_DIRECTION aP2);
}   // namespace f4m_1424d16b0

// @f4 0x1424d1760
namespace f4m_1424d1760 {
// src: PC_PDB_2019 0x1424d1760

class BSNavmesh;

struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& aSrc)
        : pNavMesh(aSrc.pNavMesh), usTriangle(aSrc.usTriangle) {}

    BSNavmesh* pNavMesh;        // 0x00
    unsigned short usTriangle;  // 0x08
};

struct BSFastNavmeshVertHandle
{
    BSFastNavmeshVertHandle(const BSFastNavmeshVertHandle& aSrc)
        : pNavMesh(aSrc.pNavMesh), usVertex(aSrc.usVertex) {}

    BSNavmesh* pNavMesh;    // 0x00
    unsigned short usVertex; // 0x08
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& aSrc)
        : BSFastNavmeshTriHandle(aSrc), iEdgeIndex(aSrc.iEdgeIndex) {}

    int iEdgeIndex;  // 0x10
};

struct PathEdgeVert
{
    PathEdgeVert(BSFastNavmeshVertHandle aVert, BSFastNavmeshEdgeHandle aEdge)
        : vert(aVert), edge(aEdge) {}

    BSFastNavmeshVertHandle vert;   // 0x00
    BSFastNavmeshEdgeHandle edge;   // 0x10
};

class BSScrapArrayAllocator
{
public:
    virtual void* Allocate(uint32_t count, uint32_t itemSize);
    virtual void Deallocate();

    void* data;         // 0x08
    uint32_t capacity;  // 0x10
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class P0, class P1>
    void ConstructItem(unsigned int uiIndex, P0 aP0, P1 aP1)
    {
        T* pEntry = static_cast<T*>(data) + uiIndex;
        if (pEntry)
            new (pEntry) T(aP0, aP1);
    }

    template <class P0, class P1>
    unsigned int Add(P0 aP0, P1 aP1)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        unsigned int uiIndex = AddUninitialized(kFunctor, capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            ConstructItem(uiIndex, aP0, aP1);
        return uiIndex;
    }
};

typedef BSTArray<PathEdgeVert, BSScrapArrayAllocator> PathEdgeVertArray;

template unsigned int PathEdgeVertArray::Add<BSFastNavmeshVertHandle, BSFastNavmeshEdgeHandle>(
    BSFastNavmeshVertHandle aP0, BSFastNavmeshEdgeHandle aP1);
}   // namespace f4m_1424d1760

// @f4 0x1424d1800
namespace f4m_1424d1800 {
// src: PC_PDB_2019 0x1424d1800
class BSScrapArrayAllocator { };

struct BSFastNavmeshTriHandle {
    uint64_t surfaceId;
    uint16_t vertexIndex;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;
};

template <class T, class Allocator>
struct BSTArray : Allocator {
    void* unk0;
    T* data;
    uint32_t capacity;
    uint32_t pad;
    BSTArrayBase entries;

    unsigned int Add(const T& value);
};

// Real name: AddUnique<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator>
// src: PC_PDB_2019 0x1424d1800
unsigned int FUN_1424d1800(BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>& arArray,
                           BSFastNavmeshEdgeHandle const& arValue) {
    unsigned int index = 0xFFFFFFFF;
    unsigned int count = arArray.entries.size;
    for (unsigned int i = 0; i < count && index == 0xFFFFFFFF; ++i) {
        if (arArray.data[i].surfaceId == arValue.surfaceId &&
            arArray.data[i].vertexIndex == arValue.vertexIndex &&
            arArray.data[i].iEdgeIndex == arValue.iEdgeIndex)
            index = i;
    }
    unsigned int result = index;
    if (result == 0xFFFFFFFF)
        result = arArray.Add(arValue);
    return result;
}
}   // namespace f4m_1424d1800

// @f4 0x1424d1880
namespace f4m_1424d1880 {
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
    T* Allocate(const U& arU0);
};

// src: PC_PDB_2019 0x1424d1880
template <class T, class Alloc, unsigned int Capacity>
template <class U>
T* BSTObjectArena<T, Alloc, Capacity>::Allocate(const U& arU0)
{
    return new (Reserve()) T(arU0);
}

template AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>*
BSTObjectArena<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>, BSTObjectArenaHeapAlloc, 512>::Allocate<BSPathSmootherPOVNode>(const BSPathSmootherPOVNode& arU0);
}   // namespace f4m_1424d1880

// @f4 0x1424d18e0
namespace f4m_1424d18e0 {
struct Array_1424d18e0 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void FUN_141b10f40(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Makes room for `extra` more 0x60-byte items in a scrap-heap array (FUN_141b10f40) when its capacity is too small.
void FUN_1424d18e0(Array_1424d18e0* array, uint32_t extra)
{
    uint32_t needed = array->size + extra;
    uint32_t capacity = array->capacity;
    if (needed > capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
        FUN_141b10f40(array, functor, capacity, needed, 0x60);
    }
}
}   // namespace f4m_1424d18e0

// @f4 0x1424d1920
namespace f4m_1424d1920 {
struct Array_1424d1920 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void FUN_141b10f40(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Makes room for `extra` more 16-byte items in a scrap-heap array (FUN_141b10f40) when its capacity is too small.
void FUN_1424d1920(Array_1424d1920* array, uint32_t extra)
{
    uint32_t needed = array->size + extra;
    uint32_t capacity = array->capacity;
    if (needed > capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
        FUN_141b10f40(array, functor, capacity, needed, 0x10);
    }
}
}   // namespace f4m_1424d1920

// @f4 0x1424d1960
namespace f4m_1424d1960 {
class ScrapHeap;

struct AngleSinCos { float fCos, fSin; };
enum ANGLE_DIRECTION : int;
struct AngleSinCosArc {
    AngleSinCos Start, End;
    ANGLE_DIRECTION Dir;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

extern void FUN_141b11260(void* apBuffer1, void* apBuffer2, void* apBufferTemp, unsigned int aiElemSize);

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T, A>&, const F&, unsigned, unsigned);

typedef int ArcOrder(const AngleSinCosArc&, const AngleSinCosArc&);

template <>
// src: PC_PDB_2019 0x1424d1960
unsigned ArrayPartitionRecursive<AngleSinCosArc, ArcOrder, BSScrapArrayAllocator>(BSTArray<AngleSinCosArc, BSScrapArrayAllocator>& arArray,
                                 ArcOrder& arFunctor, unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const AngleSinCosArc& pivot = arArray[aiLowIndex];
    unsigned char temporary[sizeof(AngleSinCosArc)];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last)
            FUN_141b11260(&arArray[left], &arArray[last], temporary, sizeof(temporary));
    }
    FUN_141b11260(&arArray[aiLowIndex], &arArray[last], temporary, sizeof(temporary));
    return last;
}
}   // namespace f4m_1424d1960

// @f4 0x1424d1a50
namespace f4m_1424d1a50 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t FUN_1424d1960(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void FUN_1424d1a50(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = FUN_1424d1960(sorter, data, low, high);
            if (pivot != 0)
                FUN_1424d1a50(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace f4m_1424d1a50

// @f4 0x1424d1ae0
namespace f4m_1424d1ae0 {
void FUN_141b11260(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_1424d1ae0(int64_t argument1,uint32_t argument2,uint32_t argument3)



{

  uint8_t value1 [96];

  

  if (argument2 < argument3) {

    do {

      FUN_141b11260((uint64_t)((uint64_t)argument2 * 0x60 + *(int64_t *)(argument1 + 8)),(uint64_t)(

                    (uint64_t)argument3 * 0x60 + *(int64_t *)(argument1 + 8)),(uint64_t)(value1),(uint64_t)(0x60));

      argument2 = argument2 + 1;

      argument3 = argument3 - 1;

    } while (argument2 < argument3);

  }

  return;

}
}   // namespace f4m_1424d1ae0

// @f4 0x1424d1b50
namespace f4m_1424d1b50 {
struct Entry16_1424d1b50 {
    uint64_t unk00;
    uint64_t unk08;
};

struct EntryArray_1424d1b50 {
    BSTArrayBase base;
    BSTArrayHeapAllocator allocator;
};

void FUN_141b11260(void* dest, void* src, void* temp, uint32_t size);

void FUN_1424d1b50(EntryArray_1424d1b50* array, uint32_t first, uint32_t last)
{
    if (first >= last)
        return;

    uint32_t i = first;
    uint32_t j = last;
    do {
        Entry16_1424d1b50 temp;
        FUN_141b11260(
            static_cast<char*>(array->allocator.data) + (uint64_t)i * 16,
            static_cast<char*>(array->allocator.data) + (uint64_t)j * 16,
            &temp,
            sizeof(Entry16_1424d1b50));
        ++i;
        --j;
    } while (i < j);
}
}   // namespace f4m_1424d1b50

// @f4 0x1424d1bb0
namespace f4m_1424d1bb0 {
// src: reasoned name unknown; kept as the placeholder.

class ScrapHeap
{
public:
    void FUN_141b14580(void* p);
};

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager DAT_1438cc980;   // the engine memory manager
extern int32_t DAT_1438cce00;         // its initialisation state
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

// A scrap-heap array of scrap-heap blocks.
struct BlockArray1424d1bb0 : BSScrapArrayAllocator, BSTArrayBase
{
    void** begin() { return size == 0 ? 0 : (void**)data; }
    void** end() { return size == 0 ? 0 : (void**)data + size; }

    void FUN_1424d1bb0(bool freeMemory);
};

void BlockArray1424d1bb0::FUN_1424d1bb0(bool freeMemory)
{
    for (void* block : *this)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.GetThreadScrapHeap()->FUN_141b14580(block);
    }
    if (data)
    {
        if (freeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace f4m_1424d1bb0

// @f4 0x1424d1c80
namespace f4m_1424d1c80 {
// Applies one removal step through the shared array helper.  src: reasoned name
extern "C" void FUN_1424d1ce0(void* self, void* entry, void* arg, bool flag);

// Releases one list node through the memory manager.  src: reasoned name
extern "C" void FUN_141b137e0(void* self, void* node);

// One node of the list: the link to the next node is far into the record.
// src: reasoned name
struct ListNode
{
    uint8_t unknown000[0x540];  // 0x000
    ListNode* next;             // 0x540
};

// The object cleared here.  src: reasoned name
struct ClearTarget
{
    uint32_t count;        // 0x00
    uint8_t unknown004[0x04];
    uint64_t item;         // 0x08
    ListNode* head;        // 0x10
};

// Clears the entry and, when asked, releases every node of the list.
// src: reasoned name
void FUN_1424d1c80(ClearTarget* self, void* arg, bool releaseList)
{
    FUN_1424d1ce0(self, &self->item, arg, releaseList);

    if (releaseList) {
        ListNode* node = self->head;
        while (node != NULL) {
            ListNode* current = node;
            node = node->next;
            FUN_141b137e0(self, current);
        }
    }

    self->count = 0;
}
}   // namespace f4m_1424d1c80

// @f4 0x1424d1ce0
namespace f4m_1424d1ce0 {
struct TreeEntry_1424d1ce0
{
	uint64_t key;
	uint64_t value;
};

struct TreeNode
{
	TreeEntry_1424d1ce0 entries[84];
	TreeNode* children[85];   // children[0] doubles as the free-list link
	uint32_t count;
};

struct TreePool_1424d1ce0
{
	uint32_t unk00;
	uint32_t unk04;
	uint64_t unk08;
	TreeNode* freeList;
};

void FUN_141b137e0(TreePool_1424d1ce0* pool, TreeNode* node);

void FUN_1424d1ce0(TreePool_1424d1ce0* pool, TreeNode** nodePtr, void* context, bool release)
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
				FUN_1424d1ce0(pool, child, context, release);
				++child;
			} while (--count);
			FUN_1424d1ce0(pool, child, context, release);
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
}   // namespace f4m_1424d1ce0

// @f4 0x1424d1e70
namespace f4m_1424d1e70 {
class BSNavmeshInfo;
class ScrapHeap;

struct MeshTriangle {
    BSNavmeshInfo *mesh;
    unsigned short triangle;
    MeshTriangle(const MeshTriangle &src) : mesh(src.mesh), triangle(src.triangle) {}
};

struct TriangleReference {
    MeshTriangle location;
    unsigned edge;
};

struct PathPosition {
    float x;
    float y;
    float z;
    PathPosition(const PathPosition &src) : x(src.x), y(src.y), z(src.z) {}
};

struct PathEndpoint {
    TriangleReference triangle;
    PathPosition point;
};

struct PathSegment {
    PathPosition position;
    unsigned index;
    PathEndpoint start;
    PathEndpoint end;
};

struct PathSegmentStorage {
    ScrapHeap *heap;
    PathSegment *entries;
};

void FUN_1424d1e70(PathSegmentStorage *storage, unsigned int start, unsigned int count,
                   const PathSegment &segment) {
    PathSegment *dest = storage->entries + start;
    for (unsigned int i = 0; i < count; ++i, ++dest)
        new (dest) PathSegment(segment);
}
}   // namespace f4m_1424d1e70
