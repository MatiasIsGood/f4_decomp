// src/f4staging/f4blk_1411e0000_6_f5_mbsscraparray-bstarrayheap-bstarray-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include <float.h>
#include <stdlib.h>
#include <new>

// @f4 0x1411e6c20
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_1411e6c20 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class BSNavmeshInfo;
struct FindTriangleForLocationFilter;
struct BSFastNavmeshTriLocation;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (Allocator::QBuffer()) {
            Allocator::Deallocate();
            size = 0;
        }
    }

    T& operator[](uint32_t index) { return static_cast<T*>(Allocator::QBuffer())[index]; }

    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::QAllocSize(), sizeof(T));
        if (index != 0xFFFFFFFF)
            new (&static_cast<T*>(Allocator::QBuffer())[index]) T(item);
        return index;
    }

    template<class A0, class A1> uint32_t Add(A0 arg0, A1 arg1);
};

class BSPathingLocation
{
public:
    BSPathingLocation();
    BSPathingLocation(const BSPathingLocation& source);
    BSPathingLocation(const NiPoint3& point, const BSPathingLocation& source);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& source);

    bool HasNavMeshData() const;
    void ClearTriangleData();
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter& filter);
    bool GetFastNavMeshTriLocation(BSFastNavmeshTriLocation& location) const;

    NiPoint3 Location;   // 0x00
    const BSNavmeshInfo* pNavMesh;   // 0x10
    const void* pNavMeshes;   // 0x18
    BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount> spCell;   // 0x20
    unsigned short usTriangle;   // 0x28
    unsigned char uiFlags;   // 0x2a
    unsigned char uiClientData;   // 0x2b
};

class BSPathingNode : public BSPathingLocation
{
public:
    BSPathingNode(const BSPathingNode& source);
    bool IsTeleportDoorNode() const;

    uint64_t unk30;   // 0x30
    uint64_t unk38;   // 0x38
    uint64_t unk40;   // 0x40
};

struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& source) : pNavMesh(source.pNavMesh), usTriangle(source.usTriangle) {}
    bool operator==(const BSFastNavmeshTriHandle& other) const { return usTriangle == other.usTriangle && pNavMesh == other.pNavMesh; }

    const BSNavmeshInfo* pNavMesh;   // 0x00
    unsigned short usTriangle;   // 0x08
};

struct BSFastNavmeshTriLocation
{
    BSFastNavmeshTriHandle Triangle;   // 0x00
    NiPoint3 Location;   // 0x10
};

struct BSFastNavmeshEdgeHandle
{
    BSFastNavmeshEdgeHandle(const BSFastNavmeshTriHandle& triangle, int edge) { Triangle.usTriangle = triangle.usTriangle; Triangle.pNavMesh = triangle.pNavMesh; iEdge = edge; }
    // Q14: builds an edge handle from a navmesh, a triangle index and an edge
    BSFastNavmeshEdgeHandle(const BSNavmeshInfo* navMesh, unsigned short triangle, int edge) { Triangle.usTriangle = triangle; Triangle.pNavMesh = navMesh; iEdge = edge; }

    BSFastNavmeshTriHandle Triangle;   // 0x00
    int iEdge;   // 0x10
};

struct BSFastNavmeshEdgeLocation
{
    BSFastNavmeshEdgeLocation(const BSFastNavmeshTriLocation& triangle, int edge) : Edge(triangle.Triangle, edge), Location(triangle.Location) {}
    // Q14: builds an edge location from its parts
    BSFastNavmeshEdgeLocation(const BSNavmeshInfo* navMesh, unsigned short triangle, int edge, const NiPoint3& location) : Edge(navMesh, triangle, edge), Location(location) {}

    BSFastNavmeshEdgeHandle Edge;   // 0x00
    NiPoint3 Location;   // 0x18
};

struct FindTriangleForLocationFilter
{
    virtual ~FindTriangleForLocationFilter() {}
    virtual bool Filter(const BSNavmeshInfo* navmesh, unsigned short triangle) = 0;
};

struct FindTriangleForLocationTraversableFilter : public FindTriangleForLocationFilter
{
    FindTriangleForLocationTraversableFilter(unsigned char flags, float minimum, float maximum);
    bool Filter(const BSNavmeshInfo* navmesh, unsigned short triangle);

    unsigned char ucFlags;   // 0x08
    float fMinimum;   // 0x0c
    float fMaximum;   // 0x10
};

