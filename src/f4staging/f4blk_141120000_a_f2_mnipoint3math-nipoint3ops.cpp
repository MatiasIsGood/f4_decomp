// src/f4staging/f4blk_141120000_a_f2_mnipoint3math-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x14112a770
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_14112a770 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// Non-shared stand-in types follow the PC_PDB_2019 layouts and member names needed by
// CombatNavmeshSearchT<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract>>::AddStartNode.

class BSNavmesh;
class CombatPathBuilder;
class CombatPathingSearchArea;
class CombatPathingGoalPolicy;
class CombatPathingSearchPolicy;
class CombatFlankingSearchData;
class CombatTargetLocationSearch;
template <class T0> class BSScrapArray;
template <class T0, int I1> class BSTSmallArray;

struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& aTriHandle)
        : pNavMesh(aTriHandle.pNavMesh), usTriangle(aTriHandle.usTriangle)
    {
    }
    BSFastNavmeshTriHandle(BSNavmesh* apNavMesh, unsigned short ausTriangle)
        : pNavMesh(apNavMesh), usTriangle(ausTriangle)
    {
    }
    BSFastNavmeshTriHandle();

    BSNavmesh* pNavMesh;            // 0x00
    unsigned short usTriangle;      // 0x08
    uint8_t unk0a[6];
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& aLocation)
        : BSFastNavmeshTriHandle(aLocation), Location(aLocation.Location)
    {
    }
    BSFastNavmeshTriLocation();

    NiPoint3 Location;              // 0x10
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdgeIndex;                 // 0x10
    uint8_t unk14[4];
};

template <class T0>
class CombatFlagsT
{
public:
    CombatFlagsT(T0 aFlags) : Flags(aFlags) {}
    CombatFlagsT();

    operator T0() const { return Flags; }

    T0 Flags;                       // 0x00
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum FLAGS
    {
        PROCESSED = 1,
        GOAL = 2,
        PREFERRED = 4
    };

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arSearchNode, float afDistance,
                            unsigned short ausUserData, unsigned char aucGoalIndex,
                            CombatFlagsT<char> aFlags)
        : BSFastNavmeshTriLocation(arSearchNode),
          fDistance(afDistance),
          usUserData(ausUserData),
          ucGoalIndex(aucGoalIndex),
          Flags(aFlags)
    {
    }
    CombatNavmeshSearchNode();

    float fDistance;                // 0x20
    unsigned short usUserData;      // 0x24
    unsigned char ucGoalIndex;      // 0x26
    CombatFlagsT<char> Flags;       // 0x27
};

class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;

    uint8_t unk00[0x160];
};

class CombatPathingRequest
{
public:
    bool CheckLocationPreferred(const NiPoint3& arLocation) const
    {
        return spSearchArea && spSearchArea->CheckPreferredLocation(arLocation, fRadius);
    }

    uint8_t unk00[0xc0];
    float fRadius;                              // 0xc0 (ActorAttributes.fRadius)
    uint8_t unkC4[0x94];
    CombatPathingSearchArea* spSearchArea;      // 0x158
    uint8_t unk160[0x8];
};

template <class T0, class T1>
class AStarNode
{
public:
    unsigned __int64 QKey() const { return iKey; }
    AStarNode<T0, T1>* QParentNode() const { return pParentAStarNode; }

    float fCost;                            // 0x00
    float fHeuristic;                       // 0x04
    T0 NodeData;                            // 0x08
    T1 ParentLink;                          // 0x30
    unsigned __int64 iKey;                  // 0x48
    AStarNode<T0, T1>* pParentAStarNode;    // 0x50
    AStarNode<T0, T1>** ppPrevNode;         // 0x58
    AStarNode<T0, T1>* pNextNode;           // 0x60
};

