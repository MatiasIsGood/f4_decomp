// src/f4staging/f4blk_1417a0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1417a6440
namespace f4m_1417a6440 {
extern void FUN_1417a3d50(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_1417a5d40(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_1417a6440(uint64_t argument1,uint64_t argument2,int64_t argument3,uint64_t argument4, uint64_t argument5,uint64_t argument6)
{
  uint8_t buffer48 [32];
  uint8_t buffer28 [32];

  FUN_1417a3d50((uint64_t)(argument1), (uint64_t)(argument4), (uint64_t)(argument3 + 0x80), (uint64_t)(argument3 + 0xa0), (uint64_t)(argument5), (uint64_t)(argument3 + 0x90), (uint64_t)(argument3 + 0xb0), (uint64_t)(buffer28), (uint64_t)(buffer48));
  FUN_1417a5d40((uint64_t)(buffer28), (uint64_t)(buffer48), (uint64_t)(argument3), (uint64_t)(argument4), (uint64_t)(argument5), (uint64_t)(argument6));
  return;
}
}   // namespace f4m_1417a6440
