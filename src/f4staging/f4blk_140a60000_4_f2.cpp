// src/f4staging/f4blk_140a60000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140a64350
namespace f4m_140a64350 {
struct TargetStruct
{
    uint32_t unk00;
    float unk04;
    uint8_t unk08;
    uint8_t unk09;
};

extern "C" bool FUN_140a64350(TargetStruct* self, TargetStruct* val)
{
    if (self->unk00 == val->unk00)
    {
        if (self->unk04 == val->unk04)
        {
            if (self->unk08 == val->unk08)
            {
                if (self->unk09 != 0)
                {
                    return true;
                }
            }
        }
    }

    return false;
}
}   // namespace f4m_140a64350

// @f4 0x140a64420
namespace f4m_140a64420 {
extern "C" bool FUN_140ae5790(void* self, void* other);

struct Cls_140a64420 {
    uint8_t unk00[0x10];
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
};

extern "C" bool FUN_140a64420(Cls_140a64420* self, Cls_140a64420* other)
{
    if (FUN_140ae5790(self, other) &&
        self->f10 == other->f10 &&
        self->f14 == other->f14 &&
        self->f18 == other->f18 &&
        self->f1c == other->f1c &&
        self->f20 == other->f20 &&
        self->f24 == other->f24) {
        return true;
    }
    return false;
}
}   // namespace f4m_140a64420
