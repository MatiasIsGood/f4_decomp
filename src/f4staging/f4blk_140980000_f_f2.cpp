// src/f4staging/f4blk_140980000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14098f760
namespace f4m_14098f760 {
extern "C" {
extern char DAT_145a5cfb8;
float FUN_1408c5f50(const float* ray, const float* target);
}

// A capsule query: start point, radius, and end point.
struct CapsuleQuery {
    uint64_t header;
    float startX;
    float startY;
    float startZ;
    float radius;
    float endX;
    float endY;
    float endZ;
};

struct TargetShape {
    float header;
    float values[7];
    float radius;
};

struct QueryData {
    uint16_t flags;
    uint8_t mode;
    uint8_t reserved;
    float origin[3];
    float direction[3];
    float directionLengthSquared;
    float radius;
};

// Swept capsule against a shape: returns the penetration depth past the
// combined radii, or zero when the shapes do not reach each other.
float FUN_14098f760(const CapsuleQuery* capsule, const TargetShape* target)
{
    QueryData query;
    query.flags = 0;
    query.mode = DAT_145a5cfb8;
    query.reserved = 0;

    float x = capsule->startX;
    float y = capsule->startY;
    float z = capsule->startZ;

    float dx = (x + capsule->endX) - x;
    float dy = (y + capsule->endY) - y;
    float dz = (z + capsule->endZ) - z;
    float radius = capsule->radius;

    query.origin[0] = x;
    query.origin[1] = y;
    query.origin[2] = z;
    query.direction[0] = dx;
    query.direction[1] = dy;
    query.direction[2] = dz;
    query.directionLengthSquared = dy * dy + dx * dx + dz * dz;
    query.radius = radius;

    float distance = FUN_1408c5f50(query.origin, target->values);
    float combined = radius + target->radius;
    if (distance <= combined * combined)
        return 0.0f;
    return sqrtf(distance) - combined;
}
}   // namespace f4m_14098f760

// @f4 0x14098f9b0
namespace f4m_14098f9b0 {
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
template<class A, class B> class CalculateDistanceDispatcher3 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float FUN_1408c5e00(const LineSegment& arSegment, const NiPoint3& arPoint);

template<>
// src: PC_PDB_2019 0x14098f9b0
float CalculateDistanceDispatcher3<SweptShape<Sphere>, Point >::CalculateDistance(
    const SweptShape<Sphere>& arShape1, const Point& arShape2)
{
    Capsule capsule(arShape1.baseShape, arShape1.sweep);
    float radius = capsule.radius;
    float distanceSquared = FUN_1408c5e00(capsule.axis, arShape2.position);
    if (!(distanceSquared > radius * radius))
        return 0.0f;
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}
}   // namespace f4m_14098f9b0

// @f4 0x14098fa90
namespace f4m_14098fa90 {
float FUN_1408c6ea0(const void* first, const void* second);  // squared distance between the two shapes

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float FUN_14098fa90(const void* shapeA, const void* shapeB)
{
    float distanceSquared = FUN_1408c6ea0(shapeA, shapeB);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14098fa90

// @f4 0x14098fc80
namespace f4m_14098fc80 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float FUN_1408c6df0(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float FUN_14098fc80(const void* shape, PointShape* other)
{
    float distanceSquared = FUN_1408c6df0(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14098fc80

// @f4 0x14098fcb0
namespace f4m_14098fcb0 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c6df0(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float FUN_14098fcb0(const void* shape, SphereShape* sphere)
{
    float distanceSquared = FUN_1408c6df0(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_14098fcb0

// @f4 0x14098fec0
namespace f4m_14098fec0 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float FUN_1408c6f50(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float FUN_14098fec0(const void* shape, PointShape* other)
{
    float distanceSquared = FUN_1408c6f50(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14098fec0

// @f4 0x14098fef0
namespace f4m_14098fef0 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c6f50(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float FUN_14098fef0(const void* shape, SphereShape* sphere)
{
    float distanceSquared = FUN_1408c6f50(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_14098fef0

// @f4 0x14098ff30
namespace f4m_14098ff30 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

float FUN_1408c5f50(const float* first, const float* second);  // squared distance between the two segments

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float FUN_14098ff30(CapsuleShape* capsuleFirst, CapsuleShape* capsuleSecond)
{
    float distanceSquared = FUN_1408c5f50(capsuleFirst->segment, capsuleSecond->segment);
    float radius = capsuleFirst->radius + capsuleSecond->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_14098ff30
