// src/f4staging/f4blk_141230000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14123ba50
namespace f4m_14123ba50 {
// Maps value from [inMin, inMax] onto [outMin, outMax], clamping to the output range.
// src: reasoned name (a clamped linear range remap)
float MapRangeClamped(float value, float inMin, float inMax, float outMin, float outMax)
{
    float t = (value - inMin) / (inMax - inMin);
    if (t > 1.0f)
        t = 1.0f;
    else if (t < 0.0f)
        t = 0.0f;
    return (outMax - outMin) * t + outMin;
}
}   // namespace f4m_14123ba50

// @f4 0x14123bad0
namespace f4m_14123bad0 {
extern float DAT_142c48d60;

float FUN_14123bad0(float value, float lowBound, float midBound, float highBound,
                    float lowResult, float midResult, float highResult)
{
    float factor;

    if (value > midBound)
    {
        factor = (value - midBound) / (highBound - midBound);
        if (factor > DAT_142c48d60)
            factor = DAT_142c48d60;
        else if (factor < 0.0f)
            factor = 0.0f;
        return (highResult - midResult) * factor + midResult;
    }
    else
    {
        factor = (value - lowBound) / (midBound - lowBound);
        if (factor > DAT_142c48d60)
            factor = DAT_142c48d60;
        else if (factor < 0.0f)
            factor = 0.0f;
        return (midResult - lowResult) * factor + lowResult;
    }
}
}   // namespace f4m_14123bad0
