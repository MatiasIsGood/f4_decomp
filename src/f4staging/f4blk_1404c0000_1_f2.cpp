// src/f4staging/f4blk_1404c0000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x1404c17e0
namespace f4m_1404c17e0 {
uint8_t FUN_1404c17e0(uint64_t arg1)
{
    const float value31 = *reinterpret_cast<const float*>(arg1 + 0xc);
    if (!(_mm_cvtss_f32(_mm_setzero_ps()) == value31)) {
        return 1;
    } else {
        return 0;
    }
}
}   // namespace f4m_1404c17e0
