// src/f4staging/f4blk_140780000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <float.h>
#include <new>
#include <intrin.h>

// @f4 0x14078f150
namespace f4m_14078f150 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout), f4decomp_symbols.json (Deallocate)
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14078f150Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown14078f150Functor& functor, uint32_t count, uint32_t itemSize);
void FUN_141b10fc0(BSTArrayBase* base) throw();

// The reference manager of an intrusively counted smart pointer.  src: PC_PDB_2019 (BSTSmartPointer argument)
struct BSTSmartPointerIntrusiveRefCount {
};

// A smart pointer.  src: PC_PDB_2019 BSTSmartPointer
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    T* get() const { return pObject; }

    T* pObject;
};

// A reference count kept in the object.  src: PC_PDB_2019 BSIntrusiveRefCounted
class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

// A 2D point.  src: PC_PDB_2019 NiPoint2
struct NiPoint2 {
    float x;
    float y;
};

class BSNavmeshInfo;
class BSPathingCell;
class BSPathingLockData;
class BSPathingAvoidNodeArray;
class IMovementParameters;

// A BSTArray on the heap allocator.  src: PC_PDB_2019 BSTArray layout
template <class T>
class Unknown14078f150HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// A place on the navmesh.  src: PC_PDB_2019 BSPathingLocation
class BSPathingLocation {
public:
    BSPathingLocation& operator=(const BSPathingLocation& arOther);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const Unknown14078f150HeapArray<const BSNavmeshInfo*>* pNavMeshes;
    BSTSmartPointer<BSPathingCell> spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// Where a path starts.  src: PC_PDB_2019 BSPathingStart
struct BSPathingStart {
    BSPathingLocation Location;
    float Tangent;
};

// Where a path ends.  src: PC_PDB_2019 BSPathingGoal
struct BSPathingGoal {
    // Moves the goal; the client data of the old location stays.
    void SetLocation(const BSPathingLocation& arLocation)
    {
        uint8_t uiClientData = Location.uiClientData;
        Location = arLocation;
        Location.uiClientData = uiClientData;
    }

    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

// The area a search stays in.  src: PC_PDB_2019 BSPathingSearchAreaRestrictions
struct BSPathingSearchAreaRestrictions {
    NiPoint3 Center;
    float fRadius;
};

// The restrictions of a search.  src: PC_PDB_2019 BSPathingRestrictions
struct BSPathingRestrictions {
    BSPathingAvoidNodeArray* spAvoidNodeArray;
    BSPathingSearchAreaRestrictions AreaRestrictions;
};

// The parameters of a search.  src: PC_PDB_2019 BSPathingSearchParameters
struct BSPathingSearchParameters {
    float fPreferredCostFactor;
    float fTangentSmoothingFactor;
    uint16_t uiRetryCount;
    uint16_t uiFlags;
};

// The actor a path is for.  src: PC_PDB_2019 BSPathingActorAttributes
struct BSPathingActorAttributes {
    float fRadius;
    float fHeight;
    float fFloatHeight;
    BSTSmartPointer<BSPathingLockData> spLockData;
    uint32_t uiData;
    uint8_t ucTraversalFlags;
};

// A BSTSmallArray<unsigned int, 1>.  src: PC_PDB_2019 BSTSmallArray layout
struct Unknown14078f150SmallArray {
    uint32_t capacityAndFlag;
    union {
        void* heap;
        uint32_t local;
    };
    BSTArrayBase base;
};

// The actors a path avoids.  src: PC_PDB_2019 MovementActorAvoidanceParameters
struct MovementActorAvoidanceParameters {
    Unknown14078f150SmallArray Actors;
    uint32_t uiFlags;
};

// How a path meanders.  src: PC_PDB_2019 MeanderSettingsData
struct MeanderSettingsData {
    int32_t eType;
    NiPoint2 AmplitudeRange;
    NiPoint2 WavelengthRange;
};

// A request for a path.  src: PC_PDB_2019 BSPathingRequest, f4decomp_symbols.json (CopyTo)
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
    virtual void CopyTo(BSPathingRequest* apOther) const;

    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    MovementActorAvoidanceParameters ActorAvoidanceParameters;
    BSTSmartPointer<IMovementParameters> spDefaultParameters;
    MeanderSettingsData MeanderSettings;
    Unknown14078f150HeapArray<BSPathingStart> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};

// A request for a path of the game.  src: PC_PDB_2019 PathingRequest, f4decomp_symbols.json
class PathingRequest : public BSPathingRequest {
public:
    PathingRequest();
    virtual ~PathingRequest();
};

class MovementMessage;

// A BSVirtualPathingNode as stored in a small array.  src: PC_PDB_2019 BSVirtualPathingNode
struct Unknown14078f150VirtualNode {
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
    MovementMessage* spActionAtNode;
};

// A BSTSmallArray<BSVirtualPathingNode, 2>.  src: PC_PDB_2019 BSTSmallArray layout
struct Unknown14078f150VirtualNodeArray {
    uint32_t capacityAndFlag;
    union {
        void* heap;
        Unknown14078f150VirtualNode local[2];
    };
    BSTArrayBase base;
};

// A found path.  src: PC_PDB_2019 BSPathingSolution, f4decomp_symbols.json
class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    BSPathingSolution();
    ~BSPathingSolution();

