// src/f4staging/f4blk_140930000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14093c320
namespace f4m_14093c320 {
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
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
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
class Capsule;
class Sphere {
public:
  unsigned short type;
  unsigned char category, flags;
  NiPoint3 center;
  float radius;
};

template<class T> class SweptShape {
public:
  unsigned shapeType;
  T shape;
  NiPoint3 sweep;
};

extern NiPoint3 FUN_1408cb860(const Capsule& arCapsule, const NiPoint3& arDirection);

inline NiPoint3 CalculateSupport(const Sphere& arSphere, const NiPoint3& arDirection) {
  NiPoint3 unit(arDirection);
  unit.Unitize();
  return arSphere.center + unit * arSphere.radius;
}

inline NiPoint3 CalculateSupport(const SweptShape<Sphere>& shape, const NiPoint3& arDirection) {
  NiPoint3 support = CalculateSupport(shape.shape, arDirection);
  const NiPoint3& edge = shape.sweep;
  if (edge.dot(arDirection) > 0.0f) {
    support.x += edge.x;
    support.y += edge.y;
    support.z += edge.z;
  }
  return support;
}

template<class A, class B>
NiPoint3 CalculateSupport(const A&, const B&, const NiPoint3&);

template<>
// src: PC_PDB_2019 0x14093c320
NiPoint3 CalculateSupport<Capsule, SweptShape<Sphere> >(
    const Capsule& arShape1, const SweptShape<Sphere>& arShape2,
    const NiPoint3& arDirection)
{
  NiPoint3 support1 = FUN_1408cb860(arShape1, arDirection);
  return support1 - CalculateSupport(arShape2, -arDirection);
}
}
}   // namespace f4m_14093c320

// @f4 0x14093c760
namespace f4m_14093c760 {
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
class Capsule;
class Sphere {
public:
  unsigned short type;
  unsigned char category, flags;
  NiPoint3 center;
  float radius;
};

extern NiPoint3 FUN_1408cb860(const Capsule& arCapsule, const NiPoint3& arDirection);

inline NiPoint3 CalculateSupport(const Sphere& arSphere, const NiPoint3& arDirection) {
  NiPoint3 unit(arDirection);
  unit.Unitize();
  return arSphere.center + unit * arSphere.radius;
}

template<class A, class B>
NiPoint3 CalculateSupport(const A&, const B&, const NiPoint3&);

template<>
// src: PC_PDB_2019 0x14093c760
NiPoint3 CalculateSupport<Capsule, Sphere>(const Capsule& arShape1, const Sphere& arShape2,
                                         const NiPoint3& arDirection)
{
  NiPoint3 support1 = FUN_1408cb860(arShape1, arDirection);
  return support1 - CalculateSupport(arShape2, -arDirection);
}
}
}   // namespace f4m_14093c760
