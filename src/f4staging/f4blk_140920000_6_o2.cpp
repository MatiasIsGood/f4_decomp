// src/f4staging/f4blk_140920000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140926010
namespace f4m_140926010 {
class NiPoint3 {
public:
  float x, y, z;

  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  float dot(const NiPoint3 &v) const {
    return y * v.y + x * v.x + z * v.z;
  }
  NiPoint3 &operator+=(const NiPoint3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
};


namespace CombatMathUtilities {
template<class Derived>
class ShapeT {
    unsigned shapeType;
};

class Cone : public ShapeT<Cone> {
    NiPoint3 origin, axis;
    float axisLength, baseRadius, topRadius;
};

template<class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T shape;
    NiPoint3 sweep;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 point;
};

template<class A, class B>
NiPoint3 CalculateSupport(const A&, const B&, const NiPoint3&);
}

extern NiPoint3 FUN_1408cb980(const CombatMathUtilities::Cone& arCone, const NiPoint3& arDirection);

namespace CombatMathUtilities {
template<>
// src: PC_PDB_2019 0x140926010
NiPoint3 CalculateSupport(const SweptShape<SweptShape<Cone> >& arShape1, const Point& arShape2, const NiPoint3& arDirection)
{
    NiPoint3 support1 = FUN_1408cb980(arShape1.shape.shape, arDirection);
    if (arShape1.shape.sweep.dot(arDirection) > 0.0f)
        support1 += arShape1.shape.sweep;
    if (arShape1.sweep.dot(arDirection) > 0.0f)
        support1 += arShape1.sweep;
    return support1 - arShape2.point;
}
}
}   // namespace f4m_140926010

