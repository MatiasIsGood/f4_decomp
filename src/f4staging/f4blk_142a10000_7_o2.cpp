// src/f4staging/f4blk_142a10000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a17a00
namespace f4m_142a17a00 {
extern float DAT_143725844;
extern float DAT_1459dbba0;

float FUN_142a17a00()
{
    DAT_1459dbba0 = 1.0f / DAT_143725844;
    return 1.0f / DAT_143725844;
}
}   // namespace f4m_142a17a00
