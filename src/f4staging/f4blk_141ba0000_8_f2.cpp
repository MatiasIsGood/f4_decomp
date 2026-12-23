// src/f4staging/f4blk_141ba0000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x141ba8680
namespace f4m_141ba8680 {
// src: RTTI (.?AVNiPointLight@@); fields from this function, names from the modding community (Gamebryo)
class NiPointLight {
public:
    virtual ~NiPointLight();

    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    float constantAttenuation;   // 170
    float linearAttenuation;     // 174
    float quadraticAttenuation;  // 178
};

bool FUN_141bb59d0(NiPointLight* light, NiPointLight* other);  // NiLight::IsEqual

// src: modding community (NiObject::IsEqual, overridden by NiPointLight) and RTTI. Equal when the base light is equal
// and all three attenuation terms are the same.
bool IsEqual(NiPointLight* light, NiPointLight* other)
{
    if (!FUN_141bb59d0(light, other)) {
        return false;
    }
    if (light->constantAttenuation != other->constantAttenuation ||
        light->linearAttenuation != other->linearAttenuation ||
        light->quadraticAttenuation != other->quadraticAttenuation) {
        return false;
    }
    return true;
}
}   // namespace f4m_141ba8680

// @f4 0x141ba8930
namespace f4m_141ba8930 {
extern float DAT_143848bf0;

// A polynomial arc tangent of y/x, placed in the quadrant given by the signs of x and y.
float NiFastATan2(float x, float y)
{
    if (y == 0.0f && x == 0.0f) {
        return 0.0f;
    }
    float base = 0.0f;
    float ratio;
    if (fabsf(x) > fabsf(y)) {
        ratio = y / x;
        if (ratio > 0.0f) {
            base = DAT_143848bf0;
        } else if (ratio < 0.0f) {
            base = -DAT_143848bf0;
        } else {
            return x > 0.0f ? DAT_143848bf0 : -DAT_143848bf0;
        }
    } else {
        ratio = x / y;
        if (ratio == 0.0f) {
            return y > 0.0f ? 0.0f : 3.14159274f;
        }
    }
    float square = ratio * ratio;
    float result = ((((square * 0.0208351f - 0.085133f) * square + 0.180141f) * square - 0.3302995f) * square + 0.999866f) * ratio;
    if (base != 0.0f) {
        result = base - result;
    }
    if (x < 0.0f && y < 0.0f) {
        result += -3.14159274f;
    }
    if (x > 0.0f && y < 0.0f) {
        result += 3.14159274f;
    }
    return result;
}
}   // namespace f4m_141ba8930

// @f4 0x141ba8c10
namespace f4m_141ba8c10 {
// src: PC_PDB_2019 (NiQuaternion)
class NiQuaternion
{
public:
    static __forceinline float Dot(const NiQuaternion& p, const NiQuaternion& q)
    {
        return p.m_fW * q.m_fW + p.m_fX * q.m_fX + p.m_fY * q.m_fY + p.m_fZ * q.m_fZ;
    }

    __forceinline void Normalize()
    {
        float fLength = m_fW * m_fW + m_fX * m_fX + m_fY * m_fY + m_fZ * m_fZ;
        float fInvLength = 1.0f / sqrtf(fLength);
        m_fW *= fInvLength;
        m_fX *= fInvLength;
        m_fY *= fInvLength;
        m_fZ *= fInvLength;
    }

    void Slerp(float t, const NiQuaternion& p, const NiQuaternion& q);

    float m_fW;   // 00
    float m_fX;   // 04
    float m_fY;   // 08
    float m_fZ;   // 0c
};

// src: reasoned (the parameter warp of the fast slerp below; fCos is the attenuated cosine)
static __forceinline float CounterWarp(float t, float fCos)
{
    const float WORST_CASE_SLOPE = 0.58549219f;
    float fFactor = 1.0f - fCos;
    fFactor *= fFactor;
    float fK = WORST_CASE_SLOPE * fFactor;
    return t * (fK * t * (2.0f * t - 3.0f) + 1.0f + fK);
}

// src: PC_PDB_2019 0x141ba8c10 (Gamebryo/CoreLibs/NiMain/NiQuaternion.cpp)
// Fast slerp: a normalized lerp whose parameter is warped by a cubic so the result follows the arc closely
// (the published "hacking quaternions" correction; p and q are unit length with a non-negative dot product).
void NiQuaternion::Slerp(float t, const NiQuaternion& p, const NiQuaternion& q)
{
    const float ATTENUATION = 0.82279687f;

    float fCos = Dot(p, q);
    fCos *= ATTENUATION;
    float fT;
    if (t <= 0.5f)
        fT = CounterWarp(t, fCos);
    else
        fT = 1.0f - CounterWarp(1.0f - t, fCos);

    m_fW = p.m_fW + (q.m_fW - p.m_fW) * fT;
    m_fX = p.m_fX + (q.m_fX - p.m_fX) * fT;
    m_fY = p.m_fY + (q.m_fY - p.m_fY) * fT;
    m_fZ = p.m_fZ + (q.m_fZ - p.m_fZ) * fT;
    Normalize();
}
}   // namespace f4m_141ba8c10

