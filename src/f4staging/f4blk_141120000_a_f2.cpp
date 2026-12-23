// src/f4staging/f4blk_141120000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "Setting.h"

// @f4 0x14112a010
namespace f4m_14112a010 {
extern SettingT<GameSettingCollection> fCombatPathingAddNodeMaxCost;

class NiPoint3 {
public:
    float x, y, z;

    float Distance(const NiPoint3& other) const {
        float dx = x - other.x;
        float dy = y - other.y;
        float dz = z - other.z;
        return sqrtf(dx * dx + dy * dy + dz * dz);
    }
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    unsigned short usTriangle;
};
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex, Flags;
};

template<class Node, class Link>
class AStarNode {
public:
    float fCost, fHeuristic;
    Node NodeData;
    Link ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;

template<class T, unsigned int N> class BSTSmallArray;
class CombatPathBuilder;
struct UnknownLayerSource;

// Virtual slots from the game vtables; this function uses none of them.
template<class Node, class Link, int Dimensions>
class AStarSearch {
public:
    virtual ~AStarSearch();
protected:
    virtual bool GetNodeConnections(const AStarNode<Node, Link>* apNode,
                                    BSTSmallArray<AStarNode<Node, Link>*, Dimensions>& arConnections) = 0;
    virtual bool IsGoalNode(const AStarNode<Node, Link>* apNode) = 0;
public:
    AStarNode<Node, Link>* AddNode(unsigned __int64 key, const Node& node, float cost, float heuristic);
    UnknownLayerSource* GetLayerSource() const { return pLayerSource; }
    // The members of this base are unknown, except the pointer the flank node key reads at +118.
    unsigned __int64 uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30;
    unsigned __int64 uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58, uiUnknown60;
    unsigned __int64 uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88, uiUnknown90;
    unsigned __int64 uiUnknown98, uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8, uiUnknownC0;
    unsigned __int64 uiUnknownC8, uiUnknownD0, uiUnknownD8, uiUnknownE0, uiUnknownE8, uiUnknownF0;
    unsigned __int64 uiUnknownF8, uiUnknown100, uiUnknown108, uiUnknown110;  // +08..+117 meaning unknown
    UnknownLayerSource* pLayerSource;  // +118 meaning unknown (read as the node key layer source)
    unsigned __int64 uiUnknown120, uiUnknown128, uiUnknown130, uiUnknown138, uiUnknown140, uiUnknown148;
    unsigned __int64 uiUnknown150, uiUnknown158, uiUnknown160;  // +120..+167 meaning unknown
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    virtual SearchNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
    virtual void UnknownVirtual20();
    virtual SearchNode* AddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink,
                                SearchNode* apParentNode, float afCostMult);
private:
    // Fields from the PDB (CombatNavmeshSearch, size 0x1D0); this function uses none of them.
    CombatPathBuilder* pBuilder;                       // +168
    void* spRequest;                                   // +170 BSTSmartPointer<CombatPathingRequest> (not declared)
    // +178 NodeArray, +190 LinkArray, +1A8 WaypointArray: BSTArrays of 0x18 bytes, not declared here.
    unsigned __int64 uiUnknown178, uiUnknown180, uiUnknown188, uiUnknown190, uiUnknown198, uiUnknown1A0;
    unsigned __int64 uiUnknown1A8, uiUnknown1B0, uiUnknown1B8;
    const SearchNode* pAlternateGoalNode;              // +1C0
    int eState;                                        // +1C8 CombatNavmeshSearch::STATE
};

// Size 0x30 is from the PDB. Only +0x18 is used here: the point the heuristic measures to (name inferred).
class CombatPathingGoalPolicyDistract {
protected:
    unsigned __int64 uiUnknown00, uiUnknown08, uiUnknown10;  // +00..+17 meaning unknown
    NiPoint3 goalPosition;
    float fUnknown24;                  // +24 meaning unknown
    unsigned __int64 uiUnknown28;      // +28..+2F meaning unknown
};

