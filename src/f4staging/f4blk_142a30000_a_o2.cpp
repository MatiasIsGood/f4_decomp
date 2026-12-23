// src/f4staging/f4blk_142a30000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a3ae50
namespace f4m_142a3ae50 {
extern float DAT_1459dc344;
extern float DAT_1459dc348;

void FUN_142a3ae50()
{
    DAT_1459dc348 = DAT_1459dc344;
}
}   // namespace f4m_142a3ae50
