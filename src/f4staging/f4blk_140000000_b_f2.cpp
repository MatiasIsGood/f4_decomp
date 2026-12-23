// src/f4staging/f4blk_140000000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14000b210
namespace f4m_14000b210 {
// FUN_14000b210: square root of a single-precision value (src: reasoned from sqrtss in disasm).
// Plain leaf: sqrtss xmm0, xmm0; ret.
float FUN_14000b210(float value)
{
    return sqrtf(value);
}
}   // namespace f4m_14000b210
