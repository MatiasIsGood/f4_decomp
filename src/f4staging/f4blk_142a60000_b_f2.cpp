// src/f4staging/f4blk_142a60000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x142a6be50
namespace f4m_142a6be50 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern float DAT_142d055b0;
extern float DAT_142d055b4;
extern float DAT_145a58568;

void FUN_142a6be50()
{
    DAT_145a58568 = DAT_142d055b4 / sqrtf(DAT_142d055b0);
}
}   // namespace f4m_142a6be50

// @f4 0x142a6be70
namespace f4m_142a6be70 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern float DAT_142c5d278;
extern float DAT_142d055b0;
extern float DAT_142d055b4;
extern float DAT_145a58104;

void FUN_142a6be70()
{
    float base = DAT_142d055b0;
    float numerator = DAT_142c5d278;
    float divisor = sqrtf(base) * base;
    DAT_145a58104 = numerator / divisor * DAT_142d055b4;
}
}   // namespace f4m_142a6be70
