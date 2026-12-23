// src/f4staging/f4blk_1406c0000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1406c8120
namespace f4m_1406c8120 {
extern const float DAT_142c9bdc0;  // FLT_MIN, "no value" sentinel

struct TimedValueOwner1406c8120
{
    char    pad00[0x48];
    float   fValue;      // 48
    char    pad4C[0x8];
    float   fSecondary;  // 54
    char    pad58[0x2b];
    uint8_t ucFlags;     // 83
};

void FUN_1406c8120(TimedValueOwner1406c8120* owner, float value, float secondary)
{
    owner->ucFlags &= ~8;
    owner->ucFlags |= 4;
    if (secondary != DAT_142c9bdc0)
    {
        owner->fValue = value;
        owner->fSecondary = secondary;
    }
    else
    {
        owner->fValue = value;
    }
}
}   // namespace f4m_1406c8120
