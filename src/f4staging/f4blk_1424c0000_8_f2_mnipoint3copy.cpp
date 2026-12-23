// src/f4staging/f4blk_1424c0000_8_f2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x1424c80d0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_1424c80d0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1424c80d0 (function name, parameter names)
// src: PDB 1.10.155 (NiPoint2's class key, members, layout, size, its constructor from two floats and SqrLength with
// their parameter names; BSNavmeshMath's class key)

// src: PDB 1.10.155 (members, the constructor from two floats, SqrLength; the size, 8): a private stand-in until a
// shared NiPoint2 exists
class NiPoint2
{
public:
    NiPoint2(float fX, float fY) : x(fX), y(fY) {}
    float SqrLength() const { return x * x + y * y; }

    float x;
    float y;
};

// src: PDB 1.10.155 (class key, ComputeTangentPointsToCircleFromPoint)
class BSNavmeshMath
{
public:
    static bool ComputeTangentPointsToCircleFromPoint(const NiPoint3& aCircleCenter, float afCircleRadius, const NiPoint3& aPoint, NiPoint3& aRetPoint1, NiPoint3& aRetPoint2);
};

// src: PC_PDB_2019 0x1424c80d0
// The two points where the tangents from the point touch the circle in the XY plane: the centre moved by the radius
// along the point's direction turned by the tangent's angle either way; false when the point is inside the circle.
bool BSNavmeshMath::ComputeTangentPointsToCircleFromPoint(const NiPoint3& aCircleCenter, float afCircleRadius, const NiPoint3& aPoint, NiPoint3& aRetPoint1, NiPoint3& aRetPoint2)
{
    // Q14: the PDB lists no locals for this function; each local below is ours (rounds without them in the notes)
    NiPoint2 kDelta(aPoint.x - aCircleCenter.x, aPoint.y - aCircleCenter.y);
    if (kDelta.SqrLength() >= afCircleRadius * afCircleRadius)
    {
        float fInv = 1.0f / kDelta.SqrLength();   // Q14
        float fRoot = sqrtf(kDelta.SqrLength() - afCircleRadius * afCircleRadius);   // Q14
        aRetPoint1 = aCircleCenter;
        aRetPoint2 = aCircleCenter;
        aRetPoint1.x += (kDelta.x * afCircleRadius - kDelta.y * fRoot) * afCircleRadius * fInv;
        aRetPoint1.y += (kDelta.y * afCircleRadius + kDelta.x * fRoot) * afCircleRadius * fInv;
        aRetPoint2.x += (kDelta.y * fRoot + kDelta.x * afCircleRadius) * afCircleRadius * fInv;
        aRetPoint2.y += (kDelta.y * afCircleRadius - kDelta.x * fRoot) * afCircleRadius * fInv;
        return true;
    }
    return false;
}
}   // namespace f4m_1424c80d0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
