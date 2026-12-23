// src/f4staging/f4blk_141010000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"
#include <stdint.h>
#include <stddef.h>

// @f4 0x14101bc50
namespace f4m_14101bc50 {
// src: PC_PDB_2019 0x14101bc50
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddNode

extern float DAT_143724110; // largest cost one step may add

struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
};

struct BSNavmeshInfoMap
{
    virtual void v0();
    virtual uint32_t GetNavmeshIndex() const; // +0x08
};

struct BSFastNavmeshTriHandle
{
    BSNavmeshInfoMap* pNavmesh;
    uint16_t usTriangle; // +0x08
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    int32_t iEdgeIndex; // +0x10

    BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& other)
    {
        pNavmesh = other.pNavmesh;
        usTriangle = other.usTriangle;
        iEdgeIndex = other.iEdgeIndex;
        return *this;
    }

    bool IsValid() const { return usTriangle != 0xffff; }
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 kPosition; // +0x10
};

struct CombatNavmeshSearchNode : BSFastNavmeshTriLocation
{
    float fDistance;
    uint16_t usUserData;
    uint8_t ucGoalIndex;
    uint8_t Flags;

    uint32_t GetKey() const
    {
        return (pNavmesh->GetNavmeshIndex() << 16) | usTriangle;
    }
};

struct AStarNode
{
    float fCost;
    float fHeuristic;
    CombatNavmeshSearchNode NodeData;        // +0x08
    BSFastNavmeshEdgeHandle ParentLink;      // +0x30
    uint64_t iKey;                           // +0x48
    AStarNode* pParentAStarNode;             // +0x50
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

struct CombatPathingSearchPolicyStandard
{
    uint8_t policyData[0x18];
    float fTunnelCost; // +0x18

    float FUN_1411ec8d0(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                        const BSFastNavmeshEdgeHandle& arLink, float afDistance) const; // CalculateCost
};

struct CombatPathingSearchPolicyTunnel : CombatPathingSearchPolicyStandard
{
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                        const BSFastNavmeshEdgeHandle& arLink, float afDistance) const
    {
        if (!arLink.IsValid())
            return fTunnelCost;
        return FUN_1411ec8d0(arFrom, arTo, arLink, afDistance);
    }
};

inline float ClampCost(float value, float minimum, float maximum)
{
    if (value > maximum)
        return maximum;
    if (value < minimum)
        return minimum;
    return value;
}

struct CombatCoverSearchArea
{
    uint8_t areaData[0x18];
    float fMinDistance; // +0x18
    float fMaxDistance; // +0x1c
    uint8_t moreAreaData[0x2c];
    NiPoint3 kCenter;   // +0x4c
};

struct CombatNavmeshSearch
{
    void* vtable;
    uint8_t searchData[0x1c8];
    void* goalPolicyData;              // +0x1d0
    CombatCoverSearchArea* pCoverArea; // +0x1d8
    CombatPathingSearchPolicyTunnel searchPolicy; // +0x1e0

    AStarNode* FUN_140869890(uint64_t aiKey, const CombatNavmeshSearchNode& arNode, float afCost,
                             float afHeuristic); // AStarSearch::AddNode
    AStarNode* FUN_14101bc50(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink,
                             AStarNode* apParentNode, float afCostMult);

};

