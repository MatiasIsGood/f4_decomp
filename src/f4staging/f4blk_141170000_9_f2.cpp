// src/f4staging/f4blk_141170000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <cstdint>
#include <cmath>

// @f4 0x141179130
namespace f4m_141179130 {
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindValidLocation,
// CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddNode:
// appends one navmesh node to the A* search and links it to its parent. // src: PDB 1.10.155

struct BSNavmesh {
	virtual ~BSNavmesh();
	virtual uint32_t QNavmeshID(); // slot 1 // src: PDB 1.10.155
};

struct BSFastNavmeshEdgeHandle { // src: PDB 1.10.155
	BSNavmesh* pNavMesh;   // 0x00
	uint16_t usTriangle;   // 0x08
	char pad0A[6];         // unknown
	int32_t iEdgeIndex;    // 0x10
};

struct CombatNavmeshSearchNode { // src: PDB 1.10.155
	BSNavmesh* pNavMesh;   // 0x00
	uint16_t usTriangle;   // 0x08
	char pad0A[6];         // unknown
	NiPoint3 Location;     // 0x10
	char pad01C[0x0C];     // unknown
};

struct AStarNode { // AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> // src: PDB 1.10.155
	float fCost;                        // 0x00
	uint32_t uiPad04;
	CombatNavmeshSearchNode NodeData;   // 0x08
	BSFastNavmeshEdgeHandle ParentLink; // 0x30
	char pad044[0x08];
	AStarNode* pParentAStarNode;        // 0x50
};

struct CombatPathingSearchPolicyTunnel { // CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> // src: PDB 1.10.155
	char pad0210[0x18];
	float fTunnelCost; // +0x18 in the policy subobject
};

struct CombatNavmeshSearch { // CombatNavmeshSearchT<CombatPathingGoalPolicyFindValidLocation,
                             // CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>> // src: PDB 1.10.155
	char pad0000[0x1E8];
	CombatPathingSearchPolicyTunnel Policy; // 0x1E8
};

extern float DAT_143724110; // fCombatPathingAddNodeMaxCost // src: PDB 1.10.155

float FUN_1411ec8d0(CombatPathingSearchPolicyTunnel* pPolicy, const CombatNavmeshSearchNode* apPrevNode,
                    const CombatNavmeshSearchNode* arNode, const BSFastNavmeshEdgeHandle* arLink,
                    float afStraightDist); // CombatPathingSearchPolicyStandard::CalculateCost // src: PDB 1.10.155

AStarNode* FUN_140869890(CombatNavmeshSearch* pSearch, uint32_t uiKey, const CombatNavmeshSearchNode* arNode,
                         float afCost, float afHeuristic); // AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode // src: PDB 1.10.155

AStarNode* FUN_141179130(CombatNavmeshSearch* pSearch, const CombatNavmeshSearchNode* arNode,
                         const BSFastNavmeshEdgeHandle* arLink, AStarNode* apParentNode, float afCostMult)
{
	CombatNavmeshSearchNode* pPrevNode = &apParentNode->NodeData;
	CombatPathingSearchPolicyTunnel* pPolicy = &pSearch->Policy;
	float dx = pPrevNode->Location.x - arNode->Location.x;
	float dy = pPrevNode->Location.y - arNode->Location.y;
	float dz = pPrevNode->Location.z - arNode->Location.z;

	float fStepCost;
	if (arLink->usTriangle == 0xFFFF)
		fStepCost = pPolicy->fTunnelCost;
	else
		fStepCost = FUN_1411ec8d0(pPolicy, pPrevNode, arNode, arLink,
		                          sqrtf(dx * dx + dy * dy + dz * dz));

	if (fStepCost > DAT_143724110)
		fStepCost = DAT_143724110;
	else if (fStepCost < 0.0f)
		fStepCost = 0.0f;

	float fCost = apParentNode->fCost;
	uint32_t uiNavmeshID = arNode->pNavMesh->QNavmeshID();
	uint32_t uiKey = (uint32_t)arNode->usTriangle | (uiNavmeshID << 16);

	AStarNode* result = FUN_140869890(pSearch, uiKey, arNode, fStepCost * afCostMult + fCost,
	                                  0.0f);
	if (result != nullptr) {
		result->pParentAStarNode = apParentNode;
		result->ParentLink.pNavMesh = arLink->pNavMesh;
		result->ParentLink.usTriangle = arLink->usTriangle;
		result->ParentLink.iEdgeIndex = arLink->iEdgeIndex;
	}
	return result;
}
}   // namespace f4m_141179130

