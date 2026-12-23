// src/f4staging/f4blk_1424e0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <float.h>

// @f4 0x1424eb130
namespace f4m_1424eb130 {
float FUN_1424eb130(float arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(static_cast<uint8_t>(arg3) == 0)) {
        const float value51 = 1.99000001f;
        if (!(!(arg1 >= value51))) {
            const float value141 = *reinterpret_cast<const float*>(arg2 + 0x2c);
            return value141;
        } else {
            const float value201 = 1.0f;
            if (!(arg1 > value201)) {
                const float value331 = *reinterpret_cast<const float*>(arg2 + 0x24);
                return (arg1 * value331);
            } else {
                const float value391 = 2.0f;
                if (!(arg1 > value391)) {
                    const float value601 = *reinterpret_cast<const float*>(arg2 + 0x28);
                    const float value651 = *reinterpret_cast<const float*>(arg2 + 0x24);
                    return (((value391 - arg1) * value651) + ((arg1 - value201) * value601));
                } else {
                    const float value821 = *reinterpret_cast<const float*>(arg2 + 0x28);
                    return ((arg1 - value201) * value821);
                }
            }
        }
    } else {
        const float value201 = 1.0f;
        if (!(arg1 > value201)) {
            const float value331 = *reinterpret_cast<const float*>(arg2 + 0x24);
            return (arg1 * value331);
        } else {
            const float value391 = 2.0f;
            if (!(arg1 > value391)) {
                const float value601 = *reinterpret_cast<const float*>(arg2 + 0x28);
                const float value651 = *reinterpret_cast<const float*>(arg2 + 0x24);
                return (((value391 - arg1) * value651) + ((arg1 - value201) * value601));
            } else {
                const float value821 = *reinterpret_cast<const float*>(arg2 + 0x28);
                return ((arg1 - value201) * value821);
            }
        }
    }
}
}   // namespace f4m_1424eb130

// @f4 0x1424eb280
namespace f4m_1424eb280 {
extern float DAT_142c48d60;
extern float DAT_142c49180;

void FUN_1424eb280(float arg1, uint64_t arg2, uint64_t arg3)
{
    const float value1 = DAT_142c48d60;
    if (!(arg1 > value1)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2 + 0x44);
        *reinterpret_cast<uint32_t*>(arg3) = value2;
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0x54);
        *reinterpret_cast<uint32_t*>(arg3 + 0x4) = value4;
        const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg2 + 0x64);
        *reinterpret_cast<uint32_t*>(arg3 + 0x8) = value6;
        return;
    }
    const float value2 = DAT_142c49180;
    if (!(arg1 > value2)) {
        const float value3 = *reinterpret_cast<const float*>(arg2 + 0x44);
        const float value4 = *reinterpret_cast<const float*>(arg2 + 0x48);
        *reinterpret_cast<float*>(arg3) = (((arg1 - value1) * value4) + ((value2 - arg1) * value3));
        const float value6 = *reinterpret_cast<const float*>(arg2 + 0x58);
        const float value7 = *reinterpret_cast<const float*>(arg2 + 0x54);
        *reinterpret_cast<float*>(arg3 + 0x4) = (((arg1 - value1) * value6) + ((value2 - arg1) * value7));
        const float value9 = *reinterpret_cast<const float*>(arg2 + 0x68);
        const float value10 = *reinterpret_cast<const float*>(arg2 + 0x64);
        *reinterpret_cast<float*>(arg3 + 0x8) = (((arg1 - value1) * value9) + ((value2 - arg1) * value10));
        return;
    }
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x48);
    *reinterpret_cast<uint32_t*>(arg3) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x58);
    *reinterpret_cast<uint32_t*>(arg3 + 0x4) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg2 + 0x68);
    *reinterpret_cast<uint32_t*>(arg3 + 0x8) = value7;
    return;
}
}   // namespace f4m_1424eb280

// @f4 0x1424eb320
namespace f4m_1424eb320 {
struct S1424eb320 { int f00; int f04; int f08; int f0c; int f10; int f14;
                  int f18; int f1c; int f20; int f24; float value28; };
float FUN_1424eb320(float lhs, S1424eb320* other) { return lhs * other->value28; }
}   // namespace f4m_1424eb320

// @f4 0x1424ebe50
namespace f4m_1424ebe50 {
bool FUN_1424ebe50(float a, float b, float* outRatio, float* outValue)
{
    float t = -a;
    if (b > 0.0f) {
        float ratio = (t < 0.0f ? -t : t) / b;
        *outRatio = ratio;
        *outValue = (t * 0.5f + a) * ratio;
        return true;
    }
    *outRatio = FLT_MAX;
    *outValue = FLT_MAX;
    return false;
}
}   // namespace f4m_1424ebe50
