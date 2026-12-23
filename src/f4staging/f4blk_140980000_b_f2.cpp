// src/f4staging/f4blk_140980000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14098b610
namespace f4m_14098b610 {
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
// src: PC_PDB_2019 0x14098b610
float CalculateDistanceDispatcher2<SweptShape<Point>, Sphere>::CalculateDistance(
    const SweptShape<Point>& arShape1, const Sphere& arShape2)
{
    Capsule capsule(arShape2, -arShape1.sweep);
    const float radius = capsule.radius;
    const float distanceSquared = FUN_1408c5e00(capsule.axis, arShape1.baseShape.position);
    if (!(distanceSquared > radius * radius))
        return 0.0f;
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}
}   // namespace f4m_14098b610

// @f4 0x14098b850
namespace f4m_14098b850 {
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
// src: PC_PDB_2019 0x14098b850
float CalculateDistanceDispatcher2<SweptShape<Sphere>, Sphere>::CalculateDistance(
    const SweptShape<Sphere>& arShape1, const Sphere& arShape2)
{
    Capsule capsule(arShape2, -arShape1.sweep);
    float radius = capsule.radius;
    float distanceSquared = FUN_1408c5e00(capsule.axis, arShape1.baseShape.center);
    radius += arShape1.baseShape.radius;
    if (!(distanceSquared > radius * radius))
        return 0.0f;
    return sqrtf(distanceSquared) - radius;
}
}
}   // namespace f4m_14098b850

// @f4 0x14098b950
namespace f4m_14098b950 {
float FUN_1408c6ea0(const void* first, const void* second);  // squared distance between the two shapes

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float FUN_14098b950(const void* shapeA, const void* shapeB)
{
    float distanceSquared = FUN_1408c6ea0(shapeA, shapeB);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14098b950

// @f4 0x14098baa0
namespace f4m_14098baa0 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float FUN_1408c6df0(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float FUN_14098baa0(const void* shape, PointShape* other)
{
    float distanceSquared = FUN_1408c6df0(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14098baa0

// @f4 0x14098bad0
namespace f4m_14098bad0 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c6df0(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float FUN_14098bad0(const void* shape, SphereShape* sphere)
{
    float distanceSquared = FUN_1408c6df0(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_14098bad0

// @f4 0x14098bc40
namespace f4m_14098bc40 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float FUN_1408c6f50(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float FUN_14098bc40(const void* shape, PointShape* other)
{
    float distanceSquared = FUN_1408c6f50(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14098bc40

// @f4 0x14098bc70
namespace f4m_14098bc70 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c6f50(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float FUN_14098bc70(const void* shape, SphereShape* sphere)
{
    float distanceSquared = FUN_1408c6f50(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_14098bc70

// @f4 0x14098bcb0
namespace f4m_14098bcb0 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

float FUN_1408c5f50(const float* first, const float* second);  // squared distance between the two segments

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float FUN_14098bcb0(CapsuleShape* capsuleFirst, CapsuleShape* capsuleSecond)
{
    float distanceSquared = FUN_1408c5f50(capsuleFirst->segment, capsuleSecond->segment);
    float radius = capsuleFirst->radius + capsuleSecond->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_14098bcb0

// @f4 0x14098be30
namespace f4m_14098be30 {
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

float FUN_1408c5e00(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-distance template). The distance from the point to the capsule's
// surface, or 0 when the point is inside.
float FUN_14098be30(CapsuleShape* capsule, PointShape* other)
{
    float distanceSquared = FUN_1408c5e00(capsule->segment, other->point);
    float radius = capsule->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_14098be30

// @f4 0x14098be70
namespace f4m_14098be70 {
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

// src: reasoned name (one instance of a shape-test template). The gap between the capsule and the sphere, or 0 when they overlap.
float FUN_14098be70(CapsuleShape* capsule, SphereShape* sphere)
{
    float distanceSquared = FUN_1408c5e00(capsule->segment, sphere->center);
    float radius = capsule->radius + sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_14098be70
