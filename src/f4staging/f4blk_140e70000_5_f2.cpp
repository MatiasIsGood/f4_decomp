// src/f4staging/f4blk_140e70000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140e75800
namespace f4m_140e75800 {
struct FUN_140e75800_Struct {
    uint64_t unk00;
    uint8_t* unk08;
};

extern "C" void FUN_140e75800(FUN_140e75800_Struct* self, float a, float b)
{
    uint8_t* p = self->unk08;
    if (b < a) {
        p[0x4B6] = 0;
        p = self->unk08;
        *reinterpret_cast<float*>(p + 0x41C) = b;
    } else {
        p[0x4B6] = 1;
        p = self->unk08;
        *reinterpret_cast<float*>(p + 0x41C) = a;
    }
}
}   // namespace f4m_140e75800
