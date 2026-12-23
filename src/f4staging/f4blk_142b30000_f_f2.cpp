// src/f4staging/f4blk_142b30000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x142b3ffa0
namespace f4m_142b3ffa0 {
extern float DAT_142d055b0;
extern float DAT_142d055b4;
extern float DAT_146595058;

// Stores the factor globals' ratio, scaled by the square root of the first.
void FUN_142b3ffa0()
{
    float divisor = DAT_142d055b0;
    float factor = DAT_142d055b4;
    DAT_146595058 = factor / sqrtf(divisor);
}
}   // namespace f4m_142b3ffa0

// @f4 0x142b3ffc0
namespace f4m_142b3ffc0 {
extern float DAT_142d055b0;
extern float DAT_142c5d278;
extern float DAT_142d055b4;
extern float DAT_14659503c;

void FUN_142b3ffc0()
{
    float value = DAT_142d055b0;
    float numerator = DAT_142c5d278;
    float denominator = sqrtf(value) * value;
    DAT_14659503c = (numerator / denominator) * DAT_142d055b4;
}
}   // namespace f4m_142b3ffc0
