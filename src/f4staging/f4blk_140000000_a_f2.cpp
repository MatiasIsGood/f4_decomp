// src/f4staging/f4blk_140000000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14000af60
namespace f4m_14000af60 {
float FUN_14000af60(float* v)
{
    float a = v[0] * v[0];
    float b = v[1] * v[1];
    float c = v[2] * v[2];
    return sqrtf(a + b + c);
}
}   // namespace f4m_14000af60

// @f4 0x14000afa0
namespace f4m_14000afa0 {
// Square root of a float.
float NiSqrt(float value)
{
    return sqrtf(value);
}
}   // namespace f4m_14000afa0
