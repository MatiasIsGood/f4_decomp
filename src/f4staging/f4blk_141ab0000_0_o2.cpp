// src/f4staging/f4blk_141ab0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141ab06b0
#pragma push_macro("K")
namespace f4m_141ab06b0 {
extern const __declspec(align(16)) double DAT_142dba0d0[2];
extern const __declspec(align(16)) double DAT_142dba070[2];
extern const __declspec(align(16)) double DAT_142db9ec0[2];
extern const __declspec(align(16)) double DAT_142dba080[2];
extern const __declspec(align(16)) double DAT_142dba090[2];
extern const __declspec(align(16)) double DAT_142dba0a0[2];
extern const __declspec(align(16)) double DAT_142dba0b0[2];
extern const __declspec(align(16)) double DAT_142dba0c0[2];
extern const __declspec(align(16)) double DAT_142db9ed0[2];
extern const __declspec(align(16)) double DAT_142db9ee0[2];
extern const __declspec(align(16)) double DAT_142db9ef0[2];
extern const __declspec(align(16)) double DAT_142db9f00[2];
extern const __declspec(align(16)) double DAT_142db9f10[2];
extern const __declspec(align(16)) double DAT_142db9f20[2];
extern const __declspec(align(16)) double DAT_142db9f30[2];
extern const __declspec(align(16)) double DAT_142db9f40[2];
extern const __declspec(align(16)) double DAT_142db9f50[2];
extern const __declspec(align(16)) double DAT_142db9f60[2];
extern const __declspec(align(16)) double DAT_142db9f70[2];
extern const __declspec(align(16)) double DAT_142db9f80[2];

#define K(n) (*(const __m128d *)n)

struct hkSimdDouble64 {
    __m128d m_real;
};

template <typename T> struct hkVector4UtilImpl;

template <> struct hkVector4UtilImpl<double> {
    static void sinCos(const hkSimdDouble64 &r, hkSimdDouble64 &s, hkSimdDouble64 &c);
};

// src: reasoned name, from the constant pools and the class layout
void hkVector4UtilImpl<double>::sinCos(const hkSimdDouble64 &r, hkSimdDouble64 &s, hkSimdDouble64 &c) {
    const __m128d &inX = r.m_real;
    __m128d x = _mm_andnot_pd(K(DAT_142dba0d0), inX);
    __m128d sign_bit_sin = _mm_and_pd(K(DAT_142dba0d0), inX);
    __m128d y = _mm_mul_pd(x, K(DAT_142dba070));

    __m128i one = *(const __m128i *)DAT_142db9ec0;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);
    __m128i emm2 = _mm_cvttpd_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_pd(emm2);

    __m128i emm4 = emm2;
    emm4 = _mm_sub_epi32(emm4, two);
    emm4 = _mm_andnot_si128(emm4, four);
    emm4 = _mm_slli_epi32(emm4, 29);
    emm4 = _mm_move_epi64(emm4);
    emm4 = _mm_shuffle_epi32(emm4, _MM_SHUFFLE(1, 3, 0, 2));
    __m128d sign_bit_cos = _mm_castsi128_pd(emm4);

