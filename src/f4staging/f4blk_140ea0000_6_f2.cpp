// src/f4staging/f4blk_140ea0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140ea6af0
namespace f4m_140ea6af0 {
extern "C" float FUN_140d71530(void* self);
extern "C" float FUN_142936d50(float x, float y);
extern "C" float DAT_145ac7c14;

struct Obj_140ea6af0 {
    uint8_t unk00[0xBC0];
    float unkBC0;
};

extern "C" float FUN_140ea6af0(Obj_140ea6af0* self)
{
    float v = FUN_140d71530(self);
    v += self->unkBC0;
    float r = FUN_142936d50(v, DAT_145ac7c14);
    if (r < 0.0f) {
        r += DAT_145ac7c14;
    }
    return r;
}
}   // namespace f4m_140ea6af0
