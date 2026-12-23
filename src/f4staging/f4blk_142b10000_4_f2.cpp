// src/f4staging/f4blk_142b10000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cmath>

// @f4 0x142b14ef0
namespace f4m_142b14ef0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_1465774a8;

void FUN_142b14ef0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_1465774a8 = result;
}
}   // namespace f4m_142b14ef0

// @f4 0x142b14f10
namespace f4m_142b14f10 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_1465774ac;

void FUN_142b14f10()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_1465774ac = result;
}
}   // namespace f4m_142b14f10

// @f4 0x142b14fb0
namespace f4m_142b14fb0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_146577cbc;

void FUN_142b14fb0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_146577cbc = result;
}
}   // namespace f4m_142b14fb0

// @f4 0x142b14fd0
namespace f4m_142b14fd0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_146577cc0;

void FUN_142b14fd0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_146577cc0 = result;
}
}   // namespace f4m_142b14fd0