    __m128i emm0 = _mm_and_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);
    emm0 = _mm_move_epi64(emm0);
    emm0 = _mm_shuffle_epi32(emm0, _MM_SHUFFLE(1, 3, 0, 2));
    sign_bit_sin = _mm_xor_pd(sign_bit_sin, _mm_castsi128_pd(emm0));

    __m128d xmm1 = K(DAT_142dba080);
    __m128d xmm2 = K(DAT_142dba090);
    __m128d xmm3 = K(DAT_142dba0a0);
    xmm1 = _mm_mul_pd(y, xmm1);
    xmm2 = _mm_mul_pd(y, xmm2);
    xmm3 = _mm_mul_pd(y, xmm3);
    x = _mm_add_pd(x, xmm1);
    x = _mm_add_pd(x, xmm2);
    x = _mm_add_pd(x, xmm3);

    __m128d z = _mm_mul_pd(x, x);

    y = K(DAT_142db9f30);
    y = _mm_mul_pd(y, z);
    y = _mm_add_pd(y, K(DAT_142db9f40));
    y = _mm_mul_pd(y, z);
    y = _mm_add_pd(y, K(DAT_142db9f50));
    y = _mm_mul_pd(y, z);
    y = _mm_add_pd(y, K(DAT_142db9f60));
    y = _mm_mul_pd(y, z);
    y = _mm_add_pd(y, K(DAT_142db9f70));
    y = _mm_mul_pd(y, z);
    y = _mm_add_pd(y, K(DAT_142db9f80));
    y = _mm_mul_pd(y, z);
    y = _mm_mul_pd(y, z);
    __m128d tmp = _mm_mul_pd(z, K(DAT_142dba0b0));
    y = _mm_sub_pd(y, tmp);
    y = _mm_add_pd(y, K(DAT_142dba0c0));

    __m128d y2 = K(DAT_142db9ed0);
    y2 = _mm_mul_pd(y2, z);
    y2 = _mm_add_pd(y2, K(DAT_142db9ee0));
    y2 = _mm_mul_pd(y2, z);
    y2 = _mm_add_pd(y2, K(DAT_142db9ef0));
    y2 = _mm_mul_pd(y2, z);
    y2 = _mm_add_pd(y2, K(DAT_142db9f00));
    y2 = _mm_mul_pd(y2, z);
    y2 = _mm_add_pd(y2, K(DAT_142db9f10));
    y2 = _mm_mul_pd(y2, z);
    y2 = _mm_add_pd(y2, K(DAT_142db9f20));
    y2 = _mm_mul_pd(y2, z);
    y2 = _mm_mul_pd(y2, x);
    y2 = _mm_add_pd(y2, x);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());
    emm2 = _mm_shuffle_epi32(emm2, _MM_SHUFFLE(1, 1, 0, 0));
    __m128d poly_mask = _mm_castsi128_pd(emm2);

    __m128d ysin2 = _mm_and_pd(poly_mask, y2);
    __m128d ysin1 = _mm_andnot_pd(poly_mask, y);
    y2 = _mm_sub_pd(y2, ysin2);
    y = _mm_sub_pd(y, ysin1);

    xmm1 = _mm_add_pd(ysin1, ysin2);
    xmm2 = _mm_add_pd(y, y2);

    xmm1 = _mm_min_pd(xmm1, K(DAT_142dba0c0));
    xmm2 = _mm_min_pd(xmm2, K(DAT_142dba0c0));

    s.m_real = _mm_xor_pd(xmm1, sign_bit_sin);
    c.m_real = _mm_xor_pd(xmm2, sign_bit_cos);
}
}   // namespace f4m_141ab06b0
#pragma pop_macro("K")

// @f4 0x141ab0a60
namespace f4m_141ab0a60 {
// src: PC_PDB_2019 0x141ab0a60

__declspec(align(32)) struct hkVector4d {
    bool allEqual3(const hkVector4d& arOther, __m128d eps) const
    {
        hkVector4d diff;
        diff.zw = _mm_sub_pd(zw, arOther.zw);
        diff.xy = _mm_sub_pd(xy, arOther.xy);
        diff.zw = _mm_castsi128_pd(_mm_srli_epi64(_mm_slli_epi64(_mm_castpd_si128(diff.zw), 1), 1));
        diff.xy = _mm_castsi128_pd(_mm_srli_epi64(_mm_slli_epi64(_mm_castpd_si128(diff.xy), 1), 1));
        int m1 = _mm_movemask_pd(_mm_cmple_pd(diff.zw, eps));
        int m0 = _mm_movemask_pd(_mm_cmple_pd(diff.xy, eps));
        return (((m1 << 2) | m0) & 7) == 7;
    }

    __m128d xy;
    __m128d zw;
};

// src: PC_PDB_2019 0x141ab0a60
class hkMatrix3d {
public:
    bool isApproximatelyEqual(const hkMatrix3d& arOther, double adEpsilon) const;

