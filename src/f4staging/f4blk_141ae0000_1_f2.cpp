// src/f4staging/f4blk_141ae0000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141ae1ea0
namespace f4m_141ae1ea0 {
struct Range_141ae1ea0
{
    float unk00;
    float low;
    float high;
    float current;
    float max;
};

int64_t FUN_141ae1ea0(Range_141ae1ea0* range)
{
    if (range->current < range->max)
    {
        float t = range->current / range->max;
        float v = (range->high - range->low) * t + range->low;
        return (int64_t)v;
    }
    return (int64_t)range->high;
}
}   // namespace f4m_141ae1ea0