// Layouts unknown. Only the members this function reads are declared, at the offsets it reads.
struct UnknownLayerSource {
    unsigned __int64 uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;  // +00..+2F meaning unknown
    void* pUnknown30;                  // +30 meaning unknown
    unsigned short usUnknown38;        // +38 meaning unknown (0xFFFF tested)
    unsigned short usUnknown3A, usUnknown3C, usUnknown3E;  // +3A..+3F meaning unknown
    unsigned __int64 uiUnknown40;      // +40 meaning unknown
    unsigned uiFlags;                  // +48, the low 4 bits are used as the key layer
    unsigned uiUnknown4C;              // +4C meaning unknown
    void* pUnknown50;                  // +50 meaning unknown
    unsigned Layer() const {
        if (pUnknown50 && !pUnknown30 && usUnknown38 == 0xFFFF)
            return 15;
        return uiFlags & 15;
    }
};
struct CombatFlankingSearchData {
    unsigned __int64 uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;
    unsigned __int64 uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50;  // +00..+57 meaning unknown
    unsigned uiLayer;                  // +58 used as the node key layer (name inferred)
};

// Size 0x18 is from the PDB (offset of the base in the FlankDistant search). Only the search pointer is used here.
class CombatPathingSearchPolicyStandard {
protected:
    CombatNavmeshSearch* pSearch;      // +00 (Setup takes a CombatNavmeshSearch*)
    unsigned __int64 uiUnknown08, uiUnknown10;  // +08..+17 meaning unknown
};

class CombatPathingSearchPolicyFlank : public CombatPathingSearchPolicyStandard {
protected:
    unsigned GetLayer() const {
        return pSearch->pLayerSource ? pSearch->GetLayerSource()->Layer() : pFlankingData->uiLayer;
    }
    CombatFlankingSearchData* pFlankingData;  // +18 (Setup calls CombatFlankingSearchData::Setup on it)
public:
    float CalculateCost(const CombatNavmeshSearchNode&, const CombatNavmeshSearchNode&,
                        const BSFastNavmeshEdgeHandle&, float);
};

// The distract search policy reuses the flank cost (the target calls the flank CalculateCost on it).
class CombatPathingSearchPolicyDistract : public CombatPathingSearchPolicyFlank {
};

template<class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual SearchNode* AddNode(const CombatNavmeshSearchNode&, const BSFastNavmeshEdgeHandle&,
                                SearchNode*, float);
};

// src: PC_PDB_2019 0x14112a010
template<>
SearchNode* CombatNavmeshSearchT<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>::AddNode(
    const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink,
    SearchNode* apParentNode, float afCostMult)
{
    const CombatNavmeshSearchNode& parent = apParentNode->NodeData;
    float distance = parent.Location.Distance(arNode.Location);
    float cost = CalculateCost(parent, arNode, arLink, distance);
    float maxCost = fCombatPathingAddNodeMaxCost.uValue.f;
    cost = cost > maxCost ? maxCost : (cost >= 0.0f ? cost : 0.0f);
    float totalCost = apParentNode->fCost + cost * afCostMult;

    // Node key, as in the game's CombatPathingSearchPolicyFlank::GetNodeKey.
    unsigned layer = GetLayer();
    const NiPoint3& location = arNode.Location;
    int x = static_cast<int>(location.x);
    int y = static_cast<int>(location.y);
    unsigned key = layer | (((x & 0x3fff) << 18) | ((y & 0x3fff) << 4));

    typedef AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> Search;
    SearchNode* result = Search::AddNode(key, arNode, totalCost, arNode.Location.Distance(goalPosition));
    if (result) {
        result->pParentAStarNode = apParentNode;
        result->ParentLink.pNavmesh = arLink.pNavmesh;
        result->ParentLink.usTriangle = arLink.usTriangle;
        result->ParentLink.iEdgeIndex = arLink.iEdgeIndex;
    }
    return result;
}
}   // namespace f4m_14112a010

// @f4 0x14112a1b0
namespace f4m_14112a1b0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3 operator-(const NiPoint3 &p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
    float Length() const { return sqrtf(x * x + y * y + z * z); }
};

struct BSNavmeshTriangleHandle {
    void *pNavmesh;
    unsigned short usTriangle;
};

class CombatNavmeshSearchNode {
public:
    BSNavmeshTriangleHandle triangle;
    NiPoint3 position;
    unsigned positionState;
    float distance;
    unsigned short edge;
    unsigned char depth, flags;
    NiPoint3 GetPosition() const { return position; }
};

