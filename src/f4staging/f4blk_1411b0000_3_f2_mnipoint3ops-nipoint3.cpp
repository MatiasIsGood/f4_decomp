// src/f4staging/f4blk_1411b0000_3_f2_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSTSingletonSDM.h"

// @f4 0x1411b3980
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1411b3980 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class Actor;
class BSNavmesh;

// Q14: user-declared copy constructor on derived BSPointerHandle preserves x64 pass-by-pointer ABI for CheckPosition's by-value handle parameter
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() : Handle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

class ActorStance
{
public:
    uint8_t ucStance;
    uint8_t ucStanceModifier;
    uint8_t bMirrored;
};

template <class T>
class CombatFlagsT
{
public:
    T Flags;
};

class CombatRange
{
public:
    float fMinRange;
    float fMaxRange;
};

class CombatCoverSearchData
{
public:
    BSPointerHandle<Actor> hActor;          // +0x00
    CombatFlagsT<int> Flags;                // +0x04
    CombatRange OptimalRange;               // +0x08
    CombatRange MaximumRange;               // +0x10
    float fActorRadius;                     // +0x18
    float fActorHighAttackOffset;           // +0x1c
    float fActorLowAttackOffset;            // +0x20
    float fActorSpeed;                      // +0x24
    uint8_t ucActorMinCoverHeight;          // +0x28
    uint8_t ucActorVeryLowCoverHeight;      // +0x29
    uint8_t ucActorLowCoverHeight;          // +0x2a
    uint8_t ucActorLowNarrowCoverHeight;    // +0x2b
    uint8_t ucActorMidCoverHeight;          // +0x2c
    uint8_t ucActorHighCoverHeight;         // +0x2d
    uint8_t ucActorStandCoverHeight;        // +0x2e
    uint8_t ucActorCrouchCoverHeight;       // +0x2f
    NiPoint3 ActorLocation;                 // +0x30
    NiPoint3 ThreatLocation;                // +0x3c
    NiPoint3 ThreatAimLocation;             // +0x48

    // Q14: by-value handle getter schedules pCoverSearch into rax and DAT_145a5cd58 into rcx ahead of the handle stack copy
    BSPointerHandle<Actor> QActor() const { return hActor; }
    float QActorRadius() const { return fActorRadius; }
    bool CheckAim(const ActorStance& arStance, float afHeading, const NiPoint3& arAttackLocation) const;
};

class CombatCoverSearch : public NiRefObject
{
public:
    CombatCoverSearchData SearchData;       // +0x10
};

class CombatPositionMap;
extern CombatPositionMap* DAT_145a5cd58;

class CombatPositionMap : public BSTSingletonSDM<CombatPositionMap, BSTSingletonSDMOpStaticBuffer>
{
public:
    bool CheckPosition(BSPointerHandle<Actor> ahActor, float afActorRadius, const NiPoint3& arLocation) const;
    static CombatPositionMap*& QInstancePtr() { return DAT_145a5cd58; }
    static CombatPositionMap* QInstance() { return QInstancePtr(); }
};

class BSFastNavmeshTriHandle
{
public:
    BSNavmesh* pNavMesh;                    // +0x00
    uint16_t usTriangle;                    // +0x08

    bool operator==(const BSFastNavmeshTriHandle& arOther) const
    {
        return pNavMesh == arOther.pNavMesh && usTriangle == arOther.usTriangle;
    }
};

class BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
public:
    NiPoint3 Location;                      // +0x10
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    float fDistance;                        // +0x20
    uint16_t usUserData;                    // +0x24
    uint8_t ucGoalIndex;                    // +0x26
    CombatFlagsT<char> Flags;               // +0x27
};

class CombatNavmeshAStarNode
{
public:
    float fCost;                            // +0x00
    float fHeuristic;                       // +0x04
    CombatNavmeshSearchNode NodeData;       // +0x08
};

class CombatNavmeshSearch
{
public:
    virtual ~CombatNavmeshSearch();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual CombatNavmeshAStarNode* AddGoalNode(CombatNavmeshAStarNode& arNode, const NiPoint3& arLocation, uint16_t ausUserData);

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    CombatNavmeshAStarNode* pLastSearchedNode;  // +0x118
};

class CombatPathingGoalPolicy
{
public:
    enum RESULT
    {
        NONE = 0,
        GOAL = 1,
        ALTERNATE_GOAL = 2,
        POTENTIAL_GOAL = 3,
        SPLIT = 4
    };

    CombatNavmeshSearch* pSearch;           // +0x00
};

class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy
{
public:
    BSFastNavmeshTriLocation GoalLocation;  // +0x08

    RESULT IsGoal(const CombatNavmeshSearchNode& arNode) const
    {
        return arNode == GoalLocation ? GOAL : NONE;
    }
};

class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy
{
public:
    NiPointer<CombatCoverSearch> spCoverSearch;  // +0x08

    RESULT IsGoal(const CombatNavmeshSearchNode& arNode) const;
};

class CombatPathingGoalPolicyInvestigateLocation : public CombatPathingGoalPolicyFindCover
{
public:
    CombatPathingGoalPolicyLocation GoalLocation;  // +0x10
    float fLOSDistance;                            // +0x38

    RESULT IsGoal(const CombatNavmeshSearchNode& arNode) const;
};

// src: PC_PDB_2019 0x1411b3980
CombatPathingGoalPolicy::RESULT CombatPathingGoalPolicyInvestigateLocation::IsGoal(const CombatNavmeshSearchNode& arNode) const
{
    RESULT eResult = NONE;
    RESULT eLocation = GoalLocation.IsGoal(arNode);
    if (eLocation == GOAL && arNode.ucGoalIndex == 0)
    {
        pSearch->pLastSearchedNode->NodeData.usUserData = 0xffff;
        eResult = POTENTIAL_GOAL;
    }
    else if (eLocation != NONE)
    {
        eResult = eLocation;
    }
    else
    {
        if (arNode.usUserData != 0xffff)
        {
            eResult = CombatPathingGoalPolicyFindCover::IsGoal(arNode);
        }
        if (arNode.usUserData == 0xffff &&
            CombatPositionMap::QInstance()->CheckPosition(spCoverSearch->SearchData.QActor(), spCoverSearch->SearchData.QActorRadius(), arNode.Location))
        {
            NiPoint3 threatVector = spCoverSearch->SearchData.ThreatAimLocation - arNode.Location;
            float fHeading = 0.0f;
            if (threatVector.x != 0.0f || threatVector.y != 0.0f)
            {
                fHeading = threatVector.GetZAngleFromVector();
            }
            ActorStance stance = { 0, 0, 0 };
            if (spCoverSearch->SearchData.CheckAim(stance, fHeading, arNode.Location))
            {
                eResult = GOAL;
            }
        }
        else if (arNode.ucGoalIndex == 0)
        {
            NiPoint3 kDelta = arNode.Location - spCoverSearch->SearchData.ThreatLocation;
            float fDistSq = kDelta.x * kDelta.x + kDelta.y * kDelta.y + kDelta.z * kDelta.z;
            // Q14: reuse kDelta.z for fLOSDistance so the squared distance finishes in xmm0..xmm2 before loading fLOSDistance
            kDelta.z = fLOSDistance;
            if (fDistSq < kDelta.z * kDelta.z)
            {
                pSearch->AddGoalNode(*pSearch->pLastSearchedNode, arNode.Location, 0xffff);
                if (eResult == NONE)
                {
                    eResult = SPLIT;
                }
            }
        }
    }
    return eResult;
}
}   // namespace f4m_1411b3980
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
