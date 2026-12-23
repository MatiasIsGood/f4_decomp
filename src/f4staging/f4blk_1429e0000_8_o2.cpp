// src/f4staging/f4blk_1429e0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429e86a0
namespace f4m_1429e86a0 {
extern float DAT_1459dba58;
extern float DAT_1459dba5c;

void FUN_1429e86a0()
{
    DAT_1459dba5c = DAT_1459dba58;
}
}   // namespace f4m_1429e86a0

// @f4 0x1429e86c0
namespace f4m_1429e86c0 {
extern float DAT_1459dba58;
extern float DAT_1459dba60;

void FUN_1429e86c0()
{
    DAT_1459dba60 = DAT_1459dba58;
}
}   // namespace f4m_1429e86c0
