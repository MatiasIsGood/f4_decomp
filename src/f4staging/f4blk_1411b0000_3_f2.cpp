// src/f4staging/f4blk_1411b0000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>

// @f4 0x1411b3b40
namespace f4m_1411b3b40 {
struct SearchPoint {
  float x, y, z;
  SearchPoint() {}
  SearchPoint(const SearchPoint &p) : x(p.x), y(p.y), z(p.z) {}
  SearchPoint &operator+=(const SearchPoint &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  SearchPoint &operator*=(float v) {
    x *= v;
    y *= v;
    z *= v;
    return *this;
  }
  SearchPoint &operator=(const SearchPoint &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  float distanceSquared(const SearchPoint &rhs) const {
    float dx = x - rhs.x, dy = y - rhs.y, dz = z - rhs.z;
    return dx * dx + dy * dy + dz * dz;
  }
};
struct SearchFace {
  unsigned short vertices[3];
  char topology[18];
};
struct SearchMesh {
  virtual ~SearchMesh();
  virtual unsigned GetID() const = 0;
  char meshData[8];
  SearchPoint *vertices;
  char vertexData[0x10];
  SearchFace *faces;
  const SearchPoint &vertex(const SearchFace &face, unsigned corner) const {
    return vertices[face.vertices[corner]];
  }
};
struct SearchVisit {
  SearchMesh *mesh;
  unsigned short face;
  char faceData[6];
  SearchPoint position;
  float score, cost;
};
struct AgentInfo {
  char data[0xc0];
  float radius;
  char pathData[0x7c];
  unsigned handle;
};
struct SearchContext {
  char data[0x170];
  AgentInfo *agent;
  char nodeData[0x48];
  void *goal;
};
struct NavigationQuery;
struct SearchPolicy {
  SearchContext *context;
  char policyData[0x10];
  SearchPoint *points;
  unsigned capacity, allocation, count;
  char resultData[0x10];
  SearchPoint center;
  NavigationQuery *query;
};
struct ThreatManager;
extern ThreatManager *DAT_1458d3478;
extern float DAT_143723be8;
extern unsigned char FUN_14078bf30(NavigationQuery *, unsigned, unsigned short);
extern float FUN_1411edc50(AgentInfo *);
extern bool FUN_1410a90d0(ThreatManager *, const unsigned &,
                          const SearchPoint &, float, float);
enum VisitResult { Reject, Continue, Finish };
VisitResult FUN_1411b3b40(SearchPolicy *search, const SearchVisit &visit) {
  VisitResult result = Reject;
  NavigationQuery *query = search->query;
  if (FUN_14078bf30(query, visit.mesh->GetID(), visit.face) & 128) {
    ThreatManager *manager = DAT_1458d3478;
    float cost = visit.cost;
    AgentInfo *agent = search->context->agent;
    float radius = agent->radius;
    unsigned handle = agent->handle;
    float arrival = cost / FUN_1411edc50(agent);
    if (!FUN_1410a90d0(manager, handle, visit.position, radius, arrival)) {
      float range = DAT_143723be8;
      result = Continue;
      unsigned count = search->count;
      for (unsigned i = 0; i < count && result == Continue; ++i) {
        result =
            (visit.position.distanceSquared(search->points[i]) < range * range)
                ? (search->context->goal ? Reject : Finish)
                : Continue;
      }
      if (result != Reject) {
        const SearchFace &face = visit.mesh->faces[visit.face];
        SearchPoint mid = visit.mesh->vertex(face, 0);
        mid += visit.mesh->vertex(face, 1);
        mid += visit.mesh->vertex(face, 2);
        mid *= 0.333333f;
        search->center = mid;
      }
    }
  }
  return result;
}
}   // namespace f4m_1411b3b40

// @f4 0x1411b3ee0
namespace f4m_1411b3ee0 {
// FUN_1411b3ee0: 201 bytes, ?$CombatNavmeshSearchT@VCombatPathingGoalPolicyInvestigateLocation@@V?$CombatPathingSearchPolicyTunnel@VCombatPathingSearchPolicyStandard@@, virtual function slot 2.
// Real name (PC_PDB_2019): CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::IsGoalNode
// Declaration: virtual bool CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::IsGoalNode(AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle> const* apNode)
// Decorated: ?IsGoalNode@?$CombatNavmeshSearchT@VCombatPathingGoalPolicyInvestigateLocation@@V?$CombatPathingSearchPolicyTunnel@VCombatPathingSearchPolicyStandard@@@@@@MEAA_NPEBV?$AStarNode@VCombatNavmeshSearchNode@@UBSFastNavmeshEdgeHandle@@@@@Z
// Original source file: Game/AI/Combat/CombatBehaviorSearch.cpp



// Stand-in types: only the members this function touches.
struct BSFastNavmeshEdgeHandle;
extern float DAT_143723ca8;   // heuristic used for nodes without cover

class CombatNavmeshSearchNode
{
public:
    char pad0[0x24];
    unsigned short iCoverIndex;      // 0xFFFF when the node has no cover
    char cHeuristicUpdates;
};

template <class NODE, class EDGE>
class AStarNode
{
public:
    float fCost;
    float fHeuristic;
    NODE NodeData;
};

template <class NODE, class EDGE>
class AStarQueue
{
public:
    void AddNode(AStarNode<NODE, EDGE>* apNode);
};

template <class NODE, class EDGE, int N>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    void BuildPathStart();

