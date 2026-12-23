// src/f4staging/f4blk_1424c0000_5_o2_mnipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1424c57e0
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_1424c57e0 {
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSNavmeshMath: static helpers only)
class BSNavmeshMath
{
public:
    static void ProjectPointOntoLine(const NiPoint3& aPoint, const NiPoint3& aLineStart, const NiPoint3& aLineEnd, NiPoint3& arRetPoint, bool* apRetInSegment);
};

// Projects aPoint onto the line through aLineStart and aLineEnd. *apRetInSegment (if given) tells whether the
// projection falls strictly between the two points.
// src: PC_PDB_2019 0x1424c57e0
void BSNavmeshMath::ProjectPointOntoLine(const NiPoint3& aPoint, const NiPoint3& aLineStart, const NiPoint3& aLineEnd, NiPoint3& arRetPoint, bool* apRetInSegment)
{
    NiPoint3 kDirection = aLineEnd - aLineStart;
    NiPoint3 kToPoint = aPoint;
    kToPoint -= aLineStart;
    if (apRetInSegment)
        *apRetInSegment = true;

    float fDot = kDirection.x * kToPoint.x + kDirection.y * kToPoint.y + kDirection.z * kToPoint.z;
    if (!(fDot > 0.0f) && apRetInSegment)
        *apRetInSegment = false;

    float fLengthSq = kDirection.x * kDirection.x;
    fLengthSq += kDirection.y * kDirection.y;
    fLengthSq += kDirection.z * kDirection.z;
    if (!(fLengthSq > fDot) && apRetInSegment)
        *apRetInSegment = false;

    // Q14: the result is written member by member through a __restrict pointer, so the three sums are formed
    // before the first store, as in the game
    NiPoint3* __restrict pRetPoint = &arRetPoint;
    kDirection *= fDot / fLengthSq;
    pRetPoint->x = aLineStart.x + kDirection.x;
    pRetPoint->y = aLineStart.y + kDirection.y;
    pRetPoint->z = aLineStart.z + kDirection.z;
}
}   // namespace f4m_1424c57e0
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
