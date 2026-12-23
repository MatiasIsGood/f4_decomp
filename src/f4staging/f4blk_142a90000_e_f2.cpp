// src/f4staging/f4blk_142a90000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x142a9e060
namespace f4m_142a9e060 {
extern float DAT_142d055b0;
extern float DAT_142d055b4;
extern float DAT_145a73858;

// Stores the factor globals' ratio, scaled by the square root of the first.
void FUN_142a9e060()
{
    float divisor = DAT_142d055b0;
    float factor = DAT_142d055b4;
    DAT_145a73858 = factor / sqrtf(divisor);
}
}   // namespace f4m_142a9e060

// @f4 0x142a9e080
namespace f4m_142a9e080 {
extern float DAT_142d055b0;
extern float DAT_142c5d278;
extern float DAT_142d055b4;
extern float DAT_145a7383c;

void FUN_142a9e080()
{
    float value = DAT_142d055b0;
    float numerator = DAT_142c5d278;
    float denominator = sqrtf(value) * value;
    DAT_145a7383c = (numerator / denominator) * DAT_142d055b4;
}
}   // namespace f4m_142a9e080
