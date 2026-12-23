// src/f4staging/f4blk_141d90000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x141d9dd50
namespace f4m_141d9dd50 {
struct FUN_141d9dd50_Struct {
    void* vtable;
    uint8_t unk08[0x150];
    float unk158;
    uint8_t unk15c[0x24];
    __m128 unk180;
    uint8_t unk190[0x178];
    float unk308;
};

extern "C" void FUN_141d9dd50(FUN_141d9dd50_Struct* self)
{
    float value = self->unk308;
    if (value > 0.0f) {
        value -= self->unk158;
        self->unk308 = value;
        if (value <= 0.0f) {
            self->unk308 = 0.0f;
            self->unk180 = _mm_setzero_ps();
        }
    }
    void** vtable = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(FUN_141d9dd50_Struct*)>(vtable[0x3C])(self);
}
}   // namespace f4m_141d9dd50
