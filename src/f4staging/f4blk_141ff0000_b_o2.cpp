// src/f4staging/f4blk_141ff0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x141ffb620
namespace f4m_141ffb620 {
extern "C" const __m128i DAT_142ea1b10;
extern "C" void FUN_141ffa870(void*);
extern "C" void FUN_141ffaad0(void*, const void*, const void*);

struct Simd { __m128i v[4]; void setSub(const Simd& a, const Simd& b); };

// src: PC_PDB_2019 0x141ffb620
void Simd::setSub(const Simd& a, const Simd& b)
{
    __m128i mask = _mm_load_si128(&DAT_142ea1b10);
    Simd negB;
    negB.v[0] = _mm_andnot_si128(b.v[0], mask);
    negB.v[1] = _mm_andnot_si128(b.v[1], mask);
    negB.v[2] = _mm_andnot_si128(b.v[2], mask);
    negB.v[3] = _mm_andnot_si128(b.v[3], mask);
    FUN_141ffa870(&negB);
    FUN_141ffaad0(this, &a, &negB);
}
}   // namespace f4m_141ffb620
