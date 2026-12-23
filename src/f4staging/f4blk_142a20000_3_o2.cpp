// src/f4staging/f4blk_142a20000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a23df0
namespace f4m_142a23df0 {
extern float DAT_1459dbb88;
extern float DAT_1459dbb8c;

void FUN_142a23df0()
{
    DAT_1459dbb8c = DAT_1459dbb88;
}
}   // namespace f4m_142a23df0

// @f4 0x142a23e10
namespace f4m_142a23e10 {
extern float DAT_1459dbb88;
extern float DAT_1459dbb90;

void FUN_142a23e10()
{
    DAT_1459dbb90 = DAT_1459dbb88;
}
}   // namespace f4m_142a23e10
