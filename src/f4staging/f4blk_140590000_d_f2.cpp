// src/f4staging/f4blk_140590000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14059d200
namespace f4m_14059d200 {
float FUN_1406606a0(float, float);

float FUN_14059d200(uint64_t arg1)
{
    const float value61 = *reinterpret_cast<const float*>(arg1 + 0x20);
    const float value111 = *reinterpret_cast<const float*>(arg1 + 0x24);
    *reinterpret_cast<uint8_t*>(arg1 + 0x14) = (*reinterpret_cast<const uint8_t*>(arg1 + 0x14) | 1);
    *reinterpret_cast<float*>(arg1 + 0x30) = value61;
    if (value61 == value111) {
        return value111;
    } else {
        const float callResult331 = FUN_1406606a0(value111, value61);
        *reinterpret_cast<float*>(arg1 + 0x30) = callResult331;
        return callResult331;
    }
}
}   // namespace f4m_14059d200

// @f4 0x14059d380
namespace f4m_14059d380 {
extern "C" float DAT_145b5b6d0;

struct FUN_14059d380_Object
{
    void* vtable;
    uint8_t unk08[0x20];
    float unk28;
    uint8_t unk2c[0x4];
    float unk30;
};

typedef void (*VFn_98)(void* self);

extern "C" void FUN_14059d380(FUN_14059d380_Object* self)
{
    float val = DAT_145b5b6d0 + self->unk28;
    if (val < self->unk30)
    {
        self->unk28 = val;
        return;
    }
    self->unk28 = val;
    VFn_98* vtable = *(VFn_98**)self;
    vtable[0x98 / 8](self);
}
}   // namespace f4m_14059d380

// @f4 0x14059d5e0
namespace f4m_14059d5e0 {
// An interpolator keeping its current and target values.  src: reasoned name
struct Interpolator {
    uint8_t pad00[0x20];
    float   current;   // +0x20
    float   target;    // +0x24
    uint8_t pad28[8];
    float   output;    // +0x30
};

// src: reasoned name
extern "C" float FUN_1406606a0(float target, float current);

// Seeds the output from the current value and recomputes it when the target
// differs.  src: reasoned name
void FUN_14059d5e0(Interpolator* self)
{
    float current = self->current;
    float target = self->target;
    self->output = current;
    if (current != target)
        self->output = FUN_1406606a0(target, current);
}
}   // namespace f4m_14059d5e0
