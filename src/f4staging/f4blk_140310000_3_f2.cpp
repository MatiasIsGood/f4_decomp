// src/f4staging/f4blk_140310000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1403132a0
namespace f4m_1403132a0 {
// The smaller of two floats.
float NiMin(float a, float b)
{
    return a < b ? a : b;
}
}   // namespace f4m_1403132a0