template <class T0, class T1, int I2>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    virtual bool GetNodeConnections(const AStarNode<T0, T1>*, BSTSmallArray<AStarNode<T0, T1>*, 3>&) = 0;
    virtual bool IsGoalNode(const AStarNode<T0, T1>*) = 0;

    // Q14: noalias models the original TU's intra-TU knowledge (template defined in the header) that aNodeData does not escape.
    __declspec(noalias) AStarNode<T0, T1>* AddNode(unsigned __int64 aiKey, const T0& aNodeData, float afCost, float afHeuristic);
    AStarNode<T0, T1>* QLastAStarNodeSearched() const { return pLastSearchedNode; }

    uint8_t unk08[0x108];
    AStarNode<T0, T1>* pBestNodeSoFar;      // 0x110
    AStarNode<T0, T1>* pLastSearchedNode;   // 0x118
    AStarNode<T0, T1>* pStartAStarNode;     // 0x120
    uint8_t unk128[0x40];
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
public:
    enum STATE
    {
        NONE = 0,
        FINISHED = 1,
        FAILED = 2
    };

    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost) = 0;
    virtual void AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>& arStartNodes) = 0;
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink,
                                                                                 AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParentNode, float afCost) = 0;
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>& arNode,
                                                                                     const NiPoint3& arLocation, unsigned short ausUserData) = 0;
    virtual STATE Search() = 0;
    virtual CombatPathingGoalPolicy* GetGoalPolicy(unsigned int auiIndex) = 0;
    virtual CombatPathingSearchPolicy* GetSearchPolicy(unsigned int auiIndex) = 0;

    CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation& arSearchNode, float afDistance,
                                             unsigned short ausUserData, unsigned char aucGoalIndex,
                                             CombatFlagsT<char> aFlags)
    {
        return CombatNavmeshSearchNode(arSearchNode, afDistance, ausUserData, aucGoalIndex,
                                       aFlags | (spRequest->CheckLocationPreferred(arSearchNode.Location) ? CombatNavmeshSearchNode::PREFERRED : 0));
    }

    // Q14: reading pLastSearchedNode via a helper called after QLastAStarNodeSearched() keeps the memory compare and reload in GetNodeKey.
    unsigned int GetLastNodeDirection() const
    {
        if (pLastSearchedNode->QParentNode() && !pLastSearchedNode->ParentLink.pNavMesh && pLastSearchedNode->ParentLink.usTriangle == 0xffff)
            return 0xf;
        return static_cast<unsigned int>(pLastSearchedNode->QKey()) & 0xf;
    }

    CombatPathBuilder* pBuilder;            // 0x168
    CombatPathingRequest* spRequest;        // 0x170
    uint8_t unk178[0x58];
};

class CombatFlankingSearchData
{
public:
    unsigned int QDirection() const { return uiDirection; }

    uint8_t unk00[0x58];
    unsigned int uiDirection;               // 0x58
    uint8_t unk5c[0x4];
};

class CombatPathingGoalPolicyDistract
{
public:
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const
    {
        NiPoint3 kDelta = arNode.Location - Goal.Location;
        return kDelta.Length();
    }

    CombatNavmeshSearch* pSearch;                       // 0x00
    BSFastNavmeshTriLocation Goal;                      // 0x08
    CombatFlankingSearchData* spSearchData;             // 0x28
};

class CombatPathingSearchPolicyDistract
{
public:
    unsigned int GetNodeKey(const CombatNavmeshSearchNode& arNode)
    {
        unsigned int uiKey;
        if (pSearch->QLastAStarNodeSearched())
            uiKey = pSearch->GetLastNodeDirection();
        else
            uiKey = spSearchData->QDirection();
        uiKey |= (static_cast<unsigned int>(static_cast<int>(arNode.Location.y)) & 0x3fff) << 4;
        uiKey |= static_cast<unsigned int>(static_cast<int>(arNode.Location.x) << 18) & 0xfffc0000;
        return uiKey;
    }

    CombatNavmeshSearch* pSearch;                       // 0x00
    CombatPathingRequest* pRequest;                     // 0x08
    bool bBackwardSearch;                               // 0x10
    bool bLargeActor;                                   // 0x11
    bool bCanWalk;                                      // 0x12
    bool bCanSwim;                                      // 0x13
    bool bCanFloat;                                     // 0x14
    uint8_t unk15[0x3];
    CombatFlankingSearchData* spSearchData;             // 0x18
    CombatTargetLocationSearch* spTargetLocationSearch; // 0x20
    uint8_t unk28[0x30];
};

template <class T0>
class CombatPathingSearchPolicyTunnel : public T0
{
public:
    float fTunnelCost;                                  // 0x58
    bool bTunneled;                                     // 0x5c
    uint8_t unk5d[0x3];
};

template <class T0, class T1>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public T0, public T1
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
};

static_assert(sizeof(BSFastNavmeshTriLocation) == 32, "BSFastNavmeshTriLocation size");
static_assert(sizeof(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>) == 104, "AStarNode size");
static_assert(sizeof(CombatNavmeshSearch) == 464, "CombatNavmeshSearch size");
static_assert(sizeof(CombatPathingGoalPolicyDistract) == 48, "CombatPathingGoalPolicyDistract size");
static_assert(sizeof(CombatPathingSearchPolicyDistract) == 88, "CombatPathingSearchPolicyDistract size");
static_assert(sizeof(CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract>) == 96, "CombatPathingSearchPolicyTunnel size");
static_assert(sizeof(CombatNavmeshSearchT<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract> >) == 608,
              "CombatNavmeshSearchT size");

