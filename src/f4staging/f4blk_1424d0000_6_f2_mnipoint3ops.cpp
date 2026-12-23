// src/f4staging/f4blk_1424d0000_6_f2_mnipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <cfloat>

// @f4 0x1424d62b0
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_1424d62b0 {
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PC_PDB_2019 (layout)
class BSPathingSpline
{
public:
    NiPoint3 c3;
    NiPoint3 c2;
    NiPoint3 c1;
    NiPoint3 c0;
    NiPoint3 SplineDelta;
    float fOneOverDeltaSqrXYLength;

    void FindTangentOnSpline(float afParameter, NiPoint3& arReturnTangent) const;
};

// src: PC_PDB_2019 0x1424d62b0
void BSPathingSpline::FindTangentOnSpline(float afParameter, NiPoint3& arReturnTangent) const
{
    arReturnTangent = (c3 * (afParameter * 3.0f) + c2 * 2.0f) * afParameter + c1;
    if (fOneOverDeltaSqrXYLength != FLT_MAX) {
        NiPoint3 tangent = arReturnTangent;
        arReturnTangent.z = (tangent.y * SplineDelta.y + tangent.x * SplineDelta.x) * SplineDelta.z * fOneOverDeltaSqrXYLength;
    }
}
}   // namespace f4m_1424d62b0
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
