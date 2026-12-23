// src/f4staging/f4blk_1424c0000_7_f4_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x1424c7680
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1424c7680 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1424c7680 (function name, parameter names)
// src: PDB 1.10.155 (class key, Find2DIntersection and its parameters)
class BSNavmeshMath
{
public:
    static bool Find2DIntersection(const NiPoint3& arSegmentAStart, const NiPoint3& arSegmentAEnd, const NiPoint3& arSegmentBStart,
                                   const NiPoint3& arSegmentBEnd, NiPoint3* apOutIntersection);
};

// src: PDB 1.10.155 (Cross2D and its parameters)
// The z component of the cross product of two vectors in the XY plane.
float Cross2D(const NiPoint3& arV0, const NiPoint3& arV1)
{
    return arV0.x * arV1.y - arV0.y * arV1.x;
}

// src: PC_PDB_2019 0x1424c7680
// Where segment A crosses segment B in the XY plane: false when they are parallel or cross outside either segment; the
// crossing point is taken along segment A, so it keeps A's height there.
bool BSNavmeshMath::Find2DIntersection(const NiPoint3& arSegmentAStart, const NiPoint3& arSegmentAEnd, const NiPoint3& arSegmentBStart,
                                       const NiPoint3& arSegmentBEnd, NiPoint3* apOutIntersection)
{
    NiPoint3 kA = arSegmentAEnd - arSegmentAStart;
    NiPoint3 kB = arSegmentBEnd - arSegmentBStart;
    float fCross = Cross2D(kA, kB);
    if (fabsf(fCross) > 0.001f)
    {
        float fA = Cross2D(arSegmentBStart - arSegmentAStart, kB) / fCross;
        float fB = Cross2D(arSegmentBStart - arSegmentAStart, kA) / fCross;
        if (fA >= 0.0f && fA <= 1.0f && fB >= 0.0f && fB <= 1.0f)
        {
            if (apOutIntersection)
            {
                kA *= fA;
                kA += arSegmentAStart;
                *apOutIntersection = kA;
            }
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1424c7680
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
