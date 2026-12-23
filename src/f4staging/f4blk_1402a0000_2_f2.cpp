// src/f4staging/f4blk_1402a0000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1402a2c70
namespace f4m_1402a2c70 {
struct FloatCompareStruct_1402a2c70
{
    float field_00;
    float field_04;
    float field_08;
    float field_0c;
    float field_10;
    float field_14;
    float field_18;
    float field_1c;
    float field_20;
};

extern "C" bool FUN_1402a2c70(const FloatCompareStruct_1402a2c70* self, const FloatCompareStruct_1402a2c70* other)
{
    if (self->field_00 == other->field_00 &&
        self->field_04 == other->field_04 &&
        self->field_08 == other->field_08 &&
        self->field_0c == other->field_0c &&
        self->field_10 == other->field_10 &&
        self->field_14 == other->field_14 &&
        self->field_18 == other->field_18 &&
        self->field_1c == other->field_1c &&
        self->field_20 == other->field_20)
    {
        return true;
    }

    return false;
}
}   // namespace f4m_1402a2c70
