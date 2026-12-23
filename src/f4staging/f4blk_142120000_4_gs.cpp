// src/f4staging/f4blk_142120000_4_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421240c0
namespace f4m_1421240c0 {
extern uint64_t DAT_1438cc190;
extern void FUN_14211d690(uint64_t, uint64_t, uint64_t);
extern void FUN_142125710(uint64_t, uint64_t);

void FUN_1421240c0(int64_t *argument1,uint32_t argument2)
{
  int64_t value1;
  uint8_t buffer48 [32];
  int64_t frame28;
  uint8_t buffer20 [8];
  uint64_t frame18;

  frame18 = DAT_1438cc190 ^ (uint64_t)buffer48;
  value1 = argument1[1];
  frame28 = 0;
  FUN_14211d690((uint64_t)(buffer20), (uint64_t)(&frame28), (uint64_t)(argument2));
  FUN_142125710((uint64_t)(argument1), (uint64_t)(frame28 + value1));
  memcpy((void *)(*argument1 + value1), (const void *)(buffer20), (size_t)(frame28));
  return;
}
}   // namespace f4m_1421240c0
