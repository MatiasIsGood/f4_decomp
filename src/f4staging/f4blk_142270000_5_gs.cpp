// src/f4staging/f4blk_142270000_5_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422751a0
namespace f4m_1422751a0 {
typedef void (*Callback1V)(uint64_t);
extern uint64_t DAT_1438cc190;
extern uint64_t FUN_1421e65b0(uint64_t, uint64_t);
extern void FUN_1421ea080(uint64_t, uint64_t);

void FUN_1422751a0(int64_t *argument1,float *argument2)
{
  bool value1;
  float *value2;
  uint8_t buffer48 [32];
  uint8_t buffer28 [16];
  uint64_t frame18;

  frame18 = DAT_1438cc190 ^ (uint64_t)buffer48;
  value2 = (float *)FUN_1421e65b0((uint64_t)(argument1), (uint64_t)(buffer28));
  if ((((*argument2 == *value2) && (argument2[2] == value2[2])) && (argument2[1] == value2[1])) &&
     (argument2[3] == value2[3])) {
    value1 = false;
  }
  else {
    value1 = true;
  }
  FUN_1421ea080((uint64_t)(argument1), (uint64_t)(argument2));
  if ((argument2[2] <= *argument2) || (argument2[3] <= argument2[1])) {
    *(uint16_t *)((int64_t)argument1 + 0x6a) = *(uint16_t *)((int64_t)argument1 + 0x6a) & 0xfffe;
  }
  else {
    *(uint16_t *)((int64_t)argument1 + 0x6a) = *(uint16_t *)((int64_t)argument1 + 0x6a) | 1;
  }
  if (value1) {
    ((Callback1V)(*(uint64_t *)(*argument1 + 0xa0)))((uint64_t)(argument1));
  }
  return;
}
}   // namespace f4m_1422751a0
