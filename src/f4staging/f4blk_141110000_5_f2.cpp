// src/f4staging/f4blk_141110000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x141115400
namespace f4m_141115400 {
struct Obj_141115400 {
    uint8_t unk00[0x1b8];
    float unk1b8;
    uint8_t unk1bc[0x20];
    float unk1dc;
};

extern "C" float FUN_141115400(Obj_141115400* self)
{
    float a = self->unk1dc;
    float b = self->unk1b8;
    if (b < a) {
        a = b;
    }
    return a;
}
}   // namespace f4m_141115400
