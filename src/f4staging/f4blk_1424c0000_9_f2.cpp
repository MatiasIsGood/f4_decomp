// src/f4staging/f4blk_1424c0000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cmath>
#include "NiPoint3.h"
#include <float.h>
#include <math.h>

// @f4 0x1424c9160
namespace f4m_1424c9160 {
extern "C" const float DAT_1438a3da0;

bool FUN_1424c9160(float value, float first, float second, bool flag)
{
    const float period = DAT_1438a3da0;
    if (period >= 0.0f) {
        if (value > period) {
            value = fmodf(value, period);
        } else if (value < 0.0f) {
            value = fmodf(value, period) + period;
        }
    }

    if (flag) {
        if (first > second)
            return value >= first || value <= second;
        return value >= first && value <= second;
    }
    if (first < second)
        return value <= first || value >= second;
    return value >= second && value <= first;
}
}   // namespace f4m_1424c9160

// @f4 0x1424c93a0
namespace f4m_1424c93a0 {
// src: PC_PDB_2019 BSNavmeshMath (static methods from the map)
class BSNavmeshMath
{
public:
    static unsigned int RaySphereIntersection(NiPoint3 const& arRayStart, NiPoint3 const& arRayDelta, NiPoint3 const& arSphereCenter, float afSphereRadius, float& arfRetTOI, float& arfRetTOE);
};

// Solves |start + t * delta - center|^2 = radius^2 in the XY plane; returns the number of hits (0 or 2).
// src: PC_PDB_2019 0x1424c93a0
unsigned int BSNavmeshMath::RaySphereIntersection(NiPoint3 const& arRayStart, NiPoint3 const& arRayDelta, NiPoint3 const& arSphereCenter, float afSphereRadius, float& arfRetTOI, float& arfRetTOE)
{
    arfRetTOI = FLT_MAX;
    arfRetTOE = FLT_MAX;

    float fRadiusSq = afSphereRadius * afSphereRadius;   // src: reasoned
    float fDeltaX = arRayDelta.x;   // src: reasoned
    float fDeltaY = arRayDelta.y;   // src: reasoned
    float fDiffX = arRayStart.x - arSphereCenter.x;   // src: reasoned (start relative to the center)
    float fDiffY = arRayStart.y - arSphereCenter.y;   // src: reasoned
    float fA = fDeltaY * fDeltaY + fDeltaX * fDeltaX;   // src: reasoned (quadratic a). Q14: y term first, the game's operand order
    float fDot = fDiffY * fDeltaY + fDiffX * fDeltaX;   // src: reasoned. Q14: y term first
    float fC = fDiffY * fDiffY + fDiffX * fDiffX - fRadiusSq;   // src: reasoned (quadratic c). Q14: y term first
    float fB = 2.0f * fDot;   // src: reasoned (quadratic b)
    float fDisc = fB * fB - 4.0f * fA * fC;   // src: reasoned (discriminant)

    if (fDisc > 0.0f)
    {
        float fInv = 1.0f / (2.0f * fA);   // src: reasoned. Q14: the reciprocal is written before the root, which keeps 2.0f in one register as the game does
        float fRoot = sqrtf(fDisc);   // src: reasoned
        arfRetTOI = (-fB - fRoot) * fInv;
        arfRetTOE = (fRoot - fB) * fInv;
        return 2;
    }

    return 0;
}
}   // namespace f4m_1424c93a0

// @f4 0x1424c9620
namespace f4m_1424c9620 {
// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3 operator-(const NiPoint3& arPt) const
    {
        NiPoint3 result;
        result.x = x - arPt.x;
        result.y = y - arPt.y;
        result.z = z - arPt.z;
        return result;
    }
};

// src: PC_PDB_2019 (BSNavmeshMath)
class BSNavmeshMath
{
public:
    static bool SnapPointToPlane(const NiPoint3& arPoint, const NiPoint3& arPointOnPlane, const NiPoint3& arPlaneNormal,
                                 float& arfOutPlaneZ);
};

// src: PC_PDB_2019 0x1424c9620
// Finds the height of the plane (through arPointOnPlane with normal arPlaneNormal) under arPoint's x/y. Fails for
// near-vertical planes.
bool BSNavmeshMath::SnapPointToPlane(const NiPoint3& arPoint, const NiPoint3& arPointOnPlane, const NiPoint3& arPlaneNormal,
                                     float& arfOutPlaneZ)
{
    bool bResult = fabsf(arPlaneNormal.z) > 0.001f;
    if (bResult)
        {
        NiPoint3 kDiff = arPoint - arPointOnPlane;
        arfOutPlaneZ = arPointOnPlane.z - (kDiff.x * arPlaneNormal.x + kDiff.y * arPlaneNormal.y) / arPlaneNormal.z;
    }
    return bResult;
}
}   // namespace f4m_1424c9620
