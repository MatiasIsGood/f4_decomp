// src/f4staging/f4blk_1424c0000_5_f1_mnipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1424c5390
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_1424c5390 {
#define NIPOINT3OPS_SPECIAL_MEMBERS

inline float Dot(const NiPoint3& a, const NiPoint3& b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline float SqrLength(const NiPoint3& v)
{
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

class BSNavmeshMath
{
public:
    static float ProjectPointOntoSegment(const NiPoint3& arPoint, const NiPoint3& arSegmentStart, const NiPoint3& arSegmentEnd);
};

// src: PC_PDB_2019 0x1424c5390
float BSNavmeshMath::ProjectPointOntoSegment(const NiPoint3& arPoint, const NiPoint3& arSegmentStart, const NiPoint3& arSegmentEnd)
{
    float fT = 0.0f;
    NiPoint3 kSeg = arSegmentEnd - arSegmentStart;
    NiPoint3 kDiff = arPoint - arSegmentStart;
    float fDot = Dot(kDiff, kSeg);
    if (fDot > fT)
    {
        float fLenSq = SqrLength(kSeg);
        if (fDot >= fLenSq)
            fT = 1.0f;
        else
            fT = fDot / fLenSq;
    }
    return fT;
}
}   // namespace f4m_1424c5390
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
