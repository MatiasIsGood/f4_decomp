// src/f4staging/f4blk_140bf0000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>

// @f4 0x140bff3a0
namespace f4m_140bff3a0 {
float FUN_140bff3a0(uint8_t *self,float a1)
{
    float v1;
    float v2;

    v1 = (float)cosf((3.1415927f - a1 * 3.1415927f) * 0.5f);
    v2 = 1.0f;
    if ((v1 <= 1.0f) && (v2 = 0.0f, 0.0f <= v1)) {
        v2 = v1;
    }
    return v2;
}
}   // namespace f4m_140bff3a0
