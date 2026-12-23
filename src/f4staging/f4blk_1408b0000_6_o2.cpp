// src/f4staging/f4blk_1408b0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1408b6290
namespace f4m_1408b6290 {
// src: PC_PDB_2019 0x1408b6290 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and enumerator names, layouts)

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (QNavmeshID in slot 1)
class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;
};

// src: PDB 1.10.155 (members, the copy constructor, operator unsigned __int64)
struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle)
        : pNavMesh(arHandle.pNavMesh), usTriangle(arHandle.usTriangle)
    {
    }

    operator unsigned __int64() const
    {
        const unsigned int uiKey = (pNavMesh->QNavmeshID() << 16) | usTriangle;
        return uiKey;
    }

    BSNavmesh* pNavMesh;
    unsigned short usTriangle;  // 08
};

// src: PDB 1.10.155 (member, the copy constructor)
struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& arLocation)
        : BSFastNavmeshTriHandle(arLocation), Location(arLocation.Location)
    {
    }

    NiPoint3 Location;  // 10
};

struct BSFastNavmeshEdgeHandle;

// src: PDB 1.10.155 (member, the constructor, operator char)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}
    operator T() const { return Flags; }

    T Flags;
};

// src: PDB 1.10.155 (members, FLAGS, the constructor)
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum FLAGS
    {
        PROCESSED = 1,
        GOAL = 2,
        PREFERRED = 4
    };

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLocation, float afDistance, unsigned short ausUserData,
                            unsigned char aucGoalIndex, CombatFlagsT<char> aFlags)
        : BSFastNavmeshTriLocation(arLocation), fDistance(afDistance), usUserData(ausUserData),
          ucGoalIndex(aucGoalIndex), Flags(aFlags)
    {
    }

    float fDistance;              // 20
    unsigned short usUserData;    // 24
    unsigned char ucGoalIndex;    // 26
    CombatFlagsT<char> Flags;     // 27
};

// src: PDB 1.10.155 (member, operator T*, operator->)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (CheckPreferredLocation)
class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};

// src: PDB 1.10.155 (member)
class BSPathingActorAttributes
{
public:
    float fRadius;
    uint8_t unknown004[0x1C];
};

// src: PDB 1.10.155 (members, CheckLocationPreferred; its body follows the game's own copy of it)
class CombatPathingRequest
{
public:
    bool CheckLocationPreferred(const NiPoint3& arLocation) const
    {
        return spSearchArea && spSearchArea->CheckPreferredLocation(arLocation, ActorAttributes.fRadius);
    }

    uint8_t unknown000[0xC0];
    BSPathingActorAttributes ActorAttributes;          // C0
    uint8_t unknown0E0[0x78];
    NiPointer<CombatPathingSearchArea> spSearchArea;   // 158
    uint8_t unknown160[0x8];
};

template <class NodeT, class EdgeT>
class AStarNode;

template <class T, unsigned int Capacity>
class BSTSmallArray;

// src: PDB 1.10.155 (members, the destructor in slot 0, GetNodeConnections and IsGoalNode in slots 1 and 2,
// AddStartNode, AddNode; AddStartNode's body follows the game's own copy of it)
template <class NodeT, class EdgeT, unsigned int ConnectionCount>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    virtual bool GetNodeConnections(const AStarNode<NodeT, EdgeT>* apNode,
                                    BSTSmallArray<AStarNode<NodeT, EdgeT>*, ConnectionCount>& arConnections) = 0;
    virtual bool IsGoalNode(const AStarNode<NodeT, EdgeT>* apNode) = 0;

    AStarNode<NodeT, EdgeT>* AddStartNode(unsigned __int64 auiKey, const NodeT& arNode, float afCost, float afHeuristic)
    {
        AStarNode<NodeT, EdgeT>* pNode = AddNode(auiKey, arNode, afCost, afHeuristic);
        if (!pStartAStarNode)
            pStartAStarNode = pNode;
        return pNode;
    }

    AStarNode<NodeT, EdgeT>* AddNode(unsigned __int64 auiKey, const NodeT& arNode, float afCost, float afHeuristic);

    uint8_t unknown008[0x118];
    AStarNode<NodeT, EdgeT>* pStartAStarNode;  // 120
    uint8_t unknown128[0x40];
};

