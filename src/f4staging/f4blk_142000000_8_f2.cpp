// src/f4staging/f4blk_142000000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <math.h>
#include <intrin.h>

// @f4 0x142008b00
namespace f4m_142008b00 {
// float BSCustomUtils::CalcTimeDeltaAdjustedGain(float aGain, float aTimeStep)
// src: PC_PDB_2019 0x142008b00
inline float Clamp_142008b00(const float& value, const float& low, const float& high)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_load_ss(&value), _mm_load_ss(&low)), _mm_load_ss(&high)));
}

namespace BSCustomUtils {

// src: PC_PDB_2019 0x142008b00
float CalcTimeDeltaAdjustedGain(float aGain, float aTimeStep)
{
    if (aGain == 1.0f)
        return aGain;
    return Clamp_142008b00(aGain * aTimeStep * 30.0f, 0.0f, 1.0f);
}

}
}   // namespace f4m_142008b00

// @f4 0x142008b50
namespace f4m_142008b50 {
struct Object_142008b50;

struct Object_142008b50
{
    float m0; // +0x0
};

float FUN_142936d50(float, float);

void FUN_142008b50(Object_142008b50* apArg1, float apArg2, float apArg3)
{
    if (apArg2 <= apArg3)
    {
        float value3;
        if (apArg1->m0 > apArg3)
        {
            float result = FUN_142936d50(apArg1->m0 - apArg2, apArg3 - apArg2);
            value3 = result + apArg2;
        }
        else
        {
            if (apArg1->m0 >= apArg2)
            {
                return;
            }
            float result2 = FUN_142936d50(apArg1->m0 - apArg2, apArg3 - apArg2);
            value3 = result2 + apArg3;
        }
        apArg1->m0 = value3;
    }
}
}   // namespace f4m_142008b50

// @f4 0x142008c40
namespace f4m_142008c40 {
// src: PC_PDB_2019 0x142008c40
class hkVector4f
{
public:
    float operator()(int i) const { return m_quad.m128_f32[i]; }
    __m128 m_quad;
};

namespace BSCustomUtils
{
float ComputeYawOffsetBetweenVectors(const hkVector4f& arVectorFrom, const hkVector4f& arVectorTo);
}

float BSCustomUtils::ComputeYawOffsetBetweenVectors(const hkVector4f& arVectorFrom, const hkVector4f& arVectorTo)
{
    float fOffset = atan2f(arVectorTo(0), arVectorTo(1)) - atan2f(arVectorFrom(0), arVectorFrom(1));
    if (fOffset < -3.14159274f)
        fOffset += 6.28318548f;
    if (fOffset > 3.14159274f)
        fOffset += -6.28318548f;
    return fOffset;
}
}   // namespace f4m_142008c40

// @f4 0x142008cb0
namespace f4m_142008cb0 {
extern "C" float atan2f(float y, float x);
// src: PC_PDB_2019 0x142008cb0
extern "C" float DAT_142c49ddc;
extern "C" float DAT_142c54430;
extern "C" float DAT_142c49dd8;
extern "C" float DAT_142eac494;
struct Vec { float x, y, z; };
float FUN_142008cb0(const Vec* self, const Vec* from)
{
    float len2 = from->x * from->x + from->y * from->y;
    __m128 sv = _mm_load_ss(&len2);
    sv = _mm_sqrt_ss(sv);
    float len = _mm_cvtss_f32(sv);
    float a = atan2f(from->z, len);
    float b = atan2f(self->z, len);
    float d = a - b;
    if (d < DAT_142c49ddc) d = DAT_142c54430 + d;
    if (d > DAT_142c49dd8) d += DAT_142eac494;
    return d;
}
}   // namespace f4m_142008cb0
