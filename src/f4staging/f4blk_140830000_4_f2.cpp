// src/f4staging/f4blk_140830000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <math.h>

// @f4 0x140834280
namespace f4m_140834280 {
struct Quaternion
{
    float w, x, y, z;
};
struct PackedTransform
{
    __m128 translation;
    float x, y, z, w;
    __m128 scale;
};
struct AlignedTransform
{
    __m128 basis[3];
    __m128 translationAndScale;
};


extern const __m128 DAT_142c49380;
extern const __m128 DAT_142c49390;
void FUN_1401a27b0(const Quaternion* rotation, AlignedTransform* output);

AlignedTransform* FUN_140834280(AlignedTransform* output, const PackedTransform* input)
{
    Quaternion rotation;
    rotation.x = input->x;
    rotation.w = input->w;
    rotation.y = input->y;
    rotation.z = input->z;
    float inverseLength = 1.0f / sqrtf(rotation.w * rotation.w + rotation.x * rotation.x + rotation.y * rotation.y + rotation.z * rotation.z);
    rotation.w *= inverseLength;
    rotation.x *= inverseLength;
    rotation.y *= inverseLength;
    rotation.z *= inverseLength;
    FUN_1401a27b0(&rotation, output);
    __m128 scale = _mm_and_ps(_mm_shuffle_ps(input->scale, input->scale, 0), DAT_142c49390);
    __m128 translation = _mm_and_ps(input->translation, DAT_142c49380);
    output->translationAndScale = _mm_castsi128_ps(_mm_or_si128(_mm_castps_si128(scale), _mm_castps_si128(translation)));
    return output;
}
}   // namespace f4m_140834280
