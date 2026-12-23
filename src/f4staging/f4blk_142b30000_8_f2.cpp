// src/f4staging/f4blk_142b30000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x142b38290
namespace f4m_142b38290 {
extern float DAT_142d055b0;
extern float DAT_142d055b4;
extern float DAT_146593c00;

// Stores the factor globals' ratio, scaled by the square root of the first.
void FUN_142b38290()
{
    float divisor = DAT_142d055b0;
    float factor = DAT_142d055b4;
    DAT_146593c00 = factor / sqrtf(divisor);
}
}   // namespace f4m_142b38290

// @f4 0x142b382b0
namespace f4m_142b382b0 {
extern float DAT_142d055b0;
extern float DAT_142c5d278;
extern float DAT_142d055b4;
extern float DAT_146593c04;

void FUN_142b382b0()
{
    float value = DAT_142d055b0;
    float numerator = DAT_142c5d278;
    float denominator = sqrtf(value) * value;
    DAT_146593c04 = (numerator / denominator) * DAT_142d055b4;
}
}   // namespace f4m_142b382b0
