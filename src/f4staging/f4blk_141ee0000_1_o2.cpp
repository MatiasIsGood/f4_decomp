// src/f4staging/f4blk_141ee0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ee16b0
namespace f4m_141ee16b0 {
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

// src: PC_PDB_2019 0x141ee16b0
__m128 quadCos_141ee16b0(const __m128& inX) {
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
}   // namespace f4m_141ee16b0

// @f4 0x141ee17e0
namespace f4m_141ee17e0 {
extern const __m128 DAT_142db9e80;  // 1.0 splat
extern const __m128 DAT_142db9eb0;  // 0.5 splat
extern const __m128 DAT_142db9e00;  // sign mask
extern const __m128 DAT_142db9e30;  // pi / 2 splat
extern const __m128 DAT_142e9f3d0;  // linear limit
extern const __m128 DAT_142e9f3e0;  // polynomial coefficients, highest first
extern const __m128 DAT_142e9f3f0;
extern const __m128 DAT_142e9f400;
extern const __m128 DAT_142e9f410;
extern const __m128 DAT_142e9f420;

static inline __m128 Select(__m128 aMask, __m128 aTrue, __m128 aFalse)
{
	return _mm_or_ps(_mm_and_ps(aMask, aTrue), _mm_andnot_ps(aMask, aFalse));
}

// Four-wide arcsine: polynomial on [0, 0.5], half-angle identity above, identity near zero.
__m128 FUN_141ee17e0(const __m128& xx)
{
	const __m128 one = DAT_142db9e80;
	const __m128 x = _mm_min_ps(one, _mm_andnot_ps(DAT_142db9e00, xx));
	const __m128 half = DAT_142db9eb0;
	const __m128 sign = _mm_and_ps(xx, DAT_142db9e00);
	const __m128 isLinear = _mm_cmplt_ps(x, DAT_142e9f3d0);
	const __m128 z = _mm_mul_ps(_mm_sub_ps(one, x), half);
	const __m128 isLarge = _mm_cmplt_ps(half, x);
	const __m128 s = Select(isLarge, _mm_sqrt_ps(z), x);
	const __m128 z2 = Select(isLarge, z, _mm_mul_ps(x, x));
	__m128 poly = _mm_mul_ps(DAT_142e9f3e0, z2);
	poly = _mm_mul_ps(_mm_add_ps(poly, DAT_142e9f3f0), z2);
	poly = _mm_mul_ps(_mm_add_ps(poly, DAT_142e9f400), z2);
	poly = _mm_mul_ps(_mm_add_ps(poly, DAT_142e9f410), z2);
	poly = _mm_mul_ps(_mm_add_ps(poly, DAT_142e9f420), z2);
	const __m128 r = _mm_add_ps(_mm_mul_ps(poly, s), s);
	const __m128 result = Select(isLarge, _mm_sub_ps(DAT_142db9e30, _mm_add_ps(r, r)), r);
	return _mm_xor_ps(_mm_or_ps(_mm_andnot_ps(isLinear, result), _mm_and_ps(isLinear, x)), sign);
}
}   // namespace f4m_141ee17e0

// @f4 0x141ee18e0
namespace f4m_141ee18e0 {
extern "C" const __m128 DAT_142db9e00;
extern "C" const __m128 DAT_142db9e30;
extern "C" const __m128 DAT_142db9e80;
extern "C" const __m128 DAT_142db9eb0;
extern "C" const __m128 DAT_142e9f3d0;
extern "C" const __m128 DAT_142e9f3e0;
extern "C" const __m128 DAT_142e9f3f0;
extern "C" const __m128 DAT_142e9f400;
extern "C" const __m128 DAT_142e9f410;
extern "C" const __m128 DAT_142e9f420;

namespace hkMath {

// src: PC_PDB_2019 0x141ee18e0
__m128 quadAcos_141ee18e0(__m128 xx) {
    __m128 absx = _mm_andnot_ps(DAT_142db9e00, xx);
    __m128 sign = _mm_and_ps(xx, DAT_142db9e00);
    __m128 one = DAT_142db9e80;
    absx = _mm_min_ps(one, absx);

    __m128 smallMask = _mm_cmplt_ps(absx, DAT_142e9f3d0);
    __m128 half = DAT_142db9eb0;
    __m128 t = _mm_mul_ps(_mm_sub_ps(one, absx), half);
    __m128 largeMask = _mm_cmplt_ps(half, absx);
    __m128 s = _mm_sqrt_ps(t);

    __m128 u = _mm_or_ps(_mm_and_ps(s, largeMask), _mm_andnot_ps(largeMask, absx));
    __m128 z = _mm_or_ps(_mm_andnot_ps(largeMask, _mm_mul_ps(absx, absx)), _mm_and_ps(largeMask, t));

    __m128 p = _mm_mul_ps(z, DAT_142e9f3e0);
    p = _mm_add_ps(p, DAT_142e9f3f0);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, DAT_142e9f400);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, DAT_142e9f410);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, DAT_142e9f420);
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
}   // namespace f4m_141ee18e0

