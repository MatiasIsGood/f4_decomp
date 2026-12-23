// src/f4staging/f4blk_141f40000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141f4ef30
namespace f4m_141f4ef30 {
extern void FUN_1414b0210(uint64_t, uint64_t);
extern void FUN_141f4f110(void);

int64_t FUN_141f4ef30(int64_t argument1,int64_t argument2)
{
  FUN_141f4f110();
  *(uint64_t *)(argument1 + 0x88) = *(uint64_t *)(argument2 + 0x88);
  *(uint8_t *)(argument1 + 0x90) = *(uint8_t *)(argument2 + 0x90);
  *(uint8_t *)(argument1 + 0x91) = *(uint8_t *)(argument2 + 0x91);
  *(uint8_t *)(argument1 + 0x92) = *(uint8_t *)(argument2 + 0x92);
  *(uint64_t *)(argument1 + 0x98) = *(uint64_t *)(argument2 + 0x98);
  *(uint64_t *)(argument1 + 0xa0) = *(uint64_t *)(argument2 + 0xa0);
  *(uint8_t *)(argument1 + 0xa8) = *(uint8_t *)(argument2 + 0xa8);
  *(uint8_t *)(argument1 + 0xa9) = *(uint8_t *)(argument2 + 0xa9);
  *(uint8_t *)(argument1 + 0xaa) = *(uint8_t *)(argument2 + 0xaa);
  *(uint64_t *)(argument1 + 0xb0) = *(uint64_t *)(argument2 + 0xb0);
  FUN_1414b0210((uint64_t)(argument1 + 0xb8), (uint64_t)(argument2 + 0xb8));
  *(uint8_t *)(argument1 + 0xc0) = *(uint8_t *)(argument2 + 0xc0);
  *(uint16_t *)(argument1 + 0xc2) = *(uint16_t *)(argument2 + 0xc2);
  *(uint32_t *)(argument1 + 0xc4) = *(uint32_t *)(argument2 + 0xc4);
  *(uint8_t *)(argument1 + 200) = *(uint8_t *)(argument2 + 200);
  *(uint16_t *)(argument1 + 0xca) = *(uint16_t *)(argument2 + 0xca);
  *(uint32_t *)(argument1 + 0xcc) = *(uint32_t *)(argument2 + 0xcc);
  *(uint32_t *)(argument1 + 0xd0) = *(uint32_t *)(argument2 + 0xd0);
  *(uint8_t *)(argument1 + 0xd4) = *(uint8_t *)(argument2 + 0xd4);
  *(uint16_t *)(argument1 + 0xd6) = *(uint16_t *)(argument2 + 0xd6);
  *(uint32_t *)(argument1 + 0xd8) = *(uint32_t *)(argument2 + 0xd8);
  *(uint8_t *)(argument1 + 0xdc) = *(uint8_t *)(argument2 + 0xdc);
  *(uint16_t *)(argument1 + 0xde) = *(uint16_t *)(argument2 + 0xde);
  *(uint32_t *)(argument1 + 0xe0) = *(uint32_t *)(argument2 + 0xe0);
  *(uint32_t *)(argument1 + 0xe4) = *(uint32_t *)(argument2 + 0xe4);
  *(uint8_t *)(argument1 + 0xe8) = *(uint8_t *)(argument2 + 0xe8);
  *(uint16_t *)(argument1 + 0xea) = *(uint16_t *)(argument2 + 0xea);
  *(uint32_t *)(argument1 + 0xec) = *(uint32_t *)(argument2 + 0xec);
  *(uint8_t *)(argument1 + 0xf0) = *(uint8_t *)(argument2 + 0xf0);
  *(uint16_t *)(argument1 + 0xf2) = *(uint16_t *)(argument2 + 0xf2);
  *(uint32_t *)(argument1 + 0xf4) = *(uint32_t *)(argument2 + 0xf4);
  *(uint32_t *)(argument1 + 0xf8) = *(uint32_t *)(argument2 + 0xf8);
  *(uint8_t *)(argument1 + 0xfc) = *(uint8_t *)(argument2 + 0xfc);
  return argument1;
}
}   // namespace f4m_141f4ef30
