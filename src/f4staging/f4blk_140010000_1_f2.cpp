// src/f4staging/f4blk_140010000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1400119b0
namespace f4m_1400119b0 {
extern float DAT_142c49ddc;
extern float DAT_1436cb5c0;
extern float DAT_142c49dd8;
float FUN_1400119b0(float a, float b, float* sign) {
    float x = b - a;
    *sign = 0.0f;
    if (x == 0.0f)
        return x;
    *sign = 1.0f;
    if (x < 0.0f) {
        if (x > DAT_142c49ddc) {
            *sign = -1.0f;
            return -x;
        }
        return x + 6.2831854820251465f;
    }
    if (x > DAT_142c49dd8) {
        float r = DAT_1436cb5c0 - x;
        *sign = -1.0f;
        return r;
    }
    return x;
}
}   // namespace f4m_1400119b0
