// src/f4staging/f4blk_140850000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1408535e0
namespace f4m_1408535e0 {
struct BSFastNavmeshEdgeHandle;
class CombatNavmeshSearchNode;
class CombatPathingSearchPolicyStandard;
class CombatPathingSearchPolicyWithdraw;
class NiPoint3;
float GetAngleDelta(float, float);
class CombatPathingSearchPolicyStandard {
public:
    float CalculateCost(CombatNavmeshSearchNode const &, CombatNavmeshSearchNode const &, BSFastNavmeshEdgeHandle const &, float) const;
};
class CombatPathingSearchPolicyWithdraw {
public:
    float CalculateCost(CombatNavmeshSearchNode const & arStartLocation, CombatNavmeshSearchNode const & arEndLocation, BSFastNavmeshEdgeHandle const & arConnection, float afDistance);
};
class NiPoint3 {
public:
    float GetZAngleFromVector() const;
};

extern float DAT_14371fe20;
extern float DAT_14371fe38;
extern float DAT_14374dcfc;

// src: PC_PDB_2019 0x1408535e0
float CombatPathingSearchPolicyWithdraw::CalculateCost(CombatNavmeshSearchNode const & arStartLocation, CombatNavmeshSearchNode const & arEndLocation, BSFastNavmeshEdgeHandle const & arConnection, float afDistance)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&arStartLocation;
    uint8_t * a2 = (uint8_t *)&arEndLocation;
    uint8_t * a3 = (uint8_t *)&arConnection;
    float v1;
    float v2;
    float v3;
    struct { float f0; float f1; float f2; } m_s38;

    v1 = ((CombatPathingSearchPolicyStandard *)((uint8_t *)self))->CalculateCost(*(CombatNavmeshSearchNode const *)(a1), *(CombatNavmeshSearchNode const *)(a2), *(BSFastNavmeshEdgeHandle const *)(a3), afDistance);
    v3 = DAT_14374dcfc * DAT_14371fe20;
    m_s38.f0 = *(float *)(a2 + 0x10) - *(float *)(a1 + 0x10);
    m_s38.f1 = *(float *)(a2 + 0x14) - *(float *)(a1 + 0x14);
    m_s38.f2 = *(float *)(a2 + 0x18) - *(float *)(a1 + 0x18);
    v2 = ((NiPoint3 *)((uint8_t *)&m_s38.f0))->GetZAngleFromVector();
    v2 = GetAngleDelta(v2, *(float *)(self + 0x18));
    v2 = fabs(v2) - v3;
    if (v2 > 0.0f) {
        v1 = v1 * ((v2 / (3.1415927f - v3)) * (DAT_14371fe38 - 1.0f) + 1.0f);
    }
    return v1;
}
}   // namespace f4m_1408535e0
