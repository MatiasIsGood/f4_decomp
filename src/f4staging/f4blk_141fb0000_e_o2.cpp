// src/f4staging/f4blk_141fb0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkAabb16.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141fbe170
namespace f4m_141fbe170 {
// src: PC_PDB_2019 0x141fbe170
class hclAabb16Sorter
{
public:
    static void sort(int numEntries, hkAabb16* __restrict aabbs);
};

// src: PC_PDB_2019 0x141fbe170
void hclAabb16Sorter::sort(int numEntries, hkAabb16* __restrict aabbs)
{
    const int bucketShift = 7;
    const int numBuckets = 256;

    hkMath::prefetch128(aabbs);
    hkMath::prefetch128(aabbs + 8);
    hkMath::prefetch128(aabbs + 16);
    hkMath::prefetch128(aabbs + 24);

    hkUint16* bucketOffsets = hkAllocateStack<hkUint16>(numBuckets + 1);
    hkString::memSet(bucketOffsets, 0, (numBuckets + 1) * sizeof(*bucketOffsets));

    // Q14: Keep separate views for the shifted histogram and the bucket offsets.
    hkUint16* bucketCounts = bucketOffsets + 1;

    // Count entries by the upper bits of their minimum coordinate.
    for (int index = 0; index < numEntries; ++index) {
        ++bucketCounts[aabbs[index].m_min[0] >> bucketShift];
    }
    for (int bucket = 1; bucket < numBuckets; ++bucket) {
        bucketOffsets[bucket] += bucketOffsets[bucket - 1];
    }

    hkUint16* sourceIndices = hkAllocateStack<hkUint16>(numEntries);
    for (hkUint16 index = 0; index < numEntries; ++index) {
        const hkLong bucket = static_cast<hkUlong>(aabbs[index].m_min[0]) >> bucketShift;
        const hkUint16 destination = bucketOffsets[bucket];
        aabbs[index].m_key1 = destination;
        ++bucketCounts[bucket - 1];
        sourceIndices[destination] = index;
    }

    // Apply the permutation in place and track each entry's current index.
    hkIntVector* packedEntries = reinterpret_cast<hkIntVector*>(aabbs);
    for (hkUint16 index = 0; index < numEntries;) {
        const hkUint16 entryIndex = index;
        const hkUint16 sourceIndex = sourceIndices[entryIndex];
        hkAabb16& sourceEntry = aabbs[sourceIndex];
        hkAabb16& entry = aabbs[entryIndex];
        hkMath::swapAligned(packedEntries[entryIndex], packedEntries[sourceIndex]);

        sourceIndices[entry.m_key1] = index;
        const hkUint16 sourceDestination = sourceEntry.m_key1;
        ++index;
        sourceIndices[sourceDestination] = sourceIndex;
    }

    hkDeallocateStack(sourceIndices, numEntries);
    hkDeallocateStack(bucketOffsets, numBuckets + 1);
}
}   // namespace f4m_141fbe170

// @f4 0x141fbe430
namespace f4m_141fbe430 {
// hkMath SSE constants (not in the symbol map; bound by address).
extern __declspec(align(16)) const int DAT_142db9e00[4];  // hkSse_signMask
extern __declspec(align(16)) const int DAT_142db9e30[4];  // hkSse_piOver2
extern __declspec(align(16)) const int DAT_142db9e80[4];  // hkSse_floatOne
extern __declspec(align(16)) const int DAT_142db9e90[4];  // hkSse_floatTwo

// quadAtan's polynomial coefficients (function-local statics a1..e0 in the SDK).
extern __declspec(align(16)) const int DAT_142eab230[4];  // a1
extern __declspec(align(16)) const int DAT_142eab240[4];  // a0
extern __declspec(align(16)) const int DAT_142eab250[4];  // b1
extern __declspec(align(16)) const int DAT_142eab260[4];  // b0
extern __declspec(align(16)) const int DAT_142eab270[4];  // d1
extern __declspec(align(16)) const int DAT_142eab280[4];  // d0
extern __declspec(align(16)) const int DAT_142eab290[4];  // e1
extern __declspec(align(16)) const int DAT_142eab2a0[4];  // e0

namespace hkMath {
    __forceinline __m128 __cdecl quadReciprocal(const __m128& r)
    {
        const __m128 rb = _mm_rcp_ps(r);
        const __m128 rbr = _mm_mul_ps(r, rb);
        const __m128 d = _mm_sub_ps(*(__m128*)DAT_142db9e90, rbr);
        return _mm_mul_ps(rb, d);
    }

