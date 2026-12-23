// src/f4staging/f4blk_141130000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1411344d0
namespace f4m_1411344d0 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    bool operator==(const NiPoint3& other) const {
        return x == other.x && y == other.y && z == other.z;
    }
};

class CombatNavmeshSearchNode {
public:
    char precedingFields[0x10];
    NiPoint3 position;
};

class CombatPathBuilder {
public:
    char precedingFields[0x48];
    unsigned int flags;
};

class CombatNavmeshSearch {
public:
    char precedingFields[0x118];
    CombatPathBuilder* builder;
};

class CombatFlankingSearchData {
public:
    char precedingFields[0x34];
    NiPoint3 goal;
    char remainingSearchState[0x18];
    unsigned int goalFlags;
};

class CombatPathingGoalPolicy {
public:
    enum RESULT { kNotGoal, kGoal };

protected:
    CombatNavmeshSearch* search;
};

class CombatPathingGoalPolicyDistract : public CombatPathingGoalPolicy {
public:
    RESULT IsGoal(const CombatNavmeshSearchNode& node);

private:
    char inheritedGoalLocation[0x20];
    CombatFlankingSearchData* flankingData;
};

// src: PC_PDB_2019 0x1411344d0
CombatPathingGoalPolicy::RESULT CombatPathingGoalPolicyDistract::IsGoal(const CombatNavmeshSearchNode& node) {
    const RESULT result = flankingData->goal == node.position ? kGoal : kNotGoal;
    if (result == kGoal)
        flankingData->goalFlags = search->builder->flags & 0xf;
    return result;
}
}   // namespace f4m_1411344d0

// @f4 0x141134620
namespace f4m_141134620 {
// Ref-counted base of the destination data object: vtable and ref count.
struct CombatObject
{
    void* pVtbl;
    uint64_t uiRefCount;
};

// src: PDB 1.10.155
struct CombatFlankingSearchData : CombatObject
{
    NiPoint3 StartLocation;
    NiPoint3 GoalLocation;
    NiPoint3 StartDirection;
    NiPoint3 ChosenLocation;
    float fStartAngle;
    float fGoalAngle;
    float fCurrentAngle;
    float fStartDistance;
    float fFlankDistance;
    float fRange;
    uint32_t uiDirection;
};

struct BSNavmesh;

// src: PDB 1.10.155
struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Location;
};

struct CombatFlagsT
{
    char Flags;
};

// src: PDB 1.10.155
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    float fDistance;
    uint16_t usUserData;
    uint8_t ucGoalIndex;
    CombatFlagsT Flags;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    int iEdgeIndex;
};

// src: PDB 1.10.155
template <class TNode, class TEdge>
class AStarNode
{
public:
    float fCost;
    float fHeuristic;
    TNode NodeData;
    TEdge ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatNavmeshSearchNodeT;

// src: PDB 1.10.155
template <class TNode, class TEdge, int N>
class AStarSearch
{
public:
    virtual ~AStarSearch();

    char pad000[0x110];
    AStarNode<TNode, TEdge>* pLastSearchedNode;
    char pad120[0xa0];
    AStarNode<TNode, TEdge>* pGoalNode;
    char pad1c8[8];

    void BuildPathStart();
};

// src: PDB 1.10.155
class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
public:
    virtual ~CombatNavmeshSearch();

    CombatNavmeshSearch* pSearch;          // CombatPathingGoalPolicy::pSearch
    BSFastNavmeshTriLocation Goal;         // CombatPathingGoalPolicyLocation::Goal
    CombatFlankingSearchData* pSearchData; // CombatPathingGoalPolicyDistract::spSearchData

protected:
    CombatNavmeshSearchNodeT* AddWaypoint(const CombatNavmeshSearchNodeT* apNode);
};

class CombatPathingGoalPolicyDistract;
class CombatPathingSearchPolicyDistract;

// src: PDB 1.10.155
template <class T>
class CombatPathingSearchPolicyTunnel
{
};

// src: PDB 1.10.155
template <class TGoalPolicy, class TSearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch
{
protected:
    virtual bool IsGoalNode(const CombatNavmeshSearchNodeT* apNode);
};

// src: PC_PDB_2019 0x141134620
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyDistract,
                          CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract>>::
    IsGoalNode(const CombatNavmeshSearchNodeT* apNode)
{
    CombatFlankingSearchData* pData = pSearchData;
    int eMatch = (pData->ChosenLocation.x == apNode->NodeData.Location.x
                  && pData->ChosenLocation.y == apNode->NodeData.Location.y
                  && pData->ChosenLocation.z == apNode->NodeData.Location.z)
                     ? 1
                     : 0;
    char cMatch = (char)eMatch;
    int eResult = cMatch != 0;
    if (eResult == 1)
        pData->uiDirection = static_cast<uint32_t>(pSearch->pLastSearchedNode->iKey & 0xF);
    else if (eResult == 5)
    {
        AddWaypoint(apNode);
        BuildPathStart();
    }
    else if (eResult == 2)
        pGoalNode = const_cast<CombatNavmeshSearchNodeT*>(apNode);
    return eResult == 1;
}
}   // namespace f4m_141134620

// @f4 0x1411346c0
namespace f4m_1411346c0 {
struct Request_1411346c0
{
    char pad00[0x18];
    float x;
    float y;
    float z;
};

struct Goal_1411346c0
{
    char pad00[0x34];
    float x;
    float y;
    float z;
    char pad40[0x58 - 0x40];
    uint32_t mode;
};

struct Info_1411346c0
{
    char pad00[0x48];
    uint32_t flags;
};

struct Settings_1411346c0
{
    char pad00[0x118];
    Info_1411346c0* info;
};

class Search_1411346c0;
void FUN_1411e6ac0(Search_1411346c0* self, Request_1411346c0* request) throw();
void FUN_14086baf0(Search_1411346c0* self) throw();

class Search_1411346c0
{
public:
    virtual void v0();
    virtual void v1();
    virtual bool FUN_1411346c0(Request_1411346c0* request) throw();

    char pad08[0x1c0 - 0x08];
    Request_1411346c0* current;     // 0x1c0
    char pad1c8[0x1d0 - 0x1c8];
    Settings_1411346c0* settings;   // 0x1d0
    char pad1d8[0x1f8 - 0x1d8];
    Goal_1411346c0* goal;           // 0x1f8
};


static inline int Same_1411346c0(const Request_1411346c0* r, const Goal_1411346c0* g)
{
    if (g->x == r->x && g->y == r->y && g->z == r->z)
        return 1;
    return 0;
}
bool Search_1411346c0::FUN_1411346c0(Request_1411346c0* request) throw()
{
    Goal_1411346c0* g = goal;
    uint8_t same = Same_1411346c0(request, g);
    int state = same != 0;
    if (state == 1) {
        g->mode = settings->info->flags & 0xf;
    } else if (state == 5) {
        FUN_1411e6ac0(this, request);
        FUN_14086baf0(this);
    } else if (state == 2) {
        current = request;
    }
    return state == 1;
}
}   // namespace f4m_1411346c0
