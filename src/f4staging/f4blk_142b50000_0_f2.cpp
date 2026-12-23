// src/f4staging/f4blk_142b50000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cmath>

// @f4 0x142b50500
namespace f4m_142b50500 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_146733834;

void FUN_142b50500()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_146733834 = result;
}
}   // namespace f4m_142b50500

// @f4 0x142b50520
namespace f4m_142b50520 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_146733838;

void FUN_142b50520()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_146733838 = result;
}
}   // namespace f4m_142b50520
