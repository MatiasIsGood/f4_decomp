// src/f4staging/f4blk_140600000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x140603bd0
namespace f4m_140603bd0 {
float FUN_140603bd0(uint64_t arg1, uint64_t arg2)
{
    const float value1 = *reinterpret_cast<const float*>(arg1 + 0x220);
    if (!(arg2 == 0)) {
        const float value131 = *reinterpret_cast<const float*>(arg2 + 0xc8);
        if (!(value131 == _mm_cvtss_f32(_mm_setzero_ps()))) {
            return value131;
        } else {
            return value1;
        }
    } else {
        return value1;
    }
}
}   // namespace f4m_140603bd0

// @f4 0x140603cf0
namespace f4m_140603cf0 {
float FUN_140603cf0(uint64_t arg1, uint64_t arg2)
{
    const float value1 = *reinterpret_cast<const float*>(arg1 + 0x240);
    if (!(arg2 == 0)) {
        const float value131 = *reinterpret_cast<const float*>(arg2 + 0xb0);
        if (!(value131 == _mm_cvtss_f32(_mm_setzero_ps()))) {
            return value131;
        } else {
            return value1;
        }
    } else {
        return value1;
    }
}
}   // namespace f4m_140603cf0

// @f4 0x140603e10
namespace f4m_140603e10 {
float FUN_140603e10(uint64_t arg1, uint64_t arg2)
{
    const float value1 = *reinterpret_cast<const float*>(arg1 + 0x260);
    if (!(arg2 == 0)) {
        const float value131 = *reinterpret_cast<const float*>(arg2 + 0x98);
        if (!(value131 == _mm_cvtss_f32(_mm_setzero_ps()))) {
            return value131;
        } else {
            return value1;
        }
    } else {
        return value1;
    }
}
}   // namespace f4m_140603e10
