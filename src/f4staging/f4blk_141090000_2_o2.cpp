// src/f4staging/f4blk_141090000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x141092000
namespace f4m_141092000 {
extern "C" void FUN_140d0a110(void* self, uint32_t count);

struct Src_141092000 {
    float f00;
    float f04;
    float f08;
    float f0c;
};

struct Dst_141092000 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void FUN_141092000(Src_141092000* src, Dst_141092000* dst)
{
    uint32_t idx = dst->size + 4;
    float f = src->f00;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    *reinterpret_cast<float*>(dst->data + dst->size) = f;
    dst->size = idx;

    idx += 4;
    f = src->f04;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    *reinterpret_cast<float*>(dst->data + dst->size) = f;
    dst->size = idx;

    idx += 4;
    f = src->f08;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    *reinterpret_cast<float*>(dst->data + dst->size) = f;
    dst->size = idx;

    idx += 4;
    f = src->f0c;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    *reinterpret_cast<float*>(dst->data + dst->size) = f;
    dst->size = idx;
}
}   // namespace f4m_141092000

// @f4 0x1410920d0
namespace f4m_1410920d0 {
uint64_t FUN_140d06e20(uint64_t, uint64_t, uint32_t, uint32_t);

uint64_t FUN_1410920d0(uint64_t arg1, uint64_t arg2)
{
    FUN_140d06e20(arg2, arg1, 4, 4);
    FUN_140d06e20(arg2, arg1 + 0x4, 4, 4);
    FUN_140d06e20(arg2, arg1 + 0x8, 4, 4);
    return FUN_140d06e20(arg2, arg1 + 0xc, 4, 4);
}
}   // namespace f4m_1410920d0

// @f4 0x141092150
namespace f4m_141092150 {
struct Object;

struct Object
{
	void** pVtable;
};

extern unsigned __int64 DAT_145ad8390;
extern void* DAT_142d64120[];
void FUN_141095750(unsigned __int64, Object*);
void FUN_14108a530(Object*);

void FUN_141092150(Object* apThis)
{
	apThis->pVtable = DAT_142d64120;
	FUN_141095750(DAT_145ad8390, apThis);
	FUN_14108a530(apThis);
}
}   // namespace f4m_141092150

// @f4 0x1410923d0
namespace f4m_1410923d0 {
uint64_t FUN_14001de60(uint64_t, uint64_t);
uint64_t FUN_140d06bc0(uint64_t, uint64_t);
uint64_t FUN_1410920d0(uint64_t, uint64_t);
uint64_t FUN_140d06e20(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t FUN_1410958c0(uint64_t, uint64_t);

extern uint64_t DAT_145ad8390;

uint64_t FUN_1410923d0(uint64_t arg1, uint64_t arg2)
{
    FUN_14001de60(arg2, arg1 + 0x10);
    FUN_140d06bc0(arg2, arg1 + 0x14);
    FUN_1410920d0(arg1 + 0x18, arg2);
    FUN_140d06e20(arg2, arg1 + 0x28, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
    const uint64_t value5 = DAT_145ad8390;
    return FUN_1410958c0(value5, arg1);
}
}   // namespace f4m_1410923d0

// @f4 0x141092440
namespace f4m_141092440 {
extern uint32_t DAT_145ad8654, DAT_145ad8650;
extern const char DAT_142d64148[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatTargetLocation; caches the registered type ID.
uint32_t FUN_141092440() {
    if (!(DAT_145ad8654 & 1)) {
        DAT_145ad8654 |= 1;
        return DAT_145ad8650 = FUN_14108a550(DAT_142d64148);
    }
    return DAT_145ad8650;
}
}   // namespace f4m_141092440

// @f4 0x1410925f0
namespace f4m_1410925f0 {
class CombatPathBuilder;
class CombatTargetLocationSearchResult;
class ScrapHeap;

// src: RTTI for BSTArrayBase::IAllocatorFunctor
extern const void* const DAT_142c496c8;

// src: reasoned from the two navmesh virtual slots
class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t QNavmeshID() const;
};

// src: reasoned from the triangle key calculation
struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

// src: PC_PDB_2019 0x1410925f0
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};

// src: reasoned from the path node's location and parent link
struct CombatNavmeshSearchNode {
    BSFastNavmeshTriLocation TriangleLocation;
    NiPoint3 EntryLocation;
    uint32_t uiFlags;
};

// src: reasoned from the navmesh triangle and edge indices
struct BSFastNavmeshEdgeHandle {
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
    uint16_t usEdge;
};

// src: PC_PDB_2019 0x1411e6a60
template <class Node, class Edge>
struct AStarNode {
    uint64_t uiKey;
    Node Data;
    Edge Link;
    float fCost;
    float fHeuristic;
    const AStarNode* pParent;
};

// src: reasoned from the allocator and size subobjects
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, private BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

// src: reasoned from the search's node arena and map
template <class Node, class Edge, unsigned int Links>
class AStarSearch {
protected:
    typedef AStarNode<Node, Edge> PathNode;

    virtual ~AStarSearch();

    struct NodeArena {
        void* pActiveBlock;
        void* pFreeBlock;
        uint32_t uiBlockCount;
        uint32_t uiFreeCount;
    };

    struct NodeMap {
        void* pRoot;
        void* pFirstLeaf;
        NodeArena BranchArena;
        NodeArena LeafArena;
        uint32_t uiSize;
        uint32_t uiHeight;
    };

    NodeArena SearchNodes;
    NodeMap SearchNodeMap;
    BSTArray<const PathNode*> OpenListArray;
    BSTArray<const PathNode*> ClosedListArray;
    BSTArray<const PathNode*> GoalListArray;
    Node StartNode;
    Node GoalNode;
    const PathNode* pCurrentNode;
    const PathNode* pLastSearchedNode;
    const PathNode* pBestNode;
    const PathNode* pGoalNode;
    uint32_t uiExpandedNodeCount;
    uint32_t uiSearchLimit;
    const PathNode* pStartNode;
    const PathNode* pNextNode;
    BSTArray<Edge> LinkArray;
    float fBestCost;
    float fSearchCost;
};

// src: reasoned from the reference count and request start position
class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();
    uint32_t uiRefCount;
    uint32_t uiFlags;
    NiPoint3 Start;
};

// src: PC_PDB_2019 0x1410925f0
class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    const PathNode* GetLastSearchedNode() const { return pLastSearchedNode; }