// src: PC_PDB_2019 0x14112a770
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyDistract,
                     CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract> >::AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node = CreateSearchNode(arStartNode, 0.0f, 0, 0, CombatFlagsT<char>(0));
    unsigned int uiKey = GetNodeKey(node);      // Q14: split out for evaluation order
    float fHeuristic = GetHeuristic(node);      // Q14: split out for evaluation order
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pResult =
        AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(uiKey, node, afCost, fHeuristic);
    if (!pStartAStarNode)
        pStartAStarNode = pResult;
    return pResult;
}
}   // namespace f4m_14112a770
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x14112a8e0
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_14112a8e0 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14112a8e0 (CombatNavmeshSearchT<CombatPathingGoalPolicyDistract,
// CombatPathingSearchPolicyDistract>::AddStartNode, parameters and local 'node',
// Game/AI/Combat/CombatBehaviorFlankingMovement.cpp).

class BSNavmesh;
class CombatPathBuilder;
class CombatPathingSearchArea;
class CombatPathingGoalPolicy;
class CombatPathingSearchPolicy;
class CombatFlankingSearchData;
class CombatTargetLocationSearch;
template <class T0> class BSScrapArray;
template <class T0, int I1> class BSTSmallArray;

struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& aTriHandle)
        : pNavMesh(aTriHandle.pNavMesh), usTriangle(aTriHandle.usTriangle)
    {
    }
    BSFastNavmeshTriHandle(BSNavmesh* apNavMesh, unsigned short ausTriangle)
        : pNavMesh(apNavMesh), usTriangle(ausTriangle)
    {
    }
    BSFastNavmeshTriHandle();

    BSNavmesh* pNavMesh;            // 0x00
    unsigned short usTriangle;      // 0x08
    uint8_t unk0a[6];
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& aLocation)
        : BSFastNavmeshTriHandle(aLocation), Location(aLocation.Location)
    {
    }
    BSFastNavmeshTriLocation();

    NiPoint3 Location;              // 0x10
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdgeIndex;                 // 0x10
    uint8_t unk14[4];
};

template <class T0>
class CombatFlagsT
{
public:
    CombatFlagsT(T0 aFlags) : Flags(aFlags) {}
    CombatFlagsT();

    operator T0() const { return Flags; }

    T0 Flags;                       // 0x00
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum FLAGS
    {
        PROCESSED = 1,
        GOAL = 2,
        PREFERRED = 4
    };

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arSearchNode, float afDistance,
                            unsigned short ausUserData, unsigned char aucGoalIndex,
                            CombatFlagsT<char> aFlags)
        : BSFastNavmeshTriLocation(arSearchNode),
          fDistance(afDistance),
          usUserData(ausUserData),
          ucGoalIndex(aucGoalIndex),
          Flags(aFlags)
    {
    }
    CombatNavmeshSearchNode();

    float fDistance;                // 0x20
    unsigned short usUserData;      // 0x24
    unsigned char ucGoalIndex;      // 0x26
    CombatFlagsT<char> Flags;       // 0x27
};

class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;

    uint8_t unk00[0x160];
};

class CombatPathingRequest
{
public:
    bool CheckLocationPreferred(const NiPoint3& arLocation) const
    {
        return spSearchArea && spSearchArea->CheckPreferredLocation(arLocation, fRadius);
    }

    uint8_t unk00[0xc0];
    float fRadius;                              // 0xc0 (ActorAttributes.fRadius)
    uint8_t unkC4[0x94];
    CombatPathingSearchArea* spSearchArea;      // 0x158
    uint8_t unk160[0x8];
};

template <class T0, class T1>
class AStarNode
{
public:
    unsigned __int64 QKey() const { return iKey; }
    AStarNode<T0, T1>* QParentNode() const { return pParentAStarNode; }

    float fCost;                            // 0x00
    float fHeuristic;                       // 0x04
    T0 NodeData;                            // 0x08
    T1 ParentLink;                          // 0x30
    unsigned __int64 iKey;                  // 0x48
    AStarNode<T0, T1>* pParentAStarNode;    // 0x50
    AStarNode<T0, T1>** ppPrevNode;         // 0x58
    AStarNode<T0, T1>* pNextNode;           // 0x60
};