// @f4 0x141179270
namespace f4m_141179270 {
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


class CombatPathingGoalPolicyFindValidLocation {
public:
    uint8_t unk00[0x18];
};

// src: PC_PDB_2019 0x141179270
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard >::AddNode(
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
    float fParentCost = apParent->fCost;
    uint32_t uiKey = (arNode.pNavmesh->GetNavmeshID() << 16) | arNode.usTriangle;
    float fHeur = 0.0f;
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pNew =
        AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(
            uiKey, arNode, fCost * afCostMultiplier + fParentCost, fHeur);
    if (pNew) {
        pNew->pParent = apParent;
        pNew->kEdge = arEdge;
    }
    return pNew;
}
}   // namespace f4m_141179270

// @f4 0x1411793a0
namespace f4m_1411793a0 {
// CombatNavmeshSearchT<CombatPathingGoalPolicyReturnToCombatArea,
// CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddNode:
// appends one navmesh node to the A* search and links it to its parent. // src: PDB 1.10.155

struct BSNavmesh {
	virtual ~BSNavmesh();
	virtual uint32_t QNavmeshID(); // slot 1 // src: PDB 1.10.155
};

struct BSFastNavmeshEdgeHandle { // src: PDB 1.10.155
	BSNavmesh* pNavMesh;   // 0x00
	uint16_t usTriangle;   // 0x08
	char pad0A[6];         // unknown
	int32_t iEdgeIndex;    // 0x10
};

struct CombatNavmeshSearchNode { // src: PDB 1.10.155
	BSNavmesh* pNavMesh;   // 0x00
	uint16_t usTriangle;   // 0x08
	char pad0A[6];         // unknown
	NiPoint3 Location;     // 0x10
	char pad01C[0x0C];     // unknown
};

struct AStarNode { // AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> // src: PDB 1.10.155
	float fCost;                        // 0x00
	uint32_t uiPad04;
	CombatNavmeshSearchNode NodeData;   // 0x08
	BSFastNavmeshEdgeHandle ParentLink; // 0x30
	char pad044[0x08];
	AStarNode* pParentAStarNode;        // 0x50
};

struct CombatPathingSearchPolicyTunnel { // CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> // src: PDB 1.10.155
	char pad0210[0x18];
	float fTunnelCost; // +0x18 in the policy subobject
};

struct CombatNavmeshSearch { // CombatNavmeshSearchT<CombatPathingGoalPolicyReturnToCombatArea,
                             // CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>> // src: PDB 1.10.155
	char pad0000[0x1E8];
	NiPoint3 Goal;                           // 0x1E8
	char pad01F4[0x1C];
	CombatPathingSearchPolicyTunnel Policy;  // 0x210
};

extern float DAT_143724110; // fCombatPathingAddNodeMaxCost // src: PDB 1.10.155

float FUN_1411ec8d0(CombatPathingSearchPolicyTunnel* pPolicy, const CombatNavmeshSearchNode* apPrevNode,
                    const CombatNavmeshSearchNode* arNode, const BSFastNavmeshEdgeHandle* arLink,
                    float afStraightDist); // CombatPathingSearchPolicyStandard::CalculateCost // src: PDB 1.10.155

AStarNode* FUN_140869890(CombatNavmeshSearch* pSearch, uint32_t uiKey, const CombatNavmeshSearchNode* arNode,
                         float afCost, float afHeuristic); // AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode // src: PDB 1.10.155

AStarNode* FUN_1411793a0(CombatNavmeshSearch* pSearch, const CombatNavmeshSearchNode* arNode,
                         const BSFastNavmeshEdgeHandle* arLink, AStarNode* apParentNode, float afCostMult)
{
	CombatNavmeshSearchNode* pPrevNode = &apParentNode->NodeData;
	CombatPathingSearchPolicyTunnel* pPolicy = &pSearch->Policy;
	float dx = pPrevNode->Location.x - arNode->Location.x;
	float dy = pPrevNode->Location.y - arNode->Location.y;
	float dz = pPrevNode->Location.z - arNode->Location.z;

	float fStepCost;
	if (arLink->usTriangle == 0xFFFF)
		fStepCost = pPolicy->fTunnelCost;
	else
		fStepCost = FUN_1411ec8d0(pPolicy, pPrevNode, arNode, arLink,
		                          sqrtf(dx * dx + dy * dy + dz * dz));

	if (fStepCost > DAT_143724110)
		fStepCost = DAT_143724110;
	else if (fStepCost < 0.0f)
		fStepCost = 0.0f;

	float fCost = apParentNode->fCost;
	uint32_t uiNavmeshID = arNode->pNavMesh->QNavmeshID();
	uint32_t uiKey = (uint32_t)arNode->usTriangle | (uiNavmeshID << 16);

	float dGoalX = arNode->Location.x - pSearch->Goal.x;
	float dGoalY = arNode->Location.y - pSearch->Goal.y;
	float dGoalZ = arNode->Location.z - pSearch->Goal.z;

	AStarNode* result = FUN_140869890(pSearch, uiKey, arNode, fStepCost * afCostMult + fCost,
	                                  sqrtf(dGoalX * dGoalX + dGoalY * dGoalY + dGoalZ * dGoalZ));
	if (result != nullptr) {
		result->pParentAStarNode = apParentNode;
		result->ParentLink.pNavMesh = arLink->pNavMesh;
		result->ParentLink.usTriangle = arLink->usTriangle;
		result->ParentLink.iEdgeIndex = arLink->iEdgeIndex;
	}
	return result;
}
}   // namespace f4m_1411793a0

