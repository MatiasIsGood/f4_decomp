#include "f4_common.h"
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x14169b940
// hkMath::quadAcos/quadAsin inlined; the hkSse_* constants and the function-local statics are bound by address.
extern __declspec(align(16)) const hkInt32 DAT_142db9e00[4]; // hkMath::hkSse_signMask
extern __declspec(align(16)) const hkInt32 DAT_142db9e30[4]; // hkMath::hkSse_piOver2
extern __declspec(align(16)) const hkInt32 DAT_142db9e80[4]; // hkMath::hkSse_floatOne
extern __declspec(align(16)) const hkInt32 DAT_142db9eb0[4]; // hkMath::hkSse_floatHalf
extern __declspec(align(16)) const hkInt32 DAT_142dc0170[4]; // quadAsin linearLimit
extern __declspec(align(16)) const hkInt32 DAT_142dc0180[4]; // quadAsin coeff4
extern __declspec(align(16)) const hkInt32 DAT_142dc0190[4]; // quadAsin coeff3
extern __declspec(align(16)) const hkInt32 DAT_142dc01a0[4]; // quadAsin coeff2
extern __declspec(align(16)) const hkInt32 DAT_142dc01b0[4]; // quadAsin coeff1
extern __declspec(align(16)) const hkInt32 DAT_142dc01c0[4]; // quadAsin coeff0

static __forceinline __m128 quadAsin_14169b940(const __m128& xx)
{
    __m128 a = _mm_andnot_ps(*(__m128*)DAT_142db9e00, xx); a = _mm_min_ps(*(__m128*)DAT_142db9e80, a);
    __m128 sign = _mm_and_ps(*(__m128*)DAT_142db9e00, xx);
    __m128 lessLimit = _mm_cmplt_ps(a, *(__m128*)DAT_142dc0170);
    __m128 zGT = _mm_mul_ps(*(__m128*)DAT_142db9eb0, _mm_sub_ps(*(__m128*)DAT_142db9e80, a));
    __m128 xGT = _mm_sqrt_ps(zGT);
    __m128 xLE = a;
    __m128 zLE = _mm_mul_ps(xLE, xLE);
    __m128 rangeMask = _mm_cmpgt_ps(a, *(__m128*)DAT_142db9eb0);
    __m128 x = _mm_or_ps(_mm_andnot_ps(rangeMask, xLE), _mm_and_ps(rangeMask, xGT));
    __m128 z = _mm_or_ps(_mm_andnot_ps(rangeMask, zLE), _mm_and_ps(rangeMask, zGT));
    __m128 zz = _mm_mul_ps(*(__m128*)DAT_142dc0180, z);
    zz = _mm_add_ps(*(__m128*)DAT_142dc0190, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(*(__m128*)DAT_142dc01a0, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(*(__m128*)DAT_142dc01b0, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(*(__m128*)DAT_142dc01c0, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_mul_ps(zz, x);
    zz = _mm_add_ps(zz, x);
    __m128 zzGT = _mm_add_ps(zz, zz);
    zzGT = _mm_sub_ps(*(__m128*)DAT_142db9e30, zzGT);
    zz = _mm_or_ps(_mm_andnot_ps(rangeMask, zz), _mm_and_ps(rangeMask, zzGT));
    zz = _mm_or_ps(_mm_andnot_ps(lessLimit, zz), _mm_and_ps(lessLimit, a));
    zz = _mm_xor_ps(zz, sign);
    return zz;
}

static __forceinline __m128 quadAcos_14169b940(const __m128& xx)
{
    __m128 x = _mm_sub_ps(*(__m128*)DAT_142db9e30, quadAsin_14169b940(xx));
    return x;
}

static __forceinline hkSimdFloat32 aCos_14169b940(const hkSimdFloat32& r)
{
    hkSimdFloat32 result;
    result.m_real = quadAcos_14169b940(r.m_real);
    return result;
}

hkSimdFloat32 hkQuaternionf::getAngleSr() const
{
    hkSimdFloat32 absAngle; absAngle.setAbs(getRealPart());
    hkSimdFloat32 angle = aCos_14169b940(absAngle);
    return angle + angle;
}
