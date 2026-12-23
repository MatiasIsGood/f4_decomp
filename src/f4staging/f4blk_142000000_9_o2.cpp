// src/f4staging/f4blk_142000000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1420090e0
namespace f4m_1420090e0 {
extern "C" const __m128 DAT_142db9e00;
extern "C" const __m128 DAT_142db9e30;
extern "C" const __m128 DAT_142db9e80;
extern "C" const __m128 DAT_142db9eb0;
extern "C" const __m128 DAT_142eac5c0;
extern "C" const __m128 DAT_142eac5d0;
extern "C" const __m128 DAT_142eac5e0;
extern "C" const __m128 DAT_142eac5f0;
extern "C" const __m128 DAT_142eac600;
extern "C" const __m128 DAT_142eac610;

namespace hkMath {

// src: PC_PDB_2019 0x1420090e0
__m128 quadAcos_1420090e0(__m128 xx) {
    __m128 absx = _mm_andnot_ps(DAT_142db9e00, xx);
    __m128 sign = _mm_and_ps(xx, DAT_142db9e00);
    __m128 one = DAT_142db9e80;
    absx = _mm_min_ps(one, absx);

    __m128 smallMask = _mm_cmplt_ps(absx, DAT_142eac5c0);
    __m128 half = DAT_142db9eb0;
    __m128 t = _mm_mul_ps(_mm_sub_ps(one, absx), half);
    __m128 largeMask = _mm_cmplt_ps(half, absx);
    __m128 s = _mm_sqrt_ps(t);

    __m128 u = _mm_or_ps(_mm_and_ps(s, largeMask), _mm_andnot_ps(largeMask, absx));
    __m128 z = _mm_or_ps(_mm_andnot_ps(largeMask, _mm_mul_ps(absx, absx)), _mm_and_ps(largeMask, t));

    __m128 p = _mm_mul_ps(z, DAT_142eac5d0);
    p = _mm_add_ps(p, DAT_142eac5e0);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, DAT_142eac5f0);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, DAT_142eac600);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, DAT_142eac610);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(_mm_mul_ps(p, u), u);

    __m128 halfPi = DAT_142db9e30;
    __m128 resLarge = _mm_sub_ps(halfPi, _mm_add_ps(p, p));
    __m128 asinAbs = _mm_or_ps(_mm_and_ps(resLarge, largeMask), _mm_andnot_ps(largeMask, p));
    asinAbs = _mm_or_ps(_mm_andnot_ps(smallMask, asinAbs), _mm_and_ps(smallMask, absx));
    __m128 asinVal = _mm_xor_ps(asinAbs, sign);
    return _mm_sub_ps(halfPi, asinVal);
}

}  // namespace hkMath
}   // namespace f4m_1420090e0

// @f4 0x142009200
namespace f4m_142009200 {
// src: PC_PDB_2019 0x14187a520

extern "C" {
extern const __m128 DAT_142db9e00;   // 0x80000000 in every lane (sign mask)
extern const __m128 DAT_142db9e30;   // pi/2 in every lane
extern const __m128 DAT_142db9e80;   // 1.0f in every lane
extern const __m128 DAT_142db9eb0;   // 0.5f in every lane
extern const __m128 DAT_142eac5c0;   // linearLimit: below it FUN_142009200(x) == pi/2 - x
extern const __m128 DAT_142eac5d0;   // coeff4
extern const __m128 DAT_142eac5e0;   // coeff3
extern const __m128 DAT_142eac5f0;   // coeff2
extern const __m128 DAT_142eac600;   // coeff1
extern const __m128 DAT_142eac610;   // coeff0
}

namespace hkMath {
__m128 FUN_142009200(float r)
{
    __m128 v = _mm_load_ss(&r);                             // the unit homes the float
    __m128 mag = _mm_andnot_ps(DAT_142db9e00, v);              // |r|
    __m128 sign = _mm_and_ps(DAT_142db9e00, v);                // sign bits kept for the end
    __m128 x = _mm_min_ps(DAT_142db9e80, mag);                 // clamp magnitude to 1

    __m128 oneMinusX = _mm_sub_ps(DAT_142db9e80, x);
    __m128 linear = _mm_cmplt_ps(x, DAT_142eac5c0);            // x inside the linear region
    __m128 t = _mm_mul_ps(oneMinusX, DAT_142db9eb0);           // (1 - x) / 2
    __m128 big = _mm_cmplt_ps(DAT_142db9eb0, x);               // x > 0.5: halve the angle

    __m128 root = _mm_sqrt_ps(t);
    __m128 arg = _mm_or_ps(_mm_and_ps(root, big), _mm_andnot_ps(big, x));
    __m128 red = _mm_or_ps(_mm_andnot_ps(big, _mm_mul_ps(x, x)), _mm_and_ps(t, big));

    auto poly5 = [](__m128 v, const __m128* c) {                // by value: the callee copies v
        __m128 p = _mm_mul_ps(v, c[0]);
        p = _mm_add_ps(p, c[1]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[2]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[3]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[4]);
        return _mm_mul_ps(p, v);
    };
    __m128 p = poly5(red, &DAT_142eac5d0);

    __m128 s = _mm_add_ps(_mm_mul_ps(p, arg), arg);            // arg * (1 + p)
    __m128 wide = _mm_sub_ps(DAT_142db9e30, _mm_add_ps(s, s)); // pi/2 - 2s

    __m128 asin = _mm_or_ps(_mm_and_ps(wide, big), _mm_andnot_ps(big, s));
    asin = _mm_or_ps(_mm_andnot_ps(linear, asin), _mm_and_ps(x, linear));
    asin = _mm_xor_ps(asin, sign);

    return _mm_sub_ps(DAT_142db9e30, asin);                    // FUN_142009200 = pi/2 - asin
}
} // namespace hkMath
}   // namespace f4m_142009200