    CombatPathBuilder* pBuilder;
    const CombatPathingRequest* spRequest;
    BSTArray<CombatNavmeshSearchNode> NodeArray;
    BSTArray<BSFastNavmeshEdgeHandle> LinkArray;
    BSTArray<CombatNavmeshSearchNode> WaypointArray;
    const PathNode* pAlternateGoalNode;
    uint32_t eState;
};

// src: reasoned from the cached triangle key and point
struct CombatTargetLocationData {
    uint32_t uiTriangleKey;
    NiPoint3 TargetLocation;
    float fRadius;
    NiPoint3 Location;
};

// src: reasoned from the polymorphic, reference-counted combat object
class CombatObject {
protected:
    virtual ~CombatObject();
    uint32_t uiRefCount;
};

// src: PC_PDB_2019 0x1410925f0
class CombatTargetLocationSearch : public CombatObject {
public:
    enum STATE { kSearching };

    bool FindGoal(const BSFastNavmeshTriLocation& arTriangleLocation, const CombatNavmeshSearch* apSearch);
    bool ReserveGoalLocation(uint32_t index);

    CombatTargetLocationSearchResult* pTargetLocationSearchResult;
    BSTArray<uint32_t> GoalTriangleKeyArray;
    BSTArray<CombatTargetLocationData> GoalLocationArray;
    uint32_t hActor;
    uint32_t hTarget;
    uint32_t uiTargetID;
    NiPoint3 TargetLocation;
    float fDistance;
    float fActorSize;
    STATE eState;
    uint32_t uiGoalLocationIndex;
    BSSpinLock ResultLock;
};

void FUN_141b10d00(BSTArrayBase* array);
void FUN_141b10fc0(BSTArrayBase* array);
bool FUN_141b10d50(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                  uint32_t itemSize);
bool FUN_141b10e10(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                  uint32_t capacity, uint32_t index, uint32_t itemSize);

// src: PC_PDB_2019 0x141b114b0
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pHeap(nullptr), pData(nullptr), uiCapacity(0) {}
    void Deallocate();

    ScrapHeap* pHeap;
    void* pData;
    uint32_t uiCapacity;
};

// src: PC_PDB_2019 0x141097d80
template <class First, class Second>
struct BSTTuple {
    BSTTuple(First first, Second second) : first(first), second(second) {}

    First first;
    Second second;
};

typedef BSTTuple<float, uint32_t> LocationIndexDistance;

