// src/f4staging/f4blk_141110000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <stdint.h>
#include <stddef.h>
#include "NiPoint3.h"

// @f4 0x141110580
namespace f4m_141110580 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;
    __forceinline NiPoint3 operator-(const NiPoint3& o) const {
        NiPoint3 r = { x - o.x, y - o.y, z - o.z };
        return r;
    }
    __forceinline float Length() const {
        return sqrtf(x * x + y * y + z * z);
    }
    __forceinline float LengthSq() const {
        return y * y + x * x + z * z;
    }
    __forceinline bool operator==(const NiPoint3& o) const {
        return x == o.x && y == o.y && z == o.z;
    }
    __forceinline bool operator!=(const NiPoint3& o) const {
        return !(*this == o);
    }
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetNavmeshID() const;
};

struct BSFastNavmeshEdgeHandle {
    BSNavmesh* pNavmesh;
    uint16_t usEdge;
    uint16_t unk0a;
    uint32_t unk0c;
    uint32_t uiFlags;
    __forceinline BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& o) {
        pNavmesh = o.pNavmesh;
        usEdge = o.usEdge;
        uiFlags = o.uiFlags;
        return *this;
    }
};

class CombatNavmeshSearchNode {
public:
    BSNavmesh* pNavmesh;
    uint16_t usTriangle;
    uint16_t unk0a;
    uint32_t unk0c;
    NiPoint3 kPoint;
    uint32_t unk1c;
};

template <class NodeT, class EdgeT>
class AStarNode {
public:
    float fCost;
    uint32_t unk04;
    NodeT kNode;
    uint64_t unk28;
    EdgeT kEdge;
    uint64_t unk48;
    AStarNode* pParent;
};

template <class NodeT, class EdgeT, uint32_t N>
class AStarSearch {
public:
    virtual ~AStarSearch();
    uint8_t unk00[0x1c8];
    AStarNode<NodeT, EdgeT>* AddNode(uint64_t auiKey, const NodeT& arNode, float afCost, float afHeuristic);
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x18];
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                        const BSFastNavmeshEdgeHandle& arEdge, float afDist) const;
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x18];
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                        const BSFastNavmeshEdgeHandle& arEdge, float afDist) const;
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel : public BasePolicy {
public:
    float fTunnelCost;
    __forceinline float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                                      const BSFastNavmeshEdgeHandle& arEdge, float afDist) const {
        if (arEdge.usEdge == 0xFFFF) {
            return fTunnelCost;
        }
        return BasePolicy::CalculateCost(arFrom, arTo, arEdge, afDist);
    }
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    GoalPolicy kGoalPolicy;
    SearchPolicy kSearchPolicy;

    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddNode(
        const CombatNavmeshSearchNode& arNode,
        const BSFastNavmeshEdgeHandle& arEdge,
        AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParent,
        float afCostMultiplier);
};


class CombatPathingGoalPolicyFindAttackLocation {
public:
    uint8_t unk00[0x18];
    NiPoint3 kTarget;
    uint8_t unk24[0xc];
    float fMinDist;
    float fMaxDist;
    uint8_t unk38[0x60];
    __forceinline float GetHeuristic(const CombatNavmeshSearchNode& arNode) const {
        float dx = arNode.kPoint.x - kTarget.x;
        float dy = arNode.kPoint.y - kTarget.y;
        float dz = arNode.kPoint.z - kTarget.z;
        float d2 = dy * dy + dx * dx + dz * dz;
        if (d2 < fMinDist * fMinDist) {
            return fMinDist - sqrtf(d2);
        }
        if (d2 > fMaxDist * fMaxDist) {
            return sqrtf(d2) - fMaxDist;
        }
        return 0.0f;
    }
};

// src: PC_PDB_2019 0x141110580
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddNode(
    const CombatNavmeshSearchNode& arNode,
    const BSFastNavmeshEdgeHandle& arEdge,
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParent,
    float afCostMultiplier)
{
    const CombatNavmeshSearchNode& rParent = apParent->kNode;
    NiPoint3 diff = rParent.kPoint - arNode.kPoint;
    float fCost = kSearchPolicy.CalculateCost(rParent, arNode, arEdge, diff.Length());
    if (fCost > 1073741824.0f) {
        fCost = 1073741824.0f;
    } else if (fCost < 0.0f) {
        fCost = 0.0f;
    }
    float fTotalCost = fCost * afCostMultiplier + apParent->fCost;
    uint32_t uiKey = (arNode.pNavmesh->GetNavmeshID() << 16) | arNode.usTriangle;
    float fHeur = kGoalPolicy.GetHeuristic(arNode);
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pNew =
        AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(
            uiKey, arNode, fTotalCost, fHeur);
    if (pNew) {
        pNew->pParent = apParent;
        pNew->kEdge = arEdge;
    }
    return pNew;
}
}   // namespace f4m_141110580