    char pad8[0x60];
    AStarQueue<NODE, EDGE> OpenQueue;            // 68
    char pad69[0xaf];
    AStarNode<NODE, EDGE>* pCurrentNode;         // 118
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
protected:
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddWaypoint(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);

public:
    char pad120[0xa0];
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pGoalNode;   // 1C0
    char pad1c8[0x8];
};

class CombatPathingGoalPolicy
{
public:
    enum RESULT
    {
        RESULT_NONE,
        RESULT_GOAL,
        RESULT_PARTIAL_GOAL,
        RESULT_UPDATE_HEURISTIC,
        RESULT_CONTINUE,
        RESULT_WAYPOINT
    };
};

class CombatPathingGoalPolicyFindCover
{
public:
    float GetGoalHeuristic(const CombatNavmeshSearchNode& arNode) const;
    char pad0[0x40];
};

class CombatPathingGoalPolicyInvestigateLocation : public CombatPathingGoalPolicyFindCover
{
public:
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode& arNode) const;
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const
    {
        if (arNode.iCoverIndex == 0xFFFF)
            return DAT_143723ca8;
        return GetGoalHeuristic(arNode);
    }
};

class CombatPathingSearchPolicyStandard
{
};

template <class BASE>
class CombatPathingSearchPolicyTunnel : public BASE
{
};

template <class GOAL, class SEARCH>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GOAL, public SEARCH
{
protected:
    virtual bool IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);
};


// src: PC_PDB_2019 0x1411b3ee0
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode)
{
    CombatPathingGoalPolicy::RESULT eResult = IsGoal(apNode->NodeData);
    if (eResult == CombatPathingGoalPolicy::RESULT_WAYPOINT)
    {
        AddWaypoint(apNode);
        BuildPathStart();
    }
    else if (eResult == CombatPathingGoalPolicy::RESULT_PARTIAL_GOAL)
    {
        pGoalNode = apNode;
    }
    else if (eResult == CombatPathingGoalPolicy::RESULT_UPDATE_HEURISTIC)
    {
        AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pNode = pCurrentNode;
        CombatNavmeshSearchNode& rData = pNode->NodeData;
        float fHeuristic = GetHeuristic(rData);
        if (fHeuristic < FLT_MAX)
        {
            pNode->fHeuristic = fHeuristic;
            ++rData.cHeuristicUpdates;
            OpenQueue.AddNode(pNode);
        }
    }
    return eResult == CombatPathingGoalPolicy::RESULT_GOAL;
}
}   // namespace f4m_1411b3ee0

