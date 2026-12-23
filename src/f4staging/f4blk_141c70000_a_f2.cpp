// src/f4staging/f4blk_141c70000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c7ae20
namespace f4m_141c7ae20 {
extern "C" void FUN_141c802f0(void* self);

struct Cls_141c7ae20 {
    uint8_t unk00[0x50];
    float f50;
    float f54;
};

extern "C" void FUN_141c7ae20(Cls_141c7ae20* self, Cls_141c7ae20* dst)
{
    FUN_141c802f0(self);
    float v = self->f50;
    if (v < 0.0001f) {
        dst->f50 = v;
        dst->f54 = 10000.0f;
        return;
    }
    dst->f50 = v;
    dst->f54 = 1.0f / v;
}
}   // namespace f4m_141c7ae20

// @f4 0x141c7af80
namespace f4m_141c7af80 {
// NiPSysTurbulenceFieldModifier::IsEqual (vtable slot 31): equal when the base
// field-modifier data matches and both have the same frequency.

struct NiPSysTurbulenceFieldModifier
{
    char pad00[0x50];
    float frequency;  // +0x50
};

bool FUN_141c80520(NiPSysTurbulenceFieldModifier* self, NiPSysTurbulenceFieldModifier* other);

bool FUN_141c7af80(NiPSysTurbulenceFieldModifier* self, NiPSysTurbulenceFieldModifier* other)
{
    if (!FUN_141c80520(self, other))
        return false;
    if (other->frequency != self->frequency)
        return false;
    return true;
}
}   // namespace f4m_141c7af80
