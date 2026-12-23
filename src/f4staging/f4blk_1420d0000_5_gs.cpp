// src/f4staging/f4blk_1420d0000_5_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420d5f50
namespace f4m_1420d5f50 {
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);
extern uint64_t DAT_1438cc190;

void FUN_1420d5f50(int64_t *argument1,uint64_t argument2)
{
  int value1;
  uint8_t buffer48 [32];
  uint8_t buffer28 [24];
  uint64_t frame10;

  frame10 = DAT_1438cc190 ^ (uint64_t)buffer48;
  do {
    value1 = (int32_t)(((Callback3R)(*(uint64_t *)(*argument1 + 0x48)))((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(buffer28)));
  } while (value1 != 0);
  return;
}
}   // namespace f4m_1420d5f50
