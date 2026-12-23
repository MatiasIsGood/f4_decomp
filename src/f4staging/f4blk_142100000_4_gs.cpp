// src/f4staging/f4blk_142100000_4_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142104bf0
namespace f4m_142104bf0 {
extern uint64_t DAT_1438cc190;
extern void FUN_1422d09a0(uint64_t, uint64_t, uint64_t);

void FUN_142104bf0(uint32_t *argument1,uint64_t argument2)
{
  uint8_t buffer68 [32];
  uint32_t frame48[12];
  uint64_t frame18;

  frame18 = DAT_1438cc190 ^ (uint64_t)buffer68;
  frame48[0] = *argument1;
  frame48[1] = argument1[1];
  frame48[2] = argument1[2];
  frame48[3] = argument1[3];
  frame48[4] = argument1[4];
  frame48[5] = argument1[5];
  frame48[6] = argument1[6];
  frame48[7] = argument1[7];
  frame48[8] = argument1[8];
  frame48[9] = argument1[9];
  frame48[10] = argument1[10];
  frame48[11] = argument1[0xb];
  FUN_1422d09a0((uint64_t)(argument1), (uint64_t)(frame48), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_142104bf0
