// src/f4staging/f4blk_142890000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142899c40
namespace f4m_142899c40 {
struct FUN_142899c40_State
{
    uint8_t unk00[0xec];
    float   value; // 0xec
};

extern bool DAT_14673305c;
extern FUN_142899c40_State* DAT_1467220e8;

// Reasoned: whether not suppressed and the value is positive.
bool FUN_142899c40()
{
    return !DAT_14673305c && DAT_1467220e8->value > 0.0f;
}
}   // namespace f4m_142899c40

// @f4 0x142899fb0
namespace f4m_142899fb0 {
struct GlobalData
{
    uint8_t unknown000[0xf0];
    float unknown0f0;
};

extern uint8_t DAT_146733078;
extern GlobalData* DAT_1467220e8;
extern uint8_t DAT_1438cacc0;

bool FUN_142899fb0()
{
    if (DAT_146733078 == 0 && DAT_1467220e8->unknown0f0 > 0.0f && DAT_1438cacc0 != 0)
        return true;
    return false;
}
}   // namespace f4m_142899fb0
