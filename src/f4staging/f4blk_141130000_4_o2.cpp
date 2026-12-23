// src/f4staging/f4blk_141130000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x141134000
namespace f4m_141134000 {
struct FlankSearchInterface;

struct CombatPathingSearchPolicyFlank
{
    unsigned char pathRequestState[0x208];
    unsigned char flankInterface;
};

extern uint32_t DAT_145ad9370;
extern uint32_t DAT_145ad9374;
void FUN_141b10470(uint32_t* hash, const char* text, uint32_t seed, uint32_t flags);

FlankSearchInterface* FUN_141134000(CombatPathingSearchPolicyFlank* request, uint32_t requestedType)
{
    uint32_t flankType;
    if ((DAT_145ad9374 & 1) == 0)
    {
        DAT_145ad9374 |= 1;
        uint32_t hash = 0;
        FUN_141b10470(&hash, "CombatPathingSearchPolicyFlank", 0, 0);
        flankType = hash;
        DAT_145ad9370 = flankType;
    }
    else
    {
        flankType = DAT_145ad9370;
    }

    if (flankType == requestedType && request)
        return reinterpret_cast<FlankSearchInterface*>(&request->flankInterface);
    return 0;
}
}   // namespace f4m_141134000

// @f4 0x141134080
namespace f4m_141134080 {
extern "C" {
void FUN_141b10470(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d6ba98[];
extern uint32_t DAT_145ad9374;
extern uint32_t DAT_145ad9370;
}

void* FUN_141134080(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ad9374 & 1)) {
        DAT_145ad9374 |= 1;
        uint32_t tmp = 0;
        FUN_141b10470(&tmp, DAT_142d6ba98, 0, 0);
        val = tmp;
        DAT_145ad9370 = val;
    } else {
        val = DAT_145ad9370;
    }
    if (val == id && obj) {
        return obj + 520;
    }
    return nullptr;
}
}   // namespace f4m_141134080

// @f4 0x141134100
namespace f4m_141134100 {
extern "C" {
void FUN_141b10470(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d0ebb0[];
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;
}

void* FUN_141134100(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        uint32_t tmp = 0;
        FUN_141b10470(&tmp, DAT_142d0ebb0, 0, 0);
        val = tmp;
        DAT_145a5ce58 = val;
    } else {
        val = DAT_145a5ce58;
    }
    if (val == id && obj) {
        return obj + 504;
    }
    return nullptr;
}
}   // namespace f4m_141134100

// @f4 0x141134180
namespace f4m_141134180 {
extern "C" {
void FUN_141b10470(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d0ebb0[];
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;
}

void* FUN_141134180(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        uint32_t tmp = 0;
        FUN_141b10470(&tmp, DAT_142d0ebb0, 0, 0);
        val = tmp;
        DAT_145a5ce58 = val;
    } else {
        val = DAT_145a5ce58;
    }
    if (val == id && obj) {
        return obj + 504;
    }
    return nullptr;
}
}   // namespace f4m_141134180

// @f4 0x141134200
namespace f4m_141134200 {
extern int DAT_145ad94b0;
extern unsigned char DAT_145ad94a8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec370();

void* FUN_141134200()
{
    if ((DAT_145ad94b0 & 1) == 0)
    {
        DAT_145ad94b0 = DAT_145ad94b0 | 1;
        FUN_141b41d40(DAT_145ad94a8, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bec370);
    }
    return DAT_145ad94a8;
}
}   // namespace f4m_141134200