    // Another out-of-line copy of quadAtan (the shared map gives that name to 0x141803180).
    __m128 __cdecl FUN_141fbe430(const __m128& inX);
}

// src: PC_PDB_2019 0x141fbe430
__m128 __cdecl hkMath::FUN_141fbe430(const __m128& inX)
{
    __m128 x = inX;

    __m128 sign = _mm_and_ps(*(__m128*)DAT_142db9e00, x);
    __m128 xabs = _mm_andnot_ps(*(__m128*)DAT_142db9e00, x);

    __m128 inv_x = hkMath::quadReciprocal(x);
    inv_x = _mm_xor_ps(inv_x, *(__m128*)DAT_142db9e00);

    __m128 select = _mm_cmpgt_ps(xabs, *(__m128*)DAT_142db9e80);

    sign = _mm_or_ps(sign, *(__m128*)DAT_142db9e30);
    __m128 bias = _mm_and_ps(sign, select);

    x = _mm_or_ps(_mm_andnot_ps(select, x), _mm_and_ps(select, inv_x));

    __m128 z = _mm_mul_ps(x, x);
    __m128 zm = _mm_mul_ps(z, x);
    bias = _mm_add_ps(bias, x);

    __m128 y = _mm_add_ps(_mm_mul_ps(z, *(__m128*)DAT_142eab230), *(__m128*)DAT_142eab240);
    __m128 z0 = _mm_add_ps(z, *(__m128*)DAT_142eab250);
    __m128 z1 = _mm_add_ps(z, *(__m128*)DAT_142eab270);
    __m128 z2 = _mm_add_ps(z, *(__m128*)DAT_142eab290);
    __m128 y0 = _mm_add_ps(_mm_mul_ps(z0, z), *(__m128*)DAT_142eab260);
    __m128 y1 = _mm_add_ps(_mm_mul_ps(z1, z), *(__m128*)DAT_142eab280);
    __m128 y2 = _mm_add_ps(_mm_mul_ps(z2, z), *(__m128*)DAT_142eab2a0);
    y = _mm_mul_ps(zm, y);
    y0 = _mm_mul_ps(y1, y0);
    y2 = _mm_mul_ps(y, y2);
    y0 = _mm_add_ps(_mm_mul_ps(y0, y2), bias);

    return y0;
}
}   // namespace f4m_141fbe430

// @f4 0x141fbe6a0
namespace f4m_141fbe6a0 {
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

// src: PC_PDB_2019 0x141fbe6a0
void quadSinCos_141fbe6a0(__m128 inX, __m128& s, __m128& c) {
    __m128 x = _mm_andnot_ps(DAT_142db9e00, inX);
    __m128 sign_bit_sin = _mm_and_ps(inX, DAT_142db9e00);

    __m128 y = _mm_mul_ps(x, DAT_142db9e40);

    __m128i one = DAT_142db9ec0;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    __m128i emm4 = emm2;

    __m128i poly_i = _mm_and_si128(emm2, two);

    __m128i swap_sign_sin = _mm_and_si128(emm2, four);
    swap_sign_sin = _mm_slli_epi32(swap_sign_sin, 29);

    emm4 = _mm_sub_epi32(emm4, two);
    emm4 = _mm_andnot_si128(emm4, four);
    emm4 = _mm_slli_epi32(emm4, 29);

    sign_bit_sin = _mm_xor_ps(_mm_castsi128_ps(swap_sign_sin), sign_bit_sin);
    __m128 sign_bit_cos = _mm_castsi128_ps(emm4);

    __m128 xmm1 = _mm_mul_ps(y, DAT_142db9e50);
    __m128 xmm2 = _mm_mul_ps(y, DAT_142db9e60);
    __m128 xmm3 = _mm_mul_ps(y, DAT_142db9e70);
    x = _mm_add_ps(xmm1, x);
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
    __m128 tmp = DAT_142db9eb0;
    tmp = _mm_mul_ps(tmp, z);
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

    poly_i = _mm_cmpeq_epi32(poly_i, _mm_setzero_si128());
    __m128 poly_mask = _mm_castsi128_ps(poly_i);
    __m128 ysin2 = _mm_and_ps(poly_mask, y2);
    __m128 ysin1 = _mm_andnot_ps(poly_mask, y1);
    y2 = _mm_sub_ps(y2, ysin2);
    y1 = _mm_sub_ps(y1, ysin1);

    __m128 yc = _mm_add_ps(y2, y1);
    __m128 ys = _mm_add_ps(ysin1, ysin2);

    yc = _mm_min_ps(yc, DAT_142db9e80);
    ys = _mm_min_ps(ys, DAT_142db9e80);

    s = _mm_xor_ps(sign_bit_sin, ys);
    c = _mm_xor_ps(sign_bit_cos, yc);
}

}  // namespace hkMath
}   // namespace f4m_141fbe6a0

