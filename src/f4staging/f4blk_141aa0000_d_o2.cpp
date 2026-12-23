// src/f4staging/f4blk_141aa0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <emmintrin.h>

// @f4 0x141aad000
namespace f4m_141aad000 {
extern const __m128i DAT_142db9ec0;
extern const __m128d DAT_142db9ed0;
extern const __m128d DAT_142db9ee0;
extern const __m128d DAT_142db9ef0;
extern const __m128d DAT_142db9f00;
extern const __m128d DAT_142db9f10;
extern const __m128d DAT_142db9f20;
extern const __m128d DAT_142db9f30;
extern const __m128d DAT_142db9f40;
extern const __m128d DAT_142db9f50;
extern const __m128d DAT_142db9f60;
extern const __m128d DAT_142db9f70;
extern const __m128d DAT_142db9f80;
extern const __m128d DAT_142dba070;
extern const __m128d DAT_142dba080;
extern const __m128d DAT_142dba090;
extern const __m128d DAT_142dba0a0;
extern const __m128d DAT_142dba0b0;
extern const __m128d DAT_142dba0c0;
extern const __m128d DAT_142dba0d0;
extern const __m128d DAT_143828a30;

__forceinline static void __cdecl axisSinCos(const __m128d& inX, __m128d& s, __m128d& c)
    {

        __m128d x = _mm_andnot_pd( DAT_142dba0d0, inX);
        __m128d sign_bit_sin = _mm_and_pd( DAT_142dba0d0, inX);

        __m128d y = _mm_mul_pd(x, DAT_142dba070);

        __m128i one = DAT_142db9ec0;
        __m128i two = _mm_add_epi32(one,one);
        __m128i four = _mm_add_epi32(two,two);

        __m128i emm2 = _mm_cvttpd_epi32(y);

        emm2 = _mm_add_epi32(emm2, one);
        emm2 = _mm_andnot_si128(one, emm2);
        y = _mm_cvtepi32_pd(emm2);

        __m128i emm4 = emm2;
        emm4 = _mm_sub_epi32(emm4, two);
        emm4 = _mm_andnot_si128(emm4, four);
        emm4 = _mm_slli_epi32(emm4, 29);
        emm4 = _mm_move_epi64(emm4);
        emm4 = _mm_shuffle_epi32(emm4, (((1) << 6) | ((3) << 4) | ((0) << 2) | ((2))));
        __m128d sign_bit_cos = _mm_castsi128_pd(emm4);

        __m128i emm0 = _mm_and_si128(emm2, four);
        emm0 = _mm_slli_epi32(emm0, 29);
        emm0 = _mm_move_epi64(emm0);
        emm0 = _mm_shuffle_epi32(emm0, (((1) << 6) | ((3) << 4) | ((0) << 2) | ((2))));
        sign_bit_sin = _mm_xor_pd(sign_bit_sin, _mm_castsi128_pd(emm0));

        __m128d xmm1 = DAT_142dba080;
        __m128d xmm2 = DAT_142dba090;
        __m128d xmm3 = DAT_142dba0a0;
        xmm1 = _mm_mul_pd(y, xmm1);
        xmm2 = _mm_mul_pd(y, xmm2);
        xmm3 = _mm_mul_pd(y, xmm3);
        x = _mm_add_pd(x, xmm1);
        x = _mm_add_pd(x, xmm2);
        x = _mm_add_pd(x, xmm3);

        __m128d z = _mm_mul_pd(x,x);

        y = DAT_142db9f30;
        y = _mm_mul_pd(y, z);
        y = _mm_add_pd(y, DAT_142db9f40);
        y = _mm_mul_pd(y, z);
        y = _mm_add_pd(y, DAT_142db9f50);
        y = _mm_mul_pd(y, z);
        y = _mm_add_pd(y, DAT_142db9f60);
        y = _mm_mul_pd(y, z);
        y = _mm_add_pd(y, DAT_142db9f70);
        y = _mm_mul_pd(y, z);
        y = _mm_add_pd(y, DAT_142db9f80);
        y = _mm_mul_pd(y, z);
        y = _mm_mul_pd(y, z);
        __m128d tmp = _mm_mul_pd(z, DAT_142dba0b0);
        y = _mm_sub_pd(y, tmp);
        y = _mm_add_pd(y, DAT_142dba0c0);

        __m128d y2 = DAT_142db9ed0;
        y2 = _mm_mul_pd(y2, z);
        y2 = _mm_add_pd(y2, DAT_142db9ee0);
        y2 = _mm_mul_pd(y2, z);
        y2 = _mm_add_pd(y2, DAT_142db9ef0);
        y2 = _mm_mul_pd(y2, z);
        y2 = _mm_add_pd(y2, DAT_142db9f00);
        y2 = _mm_mul_pd(y2, z);
        y2 = _mm_add_pd(y2, DAT_142db9f10);
        y2 = _mm_mul_pd(y2, z);
        y2 = _mm_add_pd(y2, DAT_142db9f20);
        y2 = _mm_mul_pd(y2, z);
        y2 = _mm_mul_pd(y2, x);
        y2 = _mm_add_pd(y2, x);

        emm2 = _mm_and_si128(emm2, two);
        emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());
        emm2 = _mm_shuffle_epi32(emm2, (((1) << 6) | ((1) << 4) | ((0) << 2) | ((0))));
        __m128d poly_mask = _mm_castsi128_pd(emm2);

