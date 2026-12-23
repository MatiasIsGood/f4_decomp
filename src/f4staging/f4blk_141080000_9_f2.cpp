// src/f4staging/f4blk_141080000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141089e40
namespace f4m_141089e40 {
extern float DAT_142c4b1f4;

uint8_t FUN_141089e40(uint64_t arg1)
{
    const float value1 = DAT_142c4b1f4;
    const float value81 = *reinterpret_cast<const float*>(arg1 + 0x40);
    if (!(value1 == value81)) {
        return 1;
    } else {
        return 0;
    }
}
}   // namespace f4m_141089e40
