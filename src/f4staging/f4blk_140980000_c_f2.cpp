// src/f4staging/f4blk_140980000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x14098c000
namespace f4m_14098c000 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float FUN_1408c6a40(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float FUN_14098c000(const void* shape, PointShape* other)
{
    float distanceSquared = FUN_1408c6a40(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14098c000

// @f4 0x14098c030
namespace f4m_14098c030 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c6a40(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float FUN_14098c030(const void* shape, SphereShape* sphere)
{
    float distanceSquared = FUN_1408c6a40(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_14098c030

// @f4 0x14098c320
namespace f4m_14098c320 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float FUN_1408c6df0(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float FUN_14098c320(PointShape* other, const void* shape)
{
    float distanceSquared = FUN_1408c6df0(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14098c320

// @f4 0x14098c350
namespace f4m_14098c350 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float FUN_1408c6f50(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float FUN_14098c350(PointShape* other, const void* shape)
{
    float distanceSquared = FUN_1408c6f50(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14098c350

// @f4 0x14098c380
namespace f4m_14098c380 {
struct Point_14098c380
{
    float x, y, z;
};

class Sphere_14098c380
{
public:
    char pad[4];
    Point_14098c380 center;     // 0x04
    char pad10[0x20 - 0x10];
    float radius;               // 0x20
};

float FUN_1408c5e00(const Point_14098c380* a, const Point_14098c380* b);

float FUN_14098c380(const Sphere_14098c380* self, const Sphere_14098c380* other)
{
    float distSq = FUN_1408c5e00(&other->center, &self->center);
    float r = other->radius;
    if (distSq <= r * r)
        return 0.0f;
    return sqrtf(distSq) - r;
}
}   // namespace f4m_14098c380

// @f4 0x14098c3c0
namespace f4m_14098c3c0 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float FUN_1408c6a40(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float FUN_14098c3c0(PointShape* other, const void* shape)
{
    float distanceSquared = FUN_1408c6a40(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14098c3c0

// @f4 0x14098ccc0
namespace f4m_14098ccc0 {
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
// src: PC_PDB_2019 0x14098ccc0
float CalculateDistanceDispatcher2<Sphere, SweptShape<Capsule> >::CalculateDistance(
    const Sphere& arShape1, const SweptShape<Capsule>& arShape2)
{
    Capsule capsule(arShape1, -arShape2.sweep);
    float radius = capsule.radius;
    float distanceSquared = FUN_1408c5f50(capsule.axis, arShape2.baseShape.axis);
    radius += arShape2.baseShape.radius;
    if (!(distanceSquared > radius * radius))
        return 0.0f;
    return sqrtf(distanceSquared) - radius;
}
}
}   // namespace f4m_14098ccc0

// @f4 0x14098cf80
namespace f4m_14098cf80 {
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
class Point {
public:
    ShapeData shape;
    NiPoint3 position;
};
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float FUN_1408c5e00(const LineSegment& arSegment, const NiPoint3& arPoint);

template<>
// src: PC_PDB_2019 0x14098cf80
float CalculateDistanceDispatcher2<Sphere, SweptShape<Point> >::CalculateDistance(
    const Sphere& arShape1, const SweptShape<Point>& arShape2)
{
    Capsule capsule(arShape1, -arShape2.sweep);
    const float radius = capsule.radius;
    const float distanceSquared = FUN_1408c5e00(capsule.axis, arShape2.baseShape.position);
    if (!(distanceSquared > radius * radius))
        return 0.0f;
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}
}   // namespace f4m_14098cf80