typedef AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> CombatAStarSearch;
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatAStarNode;

// src: PDB 1.10.155 (members, AddStartNode in slot 3, CreateSearchNode; CreateSearchNode's body follows the game's own
// copy of it)
class CombatNavmeshSearch : public CombatAStarSearch
{
public:
    virtual CombatAStarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost) = 0;

    CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation& arLocation, float afDistance,
                                             unsigned short ausUserData, unsigned char aucGoalIndex,
                                             CombatFlagsT<char> aFlags)
    {
        return CombatNavmeshSearchNode(
            arLocation, afDistance, ausUserData, aucGoalIndex,
            aFlags | (spRequest->CheckLocationPreferred(arLocation.Location) ? CombatNavmeshSearchNode::PREFERRED : 0));
    }

    uint8_t unknown168[0x8];
    NiPointer<CombatPathingRequest> spRequest;  // 170
    uint8_t unknown178[0x58];
};

class CombatCoverSearch;

// src: PDB 1.10.155 (member)
class CombatPathingGoalPolicy
{
public:
    CombatNavmeshSearch* pSearch;
};

// src: PDB 1.10.155 (member, GetHeuristic)
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy
{
public:
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    NiPointer<CombatCoverSearch> spCoverSearch;  // 08
};

class CombatPathingGoalPolicyCovered : public CombatPathingGoalPolicyFindCover
{
};

// src: PDB 1.10.155 (member)
class CombatPathingSearchPolicy
{
public:
    CombatNavmeshSearch* pSearch;
};

// src: PDB 1.10.155 (members)
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy
{
public:
    CombatPathingRequest* pRequest;  // 08
    bool bBackwardSearch;            // 10
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

// src: PDB 1.10.155 (members)
template <class T>
class CombatPathingSearchPolicyTunnel : public T
{
public:
    float fTunnelCost;  // 18
    bool bTunneled;     // 1C
};

// src: PDB 1.10.155 (AddStartNode)
template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy
{
public:
    virtual CombatAStarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
};

// src: PC_PDB_2019 0x1408b6290
template <>
CombatAStarNode*
CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::
    AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node = CreateSearchNode(arStartNode, 0.0f, 0, 0, CombatFlagsT<char>(0));
    const unsigned __int64 uiKey = node;
    return CombatAStarSearch::AddStartNode(uiKey, node, afCost, GetHeuristic(node));
}
}   // namespace f4m_1408b6290

// @f4 0x1408b6390
namespace f4m_1408b6390 {
// src: PC_PDB_2019 0x1408b6390 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and enumerator names, layouts)

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (QNavmeshID in slot 1)
class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;
};

// src: PDB 1.10.155 (members, the copy constructor, operator unsigned __int64)
struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle)
        : pNavMesh(arHandle.pNavMesh), usTriangle(arHandle.usTriangle)
    {
    }

    operator unsigned __int64() const
    {
        const unsigned int uiKey = (pNavMesh->QNavmeshID() << 16) | usTriangle;
        return uiKey;
    }

    BSNavmesh* pNavMesh;
    unsigned short usTriangle;  // 08
};

// src: PDB 1.10.155 (member, the copy constructor)
struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& arLocation)
        : BSFastNavmeshTriHandle(arLocation), Location(arLocation.Location)
    {
    }

    NiPoint3 Location;  // 10
};

struct BSFastNavmeshEdgeHandle;

// src: PDB 1.10.155 (member, the constructor, operator char)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}
    operator T() const { return Flags; }

    T Flags;
};

// src: PDB 1.10.155 (members, FLAGS, the constructor)
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum FLAGS
    {
        PROCESSED = 1,
        GOAL = 2,
        PREFERRED = 4
    };

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLocation, float afDistance, unsigned short ausUserData,
                            unsigned char aucGoalIndex, CombatFlagsT<char> aFlags)
        : BSFastNavmeshTriLocation(arLocation), fDistance(afDistance), usUserData(ausUserData),
          ucGoalIndex(aucGoalIndex), Flags(aFlags)
    {
    }

    float fDistance;              // 20
    unsigned short usUserData;    // 24
    unsigned char ucGoalIndex;    // 26
    CombatFlagsT<char> Flags;     // 27
};