struct BSFastNavmeshEdgeHandle {
    BSNavmeshTriangleHandle triangle;
    unsigned edge;
    BSFastNavmeshEdgeHandle &operator=(const BSFastNavmeshEdgeHandle &rhs)
    {
        triangle.pNavmesh = rhs.triangle.pNavmesh;
        triangle.usTriangle = rhs.triangle.usTriangle;
        edge = rhs.edge;
        return *this;
    }
};

template <class Node, class Link>
class AStarNode {
public:
    float fCost;
    Node NodeData;
    Link LinkData;
    unsigned __int64 uiKey;
    AStarNode *pParent;
};

typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatAStarNode;


template <class Node, class Link, int N>
class AStarSearch {
public:
    virtual ~AStarSearch();
    AStarNode<Node, Link> *AddNode(unsigned __int64 aiKey, const Node &aNodeData, float afCost, float afHeuristic) throw();
    char heapAndQueue[0x110];
    AStarNode<Node, Link> *pLastSearchedNode;
    bool InProgress() const { return pLastSearchedNode != 0; }
    AStarNode<Node, Link> *GetLastSearchedNode() const { return pLastSearchedNode; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    virtual CombatAStarNode *AddNode(const CombatNavmeshSearchNode &arNode, const BSFastNavmeshEdgeHandle &arLink, CombatAStarNode *apParentNode, float afCostMult) = 0;
    char searchData[0x1d0 - 0x120];
};

class CombatPathingGoalPolicyFlank {
public:
    char goalData[0x18];
    NiPoint3 GoalLocation;
    char goalPad[0x38 - 0x24];
    float GetHeuristic(const CombatNavmeshSearchNode &arNode) const
    {
        NiPoint3 kPos = arNode.GetPosition();
        float dz = kPos.z - GoalLocation.z;
        float dx = kPos.x - GoalLocation.x;
        float dy = kPos.y - GoalLocation.y;
        return sqrtf(dx * dx + dy * dy + dz * dz);
    }
};

struct CombatPathingLayerData {
    char pad[0x58];
    unsigned uiLayer;
};

class CombatPathingSearchPolicyFlank {
public:
    float CalculateCost(const CombatNavmeshSearchNode &arStartLocation, const CombatNavmeshSearchNode &arEndLocation, const BSFastNavmeshEdgeHandle &arConnection, float afDistance) throw();
    CombatNavmeshSearch *pSearch;
    char policyPad[0x18 - 8];
    CombatPathingLayerData *pLayerData;
    char policyPad2[0x58 - 0x20];
    float fTunnelCost;
};

template <class Policy>
class CombatPathingSearchPolicyTunnel : public Policy {
public:
    float CalculateCost(const CombatNavmeshSearchNode &arStartLocation, const CombatNavmeshSearchNode &arEndLocation, const BSFastNavmeshEdgeHandle &arConnection, float afDistance)
    {
        if (arConnection.triangle.usTriangle == 0xffff)
            return fTunnelCost;
        return Policy::CalculateCost(arStartLocation, arEndLocation, arConnection, afDistance);
    }
    unsigned GetLayer() const
    {
        if (pSearch->InProgress()) {
            CombatAStarNode *pLast = pSearch->GetLastSearchedNode();
            if (pLast->pParent && !pLast->LinkData.triangle.pNavmesh && pLast->LinkData.triangle.usTriangle == 0xffff)
                return 0xf;
            return (unsigned)pLast->uiKey & 0xf;
        }
        return pLayerData->uiLayer;
    }
};

template <class Goal, class Policy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public Goal, public Policy {
public:
    virtual CombatAStarNode *AddNode(const CombatNavmeshSearchNode &arNode, const BSFastNavmeshEdgeHandle &arLink, CombatAStarNode *apParentNode, float afCostMult);
};

static inline unsigned MakeKey(const CombatNavmeshSearchNode &arNode, unsigned auiLayer)
{
    return auiLayer | (((int)arNode.position.y & 0x3fff) << 4) | (((int)arNode.position.x << 18) & 0xfffc0000);
}

static inline float GetDistance(const NiPoint3 &a, const NiPoint3 &b)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

// src: PC_PDB_2019 0x14112a1b0
template <>
CombatAStarNode *CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyFlank> >::AddNode(const CombatNavmeshSearchNode &arNode, const BSFastNavmeshEdgeHandle &arLink, CombatAStarNode *apParentNode, float afCostMult)
{
    const CombatNavmeshSearchNode &kParent = apParentNode->NodeData;
    float fCost = CalculateCost(kParent, arNode, arLink, GetDistance(kParent.position, arNode.position));
    if (fCost > 1073741824.0f)
        fCost = 1073741824.0f;
    else if (fCost < 0.0f)
        fCost = 0.0f;
    fCost = fCost * afCostMult + apParentNode->fCost;
    unsigned uiKey = MakeKey(arNode, GetLayer());
    CombatAStarNode *pNode = AStarSearch::AddNode(uiKey, arNode, fCost, GetHeuristic(arNode));
    if (pNode) {
        pNode->pParent = apParentNode;
        pNode->LinkData = arLink;
    }
    return pNode;
}
}   // namespace f4m_14112a1b0

