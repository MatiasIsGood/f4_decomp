// src/f4staging/f4blk_1400b0000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1400bd3b0
namespace f4m_1400bd3b0 {
struct ExtraTimeLeft
{
    uint8_t unk00[0x18];
    float value;
};

bool FUN_1400bd3b0(ExtraTimeLeft* a, ExtraTimeLeft* b)
{
    return b->value != a->value;
}
}   // namespace f4m_1400bd3b0
