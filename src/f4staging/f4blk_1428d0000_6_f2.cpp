// src/f4staging/f4blk_1428d0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1428d6360
namespace f4m_1428d6360 {
// src: reasoned name — evaluates the transfer curve.
float FUN_1428d6360(void* unused, float x, float value)
{
    if (x < 0.001f)
        return 0.0f;

    if (x > 0.999f)
        return 1.0f;

    float exponent = logf(1.0f - value) * -1.442695f;

    if (x < 0.5f)
    {
        x *= 2.0f;
        return powf(x, exponent) * 0.5f;
    }

    float base = (1.0f - x) * 2.0f;
    return 1.0f - powf(base, exponent) * 0.5f;
}
}   // namespace f4m_1428d6360
