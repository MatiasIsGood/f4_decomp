// src/f4staging/f4blk_142390000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x142397920
namespace f4m_142397920 {
extern "C" float FUN_1423738b0(float a1, float a2, float a3, float a4, float a5, float a6);

// src: reasoned name — forwards the six values and returns the magnitude.
float FUN_142397920(float a1, float a2, float a3, float a4, float a5, float a6)
{
    float result = FUN_1423738b0(a1, a2, a3, a4, a5, a6);
    return fabsf(result);
}
}   // namespace f4m_142397920
