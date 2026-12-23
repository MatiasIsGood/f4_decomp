// src/f4staging/f4blk_140930000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14093d2b0
namespace f4m_14093d2b0 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    NiPoint3 operator-() const
    {
        return NiPoint3(-x, -y, -z);
    }

    NiPoint3 operator+(const NiPoint3& rhs) const
    {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    NiPoint3 operator-(const NiPoint3& rhs) const
    {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    NiPoint3& operator+=(const NiPoint3& rhs)
    {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }

    NiPoint3 operator*(float s) const
    {
        return NiPoint3(x * s, y * s, z * s);
    }

    float Dot(const NiPoint3& rhs) const
    {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }

    NiPoint3 Unit() const
    {
        float lenSq = x * x + y * y + z * z;
        float len = sqrtf(lenSq);
        if (len > 1e-6f) {
            float inv = 1.0f / len;
            return NiPoint3(x * inv, y * inv, z * inv);
        }
        return NiPoint3(0.0f, 0.0f, 0.0f);
    }
};

namespace CombatMathUtilities {
template <class Derived>
class ShapeT {
public:
    uint32_t typeTag;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Box;
class Capsule;
class Cone;
class HalfSpace;

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;
};

NiPoint3 CalculateSupport(const Cone& arShape, const NiPoint3& arDirection);

static __forceinline NiPoint3 CalculateSupport(const Sphere& arSphere, const NiPoint3& arDirection)
{
    return arSphere.Center + arDirection.Unit() * arSphere.fRadius;
}

template <class T>
__forceinline NiPoint3 CalculateSupportInline(const SweptShape<T>& arSweptShape, const NiPoint3& arDirection)
{
    NiPoint3 pt = CalculateSupport(arSweptShape.mShape, arDirection);
    if (arSweptShape.Translation.Dot(arDirection) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

static __forceinline NiPoint3 CalculateSupport(const SweptShape<Sphere>& arSweptShape, const NiPoint3& arDirection)
{
    return CalculateSupportInline(arSweptShape, arDirection);
}

template <class S1, class S2>
NiPoint3 CalculateSupport(const S1& arShape1, const S2& arShape2, const NiPoint3& arDirection);

// src: PC_PDB_2019 0x14093d2b0
template <>
NiPoint3 CalculateSupport<
    Cone,
    SweptShape<SweptShape<Sphere> >
>(
    const Cone& arShape1,
    const SweptShape<SweptShape<Sphere> >& arShape2,
    const NiPoint3& arDirection)
{
    NiPoint3 support1 = CalculateSupport(arShape1, arDirection);
    return support1 - CalculateSupportInline(arShape2, -arDirection);
}
}
}   // namespace f4m_14093d2b0

// @f4 0x14093de20
namespace f4m_14093de20 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    return NiPoint3(x * scale, y * scale, z * scale);
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    NiPoint3 result(*this);
    result.x -= rhs.x;
    result.y -= rhs.y;
    result.z -= rhs.z;
    return result;
  }
  NiPoint3 operator-() const {
    return NiPoint3(-x, -y, -z);
  }
  void Unitize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      const float inverse = 1.0f / length;
      x *= inverse;
      y *= inverse;
      z *= inverse;
    } else {
      x = 0.0f;
      y = 0.0f;
      z = 0.0f;
    }
  }
};

namespace CombatMathUtilities {
class Cone;
class Sphere {
public:
  unsigned short type;
  unsigned char category, flags;
  NiPoint3 center;
  float radius;
};

extern NiPoint3 FUN_1408cb980(const Cone& arCone, const NiPoint3& arDirection);

inline NiPoint3 CalculateSupport(const Sphere& arSphere, const NiPoint3& arDirection) {
  NiPoint3 unit(arDirection);
  unit.Unitize();
  return arSphere.center + unit * arSphere.radius;
}

template<class A, class B>
NiPoint3 CalculateSupport(const A&, const B&, const NiPoint3&);

template<>
// src: PC_PDB_2019 0x14093de20
NiPoint3 CalculateSupport<Cone, Sphere>(const Cone& arShape1, const Sphere& arShape2,
                                         const NiPoint3& arDirection)
{
  NiPoint3 support1 = FUN_1408cb980(arShape1, arDirection);
  return support1 - CalculateSupport(arShape2, -arDirection);
}
}
}   // namespace f4m_14093de20
