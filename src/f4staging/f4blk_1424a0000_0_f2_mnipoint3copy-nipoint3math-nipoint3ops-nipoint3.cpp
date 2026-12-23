// src/f4staging/f4blk_1424a0000_0_f2_mnipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1424a0860
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1424a0860 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1424a0860 (function name and parameter names)
// src: PDB 1.10.155 (class and member names of the stand-in types)

// src: PDB 1.10.155 (class, ClosestPointBetweenSegments and its parameters)
class BSNavmeshMath
{
public:
    static void ClosestPointBetweenSegments(const NiPoint3& arSegment1Start, const NiPoint3& arSegment1End, const NiPoint3& arSegment2Start, const NiPoint3& arSegment2End, float& arfOutPointOnSegment1Param, NiPoint3& arRetPointOnSegment1, float& arfOutPointOnSegment2Param, NiPoint3& arRetPointOnSegment2);
};

namespace
{
    // src: PC_PDB_2019 0x1424a0860
    bool FindClosestXYPointFunctor(const NiPoint3& arPoint, const NiPoint3& arLastPointOnSpline, const NiPoint3& arNextPointOnSpline, NiPoint3& arOutClosestPoint, float& arfOutDistanceToSegment, float& arfOutPercentOnSegment)
    {
        NiPoint3 kVerticalHalfExtent = NiPoint3::UNIT_Z * 180.0f;  // Q14: the vertical half-extent of the segment, kept for the bytes (the PDB lists no such local); written inline in both arguments it is 315 B as well but 90 bytes differ in the register allocation
        NiPoint3 pointOnCylinder = arPoint;
        float fignorePoint2Param;
        BSNavmeshMath::ClosestPointBetweenSegments(arLastPointOnSpline, arNextPointOnSpline, arPoint - kVerticalHalfExtent, arPoint + kVerticalHalfExtent, arfOutPercentOnSegment, arOutClosestPoint, fignorePoint2Param, pointOnCylinder);
        arfOutDistanceToSegment = (arOutClosestPoint - pointOnCylinder).Length();
        return true;
    }
}
}   // namespace f4m_1424a0860
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
