// src/f4staging/f4blk_141130000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>
#include <cstdint>

// @f4 0x141138610
namespace f4m_141138610 {
// src: reasoned names from the path result and endpoint checks.
enum SearchResult
{
    SearchPending,
    SearchComplete,
    SearchFailed
};

// src: modding community, three single-precision coordinates.
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    bool operator==(const NiPoint3& other) const
    {
        return x == other.x && y == other.y && z == other.z;
    }
};

// src: RTTI, with the mesh and triangle fields inferred from the endpoint comparison.
struct BSFastNavmeshEdgeHandle
{
    void* mesh;
    uint16_t triangle;

    bool Matches(void* otherMesh, uint16_t otherTriangle) const
    {
        return mesh == otherMesh && triangle == otherTriangle;
    }
};

// src: reasoned name, one element of the resulting route.
struct CombatRoutePoint
{
    BSFastNavmeshEdgeHandle edge;
    NiPoint3 position;
    uint32_t flags;
    void* link;
};

// src: reasoned names from the two output arrays.
struct CombatRoute : BSTArrayHeapAllocator, BSTArrayBase
{
    CombatRoutePoint& Back() { return static_cast<CombatRoutePoint*>(data)[size - 1]; }
};

struct CombatRouteLinks : BSTArrayHeapAllocator, BSTArrayBase
{
};

// src: reasoned names from the endpoint query.
struct CombatEndpointQuery
{
    uint16_t filter;
    uint8_t defaultFlags;
    uint8_t flags;
    NiPoint3 position;
    float radius;
};

struct CombatEndpointQueryInput
{
    CombatEndpointQuery* query;
};

struct CombatEndpointQueryContext {};
struct CombatEndpointQueryOwner
{
    uint64_t : 64, : 64;
    CombatEndpointQueryContext context;
};

// src: reasoned names from the stored goal and fallback position lookup.
struct CombatGoalLocation
{
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64;
    uint32_t : 32;
    NiPoint3 position;
};

extern const NiPoint3 DAT_145c08da0;

struct CombatGoalSource
{
    uint64_t : 64, : 64, : 64, : 64, : 64;
    void* activeGoal;
    CombatGoalLocation* goal;

    bool GetEndpoint(NiPoint3& endpoint);
};

// src: RTTI.
class CombatPathingGoalPolicyFlank;
class CombatPathingSearchPolicyFlank;
template <class Policy>
class CombatPathingSearchPolicyTunnel;
template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT;
typedef CombatNavmeshSearchT<CombatPathingGoalPolicyFlank,
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyFlank> > FlankTunnelSearch;

// src: reasoned names from the search policy callbacks.
class CombatPathingPolicy
{
public:
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void Reserved5();
    virtual void Reserved6();
    virtual void Reserved7();
    virtual void Reserved8();
    virtual bool BeginSearch(FlankTunnelSearch*);
    virtual bool AcceptResult(FlankTunnelSearch*);

    uint64_t : 64, : 64, : 64, : 64, : 64, : 64;
    uint16_t : 16;
    uint8_t : 8;
    uint8_t resultFlags;
    uint32_t : 32;
    float costLimit;

    uint32_t : 32;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint16_t : 16;
    uint8_t searchFlags;
    uint32_t : 32;
    float endpointRadius;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    CombatEndpointQueryOwner* queryOwner;
};

// src: reasoned name from the endpoint validation distance.
class CombatPathingSettings
{
public:
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual float GetEndpointTolerance();
};

// src: RTTI.
template <>
class CombatNavmeshSearchT<CombatPathingGoalPolicyFlank,
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyFlank> >
{
public:
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void Reserved5();
    virtual void Reserved6();
    virtual SearchResult UpdatePath();


    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    void* activeSearch;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    CombatPathingSettings* settings;
    CombatPathingPolicy* policy;
    CombatRoute route;
    CombatRouteLinks routeLinks;
    uint64_t : 64, : 64, : 64;
    void* fallbackRoute;
    SearchResult result;
    CombatGoalSource goalSource;
    FlankTunnelSearch* nextSearch;
};

void FUN_1411e6c20(FlankTunnelSearch*);
bool FUN_14085aeb0(FlankTunnelSearch*, CombatRoute&, CombatRouteLinks&, bool);
void FUN_140859f80(FlankTunnelSearch*, void*, CombatRoute&, CombatRouteLinks&);
void FUN_140868d40(CombatRoute&, CombatRoutePoint*);
bool FUN_1410962c0(CombatGoalSource*, NiPoint3*);
int FUN_14111f670(CombatEndpointQueryContext*, CombatEndpointQueryInput*);
bool FUN_1411edd60(CombatPathingPolicy*, NiPoint3*, float);

extern uint8_t DAT_145a5cfb4;

// src: reasoned name, uses the stored goal when it has a position.
inline bool CombatGoalSource::GetEndpoint(NiPoint3& endpoint)
{
    if (activeGoal && !(DAT_145c08da0 == goal->position))
    {
        endpoint = goal->position;
        return true;
    }
    return FUN_1410962c0(this, &endpoint);
}