template <class T0, class T1, int I2>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    virtual bool GetNodeConnections(const AStarNode<T0, T1>*, BSTSmallArray<AStarNode<T0, T1>*, 3>&) = 0;
    virtual bool IsGoalNode(const AStarNode<T0, T1>*) = 0;

    // Q14: noalias models the original TU's intra-TU knowledge (template defined in the header) that aNodeData does not escape.
    __declspec(noalias) AStarNode<T0, T1>* AddNode(unsigned __int64 aiKey, const T0& aNodeData, float afCost, float afHeuristic);
    AStarNode<T0, T1>* QLastAStarNodeSearched() const { return pLastSearchedNode; }

    uint8_t unk08[0x108];
    AStarNode<T0, T1>* pBestNodeSoFar;      // 0x110
    AStarNode<T0, T1>* pLastSearchedNode;   // 0x118
    AStarNode<T0, T1>* pStartAStarNode;     // 0x120
    uint8_t unk128[0x40];
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
public:
    enum STATE
    {
        NONE = 0,
        FINISHED = 1,
        FAILED = 2
    };

    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost) = 0;
    virtual void AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>& arStartNodes) = 0;
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink,
                                                                                 AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParentNode, float afCost) = 0;
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>& arNode,
                                                                                     const NiPoint3& arLocation, unsigned short ausUserData) = 0;
    virtual STATE Search() = 0;
    virtual CombatPathingGoalPolicy* GetGoalPolicy(unsigned int auiIndex) = 0;
    virtual CombatPathingSearchPolicy* GetSearchPolicy(unsigned int auiIndex) = 0;

    CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation& arSearchNode, float afDistance,
                                             unsigned short ausUserData, unsigned char aucGoalIndex,
                                             CombatFlagsT<char> aFlags)
    {
        return CombatNavmeshSearchNode(arSearchNode, afDistance, ausUserData, aucGoalIndex,
                                       aFlags | (spRequest->CheckLocationPreferred(arSearchNode.Location) ? CombatNavmeshSearchNode::PREFERRED : 0));
    }

    // Q14: reading pLastSearchedNode via a helper called after QLastAStarNodeSearched() keeps the memory compare and reload in GetNodeKey.
    unsigned int GetLastNodeDirection() const
    {
        if (pLastSearchedNode->QParentNode() && !pLastSearchedNode->ParentLink.pNavMesh && pLastSearchedNode->ParentLink.usTriangle == 0xffff)
            return 0xf;
        return static_cast<unsigned int>(pLastSearchedNode->QKey()) & 0xf;
    }

    CombatPathBuilder* pBuilder;            // 0x168
    CombatPathingRequest* spRequest;        // 0x170
    uint8_t unk178[0x58];
};

class CombatFlankingSearchData
{
public:
    unsigned int QDirection() const { return uiDirection; }

    uint8_t unk00[0x58];
    unsigned int uiDirection;               // 0x58
    uint8_t unk5c[0x4];
};

class CombatPathingGoalPolicyDistract
{
public:
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const
    {
        NiPoint3 kDelta = arNode.Location - Goal.Location;
        return kDelta.Length();
    }

    CombatNavmeshSearch* pSearch;                       // 0x00
    BSFastNavmeshTriLocation Goal;                      // 0x08
    CombatFlankingSearchData* spSearchData;             // 0x28
};

class CombatPathingSearchPolicyDistract
{
public:
    unsigned int GetNodeKey(const CombatNavmeshSearchNode& arNode)
    {
        unsigned int uiKey;
        if (pSearch->QLastAStarNodeSearched())
            uiKey = pSearch->GetLastNodeDirection();
        else
            uiKey = spSearchData->QDirection();
        uiKey |= (static_cast<unsigned int>(static_cast<int>(arNode.Location.y)) & 0x3fff) << 4;
        uiKey |= static_cast<unsigned int>(static_cast<int>(arNode.Location.x) << 18) & 0xfffc0000;
        return uiKey;
    }

    CombatNavmeshSearch* pSearch;                       // 0x00
    CombatPathingRequest* pRequest;                     // 0x08
    bool bBackwardSearch;                               // 0x10
    bool bLargeActor;                                   // 0x11
    bool bCanWalk;                                      // 0x12
    bool bCanSwim;                                      // 0x13
    bool bCanFloat;                                     // 0x14
    uint8_t unk15[0x3];
    CombatFlankingSearchData* spSearchData;             // 0x18
    CombatTargetLocationSearch* spTargetLocationSearch; // 0x20
    uint8_t unk28[0x30];
};

template <class T0, class T1>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public T0, public T1
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
};

