// src/f4staging/f4blk_142a20000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a2f9f0
namespace f4m_142a2f9f0 {
extern float DAT_1459dc2fc;
extern float DAT_1459dc300;

void FUN_142a2f9f0()
{
    DAT_1459dc300 = DAT_1459dc2fc;
}
}   // namespace f4m_142a2f9f0
