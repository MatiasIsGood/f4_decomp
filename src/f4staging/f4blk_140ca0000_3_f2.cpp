// src/f4staging/f4blk_140ca0000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140ca3090
namespace f4m_140ca3090 {
extern "C" {
    extern float DAT_142c54444;
}

struct TargetStruct
{
    uint8_t unk00[0x28];
    float field_28;
};

extern "C" bool FUN_140ca3090(TargetStruct* self)
{
    if (self->field_28 == DAT_142c54444)
    {
        return true;
    }
    self->field_28 = -1.0f;
    return false;
}
}   // namespace f4m_140ca3090
