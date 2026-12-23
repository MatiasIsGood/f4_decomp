// src/f4staging/f4blk_141870000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x14187a090
namespace f4m_14187a090 {
extern "C" __declspec(align(16)) const float DAT_142db9da0[4];
extern "C" const __m128 DAT_142db9db0;
extern "C" const __m128 DAT_142db9dc0;
extern "C" __declspec(align(16)) const float DAT_142db9dd0[4];
extern "C" const __m128 DAT_142db9de0;
extern "C" const __m128 DAT_142db9df0;
extern "C" const __m128 DAT_142db9e00;
extern "C" const __m128 DAT_142db9e40;
extern "C" const __m128 DAT_142db9e50;
extern "C" const __m128 DAT_142db9e60;
extern "C" const __m128 DAT_142db9e70;
extern "C" const __m128 DAT_142db9e80;
extern "C" __declspec(align(16)) const float DAT_142db9eb0[4];
extern "C" const __m128i DAT_142db9ec0;

namespace hkMath {

// src: PC_PDB_2019 0x14187a090
__m128 quadCos_14187a090(const __m128& inX) {
    __m128 x = _mm_andnot_ps(DAT_142db9e00, inX);
    __m128 y = _mm_mul_ps(x, DAT_142db9e40);

    __m128i one = DAT_142db9ec0;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    emm2 = _mm_sub_epi32(emm2, two);

    __m128i emm0 = _mm_andnot_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);

    __m128 xmm1 = _mm_mul_ps(y, DAT_142db9e50);
    __m128 xmm2 = _mm_mul_ps(y, DAT_142db9e60);
    __m128 xmm3 = _mm_mul_ps(y, DAT_142db9e70);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = _mm_load_ps(DAT_142db9dd0);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, DAT_142db9de0);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, DAT_142db9df0);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = _mm_mul_ps(_mm_load_ps(DAT_142db9eb0), z);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, DAT_142db9e80);

    __m128 y2 = _mm_load_ps(DAT_142db9da0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, DAT_142db9db0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, DAT_142db9dc0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    xmm3 = poly_mask;
    y2 = _mm_and_ps(xmm3, y2);
    y1 = _mm_andnot_ps(xmm3, y1);
    y1 = _mm_or_ps(y2, y1);

    y1 = _mm_min_ps(y1, DAT_142db9e80);
    y1 = _mm_xor_ps(y1, sign_bit);
    return y1;
}

}  // namespace hkMath
}   // namespace f4m_14187a090

// @f4 0x14187a1c0
namespace f4m_14187a1c0 {
// src: FUN_14187a1c0 (248 B, weak-key family 6068755f4a10a7ec, 5 open members; members differ only in the
// six polynomial constants, which sit in one 96-byte table per function).
//
// A four-lane evaluation: clamp the input against a shared limit, pick between the delta and the squared
// term with two comparison masks, evaluate a degree-six polynomial in Horner form, blend against sqrt, and
// put the sign lanes back.

extern "C"
{
    extern const __m128 DAT_142db9e00;   // sign mask
    extern const __m128 DAT_142db9e30;   // offset added after the polynomial
    extern const __m128 DAT_142db9e80;   // clamp limit
    extern const __m128 DAT_142db9eb0;   // delta scale

    extern const __m128 DAT_142dcc4e0;   // c0, the first threshold
    extern const __m128 DAT_142dcc4f0;   // c1
    extern const __m128 DAT_142dcc500;   // c2
    extern const __m128 DAT_142dcc510;   // c3
    extern const __m128 DAT_142dcc520;   // c4
    extern const __m128 DAT_142dcc530;   // c5
}

extern "C" __m128 FUN_14187a1c0(const __m128* apIn)
{
    const __m128 vSign = _mm_and_ps(*apIn, DAT_142db9e00);
    const __m128 vClamped = _mm_min_ps(DAT_142db9e80, _mm_andnot_ps(DAT_142db9e00, *apIn));
    const __m128 vBelow = _mm_cmplt_ps(vClamped, DAT_142dcc4e0);
    const __m128 vDelta = _mm_mul_ps(_mm_sub_ps(DAT_142db9e80, vClamped), DAT_142db9eb0);
    const __m128 vOver = _mm_cmplt_ps(DAT_142db9eb0, vClamped);
    const __m128 vRoot = _mm_or_ps(_mm_and_ps(_mm_sqrt_ps(vDelta), vOver),
                                   _mm_andnot_ps(vOver, vClamped));
    const __m128 vTerm = _mm_or_ps(_mm_and_ps(vOver, vDelta),
                                   _mm_andnot_ps(vOver, _mm_mul_ps(vClamped, vClamped)));

    __m128 vPoly = _mm_mul_ps(DAT_142dcc4f0, vTerm);
    vPoly = _mm_add_ps(vPoly, DAT_142dcc500);
    vPoly = _mm_mul_ps(vPoly, vTerm);
    vPoly = _mm_add_ps(vPoly, DAT_142dcc510);
    vPoly = _mm_mul_ps(vPoly, vTerm);
    vPoly = _mm_add_ps(vPoly, DAT_142dcc520);
    vPoly = _mm_mul_ps(vPoly, vTerm);
    vPoly = _mm_add_ps(vPoly, DAT_142dcc530);
    vPoly = _mm_mul_ps(vPoly, vTerm);

    vPoly = _mm_mul_ps(vPoly, vRoot);
    vPoly = _mm_add_ps(vPoly, vRoot);

    const __m128 vBlended = _mm_or_ps(_mm_and_ps(vOver, _mm_sub_ps(DAT_142db9e30, _mm_add_ps(vPoly, vPoly))),
                                      _mm_andnot_ps(vOver, vPoly));
    const __m128 vResult = _mm_or_ps(_mm_and_ps(vBelow, vClamped),
                                     _mm_andnot_ps(vBelow, vBlended));

    return _mm_xor_ps(vResult, vSign);
}
}   // namespace f4m_14187a1c0

