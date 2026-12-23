// src/f4staging/f4blk_141190000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141193f30
namespace f4m_141193f30 {
// Reasoned: a range (min at 0x00, max at 0x04); clamps a value into it.
struct FUN_141193f30_Range
{
    float FUN_141193f30(float value) const;

    float minimum; // 0x00
    float maximum; // 0x04
};

float FUN_141193f30_Range::FUN_141193f30(float value) const
{
    float lo = minimum;
    if (value > maximum)
        return maximum;
    if (value < lo)
        return lo;
    return value;
}
}   // namespace f4m_141193f30
