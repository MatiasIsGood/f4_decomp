// src/f4staging/f4blk_142a30000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a33c90
namespace f4m_142a33c90 {
extern float DAT_1459dc2f0;
extern float DAT_1459dc2f4;

void FUN_142a33c90()
{
    DAT_1459dc2f4 = DAT_1459dc2f0;
}
}   // namespace f4m_142a33c90

// @f4 0x142a33cb0
namespace f4m_142a33cb0 {
extern float DAT_1459dc2f0;
extern float DAT_1459dc2f8;

void FUN_142a33cb0()
{
    DAT_1459dc2f8 = DAT_1459dc2f0;
}
}   // namespace f4m_142a33cb0