// @f4 0x140926120
namespace f4m_140926120 {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct Plane {
  unsigned shapeType;
  Point normal;
  float planeConstant;
  Point origin;
};

struct SweptPlane {
  unsigned shapeData[2];
  Plane plane;
  Point edges[2];
};

extern Point FUN_1408cbe90(const Plane &plane, const Point &direction);

Point FUN_140926120(const SweptPlane &swept, const SweptPlane &other,
                    const Point &direction) {
  Point first;
  {
    Point supportPoint = FUN_1408cbe90(swept.plane, direction);
    if (swept.edges[0].dot(direction) > 0.0f)
      supportPoint += swept.edges[0];
    if (swept.edges[1].dot(direction) > 0.0f)
      supportPoint += swept.edges[1];
    first = supportPoint;
  }
  Point opposite(-direction.x, -direction.y, -direction.z);
  Point second;
  {
    Point supportPoint = FUN_1408cbe90(other.plane, Point(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const Point &edge = other.edges[i];
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace f4m_140926120

// @f4 0x140926360
namespace f4m_140926360 {
struct SupportVector {
  float x, y, z;

  SupportVector(float x, float y, float z) : x(x), y(y), z(z) {}
  float dot(const SupportVector &v) const {
    return x * v.x + y * v.y + z * v.z;
  }
  SupportVector operator-() const { return SupportVector(-x, -y, -z); }
  SupportVector &operator+=(const SupportVector &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  SupportVector operator-(const SupportVector &v) const {
    return SupportVector(x - v.x, y - v.y, z - v.z);
  }
};

struct Plane {
  unsigned type;
  SupportVector normal;
  float planeConstant;
  SupportVector origin;
};
struct SweptPlane {
  unsigned shapeData[2];
  Plane plane;
  SupportVector edges[2];
};

extern SupportVector FUN_1408cbe90(const Plane &plane,
                                   const SupportVector &direction);

struct SweptBounds {
  SupportVector normal, minimum, maximum, edge[2];
};

SupportVector FUN_140926360(const SweptPlane &swept, const SweptBounds &bounds,
                            const SupportVector &direction) {
  SupportVector left = FUN_1408cbe90(swept.plane, direction);
  if (swept.edges[0].dot(direction) > 0.0f)
    left += swept.edges[0];
  if (swept.edges[1].dot(direction) > 0.0f)
    left += swept.edges[1];

  const SupportVector opposite = -direction;
  SupportVector right(opposite.x > 0.0f ? bounds.maximum.x : bounds.minimum.x,
                      opposite.y > 0.0f ? bounds.maximum.y : bounds.minimum.y,
                      opposite.z > 0.0f ? bounds.maximum.z : bounds.minimum.z);

  for (unsigned i = 0; i < 2; ++i) {
    const SupportVector &edge = bounds.edge[i];
    const float projectedY = opposite.y * edge.y;
    if (opposite.x * edge.x + projectedY + opposite.z * edge.z > 0.0f)
      right += edge;
  }

  return left - right;
}
}   // namespace f4m_140926360

// @f4 0x1409265e0
namespace f4m_1409265e0 {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct Plane {
  unsigned shapeType;
  Point normal;
  float planeConstant;
  Point origin;
};

struct SweptPlane {
  unsigned shapeData[2];
  Plane plane;
  Point edges[2];
};

extern Point FUN_1408cbe90(const Plane &plane, const Point &direction);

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

// src: support routines for the two component shapes and their directed edges
Point FUN_1409265e0(const SweptPlane &swept,
                                       const SweptOrientedBox &other,
                                       const Point &direction) {
  Point first;
  {
    Point supportPoint = FUN_1408cbe90(swept.plane, direction);
    if (swept.edges[0].dot(direction) > 0.0f)
      supportPoint += swept.edges[0];
    if (swept.edges[1].dot(direction) > 0.0f)
      supportPoint += swept.edges[1];
    first = supportPoint;
  }
  Point opposite(-direction.x, -direction.y, -direction.z);
  Point second;
  {
    Point supportPoint = FUN_1408cbc50(other.box, Point(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const Point &edge = other.edges[i].value;
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace f4m_1409265e0

// @f4 0x140926830
namespace f4m_140926830 {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct Plane {
  unsigned shapeType;
  Point normal;
  float planeConstant;
  Point origin;
};

struct SweptPlane {
  unsigned shapeData[2];
  Plane plane;
  Point edges[2];
};

extern Point FUN_1408cbe90(const Plane &plane, const Point &direction);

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
// src: support calls for both shapes and projections onto the sweep edges
Point SweptPlaneCapsuleSupportDifference(const SweptPlane &swept, const SweptCapsule &other,
         const Point &direction) {
  Point first;
  {
    Point supportPoint = FUN_1408cbe90(swept.plane, direction);
    if (swept.edges[0].dot(direction) > 0.0f)
      supportPoint += swept.edges[0];
    if (swept.edges[1].dot(direction) > 0.0f)
      supportPoint += swept.edges[1];
    first = supportPoint;
  }
  Point opposite(-direction.x, -direction.y, -direction.z);
  Point second;
  {
    Point supportPoint = FUN_1408cb860(other.capsule, Point(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const Point &edge = other.edges[i];
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace f4m_140926830

// @f4 0x140926a70
namespace f4m_140926a70 {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct Plane {
  unsigned shapeType;
  Point normal;
  float planeConstant;
  Point origin;
};

struct SweptPlane {
  unsigned shapeData[2];
  Plane plane;
  Point edges[2];
};

extern Point FUN_1408cbe90(const Plane &plane, const Point &direction);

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
  unsigned shapeData[2];
  TruncatedCone cone;
  Point edges[2];
};

extern Point FUN_1408cb980(const TruncatedCone &cone, const Point &direction);
// src: support calls for both shapes and projections onto the sweep edges
Point SweptPlaneConeSupportDifference(const SweptPlane &swept, const SweptCone &other,
         const Point &direction) {
  Point first;
  {
    Point supportPoint = FUN_1408cbe90(swept.plane, direction);
    if (swept.edges[0].dot(direction) > 0.0f)
      supportPoint += swept.edges[0];
    if (swept.edges[1].dot(direction) > 0.0f)
      supportPoint += swept.edges[1];
    first = supportPoint;
  }
  Point opposite(-direction.x, -direction.y, -direction.z);
  Point second;
  {
    Point supportPoint = FUN_1408cb980(other.cone, Point(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const Point &edge = other.edges[i];
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace f4m_140926a70

// @f4 0x140926cb0
namespace f4m_140926cb0 {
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

struct Plane {
  unsigned type;
  Point normal;
  float planeConstant;
  Point origin;
};
struct SweptPlane {
  unsigned shapeData[2];
  Plane plane;
  Point edges[2];
};

extern Point FUN_1408cbe90(const Plane &plane, const Point &direction);

Point FUN_140926cb0(const SweptPlane &swept, const Patch &patch,
                    const Point &direction) {
  Point first = FUN_1408cbe90(swept.plane, direction);
  if (swept.edges[0].dot(direction) > 0.0f)
    first += swept.edges[0];
  if (swept.edges[1].dot(direction) > 0.0f)
    first += swept.edges[1];
  Point opposite(-direction.x, -direction.y, -direction.z);
  Point second = patch.origin;
  for (unsigned i = 0; i < 2; ++i) {
    const Point &edge = patch.edges[i];
    const float projectedY = opposite.y * edge.y;
    if (opposite.x * edge.x + projectedY + edge.z * opposite.z > 0.0f)
      second += edge;
  }
  return first - second;
}
}   // namespace f4m_140926cb0