// src: reasoned name, finishes and validates the flank tunnel search route.
SearchResult FlankTunnelSearch::UpdatePath()
{
    if (result != SearchFailed)
    {
        SearchResult update = SearchFailed;
        FUN_1411e6c20(this);
        bool hasSearch = activeSearch != nullptr;
        if (!hasSearch)
            hasSearch = policy->BeginSearch(this);
        if (hasSearch)
        {
            bool collected = FUN_14085aeb0(this, route, routeLinks, (policy->searchFlags & 1) != 0);
            if (collected)
                update = SearchComplete;
            else
            {
                update = activeSearch == nullptr ? SearchFailed : SearchPending;

                if (update == SearchFailed)
                {
                    if (!fallbackRoute)
                        goto storeResult;
                    FUN_140859f80(this, fallbackRoute, route, routeLinks);
                    update = SearchComplete;
                }
            }

            if (update == SearchComplete && route.size)
            {
                if (route.size == 2)
                {
                    const CombatRoutePoint& lastPoint = route.Back();
                    const BSFastNavmeshEdgeHandle lastEdge = { lastPoint.edge.mesh, lastPoint.edge.triangle };
                    const CombatRoutePoint* points = static_cast<const CombatRoutePoint*>(route.data);
                    const BSFastNavmeshEdgeHandle firstEdge = { points->edge.mesh, points->edge.triangle };
                    if (firstEdge.Matches(lastEdge.mesh, lastEdge.triangle) && routeLinks.data)
                        routeLinks.size = 0;
                }

                NiPoint3 endpoint;
                if (!goalSource.GetEndpoint(endpoint))
                    goto storeResult;

                if (route.size == 1)
                    FUN_140868d40(route, static_cast<CombatRoutePoint*>(route.data));

                CombatPathingPolicy* pathPolicy = policy;
                float tolerance = settings->GetEndpointTolerance();
                CombatEndpointQueryOwner* queryOwner = pathPolicy->queryOwner;
                if (queryOwner)
                {
                    CombatEndpointQuery query;
                    query.filter = 0;
                    query.defaultFlags = DAT_145a5cfb4;
                    query.flags = 0;
                    CombatEndpointQueryInput input = { &query };
                    query.position.x = endpoint.x;
                    query.position.y = endpoint.y;
                    query.position.z = endpoint.z;
                    query.radius = pathPolicy->endpointRadius;
                    if (FUN_14111f670(&queryOwner->context, &input) != 1)
                        goto invalidEndpoint;
                }
                if (!FUN_1411edd60(pathPolicy, &endpoint, tolerance))
                {
                    static_cast<CombatRoutePoint*>(route.data)[route.size - 1].position = endpoint;
                }
                else
                {
                invalidEndpoint:
                    update = SearchFailed;
                }
            }
        }
    storeResult:
        result = update;
    }

    if (result != SearchPending)
    {
        if (!policy->AcceptResult(this))
            result = SearchFailed;
        CombatPathingPolicy* nextPolicy = nextSearch->policy;
        nextPolicy->resultFlags &= 0xfc;
        nextPolicy->costLimit = FLT_MAX;
    }
    return result;
}
}   // namespace f4m_141138610

