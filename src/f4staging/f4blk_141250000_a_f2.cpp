// src/f4staging/f4blk_141250000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14125a1c0
namespace f4m_14125a1c0 {
extern unsigned __int64 DAT_145b5b6d8;
extern const float DAT_142c48d60;
// src: reasoned name; evaluates a timed sine or cosine easing curve and records expiration.
float EvaluateTimedEasingCurve(void* object)
{
    char* state = static_cast<char*>(object);
    float start = *reinterpret_cast<float*>(state + 0x50);
    float end = start + *reinterpret_cast<float*>(state + 0x4c);
    float maximum = DAT_142c48d60;
    bool expired = static_cast<float>(DAT_145b5b6d8) > end;
    *reinterpret_cast<bool*>(state + 0x54) = expired;
    if (!expired) {
    float fraction = (static_cast<float>(DAT_145b5b6d8) - start) / (end - start);
    float value;
    if (*reinterpret_cast<unsigned int*>(state + 0x48) == 1)
        value = cosf((3.1415927410125732f - fraction * 3.1415927410125732f) * 0.5f);
    else
        value = (maximum - sinf(fraction * 3.1415927410125732f + 1.5707963705062866f)) * 0.5f;
    if (value <= maximum) {
        if (value >= 0.0f)
            return value;
        return 0.0f;
    }
    }
    return maximum;
}
}   // namespace f4m_14125a1c0
