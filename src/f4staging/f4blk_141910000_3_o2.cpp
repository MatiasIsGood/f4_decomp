// src/f4staging/f4blk_141910000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x1419134d0
namespace f4m_1419134d0 {
// src: PC_PDB_2019 0x1419134d0
void computeMinMax(hk4xVector2f const& vertsA, hk4xVector2f const& vertsB, hk4xVector2f const& edgeDirectionsA4, hk4xVector2f const& edgeDirectionsB4, hk4xVector2f const& edgeDirectionsB4normalized, hkVector4f& mins, hkVector4f& maxs, hkVector4f& distAToB)
{
	hk4xVector2f diff;
	diff.setSub(vertsB, vertsA);

	hkVector4f distBToA;
	hk4xVector2f::dotPerpendicular(diff, edgeDirectionsA4, distBToA);
	hk4xVector2f::dotPerpendicular(diff, edgeDirectionsB4normalized, distAToB);

	hkVector4f denom;
	hk4xVector2f::dotPerpendicular(edgeDirectionsA4, edgeDirectionsB4, denom);

	hkVector4fComparison isZero = denom.equalZero();

	hkVector4f denomInv;
	denomInv.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(denom);
	hkVector4f noInf = denomInv;
	denomInv.setSelect(isZero, hkVector4f::getConstant<HK_QUADREAL_HIGH>(), noInf);

	hkVector4fComparison less0 = denom.lessZero();
	hkVector4f fractions;
	fractions.setMul(denomInv, distBToA);

	mins = fractions;
	mins.zeroIfTrue(less0);
	maxs.setSelect(less0, fractions, hkVector4f::getConstant<HK_QUADREAL_1>());
}
}   // namespace f4m_1419134d0

// @f4 0x141913a90
namespace f4m_141913a90 {
class hkVector4f
{
public:
    __m128 m_quad;
};

template<typename FT>
class hkVector4UtilImpl
{
public:
    static void dot3_1vs4(const hkVector4f& vectorIn, const hkVector4f& a0, const hkVector4f& a1,
                          const hkVector4f& a2, const hkVector4f& a3, hkVector4f& dotsOut)
    {
        const __m128 m0 = _mm_mul_ps(a0.m_quad, vectorIn.m_quad);
        const __m128 m1 = _mm_mul_ps(a1.m_quad, vectorIn.m_quad);
        const __m128 m2 = _mm_mul_ps(a2.m_quad, vectorIn.m_quad);
        const __m128 m3 = _mm_mul_ps(a3.m_quad, vectorIn.m_quad);
        const __m128 tmp0 = _mm_shuffle_ps(m0, m1, _MM_SHUFFLE(1, 0, 1, 0));
        const __m128 tmp1 = _mm_shuffle_ps(m0, m1, _MM_SHUFFLE(3, 2, 3, 2));
        const __m128 tmp2 = _mm_shuffle_ps(m2, m3, _MM_SHUFFLE(1, 0, 1, 0));
        const __m128 tmp3 = _mm_shuffle_ps(m2, m3, _MM_SHUFFLE(3, 2, 3, 2));
        const __m128 x = _mm_shuffle_ps(tmp0, tmp2, _MM_SHUFFLE(2, 0, 2, 0));
        const __m128 y = _mm_shuffle_ps(tmp0, tmp2, _MM_SHUFFLE(3, 1, 3, 1));
        const __m128 z = _mm_shuffle_ps(tmp1, tmp3, _MM_SHUFFLE(2, 0, 2, 0));
        dotsOut.m_quad = _mm_add_ps(_mm_add_ps(x, y), z);
    }

    // The dot products of vectorIn.xyz with a0..a3, plus vectorIn.w.
    // src: PC_PDB_2019 0x141913a90
    static void dot4xyz1_1vs4(const hkVector4f& vectorIn, const hkVector4f& a0, const hkVector4f& a1,
                              const hkVector4f& a2, const hkVector4f& a3, hkVector4f& dotsOut)
    {
        hkVector4f dots3;
        dot3_1vs4(vectorIn, a0, a1, a2, a3, dots3);
        const __m128 w = _mm_shuffle_ps(vectorIn.m_quad, vectorIn.m_quad, _MM_SHUFFLE(3, 3, 3, 3));
        dotsOut.m_quad = _mm_add_ps(dots3.m_quad, w);
    }
};

template void hkVector4UtilImpl<float>::dot4xyz1_1vs4(const hkVector4f& vectorIn, const hkVector4f& a0, const hkVector4f& a1,
                                                      const hkVector4f& a2, const hkVector4f& a3, hkVector4f& dotsOut);
}   // namespace f4m_141913a90
