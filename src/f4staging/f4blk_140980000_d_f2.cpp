// src/f4staging/f4blk_140980000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14098d080
namespace f4m_14098d080 {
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
extern float FUN_1408c5e00(const LineSegment& arSegment, const NiPoint3& arPoint);

template<>
// src: PC_PDB_2019 0x14098d080
float CalculateDistanceDispatcher2<Sphere, SweptShape<Sphere> >::CalculateDistance(
    const Sphere& arShape1, const SweptShape<Sphere>& arShape2)
{
    Capsule capsule(arShape1, -arShape2.sweep);
    float radius = capsule.radius;
    float distanceSquared = FUN_1408c5e00(capsule.axis, arShape2.baseShape.center);
    radius += arShape2.baseShape.radius;
    if (!(distanceSquared > radius * radius))
        return 0.0f;
    return sqrtf(distanceSquared) - radius;
}
}
}   // namespace f4m_14098d080

// @f4 0x14098d180
namespace f4m_14098d180 {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float FUN_1408c6df0(const void* bound, const float* point);

float FUN_14098d180(const SphereBound* sphere, const void* bound)
{
    float distanceSquared = FUN_1408c6df0(bound, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace f4m_14098d180

// @f4 0x14098d1c0
namespace f4m_14098d1c0 {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float FUN_1408c6f50(const void* bound, const float* point);

float FUN_14098d1c0(const SphereBound* sphere, const void* bound)
{
    float distanceSquared = FUN_1408c6f50(bound, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace f4m_14098d1c0

// @f4 0x14098d200
namespace f4m_14098d200 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c5e00(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). The gap between the sphere and the capsule, or 0 when they overlap.
float FUN_14098d200(SphereShape* sphere, CapsuleShape* capsule)
{
    float distanceSquared = FUN_1408c5e00(capsule->segment, sphere->center);
    float radius = capsule->radius + sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_14098d200

// @f4 0x14098d260
namespace f4m_14098d260 {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float FUN_1408c6a40(const void* bound, const float* point);

float FUN_14098d260(const SphereBound* sphere, const void* bound)
{
    float distanceSquared = FUN_1408c6a40(bound, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace f4m_14098d260
