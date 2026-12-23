// src/f4staging/f4blk_141aa0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141aaf230
namespace f4m_141aaf230 {
extern __declspec(align(16)) const long long DAT_142e06be0[2];
extern __declspec(align(16)) const long long DAT_142e06bf0[2];
extern __declspec(align(16)) const long long DAT_142e06c00[2];
extern __declspec(align(16)) const long long DAT_142e06c10[2];
extern __declspec(align(16)) const long long DAT_142e06c20[2];
extern __declspec(align(16)) const long long DAT_142e06c30[2];
extern __declspec(align(16)) const long long DAT_142e06c40[2];
extern __declspec(align(16)) const long long DAT_142e06c50[2];
extern __declspec(align(16)) const long long DAT_142e06c60[2];
extern __declspec(align(16)) const long long DAT_142e06c70[2];
extern __declspec(align(16)) const long long DAT_142e06c80[2];
extern __declspec(align(16)) const long long DAT_142e06c90[2];
extern __declspec(align(16)) const long long DAT_142e06ca0[2];
extern __declspec(align(16)) const long long DAT_142e06cb0[2];
extern __declspec(align(16)) const long long DAT_142e06cc0[2];
extern __declspec(align(16)) const long long DAT_142e06cd0[2];
extern __declspec(align(16)) const long long DAT_142e06ce0[2];
extern __declspec(align(16)) const long long DAT_142e06cf0[2];
extern __declspec(align(16)) const long long DAT_142e06d00[2];
extern __declspec(align(16)) const long long DAT_142e06d10[2];
extern __declspec(align(16)) const long long DAT_142e06d20[2];
extern __declspec(align(16)) const long long DAT_142e06d30[2];
extern __declspec(align(16)) const long long DAT_142e06d40[2];
extern __declspec(align(16)) const long long DAT_142dba0c0[2];
extern __declspec(align(16)) const long long DAT_142dba0d0[2];
extern __declspec(align(16)) const long long DAT_142dba060[2];
extern __declspec(align(16)) const long long DAT_142dba050[2];

struct hkSimdDouble64 {
    __m128d m_real;
    __forceinline hkSimdDouble64 abs() const {
        hkSimdDouble64 r;
        r.m_real = _mm_castsi128_pd(_mm_srli_epi64(_mm_slli_epi64(_mm_castpd_si128(m_real), 1), 1));
        return r;
    }
};

struct hkVector4d {
    __m128d xy;
    __m128d zw;
    __forceinline hkSimdDouble64 getComponent3() const {
        hkSimdDouble64 r;
        r.m_real = _mm_unpackhi_pd(zw, zw);
        return r;
    }
};

static __forceinline __m128d twoAsin(__m128d xx)
{
    __m128d a = _mm_andnot_pd(*(const __m128d*)DAT_142dba0d0, xx);
    a = _mm_min_pd(*(const __m128d*)DAT_142dba0c0, a);
    __m128d sign = _mm_and_pd(*(const __m128d*)DAT_142dba0d0, xx);
    __m128d lessLimit = _mm_cmplt_pd(a, *(const __m128d*)DAT_142e06be0);
    __m128d selectGT = _mm_cmpgt_pd(a, *(const __m128d*)DAT_142e06bf0);

    __m128d zGT;
    {
        __m128d zz = _mm_sub_pd(*(const __m128d*)DAT_142dba0c0, a);
        __m128d polR = _mm_mul_pd(*(const __m128d*)DAT_142e06c10, zz);
        polR = _mm_add_pd(polR, *(const __m128d*)DAT_142e06c20);
        polR = _mm_mul_pd(polR, zz);
        polR = _mm_add_pd(polR, *(const __m128d*)DAT_142e06c30);
        polR = _mm_mul_pd(polR, zz);
        polR = _mm_add_pd(polR, *(const __m128d*)DAT_142e06c40);
        polR = _mm_mul_pd(polR, zz);
        polR = _mm_add_pd(polR, *(const __m128d*)DAT_142e06c50);
        polR = _mm_mul_pd(polR, zz);
        __m128d polS = zz;
        polS = _mm_add_pd(polS, *(const __m128d*)DAT_142e06c60);
        polS = _mm_mul_pd(polS, zz);
        polS = _mm_add_pd(polS, *(const __m128d*)DAT_142e06c70);
        polS = _mm_mul_pd(polS, zz);
        polS = _mm_add_pd(polS, *(const __m128d*)DAT_142e06c80);
        polS = _mm_mul_pd(polS, zz);
        polS = _mm_add_pd(polS, *(const __m128d*)DAT_142e06c90);
        __m128d p = _mm_div_pd(polR, polS);
        zz = _mm_sqrt_pd(_mm_add_pd(zz, zz));
        zGT = _mm_sub_pd(*(const __m128d*)DAT_142dba060, zz);
        zz = _mm_sub_pd(_mm_mul_pd(zz, p), *(const __m128d*)DAT_142e06c00);
        zGT = _mm_sub_pd(zGT, zz);
        zGT = _mm_add_pd(zGT, *(const __m128d*)DAT_142dba060);
    }

    __m128d zLT;
    {
        __m128d zz = _mm_mul_pd(a, a);
        __m128d polP = _mm_mul_pd(*(const __m128d*)DAT_142e06ca0, zz);
        polP = _mm_add_pd(polP, *(const __m128d*)DAT_142e06cb0);
        polP = _mm_mul_pd(polP, zz);
        polP = _mm_add_pd(polP, *(const __m128d*)DAT_142e06cc0);
        polP = _mm_mul_pd(polP, zz);
        polP = _mm_add_pd(polP, *(const __m128d*)DAT_142e06cd0);
        polP = _mm_mul_pd(polP, zz);
        polP = _mm_add_pd(polP, *(const __m128d*)DAT_142e06ce0);
        polP = _mm_mul_pd(polP, zz);
        polP = _mm_add_pd(polP, *(const __m128d*)DAT_142e06cf0);
        polP = _mm_mul_pd(polP, zz);
        __m128d polQ = zz;
        polQ = _mm_add_pd(polQ, *(const __m128d*)DAT_142e06d00);
        polQ = _mm_mul_pd(polQ, zz);
        polQ = _mm_add_pd(polQ, *(const __m128d*)DAT_142e06d10);
        polQ = _mm_mul_pd(polQ, zz);
        polQ = _mm_add_pd(polQ, *(const __m128d*)DAT_142e06d20);
        polQ = _mm_mul_pd(polQ, zz);
        polQ = _mm_add_pd(polQ, *(const __m128d*)DAT_142e06d30);
        polQ = _mm_mul_pd(polQ, zz);
        polQ = _mm_add_pd(polQ, *(const __m128d*)DAT_142e06d40);
        zLT = _mm_div_pd(polP, polQ);
        zLT = _mm_mul_pd(a, zLT);
        zLT = _mm_add_pd(a, zLT);
    }

    __m128d z = _mm_or_pd(_mm_andnot_pd(selectGT, zLT), _mm_and_pd(selectGT, zGT));
    z = _mm_or_pd(_mm_andnot_pd(lessLimit, z), _mm_and_pd(lessLimit, a));
    return _mm_xor_pd(z, sign);
}

static __forceinline __m128d twoAcos(__m128d xx)
{
    __m128d x = _mm_sub_pd(*(const __m128d*)DAT_142dba050, twoAsin(xx));
    return x;
}

struct hkQuaterniond {
    hkVector4d m_vec;
    hkSimdDouble64 getAngleSr() const;
};

// src: PC_PDB_2019 0x141aaf230
hkSimdDouble64 hkQuaterniond::getAngleSr() const
{
    hkSimdDouble64 w = m_vec.getComponent3().abs();
    __m128d acos = twoAcos(w.m_real);
    hkSimdDouble64 r;
    r.m_real = _mm_add_pd(acos, acos);
    return r;
}
}   // namespace f4m_141aaf230

