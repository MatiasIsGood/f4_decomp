// src/f4staging/f4blk_141a90000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141a96030
namespace f4m_141a96030 {
// src: PC_PDB_2019 0x141a96030

// A quaternion stored as four doubles, aligned for SIMD access.
struct __declspec(align(32)) hkQuaterniond
{
    double m_quad[4];
};

struct hkVector4d
{
    double m_quad[4];
};

struct hkSimdDouble64
{
    double m_real;
};

struct hkRotationd
{
    double m_matrix[9];
};

// Builds a quaternion from an axis and an angle, then installs it as the rotation.
void FUN_141aad000(hkQuaterniond* q, const hkVector4d* axis, const hkSimdDouble64* angle);
void FUN_141a95ec0(hkRotationd* self, const hkQuaterniond* q);

void FUN_141a96030(hkRotationd* self, const hkVector4d* axis, const hkSimdDouble64* angle)
{
    hkQuaterniond q;
    FUN_141aad000(&q, axis, angle);
    FUN_141a95ec0(self, &q);
}
}   // namespace f4m_141a96030

// @f4 0x141a96220
namespace f4m_141a96220 {
struct Object_141a96220;

extern double DAT_142e03200;

bool FUN_141a96070(Object_141a96220* object, double tolerance);
bool FUN_141ab1ff0(Object_141a96220* object);

bool FUN_141a96220(Object_141a96220* object)
{
    return FUN_141a96070(object, DAT_142e03200) && FUN_141ab1ff0(object);
}
}   // namespace f4m_141a96220

// @f4 0x141a96580
namespace f4m_141a96580 {
// src: PC_PDB_2019 0x141a96580

// The double-precision vector pair and its tolerance are not in the shared headers; only the 32-byte
// vector shape this comparison loads is declared here.
struct __declspec(align(32)) hkQuadDouble64
{
    __m128d m_real[2];
};

struct hkSimdDouble64
{
    __m128d m_real;
};

unsigned int FUN_141a96580(const hkQuadDouble64* self, const hkQuadDouble64* other,
                           const hkSimdDouble64* epsilon)
{
    hkQuadDouble64 diff;
    diff.m_real[1] = _mm_sub_pd(self->m_real[1], other->m_real[1]);
    diff.m_real[0] = _mm_sub_pd(self->m_real[0], other->m_real[0]);

    __m128d hi = _mm_castsi128_pd(_mm_srli_epi64(_mm_slli_epi64(_mm_castpd_si128(diff.m_real[1]), 1), 1));
    __m128d lo = _mm_castsi128_pd(_mm_srli_epi64(_mm_slli_epi64(_mm_castpd_si128(diff.m_real[0]), 1), 1));
    hi = _mm_cmple_pd(hi, epsilon->m_real);
    lo = _mm_cmple_pd(lo, epsilon->m_real);

    unsigned int loMask = (unsigned int)_mm_movemask_pd(lo);
    unsigned int hiMask = (unsigned int)_mm_movemask_pd(hi);
    unsigned int mask = (hiMask << 2) | loMask;

    return (mask & 7u) == 7u;
}
}   // namespace f4m_141a96580

// @f4 0x141a968a0
namespace f4m_141a968a0 {
// src: PC_PDB_2019 0x141a968a0


struct __declspec(align(16)) hkVector4d_141a968a0 {
    double m_xy[2];
    double m_zw[2];

    __forceinline const double& at(int32_t i) const {
        return (i < 2) ? m_xy[i] : m_zw[i - 2];
    }
};

struct hkRotationd_141a968a0 {
    hkVector4d_141a968a0 m_col[3];

    __forceinline const double& operator()(int32_t r, int32_t c) const {
        return m_col[c].at(r);
    }
};

struct __declspec(align(32)) hkQuaterniond_141a968a0 {
    __m128d m_xy;
    __m128d m_zw;

