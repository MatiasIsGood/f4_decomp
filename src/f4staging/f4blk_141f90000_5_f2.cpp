// src/f4staging/f4blk_141f90000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141f95c90
namespace f4m_141f95c90 {
struct FlagHolder_141f95c90
{
    uint8_t unk00[0x118];
    uint8_t flag118;            
};

struct FlagHolder2_141f95c90
{
    uint8_t unk00[0x1C];
    uint8_t flag1C;             
};

struct ValueHolder_141f95c90
{
    uint8_t unk00[0x14];
    float value14;              
};

extern uint32_t DAT_142c49190;

float FUN_141f95c90(FlagHolder2_141f95c90* a, void* unused, FlagHolder_141f95c90* b, ValueHolder_141f95c90* c)
{
    float result;
    if (b->flag118 != 0 && a->flag1C != 0)
        result = -c->value14;
    else
        result = c->value14;

    if (result < 0.0f)
        result = 0.0f;

    return result;
}
}   // namespace f4m_141f95c90
