// src/f4staging/f4blk_142af0000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cmath>

// @f4 0x142af5780
namespace f4m_142af5780 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_14609be18;

void FUN_142af5780()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_14609be18 = result;
}
}   // namespace f4m_142af5780

// @f4 0x142af57a0
namespace f4m_142af57a0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_14609bdfc;

void FUN_142af57a0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_14609bdfc = result;
}
}   // namespace f4m_142af57a0

// @f4 0x142af5b80
namespace f4m_142af5b80 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float DAT_1461ddc90;

void FUN_142af5b80()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    DAT_1461ddc90 = result;
}
}   // namespace f4m_142af5b80

// @f4 0x142af5ba0
namespace f4m_142af5ba0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float DAT_1461ddc94;

void FUN_142af5ba0()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    DAT_1461ddc94 = result;
}
}   // namespace f4m_142af5ba0