// @f4 0x14112a360
namespace f4m_14112a360 {
extern SettingT<GameSettingCollection> fCombatPathingAddNodeMaxCost;

class NiPoint3 {
public:
    float x, y, z;

    float Distance(const NiPoint3& other) const {
        float dx = x - other.x;
        float dy = y - other.y;
        float dz = z - other.z;
        return sqrtf(dx * dx + dy * dy + dz * dz);
    }
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    unsigned short usTriangle;
};
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex, Flags;
};

template<class Node, class Link>
class AStarNode {
public:
    float fCost, fHeuristic;
    Node NodeData;
    Link ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;

template<class T, unsigned int N> class BSTSmallArray;

// Virtual slots from the game vtables; this function uses none of them.
template<class Node, class Link, int Dimensions>
class AStarSearch {
public:
    virtual ~AStarSearch();
protected:
    virtual bool GetNodeConnections(const AStarNode<Node, Link>* apNode,
                                    BSTSmallArray<AStarNode<Node, Link>*, Dimensions>& arConnections) = 0;
    virtual void UnknownVirtual10() = 0;
public:
    AStarNode<Node, Link>* AddNode(unsigned __int64 key, const Node& node, float cost, float heuristic);
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    virtual SearchNode* AddStartNode(const BSFastNavmeshTriLocation& arLocation, float afCost);
    virtual void UnknownVirtual20();
    virtual SearchNode* AddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink,
                                SearchNode* apParentNode, float afCostMult);
private:
    // Size 0x1D0 is from the PDB (offset of the CombatPathingGoalPolicyFlank base); the members are unknown.
    unsigned __int64 uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30;
    unsigned __int64 uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58, uiUnknown60;
    unsigned __int64 uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88, uiUnknown90;
    unsigned __int64 uiUnknown98, uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8, uiUnknownC0;
    unsigned __int64 uiUnknownC8, uiUnknownD0, uiUnknownD8, uiUnknownE0, uiUnknownE8, uiUnknownF0;
    unsigned __int64 uiUnknownF8, uiUnknown100, uiUnknown108, uiUnknown110, uiUnknown118, uiUnknown120;
    unsigned __int64 uiUnknown128, uiUnknown130, uiUnknown138, uiUnknown140, uiUnknown148, uiUnknown150;
    unsigned __int64 uiUnknown158, uiUnknown160, uiUnknown168, uiUnknown170, uiUnknown178, uiUnknown180;
    unsigned __int64 uiUnknown188, uiUnknown190, uiUnknown198, uiUnknown1A0, uiUnknown1A8, uiUnknown1B0;
    unsigned __int64 uiUnknown1B8, uiUnknown1C0, uiUnknown1C8;  // +08..+1CF meaning unknown
};

// Size 0x38 is from the PDB. Only +0x18 is used here: the point the heuristic measures to (name inferred).
class CombatPathingGoalPolicyFlank {
protected:
    unsigned __int64 uiUnknown00, uiUnknown08, uiUnknown10;  // +00..+17 meaning unknown
    NiPoint3 goalPosition;
    float fUnknown24;                  // +24 meaning unknown
    unsigned __int64 uiUnknown28, uiUnknown30;  // +28..+37 meaning unknown
};

