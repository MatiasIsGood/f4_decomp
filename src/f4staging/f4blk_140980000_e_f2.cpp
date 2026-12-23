// src/f4staging/f4blk_140980000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14098eba0
namespace f4m_14098eba0 {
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
extern unsigned DAT_145a5cfb8;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(static_cast<unsigned char>(DAT_145a5cfb8)), flags(0) {}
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
template<class A, class B> class CalculateDistanceDispatcher3 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float FUN_1408c5f50(const LineSegment& arSegment1, const LineSegment& arSegment2);


template<>
// src: PC_PDB_2019 0x14098eba0
float CalculateDistanceDispatcher3<SweptShape<Sphere>, SweptShape<Sphere> >::CalculateDistance(
    const SweptShape<Sphere>& arShape1, const SweptShape<Sphere>& arShape2)
{
    Capsule capsules[2] = {
        Capsule(arShape2.baseShape, arShape2.sweep),
        Capsule(arShape1.baseShape, arShape1.sweep)
    };
    const Capsule& second = capsules[0];
    const Capsule& first = capsules[1];
    float secondRadius = second.radius;
    float firstRadius = first.radius;
    float distanceSquared = FUN_1408c5f50(first.axis, second.axis);
    float radius = firstRadius + secondRadius;
    if (!(distanceSquared > radius * radius))
        return 0.0f;
    return sqrtf(distanceSquared) - radius;
}
}
}   // namespace f4m_14098eba0