// @f4 0x141134260
namespace f4m_141134260 {
extern int DAT_145ad9458;
extern unsigned char DAT_145ad9450[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec380();

void* FUN_141134260()
{
    if ((DAT_145ad9458 & 1) == 0)
    {
        DAT_145ad9458 = DAT_145ad9458 | 1;
        FUN_141b41d40(DAT_145ad9450, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec380);
    }
    return DAT_145ad9450;
}
}   // namespace f4m_141134260

// @f4 0x1411342c0
namespace f4m_1411342c0 {
extern int DAT_145ad9438;
extern unsigned char DAT_145ad9430[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec390();

void* FUN_1411342c0()
{
    if ((DAT_145ad9438 & 1) == 0)
    {
        DAT_145ad9438 = DAT_145ad9438 | 1;
        FUN_141b41d40(DAT_145ad9430, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec390);
    }
    return DAT_145ad9430;
}
}   // namespace f4m_1411342c0

// @f4 0x141134320
namespace f4m_141134320 {
extern int DAT_145ad9448;
extern unsigned char DAT_145ad9440[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec3a0();

void* FUN_141134320()
{
    if ((DAT_145ad9448 & 1) == 0)
    {
        DAT_145ad9448 = DAT_145ad9448 | 1;
        FUN_141b41d40(DAT_145ad9440, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec3a0);
    }
    return DAT_145ad9440;
}
}   // namespace f4m_141134320

// @f4 0x141134380
namespace f4m_141134380 {
extern int DAT_145ad9468;
extern unsigned char DAT_145ad9460[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec3b0();

void* FUN_141134380()
{
    if ((DAT_145ad9468 & 1) == 0)
    {
        DAT_145ad9468 = DAT_145ad9468 | 1;
        FUN_141b41d40(DAT_145ad9460, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec3b0);
    }
    return DAT_145ad9460;
}
}   // namespace f4m_141134380

// @f4 0x1411343e0
namespace f4m_1411343e0 {
extern int DAT_145ad9428;
extern unsigned char DAT_145ad9420[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec3c0();

void* FUN_1411343e0()
{
    if ((DAT_145ad9428 & 1) == 0)
    {
        DAT_145ad9428 = DAT_145ad9428 | 1;
        FUN_141b41d40(DAT_145ad9420, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec3c0);
    }
    return DAT_145ad9420;
}
}   // namespace f4m_1411343e0

// @f4 0x141134440
namespace f4m_141134440 {
extern int DAT_145ad9478;
extern unsigned char DAT_145ad9470[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec3d0();

void* FUN_141134440()
{
    if ((DAT_145ad9478 & 1) == 0)
    {
        DAT_145ad9478 = DAT_145ad9478 | 1;
        FUN_141b41d40(DAT_145ad9470, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec3d0);
    }
    return DAT_145ad9470;
}
}   // namespace f4m_141134440

// @f4 0x1411344a0
namespace f4m_1411344a0 {
void FUN_14112fae0();

void FUN_1411344a0(void)
{
    FUN_14112fae0();
    return;
}
}   // namespace f4m_1411344a0

// @f4 0x1411344b0
namespace f4m_1411344b0 {
void FUN_14112fbf0();

void FUN_1411344b0(void)
{
    FUN_14112fbf0();
    return;
}
}   // namespace f4m_1411344b0

// @f4 0x1411344c0
namespace f4m_1411344c0 {
void FUN_14112fd00();

void FUN_1411344c0(void)
{
    FUN_14112fd00();
    return;
}
}   // namespace f4m_1411344c0

// @f4 0x141134530
namespace f4m_141134530 {
extern "C" bool FUN_141096280(void* self);

struct Cls_141134530 {
    void* vtable;
    uint8_t unk08[0x20];
    void* ptr28;
    void* ptr30;
};

struct Cls_141134530_aux {
    uint8_t unk00[0x68];
    uint32_t field68;
};

struct Cls_141134530_vt {
    uint8_t unk00[0x118];
    void* ptr118;
};

struct Cls_141134530_118 {
    uint8_t unk00[0x48];
    uint32_t field48;
};

struct Cls_141134530_58 {
    uint8_t unk00[0x58];
    uint32_t field58;
};

extern "C" uint32_t FUN_141134530(Cls_141134530* self)
{
    uint32_t result = 0;
    void* p = self->ptr28;
    if (p != nullptr) {
        if (static_cast<Cls_141134530_aux*>(p)->field68 == 3) {
            result = 1;
        }
    } else {
        result = FUN_141096280(self) ? 1U : 0U;
    }
    if (result == 1) {
        Cls_141134530_vt* vt = static_cast<Cls_141134530_vt*>(self->vtable);
        Cls_141134530_58* r = static_cast<Cls_141134530_58*>(self->ptr30);
        Cls_141134530_118* q = static_cast<Cls_141134530_118*>(vt->ptr118);
        uint32_t v = q->field48 & 0xF;
        r->field58 = v;
    }
    return result;
}
}   // namespace f4m_141134530

// @f4 0x141134590
namespace f4m_141134590 {
struct BSFastNavmeshTriHandle
{
    const void* pNavmesh;
    uint16_t usTriangleIndex;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Position;
    uint32_t iLocationState;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    float fDistance;
    uint16_t usUserData;
    uint8_t ucGoalIndex;
    uint8_t Flags;
};

class CombatPathingGoalPolicy
{
public:
    uint64_t unk00;
};

class CombatPathingGoalPolicyFlankDistant : public CombatPathingGoalPolicy
{
public:
    NiPoint3 StartLocation;
    NiPoint3 GoalLocation;
    float fFlankDistance;
    bool IsGoal(const CombatNavmeshSearchNode& arNode);
};

// src: PC_PDB_2019 0x141134590
bool CombatPathingGoalPolicyFlankDistant::IsGoal(const CombatNavmeshSearchNode& arNode)
{
    NiPoint3 delta;
    delta.x = arNode.Position.x - GoalLocation.x;
    delta.y = arNode.Position.y - GoalLocation.y;
    delta.z = arNode.Position.z - GoalLocation.z;
    float distanceSq = delta.x * delta.x;
    distanceSq += delta.y * delta.y;
    distanceSq += delta.z * delta.z;
    bool result = false;
    __assume(distanceSq == distanceSq);
    if (distanceSq > fFlankDistance * fFlankDistance)
    {
        NiPoint3 direction;
        direction.x = StartLocation.x - GoalLocation.x;
        direction.z = StartLocation.z - GoalLocation.z;
        direction.y = StartLocation.y - GoalLocation.y;
        delta.y *= direction.y;
        delta.x *= direction.x;
        delta.z *= direction.z;
        if (!(delta.y + delta.x + delta.z >= 0.0f))
            result = true;
    }
    return result;
}
}   // namespace f4m_141134590

// @f4 0x141134760
namespace f4m_141134760 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// Stand-in types: only the members this function touches.
struct BSFastNavmeshEdgeHandle;

class CombatNavmeshSearchNode
{
public:
    char pad0[0x40];
    unsigned int uiFlags;   // 40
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

class CombatPathingGoalPolicyFindTargetLocation
{
public:
    bool IsGoal(const CombatNavmeshSearchNode& arNode);