    void set_141a968a0(const hkRotationd_141a968a0& r);
};

static __forceinline double sqrt_d_141a968a0(double v) {
    return _mm_cvtsd_f64(_mm_sqrt_sd(_mm_setzero_pd(), _mm_load_sd(&v)));
}

void hkQuaterniond_141a968a0::set_141a968a0(const hkRotationd_141a968a0& r)
{
    double trace = r.m_col[0].m_xy[0] + r.m_col[1].m_xy[1] + r.m_col[2].m_zw[0];
    __declspec(align(32)) double q[4];

    if (trace > 0.0) {
        double s = sqrt_d_141a968a0(trace + 1.0);
        double t = 0.5 / s;
        q[0] = (r.m_col[1].m_zw[0] - r.m_col[2].m_xy[1]) * t;
        q[1] = (r.m_col[2].m_xy[0] - r.m_col[0].m_zw[0]) * t;
        q[2] = (r.m_col[0].m_xy[1] - r.m_col[1].m_xy[0]) * t;
        q[3] = s * 0.5;
    } else {
        const int32_t next[3] = { 1, 2, 0 };
        int32_t i = 0;
        if (r.m_col[1].m_xy[1] > r.m_col[0].m_xy[0]) {
            i = 1;
        }
        if (r.m_col[2].m_zw[0] > r(i, i)) {
            i = 2;
        }
        int32_t j = next[i];
        int32_t k = next[j];

        double s = sqrt_d_141a968a0(r(i, i) - (r(j, j) + r(k, k)) + 1.0);
        double t = 0.5 / s;
        q[i] = s * 0.5;
        q[3] = (r(k, j) - r(j, k)) * t;
        const double& a = r(j, i); const double& b = r(i, j); q[j] = t * (a + b);
        q[k] = (r(k, i) + r(i, k)) * t;
    }

    m_xy = _mm_load_pd(&q[0]);
    m_zw = _mm_load_pd(&q[2]);
}
}   // namespace f4m_141a968a0

