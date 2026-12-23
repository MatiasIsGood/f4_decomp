// src/f4staging/f4blk_142b50000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x142b51420
namespace f4m_142b51420 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_146736288;

void FUN_142b51420()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_146736288 = result;
}
}   // namespace f4m_142b51420

// @f4 0x142b51440
namespace f4m_142b51440 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_14673628c;

void FUN_142b51440()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_14673628c = result;
}
}   // namespace f4m_142b51440

// @f4 0x142b51490
namespace f4m_142b51490 {
extern float DAT_1467362a0;

void FUN_142b51490()
{
    const float scaleSquared = 0.9590659737586975f;
    const float reference = 1.000311017036438f;
    DAT_1467362a0 = reference / sqrtf(scaleSquared);
}
}   // namespace f4m_142b51490

// @f4 0x142b514b0
namespace f4m_142b514b0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_1467362a4;

void FUN_142b514b0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_1467362a4 = result;
}
}   // namespace f4m_142b514b0

// @f4 0x142b51500
namespace f4m_142b51500 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_1467362b8;

void FUN_142b51500()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_1467362b8 = result;
}
}   // namespace f4m_142b51500

// @f4 0x142b51520
namespace f4m_142b51520 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_1467362bc;

void FUN_142b51520()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_1467362bc = result;
}
}   // namespace f4m_142b51520