// src: PC_PDB_2019 0x14112a8e0
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>::AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node = CreateSearchNode(arStartNode, 0.0f, 0, 0, CombatFlagsT<char>(0));
    unsigned int uiKey = GetNodeKey(node);      // Q14: split out for evaluation order
    float fHeuristic = GetHeuristic(node);      // Q14: split out for evaluation order
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pResult =
        AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(uiKey, node, afCost, fHeuristic);
    if (!pStartAStarNode)
        pStartAStarNode = pResult;
    return pResult;
}
}   // namespace f4m_14112a8e0
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x14112aa50
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_14112aa50 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-2 (kylechoidev)

// src: PC_PDB_2019 0x14112aa50 (CombatNavmeshSearchT<CombatPathingGoalPolicyFlank,
// CombatPathingSearchPolicyFlank>::AddStartNode_14112aa50, parameters and local 'node', Game/AI/Combat/CombatBehaviorFlankingMovement.cpp).
// Non-shared stand-in types follow the PC_PDB_2019 layouts and member names needed by this function.

class BSNavmesh;
class CombatPathBuilder;
class CombatPathingSearchArea;
class CombatPathingGoalPolicy;
class CombatPathingSearchPolicy;
class CombatFlankingSearchData;
class CombatTargetLocationSearch;
template <class T0> class BSScrapArray;
template <class T0, int I1> class BSTSmallArray;

struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& aTriHandle)
        : pNavMesh(aTriHandle.pNavMesh), usTriangle(aTriHandle.usTriangle)
    {
    }
    BSFastNavmeshTriHandle(BSNavmesh* apNavMesh, unsigned short ausTriangle)
        : pNavMesh(apNavMesh), usTriangle(ausTriangle)
    {
    }
    BSFastNavmeshTriHandle();

    BSNavmesh* pNavMesh;            // 0x00
    unsigned short usTriangle;      // 0x08
    uint8_t unk0a[6];
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& aLocation)
        : BSFastNavmeshTriHandle(aLocation), Location(aLocation.Location)
    {
    }
    BSFastNavmeshTriLocation();

    NiPoint3 Location;              // 0x10
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdgeIndex;                 // 0x10
    uint8_t unk14[4];
};

template <class T0>
class CombatFlagsT
{
public:
    CombatFlagsT(T0 aFlags) : Flags(aFlags) {}
    CombatFlagsT();

    operator T0() const { return Flags; }

    T0 Flags;                       // 0x00
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum FLAGS
    {
        PROCESSED = 1,
        GOAL = 2,
        PREFERRED = 4
    };

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arSearchNode, float afDistance,
                            unsigned short ausUserData, unsigned char aucGoalIndex,
                            CombatFlagsT<char> aFlags)
        : BSFastNavmeshTriLocation(arSearchNode),
          fDistance(afDistance),
          usUserData(ausUserData),
          ucGoalIndex(aucGoalIndex),
          Flags(aFlags)
    {
    }
    CombatNavmeshSearchNode();

    float fDistance;                // 0x20
    unsigned short usUserData;      // 0x24
    unsigned char ucGoalIndex;      // 0x26
    CombatFlagsT<char> Flags;       // 0x27
};

class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;

    uint8_t unk00[0x160];
};

class CombatPathingRequest
{
public:
    bool CheckLocationPreferred(const NiPoint3& arLocation) const
    {
        return spSearchArea && spSearchArea->CheckPreferredLocation(arLocation, fRadius);
    }

    uint8_t unk00[0xc0];
    float fRadius;                              // 0xc0 (ActorAttributes.fRadius)
    uint8_t unkC4[0x94];
    CombatPathingSearchArea* spSearchArea;      // 0x158
    uint8_t unk160[0x8];
};

template <class T0, class T1>
class AStarNode
{
public:
    unsigned __int64 QKey() const { return iKey; }
    AStarNode<T0, T1>* QParentNode() const { return pParentAStarNode; }

    float fCost;                            // 0x00
    float fHeuristic;                       // 0x04
    T0 NodeData;                            // 0x08
    T1 ParentLink;                          // 0x30
    unsigned __int64 iKey;                  // 0x48
    AStarNode<T0, T1>* pParentAStarNode;    // 0x50
    AStarNode<T0, T1>** ppPrevNode;         // 0x58
    AStarNode<T0, T1>* pNextNode;           // 0x60
};

