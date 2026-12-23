// src/f4staging/f4blk_1419c0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1419c91d0
namespace f4m_1419c91d0 {
uint64_t FUN_1419c91d0(uint64_t argument1,int64_t argument2,int64_t argument3)
{
  if ((*(char *)(argument2 + 0x18) == *(char *)(argument3 + 0x18)) &&
     ((*(char *)(argument2 + 0x19) == *(char *)(argument3 + 0x19) ||
      (*(char *)(argument2 + 0x18) == '\x18')))) {
    return 1;
  }
  return 0;
}
}   // namespace f4m_1419c91d0
