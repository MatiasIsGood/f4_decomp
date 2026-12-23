// src/f4staging/f4blk_142840000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x14284d0d0
namespace f4m_14284d0d0 {
struct Src_14284d0d0 {
    uint8_t unk00[0x98];
    float unk98;
    float unk9c;
};

struct Dst_14284d0d0 {
    uint8_t unk00[0x40];
    float unk40;
    float unk44;
};

extern "C" void FUN_14284d0d0(Src_14284d0d0* self, Dst_14284d0d0* other)
{
    if (0.0f < other->unk44) {
        float a = self->unk98;
        float b = other->unk40;
        if (b <= a) {
            b = a;
        }
        float c = self->unk9c;
        self->unk98 = b;
        float d = other->unk44;
        if (d <= c) {
            d = c;
        }
        self->unk9c = d;
    }
}
}   // namespace f4m_14284d0d0