    float ComputeDetailedPathLength() const;
    void CopyTo(BSPathingSolution* apOther) const;

    Unknown14078f150VirtualNodeArray VirtualPathingNodes;
    int32_t iFirstLoadedVirtualNodeIndex;
    int32_t iLastLoadedVirtualNodeIndex;
    Unknown14078f150HeapArray<void*> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
};

// A BSScrapArray<BSPathingSolution>.  src: PC_PDB_2019 BSTArray<BSPathingSolution,BSScrapArrayAllocator>
class Unknown14078f150SolutionArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    Unknown14078f150SolutionArray()
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        FUN_141b10d00(this);
    }
    ~Unknown14078f150SolutionArray()
    {
        BSPathingSolution* item = static_cast<BSPathingSolution*>(pBuffer);
        if (item) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSPathingSolution();
                ++item;
            }
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    BSPathingSolution& operator[](uint32_t index) { return static_cast<BSPathingSolution*>(pBuffer)[index]; }
};

// A request for a path to the closest of several goals.  src: PC_PDB_2019 PathingRequestClosestGoal
class PathingRequestClosestGoal : public PathingRequest {
public:
    // Builds paths for a request.  src: PC_PDB_2019 PathingRequestClosestGoal::PathBuilder
    class PathBuilder {
    public:
        bool BuildPathToGoal(PathingRequest& arRequest, BSPathingSolution& arSolution) const;
        bool BuildPath(const BSTSmartPointer<PathingRequestClosestGoal>& aspRequest, BSTSmartPointer<BSPathingSolution>& aspRetSolution) const;
    };

    Unknown14078f150HeapArray<BSPathingLocation> Goals;
    uint32_t uiClosestGoal;
};

// Builds a path to every goal of the request and keeps the shortest one; false when no goal can be reached.
// src: PC_PDB_2019 0x14078f150
bool PathingRequestClosestGoal::PathBuilder::BuildPath(const BSTSmartPointer<PathingRequestClosestGoal>& aspRequest, BSTSmartPointer<BSPathingSolution>& aspRetSolution) const
{
    float fBestLength = FLT_MAX;
    uint32_t uiBestGoal = 0xffffffff;
    BSPathingSolution bestPath;
    PathingRequest tempRequest;
    aspRequest->BSPathingRequest::CopyTo(&tempRequest);
    uint32_t uiNumGoals = aspRequest->Goals.size;
    Unknown14078f150SolutionArray solutions;
    {
        Unknown14078f150Functor functor;
        functor.vtable = DAT_142c49db8;
        solutions.size = 0;
        functor.allocator = &solutions;
        bool reserved = FUN_141b10d50(&solutions, functor, uiNumGoals, sizeof(BSPathingSolution));
        functor.vtable = DAT_142c496c8;
        if (reserved && uiNumGoals) {
            BSPathingSolution* item = static_cast<BSPathingSolution*>(solutions.pBuffer);
            for (uint32_t i = 0; i < uiNumGoals; ++i) {
                if (item) {
                    new (item) BSPathingSolution();
                }
                ++item;
            }
            solutions.size = uiNumGoals;
        }
    }
    for (uint32_t i = 0; i < uiNumGoals; ++i) {
        tempRequest.Goal.SetLocation(static_cast<BSPathingLocation*>(aspRequest->Goals.data)[i]);
        if (BuildPathToGoal(tempRequest, solutions[i])) {
            float fLength = solutions[i].ComputeDetailedPathLength();
            if (!(fLength >= fBestLength)) {
                fBestLength = fLength;
                uiBestGoal = i;
            }
        }
    }
    bool bFound = uiBestGoal != 0xffffffff;
    if (bFound) {
        solutions[uiBestGoal].CopyTo(aspRetSolution.get());
        aspRequest->uiClosestGoal = uiBestGoal;
    }
    return bFound;
}
}   // namespace f4m_14078f150