class BSPathingSolution
{
public:
    void FUN_14249e350(const BSPathingLocation& location, float start, float& parameter, NiPoint3& point);
    // Q14: appends a node built from a location and a tangent
    void AddNode(const BSPathingLocation& location, const NiPoint3& point) { NodeArray.Add(location, point); }

    uint64_t unk00;   // 0x00
    uint64_t unk08;   // 0x08
    uint64_t unk10;   // 0x10
    uint64_t unk18;   // 0x18
    uint64_t unk20;   // 0x20
    uint64_t unk28;   // 0x28
    uint64_t unk30;   // 0x30
    uint64_t unk38;   // 0x38
    uint64_t unk40;   // 0x40
    uint64_t unk48;   // 0x48
    uint64_t unk50;   // 0x50
    uint64_t unk58;   // 0x58
    uint64_t unk60;   // 0x60
    uint64_t unk68;   // 0x68
    uint64_t unk70;   // 0x70
    uint64_t unk78;   // 0x78
    uint64_t unk80;   // 0x80
    uint64_t unk88;   // 0x88
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> NodeArray;   // 0x90
};

template<> class BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    BSPathingSolution* operator->() const { return pPtr; }
    operator BSPathingSolution*() const { return pPtr; }

    BSPathingSolution* pPtr;   // 0x0
};

class CombatPathingRequest
{
public:
    uint64_t unk00;   // 0x00
    uint64_t unk08;   // 0x08
    BSPathingLocation StartLocation;   // 0x10
    uint64_t unk40;   // 0x40
    uint64_t unk48;   // 0x48
    uint64_t unk50;   // 0x50
    uint64_t unk58;   // 0x58
    uint64_t unk60;   // 0x60
    uint64_t unk68;   // 0x68
    uint64_t unk70;   // 0x70
    uint64_t unk78;   // 0x78
    uint64_t unk80;   // 0x80
    uint64_t unk88;   // 0x88
    uint64_t unk90;   // 0x90
    uint64_t unk98;   // 0x98
    uint64_t unkA0;   // 0xa0
    uint64_t unkA8;   // 0xa8
    uint64_t unkB0;   // 0xb0
    uint64_t unkB8;   // 0xb8
    uint64_t unkC0;   // 0xc0
    uint64_t unkC8;   // 0xc8
    uint64_t unkD0;   // 0xd0
    uint32_t unkD8;   // 0xd8
    unsigned char ucNavmeshFlags;   // 0xdc
    uint8_t unkDD;   // 0xdd
    uint16_t unkDE;   // 0xde
    uint64_t unkE0;   // 0xe0
    uint64_t unkE8;   // 0xe8
    uint64_t unkF0;   // 0xf0
    uint64_t unkF8;   // 0xf8
    uint64_t unk100;   // 0x100
    uint64_t unk108;   // 0x108
    uint64_t unk110;   // 0x110
    uint64_t unk118;   // 0x118
    uint64_t unk120;   // 0x120
    uint64_t unk128;   // 0x128
    uint64_t unk130;   // 0x130
    uint64_t unk138;   // 0x138
    uint32_t unk140;   // 0x140
    uint32_t uiFlags;   // 0x144
    uint64_t unk148;   // 0x148
    uint64_t unk150;   // 0x150
    uint64_t unk158;   // 0x158
    BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> spPath;   // 0x160

    // Q14: tests one bit of the request flags
    bool QFlag(uint32_t flag) const { return ((uiFlags >> flag) & 1) != 0; }
};

template<> class BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    CombatPathingRequest* operator->() const { return pPtr; }

    CombatPathingRequest* pPtr;   // 0x0
};

class CombatPathBuilder
{
public:
    uint64_t unk00;   // 0x00
    uint64_t unk08;   // 0x08
    BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> spPath;   // 0x10
};

class BSPrecisionTimer
{
public:
    static int64_t GetTimer();
};

extern float DAT_143845854;
extern float DAT_143845850;

class BSPathManager
{
public:
    BSPathManager();

    ~BSPathManager();

    static BSPathManager* QInstance()
    {
        static BSPathManager instance;
        return &instance;
    }

    // Q14: body as in the out-of-line copy of this member
    float QUpdateTimeRemaining() const
    {
        if (!iTimeBudget)
            return FLT_MAX;
        return (float)(iStartTime + iTimeBudget - BSPrecisionTimer::GetTimer()) * DAT_143845854;
    }