// src: PDB 1.10.155 (member, operator T*, operator->)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (CheckPreferredLocation)
class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};

// src: PDB 1.10.155 (member)
class BSPathingActorAttributes
{
public:
    float fRadius;
    uint8_t unknown004[0x1C];
};

// src: PDB 1.10.155 (members, CheckLocationPreferred; its body follows the game's own copy of it)
class CombatPathingRequest
{
public:
    bool CheckLocationPreferred(const NiPoint3& arLocation) const
    {
        return spSearchArea && spSearchArea->CheckPreferredLocation(arLocation, ActorAttributes.fRadius);
    }

    uint8_t unknown000[0xC0];
    BSPathingActorAttributes ActorAttributes;          // C0
    uint8_t unknown0E0[0x78];
    NiPointer<CombatPathingSearchArea> spSearchArea;   // 158
    uint8_t unknown160[0x8];
};

template <class NodeT, class EdgeT>
class AStarNode;

template <class T, unsigned int Capacity>
class BSTSmallArray;

// src: PDB 1.10.155 (members, the destructor in slot 0, GetNodeConnections and IsGoalNode in slots 1 and 2,
// AddStartNode, AddNode; AddStartNode's body follows the game's own copy of it)
template <class NodeT, class EdgeT, unsigned int ConnectionCount>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    virtual bool GetNodeConnections(const AStarNode<NodeT, EdgeT>* apNode,
                                    BSTSmallArray<AStarNode<NodeT, EdgeT>*, ConnectionCount>& arConnections) = 0;
    virtual bool IsGoalNode(const AStarNode<NodeT, EdgeT>* apNode) = 0;

    AStarNode<NodeT, EdgeT>* AddStartNode(unsigned __int64 auiKey, const NodeT& arNode, float afCost, float afHeuristic)
    {
        AStarNode<NodeT, EdgeT>* pNode = AddNode(auiKey, arNode, afCost, afHeuristic);
        if (!pStartAStarNode)
            pStartAStarNode = pNode;
        return pNode;
    }

    AStarNode<NodeT, EdgeT>* AddNode(unsigned __int64 auiKey, const NodeT& arNode, float afCost, float afHeuristic);

    uint8_t unknown008[0x118];
    AStarNode<NodeT, EdgeT>* pStartAStarNode;  // 120
    uint8_t unknown128[0x40];
};

typedef AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> CombatAStarSearch;
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatAStarNode;

// src: PDB 1.10.155 (members, AddStartNode in slot 3, CreateSearchNode; CreateSearchNode's body follows the game's own
// copy of it)
class CombatNavmeshSearch : public CombatAStarSearch
{
public:
    virtual CombatAStarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost) = 0;

    CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation& arLocation, float afDistance,
                                             unsigned short ausUserData, unsigned char aucGoalIndex,
                                             CombatFlagsT<char> aFlags)
    {
        return CombatNavmeshSearchNode(
            arLocation, afDistance, ausUserData, aucGoalIndex,
            aFlags | (spRequest->CheckLocationPreferred(arLocation.Location) ? CombatNavmeshSearchNode::PREFERRED : 0));
    }

    uint8_t unknown168[0x8];
    NiPointer<CombatPathingRequest> spRequest;  // 170
    uint8_t unknown178[0x58];
};

class CombatCoverSearch;

// src: PDB 1.10.155 (member)
class CombatPathingGoalPolicy
{
public:
    CombatNavmeshSearch* pSearch;
};

// src: PDB 1.10.155 (member, GetHeuristic)
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy
{
public:
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    NiPointer<CombatCoverSearch> spCoverSearch;  // 08
};

class CombatPathingGoalPolicyCovered : public CombatPathingGoalPolicyFindCover
{
};

// src: PDB 1.10.155 (member)
class CombatPathingSearchPolicy
{
public:
    CombatNavmeshSearch* pSearch;
};

// src: PDB 1.10.155 (members)
class CombatPathingSearchPolicyCovered : public CombatPathingSearchPolicy
{
public:
    CombatPathingRequest* pRequest;  // 08
    bool bBackwardSearch;            // 10
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

// src: PDB 1.10.155 (AddStartNode)
template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy
{
public:
    virtual CombatAStarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
};

// src: PC_PDB_2019 0x1408b6390
template <>
CombatAStarNode*
CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyCovered>::
    AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node = CreateSearchNode(arStartNode, 0.0f, 0, 0, CombatFlagsT<char>(0));
    const unsigned __int64 uiKey = node;
    return CombatAStarSearch::AddStartNode(uiKey, node, afCost, GetHeuristic(node));
}
}   // namespace f4m_1408b6390

