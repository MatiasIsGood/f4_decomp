// src/f4staging/f4blk_141bd0000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141bd8060
namespace f4m_141bd8060 {
struct TargetStruct
{
    uint8_t unk00[0x18];
    float field_18;
    float field_1c;
    float field_20;
    float field_24;
};

extern "C" bool FUN_141bd8060(const TargetStruct* self, const TargetStruct* other)
{
    if (other != nullptr &&
        self->field_18 == other->field_18 &&
        self->field_1c == other->field_1c &&
        self->field_20 == other->field_20 &&
        self->field_24 == other->field_24)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_141bd8060
