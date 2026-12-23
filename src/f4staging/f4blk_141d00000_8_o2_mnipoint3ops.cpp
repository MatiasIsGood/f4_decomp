// src/f4staging/f4blk_141d00000_8_o2_mnipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x141d08850
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_141d08850 {
#define NIPOINT3OPS_SPECIAL_MEMBERS

// Support functor of a rounded cone: fHeight is the cone's height and fAngle its half opening angle.
class BSRoundedConeSupportFunctor
{
public:
    void operator()(NiPoint3& arVertex) const;

    float fHeight;  // 0x0
    float fAngle;   // 0x4
};

// src: PC_PDB_2019 0x141d08850
void BSRoundedConeSupportFunctor::operator()(NiPoint3& arVertex) const
{
    if (arVertex.z > 0.0f)
    {
        // the vertex is above the cone: it moves to the tip of the cap
        arVertex.z = fHeight * 0.5f;
        arVertex.x = 0.0f;
        arVertex.y = 0.0f;
    }
    else if (arVertex.Dot(-NiPoint3::UNIT_Z) > cosf(fAngle))
    {
        // inside the cone: stretch it along the sloping side
        const float fScaledX = fHeight * arVertex.x;
        const float fScaledY = fHeight * arVertex.y;
        arVertex.z = (arVertex.z + 0.5f) * fHeight;
        arVertex.x = fScaledX;
        arVertex.y = fScaledY;
    }
    else
    {
        // outside the cone: slide it onto the rounded rim
        const float fConeAngle = fAngle;
        arVertex.z = 0.0f;
        arVertex.Unitize();
        arVertex *= sinf(fConeAngle) * fHeight;
        arVertex.z = fHeight * 0.5f - cosf(fConeAngle) * fHeight;
    }
}
}   // namespace f4m_141d08850
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