// @f4 0x141179500
namespace f4m_141179500 {
// CombatNavmeshSearchT<goal policy, CombatPathingSearchPolicyStandard>, virtual slot 5:
// scores a neighbour location from the current node and queues it with its parent.

extern float DAT_143724110;

struct NavMesh_FUN_141179500
{
    virtual void Unk00();
    virtual int GetID();
};

struct Location_FUN_141179500
{
    NavMesh_FUN_141179500* navmesh;
    unsigned short triangle;
    char pad0a[6];
    float x, y, z;
};

struct Parent_FUN_141179500
{
    void* navmesh;
    unsigned short triangle;
    char pad0a[6];
    unsigned int edge;
};

struct Node_FUN_141179500
{
    float cost;
    Location_FUN_141179500 location;
};

struct OpenNode_FUN_141179500
{
    char pad00[0x30];
    void* parentNavmesh;
    unsigned short parentTriangle;
    char pad3a[6];
    unsigned int parentEdge;
    char pad44[0xc];
    Node_FUN_141179500* parent;
};

struct Search_FUN_141179500;


struct Policy_FUN_141179500
{
    char pad00[0x18];
    float defaultCost;
};

float FUN_1411ec8d0(Policy_FUN_141179500* policy, Location_FUN_141179500* from, Location_FUN_141179500* to, Parent_FUN_141179500* edge, float distance);
OpenNode_FUN_141179500* FUN_140869890(Search_FUN_141179500* search, unsigned int key, Location_FUN_141179500* location, float cost, float distance);

struct Search_FUN_141179500
{
    char pad000[0x1e8];
    float goalX, goalY, goalZ;
    char pad1f4[0x1c];
    Policy_FUN_141179500 policy;
};

void FUN_141179500(Search_FUN_141179500* self, Location_FUN_141179500* location, Parent_FUN_141179500* edge, Node_FUN_141179500* node, float scale)
{
    Location_FUN_141179500* target = &node->location;
    float dx = target->x - location->x;
    float dy = target->y - location->y;
    float dz = target->z - location->z;
    Policy_FUN_141179500* policy = &self->policy;
    float cost = FUN_1411ec8d0(policy, target, location, edge, sqrtf(dx * dx + dy * dy + dz * dz));
    if (cost > DAT_143724110)
        cost = DAT_143724110;
    else if (!(cost >= 0.0f))
        cost = 0.0f;
    float base = node->cost;
    unsigned int id = location->navmesh->GetID();
    unsigned int key = location->triangle | (id << 16);
    float gx = location->x - self->goalX;
    float gy = location->y - self->goalY;
    float gz = location->z - self->goalZ;
    OpenNode_FUN_141179500* open = FUN_140869890(self, key, location, base + cost * scale, sqrtf(gx * gx + gy * gy + gz * gz));
    if (open)
    {
        open->parent = node;
        open->parentNavmesh = edge->navmesh;
        open->parentTriangle = edge->triangle;
        open->parentEdge = edge->edge;
    }
}
}   // namespace f4m_141179500

