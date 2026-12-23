// src/f4staging/f4blk_1416f0000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x1416ff770
namespace f4m_1416ff770 {
extern float DAT_142c48d60;
extern float DAT_14382e03c;
extern float DAT_145b04740;

void FUN_1416ff770(float arg1)
{
    if (!(arg1 == _mm_cvtss_f32(_mm_setzero_ps()))) {
        const float value81 = DAT_142c48d60;
        DAT_14382e03c = arg1;
        DAT_145b04740 = (value81 / arg1);
    }
}
}   // namespace f4m_1416ff770