// Layouts unknown. Only the members this function reads are declared, at the offsets it reads.
struct UnknownLayerSource {
    unsigned __int64 uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;  // +00..+2F meaning unknown
    void* pUnknown30;                  // +30 meaning unknown
    unsigned short usUnknown38;        // +38 meaning unknown (0xFFFF tested)
    unsigned short usUnknown3A, usUnknown3C, usUnknown3E;  // +3A..+3F meaning unknown
    unsigned __int64 uiUnknown40;      // +40 meaning unknown
    unsigned uiFlags;                  // +48, the low 4 bits are used as the key layer
    unsigned uiUnknown4C;              // +4C meaning unknown
    void* pUnknown50;                  // +50 meaning unknown
    unsigned Layer() const {
        if (pUnknown50 && !pUnknown30 && usUnknown38 == 0xFFFF)
            return 15;
        return uiFlags & 15;
    }
};
struct UnknownSearchContext {
    unsigned __int64 uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;
    unsigned __int64 uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58;
    unsigned __int64 uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88;
    unsigned __int64 uiUnknown90, uiUnknown98, uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8;
    unsigned __int64 uiUnknownC0, uiUnknownC8, uiUnknownD0, uiUnknownD8, uiUnknownE0, uiUnknownE8;
    unsigned __int64 uiUnknownF0, uiUnknownF8, uiUnknown100, uiUnknown108, uiUnknown110;  // +00..+117 meaning unknown
    UnknownLayerSource* pLayerSource;  // +118
    UnknownLayerSource* Source() const { return pLayerSource; }
};
struct UnknownDefaultLayer {
    unsigned __int64 uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;
    unsigned __int64 uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50;  // +00..+57 meaning unknown
    unsigned uiLayer;                  // +58
};

class CombatPathingSearchPolicyFlank {
protected:
    unsigned GetLayer() const {
        return pContext->pLayerSource ? pContext->Source()->Layer() : pDefault->uiLayer;
    }
    UnknownSearchContext* pContext;    // +00
    unsigned __int64 uiUnknown08, uiUnknown10;  // +08..+17 meaning unknown
    UnknownDefaultLayer* pDefault;     // +18
public:
    float CalculateCost(const CombatNavmeshSearchNode&, const CombatNavmeshSearchNode&,
                        const BSFastNavmeshEdgeHandle&, float);
};

template<class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual SearchNode* AddNode(const CombatNavmeshSearchNode&, const BSFastNavmeshEdgeHandle&,
                                SearchNode*, float);
};

// src: PC_PDB_2019 0x14112a360
template<>
SearchNode* CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::AddNode(
    const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink,
    SearchNode* apParentNode, float afCostMult)
{
    const CombatNavmeshSearchNode& parent = apParentNode->NodeData;
    float distance = parent.Location.Distance(arNode.Location);
    float cost = CalculateCost(parent, arNode, arLink, distance);
    float maxCost = fCombatPathingAddNodeMaxCost.uValue.f;
    cost = cost > maxCost ? maxCost : (cost >= 0.0f ? cost : 0.0f);
    float totalCost = apParentNode->fCost + cost * afCostMult;

    unsigned layer = GetLayer();
    const NiPoint3& location = arNode.Location;
    int x = static_cast<int>(location.x);
    int y = static_cast<int>(location.y);
    unsigned key = layer | (((x & 0x3fff) << 18) | ((y & 0x3fff) << 4));

    typedef AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> Search;
    SearchNode* result = Search::AddNode(key, arNode, totalCost, arNode.Location.Distance(goalPosition));
    if (result) {
        result->pParentAStarNode = apParentNode;
        result->ParentLink.pNavmesh = arLink.pNavmesh;
        result->ParentLink.usTriangle = arLink.usTriangle;
        result->ParentLink.iEdgeIndex = arLink.iEdgeIndex;
    }
    return result;
}
}   // namespace f4m_14112a360

