#include "f4_common.h"

#define hkSse_signMask DAT_142db9e00
#define hkSse_pi DAT_142db9e10
#define hkSse_piOver2 DAT_142db9e30
#define hkSse_floatOne DAT_142db9e80
#define hkSse_floatTwo DAT_142db9e90
#define FUN_141803250 quadAtan2Inline
#include "hkPlanarPrelude.h"
#undef FUN_141803250

namespace hkMath
{
// src: PC_PDB_2019 polynomial coefficient names
extern const __m128 DAT_142dcaef0; // a1
extern const __m128 DAT_142dcaf00; // a0
extern const __m128 DAT_142dcaf10; // b1
extern const __m128 DAT_142dcaf20; // b0
extern const __m128 DAT_142dcaf30; // d1
extern const __m128 DAT_142dcaf40; // d0
extern const __m128 DAT_142dcaf50; // e1
extern const __m128 DAT_142dcaf60; // e0

// src: PC_PDB_2019 0x141931d10
__m128 FUN_141803250(const __m128& y, const __m128& x)
{
    const __m128 xIsZero = _mm_cmpeq_ps(x, _mm_setzero_ps());
    const __m128 yIsZero = _mm_cmpeq_ps(y, _mm_setzero_ps());
    const __m128 xIsNeg = _mm_cmplt_ps(x, _mm_setzero_ps());
    const __m128 ySign = _mm_and_ps(*reinterpret_cast<const __m128*>(hkSse_signMask), y);

    const __m128 ratio = _mm_div_ps(y, x);
    const __m128 signMask = *reinterpret_cast<const __m128*>(hkSse_signMask);
    const __m128 halfPi = *reinterpret_cast<const __m128*>(hkSse_piOver2);
    __m128 reducedRatio = ratio;
    __m128 sign = _mm_and_ps(signMask, reducedRatio);
    const __m128 magnitude = _mm_andnot_ps(signMask, reducedRatio);

    __m128 inverseRatio = quadReciprocal(reducedRatio);
    inverseRatio = _mm_xor_ps(inverseRatio, signMask);

    // Reduce the ratio to the interval [-1, 1] before evaluating the polynomial.
    const __m128 useReciprocal =
        _mm_cmpgt_ps(magnitude, *reinterpret_cast<const __m128*>(hkSse_floatOne));
    sign = _mm_or_ps(sign, halfPi);
    __m128 bias = _mm_and_ps(sign, useReciprocal);
    reducedRatio = _mm_or_ps(_mm_andnot_ps(useReciprocal, reducedRatio),
                             _mm_and_ps(useReciprocal, inverseRatio));

    const __m128 squared = _mm_mul_ps(reducedRatio, reducedRatio);
    const __m128 cubed = _mm_mul_ps(squared, reducedRatio);
    bias = _mm_add_ps(bias, reducedRatio);

    __m128 a = _mm_add_ps(_mm_mul_ps(squared, DAT_142dcaef0), DAT_142dcaf00);
    const __m128 b = _mm_add_ps(squared, DAT_142dcaf10);
    const __m128 d = _mm_add_ps(squared, DAT_142dcaf30);
    const __m128 e = _mm_add_ps(squared, DAT_142dcaf50);
    __m128 bFactor = _mm_add_ps(_mm_mul_ps(b, squared), DAT_142dcaf20);
    const __m128 dFactor = _mm_add_ps(_mm_mul_ps(d, squared), DAT_142dcaf40);
    __m128 eFactor = _mm_add_ps(_mm_mul_ps(e, squared), DAT_142dcaf60);
    a = _mm_mul_ps(cubed, a);
    bFactor = _mm_mul_ps(dFactor, bFactor);
    eFactor = _mm_mul_ps(a, eFactor);
    __m128 z = _mm_add_ps(_mm_mul_ps(bFactor, eFactor), bias);
    z = _mm_andnot_ps(_mm_or_ps(xIsZero, yIsZero), z);

    __m128 wx = _mm_and_ps(xIsNeg, *reinterpret_cast<const __m128*>(hkSse_pi));
    wx = _mm_xor_ps(wx, ySign);

    __m128 wy = _mm_xor_ps(*reinterpret_cast<const __m128*>(hkSse_piOver2), ySign);
    wy = _mm_andnot_ps(yIsZero, wy);

    const __m128 w = _mm_or_ps(_mm_and_ps(xIsZero, wy), _mm_andnot_ps(xIsZero, wx));
    return _mm_add_ps(w, z);
}
}
