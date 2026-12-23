// src/f4staging/f4blk_140cc0000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140cc5dd0
namespace f4m_140cc5dd0 {
extern float DAT_142c48d60;
extern float DAT_143789590;

float FUN_140cc5dd0(float x, float x2, float x3)
{
    float f;
    float result;
    float f2;
    f = (x - x3) / (x2 - x3);
    if (!(f <= (float)0)) {
        result = DAT_142c48d60;
        if (f < result) goto done;
        goto done2;
    }
    f = (float)0;
    done:
    result = f;
    done2:
    if (!(x > x3)) {
        f2 = DAT_143789590;
        if (!(result >= f2)) {
            result = f2;
        }
    }
    return result;
}
}   // namespace f4m_140cc5dd0
