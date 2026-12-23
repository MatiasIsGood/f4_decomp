// src/f4staging/f4blk_142b10000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x142b154f0
namespace f4m_142b154f0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_146577f08;

void FUN_142b154f0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_146577f08 = result;
}
}   // namespace f4m_142b154f0

// @f4 0x142b15510
namespace f4m_142b15510 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_146577f0c;

void FUN_142b15510()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_146577f0c = result;
}
}   // namespace f4m_142b15510

// @f4 0x142b15c10
namespace f4m_142b15c10 {
// Two tuning constants and the slot the derived value is written back to.
extern float DAT_142d055b0;
extern float DAT_142d055b4;
extern float DAT_146578a10;

// Divides the second constant by the square root of the first and stores the result.
void FUN_142b15c10() {
    DAT_146578a10 = DAT_142d055b4 / sqrtf(DAT_142d055b0);
}
}   // namespace f4m_142b15c10

// @f4 0x142b15c30
namespace f4m_142b15c30 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_146578a14;

void FUN_142b15c30()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_146578a14 = result;
}
}   // namespace f4m_142b15c30
