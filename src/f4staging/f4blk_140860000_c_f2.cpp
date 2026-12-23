// src/f4staging/f4blk_140860000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14086c010
namespace f4m_14086c010 {
float FUN_1406c7d90(float value);  // the measured offset

// src: reasoned name. A value and its allowed range.
struct ToleranceCheck {
    float value;  // 00
    float range;  // 04
};

// src: reasoned name. Whether the measured offset is within half the range.
bool FUN_14086c010(const ToleranceCheck* check)
{
    return check->range * 0.5f > fabsf(FUN_1406c7d90(check->value));
}
}   // namespace f4m_14086c010
