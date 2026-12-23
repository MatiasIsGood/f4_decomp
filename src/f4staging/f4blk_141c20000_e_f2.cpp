// src/f4staging/f4blk_141c20000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include "NiPoint3.h"
#include <math.h>

// @f4 0x141c2e0c0
namespace f4m_141c2e0c0 {
struct Rotation {
    float w, x, y, z;
    Rotation() {}
};

struct RotationKey {
    float time;
    Rotation value;

    const RotationKey& at(unsigned index, unsigned char stride) const {
        return *reinterpret_cast<const RotationKey*>(
            reinterpret_cast<const unsigned char*>(this) + index * stride);
    }
};

typedef void (*Interpolate)(float, const RotationKey*, const RotationKey*, Rotation&);
enum { RotationContent = 2, KeyTypeCount = 6, EulerKey = 4 };
extern Interpolate DAT_145c0aca0[][KeyTypeCount];

Rotation FUN_141c2e0c0(float time, const RotationKey* keys, int type, unsigned count,
                       unsigned& lastIndex, unsigned char stride) {
    if ((count == 1 || time == -FLT_MAX) && type != EulerKey)
        return keys->value;

    if (type == EulerKey) {
        Rotation result;
        DAT_145c0aca0[RotationContent][type](time, keys, 0, result);
        return result;
    }

    unsigned left = lastIndex;
    float leftTime = keys->at(left, stride).time;
    if (time < leftTime) {
        left = 0;
        leftTime = keys->time;
    }
    float rightTime = 0.0f;
    unsigned right;
    for (right = left + 1; right < count; ++right) {
        rightTime = keys->at(right, stride).time;
        if (time <= rightTime)
            break;
        leftTime = rightTime;
        ++left;
    }
    if (right >= count)
        right = count - 1;
    Interpolate interpolate = DAT_145c0aca0[RotationContent][type];
    float fraction = 1.0f;
    if (rightTime != leftTime)
        fraction = (time - leftTime) / (rightTime - leftTime);
    Rotation result;
    interpolate(fraction, &keys->at(left, stride), &keys->at(right, stride), result);
    lastIndex = left;
    return result;
}
}   // namespace f4m_141c2e0c0

// @f4 0x141c2e680
namespace f4m_141c2e680 {
class NiAnimationKey
{
protected:
    static bool Equal(const NiAnimationKey& key0, const NiAnimationKey& key1);

    float m_fTime;
};

class NiPosKey : public NiAnimationKey
{
protected:
    static bool Equal(const NiAnimationKey& key0, const NiAnimationKey& key1);

    NiPoint3 m_Pos;
};

// src: PC_PDB_2019 0x141c2e680
bool NiPosKey::Equal(const NiAnimationKey& key0, const NiAnimationKey& key1)
{
    if (!NiAnimationKey::Equal(key0, key1))
        return false;
    const NiPosKey& a = (const NiPosKey&)key0;
    const NiPosKey& b = (const NiPosKey&)key1;
    return a.m_Pos.x == b.m_Pos.x && a.m_Pos.y == b.m_Pos.y && a.m_Pos.z == b.m_Pos.z;
}
}   // namespace f4m_141c2e680

