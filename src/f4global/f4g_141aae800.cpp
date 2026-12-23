#define hkSse_intOne DAT_142db9ec0
#define hkSse_D_sinCoeff0 DAT_142db9ed0
#define hkSse_D_sinCoeff1 DAT_142db9ee0
#define hkSse_D_sinCoeff2 DAT_142db9ef0
#define hkSse_D_sinCoeff3 DAT_142db9f00
#define hkSse_D_sinCoeff4 DAT_142db9f10
#define hkSse_D_sinCoeff5 DAT_142db9f20
#define hkSse_D_cosCoeff0 DAT_142db9f30
#define hkSse_D_cosCoeff1 DAT_142db9f40
#define hkSse_D_cosCoeff2 DAT_142db9f50
#define hkSse_D_cosCoeff3 DAT_142db9f60
#define hkSse_D_cosCoeff4 DAT_142db9f70
#define hkSse_D_cosCoeff5 DAT_142db9f80
#define hkSse_D_fourOverPi DAT_142dba070
#define hkSse_D_DP1 DAT_142dba080
#define hkSse_D_DP2 DAT_142dba090
#define hkSse_D_DP3 DAT_142dba0a0
#define hkSse_doubleHalf DAT_142dba0b0
#define hkSse_doubleOne DAT_142dba0c0
#define hkSse_D_signMask DAT_142dba0d0
#define hkSse_D_piOver2 DAT_142dba050
#define hkSse_D_piOver4 DAT_142dba060
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectordConstants DAT_1438287f0
#include "hkPlanarPrelude.h"

extern __declspec(align(16)) const hkInt64 DAT_142e06be0[2];
extern __declspec(align(16)) const hkInt64 DAT_142e06bf0[2];
extern __declspec(align(16)) const hkInt64 DAT_142e06c00[2];
extern __declspec(align(16)) const hkInt64 DAT_142e06c10[2];
extern __declspec(align(16)) const hkInt64 DAT_142e06c20[2];
extern __declspec(align(16)) const hkInt64 DAT_142e06c30[2];
extern __declspec(align(16)) const hkInt64 DAT_142e06c40[2];
extern __declspec(align(16)) const hkInt64 DAT_142e06c50[2];
extern __declspec(align(16)) const hkInt64 DAT_142e06c60[2];
extern __declspec(align(16)) const hkInt64 DAT_142e06c70[2];
extern __declspec(align(16)) const hkInt64 DAT_142e06c80[2];
extern __declspec(align(16)) const hkInt64 DAT_142e06c90[2];
extern __declspec(align(16)) const hkInt64 DAT_142e06ca0[2];
extern __declspec(align(16)) const hkInt64 DAT_142e06cb0[2];
extern __declspec(align(16)) const hkInt64 DAT_142e06cc0[2];
extern __declspec(align(16)) const hkInt64 DAT_142e06cd0[2];
extern __declspec(align(16)) const hkInt64 DAT_142e06ce0[2];
extern __declspec(align(16)) const hkInt64 DAT_142e06cf0[2];
extern __declspec(align(16)) const hkInt64 DAT_142e06d00[2];
extern __declspec(align(16)) const hkInt64 DAT_142e06d10[2];
extern __declspec(align(16)) const hkInt64 DAT_142e06d20[2];
extern __declspec(align(16)) const hkInt64 DAT_142e06d30[2];
extern __declspec(align(16)) const hkInt64 DAT_142e06d40[2];
// Polynomial coefficients and evaluation order follow the shared Havok twoAsin helper.
__forceinline static __m128d __cdecl slerpAsin(const __m128d& xx)
{

    __m128d a = _mm_andnot_pd( *(__m128d*)::hkMath::hkSse_D_signMask, xx); a = _mm_min_pd(*(__m128d*)::hkMath::hkSse_doubleOne,a);
    __m128d sign = _mm_and_pd(*(__m128d*)::hkMath::hkSse_D_signMask, xx);

    __m128d lessLimit = _mm_cmplt_pd(a,*reinterpret_cast<const __m128d*>(DAT_142e06be0));

    __m128d selectGT = _mm_cmpgt_pd(a, *reinterpret_cast<const __m128d*>(DAT_142e06bf0));

    __m128d zGT;
    {
        __m128d zz = _mm_sub_pd(*(__m128d*)::hkMath::hkSse_doubleOne, a);

        __m128d polR = _mm_mul_pd(*reinterpret_cast<const __m128d*>(DAT_142e06c10), zz);
        polR = _mm_add_pd(polR, *reinterpret_cast<const __m128d*>(DAT_142e06c20));
        polR = _mm_mul_pd(polR, zz);
        polR = _mm_add_pd(polR, *reinterpret_cast<const __m128d*>(DAT_142e06c30));
        polR = _mm_mul_pd(polR, zz);
        polR = _mm_add_pd(polR, *reinterpret_cast<const __m128d*>(DAT_142e06c40));
        polR = _mm_mul_pd(polR, zz);
        polR = _mm_add_pd(polR, *reinterpret_cast<const __m128d*>(DAT_142e06c50));
        polR = _mm_mul_pd(polR, zz);

        __m128d polS = zz;
        polS = _mm_add_pd(polS, *reinterpret_cast<const __m128d*>(DAT_142e06c60));
        polS = _mm_mul_pd(polS, zz);
        polS = _mm_add_pd(polS, *reinterpret_cast<const __m128d*>(DAT_142e06c70));
        polS = _mm_mul_pd(polS, zz);
        polS = _mm_add_pd(polS, *reinterpret_cast<const __m128d*>(DAT_142e06c80));
        polS = _mm_mul_pd(polS, zz);
        polS = _mm_add_pd(polS, *reinterpret_cast<const __m128d*>(DAT_142e06c90));

        __m128d p = _mm_div_pd(polR,polS);
        zz = _mm_sqrt_pd(_mm_add_pd(zz,zz));
        zGT = _mm_sub_pd(*(__m128d*)::hkMath::hkSse_D_piOver4, zz);
        zz = _mm_sub_pd(_mm_mul_pd(zz,p),*reinterpret_cast<const __m128d*>(DAT_142e06c00));
        zGT = _mm_sub_pd(zGT,zz);
        zGT = _mm_add_pd(zGT, *(__m128d*)::hkMath::hkSse_D_piOver4);
    }

    __m128d zLT;
    {
        __m128d zz = _mm_mul_pd(a,a);

        __m128d polP = _mm_mul_pd(*reinterpret_cast<const __m128d*>(DAT_142e06ca0), zz);
        polP = _mm_add_pd(polP, *reinterpret_cast<const __m128d*>(DAT_142e06cb0));
        polP = _mm_mul_pd(polP, zz);
        polP = _mm_add_pd(polP, *reinterpret_cast<const __m128d*>(DAT_142e06cc0));
        polP = _mm_mul_pd(polP, zz);
        polP = _mm_add_pd(polP, *reinterpret_cast<const __m128d*>(DAT_142e06cd0));
        polP = _mm_mul_pd(polP, zz);
        polP = _mm_add_pd(polP, *reinterpret_cast<const __m128d*>(DAT_142e06ce0));
        polP = _mm_mul_pd(polP, zz);
        polP = _mm_add_pd(polP, *reinterpret_cast<const __m128d*>(DAT_142e06cf0));
        polP = _mm_mul_pd(polP, zz);

        __m128d polQ = zz;
        polQ = _mm_add_pd(polQ, *reinterpret_cast<const __m128d*>(DAT_142e06d00));
        polQ = _mm_mul_pd(polQ, zz);
        polQ = _mm_add_pd(polQ, *reinterpret_cast<const __m128d*>(DAT_142e06d10));
        polQ = _mm_mul_pd(polQ, zz);
        polQ = _mm_add_pd(polQ, *reinterpret_cast<const __m128d*>(DAT_142e06d20));
        polQ = _mm_mul_pd(polQ, zz);
        polQ = _mm_add_pd(polQ, *reinterpret_cast<const __m128d*>(DAT_142e06d30));
        polQ = _mm_mul_pd(polQ, zz);
        polQ = _mm_add_pd(polQ, *reinterpret_cast<const __m128d*>(DAT_142e06d40));

        zLT = _mm_div_pd(polP,polQ);
        zLT = _mm_mul_pd(a,zLT);
        zLT = _mm_add_pd(a,zLT);
    }

    __m128d z;

    z = _mm_or_pd(_mm_andnot_pd(selectGT, zLT),_mm_and_pd(selectGT, zGT));
    z = _mm_or_pd(_mm_andnot_pd(lessLimit, z),_mm_and_pd(lessLimit, a));

    z = _mm_xor_pd(z, sign);

    return z;
}

