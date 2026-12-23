// src/f4staging/f4blk_1400d0000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1400d8970
namespace f4m_1400d8970 {
// FUN_1400d8970: wraps *a_value into the range [a_min, a_max] using the floating-point
// remainder of its distance from a_min. Leaves it alone when the range is inverted.

float FUN_142936d50(float a_x, float a_y);

void FUN_1400d8970(float* a_value, float a_min, float a_max)
{
    if (a_min > a_max) {
        return;
    }
    float value = *a_value;
    if (value > a_max) {
        *a_value = FUN_142936d50(value - a_min, a_max - a_min) + a_min;
    } else if (value < a_min) {
        *a_value = FUN_142936d50(value - a_min, a_max - a_min) + a_max;
    }
}
}   // namespace f4m_1400d8970
