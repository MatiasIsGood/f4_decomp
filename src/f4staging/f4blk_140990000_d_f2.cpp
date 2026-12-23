// src/f4staging/f4blk_140990000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x14099d160
namespace f4m_14099d160 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float FUN_1408c6f50(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float FUN_14099d160(const void* shape, PointShape* other)
{
    float distanceSquared = FUN_1408c6f50(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14099d160

// @f4 0x14099d190
namespace f4m_14099d190 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c6f50(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float FUN_14099d190(const void* shape, SphereShape* sphere)
{
    float distanceSquared = FUN_1408c6f50(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_14099d190

// @f4 0x14099d1d0
namespace f4m_14099d1d0 {
struct Vec3 {
    float x, y, z;
};

struct Sphere {
    uint32_t kind;      // 0x00
    Vec3 center;        // 0x04
    uint64_t unk10;     // 0x10
    uint64_t unk18;     // 0x18
    float radius;       // 0x20
};

float FUN_1408c5f50(const Vec3* a, const Vec3* b);

// src: reasoned name - gap between two bounding spheres (distance minus sum of radii), clamped to zero.
float ComputeSphereGap(const Sphere* a, const Sphere* b) {
    float distSq = FUN_1408c5f50(&a->center, &b->center);
    float sum = a->radius + b->radius;
    float sumSq = sum * sum;
    if (distSq <= sumSq)
        return 0.0f;
    return sqrtf(distSq) - sum;
}
}   // namespace f4m_14099d1d0

// @f4 0x14099d350
namespace f4m_14099d350 {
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
float FUN_14099d350(CapsuleShape* capsule, PointShape* other)
{
    float distanceSquared = FUN_1408c5e00(capsule->segment, other->point);
    float radius = capsule->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_14099d350

// @f4 0x14099d390
namespace f4m_14099d390 {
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
float FUN_14099d390(CapsuleShape* capsule, SphereShape* sphere)
{
    float distanceSquared = FUN_1408c5e00(capsule->segment, sphere->center);
    float radius = capsule->radius + sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_14099d390

// @f4 0x14099d520
namespace f4m_14099d520 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float FUN_1408c6a40(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float FUN_14099d520(const void* shape, PointShape* other)
{
    float distanceSquared = FUN_1408c6a40(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14099d520

// @f4 0x14099d550
namespace f4m_14099d550 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c6a40(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float FUN_14099d550(const void* shape, SphereShape* sphere)
{
    float distanceSquared = FUN_1408c6a40(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_14099d550

// @f4 0x14099d700
namespace f4m_14099d700 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class HalfSpace : public Shape
{
public:
    NiPoint3 normal;
    float distance;    // of the plane, along the normal
    NiPoint3 origin;
};

class Sphere : public Shape
{
public:
    NiPoint3 center;
    float radius;
};

template <class ShapeA, class ShapeB>
class CalculateDistanceDispatcher
{
public:
    static float CalculateDistance(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CalculateDistanceDispatcher<ShapeA, ShapeB>::CalculateDistance fill the same table; the pair follows from the entry)
template <>
float CalculateDistanceDispatcher<HalfSpace, Sphere>::CalculateDistance(const Shape& shapeA, const Shape& shapeB)
{
    const HalfSpace& halfSpace = static_cast<const HalfSpace&>(shapeA);
    const Sphere& sphere = static_cast<const Sphere&>(shapeB);
    const float distance = halfSpace.normal.x * sphere.center.x + halfSpace.normal.y * sphere.center.y +
                           halfSpace.normal.z * sphere.center.z - halfSpace.distance;
    if (distance <= sphere.radius)
        return 0.0f;
    return distance - sphere.radius;
}

}
}   // namespace f4m_14099d700

// @f4 0x14099d840
namespace f4m_14099d840 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float FUN_1408c6df0(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float FUN_14099d840(PointShape* other, const void* shape)
{
    float distanceSquared = FUN_1408c6df0(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14099d840

// @f4 0x14099d870
namespace f4m_14099d870 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float FUN_1408c6f50(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float FUN_14099d870(PointShape* other, const void* shape)
{
    float distanceSquared = FUN_1408c6f50(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14099d870

// @f4 0x14099d8a0
namespace f4m_14099d8a0 {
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

// src: reasoned name (one instance of a shape-test template). The distance from the point to the capsule's surface, or 0 when the point is inside.
float FUN_14099d8a0(PointShape* other, CapsuleShape* capsule)
{
    float distanceSquared = FUN_1408c5e00(capsule->segment, other->point);
    float radius = capsule->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_14099d8a0

// @f4 0x14099d8e0
namespace f4m_14099d8e0 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float FUN_1408c6a40(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float FUN_14099d8e0(PointShape* other, const void* shape)
{
    float distanceSquared = FUN_1408c6a40(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14099d8e0

// @f4 0x14099d950
namespace f4m_14099d950 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Point : public Shape
{
public:
    NiPoint3 position;
};

class Sphere : public Shape
{
public:
    NiPoint3 center;
    float radius;
};

template <class ShapeA, class ShapeB>
class CalculateDistanceDispatcher
{
public:
    static float CalculateDistance(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CalculateDistanceDispatcher<ShapeA, ShapeB>::CalculateDistance fill the same table; the pair follows from the entry)
template <>
float CalculateDistanceDispatcher<Point, Sphere>::CalculateDistance(const Shape& shapeA, const Shape& shapeB)
{
    const Point& point = static_cast<const Point&>(shapeA);
    const Sphere& sphere = static_cast<const Sphere&>(shapeB);
    const float offsetX = point.position.x - sphere.center.x;
    const float offsetY = point.position.y - sphere.center.y;
    const float offsetZ = point.position.z - sphere.center.z;
    const float distanceSquared = offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ;
    const float radius = sphere.radius;
    if (distanceSquared <= radius * radius)
        return 0.0f;
    return sqrtf(distanceSquared) - radius;
}

}
}   // namespace f4m_14099d950

// @f4 0x14099d9a0
namespace f4m_14099d9a0 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Sphere : public Shape
{
public:
    NiPoint3 center;
    float radius;
};

template <class ShapeA, class ShapeB>
class CalculateDistanceDispatcher
{
public:
    static float CalculateDistance(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CalculateDistanceDispatcher<ShapeA, ShapeB>::CalculateDistance fill the same table; the pair follows from the entry)
template <>
float CalculateDistanceDispatcher<Sphere, Sphere>::CalculateDistance(const Shape& shapeA, const Shape& shapeB)
{
    const Sphere& sphere = static_cast<const Sphere&>(shapeA);
    const Sphere& otherSphere = static_cast<const Sphere&>(shapeB);
    const float offsetX = sphere.center.x - otherSphere.center.x;
    const float offsetY = sphere.center.y - otherSphere.center.y;
    const float offsetZ = sphere.center.z - otherSphere.center.z;
    const float distanceSquared = offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ;
    const float radius = sphere.radius + otherSphere.radius;
    if (distanceSquared <= radius * radius)
        return 0.0f;
    return sqrtf(distanceSquared) - radius;
}

}
}   // namespace f4m_14099d9a0

// @f4 0x14099dae0
namespace f4m_14099dae0 {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float FUN_1408c6df0(const void* bound, const float* point);

float FUN_14099dae0(const SphereBound* sphere, const void* bound)
{
    float distanceSquared = FUN_1408c6df0(bound, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace f4m_14099dae0

// @f4 0x14099db20
namespace f4m_14099db20 {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float FUN_1408c6f50(const void* bound, const float* point);

float FUN_14099db20(const SphereBound* sphere, const void* bound)
{
    float distanceSquared = FUN_1408c6f50(bound, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace f4m_14099db20

// @f4 0x14099db60
namespace f4m_14099db60 {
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
float FUN_14099db60(SphereShape* sphere, CapsuleShape* capsule)
{
    float distanceSquared = FUN_1408c5e00(capsule->segment, sphere->center);
    float radius = capsule->radius + sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_14099db60

// @f4 0x14099dbc0
namespace f4m_14099dbc0 {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float FUN_1408c6a40(const void* bound, const float* point);

float FUN_14099dbc0(const SphereBound* sphere, const void* bound)
{
    float distanceSquared = FUN_1408c6a40(bound, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace f4m_14099dbc0

// @f4 0x14099dc00
namespace f4m_14099dc00 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Sphere : public Shape
{
public:
    NiPoint3 center;
    float radius;
};

class HalfSpace : public Shape
{
public:
    NiPoint3 normal;
    float distance;    // of the plane, along the normal
    NiPoint3 origin;
};

template <class ShapeA, class ShapeB>
class CalculateDistanceDispatcher
{
public:
    static float CalculateDistance(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CalculateDistanceDispatcher<ShapeA, ShapeB>::CalculateDistance fill the same table; the pair follows from the entry)
template <>
float CalculateDistanceDispatcher<Sphere, HalfSpace>::CalculateDistance(const Shape& shapeA, const Shape& shapeB)
{
    const HalfSpace& halfSpace = static_cast<const HalfSpace&>(shapeB);
    const Sphere& sphere = static_cast<const Sphere&>(shapeA);
    const float distance = halfSpace.normal.Dot(sphere.center) - halfSpace.distance;
    const float radius = sphere.radius;
    if (distance <= radius)
        return 0.0f;
    return distance - radius;
}

}
}   // namespace f4m_14099dc00

// @f4 0x14099dc50
namespace f4m_14099dc50 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Sphere : public Shape
{
public:
    NiPoint3 center;
    float radius;
};

class Point : public Shape
{
public:
    NiPoint3 position;
};

template <class ShapeA, class ShapeB>
class CalculateDistanceDispatcher
{
public:
    static float CalculateDistance(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CalculateDistanceDispatcher<ShapeA, ShapeB>::CalculateDistance fill the same table; the pair follows from the entry)
template <>
float CalculateDistanceDispatcher<Sphere, Point>::CalculateDistance(const Shape& shapeA, const Shape& shapeB)
{
    const Sphere& sphere = static_cast<const Sphere&>(shapeA);
    const Point& point = static_cast<const Point&>(shapeB);
    const float offsetX = point.position.x - sphere.center.x;
    const float offsetY = point.position.y - sphere.center.y;
    const float offsetZ = point.position.z - sphere.center.z;
    const float distanceSquared = offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ;
    const float radius = sphere.radius;
    if (distanceSquared <= radius * radius)
        return 0.0f;
    return sqrtf(distanceSquared) - radius;
}

}
}   // namespace f4m_14099dc50

// @f4 0x14099dcd0
namespace f4m_14099dcd0 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float FUN_1408c6df0(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float FUN_14099dcd0(PointShape* other, const void* shape)
{
    float distanceSquared = FUN_1408c6df0(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14099dcd0

// @f4 0x14099dd00
namespace f4m_14099dd00 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float FUN_1408c6f50(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float FUN_14099dd00(PointShape* other, const void* shape)
{
    float distanceSquared = FUN_1408c6f50(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14099dd00

// @f4 0x14099dd30
namespace f4m_14099dd30 {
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

// src: reasoned name (one instance of a shape-test template). The distance from the point to the capsule's surface, or 0 when the point is inside.
float FUN_14099dd30(PointShape* other, CapsuleShape* capsule)
{
    float distanceSquared = FUN_1408c5e00(capsule->segment, other->point);
    float radius = capsule->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_14099dd30

// @f4 0x14099dd70
namespace f4m_14099dd70 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float FUN_1408c6a40(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float FUN_14099dd70(PointShape* other, const void* shape)
{
    float distanceSquared = FUN_1408c6a40(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14099dd70

// @f4 0x14099de50
namespace f4m_14099de50 {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float FUN_1408c6df0(const void* bound, const float* point);

float FUN_14099de50(const SphereBound* sphere, const void* bound)
{
    float distanceSquared = FUN_1408c6df0(bound, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace f4m_14099de50

// @f4 0x14099de90
namespace f4m_14099de90 {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float FUN_1408c6f50(const void* bound, const float* point);

float FUN_14099de90(const SphereBound* sphere, const void* bound)
{
    float distanceSquared = FUN_1408c6f50(bound, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace f4m_14099de90

// @f4 0x14099ded0
namespace f4m_14099ded0 {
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
float FUN_14099ded0(SphereShape* sphere, CapsuleShape* capsule)
{
    float distanceSquared = FUN_1408c5e00(capsule->segment, sphere->center);
    float radius = capsule->radius + sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_14099ded0

// @f4 0x14099df30
namespace f4m_14099df30 {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float FUN_1408c6a40(const void* bound, const float* point);

float FUN_14099df30(const SphereBound* sphere, const void* bound)
{
    float distanceSquared = FUN_1408c6a40(bound, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace f4m_14099df30
