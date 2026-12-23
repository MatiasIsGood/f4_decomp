// src/f4staging/f4blk_140b30000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b349b0
namespace f4m_140b349b0 {
typedef uint64_t (*Callback0R)(void);
extern uint8_t DAT_142c50118[];
extern float DAT_145b5b6d4;
extern void FUN_140a22b10(uint64_t);
extern void FUN_140a22ce0(uint64_t);
extern void FUN_14210d680(uint64_t, uint64_t);

void FUN_140b349b0(int64_t *argument1)
{
  char value1;
  float value2;

  value1 = (char)(((Callback0R)(*(uint64_t *)(*argument1 + 0x38)))());
  if (((value1 != '\0') && ((char)argument1[0x20] != '\0')) && (0.0 < *(float *)(argument1 + 0x1f))) {
    value2 = *(float *)(argument1 + 0x1f) - DAT_145b5b6d4;
    *(float *)(argument1 + 0x1f) = value2;
    if (value2 < 0.0) {
      *(uint32_t *)(argument1 + 0x1f) = 0;
    }
    if (((char)argument1[0x20] != '\0') && (*(float *)(argument1 + 0x1f) == 0.0)) {
      *(uint8_t *)(argument1 + 0x20) = 0;
      FUN_14210d680((uint64_t)(argument1), (uint64_t)(DAT_142c50118));
      FUN_140a22ce0((uint64_t)(argument1));
    }
  }
  FUN_140a22b10((uint64_t)(argument1));
  return;
}
}   // namespace f4m_140b349b0
