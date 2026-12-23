// src/f4staging/f4blk_142af0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x142af67e0
namespace f4m_142af67e0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_146541ee0;

void FUN_142af67e0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_146541ee0 = result;
}
}   // namespace f4m_142af67e0

// @f4 0x142af6800
namespace f4m_142af6800 {
extern float DAT_146541ee4;

void FUN_142af6800()
{
    const float exponentBase = 0.9590659737586975f;
    const float scale = 1.000311017036438f;
    DAT_146541ee4 = (-0.5f / (sqrtf(exponentBase) * exponentBase)) * scale;
}
}   // namespace f4m_142af6800

// @f4 0x142af6d90
namespace f4m_142af6d90 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_1465422b0;

void FUN_142af6d90()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_1465422b0 = result;
}
}   // namespace f4m_142af6d90

// @f4 0x142af6db0
namespace f4m_142af6db0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_1465422b4;

void FUN_142af6db0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_1465422b4 = result;
}
}   // namespace f4m_142af6db0