// @f4 0x141138920
namespace f4m_141138920 {
extern uint8_t DAT_145a5cfb4;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct DistractTarget {
    uint8_t unk00[0x34];
    NiPoint3 Location; // +0x34
};
struct DistractStateData {
    uint8_t unk00[0x3b];
    uint8_t ucFlags;   // +0x3b
    uint32_t unk3c;    // +0x3c
    float fDist;       // +0x40
};
struct DistractHelper {
    uint8_t unk00[0x170];
    DistractStateData* pState; // +0x170
};
extern NiPoint3 DAT_145c08da0;
struct TargetLocData {
    uint8_t unk00[0x34];
    NiPoint3 Location; // +0x34
};
class CombatPathingGoalPolicyFindTargetLocation {
public:
    uint8_t unk00[0x28];
    void* pTargetCheck;       // +0x28 (+0x1f8)
    TargetLocData* pTarget;   // +0x30 (+0x200)
    bool GetGoalLocation(NiPoint3& loc);
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(DAT_145a5cfb4), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t FUN_14111f670(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return FUN_14111f670(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (FUN_14111f670(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation {
public:
    DistractHelper* pHelper; // +0x38 (+0x208)
    bool GetGoalLocation(NiPoint3& loc) {
        if (pTargetCheck &&
            !(DAT_145c08da0.x == pTarget->Location.x &&
              DAT_145c08da0.y == pTarget->Location.y &&
              DAT_145c08da0.z == pTarget->Location.z)) {
            loc = pTarget->Location;
            return true;
        }
        return CombatPathingGoalPolicyFindTargetLocation::GetGoalLocation(loc);
    }
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x141138920
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation;
                if (this->GetGoalLocation(goalLocation)) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING) {
        if (!spRequest->CheckSearchCompleted(this)) {
            eState = STATE_FAILED;
        }
        DistractStateData* pState = this->pHelper->pState;
        pState->ucFlags &= 0xfc;
        pState->fDist = 3.402823466e+38f;
    }
    return eState;
}
}   // namespace f4m_141138920

// @f4 0x141138f10
namespace f4m_141138f10 {
extern "C" {
int FUN_141138090(void* self);
}

struct _141138f10_Vec3 {
    float x;
    float y;
    float z;
    _141138f10_Vec3& operator+=(const _141138f10_Vec3& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};

struct _141138f10_Tri {
    uint16_t idx[3];
    uint16_t pad[9];
};

struct _141138f10_Mesh {
    uint8_t pad00[0x10];
    _141138f10_Vec3* verts;
    uint8_t pad18[0x10];
    _141138f10_Tri* tris;
};

struct _141138f10_Item40 {
    _141138f10_Mesh* mesh;
    uint16_t triIdx;
    uint16_t pad0a;
    uint32_t pad0c;
    _141138f10_Vec3 pos;
    float f1c;
    float f20;
    uint16_t u24;
    uint8_t b26;
    uint8_t b27;
};

struct _141138f10_Item24 {
    _141138f10_Mesh* mesh;
    uint16_t u08;
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t u10;
    uint32_t pad14;
};

template <class T>
struct _141138f10_Array : BSTArrayHeapAllocator, BSTArrayBase {
    T* data_ptr() { return (T*)data; }
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
};

extern "C" {
void FUN_1408769a0(_141138f10_Array<_141138f10_Item40>* arr, uint32_t idx, const _141138f10_Item40* item);
void FUN_140876910(_141138f10_Array<_141138f10_Item24>* arr, uint32_t idx, const _141138f10_Item24* item);
void FUN_140868d40(void* arr1a8, _141138f10_Item40* item);
}

struct CombatPathingGoalPolicyDistract_141138f10 {};
struct CombatPathingSearchPolicyDistract_141138f10 {};
template <class T0, class T1>
struct CombatNavmeshSearchTunnel_141138f10 {
    uint8_t pad000[0x178];
    _141138f10_Array<_141138f10_Item40> a178;
    _141138f10_Array<_141138f10_Item24> a190;
    uint8_t a1a8[0x18];
    uint8_t pad1c0[0x9c];
    uint8_t flag;
    int UpdateSearchTunnel_141138f10();
};

static inline uint32_t _141138f10_Find(_141138f10_Array<_141138f10_Item24>* arr, uint16_t val) {
    uint32_t idx = (uint32_t)-1;
    uint32_t n = arr->size;
    for (uint32_t i = 0; i < n && idx == (uint32_t)-1; ++i) {
        if ((*arr)[i].u08 == val) {
            idx = i;
        }
    }
    return idx;
}

// src: RTTI
template <class T0, class T1>
int CombatNavmeshSearchTunnel_141138f10<T0, T1>::UpdateSearchTunnel_141138f10() {
    int ret = FUN_141138090(this);
    if (this->flag) {
        _141138f10_Array<_141138f10_Item24>* p190 = &this->a190;
        _141138f10_Array<_141138f10_Item40>* p178 = &this->a178;
        void* p1a8 = this->a1a8;
        uint32_t idx = _141138f10_Find(p190, 0xffff);
        if (idx < (uint32_t)-1) {
            _141138f10_Item40* arr = p178->data_ptr();
            _141138f10_Mesh* mesh = arr[idx].mesh;
            const _141138f10_Tri& tri = mesh->tris[arr[idx].triIdx];
            const _141138f10_Vec3* verts = mesh->verts;
            _141138f10_Vec3 s = verts[tri.idx[0]];
            for (int k = 1; k < 3; ++k) {
                s += verts[tri.idx[k]];
            }
            float cx = s.x * 0.333333f;
            float cy = s.y * 0.333333f;
            float cz = s.z * 0.333333f;
            if (idx == 0 && (arr[0].pos.x != cx || arr[0].pos.y != cy || arr[0].pos.z != cz)) {
                {
                    _141138f10_Item40 tmp;
                    tmp.mesh = arr[0].mesh;
                    tmp.triIdx = arr[0].triIdx;
                    tmp.pos = arr[0].pos;
                    tmp.f20 = arr[0].f20;
                    tmp.u24 = arr[0].u24;
                    tmp.b26 = arr[0].b26;
                    tmp.b27 = arr[0].b27;
                    FUN_1408769a0(p178, 0, &tmp);
                }
                {
                    _141138f10_Item24 tmp2;
                    tmp2.mesh = (*p178)[0].mesh;
                    tmp2.u08 = 0xffff;
                    tmp2.u10 = 0xffff;
                    FUN_140876910(p190, 0, &tmp2);
                }
                FUN_140868d40(p1a8, p178->data_ptr());
                idx = 1;
            }
            _141138f10_Item40* elem = &p178->data_ptr()[idx];
            elem->pos.x = cx;
            elem->pos.y = cy;
            elem->pos.z = cz;
            FUN_140868d40(p1a8, elem);
        }
    }
    return ret;
}

template int CombatNavmeshSearchTunnel_141138f10<CombatPathingGoalPolicyDistract_141138f10, CombatPathingSearchPolicyDistract_141138f10>::UpdateSearchTunnel_141138f10();
}   // namespace f4m_141138f10
