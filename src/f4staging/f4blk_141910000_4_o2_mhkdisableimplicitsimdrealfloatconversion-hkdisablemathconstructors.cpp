// src/f4staging/f4blk_141910000_4_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141914210
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141914210 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

struct hknpManifoldUtilVertices
{
    hkVector4f m_normalWs;
    hkVector4f m_uAxisWs;
    hkVector4f m_vAxisWs;
    hkVector4f m_pos0Ws;
    hkSimdFloat32 m_minDistance;
    hkVector4f m_distancesB[5];
    hkVector4fComparison m_isValid[12];
    float m_distancesABB[48];
    hk4xVector2f m_verticesB[5];
    float m_verticesABB_u[48];
    float m_verticesABB_v[48];
    int m_debugNumContactPoints;

    __forceinline void get4VerticesAbb(int i, hk4xVector2f& vertsOut) const
    {
        vertsOut.m_x.load<4>(&m_verticesABB_u[i]);
        vertsOut.m_y.load<4>(&m_verticesABB_v[i]);
    }

    __forceinline void set4VerticesAbb(int i, const hk4xVector2f& verts)
    {
        verts.m_x.store<4>(&m_verticesABB_u[i]);
        verts.m_y.store<4>(&m_verticesABB_v[i]);
    }
};

extern const hkVector4f DAT_142dd4df0;   // hknpFullManifoldUtil_onePlusEpsilon
extern const hkVector4f DAT_142dd4de0;   // hknpFullManifoldUtil_minusEpsilon
extern const hkVector4f DAT_142df0100;   // largest distance from an edge that still counts as inside

struct hknpFullManifoldUtil
{
    static void faceFaceIntersect_2D_4(hknpManifoldUtilVertices* verts);

private:
    static void computeMinMax(const hk4xVector2f& vertsA, const hk4xVector2f& vertsB, const hk4xVector2f& edgesA, const hk4xVector2f& edgesB,
        const hk4xVector2f& normalsB, hkVector4f& minFractions, hkVector4f& maxFractions, hkVector4f& minDistA);
    static void computeMinMax4(const hk4xVector2f& vertsA, const hk4xVector2f& vertsB, const hk4xVector2f& edgesA, const hk4xVector2f& edgesB,
        hkVector4f& minFractions, hkVector4f& maxFractions, hkVector4f& minDistA);
};

// Clips four edges of B against four edges of A, one to one.
__forceinline void hknpFullManifoldUtil::computeMinMax(const hk4xVector2f& vertsA, const hk4xVector2f& vertsB, const hk4xVector2f& edgesA,
    const hk4xVector2f& edgesB, const hk4xVector2f& normalsB, hkVector4f& minFractions, hkVector4f& maxFractions, hkVector4f& minDistA)
{
    hk4xVector2f d; d.setSub(vertsB, vertsA);
    hkVector4f num; hk4xVector2f::dotPerpendicular(d, edgesA, num);
    hk4xVector2f::dotPerpendicular(d, normalsB, minDistA);
    hkVector4f den; hk4xVector2f::dotPerpendicular(edgesA, edgesB, den);

    hkVector4fComparison isZero = den.equalZero();
    hkVector4f invDen; invDen.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(den);
    invDen.setSelect(isZero, hkVector4f::getConstant<HK_QUADREAL_HIGH>(), invDen);
    hkVector4f f; f.setMul(num, invDen);

    hkVector4fComparison neg = den.lessZero();
    minFractions = f;
    minFractions.zeroIfTrue(neg);
    maxFractions.setSelect(neg, f, hkVector4f::getConstant<HK_QUADREAL_1>());
}

