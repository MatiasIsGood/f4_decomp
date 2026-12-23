// src/f4staging/f4blk_1418b0000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1418bc230
namespace f4m_1418bc230 {
float FUN_1418bc230(uint64_t argument1,float argument2,float argument3,float argument4)
{
  float value1;

  value1 = 0.0;
  if (0.0 < argument3 - argument4) {
    value1 = (argument2 - argument4) / (argument3 - argument4);
  }
  return value1;
}
}   // namespace f4m_1418bc230
