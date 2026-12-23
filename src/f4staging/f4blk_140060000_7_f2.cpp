// src/f4staging/f4blk_140060000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1400678c0
namespace f4m_1400678c0 {
extern float DAT_142c48d60;

int FUN_1400678c0(float argument1)
{
  float value1;

  value1 = (float)(int)argument1;
  if (argument1 - value1 < 0.0) {
    value1 = value1 - DAT_142c48d60;
  }
  return (int)value1 >> 0xc;
}
}   // namespace f4m_1400678c0
