// src/f4staging/f4blk_142900000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x14290a030
namespace f4m_14290a030 {
// The count bits starting at bit index of the word array (the field may span two words).
uint32_t FUN_14290a030(const uint32_t* words, int index, uint32_t count)
{
    uint32_t word = index >> 5;
    uint32_t shift = index & 0x1F;
    return ((~((1 << (0x1F - shift)) - 1) & (words[word + 1] << (0x20 - shift))) | (words[word] >> shift)) & ((1 << count) - 1);
}
}   // namespace f4m_14290a030

// @f4 0x14290a130
namespace f4m_14290a130 {
struct Node_14290a130
{
    uint32_t bits;              // 0x00 (split axis * 2 in bits 29..31)
    uint32_t split : 16;        // 0x04
    uint32_t extra : 16;
    uint16_t lo1;               // 0x08
    uint16_t hi1;               // 0x0a
    uint16_t lo2;               // 0x0c
    uint16_t hi2;               // 0x0e
};

void FUN_14290a130(const Node_14290a130* node, int* hi, int* lo)
{
    int axis = (int)((node->bits >> 29) & 6) / 2;
    hi[axis] = lo[axis] = node->split;
    int axis1 = (1 << axis) & 3;
    hi[axis1] = node->hi1;
    lo[axis1] = node->lo1;
    int axis2 = (1 << axis1) & 3;
    hi[axis2] = node->hi2;
    lo[axis2] = node->lo2;
}
}   // namespace f4m_14290a130

// @f4 0x14290a1c0
namespace f4m_14290a1c0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// Packed blend weights for a compressed pair of transforms (reasoned name).
struct PackedBlendWeights {
    uint32_t header;     // top bits select the first axis
    uint16_t baseWeight;
    uint16_t pad6;
    uint32_t weightsLow;
    uint32_t weightsHigh;
};

extern __m128 DAT_146733700;
extern float DAT_142c48d60;

// Blends two float triples with packed weights, writing the two offset results.
void FUN_14290a1c0(const PackedBlendWeights* packed, const float* from, const float* to, float offset,
                   float* outMinus, float* outPlus)
{
    __declspec(align(16)) float cleared[4];
    _mm_store_ps(cleared, _mm_setzero_ps());
    const float step = offset;
    int a = (int)(packed->header >> 29 & 6) >> 1;
    _mm_store_ss(&offset, _mm_mul_ps(_mm_cvtepi32_ps(_mm_set1_epi32(packed->baseWeight)), DAT_146733700));
    __m128 w = _mm_mul_ps(_mm_cvtepi32_ps(_mm_set_epi32(packed->weightsHigh & 0xffff, packed->weightsHigh >> 16, packed->weightsLow & 0xffff, packed->weightsLow >> 16)), DAT_146733700);
    const float one = DAT_142c48d60;
    float base = offset;
    float r = (one - base) * from[a] + base * to[a];
    outPlus[a] = r;
    outMinus[a] = r;

    int b = (a + 1) % 3;
    int c = (b + 1) % 3;
    int idx = a;
    for (int k = 0; k < 2; k++) {
        idx = (idx + 1) % 3;
        float lo = w.m128_f32[2 * k];
        float hi = w.m128_f32[2 * k + 1];
        outMinus[idx] = (one - lo) * from[idx] + lo * to[idx] - step;
        outPlus[idx] = (one - hi) * from[idx] + hi * to[idx] + step;
    }
}
}   // namespace f4m_14290a1c0