AStarNode* CombatNavmeshSearch::FUN_14101bc50(const CombatNavmeshSearchNode& arNode,
                                              const BSFastNavmeshEdgeHandle& arLink, AStarNode* apParentNode,
                                              float afCostMult)
{
    const CombatNavmeshSearchNode& parentData = apParentNode->NodeData;
    const NiPoint3 step = parentData.kPosition - arNode.kPosition;
    float cost = searchPolicy.CalculateCost(parentData, arNode, arLink,
                                            sqrtf(step.x * step.x + step.y * step.y + step.z * step.z));
    if (cost > DAT_143724110)
        cost = DAT_143724110;
    else if (cost < 0.0f)
        cost = 0.0f;
    cost = cost * afCostMult + apParentNode->fCost;

    const uint32_t key = arNode.GetKey();
    const CombatCoverSearchArea* area = pCoverArea;
    const NiPoint3 offset = arNode.kPosition - area->kCenter;
    const float distanceSquared = offset.x * offset.x + offset.y * offset.y + offset.z * offset.z;
    float heuristic;
    const float minDistance = area->fMinDistance;
    if (distanceSquared < minDistance * minDistance)
        heuristic = minDistance - sqrtf(distanceSquared);
    else
    {
        const float maxDistance = area->fMaxDistance;
        if (distanceSquared > maxDistance * maxDistance)
            heuristic = sqrtf(distanceSquared) - maxDistance;
        else
            heuristic = 0.0f;
    }

    AStarNode* node = FUN_140869890(key, arNode, cost, heuristic);
    if (node)
    {
        node->pParentAStarNode = apParentNode;
        node->ParentLink = arLink;
    }
    return node;
}
}   // namespace f4m_14101bc50

// @f4 0x14101bdf0
namespace f4m_14101bdf0 {
class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetID();
};

struct NavmeshLocation {
    BSNavmesh* navmesh;  // +0x00
    uint16_t triangle;   // +0x08
    uint16_t unk0A;
    uint32_t unk0C;
    NiPoint3 position;   // +0x10
};

struct NavmeshEdge {
    void* navmesh;      // +0x00
    uint16_t triangle;  // +0x08
    uint16_t unk0A;
    uint32_t unk0C;
    uint32_t edge;      // +0x10
};

struct SearchNode {
    float cost;                // +0x00
    uint32_t unk04;            // +0x04
    NavmeshLocation location;  // +0x08
};

struct OpenNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* edgeNavmesh;      // +0x30
    uint16_t edgeTriangle;  // +0x38
    uint16_t unk3A;
    uint32_t unk3C;
    uint32_t edge;          // +0x40
    uint32_t unk44;
    uint64_t unk48;
    SearchNode* parent;     // +0x50
};

struct SearchGoal {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    float innerRadius;  // +0x18
    float outerRadius;  // +0x1c
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t unk48;
    NiPoint3 position;  // +0x4c

    float GetHeuristic(const NiPoint3& point) const
    {
        float gx = point.x - position.x;
        float gy = point.y - position.y;
        float gz = point.z - position.z;
        float distanceSquared = gx * gx + gy * gy + gz * gz;
        if (distanceSquared < innerRadius * innerRadius)
            return innerRadius - sqrtf(distanceSquared);
        if (distanceSquared > outerRadius * outerRadius)
            return sqrtf(distanceSquared) - outerRadius;
        return 0.0f;
    }
};

struct GoalPolicy {
    float FUN_1411ec8d0(const NavmeshLocation& from, const NavmeshLocation& location, const NavmeshEdge& edge, float distance);
};

struct CombatNavmeshSearch {
    SearchGoal* GetGoal() const { return *reinterpret_cast<SearchGoal* const*>(reinterpret_cast<const uint8_t*>(this) + 0x1d8); }
    GoalPolicy& GetPolicy() { return *reinterpret_cast<GoalPolicy*>(reinterpret_cast<uint8_t*>(this) + 0x1e0); }

    OpenNode* FUN_140869890(uint64_t key, const NavmeshLocation& location, float cost, float heuristic);
    void FUN_14101bdf0(const NavmeshLocation& location, const NavmeshEdge& edge, SearchNode* parent, float weight);
};

extern float DAT_143724110;

