// src/f4staging/f4blk_142260000_3_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142263840
namespace f4m_142263840 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint64_t DAT_1438cc190;

void FUN_142263840(int64_t argument1,int *argument2)
{
  int64_t *value1;
  int64_t value2;
  uint8_t buffer48 [32];
  uint8_t buffer28 [16];
  uint64_t frame18;

  frame18 = DAT_1438cc190 ^ (uint64_t)buffer48;
  value1 = *(int64_t **)
            (*(int64_t *)(*(int64_t *)(*(int64_t *)(argument1 + 0x28) + 0x80) + 0x2d0) + 0x10);
  value2 = ((Callback2R)(*(uint64_t *)(*value1 + 0x90)))((uint64_t)(value1), (uint64_t)(buffer28));
  *argument2 = (int)(*(float *)(value2 + 0xc) - *(float *)(value2 + 4));
  return;
}
}   // namespace f4m_142263840

// @f4 0x1422638d0
namespace f4m_1422638d0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint64_t DAT_1438cc190;

void FUN_1422638d0(int64_t argument1,int *argument2)
{
  int64_t *value1;
  float *value2;
  uint8_t buffer48 [32];
  uint8_t buffer28 [16];
  uint64_t frame18;

  frame18 = DAT_1438cc190 ^ (uint64_t)buffer48;
  value1 = *(int64_t **)
            (*(int64_t *)(*(int64_t *)(*(int64_t *)(argument1 + 0x28) + 0x80) + 0x2d0) + 0x10);
  value2 = (float *)((Callback2R)(*(uint64_t *)(*value1 + 0x90)))((uint64_t)(value1), (uint64_t)(buffer28));
  *argument2 = (int)(value2[2] - *value2);
  return;
}
}   // namespace f4m_1422638d0
