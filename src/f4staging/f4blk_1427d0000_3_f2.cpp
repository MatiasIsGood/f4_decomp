// src/f4staging/f4blk_1427d0000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1427d32d0
namespace f4m_1427d32d0 {
extern "C" {
    extern float DAT_142c48d60;
}

struct TargetStruct
{
    uint8_t unk00[0x1a0];
    float value;
};

extern "C" bool FUN_1427d32d0(TargetStruct* self)
{
    if (self->value > 0.0f && self->value < DAT_142c48d60)
    {
        return true;
    }

    return false;
}
}   // namespace f4m_1427d32d0
