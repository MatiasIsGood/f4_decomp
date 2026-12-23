// src/f4staging/f4blk_141ec0000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141ecb140
namespace f4m_141ecb140 {
extern uint64_t FUN_1414b01e0(uint64_t, uint64_t);

uint8_t FUN_141ecb140(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  int64_t value1;
  uint64_t value2;

  value1 = *(int64_t *)(argument1 + 0x98);
  if (value1 == 0) {
    value2 = FUN_1414b01e0((uint64_t)(argument3), (uint64_t)("You must provide an Attachment Setup"));
    return (uint8_t)(value2 & 0xffffffffffffff00);
  }
  if (((*(char *)(value1 + 0x2c) == '\x03') && (*(float *)(value1 + 0x18) == 0.0)) &&
     (*(float *)(value1 + 0x20) == 0.0)) {
    value2 = FUN_1414b01e0((uint64_t)(argument3), (uint64_t)("When using ATTACHMENT_TYPE_SET_WORLD_FROM_MODEL both the gain and fixUpGain cannot be zero."));
    return (uint8_t)(value2 & 0xffffffffffffff00);
  }
  return (1);
}
}   // namespace f4m_141ecb140
