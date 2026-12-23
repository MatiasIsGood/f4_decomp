// src/f4staging/f4blk_1417a0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1417a90f0
namespace f4m_1417a90f0 {
// src: PC_PDB_2019 0x1417a90f0  hkPadSpu<hknpSolverSumVelocity const*>::FUN_1417a90f0
struct hkPadSpu
{
    void* ptr;                // 0x00
    void* FUN_1417a90f0() const;
};

void* hkPadSpu::FUN_1417a90f0() const
{
    return ptr;
}
}   // namespace f4m_1417a90f0

// @f4 0x1417a9100
namespace f4m_1417a9100 {
// src: PC_PDB_2019 0x1417a9100  hkPadSpu<hknpSolverSumVelocity const*>::FUN_1417a9100
struct hkPadSpu
{
    void* ptr;                // 0x00
    void* FUN_1417a9100() const;
};

void* hkPadSpu::FUN_1417a9100() const
{
    return ptr;
}
}   // namespace f4m_1417a9100

// @f4 0x1417a9110
namespace f4m_1417a9110 {
void FUN_1417a9110(__m128* dst, const __m128* src)
{
    *dst = _mm_andnot_ps(*src, *dst);
}
}   // namespace f4m_1417a9110

// @f4 0x1417a9120
namespace f4m_1417a9120 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 FUN_1417a9120(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_1417a9120

// @f4 0x1417a9140
namespace f4m_1417a9140 {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 FUN_1417a9140(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace f4m_1417a9140

// @f4 0x1417a9170
namespace f4m_1417a9170 {
// src: PC_PDB_2019 0x1417a9170
// src: Havok Content Tools 2012.1.0

namespace hkMath
{
    // Non-temporal prefetch hint for the cache line holding the given address.
    void prefetch128(const void* p)
    {
        _mm_prefetch((const char*)p, _MM_HINT_NTA);
    }
}
}   // namespace f4m_1417a9170

// @f4 0x1417a9180
namespace f4m_1417a9180 {
// src: PC_PDB_2019 0x1417a9180

__m128 FUN_1417a9180(void* self)
{
    __m128i v = _mm_load_si128((const __m128i*)self);
    v = _mm_srli_epi32(_mm_slli_epi32(v, 1), 1);
    return _mm_castsi128_ps(v);
}
}   // namespace f4m_1417a9180

// @f4 0x1417a91a0
namespace f4m_1417a91a0 {
// src: Havok (a 16-bit float)
class hkHalf16 {
public:
    uint16_t m_value;
};

// src: Havok (four floats in one SSE register)
class hkVector4f {
public:
    __m128 m_quad;
};

// src: PC_PDB_2019 (hkHalf8Util: packs eight halves into 16 bytes and back)
class hkHalf8Util {
public:
    static void unpackSecond(const hkHalf16* packedHalf8, hkVector4f& v1);
};

// The upper four halves as floats: each half moved into the top 16 bits of a float.
// src: PC_PDB_2019 0x1417a91a0
void hkHalf8Util::unpackSecond(const hkHalf16* packedHalf8, hkVector4f& v1) {
    __m128i r = _mm_unpackhi_epi16(_mm_setzero_si128(), *(const __m128i*)packedHalf8);
    v1.m_quad = _mm_castsi128_ps(r);
}
}   // namespace f4m_1417a91a0

// @f4 0x1417a91c0
namespace f4m_1417a91c0 {
class hkVector4f_141997c40 { public: __m128 m_quad; };
class hkIntVector_141997c40 { public: __m128i m_quad; };

// addr: 0x141997c40
// src: reasoned from instruction sequence matching
void FUN_1417a91c0(const hkIntVector_141997c40& v, hkVector4f_141997c40& hi, hkVector4f_141997c40& lo) {
    __m128i t1 = _mm_srli_epi32(v.m_quad, 16);
    __m128i t0 = _mm_slli_epi32(v.m_quad, 16);
    t1 = _mm_slli_epi32(t1, 16);
    lo.m_quad = _mm_castsi128_ps(t0);
    hi.m_quad = _mm_castsi128_ps(t1);
}
}   // namespace f4m_1417a91c0

// @f4 0x1417a91f0
namespace f4m_1417a91f0 {
void FUN_1417a91f0(const __m128i* src, __m128i* dst)
{
    __m128i value = _mm_load_si128(src);
    value = _mm_srli_epi32(value, 16);
    value = _mm_slli_epi32(value, 16);
    _mm_store_ps((float*)dst, _mm_castsi128_ps(value));
}
}   // namespace f4m_1417a91f0

// @f4 0x1417a9210
namespace f4m_1417a9210 {
// src: PC_PDB_2019 0x1417a9210
// hkHalf8Util::unpackSecondInterleaved
// Moves the odd half-float lanes of an interleaved half vector into the low halves
// of the destination words.

namespace hkHalf8Util
{
    void unpackSecondInterleaved(__m128i const& packedHalf8, __m128& v1)
    {
        v1 = _mm_castsi128_ps(_mm_slli_epi32(packedHalf8, 16));
    }
}
}   // namespace f4m_1417a9210

// @f4 0x1417a9230
namespace f4m_1417a9230 {
// hkMxVectorUtil::hkMxVectorfUtil_Implementation::rotateInverseDirectionH
// Rotates the three directions of vIn by the inverse of the rotation part
// of the 4x3 matrix, storing the three results in vOut.
// src: PC_PDB_2019 0x1417a9230
void FUN_1417a9230(const hkMxVectorf<4>& mat, const hkMxVectorf<3>& vIn, hkMxVectorf<3>& vOut)
{
    hkVector4f m0, m1, m2;

    mat.getVector<0>(m0);
    mat.getVector<1>(m1);
    mat.getVector<2>(m2);
    {
        const hkQuadFloat32 tempLow = _mm_unpacklo_ps(m0.m_quad, m1.m_quad);
        const hkQuadFloat32 tempHigh = _mm_shuffle_ps(_mm_unpackhi_ps(m0.m_quad, m1.m_quad), m2.m_quad, 0xE4);
        m0.m_quad = _mm_movelh_ps(tempLow, m2.m_quad);
        m1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(m0.m_quad, tempLow), m2.m_quad, 0xD4);
        m2.m_quad = tempHigh;
    }

    hkVector4f in0, in1, in2;
    {
        vIn.getVector<0>(in0);
        vIn.getVector<1>(in1);
        vIn.getVector<2>(in2);
    }

    hkVector4f xb, yb, zb;
    hkVector4f out;
    {
        xb.setBroadcast<0>(in0);
        yb.setBroadcast<1>(in0);
        zb.setBroadcast<2>(in0);

        out.setMul(xb, m0);
        out.addMul(yb, m1);
        out.addMul(zb, m2);
        vOut.setVector<0>(out);
    }
    {
        xb.setBroadcast<0>(in1);
        yb.setBroadcast<1>(in1);
        zb.setBroadcast<2>(in1);

        out.setMul(xb, m0);
        out.addMul(yb, m1);
        out.addMul(zb, m2);
        vOut.setVector<1>(out);
    }
    {
        xb.setBroadcast<0>(in2);
        yb.setBroadcast<1>(in2);
        zb.setBroadcast<2>(in2);

        out.setMul(xb, m0);
        out.addMul(yb, m1);
        out.addMul(zb, m2);
        vOut.setVector<2>(out);
    }
}
}   // namespace f4m_1417a9230
