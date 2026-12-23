// src/f4staging/f4blk_140700000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14070b530
namespace f4m_14070b530 {
extern "C" float DAT_142c49dd8;   // pi
extern "C" float DAT_142c49ddc;   // -pi
extern "C" float DAT_142c54430;   // 2*pi

// src: reasoned name — wraps an angle into [-pi, pi].
float BSAngleWrapAndAbs(float angle)
{
    if (angle > DAT_142c49dd8)
    {
        angle -= DAT_142c49ddc;
        angle = fmodf(angle, DAT_142c54430);
        angle -= DAT_142c49dd8;
    }
    else if (angle < DAT_142c49ddc)
    {
        angle -= DAT_142c49ddc;
        angle = fmodf(angle, DAT_142c54430);
        angle += DAT_142c49dd8;
    }
    return fabsf(angle);
}
}   // namespace f4m_14070b530
