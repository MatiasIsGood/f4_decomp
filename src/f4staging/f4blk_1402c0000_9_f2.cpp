// src/f4staging/f4blk_1402c0000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x1402c98e0
namespace f4m_1402c98e0 {
float FUN_1402c9910(uint64_t);

extern float DAT_14371b558;

float FUN_1402c98e0(uint64_t arg1)
{
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arg1 + 0xb0);
    const float callResult181 = FUN_1402c9910((value41 != 0) ? value41 : arg1);
    if (callResult181 != _mm_cvtss_f32(_mm_setzero_ps())) {
        return callResult181;
    } else {
        const float value311 = DAT_14371b558;
        return value311;
    }
}
}   // namespace f4m_1402c98e0
