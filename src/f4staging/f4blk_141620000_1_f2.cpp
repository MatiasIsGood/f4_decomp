// src/f4staging/f4blk_141620000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x141621b70
namespace f4m_141621b70 {
extern "C" void FUN_141704c20(void* self, float value);

extern "C" void FUN_141621b70(void* self, float value)
{
    float hi = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(self) + 0x354);
    float lo = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(self) + 0x350);
    float maxv = (lo > hi) ? lo : hi;
    float clamped = (maxv < 0.0f) ? 0.0f : maxv;
    float result = value - clamped;
    FUN_141704c20(reinterpret_cast<uint8_t*>(self) + 0x1C8, result);
}
}   // namespace f4m_141621b70
