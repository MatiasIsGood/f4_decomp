// src/f4staging/f4blk_142110000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x142113480
namespace f4m_142113480 {
// Reasoned: the length of the (x, z) part of a vector (x at 0x00, z at 0x10).
struct FUN_142113480_Vector
{
    float FUN_142113480() const;

    float x;        // 0x00
    float unk04[3];
    float z;        // 0x10
};

float FUN_142113480_Vector::FUN_142113480() const
{
    return sqrtf(x * x + z * z);
}
}   // namespace f4m_142113480

// @f4 0x1421134a0
namespace f4m_1421134a0 {
struct FUN_1421134a0_Struct {
    float val0;
    float val1;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    float val2;
};

float FUN_1421134a0(FUN_1421134a0_Struct* self)
{
    float a = self->val1 * self->val1;
    float b = self->val2 * self->val2;
    return sqrtf(a + b);
}
}   // namespace f4m_1421134a0
