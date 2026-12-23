// src/f4staging/f4blk_141170000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14117c1d0
namespace f4m_14117c1d0 {
extern "C" void FUN_1409b3c40(void* out, void* arg);
extern "C" void* FUN_1409b3c20(void* self);
extern "C" void FUN_1409b3c70(void* self);
extern "C" float DAT_142c4b1f4;

struct Cls_14117c1d0 {
    void* unk00;
};

struct Cls_14117c1d0_b {
    uint8_t unk00[0x44];
    float unk44;
};

extern "C" void FUN_14117c1d0(Cls_14117c1d0* self)
{
    uint8_t local[8];
    FUN_1409b3c40(local, self->unk00);
    Cls_14117c1d0_b* obj = static_cast<Cls_14117c1d0_b*>(FUN_1409b3c20(self));
    if (DAT_142c4b1f4 < obj->unk44) {
        obj->unk44 = -1.0f;
    }
    FUN_1409b3c70(local);
}
}   // namespace f4m_14117c1d0