template <class T0, class T1, int I2>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    virtual bool GetNodeConnections(const AStarNode<T0, T1>*, BSTSmallArray<AStarNode<T0, T1>*, 3>&) = 0;
    virtual bool IsGoalNode(const AStarNode<T0, T1>*) = 0;

    // Q14: noalias models the original TU's intra-TU knowledge (template defined in the header) that aNodeData does not escape.
    __declspec(noalias) AStarNode<T0, T1>* AddNode(unsigned __int64 aiKey, const T0& aNodeData, float afCost, float afHeuristic);
    AStarNode<T0, T1>* QLastAStarNodeSearched() const { return pLastSearchedNode; }

    uint8_t unk08[0x108];
    AStarNode<T0, T1>* pBestNodeSoFar;      // 0x110
    AStarNode<T0, T1>* pLastSearchedNode;   // 0x118
    AStarNode<T0, T1>* pStartAStarNode;     // 0x120
    uint8_t unk128[0x40];
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
public:
    enum STATE
    {
        NONE = 0,
        FINISHED = 1,
        FAILED = 2
    };

    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode_14112aa50(const BSFastNavmeshTriLocation& arStartNode, float afCost) = 0;
    virtual void AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>& arStartNodes) = 0;
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink,
                                                                                 AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParentNode, float afCost) = 0;
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>& arNode,
                                                                                     const NiPoint3& arLocation, unsigned short ausUserData) = 0;
    virtual STATE Search() = 0;
    virtual CombatPathingGoalPolicy* GetGoalPolicy(unsigned int auiIndex) = 0;
    virtual CombatPathingSearchPolicy* GetSearchPolicy(unsigned int auiIndex) = 0;

    CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation& arSearchNode, float afDistance,
                                             unsigned short ausUserData, unsigned char aucGoalIndex,
                                             CombatFlagsT<char> aFlags)
    {
        return CombatNavmeshSearchNode(arSearchNode, afDistance, ausUserData, aucGoalIndex,
                                       aFlags | (spRequest->CheckLocationPreferred(arSearchNode.Location) ? CombatNavmeshSearchNode::PREFERRED : 0));
    }

    // Q14: reading pLastSearchedNode via a helper called after QLastAStarNodeSearched() keeps the memory compare and reload in GetNodeKey.
    unsigned int GetLastNodeDirection() const
    {
        if (pLastSearchedNode->QParentNode() && !pLastSearchedNode->ParentLink.pNavMesh && pLastSearchedNode->ParentLink.usTriangle == 0xffff)
            return 0xf;
        return static_cast<unsigned int>(pLastSearchedNode->QKey()) & 0xf;
    }

    CombatPathBuilder* pBuilder;            // 0x168
    CombatPathingRequest* spRequest;        // 0x170
    uint8_t unk178[0x58];
};

class CombatFlankingSearchData
{
public:
    unsigned int QDirection() const { return uiDirection; }

    uint8_t unk00[0x58];
    unsigned int uiDirection;               // 0x58
    uint8_t unk5c[0x4];
};

class CombatPathingGoalPolicyFlank
{
public:
    virtual ~CombatPathingGoalPolicyFlank();

    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const
    {
        NiPoint3 kDelta = arNode.Location - Goal.Location;
        return kDelta.Length();
    }

    BSFastNavmeshTriLocation Goal;                      // 0x08
    CombatTargetLocationSearch* spTargetLocationSearch; // 0x28
    CombatFlankingSearchData* spSearchData;             // 0x30
};

class CombatPathingSearchPolicyFlank
{
public:
    unsigned int GetNodeKey(const CombatNavmeshSearchNode& arNode)
    {
        unsigned int uiKey;
        if (pSearch->QLastAStarNodeSearched())
            uiKey = pSearch->GetLastNodeDirection();
        else
            uiKey = spSearchData->QDirection();
        uiKey |= (static_cast<unsigned int>(static_cast<int>(arNode.Location.y)) & 0x3fff) << 4;
        uiKey |= static_cast<unsigned int>(static_cast<int>(arNode.Location.x) << 18) & 0xfffc0000;
        return uiKey;
    }

    CombatNavmeshSearch* pSearch;                       // 0x00
    CombatPathingRequest* pRequest;                     // 0x08
    bool bBackwardSearch;                               // 0x10
    bool bLargeActor;                                   // 0x11
    bool bCanWalk;                                      // 0x12
    bool bCanSwim;                                      // 0x13
    bool bCanFloat;                                     // 0x14
    uint8_t unk15[0x3];
    CombatFlankingSearchData* spSearchData;             // 0x18
    CombatTargetLocationSearch* spTargetLocationSearch; // 0x20
    uint8_t unk28[0x30];
};

template <class T0, class T1>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public T0, public T1
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode_14112aa50(const BSFastNavmeshTriLocation& arStartNode, float afCost);
};