// @f4 0x1411b3fb0
namespace f4m_1411b3fb0 {
// src: PC_PDB_2019 0x1411b3fb0
extern "C" float DAT_143723ca8;

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* p;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& arRhs) : x(arRhs.x), y(arRhs.y), z(arRhs.z) {}
};

template <class T>
class CombatFlagsT {
public:
    T Flags;
    CombatFlagsT() : Flags(0) {}
    __forceinline void Set(T aFlag, bool abVal) {
        if (abVal) {
            Flags |= aFlag;
        } else {
            Flags &= ~aFlag;
        }
    }
};

class BSFastNavmesh {
public:
    virtual ~BSFastNavmesh();
    virtual uint32_t GetID() const;
};

struct BSFastNavmeshTriHandle {
    const BSFastNavmesh* pNavmesh;
    uint16_t usTriangle;

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arRhs)
        : pNavmesh(arRhs.pNavmesh), usTriangle(arRhs.usTriangle) {}

    __forceinline uint32_t GetKey() const {
        return (pNavmesh->GetID() << 16) | usTriangle;
    }
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle {
    NiPoint3 Location;

    BSFastNavmeshTriLocation() {}
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& arRhs)
        : BSFastNavmeshTriHandle(arRhs), Location(arRhs.Location) {}
};

struct BSFastNavmeshEdgeHandle {
    uint64_t uiEdgeData[3];
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;
    uint16_t usUserData;
    uint8_t ucGoalIndex;
    CombatFlagsT<char> Flags;

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLoc)
        : BSFastNavmeshTriLocation(arLoc), fDistance(0.0f), usUserData(0), ucGoalIndex(0) {}
};

template <class NodeT, class LinkT>
class AStarNode {
public:
    float fCost;
    float fHeuristic;
    NodeT NodeData;
    LinkT ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

template <class NodeT, class LinkT>
class AStarQueue {
public:
    uint64_t aQueueFields[21];
    void AddNode(AStarNode<NodeT, LinkT>* apNode);
};

class AStarSearchBase {
public:
    uint64_t uiBaseState;
};

template <class NodeT, class LinkT, int N>
class AStarSearch : public AStarSearchBase {
public:
    typedef AStarNode<NodeT, LinkT> StarNode;
    virtual ~AStarSearch();
    virtual StarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
    virtual bool IsGoalNode(const StarNode* apNode);

    uint64_t aHeapAndMap[11];
    AStarQueue<NodeT, LinkT> SearchQueue;
    StarNode* pBestNodeSoFar;
    StarNode* pLastSearchedNode;
    StarNode* pStartAStarNode;
    uint64_t aTimersAndConn[7];
    bool bIsRunningInTasklet;

    StarNode* AddNode(uint64_t auiKey, const NodeT& arNodeData, float afCost, float afHeuristic);
    void BuildPathStart();
};

class CombatPathingSearchArea {
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};

class BSPathingActorAttributes {
public:
    float fRadius;
    float fHeight;
    float fFloatHeight;
    void* pLockData;
    uint32_t uiData;
    uint8_t ucTraversalFlags;
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    uint64_t aReqPrefix[23];
    BSPathingActorAttributes ActorAttributes;
    uint64_t aReqSuffix[12];
};

class CombatPathingRequest : public BSPathingRequest {
public:
    uint32_t hActor;
    int32_t Flags;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    NiPointer<CombatPathingSearchArea> spSearchArea;
    void* pUpdatingPath;
};

class CombatPathBuilder;

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    CombatPathBuilder* pBuilder;
    BSTSmartPointer<CombatPathingRequest> spRequest;
    uint64_t aArrays[9];
    const StarNode* pAlternateGoalNode;
    uint32_t eState;

protected:
    StarNode* AddWaypoint(const StarNode* apNode);
};