// @f4 0x141ba8e90
namespace f4m_141ba8e90 {
struct Quaternion{float w,x,y,z;Quaternion(){} };
inline float ClampedACos(float x){if(x>-1.0f){if(x<1.0f)return acosf(x);return 0.0f;}return 3.1415927410125732f;}
Quaternion FUN_141ba8e90(const Quaternion& q){
 float angle=ClampedACos(q.w);float sine=sinf(angle);float coeff;
 if(fabsf(sine)<0.001f)coeff=1.0f;else coeff=angle/sine;
 Quaternion result;result.w=0.0f;result.x=coeff*q.x;result.y=coeff*q.y;result.z=coeff*q.z;return result;
}
}   // namespace f4m_141ba8e90

// @f4 0x141ba8f50
#pragma push_macro("NI_PI")
namespace f4m_141ba8f50 {

// src: Gamebryo 2.6, CoreLibs/NiMain/NiMath.h, Win32/NiMath.inl
#define NI_PI 3.1415926535897932f
inline float NiAbs(float fValue)
{
    return float(fabs(fValue));
}

inline float NiACos(float fValue)
{
    if (-1.0f < fValue)
    {
        if (fValue < 1.0f)
            return float(acos(fValue));
        else
            return 0.0f;
    }
    else
    {
        return NI_PI;
    }
}

inline float NiSin(float fRadians)
{
    return float(sin(fRadians));
}

// src: PC_PDB_2019 0x141ba8f50 (NiQuaternion, Size=0x10); Gamebryo 2.6 NiQuaternion.h
class NiQuaternion
{
public:
    // src: Gamebryo 2.6 NiQuaternion.cpp:25-28,35-39
    NiQuaternion(float w, float x, float y, float z) :
        m_fW(w), m_fX(x), m_fY(y), m_fZ(z)
    {
    }

    NiQuaternion operator+(const NiQuaternion& q) const
    {
        return NiQuaternion(m_fW + q.m_fW, m_fX + q.m_fX,
            m_fY + q.m_fY, m_fZ + q.m_fZ);
    }

    NiQuaternion operator*(const NiQuaternion& q) const
    {
        return NiQuaternion(*this) *= q;
    }

    // src: PC_PDB_2019 0x140805f60 NiQuaternion.inl; Gamebryo 2.6 NiQuaternion.cpp:80-86
    NiQuaternion& operator*=(const NiQuaternion& q)
    {
        float w = m_fW * q.m_fW - m_fX * q.m_fX - m_fY * q.m_fY - m_fZ * q.m_fZ;
        float x = m_fW * q.m_fX + m_fX * q.m_fW + m_fY * q.m_fZ - m_fZ * q.m_fY;
        float y = m_fW * q.m_fY + m_fY * q.m_fW + m_fZ * q.m_fX - m_fX * q.m_fZ;
        float z = m_fW * q.m_fZ + m_fZ * q.m_fW + m_fX * q.m_fY - m_fY * q.m_fX;

        m_fW = w;
        m_fX = x;
        m_fY = y;
        m_fZ = z;
        return *this;
    }

    // src: Gamebryo 2.6 NiQuaternion.cpp:22,89-109
    static NiQuaternion UnitInverse(const NiQuaternion& p)
    {
        return NiQuaternion(p.m_fW, -p.m_fX, -p.m_fY, -p.m_fZ);
    }

    static NiQuaternion Log(const NiQuaternion& q)
    {
        float angle = NiACos(q.m_fW);
        float sn = NiSin(angle);
        float coeff = NiAbs(sn) < 1e-03f ? 1.0f : angle / sn;

        return NiQuaternion(0.0f, coeff * q.m_fX, coeff * q.m_fY, coeff * q.m_fZ);
    }

    static NiQuaternion Exp(const NiQuaternion& q);
    static NiQuaternion Intermediate(const NiQuaternion& q0,
        const NiQuaternion& q1, const NiQuaternion& q2);

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

inline NiQuaternion operator*(float c, const NiQuaternion& q)
{
    return NiQuaternion(c * q.m_fW, c * q.m_fX, c * q.m_fY, c * q.m_fZ);
}

// src: PC_PDB_2019 0x141ba8f50; Gamebryo 2.6, CoreLibs/NiMain/NiQuaternion.cpp:111
NiQuaternion NiQuaternion::Intermediate(const NiQuaternion& q0,
    const NiQuaternion& q1, const NiQuaternion& q2)
{
    NiQuaternion inv = UnitInverse(q1);
    NiQuaternion exp = Exp(-0.25f * (Log(inv * q0) + Log(inv * q2)));

    return q1 * exp;
}
}   // namespace f4m_141ba8f50
#pragma pop_macro("NI_PI")