// src: PC_PDB_2019 0x14112aa50
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::AddStartNode_14112aa50(const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node = CreateSearchNode(arStartNode, 0.0f, 0, 0, CombatFlagsT<char>(0));
    unsigned int uiKey = GetNodeKey(node);      // Q14: split out for evaluation order
    float fHeuristic = GetHeuristic(node);      // Q14: split out for evaluation order
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pResult =
        AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(uiKey, node, afCost, fHeuristic);
    if (!pStartAStarNode)
        pStartAStarNode = pResult;
    return pResult;
}
}   // namespace f4m_14112aa50
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x14112abc0
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_14112abc0 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14112abc0 (CombatNavmeshSearchT<CombatPathingGoalPolicyFlank,
// CombatPathingSearchPolicyFlank>::AddStartNode, parameters and local 'node', Game/AI/Combat/CombatBehaviorFlankingMovement.cpp).
// Non-shared stand-in types follow the PC_PDB_2019 layouts and member names needed by this function.

class BSNavmesh;
class CombatPathBuilder;
class CombatPathingSearchArea;
class CombatPathingGoalPolicy;
class CombatPathingSearchPolicy;
class CombatFlankingSearchData;
class CombatTargetLocationSearch;
template <class T0> class BSScrapArray;
template <class T0, int I1> class BSTSmallArray;

struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& aTriHandle)
        : pNavMesh(aTriHandle.pNavMesh), usTriangle(aTriHandle.usTriangle)
    {
    }
    BSFastNavmeshTriHandle(BSNavmesh* apNavMesh, unsigned short ausTriangle)
        : pNavMesh(apNavMesh), usTriangle(ausTriangle)
    {
    }
    BSFastNavmeshTriHandle();

    BSNavmesh* pNavMesh;            // 0x00
    unsigned short usTriangle;      // 0x08
    uint8_t unk0a[6];
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& aLocation)
        : BSFastNavmeshTriHandle(aLocation), Location(aLocation.Location)
    {
    }
    BSFastNavmeshTriLocation();

    NiPoint3 Location;              // 0x10
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdgeIndex;                 // 0x10
    uint8_t unk14[4];
};

template <class T0>
class CombatFlagsT
{
public:
    CombatFlagsT(T0 aFlags) : Flags(aFlags) {}
    CombatFlagsT();

    operator T0() const { return Flags; }

    T0 Flags;                       // 0x00
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum FLAGS
    {
        PROCESSED = 1,
        GOAL = 2,
        PREFERRED = 4
    };

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arSearchNode, float afDistance,
                            unsigned short ausUserData, unsigned char aucGoalIndex,
                            CombatFlagsT<char> aFlags)
        : BSFastNavmeshTriLocation(arSearchNode),
          fDistance(afDistance),
          usUserData(ausUserData),
          ucGoalIndex(aucGoalIndex),
          Flags(aFlags)
    {
    }
    CombatNavmeshSearchNode();

    float fDistance;                // 0x20
    unsigned short usUserData;      // 0x24
    unsigned char ucGoalIndex;      // 0x26
    CombatFlagsT<char> Flags;       // 0x27
};

class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;

    uint8_t unk00[0x160];
};

class CombatPathingRequest
{
public:
    bool CheckLocationPreferred(const NiPoint3& arLocation) const
    {
        return spSearchArea && spSearchArea->CheckPreferredLocation(arLocation, fRadius);
    }

    uint8_t unk00[0xc0];
    float fRadius;                              // 0xc0 (ActorAttributes.fRadius)
    uint8_t unkC4[0x94];
    CombatPathingSearchArea* spSearchArea;      // 0x158
    uint8_t unk160[0x8];
};

template <class T0, class T1>
class AStarNode
{
public:
    unsigned __int64 QKey() const { return iKey; }
    AStarNode<T0, T1>* QParentNode() const { return pParentAStarNode; }

    float fCost;                            // 0x00
    float fHeuristic;                       // 0x04
    T0 NodeData;                            // 0x08
    T1 ParentLink;                          // 0x30
    unsigned __int64 iKey;                  // 0x48
    AStarNode<T0, T1>* pParentAStarNode;    // 0x50
    AStarNode<T0, T1>** ppPrevNode;         // 0x58
    AStarNode<T0, T1>* pNextNode;           // 0x60
};

