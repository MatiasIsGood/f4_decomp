// src/f4staging/f4blk_141100000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14110a870
namespace f4m_14110a870 {
extern "C" {
    float FUN_1410b6b10(void* param);
}

extern "C" float FUN_14110a870(void* param_rcx)
{
    struct UnkStruct_14110a870 {
        uint64_t unk00;
        void* unk08;
    };

    UnkStruct_14110a870* self = (UnkStruct_14110a870*)param_rcx;
    return sqrtf(FUN_1410b6b10(self->unk08));
}
}   // namespace f4m_14110a870
