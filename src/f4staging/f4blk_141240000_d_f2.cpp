// src/f4staging/f4blk_141240000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14124d290
namespace f4m_14124d290 {
// Retarget a value and estimate how long the change will take: no work if the
// target is unchanged; otherwise divide the distance from the current base by
// the rate, or snap to the target when the rate is not positive.
// src: reasoned name

void FUN_14124d290(void* selfRaw, float target, float rate)
{
    char* self = (char*)selfRaw;
    float* base = (float*)(self + 0x170);
    float* current = (float*)(self + 0x174);
    float* timeLeft = (float*)(self + 0x178);

    if (target == *current)
        return;

    *current = target;
    if (rate <= 0.0f) {
        *base = target;
        *timeLeft = 0.0f;
    } else {
        *timeLeft = (target - *base) / rate;
    }
}
}   // namespace f4m_14124d290
