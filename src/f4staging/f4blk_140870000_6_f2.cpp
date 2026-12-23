// src/f4staging/f4blk_140870000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x140876b80
namespace f4m_140876b80 {
extern SettingT<GameSettingCollection> fCombatChargingWithdrawMinDistance;

class CombatNavmeshSearch;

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
    int8_t Flags;
};

class CombatPathingGoalPolicy
{
public:
    CombatNavmeshSearch* pSearch;
};

class CombatPathingGoalPolicyWithdraw : public CombatPathingGoalPolicy
{
public:
    NiPoint3 StartLocation;
    NiPoint3 GoalLocation;
    float fChargeDistance;

    bool IsGoal(const CombatNavmeshSearchNode& arNode);
};

// src: PC_PDB_2019 0x140876b80
bool CombatPathingGoalPolicyWithdraw::IsGoal(const CombatNavmeshSearchNode& arNode)
{
    // Q14: 3-axis loop over local copies keeps fChargeDistance * fChargeDistance after dx^2 + dy^2 instead of hoisting and spilling xmm6
    const float kPos[3] = { arNode.Position.x, arNode.Position.y, arNode.Position.z };
    const float kGoal[3] = { GoalLocation.x, GoalLocation.y, GoalLocation.z };
    float fGoalDistSq = 0.0f;
    for (int i = 0; i < 3; ++i)
    {
        float fDelta = kPos[i] - kGoal[i];
        fGoalDistSq += fDelta * fDelta;
    }

    bool bResult = fGoalDistSq > fChargeDistance * fChargeDistance;
    if (bResult)
    {
        float fDeltaX = kPos[0] - StartLocation.x;
        float fDeltaY = kPos[1] - StartLocation.y;
        float fDeltaZ = kPos[2] - StartLocation.z;
        float fMinDistance = fCombatChargingWithdrawMinDistance.Float();
        // Q14: dy^2 + dx^2 + dz^2 matches the register allocation (xmm3=y, xmm4=x) and addition order
        bResult = fDeltaY * fDeltaY + fDeltaX * fDeltaX + fDeltaZ * fDeltaZ > fMinDistance * fMinDistance;
    }
    return bResult;
}
}   // namespace f4m_140876b80
