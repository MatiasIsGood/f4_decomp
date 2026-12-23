// src/f4staging/f4blk_141ec0000_5_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141ec5ad0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141ec5ad0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkaSplineCompressedAnimation {
    static void evaluateSimple3(float uR, int p, const float* __restrict U, const hkVector4f* __restrict P,
                                hkVector4f& out);
};

// src: PC_PDB_2019 0x141ec5ad0
void hkaSplineCompressedAnimation::evaluateSimple3(float uR, int p, const float* __restrict U,
                                                   const hkVector4f* __restrict P, hkVector4f& out) {
    hkSimdFloat32 u;
    u.setFromFloat(uR);
    hkVector4f first, last;
    first.load<4, HK_IO_SIMD_ALIGNED>(U);
    last.load<2, HK_IO_SIMD_ALIGNED>(U + 4);

    hkSimdFloat32 left[3], right[3];
    left[0] = u - first.getComponent<2>();
    right[0] = first.getComponent<3>() - u;
    hkSimdFloat32 temp, saved;
    hkSimdFloat32 basis[3];
    temp.setReciprocal(right[0] + left[0]);
    basis[0].setMul(right[0], temp);
    basis[1].setMul(left[0], temp);

    left[1] = u - first.getComponent<1>();
    right[1] = last.getComponent<0>() - u;
    temp.setDiv(basis[0], left[1] + right[0]);
    basis[0].setMul(right[0], temp);
    saved.setMul(left[1], temp);
    temp.setDiv(basis[1], left[0] + right[1]);
    basis[1].setAddMul(saved, right[1], temp);
    basis[2].setMul(left[0], temp);

    // Expand the quadratic basis into the four cubic weights.
    hkSimdFloat32 n0, n1, n2, n3;
    left[2] = u - first.getComponent<0>();
    right[2] = last.getComponent<1>() - u;
    temp.setDiv(basis[0], left[2] + right[0]);
    n0.setMul(right[0], temp);
    saved.setMul(left[2], temp);
    temp.setDiv(basis[1], left[1] + right[1]);
    n1.setAddMul(saved, right[1], temp);
    saved.setMul(left[1], temp);
    temp.setDiv(basis[2], left[0] + right[2]);
    n2.setAddMul(saved, right[2], temp);
    n3.setMul(left[0], temp);

    out.setMul(P[0], n0);
    out.addMul(P[1], n1);
    out.addMul(P[2], n2);
    out.addMul(P[3], n3);
}
}   // namespace f4m_141ec5ad0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