    CombatNavmeshSearch* pSearch;   // 00
    char pad8[0x20];
};

class CombatFlankTarget
{
public:
    char pad0[0x68];
    int iState;   // 68
};

class CombatFlankData
{
public:
    char pad0[0x58];
    unsigned int uiFlankSide;   // 58
};

class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation
{
public:
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode& arNode)
    {
        CombatPathingGoalPolicy::RESULT eResult = CombatPathingGoalPolicy::RESULT_NONE;
        if (pFlankTarget)
        {
            if (pFlankTarget->iState == 3)
                eResult = CombatPathingGoalPolicy::RESULT_GOAL;
        }
        else
        {
            eResult = CombatPathingGoalPolicyFindTargetLocation::IsGoal(arNode) ? CombatPathingGoalPolicy::RESULT_GOAL : CombatPathingGoalPolicy::RESULT_NONE;
        }
        if (eResult == CombatPathingGoalPolicy::RESULT_GOAL)
            pFlankData->uiFlankSide = pSearch->pCurrentNode->NodeData.uiFlags & 0xf;
        return eResult;
    }

    CombatFlankTarget* pFlankTarget;   // 28
    CombatFlankData* pFlankData;       // 30
};

class CombatPathingSearchPolicyFlank
{
};

template <class GOAL, class SEARCH>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GOAL, public SEARCH
{
protected:
    virtual bool IsGoalNode_141134760(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);
};

// src: PC_PDB_2019 (CombatNavmeshSearchT<GOAL,SEARCH>::IsGoalNode_141134760, virtual slot 2; twin of 0x1411b3ee0)
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::IsGoalNode_141134760(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode)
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
    return eResult == CombatPathingGoalPolicy::RESULT_GOAL;
}
}   // namespace f4m_141134760

// @f4 0x141134820
namespace f4m_141134820 {
// Stand-in types: only the members this function touches.
struct BSFastNavmeshEdgeHandle;

class CombatNavmeshSearchNode
{
public:
    char pad0[0x40];
    unsigned int uiFlags;   // 40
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

class CombatPathingGoalPolicyFindTargetLocation
{
public:
    bool IsGoal(const CombatNavmeshSearchNode& arNode);

    CombatNavmeshSearch* pSearch;   // 00
    char pad8[0x20];
};

class CombatFlankTarget
{
public:
    char pad0[0x68];
    int iState;   // 68
};

class CombatFlankData
{
public:
    char pad0[0x58];
    unsigned int uiFlankSide;   // 58
};

class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation
{
public:
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode& arNode)
    {
        CombatPathingGoalPolicy::RESULT eResult = CombatPathingGoalPolicy::RESULT_NONE;
        if (pFlankTarget)
        {
            if (pFlankTarget->iState == 3)
                eResult = CombatPathingGoalPolicy::RESULT_GOAL;
        }
        else
        {
            eResult = CombatPathingGoalPolicyFindTargetLocation::IsGoal(arNode) ? CombatPathingGoalPolicy::RESULT_GOAL : CombatPathingGoalPolicy::RESULT_NONE;
        }
        if (eResult == CombatPathingGoalPolicy::RESULT_GOAL)
            pFlankData->uiFlankSide = pSearch->pCurrentNode->NodeData.uiFlags & 0xf;
        return eResult;
    }

