// src/f4staging/f4blk_141a70000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a76a80
namespace f4m_141a76a80 {
extern void FUN_141a75530(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141a76a80(int64_t argument1)
{
  if (((0.0 < *(float *)(argument1 + 0x18)) &&
      (*(int64_t *)(*(int64_t *)(argument1 + 0x50) + 0x18) != 0)) &&
     (0.0 < *(float *)(argument1 + 0x60))) {
    *(uint64_t *)(argument1 + 0xb0) = *(uint64_t *)(argument1 + 0x20);
    *(uint64_t *)(argument1 + 0x70) = *(uint64_t *)(argument1 + 0x30);
    FUN_141a75530((uint64_t)(argument1 + 0x80), (uint64_t)(argument1 + 0x50), (uint64_t)(*(uint64_t *)(argument1 + 0x40)), (uint64_t)(*(uint64_t *)(argument1 + 0xd0)));
    return;
  }
  return;
}
}   // namespace f4m_141a76a80