// @f4 0x14078f380
namespace f4m_14078f380 {
// src: PC_PDB_2019 0x14078f380

// Builds a path between the request's start and goal: finds both navmesh
// triangles, searches the triangle path under the loaded navmeshes, smooths it
// and stores both end points as virtual nodes of the solution.

class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class BSNavmesh
{
public:
    virtual ~BSNavmesh();

    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* pobj = pObject;
        if (pobj && _InterlockedDecrement(&pobj->refCount) == 0)
            delete pobj;
    }

    T* pObject;
};

struct FindTriangleForLocationFilter
{
    virtual ~FindTriangleForLocationFilter() {}
    virtual bool Unk08();
};

struct FindTriangleForLocationTraversableFilter : public FindTriangleForLocationFilter
{
    FindTriangleForLocationTraversableFilter(uint8_t aucTraversalType, float afMinZ, float afMaxZ);
    virtual bool Unk08();

    uint64_t unk08[2];
};

class BSPathingLocation
{
public:
    BSPathingLocation(const BSPathingLocation& arLocation);

    bool ResolveNavMeshInfo(FindTriangleForLocationFilter& arFilter);
    bool GetNavMeshAndTriangle(BSTSmartPointer<BSNavmesh>& arspNavmesh, uint16_t& arusTriangle) const;

    NiPoint3 Location;
    uint8_t unk0c[0x24];
};

class BSPathingRequest
{
public:
    uint64_t unk00[2];
    BSPathingLocation Start;      // +0x10
    uint8_t unk40[0x18];
    BSPathingLocation Goal;       // +0x58
    uint8_t unk88[0x54];
    uint8_t ucTraversalType;      // +0xdc
};

class PathingRequest : public BSPathingRequest
{
};

class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : pAllocator(0), pBuffer(0), uiCapacity(0) {}
    void Deallocate();

    void* pAllocator;
    void* pBuffer;
    uint32_t uiCapacity;
};