class CombatPathingSearchPolicy {
public:
    CombatNavmeshSearch* pSearch;
    CombatPathingRequest* pRequest;
};

class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

class CombatPathingSearchPolicyCovered : public CombatPathingSearchPolicyStandard {
public:
    uint64_t aCovFields[2];
};

class CombatPathingSearchPolicyCharge : public CombatPathingSearchPolicyStandard {
public:
    uint64_t aChgFields[2];
};

class CombatPathingSearchPolicyFlank : public CombatPathingSearchPolicyStandard {
public:
    uint64_t uiFlankField;
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel : public BasePolicy {
public:
    float fTunnelCost;
    bool bTunneled;
};

class CombatPathingGoalPolicy {
public:
    enum RESULT {
        RESULT_NONE = 0,
        RESULT_GOAL = 1,
        RESULT_ALTERNATE = 2,
        RESULT_RETRY = 3,
        RESULT_SKIP = 4,
        RESULT_WAYPOINT = 5
    };
    CombatNavmeshSearch* pSearch;
    __forceinline bool RetryGoal(CombatNavmeshSearchNode& arNode, float& arHeuristic) const {
        float h = 3.402823466e+38f;
        if (h < 3.402823466e+38f) {
            arHeuristic = h;
            ++arNode.ucGoalIndex;
            return true;
        }
        return false;
    }
};

class CombatCoverSearch;

class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy {
public:
    NiPointer<CombatCoverSearch> spCoverSearch;

    RESULT IsGoal(const CombatNavmeshSearchNode& arNode) const;
    float GetGoalHeuristic(const CombatNavmeshSearchNode& arNode) const;
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    __forceinline bool RetryGoal(CombatNavmeshSearchNode& arNode, float& arHeuristic) const {
        float h = GetGoalHeuristic(arNode);
        if (h < 3.402823466e+38f) {
            arHeuristic = h;
            ++arNode.ucGoalIndex;
            return true;
        }
        return false;
    }
};

class CombatPathingGoalPolicyCovered : public CombatPathingGoalPolicyFindCover {};

class CombatPathingGoalPolicyFindFlankCover : public CombatPathingGoalPolicyFindCover {
public:
    float fThreatHeading;

    bool CheckAngle(const NiPoint3& arLocation) const;
    __forceinline RESULT IsGoal(const CombatNavmeshSearchNode& arNode) const {
        if (arNode.ucGoalIndex != 1 && !CheckAngle(arNode.Location)) {
            return RESULT_NONE;
        }
        return CombatPathingGoalPolicyFindCover::IsGoal(arNode);
    }
};

class CombatPathingGoalPolicyInvestigateLocation : public CombatPathingGoalPolicyFindCover {
public:
    uint64_t aGoalLocation[5];
    float fLOSDistance;

    RESULT IsGoal(const CombatNavmeshSearchNode& arNode) const;
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    __forceinline bool RetryGoal(CombatNavmeshSearchNode& arNode, float& arHeuristic) const {
        float h = (arNode.usUserData == 0xFFFF)
                      ? DAT_143723ca8
                      : CombatPathingGoalPolicyFindCover::GetGoalHeuristic(arNode);
        if (h < 3.402823466e+38f) {
            arHeuristic = h;
            ++arNode.ucGoalIndex;
            return true;
        }
        return false;
    }
};

class CombatPathingGoalPolicyRetreat : public CombatPathingGoalPolicy {
public:
    uint64_t aRetreatFields[9];
    float GetHeuristic(const CombatNavmeshSearchNode& arNode);
};

class CombatPathingGoalPolicyFlee : public CombatPathingGoalPolicyRetreat {};

class CombatPathingGoalPolicyFindValidLocation : public CombatPathingGoalPolicy {
public:
    NiPoint3 Location;
    bool bValid;
};

class CombatPathingGoalPolicyFindAttackLocation : public CombatPathingGoalPolicy {
public:
    uint64_t aAttackFields[18];

