// src/f4staging/f4blk_140fe0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140fe10c0
namespace f4m_140fe10c0 {
// FUN_140fe10c0: set a byte on the sub-object pointed to by field 0x48.
// src: reasoned â€” chained pointer load then byte store (Q4).
void FUN_140fe10c0(void* self, unsigned char v) {
    void* inner = *(void**)((char*)self + 0x48);
    *(unsigned char*)((char*)inner + 0x6d) = v;
}
}   // namespace f4m_140fe10c0
