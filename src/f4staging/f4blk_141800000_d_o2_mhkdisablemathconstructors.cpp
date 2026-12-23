// src/f4staging/f4blk_141800000_d_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14180dfd0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14180dfd0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdTriangleUtil
{
// src: PC_PDB_2019 0x14180dfd0
void calcUnitPlaneEquation(hkVector4f const& vA, hkVector4f const& vB, hkVector4f const& vC, hkVector4f& planeOut)
{
    hkVector4f ba;
    ba.setSub(vB, vA);
    hkVector4f ca;
    ca.setSub(vC, vA);
    hkVector4f cross;
    cross.setCross(ba, ca);
    hkSimdFloat32 lenSq = cross.lengthSquared<3>();
    hkVector4f normal;
    normal.setMul(lenSq.sqrtInverse(), cross);
    hkSimdFloat32 negD = -normal.dot<3>(vA);
    planeOut.setXYZ_W(normal, negD);
}
}
}   // namespace f4m_14180dfd0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
