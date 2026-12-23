// src/f4staging/f4blk_141ae0000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141aedff0
namespace f4m_141aedff0 {
extern "C" float __cdecl log10f(float value);

// src: reasoned; a linear gain in decibels (20 * log10), or -FLT_MAX for silence. Name unknown.
float FUN_141aedff0(float gain)
{
    if (gain != 0.0f) {
        return log10f(gain) * 20.0f;
    }
    return -3.402823466e+38f;
}
}   // namespace f4m_141aedff0