void CombatNavmeshSearch::FUN_14101bdf0(const NavmeshLocation& location, const NavmeshEdge& edge, SearchNode* parent, float weight)
{
    const NavmeshLocation& from = parent->location;
    float dx = from.position.x - location.position.x;
    float dy = from.position.y - location.position.y;
    float dz = from.position.z - location.position.z;
    float stepCost = GetPolicy().FUN_1411ec8d0(from, location, edge, sqrtf(dx * dx + dy * dy + dz * dz));
    if (stepCost > DAT_143724110)
        stepCost = DAT_143724110;
    else if (stepCost < 0.0f)
        stepCost = 0.0f;
    float cost = stepCost * weight + parent->cost;
    uint32_t key = (location.navmesh->GetID() << 16) | location.triangle;
    float heuristic = GetGoal()->GetHeuristic(location.position);
    OpenNode* node = FUN_140869890(key, location, cost, heuristic);
    if (node) {
        node->parent = parent;
        node->edgeNavmesh = edge.navmesh;
        node->edgeTriangle = edge.triangle;
        node->edge = edge.edge;
    }
}
}   // namespace f4m_14101bdf0

// @f4 0x14101bf70
namespace f4m_14101bf70 {
struct NavVec3 { float x, y, z; };
struct NavVt { void* f0; uint32_t (*GetType)(void*); };
struct NavObj { NavVt* vtbl; };
struct NavSrc { NavObj* q00; uint16_t w08; uint8_t pad0a[6]; NavVec3 pos; };
struct NavState {
    NavObj* q00; uint16_t w08, pad0a; uint32_t pad0c;
    NavVec3 pos; uint32_t pad1c; float f20; uint16_t w24; uint8_t b26; uint8_t b27;
};
struct NavSub {
    uint8_t pad00[0xc0];
    float fC0;
    uint8_t padc4[0x94];
    void* p158;
};
struct CoverGoal {
    uint8_t pad00[0x18];
    float rMin;
    float rMax;
    uint8_t pad20[0x2c];
    NavVec3 center;
};

extern "C" {
bool __fastcall FUN_14086c350(void* obj, void* pos, float limit);
void* __fastcall FUN_140869890(void* self, uint64_t packed, const NavState* st, float farg, float dist);
}

struct NavSearchNode {
    uint8_t pad00[0x120];
    void* p120;
    uint8_t pad128[0x48];
    NavSub* p170;
    uint8_t pad178[0x60];
    CoverGoal* goal;

    // src: PC_PDB_2019 0x14101bf70
    void* FUN_14101bf70(const NavSrc* src, float arg3);
};

void* NavSearchNode::FUN_14101bf70(const NavSrc* src, float arg3) {
    NavSub* sub = this->p170;
    uint32_t hit = (sub->p158 && FUN_14086c350(sub->p158, const_cast<NavVec3*>(&src->pos), sub->fC0)) ? 1 : 0;
    uint8_t fl = ((uint8_t)hit) ? 4 : 0;
    NavObj* obj = src->q00;
    uint16_t w = src->w08;
    NavState st;
    float x = src->pos.x; float y = src->pos.y; float z = src->pos.z;
    st.f20 = 0.0f; st.w24 = 0;
    st.pos.x = x; st.pos.y = y; st.pos.z = z;
    st.q00 = obj; st.w08 = w;
    st.b27 = fl;
    NavVt* vt = obj->vtbl;
    st.b26 = 0;
    uint32_t hi = vt->GetType(obj);
    uint32_t packed = (hi << 16) | w;
    CoverGoal* g = this->goal;
    float dx = x - g->center.x;
    float rmin = g->rMin;
    float dy = y - g->center.y;
    float dz = z - g->center.z;
    float d2 = dy * dy + dx * dx + dz * dz;
    float dist;
    if (d2 < rmin * rmin) {
        dist = rmin - sqrtf(d2);
    } else {
        float rmax = g->rMax;
        if (d2 > rmax * rmax) {
            dist = sqrtf(d2) - rmax;
        } else {
            dist = 0.0f;
        }
    }
    void* res = FUN_140869890(this, packed, &st, arg3, dist);
    if (!this->p120) this->p120 = res;
    return res;
}
}   // namespace f4m_14101bf70
