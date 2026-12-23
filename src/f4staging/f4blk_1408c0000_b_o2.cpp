// src/f4staging/f4blk_1408c0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1408cb7a0
namespace f4m_1408cb7a0 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword4To0And8To4AndCTo8(uint32_t* dest, const uint32_t* src) {
    dest[0] = src[1];
    dest[1] = src[2];
    dest[2] = src[3];
    return dest;
}
}   // namespace f4m_1408cb7a0
