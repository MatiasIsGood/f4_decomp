// src/f4staging/f4blk_141510000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14151c870
namespace f4m_14151c870 {
void FUN_14151c870(uint8_t *argument1,int argument2,uint8_t argument3,uint8_t argument4,int64_t argument5, int64_t argument6)
{
  argument1[argument2 - 2U & 3] = *(uint8_t *)(argument6 + 0x2c);
  *argument1 = *(uint8_t *)(argument5 + 0xc);
  argument1[1] = *(uint8_t *)(argument5 + 0x1c);
  argument1[2] = *(uint8_t *)(argument5 + 0x2c);
  argument1[argument2] = *(uint8_t *)(argument6 + 0xc);
  argument1[(int64_t)argument2 + 1] = *(uint8_t *)(argument6 + 0x1c);
  argument1[4] = ((((char)argument2 << 4) | argument4) << 2) | argument3;
  return;
}
}   // namespace f4m_14151c870