// @f4 0x141c2e6f0
namespace f4m_141c2e6f0 {
extern float DAT_142c4b1f4;

class NiPoint3 {
public:
    float x;
    float y;
    float z;
    NiPoint3() {}
    NiPoint3(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

class NiAnimationKey {
public:
    enum KeyType : int;
    float m_fTime;
};

class NiPosKey : public NiAnimationKey {
public:
    NiPoint3 m_Pos;
    static NiPoint3 GenInterp(float fTime, NiPosKey* pkKeys,
        NiAnimationKey::KeyType eType, unsigned int uiNumKeys,
        unsigned int& uiLastIdx, unsigned char ucSize);
};

typedef void (*NiPosKeyInterpFn)(float fTime, NiPosKey* pkKey0,
    NiPosKey* pkKey1, NiPoint3* pkResult);
extern "C" NiPosKeyInterpFn DAT_145c0acd0[];

// src: PC_PDB_2019 0x141c2e6f0
NiPoint3 NiPosKey::GenInterp(float fTime, NiPosKey* pkKeys,
    NiAnimationKey::KeyType eType, unsigned int uiNumKeys,
    unsigned int& uiLastIdx, unsigned char ucSize)
{
    if (uiNumKeys == 1 || fTime == DAT_142c4b1f4)
        return pkKeys->m_Pos;

    unsigned int uiIdx = uiLastIdx;
    float fTime0 = ((NiPosKey*)((char*)pkKeys + ucSize * uiIdx))->m_fTime;
    if (fTime < fTime0)
    {
        uiIdx = 0;
        fTime0 = pkKeys->m_fTime;
    }

    unsigned int uiNext = uiIdx + 1;
    float fTime1 = 0.0f;
    while (uiNext < uiNumKeys)
    {
        fTime1 = ((NiPosKey*)((char*)pkKeys + ucSize * uiNext))->m_fTime;
        if (fTime <= fTime1)
            break;
        fTime0 = fTime1;
        ++uiNext;
        ++uiIdx;
    }
    if (uiNext >= uiNumKeys)
        uiNext = uiNumKeys - 1;

    NiPosKeyInterpFn interpolate = DAT_145c0acd0[eType];
    float fRatio = 1.0f;
    if (fTime1 != fTime0)
        fRatio = (fTime - fTime0) / (fTime1 - fTime0);

    NiPoint3 kResult;
    interpolate(fRatio,
        (NiPosKey*)((char*)pkKeys + ucSize * uiIdx),
        (NiPosKey*)((char*)pkKeys + ucSize * uiNext), &kResult);
    uiLastIdx = uiIdx;
    return NiPoint3(kResult.x, kResult.y, kResult.z);
}
}   // namespace f4m_141c2e6f0

// @f4 0x141c2e8f0
namespace f4m_141c2e8f0 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float xValue, float yValue, float zValue)
      : x(xValue), y(yValue), z(zValue) {}
  NiPoint3 &operator=(const NiPoint3 &r) {
    x = r.x;
    y = r.y;
    z = r.z;
    return *this;
  }
  NiPoint3 operator*(float scalar) const {
    return NiPoint3(x * scalar, y * scalar, z * scalar);
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                    x * rhs.y - y * rhs.x);
  }
  float length() const { return sqrtf(dot(*this)); }
  float FUN_1400269b0();
};

inline NiPoint3 operator*(float s, const NiPoint3 &p) {
  return NiPoint3(s * p.x, s * p.y, s * p.z);
}
struct NiPosKey;
typedef void (*KeyDerivative)(float, const NiPosKey *, const NiPosKey *,
                              NiPoint3 &);
extern KeyDerivative DAT_145c0adf0[], DAT_145c0af10[];

// src: the path interpolator and path controller evaluate the position key's
// coordinate frame
void FUN_141c2e8f0(float time, const NiPosKey *first, const NiPosKey *next,
                   int type, NiPoint3 &tangent, NiPoint3 &normal,
                   NiPoint3 &binormal, float &curvature) {
  NiPoint3 velocity, acceleration;
  KeyDerivative firstDerivative = DAT_145c0adf0[type];
  KeyDerivative secondDerivative = DAT_145c0af10[type];
  firstDerivative(time, first, next, velocity);
  secondDerivative(time, first, next, acceleration);
  float speedSquared = velocity.dot(velocity);
  float inverseSpeed = 1.0f / sqrtf(speedSquared);
  tangent = velocity * inverseSpeed;
  curvature =
      velocity.cross(acceleration).length() * inverseSpeed * inverseSpeed;
  if (fabsf(curvature) > 1e-6f) {
    normal =
        speedSquared * acceleration - velocity.dot(acceleration) * velocity;
  } else {
    curvature = 0.0f;
    if (fabsf(tangent.x) > 1e-6f || fabsf(tangent.y) > 1e-6f) {
      normal.x = tangent.y;
      normal.y = -tangent.x;
      normal.z = 0.0f;
    } else {
      normal.z = tangent.y;
      normal.y = -tangent.z;
      normal.x = 0.0f;
    }
  }
  normal.FUN_1400269b0();
  binormal = tangent.cross(normal);
}
}   // namespace f4m_141c2e8f0
