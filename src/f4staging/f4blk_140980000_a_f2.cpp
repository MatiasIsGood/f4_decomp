// src/f4staging/f4blk_140980000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14098af90
namespace f4m_14098af90 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char DAT_145a5cfb8;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(DAT_145a5cfb8), flags(0) {}
};
struct LineSegment {
  NiPoint3 start, direction;
  float lengthSquared;
  LineSegment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  LineSegment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float FUN_1408c5f50(const LineSegment& arSegment1, const LineSegment& arSegment2);

template<>
// src: PC_PDB_2019 0x14098af90
float CalculateDistanceDispatcher2<SweptShape<Capsule>, Sphere>::CalculateDistance(
    const SweptShape<Capsule>& arShape1, const Sphere& arShape2)
{
    Capsule capsule(arShape2, -arShape1.sweep);
    float radius = capsule.radius;
    float distanceSquared = FUN_1408c5f50(arShape1.baseShape.axis, capsule.axis);
    radius += arShape1.baseShape.radius;
    if (!(distanceSquared > radius * radius))
        return 0.0f;
    return sqrtf(distanceSquared) - radius;
}
}
}   // namespace f4m_14098af90
