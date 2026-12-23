// src/f4staging/f4blk_141910000_1_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141911190
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141911190 {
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
    static void faceFaceIntersect_2D(hknpManifoldUtilVertices* __restrict verts, int numVerticesA, int numVerticesB);
    static void faceFaceIntersect_2D_4(hknpManifoldUtilVertices* verts);

};

// Clips four edges of B against four edges of A, one to one.
__forceinline void computeMinMax(const hk4xVector2f& vertsA, const hk4xVector2f& vertsB, const hk4xVector2f& edgesA,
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
__forceinline void computeMinMax4(const hk4xVector2f& vertsA, const hk4xVector2f& vertsB, const hk4xVector2f& edgesA,
    const hk4xVector2f& edgesB, hkVector4f& minFractions, hkVector4f& maxFractions, hkVector4f& minDistA)
{
    hk4xVector2f normalsB; normalsB.setNormalize<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>(edgesB);
    hk4xVector2f vA = vertsA;
    hk4xVector2f eA = edgesA;
    computeMinMax(vA, vertsB, eA, edgesB, normalsB, minFractions, maxFractions, minDistA);
    {
        hkVector4f minF, maxF, dist;
        vA.setPermutation<hkVectorPermutation::YZWX>(vA);
        eA.setPermutation<hkVectorPermutation::YZWX>(eA);
    minDistA.setPermutation<hkVectorPermutation::YZWX>(minDistA);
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

__forceinline void hknpFullManifoldUtil::faceFaceIntersect_2D_4(hknpManifoldUtilVertices* __restrict verts)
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
    verts->m_isValid[0] = minDistA.less(DAT_142df0100);
    verts->m_isValid[1] = validLoMask;
    verts->m_isValid[2] = validHiMask;
}

__forceinline void hknpFullManifoldUtil::faceFaceIntersect_2D(hknpManifoldUtilVertices* __restrict verts, int numVerticesA, int numVerticesB)
{
    hk4xVector2f* __restrict verticesB = verts->m_verticesB;
    const int numVerticesA_div4 = numVerticesA >> 2;
    const int numVerticesB_div4 = numVerticesB >> 2;

    // Repeat the first vertices behind the last ones, so that the last edge closes the polygon.
    {
        hk4xVector2f h; verts->get4VerticesAbb(0, h);
        verts->set4VerticesAbb(numVerticesA, h);
    }
    verticesB[numVerticesB_div4] = verticesB[0];
    verts->m_distancesB[numVerticesB_div4] = verts->m_distancesB[0];

    hkVector4f max; max.setConstant<HK_QUADREAL_MAX>();
    hkVector4f min; min.setNeg<4>(max);

    hkQuadReal minDistsA_M[4];
    minDistsA_M[0] = min.m_quad;
    minDistsA_M[1] = min.m_quad;
    minDistsA_M[2] = min.m_quad;
    minDistsA_M[3] = min.m_quad;

    int j_div4 = numVerticesB_div4 - 1;
    do
    {
        hk4xVector2f vertsB = verticesB[j_div4];
        hk4xVector2f vertsB_next = verticesB[j_div4 + 1];
        hk4xVector2f vertsB_nextX; vertsB_nextX.setSelect<hkVector4ComparisonMask::MASK_X>(vertsB_next, vertsB);
        vertsB_nextX.setPermutation<hkVectorPermutation::YZWX>(vertsB_nextX);
        hk4xVector2f edgesB; edgesB.setSub(vertsB_nextX, vertsB);

        hkVector4f maxFractions = max;
        hkVector4f minFractions = min;
        int i_div4 = 0;
        do
        {
            hk4xVector2f vertsA; verts->get4VerticesAbb(i_div4 << 2, vertsA);
            hk4xVector2f vertsA_nextX; verts->get4VerticesAbb((i_div4 + 1) << 2, vertsA_nextX);
            vertsA_nextX.setSelect<hkVector4ComparisonMask::MASK_X>(vertsA_nextX, vertsA);
            vertsA_nextX.setPermutation<hkVectorPermutation::YZWX>(vertsA_nextX);
            hk4xVector2f edgesA; edgesA.setSub(vertsA_nextX, vertsA);

            hkVector4f mins, maxs, distA;
            computeMinMax4(vertsA, verticesB[j_div4], edgesA, edgesB, mins, maxs, distA);

            hkVector4f minDistA = reinterpret_cast<const hkVector4f&>(minDistsA_M[i_div4]);
            minFractions.setMax(minFractions, mins);
            maxFractions.setMin(maxFractions, maxs);
            minDistA.setMax(minDistA, distA);
            minDistsA_M[i_div4] = minDistA.m_quad;
        }
        while (++i_div4 < numVerticesA_div4);

        minFractions.setMin(minFractions, DAT_142dd4df0);
        maxFractions.setMax(maxFractions, DAT_142dd4de0);

        hkVector4f distB = verts->m_distancesB[j_div4];
        hkVector4f distNextB; distNextB.setSelect<hkVector4ComparisonMask::MASK_X>(verts->m_distancesB[j_div4 + 1], distB);
        hkVector4f distNextB_1; distNextB_1.setPermutation<hkVectorPermutation::YZWX>(distNextB);
        hkVector4f distDeltaB; distDeltaB.setSub(distNextB_1, distB);
        hkVector4f minDst; minDst.setAddMul(distB, distDeltaB, minFractions);
        hkVector4f maxDst; maxDst.setAddMul(distB, distDeltaB, maxFractions);
        minDst.store<4>(&verts->m_distancesABB[(numVerticesA_div4 + j_div4) << 2]);
        maxDst.store<4>(&verts->m_distancesABB[(numVerticesA_div4 + numVerticesB_div4 + j_div4) << 2]);

        hkVector4fComparison validLoMask = minFractions.greaterEqualZero();
        hkVector4fComparison validSpan = minFractions.lessEqual(maxFractions);
        hkVector4fComparison validHiMask = maxFractions.less(hkVector4f::getConstant<HK_QUADREAL_1>());
        validLoMask.setAnd(validLoMask, validSpan);
        validHiMask.setAnd(validHiMask, validSpan);

        // The two clipped ends of each edge of B.
        hk4xVector2f minCp; minCp.setAddMul(vertsB, edgesB, minFractions);
        hk4xVector2f maxCp; maxCp.setAddMul(vertsB, edgesB, maxFractions);
        verts->m_isValid[numVerticesA_div4 + j_div4] = validLoMask;
        verts->m_isValid[numVerticesA_div4 + numVerticesB_div4 + j_div4] = validHiMask;
        verts->set4VerticesAbb((numVerticesA_div4 + j_div4) << 2, minCp);
        verts->set4VerticesAbb((numVerticesA_div4 + numVerticesB_div4 + j_div4) << 2, maxCp);
    }
    while (--j_div4 >= 0);

    int i_div4 = 0;
    do
    {
        hkVector4f minDistA; minDistA.m_quad = minDistsA_M[i_div4];
        verts->m_isValid[i_div4] = minDistA.less(DAT_142df0100);
    }
    while (++i_div4 < numVerticesA_div4);
}

// src: PC_PDB_2019 0x141911190
void hknpCollision2DFastProcessUtil_faceFaceIntersect(hknpManifoldUtilVertices* __restrict verts, int numVerticesA, int numVerticesB, __int64 unusedArg4)
{
    if (numVerticesA + numVerticesB == 8)
    {
        hknpFullManifoldUtil::faceFaceIntersect_2D_4(verts);
    }
    else
    {
        hknpFullManifoldUtil::faceFaceIntersect_2D(verts, numVerticesA, numVerticesB);
    }
}
}   // namespace f4m_141911190
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
