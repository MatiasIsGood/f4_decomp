// src/f4staging/f4blk_141100000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1411081f0
namespace f4m_1411081f0 {
struct Cls_1411081f0 {
    uint8_t unk00[0x18];
    float unk18;
    float unk1c;
    float unk20;
    uint8_t unk24[0xc];
    float unk30;
    float unk34;
};

struct Cls_1411081f0_b {
    uint8_t unk00[0x10];
    float unk10;
    float unk14;
    float unk18;
};

extern "C" float FUN_1411081f0(const Cls_1411081f0* self, const Cls_1411081f0_b* other)
{
    float dx = other->unk10 - self->unk18;
    float dy = other->unk14 - self->unk1c;
    float dz = other->unk18 - self->unk20;
    float distSq = dy * dy + dx * dx + dz * dz;
    float inner = self->unk30;
    if (distSq < inner * inner) {
        return inner - sqrtf(distSq);
    }
    float outer = self->unk34;
    if (distSq > outer * outer) {
        return sqrtf(distSq) - outer;
    }
    return 0.0f;
}
}   // namespace f4m_1411081f0
