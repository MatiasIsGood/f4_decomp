// src/f4staging/f4blk_1408a0000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1408af220
namespace f4m_1408af220 {
// src: PC_PDB_2019 0x1408af220

struct NiPoint3 {
    float x;
    float y;
    float z;

    float GetZAngleFromVector() const;
};

struct BSFastNavmeshTriHandle {
    char reserved[16];
};

struct BSFastNavmeshTriLocation {
    BSFastNavmeshTriHandle handle;
    NiPoint3 position;
    float reserved;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex;
    char Flags;
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle {
    int iEdgeIndex;
    int reserved;
};

class CombatPathingSearchPolicyStandard {
public:
    char reserved[24];

    float CalculateCost(CombatNavmeshSearchNode const& arStartLocation,
                        CombatNavmeshSearchNode const& arEndLocation,
                        BSFastNavmeshEdgeHandle const& arConnection,
                        float afDistance) const;
};

extern float GetAngleDelta(float afAngleA, float afAngleB);

extern "C" {
extern const float DAT_143721740;
extern const float DAT_143721758;
extern const float DAT_145a5cdc0;
extern const float DAT_142c48d68;
}

class CombatPathingSearchPolicyCovered : public CombatPathingSearchPolicyStandard {
public:
    NiPoint3 Start;
    float fDirection;

    float CalculateCost(CombatNavmeshSearchNode const& arStartLocation,
                        CombatNavmeshSearchNode const& arEndLocation,
                        BSFastNavmeshEdgeHandle const& arConnection,
                        float afDistance) const;
};

float CombatPathingSearchPolicyCovered::CalculateCost(
    CombatNavmeshSearchNode const& arStartLocation,
    CombatNavmeshSearchNode const& arEndLocation,
    BSFastNavmeshEdgeHandle const& arConnection,
    float afDistance) const
{
    float fBaseCost = CombatPathingSearchPolicyStandard::CalculateCost(
        arStartLocation, arEndLocation, arConnection, afDistance);

    float fDeltaX = arStartLocation.position.x - Start.x;
    float fDeltaY = arStartLocation.position.y - Start.y;
    float fDeltaZ = arStartLocation.position.z - Start.z;
    float fDistSq = fDeltaX * fDeltaX;
    fDistSq += fDeltaY * fDeltaY;
    fDistSq += fDeltaZ * fDeltaZ;
    if (fDistSq > DAT_143721740 * DAT_143721740) {
        NiPoint3 vec;
        vec.x = arEndLocation.position.x - arStartLocation.position.x;
        vec.z = arEndLocation.position.z - arStartLocation.position.z;
        vec.y = arEndLocation.position.y - arStartLocation.position.y;
        float fDelta = 0.0f;
        if (vec.x != 0.0f || vec.y != 0.0f)
            fDelta = GetAngleDelta(vec.GetZAngleFromVector(), fDirection);
        if (fabsf(fDelta) > DAT_145a5cdc0 * DAT_143721758)
            return DAT_142c48d68;
    }
    return fBaseCost;
}
}   // namespace f4m_1408af220
