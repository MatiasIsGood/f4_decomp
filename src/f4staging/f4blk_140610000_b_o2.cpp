// src/f4staging/f4blk_140610000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14061b030
namespace f4m_14061b030 {
void* FUN_14061a820(void* a, void* b, void* c, void* d, uint8_t e, void* f, void* g, void* h);

void* FUN_14061b030(void* a, void* b, void* c, void* d, uint8_t e, void* f, void* g) {
    if (a)
        return FUN_14061a820(a, b, c, d, e, f, g, 0);
    return 0;
}
}   // namespace f4m_14061b030