// @f4 0x1408b6490
namespace f4m_1408b6490 {
// src: PC_PDB_2019 0x1408b6490 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and enumerator names, layouts)

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (QNavmeshID in slot 1)
class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;
};

// src: PDB 1.10.155 (members, the copy constructor, operator unsigned __int64)
struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle)
        : pNavMesh(arHandle.pNavMesh), usTriangle(arHandle.usTriangle)
    {
    }

    operator unsigned __int64() const
    {
        const unsigned int uiKey = (pNavMesh->QNavmeshID() << 16) | usTriangle;
        return uiKey;
    }

    BSNavmesh* pNavMesh;
    unsigned short usTriangle;  // 08
};

// src: PDB 1.10.155 (member, the copy constructor)
struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& arLocation)
        : BSFastNavmeshTriHandle(arLocation), Location(arLocation.Location)
    {
    }

    NiPoint3 Location;  // 10
};

struct BSFastNavmeshEdgeHandle;

// src: PDB 1.10.155 (member, the constructor, operator char)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}
    operator T() const { return Flags; }

    T Flags;
};

// src: PDB 1.10.155 (members, FLAGS, the constructor)
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum FLAGS
    {
        PROCESSED = 1,
        GOAL = 2,
        PREFERRED = 4
    };

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLocation, float afDistance, unsigned short ausUserData,
                            unsigned char aucGoalIndex, CombatFlagsT<char> aFlags)
        : BSFastNavmeshTriLocation(arLocation), fDistance(afDistance), usUserData(ausUserData),
          ucGoalIndex(aucGoalIndex), Flags(aFlags)
    {
    }

    float fDistance;              // 20
    unsigned short usUserData;    // 24
    unsigned char ucGoalIndex;    // 26
    CombatFlagsT<char> Flags;     // 27
};

// src: PDB 1.10.155 (member, operator T*, operator->)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (CheckPreferredLocation)
class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};

// src: PDB 1.10.155 (member)
class BSPathingActorAttributes
{
public:
    float fRadius;
    uint8_t unknown004[0x1C];
};

// src: PDB 1.10.155 (members, CheckLocationPreferred; its body follows the game's own copy of it)
class CombatPathingRequest
{
public:
    bool CheckLocationPreferred(const NiPoint3& arLocation) const
    {
        return spSearchArea && spSearchArea->CheckPreferredLocation(arLocation, ActorAttributes.fRadius);
    }

    uint8_t unknown000[0xC0];
    BSPathingActorAttributes ActorAttributes;          // C0
    uint8_t unknown0E0[0x78];
    NiPointer<CombatPathingSearchArea> spSearchArea;   // 158
    uint8_t unknown160[0x8];
};

template <class NodeT, class EdgeT>
class AStarNode;

template <class T, unsigned int Capacity>
class BSTSmallArray;

// src: PDB 1.10.155 (members, the destructor in slot 0, GetNodeConnections and IsGoalNode in slots 1 and 2,
// AddStartNode, AddNode; AddStartNode's body follows the game's own copy of it)
template <class NodeT, class EdgeT, unsigned int ConnectionCount>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    virtual bool GetNodeConnections(const AStarNode<NodeT, EdgeT>* apNode,
                                    BSTSmallArray<AStarNode<NodeT, EdgeT>*, ConnectionCount>& arConnections) = 0;
    virtual bool IsGoalNode(const AStarNode<NodeT, EdgeT>* apNode) = 0;

    AStarNode<NodeT, EdgeT>* AddStartNode(unsigned __int64 auiKey, const NodeT& arNode, float afCost, float afHeuristic)
    {
        AStarNode<NodeT, EdgeT>* pNode = AddNode(auiKey, arNode, afCost, afHeuristic);
        if (!pStartAStarNode)
            pStartAStarNode = pNode;
        return pNode;
    }

    AStarNode<NodeT, EdgeT>* AddNode(unsigned __int64 auiKey, const NodeT& arNode, float afCost, float afHeuristic);

    uint8_t unknown008[0x118];
    AStarNode<NodeT, EdgeT>* pStartAStarNode;  // 120
    uint8_t unknown128[0x40];
};