// @f4 0x141fbe820
namespace f4m_141fbe820 {
extern __m128 DAT_142db9e00;
extern __m128 DAT_142db9e80;
extern __m128 DAT_142db9eb0;
extern __m128 DAT_142db9e30;
extern __m128 DAT_142eab2b0;
extern __m128 DAT_142eab2c0;
extern __m128 DAT_142eab2d0;
extern __m128 DAT_142eab2e0;
extern __m128 DAT_142eab2f0;
extern __m128 DAT_142eab300;

// Four-lane arcsine: polynomial on |x| <= 0.5, half-angle identity above it.
// src: Havok 2014.1.0 SDK (hkSseMathFuncs.inl, quadAsin)
__m128 FUN_141fbe820(const __m128* input) {
    __m128 a = _mm_andnot_ps(DAT_142db9e00, *input);
    a = _mm_min_ps(DAT_142db9e80, a);
    __m128 sign = _mm_and_ps(DAT_142db9e00, *input);

    __m128 lessLimit = _mm_cmplt_ps(a, DAT_142eab2b0);

    __m128 zGT = _mm_mul_ps(DAT_142db9eb0, _mm_sub_ps(DAT_142db9e80, a));
    __m128 xGT = _mm_sqrt_ps(zGT);

    __m128 xLE = a;
    __m128 zLE = _mm_mul_ps(xLE, xLE);

    __m128 rangeMask = _mm_cmpgt_ps(a, DAT_142db9eb0);
    __m128 x = _mm_or_ps(_mm_andnot_ps(rangeMask, xLE), _mm_and_ps(rangeMask, xGT));
    __m128 z = _mm_or_ps(_mm_andnot_ps(rangeMask, zLE), _mm_and_ps(rangeMask, zGT));

    __m128 zz = _mm_mul_ps(DAT_142eab2c0, z);
    zz = _mm_add_ps(DAT_142eab2d0, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(DAT_142eab2e0, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(DAT_142eab2f0, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(DAT_142eab300, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_mul_ps(zz, x);
    zz = _mm_add_ps(zz, x);

    __m128 zzGT = _mm_add_ps(zz, zz);
    zzGT = _mm_sub_ps(DAT_142db9e30, zzGT);
    zz = _mm_or_ps(_mm_andnot_ps(rangeMask, zz), _mm_and_ps(rangeMask, zzGT));

    zz = _mm_or_ps(_mm_andnot_ps(lessLimit, zz), _mm_and_ps(lessLimit, a));

    return _mm_xor_ps(zz, sign);
}
}   // namespace f4m_141fbe820

// @f4 0x141fbe920
namespace f4m_141fbe920 {
extern const __m128 DAT_142db9e80;
extern const __m128 DAT_142db9e00;
extern const __m128 DAT_142eab2c0;
extern const __m128 DAT_142db9eb0;
extern const __m128 DAT_142eab2b0;
extern const __m128 DAT_142db9e30;
extern const __m128 DAT_142eab2d0;
extern const __m128 DAT_142eab2e0;
extern const __m128 DAT_142eab2f0;
extern const __m128 DAT_142eab300;

// Four-wide polynomial approximation with a half-angle reduction above one half.
__m128 FUN_141fbe920(__m128 value)
{
    __m128 magnitude = _mm_min_ps(DAT_142db9e80, _mm_andnot_ps(DAT_142db9e00, value));
    __m128 sign = _mm_and_ps(value, DAT_142db9e00);
    __m128 reduced = _mm_mul_ps(_mm_sub_ps(DAT_142db9e80, magnitude), DAT_142db9eb0);
    __m128 isSmall = _mm_cmplt_ps(magnitude, DAT_142eab2b0);
    __m128 isLarge = _mm_cmplt_ps(DAT_142db9eb0, magnitude);
    __m128 root = _mm_sqrt_ps(reduced);
    __m128 x = _mm_or_ps(_mm_and_ps(root, isLarge), _mm_andnot_ps(isLarge, magnitude));
    __m128 y = _mm_or_ps(_mm_andnot_ps(isLarge, _mm_mul_ps(magnitude, magnitude)), _mm_and_ps(isLarge, reduced));
    __m128 poly = _mm_mul_ps(DAT_142eab2c0, y);
    poly = _mm_mul_ps(_mm_add_ps(poly, DAT_142eab2d0), y);
    poly = _mm_mul_ps(_mm_add_ps(poly, DAT_142eab2e0), y);
    poly = _mm_mul_ps(_mm_add_ps(poly, DAT_142eab2f0), y);
    poly = _mm_mul_ps(_mm_add_ps(poly, DAT_142eab300), y);
    __m128 result = _mm_add_ps(_mm_mul_ps(poly, x), x);
    __m128 folded = _mm_or_ps(_mm_and_ps(_mm_sub_ps(DAT_142db9e30, _mm_add_ps(result, result)), isLarge), _mm_andnot_ps(isLarge, result));
    __m128 selected = _mm_or_ps(_mm_andnot_ps(isSmall, folded), _mm_and_ps(isSmall, magnitude));
    return _mm_sub_ps(DAT_142db9e30, _mm_xor_ps(selected, sign));
}
}   // namespace f4m_141fbe920

// @f4 0x141fbea40
namespace f4m_141fbea40 {
// src: PC_PDB_2019 0x14187a520

extern "C" {
extern const __m128 DAT_142db9e00;   // 0x80000000 in every lane (sign mask)
extern const __m128 DAT_142db9e30;   // pi/2 in every lane
extern const __m128 DAT_142db9e80;   // 1.0f in every lane
extern const __m128 DAT_142db9eb0;   // 0.5f in every lane
extern const __m128 DAT_142eab2b0;   // linearLimit: below it FUN_141fbea40(x) == pi/2 - x
extern const __m128 DAT_142eab2c0;   // coeff4
extern const __m128 DAT_142eab2d0;   // coeff3
extern const __m128 DAT_142eab2e0;   // coeff2
extern const __m128 DAT_142eab2f0;   // coeff1
extern const __m128 DAT_142eab300;   // coeff0
}

namespace hkMath {
__m128 FUN_141fbea40(float r)
{
    __m128 v = _mm_load_ss(&r);                             // the unit homes the float
    __m128 mag = _mm_andnot_ps(DAT_142db9e00, v);              // |r|
    __m128 sign = _mm_and_ps(DAT_142db9e00, v);                // sign bits kept for the end
    __m128 x = _mm_min_ps(DAT_142db9e80, mag);                 // clamp magnitude to 1

    __m128 oneMinusX = _mm_sub_ps(DAT_142db9e80, x);
    __m128 linear = _mm_cmplt_ps(x, DAT_142eab2b0);            // x inside the linear region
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
    __m128 p = poly5(red, &DAT_142eab2c0);

    __m128 s = _mm_add_ps(_mm_mul_ps(p, arg), arg);            // arg * (1 + p)
    __m128 wide = _mm_sub_ps(DAT_142db9e30, _mm_add_ps(s, s)); // pi/2 - 2s

    __m128 asin = _mm_or_ps(_mm_and_ps(wide, big), _mm_andnot_ps(big, s));
    asin = _mm_or_ps(_mm_andnot_ps(linear, asin), _mm_and_ps(x, linear));
    asin = _mm_xor_ps(asin, sign);

    return _mm_sub_ps(DAT_142db9e30, asin);                    // FUN_141fbea40 = pi/2 - asin
}
} // namespace hkMath
}   // namespace f4m_141fbea40

// @f4 0x141fbeb60
namespace f4m_141fbeb60 {
extern "C" void FUN_142035240();
extern "C" void FUN_142034e10(void* self);
extern "C" char DAT_146577400;

extern "C" void* FUN_141fbeb60(void* base, uint32_t* offsets, uint32_t index, uint32_t extra)
{
    if (DAT_146577400 == 0) {
        FUN_142035240();
        FUN_142034e10(&DAT_146577400);
        if (DAT_146577400 == 0) {
            return nullptr;
        }
    }
    uint64_t off = offsets[index];
    uint64_t e = extra;
    e &= 0x7FFFFFFFULL;
    return reinterpret_cast<void*>(off + reinterpret_cast<uint64_t>(base) + e);
}
}   // namespace f4m_141fbeb60

// @f4 0x141fbebe0
namespace f4m_141fbebe0 {
extern "C" {
extern const __m128 DAT_142eab180;
extern const __m128i DAT_142eab340;
}

class hkaSignedQuaternion
{
public:
    static void packSignedQuaternion16(const hkQuaternionf* in, unsigned char* out);
};

// src: PC_PDB_2019 0x141fbebe0
void hkaSignedQuaternion::packSignedQuaternion16(const hkQuaternionf* in, unsigned char* out)
{
    static __declspec(align(16)) const hkUint32 two31[4] = { 0x4F000000, 0x4F000000, 0x4F000000, 0x4F000000 };
    const __m128 scaled = _mm_mul_ps(in->m_vec.getQuad(), g_vectorfConstants[HK_QUADREAL_7]);
    const __m128i overflow = _mm_castps_si128(_mm_cmple_ps(*reinterpret_cast<const __m128*>(&two31), scaled));
    const __m128i truncated = _mm_cvttps_epi32(scaled);
    const __m128i biased = _mm_add_epi32(_mm_xor_si128(overflow, truncated), DAT_142eab340);

    const __m128i low = _mm_and_si128(_mm_castps_si128(DAT_142eab180), biased);
    const __m128i high = _mm_andnot_si128(_mm_castps_si128(DAT_142eab180), _mm_slli_epi32(biased, 4));
    const __m128i nibbles = _mm_or_si128(high, low);
    const __m128i words = _mm_packs_epi32(nibbles, nibbles);
    const __m128i bytes = _mm_packus_epi16(words, words);

    unsigned char quantized[4];
    _mm_store_ss(reinterpret_cast<float*>(quantized), _mm_castsi128_ps(bytes));
    for (int i = 0; i < 2; ++i)
    {
        out[i] = quantized[i << 1] | quantized[i * 2 + 1];
    }
}
}   // namespace f4m_141fbebe0

// @f4 0x141fbeda0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatOne")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_pi")
#pragma push_macro("hkSse_piOver2")
#pragma push_macro("hkSse_signMask")
namespace f4m_141fbeda0 {
#define hkSse_signMask DAT_142db9e00
#define hkSse_pi DAT_142db9e10
#define hkSse_piOver2 DAT_142db9e30
#define hkSse_floatOne DAT_142db9e80
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

class hkaSignedQuaternion {
public:
    static void packSignedQuaternion32(const hkQuaternionf* in, unsigned char* out8);
};

// src: PC_PDB_2019 0x141fbeda0
void hkaSignedQuaternion::packSignedQuaternion32(const hkQuaternionf* in, unsigned char* out8)
{
    hkUint32* output = reinterpret_cast<hkUint32*>(out8);
    if (in->m_vec.allExactlyEqualZero<3>()) {
        *output = 0;
        return;
    }
    *output = static_cast<hkUint32>(in->m_vec.lessZero().getMask()) << 28;

    hkVector4f axis;
    axis.setAbs(in->m_vec);
    hkSimdFloat32 w = axis.getComponent<3>();
    axis.normalize<3>();
    hkSimdFloat32 scale = hkSimdFloat32::getConstant<HK_QUADREAL_2>() / hkSimdFloat32::getConstant<HK_QUADREAL_PI>();
    hkSimdFloat32 theta;
    theta.setFromFloat(hkMath::acos(axis.getComponent<2>().getReal()));
    hkSimdFloat32 rings;
    rings.setFromFloat(511.0f);
    int ring;
    (theta * scale * rings + hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>()).storeSaturateInt32(&ring);
    hkSimdFloat32 azimuth = hkVector4fUtil::atan2(axis);
    if (axis.allExactlyEqualZero<2>()) {
        azimuth.setZero();
    }
    hkSimdFloat32 radius;
    radius.setFromInt32(ring);
    int longitude;
    ((radius + radius) * (scale * azimuth) + hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>()).storeSaturateInt32(&longitude);
    *output |= longitude + ring * ring;
    hkSimdFloat32 magnitude = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - w;
    hkSimdFloat32 root = magnitude.sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    hkSimdFloat32 steps;
    steps.setFromFloat(1023.0f);
    int quantizedW;
    (steps * root + hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>()).storeSaturateInt32(&quantizedW);
    *output |= static_cast<hkUint32>(quantizedW) << 18;
}
}   // namespace f4m_141fbeda0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatOne")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_pi")
#pragma pop_macro("hkSse_piOver2")
#pragma pop_macro("hkSse_signMask")
