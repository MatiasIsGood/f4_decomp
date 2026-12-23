// src/f4staging/f4blk_1410a0000_f_f2_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x1410af070
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1410af070 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern float DAT_1437cd124;   // NI_HALF_PI
extern float DAT_1437cd118;   // TWOPI
extern const float DAT_142c49dd8;   // pi

// Wraps the angle into (-pi, pi].
static __forceinline void NormalizeAngle(float& arfAngle)
{
    const float fTwoPi = DAT_1437cd118;
    const float fPi = DAT_142c49dd8;
    if (arfAngle <= -3.1415927f)
        arfAngle = fTwoPi + arfAngle;
    else if (arfAngle > fPi)
        arfAngle -= fTwoPi;
}

// The angle wrapped into (-pi, pi].
static __forceinline float GetNormalizedAngle(float afAngle)
{
    NormalizeAngle(afAngle);
    return afAngle;
}

// The arcsine, clamped to its domain.
static __forceinline float NiASin(float afValue)
{
    if (afValue > -1.0f)
    {
        if (afValue < 1.0f)
            return asinf(afValue);
        return DAT_1437cd124;
    }
    return -DAT_1437cd124;
}

// src: PC_PDB_2019 (CombatUtilities)
class CombatUtilities
{
public:
    static NiPoint3 GetAngleToProjectedPoint(NiPoint3 aStartLocation, NiPoint3 aProjectedPoint);
};

// The pitch (x) and heading (z) from one point to another.
// src: PC_PDB_2019 0x1410af070
NiPoint3 CombatUtilities::GetAngleToProjectedPoint(NiPoint3 aStartLocation, NiPoint3 aProjectedPoint)
{
    NiPoint3 finalDirection = aProjectedPoint - aStartLocation;
    const float fZ = finalDirection.z;
    float fLength = sqrtf(finalDirection.x * finalDirection.x + finalDirection.y * finalDirection.y + finalDirection.z * finalDirection.z);
    if (fLength > 1e-06f)
    {
        const float fInverse = 1.0f / fLength;
        finalDirection.z *= fInverse;
        finalDirection.x *= fInverse;
        finalDirection.y *= fInverse;
    }
    else
    {
        finalDirection.x = 0.0f;
        finalDirection.y = 0.0f;
        finalDirection.z = 0.0f;
        fLength = 0.0f;
    }
    float fPitch = -NiASin(fZ / fLength);
    NormalizeAngle(fPitch);
    float fHeading = 0.0f;
    if (finalDirection.x != 0.0f || finalDirection.y != 0.0f)
        fHeading = finalDirection.GetUnclampedZAngleFromVector();
    return NiPoint3(fPitch, 0.0f, GetNormalizedAngle(fHeading));
}
}   // namespace f4m_1410af070
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
