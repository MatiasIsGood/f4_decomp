// src/f4staging/f4blk_141690000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x14169a0a0
namespace f4m_14169a0a0 {
struct hkVector4f
{
    __m128 quad;
};

struct hkSimdFloat32
{
    __m128 real;
};

struct hkQuaternionf
{
    hkVector4f vec;

    void FUN_14169a0d0(const hkVector4f& axis, const hkSimdFloat32& angle);
    void FUN_14169a0a0(const hkVector4f& axis, float angle);
};

// Sets the rotation from an axis and a scalar angle by splatting the angle into all four lanes.
void hkQuaternionf::FUN_14169a0a0(const hkVector4f& axis, float angle)
{
    hkSimdFloat32 splat;
    splat.real = _mm_load_ss(&angle);
    splat.real = _mm_shuffle_ps(splat.real, splat.real, 0);
    FUN_14169a0d0(axis, splat);
}
}   // namespace f4m_14169a0a0

// @f4 0x14169a270
namespace f4m_14169a270 {
// src: PC_PDB_2019 0x14169a270 (declaration types; members are read and written at byte offsets)

extern __m128 DAT_142db9e10;
extern __m128 DAT_142db9e20;
extern __m128 DAT_142db9e40;
extern __m128 DAT_142dc0150;
extern __m128 DAT_142dc0160;
extern __m128 DAT_142dc01d0;
extern __m128 DAT_143828570;

void FUN_14169a270(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    *(__m128*)(self) = _mm_shuffle_ps(_mm_mul_ps(_mm_shuffle_ps(_mm_add_ps(_mm_mul_ps(_mm_sub_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), DAT_142dc0150), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20)), DAT_142db9e40))), 1), 1)), _mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), DAT_142dc0150), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20)), DAT_142db9e40))), _mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), DAT_142dc0150), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20)), DAT_142db9e40))), DAT_142dc0160), _mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), DAT_142dc0150), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20)), DAT_142db9e40))), _mm_add_ps(_mm_mul_ps(_mm_sub_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), DAT_142dc0150), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20)), DAT_142db9e40))), 1), 1)), _mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), DAT_142dc0150), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20)), DAT_142db9e40))), _mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), DAT_142dc0150), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20)), DAT_142db9e40))), DAT_142dc0160), _mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), DAT_142dc0150), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20)), DAT_142db9e40))), 0x0), *(__m128*)(a1)), _mm_unpackhi_ps(_mm_mul_ps(_mm_shuffle_ps(_mm_add_ps(_mm_mul_ps(_mm_sub_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), DAT_142dc0150), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20)), DAT_142db9e40))), 1), 1)), _mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), DAT_142dc0150), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20)), DAT_142db9e40))), _mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), DAT_142dc0150), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20)), DAT_142db9e40))), DAT_142dc0160), _mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), DAT_142dc0150), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20)), DAT_142db9e40))), _mm_add_ps(_mm_mul_ps(_mm_sub_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), DAT_142dc0150), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20)), DAT_142db9e40))), 1), 1)), _mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), DAT_142dc0150), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20)), DAT_142db9e40))), _mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), DAT_142dc0150), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20)), DAT_142db9e40))), DAT_142dc0160), _mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), DAT_142dc0150), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20)), DAT_142db9e40))), 0x0), *(__m128*)(a1)), _mm_shuffle_ps(_mm_add_ps(_mm_mul_ps(_mm_sub_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), DAT_142dc0150), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20)), DAT_142db9e40))), 1), 1)), _mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), DAT_142dc0150), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20)), DAT_142db9e40))), _mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), DAT_142dc0150), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20)), DAT_142db9e40))), DAT_142dc0160), _mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), DAT_142dc0150), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20)), DAT_142db9e40))), _mm_add_ps(_mm_mul_ps(_mm_sub_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), DAT_142dc0150), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20)), DAT_142db9e40))), 1), 1)), _mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), DAT_142dc0150), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20)), DAT_142db9e40))), _mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), DAT_142dc0150), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20)), DAT_142db9e40))), DAT_142dc0160), _mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20))), DAT_142dc0150), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), DAT_142dc01d0), DAT_142db9e10), DAT_142db9e20)), DAT_142db9e40))), 0x55)), 0xc4);
}
}   // namespace f4m_14169a270

// @f4 0x14169a300
namespace f4m_14169a300 {
// src: PC_PDB_2019 0x14169a300
struct hkQuaternionf
{
    __m128 m_vec;

    void setFromEulerAngles(float roll, float pitch, float yaw);
};

void FUN_14169a360(hkQuaternionf* self, const __m128* rollVec, const __m128* pitchVec, const __m128* yawVec);

// src: PC_PDB_2019 0x14169a300
void hkQuaternionf::setFromEulerAngles(float roll, float pitch, float yaw)
{
    __m128 yawVec = _mm_shuffle_ps(_mm_load_ss(&yaw), _mm_load_ss(&yaw), 0);
    __m128 pitchVec = _mm_shuffle_ps(_mm_load_ss(&pitch), _mm_load_ss(&pitch), 0);
    __m128 rollVec = _mm_shuffle_ps(_mm_load_ss(&roll), _mm_load_ss(&roll), 0);
    FUN_14169a360(this, &rollVec, &pitchVec, &yawVec);
}
}   // namespace f4m_14169a300

// @f4 0x14169aa80
namespace f4m_14169aa80 {
struct hkVector4f {
    float x;
    float y;
    float z;
    float w;
};

// src: Havok 2014.1.0 SDK
struct hkRotationf {
    hkVector4f column0;
    hkVector4f column1;
    hkVector4f column2;

    float operator()(int row, int col) const
    {
        return (&column0.x)[col * 4 + row];
    }
};

__declspec(align(16)) struct hkQuaternionf {
    float x;
    float y;
    float z;
    float w;
};

// src: Havok 2014.1.0 SDK (hkMath::sqrt)
static float hkSqrt(const float r)
{
    const __m128 s = _mm_sqrt_ss(_mm_load_ss(&r));
    return _mm_cvtss_f32(s);
}

// Sets the quaternion from an orthonormal rotation matrix.
// src: Havok 2014.1.0 SDK (hkQuaternion_setFromRotationFpu)
void FUN_14169aa80(hkQuaternionf* quaternion, const hkRotationf* r)
{
    const float trace = (*r)(0, 0) + (*r)(1, 1) + (*r)(2, 2);
    const float half = 0.5f;

    __declspec(align(16)) float v[4];
    if (trace > 0.0f) {
        float s = hkSqrt(trace + 1.0f);
        float t = half / s;
        v[0] = ((*r)(2, 1) - (*r)(1, 2)) * t;
        v[1] = ((*r)(0, 2) - (*r)(2, 0)) * t;
        v[2] = ((*r)(1, 0) - (*r)(0, 1)) * t;
        v[3] = half * s;
    } else {
        const int next[] = {1, 2, 0};
        int i = 0;

        if ((*r)(1, 1) > (*r)(0, 0))
            i = 1;
        if ((*r)(2, 2) > (*r)(i, i))
            i = 2;

        int j = next[i];
        int k = next[j];

        float s = hkSqrt((*r)(i, i) - ((*r)(j, j) + (*r)(k, k)) + 1.0f);
        float t = half / s;

        v[i] = half * s;
        v[3] = ((*r)(k, j) - (*r)(j, k)) * t;
        v[j] = ((*r)(j, i) + (*r)(i, j)) * t;
        v[k] = ((*r)(k, i) + (*r)(i, k)) * t;
    }

    _mm_store_ps(&quaternion->x, _mm_load_ps(v));
}
}   // namespace f4m_14169aa80