// @f4 0x141ee1a00
namespace f4m_141ee1a00 {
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

__forceinline __m128 quadCosInl_141ee1a00(const __m128& inX) {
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

// src: PC_PDB_2019 0x141ee1a00
namespace hkMath {
float cos_141ee1a00(float r) {
    __m128 rr = _mm_load_ss(&r);
    return _mm_cvtss_f32(hkMath::quadCosInl_141ee1a00(rr));
}

}  // namespace hkMath
}   // namespace f4m_141ee1a00

// @f4 0x141ee1b40
namespace f4m_141ee1b40 {
// src: PC_PDB_2019 0x14187a520

extern "C" {
extern const __m128 DAT_142db9e00;   // 0x80000000 in every lane (sign mask)
extern const __m128 DAT_142db9e30;   // pi/2 in every lane
extern const __m128 DAT_142db9e80;   // 1.0f in every lane
extern const __m128 DAT_142db9eb0;   // 0.5f in every lane
extern const __m128 DAT_142e9f3d0;   // linearLimit: below it FUN_141ee1b40(x) == pi/2 - x
extern const __m128 DAT_142e9f3e0;   // coeff4
extern const __m128 DAT_142e9f3f0;   // coeff3
extern const __m128 DAT_142e9f400;   // coeff2
extern const __m128 DAT_142e9f410;   // coeff1
extern const __m128 DAT_142e9f420;   // coeff0
}

namespace hkMath {
__m128 FUN_141ee1b40(float r)
{
    __m128 v = _mm_load_ss(&r);                             // the unit homes the float
    __m128 mag = _mm_andnot_ps(DAT_142db9e00, v);              // |r|
    __m128 sign = _mm_and_ps(DAT_142db9e00, v);                // sign bits kept for the end
    __m128 x = _mm_min_ps(DAT_142db9e80, mag);                 // clamp magnitude to 1

    __m128 oneMinusX = _mm_sub_ps(DAT_142db9e80, x);
    __m128 linear = _mm_cmplt_ps(x, DAT_142e9f3d0);            // x inside the linear region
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
    __m128 p = poly5(red, &DAT_142e9f3e0);

    __m128 s = _mm_add_ps(_mm_mul_ps(p, arg), arg);            // arg * (1 + p)
    __m128 wide = _mm_sub_ps(DAT_142db9e30, _mm_add_ps(s, s)); // pi/2 - 2s

    __m128 asin = _mm_or_ps(_mm_and_ps(wide, big), _mm_andnot_ps(big, s));
    asin = _mm_or_ps(_mm_andnot_ps(linear, asin), _mm_and_ps(x, linear));
    asin = _mm_xor_ps(asin, sign);

    return _mm_sub_ps(DAT_142db9e30, asin);                    // FUN_141ee1b40 = pi/2 - asin
}
} // namespace hkMath
}   // namespace f4m_141ee1b40

// @f4 0x141ee1c60
namespace f4m_141ee1c60 {
// src: PC_PDB_2019 0x141ee1c60 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

enum hkbNodeType {};

class hkbNode
{
public:
    hkbNode(hkbNodeType);
    virtual ~hkbNode();
    uint8_t pad08[0x48];
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkbNodeType c0) : hkbNode(c0), unk50((uint8_t)0x1) {}