    CombatFlankTarget* pFlankTarget;   // 28
    CombatFlankData* pFlankData;       // 30
};

class CombatPathingSearchPolicyFlank
{
};

template <class GOAL, class SEARCH>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GOAL, public SEARCH
{
protected:
    virtual bool IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);
};

// src: PC_PDB_2019 (CombatNavmeshSearchT<GOAL,SEARCH>::IsGoalNode, virtual slot 2; twin of 0x1411b3ee0)
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode)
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
    return eResult == CombatPathingGoalPolicy::RESULT_GOAL;
}
}   // namespace f4m_141134820

// @f4 0x1411348e0
namespace f4m_1411348e0 {
extern "C" uint8_t FUN_141134590(void* self, void* param);
extern "C" void FUN_1411e6ac0(void* self, void* param);
extern "C" void FUN_14086baf0(void* self);

struct Object_141103fb0 {
    uint8_t unk000[0x1c0];
    void* field1c0;
    uint8_t unk1c8[0x8];
    uint8_t field1d0[0x8];
};

extern "C" bool FUN_1411348e0(Object_141103fb0* self, void* param)
{
    uint32_t result = FUN_141134590(self->field1d0, (uint8_t*)param + 8);
    if (result == 5) {
        FUN_1411e6ac0(self, param);
        FUN_14086baf0(self);
    } else if (result == 2) {
        self->field1c0 = param;
    }
    return result == 1;
}
}   // namespace f4m_1411348e0

// @f4 0x141134950
namespace f4m_141134950 {
extern "C" uint8_t FUN_141134590(void* self, void* param);
extern "C" void FUN_1411e6ac0(void* self, void* param);
extern "C" void FUN_14086baf0(void* self);

struct Object_141103fb0 {
    uint8_t unk000[0x1c0];
    void* field1c0;
    uint8_t unk1c8[0x8];
    uint8_t field1d0[0x8];
};

extern "C" bool FUN_141134950(Object_141103fb0* self, void* param)
{
    uint32_t result = FUN_141134590(self->field1d0, (uint8_t*)param + 8);
    if (result == 5) {
        FUN_1411e6ac0(self, param);
        FUN_14086baf0(self);
    } else if (result == 2) {
        self->field1c0 = param;
    }
    return result == 1;
}
}   // namespace f4m_141134950

// @f4 0x141134ad0
namespace f4m_141134ad0 {
void FUN_14086c050(void* object, int value);
void FUN_141118b20(void* pointer, void* source);

struct Element
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void FUN_141134ad0(void* context, Object* object, void* source)
{
    uint32_t nextOffset = object->unknown00c + 0x20;
    FUN_14086c050(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0;
        element->unknown008 = 0;
        element->unknown010 = 0;
        element->unknown018 = 0;
    }
    FUN_141118b20(object->base + object->unknown120, source);
}
}   // namespace f4m_141134ad0

// @f4 0x141134bb0
namespace f4m_141134bb0 {
void FUN_14086c050(void* object, int value);
void FUN_141118190(void* pointer, void* source);

struct Element
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void FUN_141134bb0(void* context, Object* object, void* source)
{
    uint32_t nextOffset = object->unknown00c + 0x20;
    FUN_14086c050(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0;
        element->unknown008 = 0;
        element->unknown010 = 0;
        element->unknown018 = 0;
    }
    FUN_141118190(object->base + object->unknown120, source);
}
}   // namespace f4m_141134bb0

// @f4 0x141134cf0
namespace f4m_141134cf0 {
struct Buffer_141134cf0
{
    char* base;             // 0x00
    uint32_t pad8;
    uint32_t used;          // 0x0c
    char pad[0x110];
    uint32_t childOffset;   // 0x120
};

extern const float DAT_142c48d68;
extern const float DAT_142c5fdb0;

void FUN_14086c050(Buffer_141134cf0* buffer, uint32_t size) throw();
void FUN_14116cf30(void* obj, float a, float b, uint32_t c) throw();
void FUN_14116d060(void* obj, void* arg) throw();

void FUN_141134cf0(void* self, Buffer_141134cf0* buffer, void* arg)
{
    uint32_t end = buffer->used + 0x10;
    FUN_14086c050(buffer, end);
    uint32_t start = buffer->used;
    buffer->used = end;
    void* obj = buffer->base + start;
    if (obj) {
        FUN_14116cf30(obj, DAT_142c5fdb0, DAT_142c48d68, 0);
    }
    FUN_14116d060(buffer->base + buffer->childOffset, arg);
}
}   // namespace f4m_141134cf0

// @f4 0x141134f40
namespace f4m_141134f40 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	T* m_object;
};