    RESULT IsGoal(const CombatNavmeshSearchNode& arNode);

    __forceinline bool RetryGoal(CombatNavmeshSearchNode& arNode, float& arHeuristic) const {
        float d = pSearch->pLastSearchedNode->fHeuristic;
        float h = (d > 0.0f) ? (d * 2.0f + 1024.0f) : 0.0f;
        if (h < 3.402823466e+38f) {
            arHeuristic = h;
            ++arNode.ucGoalIndex;
            return true;
        }
        return false;
    }
};

struct CombatTargetLocationSearch {
    uint64_t aPrefix[13];
    uint32_t eState;
    uint32_t uiGoalLocationIndex;
    uint64_t uiLock;
};

struct CombatDirectionalSearchData {
    uint64_t aPrefix[11];
    uint32_t uiGoalIndex;
};

class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicy {
public:
    uint64_t aStdFields[4];
    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;

    bool IsGoal(const CombatNavmeshSearchNode& arNode);
};

class CombatChargingSearchData : public CombatDirectionalSearchData {};
class CombatFlankingSearchData : public CombatDirectionalSearchData {};

class CombatPathingGoalPolicyCharge : public CombatPathingGoalPolicyFindTargetLocation {
public:
    NiPointer<CombatChargingSearchData> spSearchData;
    __forceinline RESULT IsGoal(const CombatNavmeshSearchNode& arNode) {
        RESULT res = RESULT_NONE;
        if (spTargetLocationSearch.m_pObject) {
            if (spTargetLocationSearch.m_pObject->eState != 3) {
                return RESULT_NONE;
            }
            res = RESULT_GOAL;
        } else {
            res = CombatPathingGoalPolicyFindTargetLocation::IsGoal(arNode) ? RESULT_GOAL : RESULT_NONE;
        }
        if (res == RESULT_GOAL) {
            spSearchData.m_pObject->uiGoalIndex = static_cast<uint32_t>(pSearch->pLastSearchedNode->iKey) & 0xFU;
        }
        return res;
    }
};

class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation {
public:
    NiPointer<CombatFlankingSearchData> spSearchData;
    __forceinline RESULT IsGoal(const CombatNavmeshSearchNode& arNode) {
        RESULT res = RESULT_NONE;
        if (spTargetLocationSearch.m_pObject) {
            if (spTargetLocationSearch.m_pObject->eState != 3) {
                return RESULT_NONE;
            }
            res = RESULT_GOAL;
        } else {
            res = CombatPathingGoalPolicyFindTargetLocation::IsGoal(arNode) ? RESULT_GOAL : RESULT_NONE;
        }
        if (res == RESULT_GOAL) {
            spSearchData.m_pObject->uiGoalIndex = static_cast<uint32_t>(pSearch->pLastSearchedNode->iKey) & 0xFU;
        }
        return res;
    }
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual StarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
    virtual bool IsGoalNode(const StarNode* apNode);
};

template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>::IsGoalNode(
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode) {
    CombatPathingGoalPolicy::RESULT res = CombatPathingGoalPolicyInvestigateLocation::IsGoal(apNode->NodeData);
    if (res == CombatPathingGoalPolicy::RESULT_WAYPOINT) {
        AddWaypoint(apNode);
        BuildPathStart();
    } else if (res == CombatPathingGoalPolicy::RESULT_ALTERNATE) {
        pAlternateGoalNode = apNode;
    } else if (res == CombatPathingGoalPolicy::RESULT_RETRY) {
        StarNode* pLast = pLastSearchedNode;
        if (CombatPathingGoalPolicyInvestigateLocation::RetryGoal(pLast->NodeData, pLast->fHeuristic)) {
            SearchQueue.AddNode(pLast);
        }
    }
    return res == CombatPathingGoalPolicy::RESULT_GOAL;
}
}   // namespace f4m_1411b3fb0
