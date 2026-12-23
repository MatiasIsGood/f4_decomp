// src/f4staging/f4blk_1409c0000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1409cbf70
namespace f4m_1409cbf70 {
extern void* DAT_1459d6fd0;   // the object this applies to
extern float DAT_14372c5e8;   // the push scale

void FUN_1409cb800(float push);  // applies the push

// src: reasoned name. For that object only: when moving forward and the change is negative, applies a push against it.
void FUN_1409cbf70(void* object, float forward, float change)
{
    if (object == DAT_1459d6fd0 && forward > 0.0f && change < 0.0f) {
        FUN_1409cb800(-(DAT_14372c5e8 * change));
    }
}
}   // namespace f4m_1409cbf70
