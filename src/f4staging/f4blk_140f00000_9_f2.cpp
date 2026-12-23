// src/f4staging/f4blk_140f00000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>

// @f4 0x140f093d0
namespace f4m_140f093d0 {
typedef uint64_t code_t(...);


extern float DAT_145ac8e84;

void FUN_140f093d0(uint64_t a1,float a2)
{
  int i1;
  
  DAT_145ac8e84 = a2;
  if (100000.0 < a2) {
    DAT_145ac8e84 = 0.0;
  }
  i1 = _isnan((double)DAT_145ac8e84);
  if ((i1 == 0) && (i1 = _finite((double)DAT_145ac8e84), i1 != 0)) {
    return;
  }
  DAT_145ac8e84 = 0.0;
  return;
}
}   // namespace f4m_140f093d0