// @f4 0x141a96b90
#pragma push_macro("hkVector4UtilImpl")
namespace f4m_141a96b90 {
// Keep the shared Havok header's own inline specialization from occupying the
// target's decorated name; the game's body is written out below instead.
#define hkVector4UtilImpl hkVector4UtilImplHdr
#undef hkVector4UtilImpl

extern const __m128d DAT_142e031d0; // negateMaskY
extern const __m128d DAT_142e031e0; // negateMaskX
extern const __m128d DAT_142e031f0; // negateMaskXY
extern const __m128d DAT_143828b90; // vectordConstants[HK_QUADREAL_1000].xy

template<typename FT> class hkVector4UtilImpl;
template<> class hkVector4UtilImpl<double> {
public:
	static void __cdecl convertQuaternionToRotation(hkQuaterniond const& qi, hkRotationd& rotationOut);
};

// src: PC_PDB_2019 0x141a96b90
void hkVector4UtilImpl<double>::convertQuaternionToRotation(hkQuaterniond const& qi, hkRotationd& rotationOut)
{
	const hkQuadDouble64 xyzw = qi.m_vec.m_quad;
	hkQuadDouble64 xyzw2;
	xyzw2.xy = _mm_add_pd(xyzw.xy, xyzw.xy);
	xyzw2.zw = _mm_add_pd(xyzw.zw, xyzw.zw);

	__m128d z2z2 = _mm_unpacklo_pd(xyzw2.zw, xyzw2.zw);
	__m128d tmp1 = _mm_mul_sd(xyzw.xy, xyzw2.xy);

	hkQuadDouble64 tmp2;
	{
		__m128d yx = _mm_shuffle_pd(xyzw.xy, xyzw.xy, 1);
		__m128d y2y2 = _mm_unpackhi_pd(xyzw2.xy, xyzw2.xy);
		tmp2.xy = _mm_mul_pd(yx, y2y2);
		tmp2.zw = _mm_mul_pd(xyzw.xy, z2z2);
	}

	hkQuadDouble64 tmp4;
	{
		__m128d ww = _mm_unpackhi_pd(xyzw.zw, xyzw.zw);
		__m128d y2x2 = _mm_shuffle_pd(xyzw2.xy, xyzw2.xy, 1);
		tmp4.xy = _mm_mul_pd(xyzw.zw, z2z2);
		tmp4.zw = _mm_mul_pd(ww, y2x2);
	}

	__m128d tmp6 = DAT_143828b90;
	tmp6 = _mm_sub_sd(tmp6, tmp1);
	tmp6 = _mm_sub_sd(tmp6, tmp2.xy);

	tmp2.xy = _mm_xor_pd(tmp2.xy, DAT_142e031d0);
	tmp2.zw = _mm_xor_pd(tmp2.zw, DAT_142e031f0);
	tmp4.xy = _mm_xor_pd(tmp4.xy, DAT_142e031e0);
	tmp4.zw = _mm_xor_pd(tmp4.zw, DAT_142e031f0);
	tmp4.xy = _mm_add_sd(tmp4.xy, DAT_143828b90);
	hkVector4d tmp3;
	{
		tmp3.m_quad.xy = _mm_sub_pd(tmp4.xy, tmp2.xy);
		tmp3.m_quad.zw = _mm_sub_pd(tmp4.zw, tmp2.zw);
	}
	rotationOut.setColumn<0>(tmp3);

	tmp2.xy = _mm_move_sd(tmp2.xy, tmp1);
	tmp4.xy = _mm_xor_pd(tmp4.xy, DAT_142e031d0);
	tmp4.zw = _mm_xor_pd(tmp4.zw, DAT_142e031f0);
	tmp4.xy = _mm_sub_pd(tmp4.xy, tmp2.xy);
	tmp4.zw = _mm_sub_pd(tmp4.zw, tmp2.zw);
	hkVector4d tmp5;
	{
		tmp5.m_quad.xy = _mm_shuffle_pd(tmp4.xy, tmp4.xy, 1);
		tmp5.m_quad.zw = _mm_shuffle_pd(tmp4.zw, tmp4.zw, 1);
	}
	rotationOut.setColumn<1>(tmp5);

	{
		tmp3.m_quad.xy = _mm_unpackhi_pd(tmp5.m_quad.zw, tmp3.m_quad.zw);
		tmp3.m_quad.zw = tmp6;
	}
	rotationOut.setColumn<2>(tmp3);
}
}   // namespace f4m_141a96b90
#pragma pop_macro("hkVector4UtilImpl")

// @f4 0x141a96cc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkQuaternion_setFromRotationFpu")
namespace f4m_141a96cc0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkQuaternion_setFromRotationFpu hkQuaternion_setFromRotationFpu_prelude
#undef hkQuaternion_setFromRotationFpu

// src: PC_PDB_2019 0x141a96cc0
void hkQuaternion_setFromRotationFpu(const hkRotationd& r, hkVector4d& vec)
{
	const hkDouble64 trace = r(0,0) + r(1,1) + r(2,2);
	const hkDouble64 half = hkDouble64(0.5f);
	__declspec(align(32)) hkDouble64 v[4];
	if (trace > hkDouble64(0))
	{
		hkDouble64 s = hkMath::sqrt(trace + hkDouble64(1));
		hkDouble64 t = half / s;
		v[0] = (r(2,1)-r(1,2)) * t;
		v[1] = (r(0,2)-r(2,0)) * t;
		v[2] = (r(1,0)-r(0,1)) * t;
		v[3] = half * s;
	}
	else
	{
		const int next[] = {1,2,0};
		int i=0;
		if (r(1,1) > r(0,0)) i=1;
		if (r(2,2) > r(i,i)) i=2;
		int j = next[i];
		int k = next[j];
		hkDouble64 s = hkMath::sqrt(r(i,i) - (r(j,j)+r(k,k)) + hkDouble64(1));
		hkDouble64 t = half / s;
		v[i] = half * s;
		v[3] = (r(k,j)-r(j,k)) * t;
		v[j] = (r(j,i)+r(i,j)) * t;
		v[k] = (r(k,i)+r(i,k)) * t;
	}
	vec.load<4>(v);
}
}   // namespace f4m_141a96cc0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkQuaternion_setFromRotationFpu")