    uint64_t unk00;   // 0x00
    int64_t iStartTime;   // 0x08
    int64_t iTimeBudget;   // 0x10
};


namespace BSPathManagerUtils
{

    bool QIsTaskletThread();
}

// Q14: rounds a float up to the next whole number
inline float CeilFloat(float value)
{
    float result = (float)(int)value;
    if (result - value < 0.0f)
        result += 1.0f;
    return result;
}

class CombatNavmeshSearchNode;

template<class TNode, class TEdge>
class AStarNode
{
public:
    void* pParent;   // 0x00
    BSFastNavmeshTriLocation Location;   // 0x08
};

template<class TNode, class TEdge, int N>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    virtual void Unk08();
    virtual void Unk10();
    virtual AStarNode<TNode, TEdge>* AddStartNode(const BSFastNavmeshTriLocation& location, float cost);

    void ClearSearchData();

    // Q14: starts the search timer when a time limit is given
    void StartSearchTimer(float fSeconds)
    {
        if (fSeconds < FLT_MAX) {
            iSearchStartTime = BSPrecisionTimer::GetTimer();
            iSearchTimeLimit = (int64_t)(fSeconds * DAT_143845850);
        } else {
            iSearchTimeLimit = 0;
        }
    }

    uint64_t unk08;   // 0x08
    uint64_t unk10;   // 0x10
    uint64_t unk18;   // 0x18
    uint64_t unk20;   // 0x20
    uint64_t unk28;   // 0x28
    uint64_t unk30;   // 0x30
    uint64_t unk38;   // 0x38
    uint64_t unk40;   // 0x40
    uint64_t unk48;   // 0x48
    uint64_t unk50;   // 0x50
    uint64_t unk58;   // 0x58
    uint64_t unk60;   // 0x60
    uint64_t unk68;   // 0x68
    uint64_t unk70;   // 0x70
    uint64_t unk78;   // 0x78
    uint64_t unk80;   // 0x80
    uint64_t unk88;   // 0x88
    uint64_t unk90;   // 0x90
    uint64_t unk98;   // 0x98
    uint64_t unkA0;   // 0xa0
    uint64_t unkA8;   // 0xa8
    uint64_t unkB0;   // 0xb0
    uint64_t unkB8;   // 0xb8
    uint64_t unkC0;   // 0xc0
    uint64_t unkC8;   // 0xc8
    uint64_t unkD0;   // 0xd0
    uint64_t unkD8;   // 0xd8
    uint64_t unkE0;   // 0xe0
    uint64_t unkE8;   // 0xe8
    uint64_t unkF0;   // 0xf0
    uint64_t unkF8;   // 0xf8
    uint64_t unk100;   // 0x100
    uint64_t unk108;   // 0x108
    uint64_t unk110;   // 0x110
    uint64_t pGoalNode;   // 0x118
    uint64_t unk120;   // 0x120
    int64_t iSearchStartTime;   // 0x128
    int64_t iSearchTimeLimit;   // 0x130
    uint64_t unk138;   // 0x138
    uint64_t unk140;   // 0x140
    uint64_t unk148;   // 0x148
    uint64_t unk150;   // 0x150
    uint64_t unk158;   // 0x158
    uint64_t unk160;   // 0x160
};

struct FindMatchingEdgeFunctorUseHandles
{
};

class CombatNavmeshSearch;

// Q14: the search and node pointer that the edge test reads
struct SearchContext
{
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>** ppLastNode;
    CombatNavmeshSearch* pSearch;
};

// Q14: the references captured by the edge test passed to the raycast
struct MatchingEdgeTest
{
    const BSFastNavmeshTriLocation& location;
    bool& bFound;
    const BSFastNavmeshTriLocation& lastLocation;
    SearchContext& context;
    int& ilastEdge;
};

struct BSNavmeshRaycast
{
    BSNavmeshRaycast(const BSFastNavmeshEdgeLocation& start, const NiPoint3& end) : pStart(&start), pEnd(&end) {}
    bool FUN_1411e85b0(FindMatchingEdgeFunctorUseHandles& functor, MatchingEdgeTest& test, BSFastNavmeshEdgeLocation& start);

    const BSFastNavmeshEdgeLocation* pStart;
    const NiPoint3* pEnd;
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
protected:
    void SetupSearch();

public:
    CombatPathBuilder* pBuilder;   // 0x168
    BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount> spRequest;   // 0x170
};