// Clips four edges of B against four edges of A, every edge against every other one.
__forceinline void hknpFullManifoldUtil::computeMinMax4(const hk4xVector2f& vertsA, const hk4xVector2f& vertsB, const hk4xVector2f& edgesA,
    const hk4xVector2f& edgesB, hkVector4f& minFractions, hkVector4f& maxFractions, hkVector4f& minDistA)
{
    hk4xVector2f normalsB; normalsB.setNormalize<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>(edgesB);
    hk4xVector2f vA = vertsA;
    hk4xVector2f eA = edgesA;
    computeMinMax(vA, vertsB, eA, edgesB, normalsB, minFractions, maxFractions, minDistA);
    minDistA.setPermutation<hkVectorPermutation::YZWX>(minDistA);
    {
        hkVector4f minF, maxF, dist;
        vA.setPermutation<hkVectorPermutation::YZWX>(vA);
        eA.setPermutation<hkVectorPermutation::YZWX>(eA);
        computeMinMax(vA, vertsB, eA, edgesB, normalsB, minF, maxF, dist);
        minFractions.setMax(minFractions, minF);
        maxFractions.setMin(maxFractions, maxF);
        minDistA.setMax(minDistA, dist);
        minDistA.setPermutation<hkVectorPermutation::YZWX>(minDistA);
    }
    {
        hkVector4f minF, maxF, dist;
        vA.setPermutation<hkVectorPermutation::YZWX>(vA);
        eA.setPermutation<hkVectorPermutation::YZWX>(eA);
        computeMinMax(vA, vertsB, eA, edgesB, normalsB, minF, maxF, dist);
        minFractions.setMax(minFractions, minF);
        maxFractions.setMin(maxFractions, maxF);
        minDistA.setMax(minDistA, dist);
        minDistA.setPermutation<hkVectorPermutation::YZWX>(minDistA);
    }
    {
        hkVector4f minF, maxF, dist;
        vA.setPermutation<hkVectorPermutation::YZWX>(vA);
        eA.setPermutation<hkVectorPermutation::YZWX>(eA);
        computeMinMax(vA, vertsB, eA, edgesB, normalsB, minF, maxF, dist);
        minFractions.setMax(minFractions, minF);
        maxFractions.setMin(maxFractions, maxF);
        minDistA.setMax(minDistA, dist);
        minDistA.setPermutation<hkVectorPermutation::YZWX>(minDistA);
    }
}

// src: PC_PDB_2019 0x141914210
void hknpFullManifoldUtil::faceFaceIntersect_2D_4(hknpManifoldUtilVertices* __restrict verts)
{
    const hk4xVector2f& vertsB = verts->m_verticesB[0];
    hk4xVector2f vertsA; verts->get4VerticesAbb(0, vertsA);
    hk4xVector2f edgesA; edgesA.setPermutation<hkVectorPermutation::YZWX>(vertsA); edgesA.setSub(edgesA, vertsA);
    hk4xVector2f edgesB; edgesB.setPermutation<hkVectorPermutation::YZWX>(vertsB); edgesB.setSub(edgesB, vertsB);

    hkVector4f minFractions, maxFractions, minDistA;
    computeMinMax4(vertsA, vertsB, edgesA, edgesB, minFractions, maxFractions, minDistA);

    minFractions.setMin(minFractions, DAT_142dd4df0);
    maxFractions.setMax(maxFractions, DAT_142dd4de0);

    // The two clipped ends of each edge of B.
    hk4xVector2f minCp; minCp.setAddMul(vertsB, edgesB, minFractions);
    hk4xVector2f maxCp; maxCp.setAddMul(vertsB, edgesB, maxFractions);
    verts->set4VerticesAbb(4, minCp);
    verts->set4VerticesAbb(8, maxCp);

    hkVector4f distB = verts->m_distancesB[0];
    hkVector4f distNextB; distNextB.setPermutation<hkVectorPermutation::YZWX>(distB);
    hkVector4f distDeltaB; distDeltaB.setSub(distNextB, distB);
    hkVector4f minDst; minDst.setAddMul(distB, distDeltaB, minFractions);
    hkVector4f maxDst; maxDst.setAddMul(distB, distDeltaB, maxFractions);
    minDst.store<4>(&verts->m_distancesABB[4]);
    maxDst.store<4>(&verts->m_distancesABB[8]);

    hkVector4fComparison validLoMask = minFractions.greaterEqualZero();
    hkVector4fComparison validSpan = minFractions.lessEqual(maxFractions);
    hkVector4fComparison validHiMask = maxFractions.less(hkVector4f::getConstant<HK_QUADREAL_1>());
    validLoMask.setAnd(validLoMask, validSpan);
    validHiMask.setAnd(validHiMask, validSpan);
    verts->m_isValid[1] = validLoMask;
    verts->m_isValid[2] = validHiMask;
    verts->m_isValid[0] = minDistA.less(DAT_142df0100);
}
}   // namespace f4m_141914210
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
