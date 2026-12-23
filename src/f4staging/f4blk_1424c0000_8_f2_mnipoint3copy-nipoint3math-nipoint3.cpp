// src/f4staging/f4blk_1424c0000_8_f2_mnipoint3copy-nipoint3math-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x1424c84e0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1424c84e0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1424c84e0 (ComputeTriangleNormalAndXYArea and its parameter names); PDB 1.10.155 (the class key)
class BSNavmeshMath
{
public:
    static void ComputeTriangleNormalAndXYArea(const NiPoint3& aVert1, const NiPoint3& aVert2, const NiPoint3& aVert3,
                                               NiPoint3* apRetNormal, float* apRetArea);
};

// src: PC_PDB_2019 0x1424c84e0
// The triangle's unit normal (zero for a degenerate triangle) and its area projected on the XY plane.
void BSNavmeshMath::ComputeTriangleNormalAndXYArea(const NiPoint3& aVert1, const NiPoint3& aVert2, const NiPoint3& aVert3,
                                                   NiPoint3* apRetNormal, float* apRetArea)
{
    NiPoint3 kEdge1(aVert2.x - aVert1.x, aVert2.y - aVert1.y, aVert2.z - aVert1.z); // Q14: first edge, kept for the bytes (the PDB lists no such local); 359 B with it, 370 B without
    NiPoint3 kEdge2(aVert3.x - aVert1.x, aVert3.y - aVert1.y, aVert3.z - aVert1.z); // Q14: second edge, kept for the bytes (the PDB lists no such local); 359 B with it, 396 B without
    NiPoint3 kNormal = kEdge1.UnitCross(kEdge2); // Q14: cross product, kept for the bytes (the PDB lists no such local); 359 B either way, but without it the scheduled loads and the cross product's register copies move
    *apRetNormal = kNormal;
    kEdge1.z = 0.0f;
    kEdge2.z = 0.0f;
    *apRetArea = kEdge1.Cross(kEdge2).Length() * 0.5f;
}
}   // namespace f4m_1424c84e0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