// @f4 0x141179850
namespace f4m_141179850 {
struct _141179850_Vec3 { float x, y, z; };
struct _141179850_Vt { void* f0; uint32_t (*GetType)(void*); };
struct _141179850_Obj { _141179850_Vt* vtbl; };
struct _141179850_Src { _141179850_Obj* q00; uint16_t w08; uint8_t pad0a[6]; _141179850_Vec3 pos; };
struct _141179850_State {
    _141179850_Obj* q00; uint16_t w08, pad0a; uint32_t pad0c;
    _141179850_Vec3 pos; uint32_t pad1c; float f20; uint16_t w24; uint8_t b26; uint8_t b27;
};
struct _141179850_Sub {
    uint8_t pad00[0xc0];
    float fC0;
    uint8_t padc4[0x94];
    void* p158;
};
struct CombatNavmeshSearchT_141179850 {
    uint8_t pad00[0x120];
    void* p120;
    uint8_t pad128[0x48];
    _141179850_Sub* p170;
    uint8_t pad178[0x70];
    _141179850_Vec3 target;
    void InitStartNode_141179850(_141179850_Src* src, float arg3);
};

extern "C" {
bool FUN_14086c350(void* obj, void* pos, float limit);
void* FUN_140869890(CombatNavmeshSearchT_141179850* self, uint32_t packed, _141179850_State* st, float farg, float dist);
}

// Initializes a navmesh search start node and records it when the slot is empty.
// src: RTTI
void CombatNavmeshSearchT_141179850::InitStartNode_141179850(_141179850_Src* src, float arg3)
{
    _141179850_Sub* sub = this->p170;
    uint32_t hit = (sub->p158 && FUN_14086c350(sub->p158, &src->pos, sub->fC0)) ? 1 : 0;
    uint8_t fl = ((uint8_t)hit) ? 4 : 0;
    _141179850_Obj* obj = src->q00;
    uint16_t w = src->w08;
    _141179850_State st;
    float x = src->pos.x; float y = src->pos.y; float z = src->pos.z;
    st.w24 = 0; st.b26 = 0;
    st.pos.x = x; st.pos.y = y; st.pos.z = z;
    st.q00 = obj; st.w08 = w;
    st.f20 = 0.0f;
    st.b27 = fl;
    uint32_t hi = obj->vtbl->GetType(obj);
    uint32_t p = hi << 16;
    float dy = y - this->target.y;
    float dx = x - this->target.x;
    float dz = z - this->target.z;
    float dist = sqrtf(dx * dx + dy * dy + dz * dz);
    uint32_t packed = w | p;
    void* res = FUN_140869890(this, packed, &st, arg3, dist);
    if (!this->p120) this->p120 = res;
}
}   // namespace f4m_141179850

// @f4 0x1411799a0
namespace f4m_1411799a0 {
struct _1411799a0_Vec3 { float x, y, z; };
struct _1411799a0_Vt { void* f0; uint32_t (*GetType)(void*); };
struct _1411799a0_Obj { _1411799a0_Vt* vtbl; };
struct _1411799a0_Src { _1411799a0_Obj* q00; uint16_t w08; uint8_t pad0a[6]; _1411799a0_Vec3 pos; };
struct _1411799a0_State {
    _1411799a0_Obj* q00; uint16_t w08, pad0a; uint32_t pad0c;
    _1411799a0_Vec3 pos; uint32_t pad1c; float f20; uint16_t w24; uint8_t b26; uint8_t b27;
};
struct _1411799a0_Sub {
    uint8_t pad00[0xc0];
    float fC0;
    uint8_t padc4[0x94];
    void* p158;
};
struct CombatNavmeshSearchT_1411799a0 {
    uint8_t pad00[0x120];
    void* p120;
    uint8_t pad128[0x48];
    _1411799a0_Sub* p170;
    uint8_t pad178[0x70];
    _1411799a0_Vec3 target;
    void InitStartNode_1411799a0(_1411799a0_Src* src, float arg3);
};

extern "C" {
bool FUN_14086c350(void* obj, void* pos, float limit);
void* FUN_140869890(CombatNavmeshSearchT_1411799a0* self, uint32_t packed, _1411799a0_State* st, float farg, float dist);
}

// Initializes a navmesh search start node and records it when the slot is empty.
// src: RTTI
void CombatNavmeshSearchT_1411799a0::InitStartNode_1411799a0(_1411799a0_Src* src, float arg3)
{
    _1411799a0_Sub* sub = this->p170;
    uint32_t hit = (sub->p158 && FUN_14086c350(sub->p158, &src->pos, sub->fC0)) ? 1 : 0;
    uint8_t fl = ((uint8_t)hit) ? 4 : 0;
    _1411799a0_Obj* obj = src->q00;
    uint16_t w = src->w08;
    _1411799a0_State st;
    float x = src->pos.x; float y = src->pos.y; float z = src->pos.z;
    st.w24 = 0; st.b26 = 0;
    st.pos.x = x; st.pos.y = y; st.pos.z = z;
    st.q00 = obj; st.w08 = w;
    st.f20 = 0.0f;
    st.b27 = fl;
    uint32_t hi = obj->vtbl->GetType(obj);
    uint32_t p = hi << 16;
    float dy = y - this->target.y;
    float dx = x - this->target.x;
    float dz = z - this->target.z;
    float dist = sqrtf(dx * dx + dy * dy + dz * dz);
    uint32_t packed = w | p;
    void* res = FUN_140869890(this, packed, &st, arg3, dist);
    if (!this->p120) this->p120 = res;
}
}   // namespace f4m_1411799a0