void FUN_141b10d00(BSTArrayBase* apArray);
void FUN_141b10fc0(BSTArrayBase* apArray);
bool FUN_141b10d50(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& arFunctor, uint32_t auiCapacity, uint32_t auiItemSize);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray() { FUN_141b10d00(this); }
    BSScrapArray(uint32_t auiCapacity)
    {
        FUN_141b10d00(this);
        FUN_141b10d50(this, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiCapacity, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (pBuffer) {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

class BSNavmeshInfo;

struct BSFastNavmeshEdgeHandle
{
    uint64_t unk00[3];
};

struct BSFastNavmeshTriLocation
{
    BSNavmesh* pNavmesh;
    uint16_t usTriangle;
    uint16_t unk0a;
    uint32_t unk0c;
    NiPoint3 Location;
    uint32_t unk1c;
};

struct INavmeshSearchFilterSet
{
    virtual ~INavmeshSearchFilterSet();
};

class BSNavmeshSearchFilters : public INavmeshSearchFilterSet
{
public:
    BSNavmeshSearchFilters(const BSPathingRequest& arRequest, const BSScrapArray<const BSNavmeshInfo*>& arNavmeshes, const BSScrapArray<BSFastNavmeshEdgeHandle>& arIgnoreEdges);
    virtual ~BSNavmeshSearchFilters();

    uint8_t unk08[0x1b8];
};

class BSNavmeshSearch
{
public:
    BSNavmeshSearch();
    virtual ~BSNavmeshSearch();

    bool BuildNodePath(const BSFastNavmeshTriLocation& arStart, const BSFastNavmeshTriLocation& arGoal, BSScrapArray<BSFastNavmeshTriLocation>& arTrianglePath, BSScrapArray<BSFastNavmeshEdgeHandle>& arEdgePath, INavmeshSearchFilterSet& arFilters, const BSScrapArray<BSFastNavmeshTriLocation>* apParent);

    uint8_t unk08[0x1b0];
};

class ExpiredNavmeshesAutoReadLock
{
public:
    ExpiredNavmeshesAutoReadLock();
    ~ExpiredNavmeshesAutoReadLock();

    uint8_t unk00;
};

class Pathing
{
public:
    virtual ~Pathing();
    virtual void Unk08();
    virtual void Unk10();
    virtual bool GetLoadedNavmeshInfos(BSScrapArray<const BSNavmeshInfo*>& arNavmeshes);
};

class BSPathing
{
public:
    bool PiecewiseSmoothPath(BSPathingRequest& arRequest, class BSPathingSolution& arSolution, const NiPoint3& arStart, const NiPoint3& arGoal, const BSScrapArray<BSFastNavmeshTriLocation>& arTrianglePath, const BSScrapArray<BSFastNavmeshEdgeHandle>& arEdgePath) const;
};

extern Pathing* DAT_1458cd038;
extern BSPathing* DAT_1458ceb18;

class BSVirtualPathingNode;

template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
};

template <class T, class Allocator>
class BSTArray
{
public:
    template <class U>
    uint32_t Add(U aItem);

    uint64_t unk00[0x10];
};

class BSIntrusiveRefCounted
{
public:
    long refCount;
};

class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    void SetLoadedVirtualNodeIndices(int aiFirst, int aiLast);

    BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > VirtualPathingNodes;
};

namespace PathingRequestClosestGoal
{
    struct PathBuilder
    {
        bool BuildPathToGoal(PathingRequest& arRequest, BSPathingSolution& arSolution) const;
    };
}

bool PathingRequestClosestGoal::PathBuilder::BuildPathToGoal(PathingRequest& arRequest, BSPathingSolution& arSolution) const
{
    bool bresult = false;
    BSTSmartPointer<BSNavmesh> spstartMesh;
    BSTSmartPointer<BSNavmesh> spgoalMesh;
    uint16_t usstartTri = 0xffff;
    uint16_t usgoalTri = 0xffff;
    
    FindTriangleForLocationTraversableFilter filter(arRequest.ucTraversalType, 0.0f, 64.0f);
    if (arRequest.Start.ResolveNavMeshInfo(filter) && arRequest.Goal.ResolveNavMeshInfo(filter)
        && arRequest.Start.GetNavMeshAndTriangle(spstartMesh, usstartTri) && arRequest.Goal.GetNavMeshAndTriangle(spgoalMesh, usgoalTri)) {
        ExpiredNavmeshesAutoReadLock lockNavmeshes;
        BSScrapArray<const BSNavmeshInfo*> allLoadedMeshes(32);
        bresult = DAT_1458cd038->GetLoadedNavmeshInfos(allLoadedMeshes);
        if (bresult) {
            BSScrapArray<BSFastNavmeshEdgeHandle> ignoreBadNodes;
            BSScrapArray<BSFastNavmeshTriLocation> trianglePath(32);
            BSScrapArray<BSFastNavmeshEdgeHandle> edgePath(32);
            BSFastNavmeshTriLocation startNode;
            startNode.pNavmesh = spstartMesh.pObject;
            startNode.usTriangle = usstartTri;
            startNode.Location = arRequest.Start.Location;
            BSFastNavmeshTriLocation goalNode;
            goalNode.pNavmesh = spgoalMesh.pObject;
            goalNode.usTriangle = usgoalTri;
            goalNode.Location = arRequest.Goal.Location;
            BSNavmeshSearch triangleSearch;
            BSNavmeshSearchFilters filters(arRequest, allLoadedMeshes, ignoreBadNodes);
            bresult = triangleSearch.BuildNodePath(startNode, goalNode, trianglePath, edgePath, filters, 0);
            if (bresult) {
                bresult = DAT_1458ceb18->PiecewiseSmoothPath(arRequest, arSolution, startNode.Location, goalNode.Location, trianglePath, edgePath);
                if (bresult) {
                    arSolution.VirtualPathingNodes.Add(BSPathingLocation(arRequest.Start));
                    arSolution.VirtualPathingNodes.Add(BSPathingLocation(arRequest.Goal));
                    arSolution.SetLoadedVirtualNodeIndices(0, 1);
                }
            }
        }
    }
    return bresult;
}
}   // namespace f4m_14078f380