// @f4 0x14187a2c0
namespace f4m_14187a2c0 {
extern "C" const __m128 DAT_142db9e00;
extern "C" const __m128 DAT_142db9e30;
extern "C" const __m128 DAT_142db9e80;
extern "C" const __m128 DAT_142db9eb0;
extern "C" const __m128 DAT_142dcc4e0;
extern "C" const __m128 DAT_142dcc4f0;
extern "C" const __m128 DAT_142dcc500;
extern "C" const __m128 DAT_142dcc510;
extern "C" const __m128 DAT_142dcc520;
extern "C" const __m128 DAT_142dcc530;

namespace hkMath {

// src: PC_PDB_2019 0x14187a2c0
__m128 quadAcos_14187a2c0(__m128 xx) {
    __m128 absx = _mm_andnot_ps(DAT_142db9e00, xx);
    __m128 sign = _mm_and_ps(xx, DAT_142db9e00);
    __m128 one = DAT_142db9e80;
    absx = _mm_min_ps(one, absx);

    __m128 smallMask = _mm_cmplt_ps(absx, DAT_142dcc4e0);
    __m128 half = DAT_142db9eb0;
    __m128 t = _mm_mul_ps(_mm_sub_ps(one, absx), half);
    __m128 largeMask = _mm_cmplt_ps(half, absx);
    __m128 s = _mm_sqrt_ps(t);

    __m128 u = _mm_or_ps(_mm_and_ps(s, largeMask), _mm_andnot_ps(largeMask, absx));
    __m128 z = _mm_or_ps(_mm_andnot_ps(largeMask, _mm_mul_ps(absx, absx)), _mm_and_ps(largeMask, t));

    __m128 p = _mm_mul_ps(z, DAT_142dcc4f0);
    p = _mm_add_ps(p, DAT_142dcc500);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, DAT_142dcc510);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, DAT_142dcc520);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, DAT_142dcc530);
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
}   // namespace f4m_14187a2c0

// @f4 0x14187a3e0
namespace f4m_14187a3e0 {
extern "C" const __m128 DAT_142db9da0;
extern "C" const __m128 DAT_142db9db0;
extern "C" const __m128 DAT_142db9dc0;
extern "C" const __m128 DAT_142db9dd0;
extern "C" const __m128 DAT_142db9de0;
extern "C" const __m128 DAT_142db9df0;
extern "C" const __m128 DAT_142db9e00;
extern "C" const __m128 DAT_142db9e40;
extern "C" const __m128 DAT_142db9e50;
extern "C" const __m128 DAT_142db9e60;
extern "C" const __m128 DAT_142db9e70;
extern "C" const __m128 DAT_142db9e80;
extern "C" const __m128 DAT_142db9eb0;
extern "C" const __m128i DAT_142db9ec0;

namespace hkMath {

__forceinline __m128 quadCosInl_14187a3e0(const __m128& inX) {
    __m128 x = _mm_andnot_ps(DAT_142db9e00, inX);
    __m128 y = _mm_mul_ps(x, DAT_142db9e40);

    __m128i one = DAT_142db9ec0;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    emm2 = _mm_sub_epi32(emm2, two);

    __m128i emm0 = _mm_andnot_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);

