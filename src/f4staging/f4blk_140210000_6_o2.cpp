// src/f4staging/f4blk_140210000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140216b10
namespace f4m_140216b10 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

extern uint64_t FUN_141d7f660(uint64_t);

uint64_t FUN_140216b10(uint64_t *argument1,int64_t argument2)
{
  int64_t value1;

  if (((argument2 == 0) || (value1 = FUN_141d7f660((uint64_t)(argument2)), !value1)) ||
     (value1 = FUN_141d7f660((uint64_t)(argument2)), ((*(uint32_t *)(value1 + 0x44) & 0x7f) - 2) != 0)) {
    ++*(int *)*argument1;
    return 0;
  }
  return 0;
}
}   // namespace f4m_140216b10

// @f4 0x140216e90
namespace f4m_140216e90 {
extern uint32_t DAT_1458e0ac4;
extern uint32_t DAT_1458e0ac8;

uint32_t FUN_141b10470(void*, const char*, uint32_t, int);

uint32_t FUN_140216e90()
{
    if ((DAT_1458e0ac8 & 1) == 0) {
        DAT_1458e0ac8 |= 1;
        DAT_1458e0ac4 = FUN_141b10470(&DAT_1458e0ac4, "Water", 1, 0);
    }
    return DAT_1458e0ac4;
}
}   // namespace f4m_140216e90
