// src/f4staging/f4blk_140920000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14092b0b0
namespace f4m_14092b0b0 {
struct Point {
  float x, y, z;
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator*(const float &scale) const {
    return Point(x * scale, y * scale, z * scale);
  }
  Point operator+(const Point &rhs) const {
    return Point(x + rhs.x, y + rhs.y, z + rhs.z);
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
  Point normalized() const {
    Point unit(*this);
    float length = sqrtf(unit.dot(unit));
    if (length > 0.000001f) {
      float inverse = 1.0f / length;
      unit.x *= inverse;
      unit.y *= inverse;
      unit.z *= inverse;
    } else {
      unit = Point(0, 0, 0);
    }
    return unit;
  }
};

struct RoundedPatch {
  Point normal, origin;
  float radius;
  Point edges[2];
};

struct ConeAxisSegment {
  Point origin;
  Point axis;
  Point end() const { return origin + axis; }
};

struct TruncatedCone {
  unsigned shapeType;
  ConeAxisSegment segment;
  float axisLength;
  float baseRadius, topRadius;
};

struct SweptCone {
  unsigned shapeData[2];
  TruncatedCone cone;
  Point edges[2];
};

extern Point FUN_1408cb980(const TruncatedCone &cone, const Point &direction);

Point FUN_14092b0b0(const RoundedPatch &rounded, const SweptCone &swept,
                    const Point &direction) {
  Point first = rounded.origin + direction.normalized() * rounded.radius;
  if (rounded.edges[0].dot(direction) > 0.0f)
    first += rounded.edges[0];
  if (rounded.edges[1].dot(direction) > 0.0f)
    first += rounded.edges[1];
  const Point opposite = -direction;
  Point second = FUN_1408cb980(swept.cone, Point(opposite));
  for (unsigned i = 0; i < 2; ++i) {
    const Point &edge = swept.edges[i];
    if (edge.x * opposite.x + edge.y * opposite.y + edge.z * opposite.z > 0.0f)
      second += edge;
  }
  return first - second;
}
}   // namespace f4m_14092b0b0

// @f4 0x14092b330
namespace f4m_14092b330 {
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

// src: PC_PDB_2019 0x14092b330
template <>
NiPoint3 CalculateSupport<
    SweptShape<SweptShape<Sphere> >,
    SweptShape<SweptShape<HalfSpace> >>(
    const SweptShape<SweptShape<Sphere> >& arShape1,
    const SweptShape<SweptShape<HalfSpace> >& arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1 = CalculateSupport(arShape1, arDirection);
    NiPoint3 support2 = CalculateSupport(arShape2, -arDirection);
    return support1 - support2;
}

}  // namespace CombatMathUtilities
}   // namespace f4m_14092b330