// @f4 0x14112a500
namespace f4m_14112a500 {
class NiPoint3
{
public:
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator-(const NiPoint3& pt) const
    {
        return NiPoint3(x - pt.x, y - pt.y, z - pt.z);
    }
    float Length() const
    {
        return sqrtf(x * x + y * y + z * z);
    }
};

class BSFastNavmesh
{
public:
    virtual void v0();
    virtual uint32_t GetMeshID() const;
};

struct BSFastNavmeshTriHandle
{
    BSFastNavmesh* pMesh;       // 0x00
    uint16_t usTriIndex;        // 0x08
};

class BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
public:
    NiPoint3 Location;          // 0x10
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    int iEdgeIndex;             // 0x10
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    float fDistance;                // 0x20
    uint16_t usUserData;            // 0x24
    uint8_t ucGoalIndex;            // 0x26
    char Flags;                     // 0x27
};

template <class N, class E>
class AStarNode
{
public:
    float fCost;
    float fHeuristic;
    N NodeData;
    E ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

template <class N, class E, int Size>
class AStarSearch
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual AStarNode<N, E>* AddNode(const N& arNode, const E& arLink, AStarNode<N, E>* apParentNode, float afCostMult);
    AStarNode<N, E>* AddNode(uint64_t aiKey, const N& arNode, float afCost, float afHeuristic);

    char pad08[0x1d0 - 8];
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
};

class CombatPathingGoalPolicyFlankDistant
{
public:
    char pad[40];
};

class CombatPathingSearchPolicyStandard
{
public:
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo, const BSFastNavmeshEdgeHandle& arLink, float afDistance) const;
    char pad[24];
};

template <class Base>
class CombatPathingSearchPolicyTunnel : public Base
{
public:
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo, const BSFastNavmeshEdgeHandle& arLink) const
    {
        NiPoint3 kDelta = arFrom.Location - arTo.Location;
        if (arLink.usTriIndex == 0xFFFF)
            return fTunnelCost;
        return Base::CalculateCost(arFrom, arTo, arLink, kDelta.Length());
    }
    float fTunnelCost;              // 0x18 (name guessed)
};

template <class Goal, class Search>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public Goal, public Search
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink, AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParentNode, float afCostMult);
};

// src: PC_PDB_2019 0x14112a500
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink, AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParentNode, float afCostMult)
{
    float fCost = CalculateCost(apParentNode->NodeData, arNode, arLink);
    if (fCost > 1073741824.0f)
        fCost = 1073741824.0f;
    else if (fCost < 0.0f)
        fCost = 0.0f;
    float fParentCost = apParentNode->fCost;
    uint32_t key = (arNode.pMesh->GetMeshID() << 16) | arNode.usTriIndex;
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pNode = CombatNavmeshSearch::AddNode(key, arNode, fCost * afCostMult + fParentCost, 0.0f);
    if (pNode)
    {
        pNode->pParentAStarNode = apParentNode;
        pNode->ParentLink.pMesh = arLink.pMesh;
        pNode->ParentLink.usTriIndex = arLink.usTriIndex;
        pNode->ParentLink.iEdgeIndex = arLink.iEdgeIndex;
    }
    return pNode;
}
}   // namespace f4m_14112a500

// @f4 0x14112a640
namespace f4m_14112a640 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator-(const NiPoint3& kPt) const { return NiPoint3(x - kPt.x, y - kPt.y, z - kPt.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
    float Length() const { return sqrtf(SqrLength()); }
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetFormID() const;
};

struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavmesh;
    unsigned short usTriangle;

    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& arHandle)
    {
        pNavmesh = arHandle.pNavmesh;
        usTriangle = arHandle.usTriangle;
        return *this;
    }
    uint32_t GetKey() const { return (pNavmesh->GetFormID() << 16) | usTriangle; }
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;

    BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& arHandle)
    {
        BSFastNavmeshTriHandle::operator=(arHandle);
        iEdgeIndex = arHandle.iEdgeIndex;
        return *this;
    }
};

class BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle {
public:
    NiPoint3 Location;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex;
    char Flags;
};