typedef AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> CombatAStarSearch;
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatAStarNode;

// src: PDB 1.10.155 (members, AddStartNode in slot 3, CreateSearchNode; CreateSearchNode's body follows the game's own
// copy of it)
class CombatNavmeshSearch : public CombatAStarSearch
{
public:
    virtual CombatAStarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost) = 0;

    CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation& arLocation, float afDistance,
                                             unsigned short ausUserData, unsigned char aucGoalIndex,
                                             CombatFlagsT<char> aFlags)
    {
        return CombatNavmeshSearchNode(
            arLocation, afDistance, ausUserData, aucGoalIndex,
            aFlags | (spRequest->CheckLocationPreferred(arLocation.Location) ? CombatNavmeshSearchNode::PREFERRED : 0));
    }

    uint8_t unknown168[0x8];
    NiPointer<CombatPathingRequest> spRequest;  // 170
    uint8_t unknown178[0x58];
};

class CombatCoverSearch;

// src: PDB 1.10.155 (member)
class CombatPathingGoalPolicy
{
public:
    CombatNavmeshSearch* pSearch;
};

// src: PDB 1.10.155 (member, GetHeuristic)
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy
{
public:
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    NiPointer<CombatCoverSearch> spCoverSearch;  // 08
};

class CombatPathingGoalPolicyCovered : public CombatPathingGoalPolicyFindCover
{
};

// src: PDB 1.10.155 (member)
class CombatPathingSearchPolicy
{
public:
    CombatNavmeshSearch* pSearch;
};

// src: PDB 1.10.155 (members)
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy
{
public:
    CombatPathingRequest* pRequest;  // 08
    bool bBackwardSearch;            // 10
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

// src: PDB 1.10.155 (AddStartNode)
template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy
{
public:
    virtual CombatAStarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
};

// src: PC_PDB_2019 0x1408b6490
template <>
CombatAStarNode*
CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>::
    AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node = CreateSearchNode(arStartNode, 0.0f, 0, 0, CombatFlagsT<char>(0));
    const unsigned __int64 uiKey = node;
    return CombatAStarSearch::AddStartNode(uiKey, node, afCost, GetHeuristic(node));
}
}   // namespace f4m_1408b6490

// @f4 0x1408b6830
namespace f4m_1408b6830 {
// src: reasoned name. A 0x20-byte item of the array.
struct ScrapItem20 {
    char bytes[0x20];
};

// src: reasoned name. A scrap-heap array of 0x20-byte items (block at +8, count at +0x18).
struct ScrapItem20Array {
    void* heap;           // 00
    ScrapItem20* data;    // 08
    uint32_t capacity;    // 10
    uint32_t pad14;       // 14
    uint32_t size;        // 18
};

// src: reasoned name. Something that takes items one at a time (vtable slot 3), with a weight.
class ScrapItem20Taker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Take(const ScrapItem20* item, float weight);  // 03 (reasoned name)
};

// src: reasoned name (one instance of a template). Hands every item of the array to the taker with weight 0.
void FUN_1408b6830(ScrapItem20Taker* taker, const ScrapItem20Array* array)
{
    const ScrapItem20* it = array->size == 0 ? 0 : array->data;
    const ScrapItem20* end = array->size == 0 ? 0 : array->data + array->size;
    for (; it != end; ++it) {
        taker->Take(it, 0.0f);
    }
}
}   // namespace f4m_1408b6830

// @f4 0x1408b6890
namespace f4m_1408b6890 {
// src: reasoned name. A 0x20-byte item of the array.
struct ScrapItem20 {
    char bytes[0x20];
};

// src: reasoned name. A scrap-heap array of 0x20-byte items (block at +8, count at +0x18).
struct ScrapItem20Array {
    void* heap;           // 00
    ScrapItem20* data;    // 08
    uint32_t capacity;    // 10
    uint32_t pad14;       // 14
    uint32_t size;        // 18
};

// src: reasoned name. Something that takes items one at a time (vtable slot 3), with a weight.
class ScrapItem20Taker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Take(const ScrapItem20* item, float weight);  // 03 (reasoned name)
};

