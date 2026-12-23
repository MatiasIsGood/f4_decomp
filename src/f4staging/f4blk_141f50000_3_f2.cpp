// src/f4staging/f4blk_141f50000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141f53f80
namespace f4m_141f53f80 {
extern float DAT_142c4b1f0;
extern float DAT_142c54430;

float FUN_141f53f80(float value, float start, float end)
{
    if (start == end)
    {
        if (value == start)
            return 0.0f;
        return DAT_142c4b1f0;
    }
    if (start > end)
    {
        end += DAT_142c54430;
        if (value < start)
            value += DAT_142c54430;
    }
    return (value - start) / (end - start);
}
}   // namespace f4m_141f53f80