template <class NodeT, class LinkT> class AStarNode {
public:
    float fCost;
    float fHeuristic;
    NodeT NodeData;
    LinkT ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatAStarNode;

template <class NodeT, class LinkT, int N> class AStarSearch {
public:
    virtual ~AStarSearch();
    AStarNode<NodeT, LinkT>* AddNode(unsigned __int64 aiKey, const NodeT& arNode, float afCost, float afHeuristic);
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    virtual CombatAStarNode* AddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink,
                                     CombatAStarNode* apParentNode, float afCostMult) = 0;

    uint64_t uiUnk008;
    uint64_t uiUnk010;
    uint64_t uiUnk018;
    uint64_t uiUnk020;
    uint64_t uiUnk028;
    uint64_t uiUnk030;
    uint64_t uiUnk038;
    uint64_t uiUnk040;
    uint64_t uiUnk048;
    uint64_t uiUnk050;
    uint64_t uiUnk058;
    uint64_t uiUnk060;
    uint64_t uiUnk068;
    uint64_t uiUnk070;
    uint64_t uiUnk078;
    uint64_t uiUnk080;
    uint64_t uiUnk088;
    uint64_t uiUnk090;
    uint64_t uiUnk098;
    uint64_t uiUnk0A0;
    uint64_t uiUnk0A8;
    uint64_t uiUnk0B0;
    uint64_t uiUnk0B8;
    uint64_t uiUnk0C0;
    uint64_t uiUnk0C8;
    uint64_t uiUnk0D0;
    uint64_t uiUnk0D8;
    uint64_t uiUnk0E0;
    uint64_t uiUnk0E8;
    uint64_t uiUnk0F0;
    uint64_t uiUnk0F8;
    uint64_t uiUnk100;
    uint64_t uiUnk108;
    uint64_t uiUnk110;
    uint64_t uiUnk118;
    uint64_t uiUnk120;
    uint64_t uiUnk128;
    uint64_t uiUnk130;
    uint64_t uiUnk138;
    uint64_t uiUnk140;
    uint64_t uiUnk148;
    uint64_t uiUnk150;
    uint64_t uiUnk158;
    uint64_t uiUnk160;
    uint64_t uiUnk168;
    uint64_t uiUnk170;
    uint64_t uiUnk178;
    uint64_t uiUnk180;
    uint64_t uiUnk188;
    uint64_t uiUnk190;
    uint64_t uiUnk198;
    uint64_t uiUnk1A0;
    uint64_t uiUnk1A8;
    uint64_t uiUnk1B0;
    uint64_t uiUnk1B8;
    uint64_t uiUnk1C0;
    uint64_t uiUnk1C8;
};

class CombatPathingGoalPolicyFlankDistant {
public:
    uint64_t uiUnk00;
    uint64_t uiUnk08;
    uint64_t uiUnk10;
    uint64_t uiUnk18;
    uint64_t uiUnk20;
};

class CombatPathingSearchPolicyStandard {
public:
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                        const BSFastNavmeshEdgeHandle& arLink, float afDistance) const;

    uint64_t uiUnk00;
    uint64_t uiUnk08;
    uint64_t uiUnk10;
};

extern float DAT_143724110;   // the largest cost a single step may add

template <class GoalPolicy, class SearchPolicy> class CombatNavmeshSearchT;

template <>
class CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>
    : public CombatNavmeshSearch, public CombatPathingGoalPolicyFlankDistant, public CombatPathingSearchPolicyStandard {
public:
    virtual CombatAStarNode* AddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink,
                                     CombatAStarNode* apParentNode, float afCostMult);
};

// src: PC_PDB_2019 0x14112a640
CombatAStarNode* CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>::AddNode(
    const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink, CombatAStarNode* apParentNode,
    float afCostMult)
{
    const CombatNavmeshSearchNode& kParentData = apParentNode->NodeData;
    const float fDistance = (kParentData.Location - arNode.Location).Length();
    float fCost = CalculateCost(kParentData, arNode, arLink, fDistance);
    if (fCost > DAT_143724110)
        fCost = DAT_143724110;
    else if (!(fCost >= 0.0f))
        fCost = 0.0f;
    const float fParentCost = apParentNode->fCost;
    CombatAStarNode* pNode = AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(
        arNode.GetKey(), arNode, fParentCost + fCost * afCostMult, 0.0f);
    if (pNode) {
        pNode->pParentAStarNode = apParentNode;
        pNode->ParentLink = arLink;
    }
    return pNode;
}
}   // namespace f4m_14112a640