// src: PC_PDB_2019 0x1411e6c20
void CombatNavmeshSearch::SetupSearch()
{
    FindMatchingEdgeFunctorUseHandles matcher;
    // Q14: the remaining time goes straight into the timer helper as a temporary, so the scale is applied in place
    StartSearchTimer(BSPathManagerUtils::QIsTaskletThread() ? FLT_MAX : BSPathManager::QInstance()->QUpdateTimeRemaining());

    if (pGoalNode)
        return;

    const BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount>& spPath = spRequest->spPath;
    if (!spPath)
        return;

    NiPoint3 startLocation = NiPoint3::ZERO;
    float fcurrentParameter = 0.0f;
    const BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount>& spNewPath = pBuilder->spPath;
    spPath->FUN_14249e350(spRequest->StartLocation, 0.0f, fcurrentParameter, startLocation);

    uint32_t uiCurrent = fcurrentParameter > 0.0f ? (uint32_t)CeilFloat(fcurrentParameter) : 1;
    uint32_t uiStart = uiCurrent;

    if (spRequest->QFlag(19))
        return;

    uint32_t uiLast = 0xFFFFFFFF;
    for (int i = (int)spPath->NodeArray.size - 1; i >= 0 && uiLast == 0xFFFFFFFF; --i) {
        if (spPath->NodeArray[i].uiClientData & 8)
            uiLast = i;
    }

    BSPathingLocation startPathingLocation;
    if (uiLast != 0xFFFFFFFF && uiLast >= uiCurrent) {
        startPathingLocation = spPath->NodeArray[uiLast];
        startPathingLocation.ClearTriangleData();
        uiStart = uiLast + 1;
    } else {
        startPathingLocation = spRequest->StartLocation.HasNavMeshData() ? BSPathingLocation(spRequest->StartLocation) : BSPathingLocation(startLocation, spRequest->StartLocation);
    }

    FindTriangleForLocationTraversableFilter filter(spRequest->ucNavmeshFlags, 0.0f, 64.0f);
    BSFastNavmeshTriLocation triangleLocation;
    if (startPathingLocation.ResolveNavMeshInfo(filter) && startPathingLocation.GetFastNavMeshTriLocation(triangleLocation)) {
        BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator> locationArray;
        for (uint32_t i = uiStart; i < spPath->NodeArray.size; ++i) {
            if (spPath->NodeArray[i].IsTeleportDoorNode())
                break;
            BSPathingLocation currentPoint(spPath->NodeArray[i]);
            currentPoint.ClearTriangleData();
            BSFastNavmeshTriLocation pathLocation;
            if (!currentPoint.ResolveNavMeshInfo(filter) || !currentPoint.GetFastNavMeshTriLocation(pathLocation))
                break;
            locationArray.Add(pathLocation);
        }

        if (locationArray.size == spPath->NodeArray.size - uiStart) {
            if (uiCurrent < uiStart) {
                spNewPath->AddNode(BSPathingLocation(startLocation, spRequest->StartLocation), NiPoint3::ZERO);
                for (; uiCurrent < uiStart; ++uiCurrent)
                    spNewPath->NodeArray.Add(spPath->NodeArray[uiCurrent]);
            }

            ClearSearchData();
            int ilastEdge = -1;
            AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* plastNode = AddStartNode(triangleLocation, 0.0f);
            for (uint32_t i = 0; i < locationArray.size; ++i) {
                SearchContext context = { &plastNode, this };
                const BSFastNavmeshTriLocation& location = locationArray[i];
                const BSFastNavmeshTriLocation& lastLocation = plastNode->Location;
                // Q14: the last node's triangle index is read once, before the found flag, and reused for the start edge
                const BSFastNavmeshTriHandle& lastTriangle = lastLocation.Triangle;
                const unsigned short usLastTriangle = lastTriangle.usTriangle;
                bool bFound = false;
                if (!(usLastTriangle == location.Triangle.usTriangle && lastLocation.Triangle.pNavMesh == location.Triangle.pNavMesh)) {
                    MatchingEdgeTest test = { location, bFound, lastLocation, context, ilastEdge };
                    BSFastNavmeshEdgeLocation start(lastTriangle.pNavMesh, usLastTriangle, ilastEdge, lastLocation.Location);
                    BSNavmeshRaycast raycast(start, location.Location);
                    raycast.FUN_1411e85b0(matcher, test, start);
                    if (!bFound)
                        break;
                }
            }
        }
    }
}
}   // namespace f4m_1411e6c20
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