// @f4 0x141aaf4e0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141aaf4e0 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

// src: PC_PDB_2019 0x141aaf4e0
void setQuaterniondFlippedRotation(hkQuaterniond& rotation, hkVector4dParameter axis)
{
    hkVector4d perpendicular;
    hkVector4dUtil::calculatePerpendicularVector(axis, perpendicular);
    perpendicular.normalize<3>();
    perpendicular.setXYZ_0(perpendicular);
    rotation.m_vec = perpendicular;
}
}   // namespace f4m_141aaf4e0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141aaf730
namespace f4m_141aaf730 {
extern "C" const unsigned char DAT_142dcab90[16];
extern "C" const __declspec(align(16)) __int64 DAT_142e06b90[2];

struct Quad4d_141aaf730
{
    __m128d xy;
    __m128d zw;
};

struct Cmp4d_141aaf730
{
    Quad4d_141aaf730 m_mask;

    __forceinline void setAnd(const Cmp4d_141aaf730& a, const Cmp4d_141aaf730& b)
    {
        m_mask.xy = _mm_and_pd(a.m_mask.xy, b.m_mask.xy);
        m_mask.zw = _mm_and_pd(a.m_mask.zw, b.m_mask.zw);
    }

    __forceinline void setXyz()
    {
        const __m128d zeros = _mm_setzero_pd();
        const __m128d ones = _mm_castsi128_pd(_mm_cmpeq_epi32(_mm_setzero_si128(), _mm_setzero_si128()));
        (void)zeros;
        m_mask.xy = ones;
        m_mask.zw = _mm_load_pd(reinterpret_cast<const double*>(DAT_142e06b90));
    }

    __forceinline int getIndexOfLastComponentSet() const
    {
        int yx = _mm_movemask_pd(m_mask.xy);
        int wz = _mm_movemask_pd(m_mask.zw);
        int xyzw = yx | (wz << 2);
        return DAT_142dcab90[xyzw];
    }
};

struct Vec4d_141aaf730
{
    __declspec(align(32)) Quad4d_141aaf730 m_quad;

    __forceinline __m128d horizontalMax3() const
    {
        const __m128d xy = _mm_max_pd(_mm_shuffle_pd(m_quad.xy, m_quad.xy, 1), m_quad.xy);
        const __m128d xyz = _mm_max_pd(xy, m_quad.zw);
        return _mm_shuffle_pd(xyz, xyz, 0);
    }

    __forceinline void setHorizontalMax3(const Vec4d_141aaf730& v)
    {
        __m128d a = v.horizontalMax3();
        m_quad.xy = a;
        m_quad.zw = a;
    }

    __forceinline Cmp4d_141aaf730 greaterEqual(const Vec4d_141aaf730& a) const
    {
        Cmp4d_141aaf730 comp;
        comp.m_mask.xy = _mm_cmpge_pd(m_quad.xy, a.m_quad.xy);
        comp.m_mask.zw = _mm_cmpge_pd(m_quad.zw, a.m_quad.zw);
        return comp;
    }

    int getIndexOfMaxComponent3() const;
};

// src: PC_PDB_2019 0x141aaf730
int Vec4d_141aaf730::getIndexOfMaxComponent3() const
{
    Vec4d_141aaf730 ma;
    ma.setHorizontalMax3(*this);
    Cmp4d_141aaf730 isMax = greaterEqual(ma);
    Cmp4d_141aaf730 xyzMask;
    xyzMask.setXyz();
    isMax.setAnd(isMax, xyzMask);
    return isMax.getIndexOfLastComponentSet();
}
}   // namespace f4m_141aaf730
