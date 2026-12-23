#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_D_piOver2 DAT_142dba050
#define hkSse_D_piOver4 DAT_142dba060
#define hkSse_doubleOne DAT_142dba0c0
#define hkSse_D_signMask DAT_142dba0d0
#define g_vectordConstants DAT_1438287f0
#include "hkPlanarPrelude.h"

extern const double DAT_142e06d60;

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

__forceinline __m128d __cdecl arcSineOfAlignedAxes(const __m128d& xx)
    {

        __m128d a = _mm_andnot_pd( *(__m128d*)hkMath::hkSse_D_signMask, xx); a = _mm_min_pd(*(__m128d*)hkMath::hkSse_doubleOne,a);
        __m128d sign = _mm_and_pd(*(__m128d*)hkMath::hkSse_D_signMask, xx);

        __m128d lessLimit = _mm_cmplt_pd(a,*(__m128d*)DAT_142e06be0);

        __m128d selectGT = _mm_cmpgt_pd(a, *(__m128d*)DAT_142e06bf0);

        __m128d zGT;
        {
            __m128d zz = _mm_sub_pd(*(__m128d*)hkMath::hkSse_doubleOne, a);

            __m128d polR = _mm_mul_pd(*(__m128d*)DAT_142e06c10, zz);
            polR = _mm_add_pd(polR, *(__m128d*)DAT_142e06c20);
            polR = _mm_mul_pd(polR, zz);
            polR = _mm_add_pd(polR, *(__m128d*)DAT_142e06c30);
            polR = _mm_mul_pd(polR, zz);
            polR = _mm_add_pd(polR, *(__m128d*)DAT_142e06c40);
            polR = _mm_mul_pd(polR, zz);
            polR = _mm_add_pd(polR, *(__m128d*)DAT_142e06c50);
            polR = _mm_mul_pd(polR, zz);

            __m128d polS = zz;
            polS = _mm_add_pd(polS, *(__m128d*)DAT_142e06c60);
            polS = _mm_mul_pd(polS, zz);
            polS = _mm_add_pd(polS, *(__m128d*)DAT_142e06c70);
            polS = _mm_mul_pd(polS, zz);
            polS = _mm_add_pd(polS, *(__m128d*)DAT_142e06c80);
            polS = _mm_mul_pd(polS, zz);
            polS = _mm_add_pd(polS, *(__m128d*)DAT_142e06c90);

            __m128d p = _mm_div_pd(polR,polS);
            zz = _mm_sqrt_pd(_mm_add_pd(zz,zz));
            zGT = _mm_sub_pd(*(__m128d*)hkMath::hkSse_D_piOver4, zz);
            zz = _mm_sub_pd(_mm_mul_pd(zz,p),*(__m128d*)DAT_142e06c00);
            zGT = _mm_sub_pd(zGT,zz);
            zGT = _mm_add_pd(zGT, *(__m128d*)hkMath::hkSse_D_piOver4);
        }

        __m128d zLT;
        {
            __m128d zz = _mm_mul_pd(a,a);

            __m128d polP = _mm_mul_pd(*(__m128d*)DAT_142e06ca0, zz);
            polP = _mm_add_pd(polP, *(__m128d*)DAT_142e06cb0);
            polP = _mm_mul_pd(polP, zz);
            polP = _mm_add_pd(polP, *(__m128d*)DAT_142e06cc0);
            polP = _mm_mul_pd(polP, zz);
            polP = _mm_add_pd(polP, *(__m128d*)DAT_142e06cd0);
            polP = _mm_mul_pd(polP, zz);
            polP = _mm_add_pd(polP, *(__m128d*)DAT_142e06ce0);
            polP = _mm_mul_pd(polP, zz);
            polP = _mm_add_pd(polP, *(__m128d*)DAT_142e06cf0);
            polP = _mm_mul_pd(polP, zz);

            __m128d polQ = zz;
            polQ = _mm_add_pd(polQ, *(__m128d*)DAT_142e06d00);
            polQ = _mm_mul_pd(polQ, zz);
            polQ = _mm_add_pd(polQ, *(__m128d*)DAT_142e06d10);
            polQ = _mm_mul_pd(polQ, zz);
            polQ = _mm_add_pd(polQ, *(__m128d*)DAT_142e06d20);
            polQ = _mm_mul_pd(polQ, zz);
            polQ = _mm_add_pd(polQ, *(__m128d*)DAT_142e06d30);
            polQ = _mm_mul_pd(polQ, zz);
            polQ = _mm_add_pd(polQ, *(__m128d*)DAT_142e06d40);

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

// src: PC_PDB_2019 0x141aae050
void removeQuaternionAxisComponent(hkQuaterniond* rotation, hkVector4dParameter axis)
{
    hkVector4d rotatedAxis;
    rotatedAxis._setRotatedDir(*rotation, axis);
    const hkSimdDouble64 alignment = rotatedAxis.dot<3>(axis);
    const hkSimdDouble64 one = hkSimdDouble64::getConstant<HK_QUADREAL_1>();
    const hkSimdDouble64 tolerance = hkSimdDouble64::fromFloat(DAT_142e06d60);

    hkSimdDouble64 zero;
    zero.setZero();

    if ((alignment - one).isGreater(zero - tolerance))
    {
        rotation->setIdentity();
    }
    else if ((one + alignment).isLess(tolerance))
    {
        hkVector4d perpendicular;
        hkVector4dUtil::calculatePerpendicularVector(axis, perpendicular);
        perpendicular.normalize<3>();
        rotation->m_vec = perpendicular;
        rotation->m_vec.setComponent<3>(zero);
    }
    else
    {
        const hkSimdDouble64 angle = hkSimdDouble64::convert(_mm_sub_pd(*(__m128d*)hkMath::hkSse_D_piOver2, arcSineOfAlignedAxes(alignment.m_real)));
        hkVector4d perpendicular;
        perpendicular.setCross(axis, rotatedAxis);
        perpendicular.normalize<3>();
        rotation->setAxisAngle(perpendicular, angle);
    }
}