// src: reasoned from the distance-sorted scratch array
class LocationDistanceArray : private BSScrapArrayAllocator, private BSTArrayBase {
public:
    explicit LocationDistanceArray(uint32_t count) {
        FUN_141b10d00(this);
        FUN_141b10d50(this, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), count,
                      sizeof(LocationIndexDistance));
    }

    void Clear() {
        if (pData) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    uint32_t GetSize() const { return size; }

    LocationIndexDistance& operator[](uint32_t index) {
        return static_cast<LocationIndexDistance*>(pData)[index];
    }

    void Insert(uint32_t index, float distance, uint32_t locationIndex) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        const bool inserted = FUN_141b10e10(this, functor, pData, uiCapacity, index,
                                             sizeof(LocationIndexDistance));
        // Restore the base dispatch table when the allocator functor leaves scope.
        // The shared functor declaration has a trivial destructor.
        const void* baseVtable = &DAT_142c496c8;
        memcpy(&functor, &baseVtable, sizeof(baseVtable));
        if (inserted) {
            LocationIndexDistance* slot = static_cast<LocationIndexDistance*>(pData) + index;
            if (slot) {
                new (slot) LocationIndexDistance(distance, locationIndex);
            }
        }
    }
};

// src: PC_PDB_2019 0x141097c60
template <class T>
struct ArrayQuickSortFunctor {
    bool operator()(const T& left, const T& right) const { return left > right; }
};

// src: PC_PDB_2019 0x141097d80
namespace TupleUtils {
template <class First, class Second>
struct FirstObjectSortingFunctor {
    bool operator()(const BSTTuple<First, Second>& left, const BSTTuple<First, Second>& right) const {
        return left.first > right.first;
    }
};
}

// src: PC_PDB_2019 0x141097c60
template <class Array, class Value, class Compare>
inline uint32_t FindFirstGreaterEqualSorted(Array& array, Value& value, Compare& compare, bool* exact = nullptr) {
    const uint32_t count = array.GetSize();
    uint32_t index = UINT32_MAX;
    if (exact)
        *exact = false;
    if (count == 0) {
        index = 0;
    } else {
        int last = static_cast<int>(count) - 1;
        int first = 0;
        while (first <= last && index == UINT32_MAX) {
            const int middle = first + ((last - first) >> 1);
            const Value& element = array[middle];
            if (!compare(value, element)) {
                if (compare(element, value)) {
                    last = middle - 1;
                } else {
                    index = middle;
                    if (exact)
                        *exact = true;
                }
            } else {
                first = middle + 1;
            }
        }
        if (index == UINT32_MAX)
            index = first;
    }
    return index;
}

// src: PC_PDB_2019 0x1410925f0
bool CombatTargetLocationSearch::FindGoal(const BSFastNavmeshTriLocation& arTriangleLocation,
                                          const CombatNavmeshSearch* apSearch) {
    if (eState == kSearching) {
        uint32_t triangleKey = (arTriangleLocation.pNavMesh->QNavmeshID() << 16) |
                                     arTriangleLocation.usTriangle;
        bool exact;
        ArrayQuickSortFunctor<uint32_t> compareKeys;
        const uint32_t keyIndex = FindFirstGreaterEqualSorted(GoalTriangleKeyArray, triangleKey, compareKeys, &exact);
        if ((exact ? keyIndex : UINT32_MAX) != UINT32_MAX) {
            const auto* parent = apSearch->GetLastSearchedNode()->pParent;
            const NiPoint3& origin = parent ? parent->Data.TriangleLocation.Location : apSearch->spRequest->Start;
            const float originX = origin.x;
            const float originY = origin.y;
            const float originZ = origin.z;

            LocationDistanceArray LocationIndexDistanceArray(GoalLocationArray.GetSize());
            for (uint32_t index = 0; index < GoalLocationArray.GetSize(); ++index) {
                if (GoalLocationArray[index].uiTriangleKey == triangleKey) {
                    const CombatTargetLocationData& location = GoalLocationArray[index];
                    const float dx = location.Location.x - originX;
                    const float dy = location.Location.y - originY;
                    const float dz = location.Location.z - originZ;
                    float distance = dx * dx;
                    distance += dy * dy;
                    distance += dz * dz;
                    LocationIndexDistance entry(distance, index);
                    TupleUtils::FirstObjectSortingFunctor<float, uint32_t> compareDistances;
                    const uint32_t position =
                        FindFirstGreaterEqualSorted(LocationIndexDistanceArray, entry, compareDistances);
                    if (position != UINT32_MAX)
                        LocationIndexDistanceArray.Insert(position, distance, index);
                }
            }

            for (uint32_t index = 0; index < LocationIndexDistanceArray.GetSize(); ++index) {
                if (ReserveGoalLocation(LocationIndexDistanceArray[index].second))
                    break;
            }
            LocationIndexDistanceArray.Clear();
        }
    }
    return eState != kSearching;
}
}   // namespace f4m_1410925f0