    uint8_t unk50;   // 50
    uint8_t pad51[0x7];
};

struct hkArray_hkbHandIkModifier_Hand_hkContainerHeapAl_9fe8
{
    hkArray_hkbHandIkModifier_Hand_hkContainerHeapAl_9fe8() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkEnum_enum_hkbBlendCurveUtils_BlendCurve_signed_8c21
{
    hkEnum_enum_hkbBlendCurveUtils_BlendCurve_signed_8c21() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x7];
};

struct hkArray_hkbHandIkModifier_InternalHandData_hkCon_de72
{
    hkArray_hkbHandIkModifier_InternalHandData_hkCon_de72() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

class hkbHandIkModifier : public hkbModifier
{
public:
    hkbHandIkModifier();

    hkArray_hkbHandIkModifier_Hand_hkContainerHeapAl_9fe8 m_hands;   // 58 hkArray<hkbHandIkModifier::Hand,hkContainerHeapAllocator>
    hkEnum_enum_hkbBlendCurveUtils_BlendCurve_signed_8c21 m_fadeInOutCurve;   // 68 hkEnum<enum hkbBlendCurveUtils::BlendCurve,signed char>
    hkArray_hkbHandIkModifier_InternalHandData_hkCon_de72 m_internalHandData;   // 70 hkArray<hkbHandIkModifier::InternalHandData,hkContainerHeapAllocator>
};

hkbHandIkModifier::hkbHandIkModifier()
    : hkbModifier((hkbNodeType)0x67), m_hands(), m_fadeInOutCurve(), m_internalHandData()
{
}
}   // namespace f4m_141ee1c60

// @f4 0x141ee1f40
namespace f4m_141ee1f40 {
class hkLocalFrame;
class hkbCharacter;
class hkbContext;

class hkbHandle : public hkReferencedObject {
public:
  const hkLocalFrame *m_frame;
  hkReferencedObject *m_rigidBody;
  hkbCharacter *m_character;
  short m_animationBoneIndex;
  __forceinline hkbHandle() : m_rigidBody(0) {}
  __forceinline ~hkbHandle() throw() {}
  __forceinline void clear() {
    m_frame = 0;
    if ((&m_rigidBody)[0]) (&m_rigidBody)[0]->removeReference();
    m_rigidBody = 0;
    m_character = 0;
    m_animationBoneIndex = -1;
  }
};

extern bool FUN_14198bc80(const hkbContext &context, const char *localFrameName, hkbHandle &handleOut) throw();

class hkbHandIkModifier {
public:
  struct Hand {
    char m_pad[0x58];
    hkStringPtr m_localFrameName;
  };
  struct InternalHandData {
    char m_pad[0x30];
    hkbHandle m_localFrameHandle;
    char m_rest[0x20];
    __forceinline InternalHandData() {}
    __forceinline ~InternalHandData() throw() {
      if (m_localFrameHandle.m_rigidBody) m_localFrameHandle.m_rigidBody->removeReference();
      m_localFrameHandle.m_rigidBody = 0;
    }
  };
  char m_base[0x50];
  hkArray<Hand> m_hands;
  char m_pad2[0x70 - 0x68];
  hkArray<InternalHandData> m_internalHandData;

  virtual void activate(const hkbContext &context);
};

// src: PC_PDB_2019 0x141ee1f40
void hkbHandIkModifier::activate(const hkbContext &context) {
  m_internalHandData.setSize(m_hands.getSize());
  hkString::memSet4(m_internalHandData.begin(), 0, (int)(sizeof(InternalHandData) * m_hands.getSize() / 4));
  const int n = m_hands.getSize();
  for (int i = 0; i < n; i++) {
    m_internalHandData[i].m_localFrameHandle.clear();
    FUN_14198bc80(context, m_hands[i].m_localFrameName.cString(), m_internalHandData[i].m_localFrameHandle);
  }
}
}   // namespace f4m_141ee1f40