// @f4 0x141110720
namespace f4m_141110720 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;
    __forceinline NiPoint3 operator-(const NiPoint3& o) const {
        NiPoint3 r = { x - o.x, y - o.y, z - o.z };
        return r;
    }
    __forceinline float Length() const {
        return sqrtf(y * y + x * x + z * z);
    }
    __forceinline float LengthSq() const {
        return y * y + x * x + z * z;
    }
    __forceinline bool operator==(const NiPoint3& o) const {
        return x == o.x && y == o.y && z == o.z;
    }
    __forceinline bool operator!=(const NiPoint3& o) const {
        return !(*this == o);
    }
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetNavmeshID() const;
};

struct BSFastNavmeshEdgeHandle {
    BSNavmesh* pNavmesh;
    uint16_t usEdge;
    uint16_t unk0a;
    uint32_t unk0c;
    uint32_t uiFlags;
    __forceinline BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& o) {
        pNavmesh = o.pNavmesh;
        usEdge = o.usEdge;
        uiFlags = o.uiFlags;
        return *this;
    }
};

class CombatNavmeshSearchNode {
public:
    BSNavmesh* pNavmesh;
    uint16_t usTriangle;
    uint16_t unk0a;
    uint32_t unk0c;
    NiPoint3 kPoint;
    uint32_t unk1c;
};

template <class NodeT, class EdgeT>
class AStarNode {
public:
    float fCost;
    uint32_t unk04;
    NodeT kNode;
    uint64_t unk28;
    EdgeT kEdge;
    uint64_t unk48;
    AStarNode* pParent;
};

template <class NodeT, class EdgeT, uint32_t N>
class AStarSearch {
public:
    virtual ~AStarSearch();
    uint8_t unk00[0x1c8];
    AStarNode<NodeT, EdgeT>* AddNode(uint64_t auiKey, const NodeT& arNode, float afCost, float afHeuristic);
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x18];
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                        const BSFastNavmeshEdgeHandle& arEdge, float afDist) const;
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x18];
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                        const BSFastNavmeshEdgeHandle& arEdge, float afDist) const;
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel : public BasePolicy {
public:
    float fTunnelCost;
    __forceinline float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                                      const BSFastNavmeshEdgeHandle& arEdge, float afDist) const {
        if (arEdge.usEdge == 0xFFFF) {
            return fTunnelCost;
        }
        return BasePolicy::CalculateCost(arFrom, arTo, arEdge, afDist);
    }
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    GoalPolicy kGoalPolicy;
    SearchPolicy kSearchPolicy;

    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddNode(
        const CombatNavmeshSearchNode& arNode,
        const BSFastNavmeshEdgeHandle& arEdge,
        AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParent,
        float afCostMultiplier);
};


class CombatPathingGoalPolicyFindAttackLocation {
public:
    uint8_t unk00[0x18];
    NiPoint3 kTarget;
    uint8_t unk24[0xc];
    float fMinDist;
    float fMaxDist;
    uint8_t unk38[0x60];
    __forceinline float GetHeuristic(const CombatNavmeshSearchNode& arNode) const {
        float dx = arNode.kPoint.x - kTarget.x;
        float dy = arNode.kPoint.y - kTarget.y;
        float dz = arNode.kPoint.z - kTarget.z;
        float d2 = dy * dy + dx * dx + dz * dz;
        if (d2 < fMinDist * fMinDist) {
            return fMinDist - sqrtf(d2);
        }
        if (d2 > fMaxDist * fMaxDist) {
            return sqrtf(d2) - fMaxDist;
        }
        return 0.0f;
    }
};

// src: PC_PDB_2019 0x141110720
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >::AddNode(
    const CombatNavmeshSearchNode& arNode,
    const BSFastNavmeshEdgeHandle& arEdge,
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParent,
    float afCostMultiplier)
{
    const CombatNavmeshSearchNode& rParent = apParent->kNode;
    NiPoint3 diff = rParent.kPoint - arNode.kPoint;
    float fCost = kSearchPolicy.CalculateCost(rParent, arNode, arEdge, diff.Length());
    if (fCost > 1073741824.0f) {
        fCost = 1073741824.0f;
    } else if (fCost < 0.0f) {
        fCost = 0.0f;
    }
    float fTotalCost = fCost * afCostMultiplier + apParent->fCost;
    uint32_t uiKey = (arNode.pNavmesh->GetNavmeshID() << 16) | arNode.usTriangle;
    float fHeur = kGoalPolicy.GetHeuristic(arNode);
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pNew =
        AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(
            uiKey, arNode, fTotalCost, fHeur);
    if (pNew) {
        pNew->pParent = apParent;
        pNew->kEdge = arEdge;
    }
    return pNew;
}
}   // namespace f4m_141110720

// @f4 0x1411108b0
namespace f4m_1411108b0 {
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
    uint8_t pad178[0x70];
    NavVec3 center;
    uint8_t pad1f4[0xc];
    float rMin;
    float rMax;

    // src: PC_PDB_2019 0x1411108b0
    void* FUN_1411108b0(const NavSrc* src, float arg3);
};

