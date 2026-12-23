// src/f4staging/f4blk_1410a0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1410a6580
namespace f4m_1410a6580 {
extern "C" float FUN_142936c80(float x);
extern "C" float FUN_142936c7a(float x);
extern "C" void FUN_1400269b0(void* self);
extern "C" float DAT_145c08da0;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;

struct Cls_1410a6580 {
    uint8_t unk00[0x2c];
    float unk2c;
    uint8_t unk30[8];
    float unk38;
    uint8_t unk3c[0x20];
    float unk5c;
    float unk60;
};

extern "C" void FUN_1410a6580(Cls_1410a6580* self, float* out)
{
    out[0] = DAT_145c08da0;
    out[1] = DAT_145c08da4;
    out[2] = DAT_145c08da8;
    if (0.0f < self->unk38) {
        float angle = self->unk2c;
        out[0] = FUN_142936c80(angle);
        out[1] = FUN_142936c7a(angle);
        return;
    }
    out[0] = self->unk5c;
    out[1] = self->unk60;
    out[2] = 0.0f;
    FUN_1400269b0(out);
}
}   // namespace f4m_1410a6580