struct LoadSource;


struct SubRecord38
{
	void* m_data;  // 00
};

NiRefObject* FUN_14108b190(LoadSource* a_source);
void FUN_14111c7b0(SubRecord38* a_record, LoadSource* a_source);

class LoadedObject_141134f40;

void FUN_141134d60(LoadedObject_141134f40* a_object, LoadSource* a_source);

// Loads the first part through FUN_141134d60, then the object pointer at +0x30 and the record at +0x38 from the source.
class LoadedObject_141134f40
{
public:
	void FUN_141134f40(LoadSource* a_source);

	void*                  unk00;     // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	void*                  unk18;     // 18
	void*                  unk20;     // 20
	void*                  unk28;     // 28
	NiPointer<NiRefObject> m_object;  // 30
	SubRecord38            m_record;  // 38
};

void LoadedObject_141134f40::FUN_141134f40(LoadSource* a_source)
{
	FUN_141134d60(this, a_source);
	m_object = FUN_14108b190(a_source);
	FUN_14111c7b0(&m_record, a_source);
}
}   // namespace f4m_141134f40

// @f4 0x141134fa0
namespace f4m_141134fa0 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatFlankingSearchData)
class CombatFlankingSearchData : public CombatObject {
};

// src: PC_PDB_2019 (CombatTargetLocationSearch)
class CombatTargetLocationSearch : public CombatObject {
};

class CombatNavmeshSearch;
class CombatPathingRequest;
class BSNavmesh;

// A triangle of a navmesh.  src: PC_PDB_2019 BSFastNavmeshTriHandle
struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

// A point on a triangle of a navmesh.  src: PC_PDB_2019 BSFastNavmeshTriLocation
struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle {
    NiPoint3 Location;
};

// The head of every pathing goal policy.  src: PC_PDB_2019 CombatPathingGoalPolicy
class CombatPathingGoalPolicy {
public:
    CombatNavmeshSearch* pSearch;
};

// Goal policy: a goal location.  src: PC_PDB_2019 CombatPathingGoalPolicyLocation
class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy {
public:
    BSFastNavmeshTriLocation Goal;
};

// Goal policy: the standard goal.  src: PC_PDB_2019 CombatPathingGoalPolicyStandard
class CombatPathingGoalPolicyStandard : public CombatPathingGoalPolicyLocation {
};

// Goal policy: a goal found by a target location search.  src: PC_PDB_2019 CombatPathingGoalPolicyFindTargetLocation
class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicyStandard {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;
};

// src: PC_PDB_2019 CombatPathingGoalPolicyFlank
class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathingGoalPolicyFindTargetLocation::LoadGame(apLoadGameBuffer);
        spSearchData = static_cast<CombatFlankingSearchData*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    }

    NiPointer<CombatFlankingSearchData> spSearchData;
};

// The head of every pathing search policy.  src: PC_PDB_2019 CombatPathingSearchPolicy
class CombatPathingSearchPolicy {
public:
    CombatNavmeshSearch* pSearch;
};

// Search policy: the standard search.  src: PC_PDB_2019 CombatPathingSearchPolicyStandard
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    CombatPathingRequest* pRequest;
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

// src: PC_PDB_2019 CombatPathingSearchPolicyFlank
class CombatPathingSearchPolicyFlank : public CombatPathingSearchPolicyStandard {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

template <class Goal, class Search>
class CombatPathingRequestGeneric;

// A smart pointer to an intrusively counted object.  src: PC_PDB_2019 BSTSmartPointer
template <class T>
class Unknown141134fa0SmartPointer {
public:
    T* pObject;
};

// The path request wrapper of a pathing request type.  src: PC_PDB_2019 CombatPathRequest
template <class Request>
class CombatPathRequest {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    Unknown141134fa0SmartPointer<CombatPathingRequest> spRequest;
};

// A path request with a goal policy and a search policy.  src: PC_PDB_2019 CombatPathRequestGeneric
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> > {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    Goal GoalData;
    Search SearchData;
};

// Reads the request, its goal and its search state from a save game.  src: PC_PDB_2019 0x141134fa0
template <>
void CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> >::LoadGame(apLoadGameBuffer);
    GoalData.LoadGame(apLoadGameBuffer);
    SearchData.LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_141134fa0
