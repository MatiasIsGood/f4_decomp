// src/f4staging/f4blk_140ae0000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140ae5790
namespace f4m_140ae5790 {
struct TargetStruct
{
    uint32_t unk00;
    float unk04;
    float unk08;
    uint8_t unk0c;
};

extern "C" bool FUN_140ae5790(TargetStruct* self, TargetStruct* val)
{
    if (self->unk00 == val->unk00)
    {
        if (self->unk04 == val->unk04)
        {
            if (self->unk08 == val->unk08)
            {
                if (self->unk0c == val->unk0c)
                {
                    return true;
                }
            }
        }
    }

    return false;
}
}   // namespace f4m_140ae5790
