// src/f4staging/f4blk_140920000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14092a600
namespace f4m_14092a600 {
namespace RoundedPatchPair {

struct SupportPoint {
  float x, y, z;
  SupportPoint(float a, float b, float c) : x(a), y(b), z(c) {}
  SupportPoint(const SupportPoint &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const SupportPoint &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  SupportPoint operator*(float scale) const {
    return SupportPoint(x * scale, y * scale, z * scale);
  }
  SupportPoint operator+(const SupportPoint &rhs) const {
    return SupportPoint(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  SupportPoint operator-(const SupportPoint &rhs) const {
    return SupportPoint(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  SupportPoint operator-() const {
    return SupportPoint(-x, -y, -z);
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
      unit.x = 0.0f;
      unit.y = 0.0f;
      unit.z = 0.0f;
    }
    return unit;
  }
};

SupportPoint operator*(const float &scale, const SupportPoint &point) {
  return SupportPoint(scale * point.x, scale * point.y, scale * point.z);
}

struct RoundedPatch {
  SupportPoint normal, origin;
  float radius;
  SupportPoint edges[2];
};

SupportPoint FUN_14092a600(const RoundedPatch &rounded, const RoundedPatch &other,
                           const SupportPoint &direction) {
  SupportPoint first = rounded.origin + rounded.radius * direction.normalized();
  if (rounded.edges[0].dot(direction) > 0.0f)
    first += rounded.edges[0];
  if (rounded.edges[1].dot(direction) > 0.0f)
    first += rounded.edges[1];
  const SupportPoint opposite = -direction;
  SupportPoint second = other.origin + opposite.normalized() * other.radius;
  if (other.edges[0].dot(opposite) > 0.0f)
    second += other.edges[0];
  if (other.edges[1].dot(opposite) > 0.0f)
    second += other.edges[1];
  return first - second;
}
}
}   // namespace f4m_14092a600

// @f4 0x14092a8e0
namespace f4m_14092a8e0 {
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
  SupportPoint normal;
  SupportPoint minimum, maximum, edges[2];
};

SupportPoint FUN_14092a8e0(const RoundedPatch &rounded, const SweptBox &box,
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
  if (box.edges[0].dot(opposite) > 0.0f)
    second += box.edges[0];
  if (box.edges[1].dot(opposite) > 0.0f)
    second += box.edges[1];
  return first - second;
}
}   // namespace f4m_14092a8e0

// @f4 0x14092ab90
namespace f4m_14092ab90 {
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
  BoxAxis bounds[2];
  OrientedBox box;
  struct __declspec(align(16)) Edge {
    Point value;
  };
  Edge edges[2];
};

extern Point FUN_1408cbc50(const OrientedBox &box, const Point &direction);

Point FUN_14092ab90(const RoundedPatch &rounded, const SweptOrientedBox &swept,
                    const Point &direction) {
  Point first = rounded.origin + direction.normalized() * rounded.radius;
  if (rounded.edges[0].dot(direction) > 0.0f)
    first += rounded.edges[0];
  if (rounded.edges[1].dot(direction) > 0.0f)
    first += rounded.edges[1];
  const Point opposite = -direction;
  Point second = FUN_1408cbc50(swept.box, Point(opposite));
  for (unsigned i = 0; i < 2; ++i) {
    const Point &edge = swept.edges[i].value;
    if (edge.x * opposite.x + edge.y * opposite.y + edge.z * opposite.z > 0.0f)
      second += edge;
  }
  return first - second;
}
}   // namespace f4m_14092ab90

// @f4 0x14092ae30
namespace f4m_14092ae30 {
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
  unsigned shapeData[2];
  Capsule capsule;
  Point edges[2];
};

extern Point FUN_1408cb860(const Capsule &capsule, const Point &direction);

Point FUN_14092ae30(const RoundedPatch &rounded, const SweptCapsule &swept,
                    const Point &direction) {
  Point first = rounded.origin + direction.normalized() * rounded.radius;
  if (rounded.edges[0].dot(direction) > 0.0f)
    first += rounded.edges[0];
  if (rounded.edges[1].dot(direction) > 0.0f)
    first += rounded.edges[1];
  const Point opposite = -direction;
  Point second = FUN_1408cb860(swept.capsule, Point(opposite));
  for (unsigned i = 0; i < 2; ++i) {
    const Point &edge = swept.edges[i];
    if (edge.x * opposite.x + edge.y * opposite.y + edge.z * opposite.z > 0.0f)
      second += edge;
  }
  return first - second;
}
}   // namespace f4m_14092ae30
