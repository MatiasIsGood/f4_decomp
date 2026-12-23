// src/f4staging/f4blk_140920000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1409291f0
namespace f4m_1409291f0 {
namespace PatchAgainstRoundedPatch {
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
struct Patch {
  SupportPoint normal, origin;
  SupportPoint edges[2];
};
SupportPoint FUN_1409291f0(const Patch &patch, const RoundedPatch &rounded,
                           const SupportPoint &direction) {
  SupportPoint first = patch.origin;
  if (patch.edges[0].dot(direction) > 0.0f)
    first += patch.edges[0];
  if (patch.edges[1].dot(direction) > 0.0f)
    first += patch.edges[1];
  const SupportPoint opposite = -direction;
  SupportPoint second = rounded.origin + opposite.normalized() * rounded.radius;
  if (rounded.edges[0].dot(opposite) > 0.0f)
    second += rounded.edges[0];
  if (rounded.edges[1].dot(opposite) > 0.0f)
    second += rounded.edges[1];
  return first - second;
}
}
}   // namespace f4m_1409291f0