// src: reasoned name (one instance of a template). Hands every item of the array to the taker with weight 0.
void FUN_1408b6890(ScrapItem20Taker* taker, const ScrapItem20Array* array)
{
    const ScrapItem20* it = array->size == 0 ? 0 : array->data;
    const ScrapItem20* end = array->size == 0 ? 0 : array->data + array->size;
    for (; it != end; ++it) {
        taker->Take(it, 0.0f);
    }
}
}   // namespace f4m_1408b6890

// @f4 0x1408b68f0
namespace f4m_1408b68f0 {
struct CombatEntry
{
    uint64_t data[4];
};

struct CombatEntries
{
    void* allocator;
    CombatEntry* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    CombatEntry* Iterator(uint32_t index) const
    {
        CombatEntry* iterator = 0;
        if (count)
            iterator = entries + index;
        return iterator;
    }
};

class CombatEntryVisitor
{
public:
    virtual void Reset();
    virtual void Begin();
    virtual void End();
    virtual void Visit(CombatEntry& entry, float elapsed);

    void FUN_1408b68f0(const CombatEntries& entries);
};

void CombatEntryVisitor::FUN_1408b68f0(const CombatEntries& entries)
{
    CombatEntry* current = entries.Iterator(0);
    CombatEntry* end = entries.Iterator(entries.count);
    while (current != end)
    {
        Visit(*current, 0.0f);
        ++current;
    }
}
}   // namespace f4m_1408b68f0

// @f4 0x1408b6950
namespace f4m_1408b6950 {
// src: reasoned name. A 0x20-byte item of the array.
struct ScrapItem20 {
    char bytes[0x20];
};

// src: reasoned name. A scrap-heap array of 0x20-byte items (block at +8, count at +0x18).
struct ScrapItem20Array {
    void* heap;           // 00
    ScrapItem20* data;    // 08
    uint32_t capacity;    // 10
    uint32_t pad14;       // 14
    uint32_t size;        // 18
};

// src: reasoned name. Something that takes items one at a time (vtable slot 3), with a weight.
class ScrapItem20Taker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Take(const ScrapItem20* item, float weight);  // 03 (reasoned name)
};

// src: reasoned name (one instance of a template). Hands every item of the array to the taker with weight 0.
void FUN_1408b6950(ScrapItem20Taker* taker, const ScrapItem20Array* array)
{
    const ScrapItem20* it = array->size == 0 ? 0 : array->data;
    const ScrapItem20* end = array->size == 0 ? 0 : array->data + array->size;
    for (; it != end; ++it) {
        taker->Take(it, 0.0f);
    }
}
}   // namespace f4m_1408b6950

// @f4 0x1408b69b0
namespace f4m_1408b69b0 {
struct Entry
{
    uint64_t recordData[4];
};

struct EntryArray
{
    void* allocator;
    Entry* entries;
    uint64_t storageState;
    uint32_t count;

    const Entry* GetIterator(uint32_t index, uint32_t entryCount) const
    {
        const Entry* iterator = 0;
        if (entryCount)
            iterator = entries + index;
        return iterator;
    }
};

struct EntryProcessor
{
    virtual ~EntryProcessor();
    virtual void BeginProcessing();
    virtual void EndProcessing();
    virtual void Process(const Entry& entry, float weight);

    void FUN_1408b69b0(const EntryArray& source);
};

void EntryProcessor::FUN_1408b69b0(const EntryArray& source)
{
    uint32_t count = source.count;
    const Entry* current = source.GetIterator(0, count);
    const Entry* end = source.GetIterator(count, count);
    for (; current != end; ++current)
        Process(*current, 0.0f);
}
}   // namespace f4m_1408b69b0

// @f4 0x1408b6a10
namespace f4m_1408b6a10 {
// A BSTArray of 0x10-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray10 : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x10-byte item through the scrap allocator's functor and returns its index, or -1.
uint32_t FUN_1408b6a10(ScrapArray10* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x10);
}
}   // namespace f4m_1408b6a10

// @f4 0x1408b6a50
namespace f4m_1408b6a50 {
// A BSTArray of 0x28-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray28 : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x28-byte item through the scrap allocator's functor and returns its index, or -1.
uint32_t FUN_1408b6a50(ScrapArray28* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x28);
}
}   // namespace f4m_1408b6a50

