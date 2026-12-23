// src/f4staging/f4blk_1403f0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1403ff2b0
namespace f4m_1403ff2b0 {
extern void FUN_1401ac2d0(void*, float value);

// src: REASONED forwards the consumed call arguments only when the child reference is present.
void DispatchToOptionalChild_1403ff2b0(void* const* fields, float value) {
    if (void* child = fields[31]) {
        FUN_1401ac2d0(child, value);
    }
}
}   // namespace f4m_1403ff2b0
