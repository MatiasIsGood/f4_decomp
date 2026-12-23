#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_floatOne DAT_142db9e80
#define hkSse_signMask DAT_142db9e00
#define hkSse_piOver2 DAT_142db9e30
#define g_vectorfConstants DAT_143828450
#include "hkPlanarPrelude.h"


// Unit-local copy of hkMath::quadAsin: the constant tables are this unit's instances.
extern __declspec(align(16)) const hkInt32 DAT_142dcb5d0[4];
extern __declspec(align(16)) const hkInt32 DAT_142dcb5e0[4];
extern __declspec(align(16)) const hkInt32 DAT_142dcb5f0[4];
extern __declspec(align(16)) const hkInt32 DAT_142dcb600[4];
extern __declspec(align(16)) const hkInt32 DAT_142dcb610[4];
extern __declspec(align(16)) const hkInt32 DAT_142dcb620[4];
static __forceinline __m128 unitQuadAsin(const __m128& xx)
	{

		__m128 a = _mm_andnot_ps( *(__m128*)hkMath::hkSse_signMask, xx); a = _mm_min_ps(*(__m128*)hkMath::hkSse_floatOne,a);
		__m128 sign = _mm_and_ps(*(__m128*)hkMath::hkSse_signMask, xx);


		__m128 lessLimit = _mm_cmplt_ps(a,*(__m128*)DAT_142dcb5d0);


		__m128 zGT = _mm_mul_ps(*(__m128*)hkMath::hkSse_floatHalf, _mm_sub_ps(*(__m128*)hkMath::hkSse_floatOne, a));
		__m128 xGT = _mm_sqrt_ps(zGT);


		__m128 xLE = a;
		__m128 zLE = _mm_mul_ps(xLE,xLE);


		__m128 rangeMask = _mm_cmpgt_ps(a, *(__m128*)hkMath::hkSse_floatHalf);



		__m128 x = _mm_or_ps(_mm_andnot_ps(rangeMask, xLE),_mm_and_ps(rangeMask, xGT));
		__m128 z = _mm_or_ps(_mm_andnot_ps(rangeMask, zLE),_mm_and_ps(rangeMask, zGT));


		__m128 zz = _mm_mul_ps(*(__m128*)DAT_142dcb5e0, z);
		zz = _mm_add_ps(*(__m128*)DAT_142dcb5f0, zz);
		zz = _mm_mul_ps(zz,z);
		zz = _mm_add_ps(*(__m128*)DAT_142dcb600, zz);
		zz = _mm_mul_ps(zz,z);
		zz = _mm_add_ps(*(__m128*)DAT_142dcb610, zz);
		zz = _mm_mul_ps(zz,z);
		zz = _mm_add_ps(*(__m128*)DAT_142dcb620, zz);
		zz = _mm_mul_ps(zz,z);
		zz = _mm_mul_ps(zz,x);
		zz = _mm_add_ps(zz,x);


		__m128 zzGT = _mm_add_ps(zz,zz);
		zzGT = _mm_sub_ps(*(__m128*)hkMath::hkSse_piOver2,zzGT);


		zz = _mm_or_ps(_mm_andnot_ps(rangeMask, zz),_mm_and_ps(rangeMask, zzGT));




		zz = _mm_or_ps(_mm_andnot_ps(lessLimit, zz),_mm_and_ps(lessLimit, a));


		zz = _mm_xor_ps(zz, sign);

		return zz;
	}

// src: PC_PDB_2019 0x141837160
hkSimdFloat32 FUN_141837160(hkSimdFloat32Parameter r)
{
    hkSimdFloat32 result;
    result.m_real = unitQuadAsin(r.m_real);
    return result;
}