    __m128 xmm1 = _mm_mul_ps(y, DAT_142db9e50);
    __m128 xmm2 = _mm_mul_ps(y, DAT_142db9e60);
    __m128 xmm3 = _mm_mul_ps(y, DAT_142db9e70);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = DAT_142db9dd0;
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, DAT_142db9de0);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, DAT_142db9df0);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = _mm_mul_ps(z, DAT_142db9eb0);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, DAT_142db9e80);

    __m128 y2 = DAT_142db9da0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, DAT_142db9db0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, DAT_142db9dc0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    xmm3 = poly_mask;
    y2 = _mm_and_ps(xmm3, y2);
    y1 = _mm_andnot_ps(xmm3, y1);
    y1 = _mm_or_ps(y2, y1);

    y1 = _mm_min_ps(y1, DAT_142db9e80);
    y1 = _mm_xor_ps(y1, sign_bit);
    return y1;
}

}  // namespace hkMath

// src: PC_PDB_2019 0x14187a3e0
namespace hkMath {
float cos_14187a3e0(float r) {
    __m128 rr = _mm_load_ss(&r);
    return _mm_cvtss_f32(hkMath::quadCosInl_14187a3e0(rr));
}

}  // namespace hkMath
}   // namespace f4m_14187a3e0

// @f4 0x14187a520
namespace f4m_14187a520 {
// src: PC_PDB_2019 0x14187a520

extern "C" {
extern const __m128 DAT_142db9e00;   // 0x80000000 in every lane (sign mask)
extern const __m128 DAT_142db9e30;   // pi/2 in every lane
extern const __m128 DAT_142db9e80;   // 1.0f in every lane
extern const __m128 DAT_142db9eb0;   // 0.5f in every lane
extern const __m128 DAT_142dcc4e0;   // linearLimit: below it acos(x) == pi/2 - x
extern const __m128 DAT_142dcc4f0;   // coeff4
extern const __m128 DAT_142dcc500;   // coeff3
extern const __m128 DAT_142dcc510;   // coeff2
extern const __m128 DAT_142dcc520;   // coeff1
extern const __m128 DAT_142dcc530;   // coeff0
}

namespace hkMath {
__m128 acos(float r)
{
    __m128 v = _mm_load_ss(&r);                             // the unit homes the float
    __m128 mag = _mm_andnot_ps(DAT_142db9e00, v);              // |r|
    __m128 sign = _mm_and_ps(DAT_142db9e00, v);                // sign bits kept for the end
    __m128 x = _mm_min_ps(DAT_142db9e80, mag);                 // clamp magnitude to 1

    __m128 oneMinusX = _mm_sub_ps(DAT_142db9e80, x);
    __m128 linear = _mm_cmplt_ps(x, DAT_142dcc4e0);            // x inside the linear region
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
    __m128 p = poly5(red, &DAT_142dcc4f0);

    __m128 s = _mm_add_ps(_mm_mul_ps(p, arg), arg);            // arg * (1 + p)
    __m128 wide = _mm_sub_ps(DAT_142db9e30, _mm_add_ps(s, s)); // pi/2 - 2s

    __m128 asin = _mm_or_ps(_mm_and_ps(wide, big), _mm_andnot_ps(big, s));
    asin = _mm_or_ps(_mm_andnot_ps(linear, asin), _mm_and_ps(x, linear));
    asin = _mm_xor_ps(asin, sign);

    return _mm_sub_ps(DAT_142db9e30, asin);                    // acos = pi/2 - asin
}
} // namespace hkMath
}   // namespace f4m_14187a520

// @f4 0x14187a640
namespace f4m_14187a640 {
// src: PC_PDB_2019 0x14187a640
struct Rec_14187a640 {
    void* volatile vptr;
    volatile uint32_t capacityAndFlags;
    volatile uint32_t unk0c;
    volatile uint64_t data;
    volatile uint32_t size;
    volatile uint32_t flags1c;
    volatile unsigned char isSetUp;
};

extern unsigned char DAT_142dcc570[];

Rec_14187a640* FUN_14187a640(Rec_14187a640* self)
{
    self->capacityAndFlags = 0xffff0001;
    self->vptr = DAT_142dcc570;
    self->flags1c = 0x80000000;
    self->data = 0;
    self->size = 0;
    self->isSetUp = 0;
    return self;
}
}   // namespace f4m_14187a640
