// src/f4staging/f4blk_140920000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <math.h>

// @f4 0x140928170
namespace f4m_140928170 {
struct _140928170_Vec3 {
    float x, y, z;
};

struct _140928170_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    _140928170_Vec3 v1;
    _140928170_Vec3 v2;
};

extern "C" {
void FUN_1408cbe90(_140928170_Vec3* out, void* obj, const _140928170_Vec3* dir);
void FUN_1408cb980(_140928170_Vec3* out, void* obj, const _140928170_Vec3* dir);
}

static __forceinline _140928170_Vec3 _140928170_SupA(void* inner, const _140928170_Vec3& v1, const _140928170_Vec3& v2, const _140928170_Vec3& dir) {
    _140928170_Vec3 s;
    FUN_1408cbe90(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between two-extent translated shape A and shape B.
// src: reasoned name
_140928170_Vec3* SupportDiff_140928170(_140928170_Vec3* out, _140928170_A* a, void* b, const _140928170_Vec3* dir) {
    _140928170_Vec3 sA = _140928170_SupA(a->inner, a->v1, a->v2, *dir);
    _140928170_Vec3 sB;
    {
        _140928170_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        FUN_1408cb980(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140928170

// @f4 0x1409282f0
namespace f4m_1409282f0 {
struct _1409282f0_Vec3 {
    float x, y, z;
};

struct _1409282f0_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    _1409282f0_Vec3 v1;
    _1409282f0_Vec3 v2;
};

extern "C" {
void FUN_1408cbe90(_1409282f0_Vec3* out, void* obj, const _1409282f0_Vec3* dir);
}

static __forceinline _1409282f0_Vec3 _1409282f0_SupA(void* inner, const _1409282f0_Vec3& v1, const _1409282f0_Vec3& v2, const _1409282f0_Vec3& dir) {
    _1409282f0_Vec3 s;
    FUN_1408cbe90(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between two-extent translated shape A and shape B.
// src: reasoned name
_1409282f0_Vec3* SupportDiff_1409282f0(_1409282f0_Vec3* out, _1409282f0_A* a, void* b, const _1409282f0_Vec3* dir) {
    _1409282f0_Vec3 sA = _1409282f0_SupA(a->inner, a->v1, a->v2, *dir);
    _1409282f0_Vec3 sB;
    {
        _1409282f0_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        FUN_1408cbe90(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_1409282f0

// @f4 0x140928470
namespace f4m_140928470 {
struct Vector3
{
    float x;
    float y;
    float z;

    float Dot(const Vector3& other) const
    {
        return x * other.x + y * other.y + z * other.z;
    }

    void Add(const Vector3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
    }
};

struct BaseShape
{
    float margin;
    Vector3 center;
    Vector3 axis;
    float extent;
};

struct OffsetShape
{
    void* dispatch;
    BaseShape base;
    Vector3 firstOffset;
    Vector3 secondOffset;
};

struct Sphere
{
    float radius;
    Vector3 center;
};

Vector3* FUN_1408cbe90(Vector3* result, const BaseShape* shape, const Vector3& direction);

Vector3* FUN_140928470(Vector3* result, const OffsetShape* shape,
                       const Sphere* other, const Vector3& direction)
{
    Vector3 point;
    FUN_1408cbe90(&point, &shape->base, direction);
    if (shape->firstOffset.Dot(direction) > 0.0f)
        point.Add(shape->firstOffset);
    if (shape->secondOffset.Dot(direction) > 0.0f)
        point.Add(shape->secondOffset);

    point.x -= other->center.x;
    point.y -= other->center.y;
    point.z -= other->center.z;
    result->x = point.x;
    result->y = point.y;
    result->z = point.z;
    return result;
}
}   // namespace f4m_140928470

// @f4 0x140928580
namespace f4m_140928580 {
class NiMatrix3 {
public:
    float entry[3][4];
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }
    NiPoint3 operator+(const NiPoint3& rhs) const {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    NiPoint3& operator+=(const NiPoint3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
    NiPoint3 operator*(float s) const {
        return NiPoint3(x * s, y * s, z * s);
    }
    float Dot(const NiPoint3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
    float Unitize() {
        float len = sqrtf(x * x + y * y + z * z);
        if (len > 1e-6f) {
            float inv = 1.0f / len;
            x *= inv;
            y *= inv;
            z *= inv;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
        return len;
    }
};

namespace CombatMathUtilities {

template <class Derived>
class ShapeT {
public:
    uint32_t typeTag;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    NiPoint3 P1;
    NiPoint3 P2;
    float fRadius;
    NiPoint3 Axis;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
    float fRadius;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
    float fRadius;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;
};

NiPoint3 CalculateSupport(const Box& arBox, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Capsule& arCapsule, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Cone& arCone, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const HalfSpace& arHalfSpace, const NiPoint3& arDirection);

__forceinline NiPoint3 CalculateSupport(const SweptShape<Point>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = arSweptShape.mShape.Position;
    if (arSweptShape.Translation.Dot(arDirection) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

__forceinline NiPoint3 CalculateSupport(const Sphere& arSphere, const NiPoint3& arDirection) {
    NiPoint3 dir = arDirection;
    dir.Unitize();
    return arSphere.Center + dir * arSphere.fRadius;
}

__forceinline NiPoint3 CalculateSupport(const AABB& arAABB, const NiPoint3& arDirection) {
    return NiPoint3(
        (arDirection.x > 0.0f) ? arAABB.Max.x : arAABB.Min.x,
        (arDirection.y > 0.0f) ? arAABB.Max.y : arAABB.Min.y,
        (arDirection.z > 0.0f) ? arAABB.Max.z : arAABB.Min.z);
}

template <class T>
__forceinline NiPoint3 CalculateSupport(const SweptShape<T>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = CalculateSupport(arSweptShape.mShape, arDirection);
    if (arSweptShape.Translation.Dot(arDirection) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class S1, class S2>
NiPoint3 CalculateSupport(const S1& arShape1, const S2& arShape2, const NiPoint3& arDirection);

// src: PC_PDB_2019 0x140928580
template <>
NiPoint3 CalculateSupport<
    SweptShape<SweptShape<Point> >,
    SweptShape<SweptShape<Point> >>(
    const SweptShape<SweptShape<Point> >& arShape1,
    const SweptShape<SweptShape<Point> >& arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1 = CalculateSupport(arShape1, arDirection);
    NiPoint3 support2 = CalculateSupport(arShape2, -arDirection);
    return support1 - support2;
}

}  // namespace CombatMathUtilities
}   // namespace f4m_140928580

// @f4 0x140928750
namespace f4m_140928750 {
struct SupportVector {
    float x, y, z;

    SupportVector(float x, float y, float z) : x(x), y(y), z(z) {}
    float dot(const SupportVector& v) const { return x * v.x + y * v.y + z * v.z; }
    SupportVector operator-() const {
        return SupportVector(-x, -y, -z);
    }
    SupportVector& operator+=(const SupportVector& v) {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }
    SupportVector operator-(const SupportVector& v) const {
        return SupportVector(x - v.x, y - v.y, z - v.z);
    }
};

struct SupportFace {
    SupportVector normal, origin, edge[2];
};

struct SweptBounds {
    SupportVector normal, minimum, maximum, edge[2];
};

SupportVector FUN_140928750(const SupportFace& face, const SweptBounds& bounds, const SupportVector& direction)
{
    SupportVector left = face.origin;
    if (face.edge[0].dot(direction) > 0.0f)
        left += face.edge[0];
    if (face.edge[1].dot(direction) > 0.0f)
        left += face.edge[1];

    const SupportVector opposite = -direction;
    SupportVector right(opposite.x > 0.0f ? bounds.maximum.x : bounds.minimum.x,
                        opposite.y > 0.0f ? bounds.maximum.y : bounds.minimum.y,
                        opposite.z > 0.0f ? bounds.maximum.z : bounds.minimum.z);

    for (unsigned i = 0; i < 2; ++i) {
        const SupportVector& edge = bounds.edge[i];
        const float projectedY = opposite.y * edge.y;
        if (opposite.x * edge.x + projectedY + opposite.z * edge.z > 0.0f)
            right += edge;
    }

    return left - right;
}
}   // namespace f4m_140928750

// @f4 0x140928990
namespace f4m_140928990 {
struct Point {
  float x, y, z;
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point operator-() const {
    Point result(*this);
    result.x = -result.x;
    result.y = -result.y;
    result.z = -result.z;
    return result;
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }

};

struct Patch {
  Point normal, origin;
  Point edges[2];
};

struct BoxAxis {
  float x, y, z;
  float w;
  operator Point() const { return Point(x, y, z); }
};
struct __declspec(align(16)) OrientedBox {
  BoxAxis origin;
  BoxAxis axes[3];
  Point center;
  float extents[3];
};

struct SweptOrientedBox {
  BoxAxis bounds[2];
  OrientedBox box;
  struct __declspec(align(16)) Edge {
    Point value;
  };
  Edge edges[2];
};

extern Point FUN_1408cbc50(const OrientedBox &box, const Point &direction);

Point FUN_140928990(const Patch &patch, const SweptOrientedBox &swept,
                    const Point &direction) {
  Point first = patch.origin;
  if (patch.edges[0].dot(direction) > 0.0f)
    first += patch.edges[0];
  if (patch.edges[1].dot(direction) > 0.0f)
    first += patch.edges[1];
  const Point opposite = -direction;
  Point second = FUN_1408cbc50(swept.box, Point(opposite));
  for (unsigned i = 0; i < 2; ++i) {
    const Point &edge = swept.edges[i].value;
    const float projectedY = opposite.y * edge.y;
    if (opposite.x * edge.x + projectedY + edge.z * opposite.z > 0.0f)
      second += edge;
  }
  return first - second;
}
}   // namespace f4m_140928990

// @f4 0x140928bc0
namespace f4m_140928bc0 {
struct Point {
  float x, y, z;
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point operator-() const {
    Point result(*this);
    result.x = -result.x;
    result.y = -result.y;
    result.z = -result.z;
    return result;
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct Patch {
  Point normal, origin;
  Point edges[2];
};

struct Capsule {
  unsigned type;
  Point origin, axis;
  float axisLengthSquared, radius;
};
struct SweptCapsule {
  unsigned shapeData[2];
  Capsule capsule;
  Point edges[2];
};

extern Point FUN_1408cb860(const Capsule &capsule, const Point &direction);

Point FUN_140928bc0(const Patch &patch, const SweptCapsule &swept,
                    const Point &direction) {
  Point first = patch.origin;
  if (patch.edges[0].dot(direction) > 0.0f)
    first += patch.edges[0];
  if (patch.edges[1].dot(direction) > 0.0f)
    first += patch.edges[1];
  const Point opposite = -direction;
  Point second = FUN_1408cb860(swept.capsule, Point(opposite));
  for (unsigned i = 0; i < 2; ++i) {
    const Point &edge = swept.edges[i];
    const float projectedY = opposite.y * edge.y;
    if (opposite.x * edge.x + projectedY + edge.z * opposite.z > 0.0f)
      second += edge;
  }
  return first - second;
}
}   // namespace f4m_140928bc0

// @f4 0x140928dd0
namespace f4m_140928dd0 {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float xVal, float yVal, float zVal) : x(xVal), y(yVal), z(zVal) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }

    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    NiPoint3& operator+=(const NiPoint3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }

    float Dot(const NiPoint3& rhs) const {
        float result = x * rhs.x + y * rhs.y + z * rhs.z;
        return result;
    }
};

struct ExtrudedPointShape {
    uint32_t headerWords[3];
    NiPoint3 origin;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

struct TaperedCylinderShape {
    uint32_t flags;
    NiPoint3 baseCenter;
    NiPoint3 axis;
    float height;
    float baseRadius;
    float topRadius;
};

struct ExtrudedCylinderShape {
    uint64_t headerWord00;
    TaperedCylinderShape baseShape;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

extern "C" void FUN_1408cb980(
    NiPoint3* outSupport,
    const TaperedCylinderShape* shape,
    NiPoint3 direction);

NiPoint3 FUN_140928dd0(
    const ExtrudedPointShape* shapeA,
    const ExtrudedCylinderShape* shapeB,
    const NiPoint3& direction) {
    NiPoint3 supportA = shapeA->origin;
    if (shapeA->sweepAxis1.Dot(direction) > 0.0f) {
        supportA += shapeA->sweepAxis1;
    }
    if (shapeA->sweepAxis2.Dot(direction) > 0.0f) {
        supportA += shapeA->sweepAxis2;
    }

    NiPoint3 negDir = -direction;
    NiPoint3 supportB;
    FUN_1408cb980(&supportB, &shapeB->baseShape, negDir);
    if (shapeB->sweepAxis1.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis1;
    }
    if (shapeB->sweepAxis2.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis2;
    }

    return supportA - supportB;
}
}   // namespace f4m_140928dd0

// @f4 0x140928fe0
namespace f4m_140928fe0 {
class __declspec(align(16)) NiMatrix3 {
public:
    float entry[3][4];
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }
    NiPoint3 operator+(const NiPoint3& rhs) const {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    NiPoint3& operator+=(const NiPoint3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
    NiPoint3 operator*(float s) const {
        return NiPoint3(x * s, y * s, z * s);
    }
    float Dot(const NiPoint3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
    float Unitize() {
        float len = sqrtf(x * x + y * y + z * z);
        if (len > 1e-6f) {
            float inv = 1.0f / len;
            x *= inv;
            y *= inv;
            z *= inv;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
        return len;
    }
};

namespace CombatMathUtilities {

template <class Derived>
class ShapeT {
public:
    uint32_t typeTag;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    NiPoint3 P1;
    NiPoint3 P2;
    float fRadius;
    float fLength;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;
};

NiPoint3 CalculateSupport(const Box& arBox, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Capsule& arCapsule, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Cone& arCone, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const HalfSpace& arHalfSpace, const NiPoint3& arDirection);

__forceinline NiPoint3 GetPointSupport(const Point& arPoint) {
    return arPoint.Position;
}

__forceinline NiPoint3 CalculateSupport(const Sphere& arSphere, const NiPoint3& arDirection) {
    NiPoint3 dir = arDirection;
    dir.Unitize();
    return arSphere.Center + dir * arSphere.fRadius;
}

__forceinline NiPoint3 CalculateSupport(const AABB& arAABB, const NiPoint3& arDirection) {
    return NiPoint3(
        (arDirection.x > 0.0f) ? arAABB.Max.x : arAABB.Min.x,
        (arDirection.y > 0.0f) ? arAABB.Max.y : arAABB.Min.y,
        (arDirection.z > 0.0f) ? arAABB.Max.z : arAABB.Min.z);
}

__forceinline NiPoint3 CalculateSupport(const SweptShape<Point>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = GetPointSupport(arSweptShape.mShape);
    if (arDirection.Dot(arSweptShape.Translation) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

__forceinline NiPoint3 CalculateSupport(const SweptShape<HalfSpace>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = CalculateSupport(arSweptShape.mShape, NiPoint3(arDirection));
    if (arDirection.Dot(arSweptShape.Translation) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class T>
__forceinline NiPoint3 CalculateSupport(const SweptShape<T>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = CalculateSupport(arSweptShape.mShape, arDirection);
    if (arDirection.Dot(arSweptShape.Translation) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class S1, class S2>
NiPoint3 CalculateSupport(const S1& arShape1, const S2& arShape2, const NiPoint3& arDirection);

// src: PC_PDB_2019 0x140928fe0
template <>
NiPoint3 CalculateSupport<
    SweptShape<SweptShape<Point> >,
    SweptShape<SweptShape<HalfSpace> >>(
    const SweptShape<SweptShape<Point> >& arShape1,
    const SweptShape<SweptShape<HalfSpace> >& arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1 = CalculateSupport(arShape1, arDirection);
    NiPoint3 support2 = CalculateSupport(arShape2, -arDirection);
    return support1 - support2;
}

}  // namespace CombatMathUtilities
}   // namespace f4m_140928fe0
