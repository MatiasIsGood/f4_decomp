// src/f4staging/f4blk_140d40000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140d4d240
namespace f4m_140d4d240 {
struct FUN_140d4d240_Struct
{
    uint8_t unk00[0x3c];
    float field_3c;
    float field_40;
    float field_44;
    float field_48;
};

extern "C" bool FUN_140d4d240(FUN_140d4d240_Struct* self)
{
    if (self->field_3c == 0.0f)
    {
        if (self->field_40 == 0.0f)
        {
            if (self->field_44 == 0.0f)
            {
                if (self->field_48 == 0.0f)
                {
                    return false;
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_140d4d240
