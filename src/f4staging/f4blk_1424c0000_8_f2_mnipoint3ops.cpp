// src/f4staging/f4blk_1424c0000_8_f2_mnipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x1424c8f40
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_1424c8f40 {
#define NIPOINT3OPS_SPECIAL_MEMBERS

struct Sphere
{
    NiPoint3 Center;
    float fRadius;
};

// src: PC_PDB_2019 0x142558790 (AngleSinCos fields)
struct AngleSinCos
{
    float fCos;
    float fSin;
};

struct AngleSinCosArc
{
    bool WithinRange(const AngleSinCos& angle) const;
};

class BSNavmeshMath
{
public:
    static bool CheckArcAgainstCircle(const Sphere& aCircle1, const AngleSinCosArc& aArc, const Sphere& aCircle2);
};

// src: PC_PDB_2019 0x1424c8f40
bool BSNavmeshMath::CheckArcAgainstCircle(const Sphere& aCircle1, const AngleSinCosArc& aArc, const Sphere& aCircle2)
{
    float radius1 = aCircle1.fRadius;
    if (radius1 == 0.0f)
        return true;

    float radius2 = aCircle2.fRadius;
    if (radius2 == 0.0f)
        return true;

    const NiPoint3 delta = aCircle2.Center - aCircle1.Center;
    float distanceXYSquared = delta.SqrXYLength();
    float distanceSquared = delta.Dot(delta);
    if (distanceXYSquared == 0.0f)
        return false;

    float sum = radius1 + radius2;
    float sumSquared = sum * sum;
    if (sumSquared < distanceXYSquared)
        return true;
    if (sumSquared < distanceSquared) // Q14: A separate guard keeps the shared return before the intersection math.
        return true;

    float difference = radius1 - radius2;
    float differenceSquared = difference * difference;
    if (differenceSquared > distanceXYSquared)
        return true;
    if (differenceSquared > distanceSquared) // Q14: A separate guard keeps the shared return before the intersection math.
        return true;

    float radiusSquared = radius1 * radius1;
    float inverseDistance = 1.0f / sqrtf(distanceXYSquared);
    float inverseRadius = 1.0f / radius1;
    float along = (radiusSquared - radius2 * radius2 + distanceXYSquared) * 0.5f * inverseDistance;
    float across = sqrtf(radiusSquared - along * along);

    const AngleSinCos angle1 = {
        (delta.x * along + delta.y * across) * inverseRadius * inverseDistance,
        (delta.y * along - delta.x * across) * inverseRadius * inverseDistance
    };
    const AngleSinCos angle2 = {
        (delta.x * along - delta.y * across) * inverseRadius * inverseDistance,
        (delta.y * along + delta.x * across) * inverseRadius * inverseDistance
    };

    if (aArc.WithinRange(angle1))
        return false;
    return !aArc.WithinRange(angle2);
}
}   // namespace f4m_1424c8f40
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