void* NavSearchNode::FUN_1411108b0(const NavSrc* src, float arg3) {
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
    float dx = x - this->center.x;
    float rmin = this->rMin;
    float dy = y - this->center.y;
    float dz = z - this->center.z;
    float d2 = dx * dx + dy * dy + dz * dz;
    float dist;
    if (d2 < rmin * rmin) {
        dist = rmin - sqrtf(d2);
    } else {
        float rmax = this->rMax;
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
}   // namespace f4m_1411108b0

// @f4 0x141110a30
namespace f4m_141110a30 {
struct BSNavmeshVtbl
{
    void* reserved;
    unsigned int (__fastcall *QNavmeshID)(void* self);  // src: PDB 1.10.155
};

struct BSNavmesh
{
    BSNavmeshVtbl* vtable;  // src: PDB 1.10.155
};

struct __declspec(align(8)) BSFastNavmeshTriHandle  // src: PDB 1.10.155
{
    BSNavmesh* pNavMesh;        // +0x00
    unsigned short usTriangle;  // +0x08
    unsigned short pad0A;
    unsigned int pad0C;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle  // src: PDB 1.10.155
{
    NiPoint3 Location;  // +0x10
};

struct CombatFlagsT  // src: PDB 1.10.155
{
    char Flags;
};

struct CombatNavmeshSearchNode : BSFastNavmeshTriLocation  // src: PDB 1.10.155
{
    float fDistance;           // +0x20
    unsigned short usUserData; // +0x24
    unsigned char ucGoalIndex; // +0x26
    CombatFlagsT Flags;        // +0x27
};

struct CombatRange  // src: PDB 1.10.155
{
    float fMinRange;
    float fMaxRange;
};

struct CombatPathingSearchArea;  // src: PDB 1.10.155

struct CombatPathingRequest  // src: PDB 1.10.155
{
    char pad0[0xc0];
    float fRadius;  // +0xc0, ActorAttributes.fRadius
    char padC4[0x94];
    CombatPathingSearchArea* m_pObject;  // +0x158, spSearchArea.m_pObject
};

extern "C" bool FUN_14086c350(CombatPathingSearchArea* area, const NiPoint3* location, float radius);  // src: PDB 1.10.155 (CombatPathingSearchArea::CheckPreferredLocation)
extern "C" void* FUN_140869890(void* self, unsigned __int64 key, CombatNavmeshSearchNode* node, float cost, float heuristic);  // src: PDB 1.10.155 (AStarSearch::AddNode)

// AddStartNode of CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>.  // src: PDB 1.10.155
struct CombatNavmeshSearchT  // src: PDB 1.10.155
{
    char pad0[0x120];
    void* pStartAStarNode;  // +0x120
    char pad128[0x48];
    CombatPathingRequest* pPtr;  // +0x170, spRequest.pPtr
    char pad178[0x60];
    BSFastNavmeshTriLocation Goal;  // +0x1d8
    void* spAimController;          // +0x1f8
    CombatRange OptimalRange;       // +0x200

    void* FUN_141110a30(const BSFastNavmeshTriLocation* arStartNode, float afCost);
};

void* CombatNavmeshSearchT::FUN_141110a30(const BSFastNavmeshTriLocation* arStartNode, float afCost)
{
    CombatPathingRequest* pPtr = this->pPtr;
    CombatPathingSearchArea* pArea = pPtr->m_pObject;
    int preferred = pArea != nullptr && FUN_14086c350(pArea, &arStartNode->Location, pPtr->fRadius);

    BSNavmesh* pNavMesh = arStartNode->pNavMesh;
    unsigned short usTriangle = arStartNode->usTriangle;
    NiPoint3 loc = arStartNode->Location;
    float y = loc.y;
    float x = loc.x;
    float z = loc.z;

    CombatNavmeshSearchNode node;
    node.fDistance = 0.0f;
    node.usUserData = 0;
    node.Location.x = x;
    node.Location.y = y;
    node.Location.z = z;
    node.pNavMesh = pNavMesh;
    node.usTriangle = usTriangle;
    node.Flags.Flags = (char)preferred ? 4 : 0;
    BSNavmeshVtbl* vtable = pNavMesh->vtable;
    node.ucGoalIndex = 0;
    unsigned int id = vtable->QNavmeshID(pNavMesh);
    unsigned int key = (id << 16) | usTriangle;

    float fMinRange = this->OptimalRange.fMinRange;
    float distSq = (y - this->Goal.Location.y) * (y - this->Goal.Location.y)
                 + (x - this->Goal.Location.x) * (x - this->Goal.Location.x)
                 + (z - this->Goal.Location.z) * (z - this->Goal.Location.z);
    float heuristic;
    if (distSq < fMinRange * fMinRange)
        heuristic = fMinRange - sqrtf(distSq);
    else
    {
        float fMaxRange = this->OptimalRange.fMaxRange;
        if (distSq > fMaxRange * fMaxRange)
            heuristic = sqrtf(distSq) - fMaxRange;
        else
            heuristic = 0.0f;
    }

    void* result = FUN_140869890(this, key, &node, afCost, heuristic);
    if (this->pStartAStarNode == nullptr)
        this->pStartAStarNode = result;
    return result;
}
}   // namespace f4m_141110a30