// src: PC_PDB_2019 0x141aae800
void setSlerp(hkQuaterniond& result, const hkQuaterniond& a, const hkQuaterniond& b, hkSimdDouble64Parameter t)
{
    const hkVector4d& second = b.m_vec;
    const hkVector4d& first = a.m_vec;
    const hkSimdDouble64 one = hkSimdDouble64::getConstant<HK_QUADREAL_1>();
    hkSimdDouble64 dot = first.dot<4>(second);
    const hkVector4dComparison negative = dot.lessZero();
    dot.setFlipSign(dot, negative);
    hkSimdDouble64 left, right;
    if (dot.isLess(hkSimdDouble64::fromFloat(1.0 - 0.001f)))
    {
        hkSimdDouble64 angle = hkSimdDouble64::convert(_mm_sub_pd(*(__m128d*)hkMath::hkSse_D_piOver2,slerpAsin(dot.m_real)));
        const hkSimdDouble64 inverse = (one - dot * dot).sqrtInverse<HK_ACC_23_BIT, HK_SQRT_IGNORE>();
        const hkSimdDouble64 rightAngle = t * angle;
        const hkSimdDouble64 leftAngle = angle - rightAngle;
        const hkDouble64 leftSine = hkMath::sin(leftAngle.getReal());
        const hkDouble64 rightSine = hkMath::sin(rightAngle.getReal());
        left = hkSimdDouble64::fromFloat(leftSine) * inverse;
        right = hkSimdDouble64::fromFloat(rightSine) * inverse;
    }
    else
    {
        left = one - t;
        right = t;
    }
    right.setFlipSign(right, negative);
    hkVector4d blend;
    blend.setMul(left, first);
    blend.addMul(right, second);
    blend.normalize<4>();
    result.m_vec = blend;
}