    hkVector4d col0;
    hkVector4d col1;
    hkVector4d col2;
};

// src: PC_PDB_2019 0x141ab0a60
bool hkMatrix3d::isApproximatelyEqual(const hkMatrix3d& arOther, double adEpsilon) const
{
    __m128d eps = _mm_load1_pd(&adEpsilon);
    if (col0.allEqual3(arOther.col0, eps) &&
        col1.allEqual3(arOther.col1, eps) &&
        col2.allEqual3(arOther.col2, eps)) {
        return true;
    }
    return false;
}
}   // namespace f4m_141ab0a60

// @f4 0x141ab0b70
namespace f4m_141ab0b70 {
// src: PC_PDB_2019 0x141ab0b70
// Havok/Common/Base/Math/Matrix/hkMatrix3d.cpp

struct __declspec(align(32)) hkQuadDouble64
{
	__m128d xy;
	__m128d zw;
};

class hkSimdDouble64
{
public:
	__m128d m_real;
};

class hkVector4d
{
public:
	hkQuadDouble64 m_quad;
};

class hkMatrix3d
{
public:
	bool isApproximatelyEqualSimd(const hkMatrix3d& t, const hkSimdDouble64& sZ) const;

	hkVector4d m_col0;
	hkVector4d m_col1;
	hkVector4d m_col2;
};

static __forceinline __m128d hkAbsDouble(__m128d v)
{
	return _mm_castsi128_pd(_mm_srli_epi64(_mm_slli_epi64(_mm_castpd_si128(v), 1), 1));
}

bool hkMatrix3d::isApproximatelyEqualSimd(const hkMatrix3d& t, const hkSimdDouble64& sZ) const
{
	hkVector4d d0;
	hkVector4d d1;
	hkVector4d d2;
	d0.m_quad.xy = hkAbsDouble(_mm_sub_pd(t.m_col0.m_quad.xy, m_col0.m_quad.xy));
	d0.m_quad.zw = hkAbsDouble(_mm_sub_pd(t.m_col0.m_quad.zw, m_col0.m_quad.zw));
	d1.m_quad.xy = hkAbsDouble(_mm_sub_pd(t.m_col1.m_quad.xy, m_col1.m_quad.xy));
	d1.m_quad.zw = hkAbsDouble(_mm_sub_pd(t.m_col1.m_quad.zw, m_col1.m_quad.zw));
	d2.m_quad.xy = hkAbsDouble(_mm_sub_pd(t.m_col2.m_quad.xy, m_col2.m_quad.xy));
	d2.m_quad.zw = hkAbsDouble(_mm_sub_pd(t.m_col2.m_quad.zw, m_col2.m_quad.zw));

	hkVector4d maxDiff;
	maxDiff.m_quad.xy = _mm_max_pd(_mm_max_pd(d0.m_quad.xy, d1.m_quad.xy), d2.m_quad.xy);
	maxDiff.m_quad.zw = _mm_max_pd(_mm_max_pd(d0.m_quad.zw, d1.m_quad.zw), d2.m_quad.zw);

	const int maskXY = _mm_movemask_pd(_mm_cmple_pd(maxDiff.m_quad.xy, sZ.m_real));
	const int maskZW = _mm_movemask_pd(_mm_cmple_pd(maxDiff.m_quad.zw, sZ.m_real));
	return ((maskXY | (maskZW << 2)) & 7) == 7;
}
}   // namespace f4m_141ab0b70

// @f4 0x141ab0c40
namespace f4m_141ab0c40 {
// src: PC_PDB_2019 0x141ab0c40
bool FUN_141ab0c40(const hkMatrix3d& matrix, double tolerance)
{
    hkMatrix3d transposed;
    transposed._setTranspose(matrix);
    return matrix.isApproximatelyEqual(transposed, tolerance);
}
}   // namespace f4m_141ab0c40