// @f4 0x1408b6a90
namespace f4m_1408b6a90 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x140 bytes inline (count after the inline space).
struct SmallArray140 : public BSTSmallArrayHeapAllocator<0x140>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0xa0-byte item through the small-array allocator's functor and returns its index, or -1.
uint32_t FUN_1408b6a90(SmallArray140* array)
{
    uint32_t capacity = array->capacityAndFlag & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x140>> allocator(array);
    return array->AddUninitialized(allocator, capacity, 0xa0);
}
}   // namespace f4m_1408b6a90

// @f4 0x1408b6ad0
namespace f4m_1408b6ad0 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void FUN_141b119a0(void*, int, int, int);
void FUN_1408b6ad0(Obj* self, int b, int c) { FUN_141b119a0(self->m_value, b, c, 320); }
}   // namespace f4m_1408b6ad0

// @f4 0x1408b6ae0
namespace f4m_1408b6ae0 {
void FUN_141b119a0(void*, void*, void*, int);

void FUN_1408b6ae0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b119a0(apArg1, apArg2, apArg3, 0x140);
}
}   // namespace f4m_1408b6ae0

// @f4 0x1408b6da0
namespace f4m_1408b6da0 {
// src: reasoned name

void* FUN_1408b6af0(void*, void*);

void* FUN_1408b6da0(char* rcx)
{
    return FUN_1408b6af0(rcx + 208, rcx);
}
}   // namespace f4m_1408b6da0

// @f4 0x1408b6db0
namespace f4m_1408b6db0 {
// src: reasoned name

void* FUN_1408b6af0(void*, void*);

void* FUN_1408b6db0(char* rcx)
{
    return FUN_1408b6af0(rcx + 152, rcx);
}
}   // namespace f4m_1408b6db0

// @f4 0x1408b6dc0
namespace f4m_1408b6dc0 {
// src: reasoned name

void* FUN_1408b6af0(void*, void*);

void* FUN_1408b6dc0(char* rcx)
{
    return FUN_1408b6af0(rcx + 120, rcx);
}
}   // namespace f4m_1408b6dc0

// @f4 0x1408b6dd0
namespace f4m_1408b6dd0 {
// src: reasoned name

void* FUN_1408b6af0(void*, void*);

void* FUN_1408b6dd0(char* rcx)
{
    return FUN_1408b6af0(rcx + 64, rcx);
}
}   // namespace f4m_1408b6dd0

// @f4 0x1408b6de0
namespace f4m_1408b6de0 {
struct HandleValueOwner {
    uint8_t unk00[0x18];
    float value;   // 18
};

// src: reasoned layout from this function: the fourth argument (a 16-bit index at +8, 0xFFFF for none)
struct HandleValueKey {
    uint8_t unk00[8];
    uint16_t index;   // 08
};

float FUN_1411ec8d0(HandleValueOwner* owner, void* a, void* b, HandleValueKey* key);   // the value for a real index

// src: the function's name is not known. Returns the owner's +0x18 value for the 0xFFFF index, else FUN_1411ec8d0.
float FUN_1408b6de0(HandleValueOwner* owner, void* a, void* b, HandleValueKey* key)
{
    if (key->index == 0xFFFF) {
        return owner->value;
    }
    return FUN_1411ec8d0(owner, a, b, key);
}
}   // namespace f4m_1408b6de0

// @f4 0x1408b6e00
namespace f4m_1408b6e00 {
// Reference-counted base: vtable, then the count.  src: modding community (CommonLibF4 NiRefObject)
class NiRefObject {
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void DecRefCount()
	{
		const uint32_t newRefCount = static_cast<uint32_t>(_InterlockedDecrement(&refCount));
		if (newRefCount == 0) {
			DeleteThis();
		}
	}

	long refCount;
};

// Smart pointer that releases its object.  src: modding community (CommonLibF4 NiPointer)
template <class T>
class NiPointer {
public:
	~NiPointer()
	{
		if (m_pObject) {
			m_pObject->DecRefCount();
		}
	}

