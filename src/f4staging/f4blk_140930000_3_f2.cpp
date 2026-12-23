// src/f4staging/f4blk_140930000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1409333a0
namespace f4m_1409333a0 {
struct Point {
  float x, y, z;
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
  }
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator*(float scale) const {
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

Point FUN_1409333a0(const SweptCone &swept, const RoundedPatch &rounded,
                    const Point &direction) {
  Point first = FUN_1408cb980(swept.cone, direction);
  if (swept.sweep.dot(direction) > 0.0f)
    first += swept.sweep;
  Point opposite(direction);
  opposite = -opposite;
  Point second = rounded.origin + opposite.normalized() * rounded.radius;
  for (unsigned i = 0; i < 2; ++i) {
    const Point &edge = rounded.edges[i];
    if (edge.dot(opposite) > 0.0f)
      second += edge;
  }
  return first - second;
}
}   // namespace f4m_1409333a0
