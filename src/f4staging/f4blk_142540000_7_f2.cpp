// src/f4staging/f4blk_142540000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <math.h>

// @f4 0x1425473c0
namespace f4m_1425473c0 {
class NiQuaternion
{
public:
    NiQuaternion(float w, float x, float y, float z);
    NiQuaternion operator+(const NiQuaternion& rhs) const;
    float w, x, y, z;
};

static __forceinline NiQuaternion operator*(float s, const NiQuaternion& q)
{
    return NiQuaternion(s * q.w, s * q.x, s * q.y, s * q.z);
}

static __forceinline float Dot(const NiQuaternion& a, const NiQuaternion& b)
{
    return a.w * b.w + a.x * b.x + a.y * b.y + a.z * b.z;
}

namespace {

// src: PC_PDB_2019 0x1425473c0
void Interpolate(const NiQuaternion& arQuat0, const NiQuaternion& arQuat1, float afTime, NiQuaternion& arResult)
{
    const float one = 1.0f;
    if (afTime > one)
        afTime = one;
    else if (afTime < 0.0f)
        afTime = 0.0f;

    float sign = one;
    const float dot = _mm_cvtss_f32(_mm_mul_ss(_mm_load_ss(&arQuat1.w), _mm_set_ss(arQuat0.w)))
        + _mm_cvtss_f32(_mm_load_ss(&arQuat1.x)) * arQuat0.x
        + _mm_cvtss_f32(_mm_load_ss(&arQuat1.y)) * arQuat0.y
        + _mm_cvtss_f32(_mm_load_ss(&arQuat1.z)) * arQuat0.z;
    if (dot < 0.0f)
        sign = -1.0f;
    const float right = sign * afTime;
    const float left = one - afTime;
    arResult = (left * arQuat0) + (right * arQuat1);
    const float inverseLength = one / sqrtf(Dot(arResult, arResult));
    arResult.w *= inverseLength;
    arResult.x *= inverseLength;
    arResult.y *= inverseLength;
    arResult.z *= inverseLength;
}
}
}   // namespace f4m_1425473c0

// @f4 0x142547560
namespace f4m_142547560 {
extern const float DAT_146594d74;
extern const float DAT_146594d80;
extern const float DAT_146594d84;
extern "C" float fmodf(float, float);

namespace {

float WrapAngle(float angle, float range)
{
    if (range < 0.0f)
        return angle;
    if (angle > range)
        return fmodf(angle, range);
    if (angle < 0.0f)
        return fmodf(angle, range) + range;
    return angle;
}

// src: PC_PDB_2019 0x142547560
void WrapAngles(float& arfAngle1, float& arfAngle2)
{
    float a1 = arfAngle1;
    if (fabsf(a1) <= DAT_146594d74 && fabsf(arfAngle2) <= DAT_146594d74)
        return;

    float a2 = arfAngle2;
    a1 = WrapAngle(a1, DAT_146594d80);
    a2 = WrapAngle(a2, DAT_146594d80);

    if (fabsf(a2 - a1) < DAT_146594d84) {
        arfAngle1 = a1;
        arfAngle2 = a2;
    }
}

} // namespace
}   // namespace f4m_142547560
