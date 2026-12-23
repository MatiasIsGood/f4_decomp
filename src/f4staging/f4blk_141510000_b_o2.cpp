// src/f4staging/f4blk_141510000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14151b9e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14151b9e0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x14151b9e0
unsigned int hkcdIntersectPointTriangle(
    const hkVector4f& vP,
    const hkVector4f& vA,
    const hkVector4f& vB,
    const hkVector4f& vC,
    const hkVector4f& vN,
    const hkSimdFloat32& tolerance,
    hkVector4f* __restrict baryOut)
{
    hkVector4f vPA; vPA.setSub(vA, vP);
    hkVector4f vPB; vPB.setSub(vB, vP);
    hkVector4f vPC; vPC.setSub(vC, vP);

    hkVector4f nPAB, nPBC, nPCA;
    hkVector4fUtil::cross_3vs1(vPC, vPA, vPB, vN, nPBC, nPCA, nPAB);

    hkVector4f vDots;
    hkVector4fUtil::dot3_3vs3(nPBC, vPB, nPCA, vPC, nPAB, vPA, vDots);

    if (baryOut)
    {
        hkSimdFloat32 baryInvSum;
        baryInvSum.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(vDots.horizontalAdd<3>());
        baryOut->setMul(vDots, baryInvSum);
    }

    hkVector4f tolVec;
    tolVec.setAll(tolerance);
    return vDots.greater(tolVec).allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
}
}   // namespace f4m_14151b9e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