	T* m_pObject;
};

// src: PC_PDB_2019 0x1408b6e00 (element type)
class CombatCoverSearchDebugData : public NiRefObject {
};

// Two values kept together.  src: PC_PDB_2019 0x1408b6e00 (element type)
template <class T1, class T2>
struct BSTTuple {
	T1 first;
	T2 second;
};

// A growable array: the heap allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x1408b6e00
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	void Clear(bool abFreeMemory);
};

// Destroys every element, frees the block when asked, and empties the array.
// src: PC_PDB_2019 0x1408b6e00
template <class T, class Allocator>
void BSTArray<T, Allocator>::Clear(bool abFreeMemory)
{
	if (this->data) {
		const uint32_t count = this->size;
		T* item = static_cast<T*>(this->data);
		for (uint32_t i = 0; i < count; ++i, ++item) {
			item->~T();
		}
		if (abFreeMemory) {
			this->Deallocate();
		}
		this->size = 0;
	}
}

template void BSTArray<BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData> >, BSTArrayHeapAllocator>::Clear(bool);
}   // namespace f4m_1408b6e00

// @f4 0x1408b6e80
namespace f4m_1408b6e80 {
struct BSTTupleFloatCombatController;  // BSTTuple<float,CombatController*>

// BSTArray<BSTTuple<float,CombatController*>, BSTArrayHeapAllocator>
struct BSTTupleFloatCombatControllerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleFloatCombatControllerArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1408b6e80

// @f4 0x1408b6eb0
namespace f4m_1408b6eb0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1408b6eb0(bool enable);
};

void NiCamera::FUN_1408b6eb0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1408b6eb0

// @f4 0x1408b6ee0
namespace f4m_1408b6ee0 {
struct CombatCoverEdge;  // CombatCoverEdge

// BSTArray<CombatCoverEdge, BSTArrayHeapAllocator>
struct CombatCoverEdgeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatCoverEdgeArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1408b6ee0

// @f4 0x1408b6f10
namespace f4m_1408b6f10 {
struct CombatCoverEdgeLocation;  // CombatCoverEdgeLocation

// BSTArray<CombatCoverEdgeLocation, BSTArrayHeapAllocator>
struct CombatCoverEdgeLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatCoverEdgeLocationArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1408b6f10

// @f4 0x1408b6f40
namespace f4m_1408b6f40 {
struct CombatCoverEdgeSegment;  // CombatCoverEdgeSegment

// BSTArray<CombatCoverEdgeSegment, BSTArrayHeapAllocator>
struct CombatCoverEdgeSegmentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatCoverEdgeSegmentArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1408b6f40

// @f4 0x1408b6f70
namespace f4m_1408b6f70 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1408b6f70(bool enable);
};

void NiCamera::FUN_1408b6f70(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1408b6f70

// @f4 0x1408b6fa0
namespace f4m_1408b6fa0 {
// FUN_1408b6fa0: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1408b6fa0 {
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
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
    uint64_t buffer108;  // 108
    uint64_t buffer110;  // 110
    uint64_t buffer118;  // 118
    uint64_t buffer120;  // 120
    uint64_t buffer128;  // 128
    uint64_t buffer130;  // 130
    uint64_t buffer138;  // 138
    uint64_t buffer140;  // 140
};

struct SmallArray_1408b6fa0 {
    void FUN_1408b6fa0(bool a_freeMemory);

    SmallArrayAllocator_1408b6fa0 allocator;  // 00
    BSTArrayBase              base;       // 148
};

void SmallArray_1408b6fa0::FUN_1408b6fa0(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_1408b6fa0

// @f4 0x1408b6fe0
namespace f4m_1408b6fe0 {
void FUN_1424cae30(uint64_t);

void FUN_1408b6fe0(int64_t argument1)



{

  int64_t value1;

  uint64_t value2;

  

  value1 = *(int64_t *)(argument1 + 0x90);

  if (value1 != 0) {

    if (*(uint32_t *)(argument1 + 0xa0) != 0) {

      value2 = (uint64_t)*(uint32_t *)(argument1 + 0xa0);

      do {

        FUN_1424cae30((uint64_t)(value1));

        value1 = value1 + 0x48;

        value2 = value2 - 1;

      } while (value2 != 0);

    }

    *(uint32_t *)(argument1 + 0xa0) = 0;

  }

  return;

}
}   // namespace f4m_1408b6fe0