// @f4 0x14092b5b0
namespace f4m_14092b5b0 {
struct SupportPoint {
  float x, y, z;
  SupportPoint(float a, float b, float c) : x(a), y(b), z(c) {}
  SupportPoint(const SupportPoint &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const SupportPoint &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  SupportPoint operator*(const float &scale) const {
    return SupportPoint(x * scale, y * scale, z * scale);
  }
  SupportPoint operator+(const SupportPoint &rhs) const {
    return SupportPoint(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  SupportPoint operator-(const SupportPoint &rhs) const {
    return SupportPoint(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  SupportPoint operator-() const { return SupportPoint(-x, -y, -z); }
  SupportPoint &operator+=(const SupportPoint &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
  SupportPoint normalized() const {
    SupportPoint unit(*this);
    float length = sqrtf(unit.dot(unit));
    if (length > 0.000001f) {
      float inverse = 1.0f / length;
      unit.x *= inverse;
      unit.y *= inverse;
      unit.z *= inverse;
    } else {
      unit = SupportPoint(0, 0, 0);
    }
    return unit;
  }
};
struct RoundedPatch {
  SupportPoint normal, origin;
  float radius;
  SupportPoint edges[2];
};
struct Patch {
  SupportPoint normal, origin;
  SupportPoint edges[2];
};
SupportPoint FUN_14092b5b0(const RoundedPatch &rounded, const Patch &patch,
                           const SupportPoint &direction) {
  SupportPoint first = rounded.origin + direction.normalized() * rounded.radius;
  if (rounded.edges[0].dot(direction) > 0.0f)
    first += rounded.edges[0];
  if (rounded.edges[1].dot(direction) > 0.0f)
    first += rounded.edges[1];
  const SupportPoint opposite = -direction;
  SupportPoint second = patch.origin;
  if (patch.edges[0].dot(opposite) > 0.0f)
    second += patch.edges[0];
  if (patch.edges[1].dot(opposite) > 0.0f)
    second += patch.edges[1];
  return first - second;
}
}   // namespace f4m_14092b5b0

// @f4 0x14092b7f0
namespace f4m_14092b7f0 {
struct SupportPoint {
  float x, y, z;
  SupportPoint(float a, float b, float c) : x(a), y(b), z(c) {}
  SupportPoint(const SupportPoint &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const SupportPoint &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  SupportPoint operator*(const float &scale) const {
    return SupportPoint(x * scale, y * scale, z * scale);
  }
  SupportPoint operator+(const SupportPoint &rhs) const {
    return SupportPoint(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  SupportPoint operator-(const SupportPoint &rhs) const {
    return SupportPoint(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  SupportPoint operator-() const {
    SupportPoint result(*this);
    result.x = -result.x;
    result.y = -result.y;
    result.z = -result.z;
    return result;
  }
  SupportPoint &operator+=(const SupportPoint &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
  SupportPoint normalized() const {
    SupportPoint unit(*this);
    float length = sqrtf(unit.dot(unit));
    if (length > 0.000001f) {
      float inverse = 1.0f / length;
      unit.x *= inverse;
      unit.y *= inverse;
      unit.z *= inverse;
    } else {
      unit = SupportPoint(0, 0, 0);
    }
    return unit;
  }
};

struct RoundedPatch {
  SupportPoint normal, origin;
  float radius;
  SupportPoint edges[2];
};

struct SweptBox {
  unsigned shapeData[2];
  SupportPoint minimum, maximum, sweep;
};

SupportPoint FUN_14092b7f0(const RoundedPatch &rounded, const SweptBox &box,
                           const SupportPoint &direction) {
  SupportPoint first = rounded.origin + direction.normalized() * rounded.radius;
  if (rounded.edges[0].dot(direction) > 0.0f)
    first += rounded.edges[0];
  if (rounded.edges[1].dot(direction) > 0.0f)
    first += rounded.edges[1];
  const SupportPoint opposite = -direction;
  SupportPoint second(opposite.x > 0.0f ? box.maximum.x : box.minimum.x,
                      opposite.y > 0.0f ? box.maximum.y : box.minimum.y,
                      opposite.z > 0.0f ? box.maximum.z : box.minimum.z);
  if (box.sweep.dot(opposite) > 0.0f)
    second += box.sweep;
  first = first - second;
  return SupportPoint(first);
}
}   // namespace f4m_14092b7f0

// @f4 0x14092ba60
namespace f4m_14092ba60 {
struct Point {
  float x, y, z;
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator*(const float &scale) const {
    return Point(x * scale, y * scale, z * scale);
  }
  Point operator+(const Point &rhs) const {
    return Point(x + rhs.x, y + rhs.y, z + rhs.z);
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
  Point normalized() const {
    Point unit(*this);
    float length = sqrtf(unit.dot(unit));
    if (length > 0.000001f) {
      float inverse = 1.0f / length;
      unit.x *= inverse;
      unit.y *= inverse;
      unit.z *= inverse;
    } else {
      unit = Point(0, 0, 0);
    }
    return unit;
  }
};

struct RoundedPatch {
  Point normal, origin;
  float radius;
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
  BoxAxis bounds;
  OrientedBox box;
  Point sweep;
};

extern Point FUN_1408cbc50(const OrientedBox &box, const Point &direction);

Point FUN_14092ba60(const RoundedPatch &rounded, const SweptOrientedBox &swept,
                    const Point &direction) {
  Point first = rounded.origin + direction.normalized() * rounded.radius;
  if (rounded.edges[0].dot(direction) > 0.0f)
    first += rounded.edges[0];
  if (rounded.edges[1].dot(direction) > 0.0f)
    first += rounded.edges[1];
  const Point opposite = -direction;
  Point second = FUN_1408cbc50(swept.box, Point(opposite));
  const Point &edge = swept.sweep;
  if (edge.x * opposite.x + edge.y * opposite.y + edge.z * opposite.z > 0.0f)
    second += edge;
  return first - second;
}
}   // namespace f4m_14092ba60

// @f4 0x14092bca0
namespace f4m_14092bca0 {
struct Point {
  float x, y, z;
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator*(const float &scale) const {
    return Point(x * scale, y * scale, z * scale);
  }
  Point operator+(const Point &rhs) const {
    return Point(x + rhs.x, y + rhs.y, z + rhs.z);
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
  Point normalized() const {
    Point unit(*this);
    float length = sqrtf(unit.dot(unit));
    if (length > 0.000001f) {
      float inverse = 1.0f / length;
      unit.x *= inverse;
      unit.y *= inverse;
      unit.z *= inverse;
    } else {
      unit = Point(0, 0, 0);
    }
    return unit;
  }
};

struct RoundedPatch {
  Point normal, origin;
  float radius;
  Point edges[2];
};

struct Capsule {
  unsigned type;
  Point origin, axis;
  float axisLengthSquared, radius;
};
struct SweptCapsule {
  unsigned shapeType;
  Capsule capsule;
  Point sweep;
};

extern Point FUN_1408cb860(const Capsule &capsule, const Point &direction);

Point FUN_14092bca0(const RoundedPatch &rounded, const SweptCapsule &swept,
                    const Point &direction) {
  Point first = rounded.origin + direction.normalized() * rounded.radius;
  if (rounded.edges[0].dot(direction) > 0.0f)
    first += rounded.edges[0];
  if (rounded.edges[1].dot(direction) > 0.0f)
    first += rounded.edges[1];
  const Point opposite = -direction;
  Point second = FUN_1408cb860(swept.capsule, Point(opposite));
  const Point &edge = swept.sweep;
  if (edge.x * opposite.x + edge.y * opposite.y + edge.z * opposite.z > 0.0f)
    second += edge;
  return first - second;
}
}   // namespace f4m_14092bca0

// @f4 0x14092bee0
namespace f4m_14092bee0 {
struct Point {
  float x, y, z;
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator*(const float &scale) const {
    return Point(x * scale, y * scale, z * scale);
  }
  Point operator+(const Point &rhs) const {
    return Point(x + rhs.x, y + rhs.y, z + rhs.z);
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
  Point normalized() const {
    Point unit(*this);
    float length = sqrtf(unit.dot(unit));
    if (length > 0.000001f) {
      float inverse = 1.0f / length;
      unit.x *= inverse;
      unit.y *= inverse;
      unit.z *= inverse;
    } else {
      unit = Point(0, 0, 0);
    }
    return unit;
  }
};

struct RoundedPatch {
  Point normal, origin;
  float radius;
  Point edges[2];
};

struct ConeAxisSegment {
  Point origin;
  Point axis;
};

struct TruncatedCone {
  unsigned shapeType;
  ConeAxisSegment segment;
  float axisLength;
  float baseRadius, topRadius;
};

struct SweptCone {
  unsigned shapeType;
  TruncatedCone cone;
  Point sweep;
};

extern Point FUN_1408cb980(const TruncatedCone &cone, const Point &direction);

Point FUN_14092bee0(const RoundedPatch &rounded, const SweptCone &swept,
                    const Point &direction) {
  Point first = rounded.origin + direction.normalized() * rounded.radius;
  if (rounded.edges[0].dot(direction) > 0.0f)
    first += rounded.edges[0];
  if (rounded.edges[1].dot(direction) > 0.0f)
    first += rounded.edges[1];
  const Point opposite = -direction;
  Point second = FUN_1408cb980(swept.cone, Point(opposite));
  const Point &edge = swept.sweep;
  if (edge.x * opposite.x + edge.y * opposite.y + edge.z * opposite.z > 0.0f)
    second += edge;
  return first - second;
}
}   // namespace f4m_14092bee0
