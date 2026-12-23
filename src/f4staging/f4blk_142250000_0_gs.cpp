// src/f4staging/f4blk_142250000_0_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142250a80
namespace f4m_142250a80 {
extern uint64_t DAT_1438cc190;
extern void FUN_1420c6790(void);
extern void FUN_1420cd730(uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_1420d1b30(uint64_t, uint64_t);
extern void FUN_14221f7b0(uint64_t, uint64_t, uint64_t);
extern void FUN_142220bc0(uint64_t, uint64_t, uint64_t);

void FUN_142250a80(int64_t argument1,uint64_t argument2)
{
  uint64_t value1;
  uint8_t buffer448 [32];
  uint64_t buffer428 [2];
  uint8_t buffer418 [1024];
  uint64_t frame18;

  frame18 = DAT_1438cc190 ^ (uint64_t)buffer448;
  if (*(int64_t *)(argument1 + 0x78) != 0) {
    FUN_1420cd730((uint64_t)(buffer418), (uint64_t)(0x400), (uint64_t)("Error reading %s"), (uint64_t)(argument2));
    value1 = *(uint64_t *)(argument1 + 0x78);
    FUN_14221f7b0((uint64_t)(value1), (uint64_t)(buffer428), (uint64_t)(buffer418));
    FUN_1420d1b30((uint64_t)(buffer428[0] + 0x50), (uint64_t)(value1));
    FUN_142220bc0((uint64_t)(value1), (uint64_t)(buffer428[0]), (uint64_t)(0));
    if (((buffer428[0] != 0) && ((buffer428[0] & 1) == 0)) &&
       ((*(uint32_t *)(buffer428[0] + 0x20) & 0x3fffff) != 0)) {
      *(uint32_t *)(buffer428[0] + 0x20) = *(uint32_t *)(buffer428[0] + 0x20) - 1;
      FUN_1420c6790();
    }
  }
  return;
}
}   // namespace f4m_142250a80