        __m128d ysin2 = _mm_and_pd(poly_mask, y2);
        __m128d ysin1 = _mm_andnot_pd(poly_mask, y);
        y2 = _mm_sub_pd(y2,ysin2);
        y = _mm_sub_pd(y, ysin1);

        xmm1 = _mm_add_pd(ysin1,ysin2);
        xmm2 = _mm_add_pd(y,y2);

        xmm1 = _mm_min_pd(xmm1, DAT_142dba0c0);
        xmm2 = _mm_min_pd(xmm2, DAT_142dba0c0);

        s = _mm_xor_pd(xmm1, sign_bit_sin);
        c = _mm_xor_pd(xmm2, sign_bit_cos);
    }

// src: PC_PDB_2019 0x141aad000
void setQuaternionAxisAngle(hkQuaterniond& rotation, hkVector4dParameter axis, hkSimdDouble64Parameter angle)
{
    const hkSimdDouble64 halfAngle = hkSimdDouble64::convert(_mm_mul_pd(angle.m_real, DAT_143828a30));
    hkSimdDouble64 sine, cosine;
    axisSinCos(halfAngle.m_real, sine.m_real, cosine.m_real);
    hkVector4d scaled;
    scaled.setMul(axis, sine);
    rotation.m_vec.setXYZ_W(scaled, cosine);
}
}   // namespace f4m_141aad000

// @f4 0x141aad310
namespace f4m_141aad310 {
class hkSimdDouble64
{
public:
    explicit hkSimdDouble64(double value)
    {
        m_real = _mm_load1_pd(&value);
    }

    __m128d m_real;
};

struct hkQuadDouble64
{
    __m128d xy;
    __m128d zw;
};

class hkVector4d
{
public:
    hkQuadDouble64 m_quad;
};

class hkQuaterniond
{
public:
    void setFromEulerAngles(double roll, double pitch, double yaw);
    void setFromEulerAngles(const hkSimdDouble64& roll, const hkSimdDouble64& pitch,
                            const hkSimdDouble64& yaw);

    hkVector4d m_vec;
};

// src: PC_PDB_2019 0x141aad310
void hkQuaterniond::setFromEulerAngles(double roll, double pitch, double yaw)
{
    setFromEulerAngles(hkSimdDouble64(roll), hkSimdDouble64(pitch), hkSimdDouble64(yaw));
}
}   // namespace f4m_141aad310

// @f4 0x141aadd90
namespace f4m_141aadd90 {
// src: PC_PDB_2019 0x141aadd90


struct __declspec(align(16)) hkVector4d_141aadd90 {
    double m_xy[2];
    double m_zw[2];

    __forceinline const double& at(int32_t i) const {
        return (i < 2) ? m_xy[i] : m_zw[i - 2];
    }
};

struct hkRotationd_141aadd90 {
    hkVector4d_141aadd90 m_col[3];

    __forceinline const double& operator()(int32_t r, int32_t c) const {
        return m_col[c].at(r);
    }
};

struct __declspec(align(32)) hkQuaterniond_141aadd90 {
    __m128d m_xy;
    __m128d m_zw;

    void set_141aadd90(const hkRotationd_141aadd90& r);
};

static __forceinline double sqrt_d_141aadd90(double v) {
    return _mm_cvtsd_f64(_mm_sqrt_sd(_mm_setzero_pd(), _mm_load_sd(&v)));
}

void hkQuaterniond_141aadd90::set_141aadd90(const hkRotationd_141aadd90& r)
{
    double trace = r.m_col[0].m_xy[0] + r.m_col[1].m_xy[1] + r.m_col[2].m_zw[0];
    __declspec(align(32)) double q[4];

    if (trace > 0.0) {
        double s = sqrt_d_141aadd90(trace + 1.0);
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

        double s = sqrt_d_141aadd90(r(i, i) - (r(j, j) + r(k, k)) + 1.0);
        double t = 0.5 / s;
        q[i] = s * 0.5;
        q[3] = (r(k, j) - r(j, k)) * t;
        q[j] = (r(j, i) + r(i, j)) * t;
        q[k] = (r(k, i) + r(i, k)) * t;
    }

    m_xy = _mm_load_pd(&q[0]);
    m_zw = _mm_load_pd(&q[2]);
}
}   // namespace f4m_141aadd90
