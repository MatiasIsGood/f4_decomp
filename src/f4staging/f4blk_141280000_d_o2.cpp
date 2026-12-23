// src/f4staging/f4blk_141280000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14128daf0
namespace f4m_14128daf0 {
extern "C" void FUN_141289e70(void* self);

struct FUN_14128daf0_Struct {
    uint64_t unk00[6];
    void* unk30;
    uint64_t unk38;
    uint32_t unk40;
};

extern "C" void FUN_14128daf0(FUN_14128daf0_Struct* self)
{
    uint32_t i = 0;
    if (self->unk40 > 0) {
        do {
            FUN_141289e70(reinterpret_cast<uint8_t*>(self->unk30) + (static_cast<uint64_t>(i) * 0xA0));
            ++i;
        } while (i < self->unk40);
    }
}
}   // namespace f4m_14128daf0
