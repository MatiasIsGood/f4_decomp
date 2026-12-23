// src/f4staging/f4blk_142ae0000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <cmath>

// @f4 0x142ae1720
namespace f4m_142ae1720 {
extern float DAT_142d055b0;
extern float DAT_142d055b4;
extern float DAT_145b06964;

// Stores the factor globals' ratio, scaled by the square root of the first.
void FUN_142ae1720()
{
    float divisor = DAT_142d055b0;
    float factor = DAT_142d055b4;
    DAT_145b06964 = factor / sqrtf(divisor);
}
}   // namespace f4m_142ae1720

// @f4 0x142ae1740
namespace f4m_142ae1740 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_145b06944;

void FUN_142ae1740()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_145b06944 = result;
}
}   // namespace f4m_142ae1740