template <class T0, class T1, int I2>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    virtual bool GetNodeConnections(const AStarNode<T0, T1>*, BSTSmallArray<AStarNode<T0, T1>*, 3>&) = 0;
    virtual bool IsGoalNode(const AStarNode<T0, T1>*) = 0;

    // Q14: noalias models the original TU's intra-TU knowledge (template defined in the header) that aNodeData does not escape.
    __declspec(noalias) AStarNode<T0, T1>* AddNode(unsigned __int64 aiKey, const T0& aNodeData, float afCost, float afHeuristic);
    AStarNode<T0, T1>* QLastAStarNodeSearched() const { return pLastSearchedNode; }

    uint8_t unk08[0x108];
    AStarNode<T0, T1>* pBestNodeSoFar;      // 0x110
    AStarNode<T0, T1>* pLastSearchedNode;   // 0x118
    AStarNode<T0, T1>* pStartAStarNode;     // 0x120
    uint8_t unk128[0x40];
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
public:
    enum STATE
    {
        NONE = 0,
        FINISHED = 1,
        FAILED = 2
    };

    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost) = 0;
    virtual void AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>& arStartNodes) = 0;
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink,
                                                                                 AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParentNode, float afCost) = 0;
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>& arNode,
                                                                                     const NiPoint3& arLocation, unsigned short ausUserData) = 0;
    virtual STATE Search() = 0;
    virtual CombatPathingGoalPolicy* GetGoalPolicy(unsigned int auiIndex) = 0;
    virtual CombatPathingSearchPolicy* GetSearchPolicy(unsigned int auiIndex) = 0;

    CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation& arSearchNode, float afDistance,
                                             unsigned short ausUserData, unsigned char aucGoalIndex,
                                             CombatFlagsT<char> aFlags)
    {
        return CombatNavmeshSearchNode(arSearchNode, afDistance, ausUserData, aucGoalIndex,
                                       aFlags | (spRequest->CheckLocationPreferred(arSearchNode.Location) ? CombatNavmeshSearchNode::PREFERRED : 0));
    }

    // Q14: reading pLastSearchedNode via a helper called after QLastAStarNodeSearched() keeps the memory compare and reload in GetNodeKey.
    unsigned int GetLastNodeDirection() const
    {
        if (pLastSearchedNode->QParentNode() && !pLastSearchedNode->ParentLink.pNavMesh && pLastSearchedNode->ParentLink.usTriangle == 0xffff)
            return 0xf;
        return static_cast<unsigned int>(pLastSearchedNode->QKey()) & 0xf;
    }

    CombatPathBuilder* pBuilder;            // 0x168
    CombatPathingRequest* spRequest;        // 0x170
    uint8_t unk178[0x58];
};

class CombatFlankingSearchData
{
public:
    unsigned int QDirection() const { return uiDirection; }

    uint8_t unk00[0x58];
    unsigned int uiDirection;               // 0x58
    uint8_t unk5c[0x4];
};

class CombatPathingGoalPolicyFlank
{
public:
    virtual ~CombatPathingGoalPolicyFlank();

    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const
    {
        NiPoint3 kDelta = arNode.Location - Goal.Location;
        return kDelta.Length();
    }

    BSFastNavmeshTriLocation Goal;                      // 0x08
    CombatTargetLocationSearch* spTargetLocationSearch; // 0x28
    CombatFlankingSearchData* spSearchData;             // 0x30
};

class CombatPathingSearchPolicyFlank
{
public:
    unsigned int GetNodeKey(const CombatNavmeshSearchNode& arNode)
    {
        unsigned int uiKey;
        if (pSearch->QLastAStarNodeSearched())
            uiKey = pSearch->GetLastNodeDirection();
        else
            uiKey = spSearchData->QDirection();
        uiKey |= (static_cast<unsigned int>(static_cast<int>(arNode.Location.y)) & 0x3fff) << 4;
        uiKey |= static_cast<unsigned int>(static_cast<int>(arNode.Location.x) << 18) & 0xfffc0000;
        return uiKey;
    }

    CombatNavmeshSearch* pSearch;                       // 0x00
    CombatPathingRequest* pRequest;                     // 0x08
    bool bBackwardSearch;                               // 0x10
    bool bLargeActor;                                   // 0x11
    bool bCanWalk;                                      // 0x12
    bool bCanSwim;                                      // 0x13
    bool bCanFloat;                                     // 0x14
    uint8_t unk15[0x3];
    CombatFlankingSearchData* spSearchData;             // 0x18
    CombatTargetLocationSearch* spTargetLocationSearch; // 0x20
    uint8_t unk28[0x30];
};

template <class T0, class T1>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public T0, public T1
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
};

// src: PC_PDB_2019 0x14112abc0
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node = CreateSearchNode(arStartNode, 0.0f, 0, 0, CombatFlagsT<char>(0));
    unsigned int uiKey = GetNodeKey(node);      // Q14: split out for evaluation order
    float fHeuristic = GetHeuristic(node);      // Q14: split out for evaluation order
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pResult =
        AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(uiKey, node, afCost, fHeuristic);
    if (!pStartAStarNode)
        pStartAStarNode = pResult;
    return pResult;
}
}   // namespace f4m_14112abc0
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
