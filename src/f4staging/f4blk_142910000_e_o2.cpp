// src/f4staging/f4blk_142910000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14291e200
namespace f4m_14291e200 {
struct Point3 {
    float x, y, z;
    Point3(float xx, float yy, float zz) : x(xx), y(yy), z(zz) {}
    Point3(const Point3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

    Point3 operator-(const Point3& rhs) const {
        return Point3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    Point3 operator*(float scale) const {
        Point3 result = *this;
        result.x *= scale;
        result.y *= scale;
        result.z *= scale;
        return result;
    }


    Point3 cross(const Point3& rhs) const {
        return Point3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z, x * rhs.y - y * rhs.x);
    }
};

static inline float dot(const Point3& lhs, const Point3& rhs) {
        return lhs.x * rhs.x + lhs.y * rhs.y + lhs.z * rhs.z;
}

struct Sphere3 {
    Point3 center;
    float radius;
};

struct Triangle3 {
    Point3 vertices[3];
};

bool FUN_14291e200(const Sphere3& sphere, const Triangle3& triangle) {
    const Point3 a = triangle.vertices[0] - sphere.center;
    const Point3 b = triangle.vertices[1] - sphere.center;
    const Point3 c = triangle.vertices[2] - sphere.center;
    const float radiusSquared = sphere.radius * sphere.radius;
    const Point3 normal = (b - a).cross(c - a);
    const float distance = dot(a, normal);
    if (distance * distance > radiusSquared * dot(normal, normal))
        return false;

    // Reject a separating plane through a vertex.
    const float aa = dot(a, a);
    const float ab = dot(a, b);
    const float ac = dot(a, c);
    const float bb = dot(b, b);
    const float bc = dot(b, c);
    const float cc = dot(c, c);
    if (aa > radiusSquared && ab > aa && ac > aa)
        return false;
    if (bb > radiusSquared && ab > bb && bc > bb)
        return false;
    if (cc > radiusSquared && ac > cc && bc > cc)
        return false;

    // Scaled projections avoid division by the squared edge lengths.
    const Point3 edgeAB = b - a;
    const Point3 edgeBC = c - b;
    const Point3 edgeCA = a - c;
    const float d1 = ab - aa;
    const float d2 = bc - bb;
    const float d3 = ac - cc;
    const float e1 = dot(edgeAB, edgeAB);
    const float e2 = dot(edgeBC, edgeBC);
    const float e3 = dot(edgeCA, edgeCA);
    const Point3 q1 = a * e1 - edgeAB * d1;
    const Point3 q2 = b * e2 - edgeBC * d2;
    const Point3 q3 = c * e3 - edgeCA * d3;
    const Point3 qc = c * e1 - q1;
    const Point3 qa = a * e2 - q2;
    const Point3 qb = b * e3 - q3;

    if (dot(q1, q1) > radiusSquared * e1 * e1 && dot(q1, qc) > 0)
        return false;
    if (dot(q2, q2) > radiusSquared * e2 * e2 && dot(q2, qa) > 0)
        return false;
    if (dot(q3, q3) > radiusSquared * e3 * e3 && dot(q3, qb) > 0)
        return false;
    return true;
}
}   // namespace f4m_14291e200

// @f4 0x14291e940
namespace f4m_14291e940 {
// src: reasoned name (Umbra visibility library): true when two axis-aligned boxes,
// each stored as {min.x, min.y, min.z, max.x, max.y, max.z}, overlap or touch.
bool UmbraAABBOverlaps(const float* boxA, const float* boxB)
{
    if (boxA[0] <= boxB[3] && boxA[1] <= boxB[4] && boxA[2] <= boxB[5] &&
        boxB[0] <= boxA[3] && boxB[1] <= boxA[4] && boxB[2] <= boxA[5]) {
        return true;
    }
    return false;
}
}   // namespace f4m_14291e940

// @f4 0x14291e990
namespace f4m_14291e990 {
struct Point3 {
    float x, y, z;
    Point3() {}
    Point3(const Point3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    Point3 operator+(const Point3& rhs) const {
        Point3 result = *this;
        result.x += rhs.x;
        result.y += rhs.y;
        result.z += rhs.z;
        return result;
    }
    Point3 operator-(const Point3& rhs) const {
        Point3 result = *this;
        result.z -= rhs.z;
        result.y -= rhs.y;
        result.x -= rhs.x;
        return result;
    }
    Point3 operator*(float scale) const {
        Point3 result = *this;
        result.z *= scale;
        result.y *= scale;
        result.x *= scale;
        return result;
    }
};

struct Bounds3 {
    Point3 minimum, maximum;
};
struct Segment3 {
    Point3 start, end;
};

bool FUN_14291e990(const Bounds3& bounds, const Segment3& segment) {
    Point3 extent;
    extent.x = (bounds.maximum.x - bounds.minimum.x) * 0.5f;
    extent.y = (bounds.maximum.y - bounds.minimum.y) * 0.5f;
    extent.z = (bounds.maximum.z - bounds.minimum.z) * 0.5f;
    Point3 center = (bounds.minimum + bounds.maximum) * 0.5f;
    Point3 half = (segment.end - segment.start) * 0.5f;
    Point3 offset = (segment.start + half) - center;
    Point3 magnitude;
    magnitude.x = fabsf(half.x);
    magnitude.y = fabsf(half.y);
    magnitude.z = fabsf(half.z);
    if (fabsf(offset.x) > extent.x + magnitude.x)
        return false;
    if (fabsf(offset.y) > extent.y + magnitude.y)
        return false;
    if (fabsf(offset.z) > extent.z + magnitude.z)
        return false;
    if (fabsf(half.y * offset.z - half.z * offset.y) > extent.z * magnitude.y + extent.y * magnitude.z)
        return false;
    if (fabsf(half.z * offset.x - half.x * offset.z) > extent.z * magnitude.x + extent.x * magnitude.z)
        return false;
    if (fabsf(half.x * offset.y - half.y * offset.x) > extent.y * magnitude.x + extent.x * magnitude.y)
        return false;
    return true;
}
}   // namespace f4m_14291e990

// @f4 0x14291ebf0
namespace f4m_14291ebf0 {
namespace Umbra {

class Vector3 {
public:
  float v[3];
  Vector3() {}
  Vector3(float x, float y, float z) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
  }
  Vector3(const Vector3 &rhs) {
    v[0] = rhs.v[0];
    v[1] = rhs.v[1];
    v[2] = rhs.v[2];
  }
  Vector3 operator+(const Vector3 &rhs) const {
    Vector3 result = *this;
    result.v[0] += rhs.v[0];
    result.v[1] += rhs.v[1];
    result.v[2] += rhs.v[2];
    return result;
  }
  Vector3 operator-(const Vector3 &rhs) const {
    Vector3 result = *this;
    result.v[2] -= rhs.v[2];
    result.v[1] -= rhs.v[1];
    result.v[0] -= rhs.v[0];
    return result;
  }
  Vector3 cross(const Vector3 &b) const {
    return Vector3(v[1] * b.v[2] - v[2] * b.v[1], v[2] * b.v[0] - v[0] * b.v[2],
                   v[0] * b.v[1] - v[1] * b.v[0]);
  }
  Vector3 operator*(float scale) const {
    Vector3 result = *this;
    result.v[2] *= scale;
    result.v[1] *= scale;
    result.v[0] *= scale;
    return result;
  }
};

class AABB {
public:
  Vector3 minimum, maximum;
};
struct LineSegment {
  Vector3 start, end;
  LineSegment(const Vector3 &a, const Vector3 &b) : start(a), end(b) {}
};

// @f4-second-body 0x14291e990
bool FUN_14291e990(const AABB &bounds, const LineSegment &segment) {
  Vector3 extent;
  extent.v[0] = (bounds.maximum.v[0] - bounds.minimum.v[0]) * 0.5f;
  extent.v[1] = (bounds.maximum.v[1] - bounds.minimum.v[1]) * 0.5f;
  extent.v[2] = (bounds.maximum.v[2] - bounds.minimum.v[2]) * 0.5f;
  Vector3 center = (bounds.minimum + bounds.maximum) * 0.5f;
  Vector3 half = (segment.end - segment.start) * 0.5f;
  Vector3 offset = (segment.start + half) - center;
  Vector3 magnitude;
  magnitude.v[0] = fabsf(half.v[0]);
  magnitude.v[1] = fabsf(half.v[1]);
  magnitude.v[2] = fabsf(half.v[2]);
  if (fabsf(offset.v[0]) > extent.v[0] + magnitude.v[0])
    return false;
  if (fabsf(offset.v[1]) > extent.v[1] + magnitude.v[1])
    return false;
  if (fabsf(offset.v[2]) > extent.v[2] + magnitude.v[2])
    return false;
  if (fabsf(half.v[1] * offset.v[2] - half.v[2] * offset.v[1]) >
      extent.v[2] * magnitude.v[1] + extent.v[1] * magnitude.v[2])
    return false;
  if (fabsf(half.v[2] * offset.v[0] - half.v[0] * offset.v[2]) >
      extent.v[2] * magnitude.v[0] + extent.v[0] * magnitude.v[2])
    return false;
  if (fabsf(half.v[0] * offset.v[1] - half.v[1] * offset.v[0]) >
      extent.v[1] * magnitude.v[0] + extent.v[0] * magnitude.v[1])
    return false;
  return true;
}
struct Quad {
  Vector3 vertices[4];
};

extern bool FUN_14291dc40(const LineSegment &, const Quad &);

static inline int floatBits(float value) {
  union {
    float value;
    int bits;
  } number;
  number.value = value;
  return number.bits;
}
static __forceinline unsigned getClipMask(const AABB &box,
                                          const Vector3 &point) {

  return ((floatBits(box.maximum.v[0] - point.v[0]) >> 31) & 1) |
         ((floatBits(box.maximum.v[1] - point.v[1]) >> 31) & 2) |
         ((floatBits(box.maximum.v[2] - point.v[2]) >> 31) & 4) |
         ((floatBits(point.v[0] - box.minimum.v[0]) >> 31) & 8) |
         ((floatBits(point.v[1] - box.minimum.v[1]) >> 31) & 16) |
         ((floatBits(point.v[2] - box.minimum.v[2]) >> 31) & 32);
}
// src: PC_PDB_2019 0x14291ebf0
bool intersect(const AABB &box, const Quad &quad) {
  const Vector3 *p = quad.vertices;
  const Vector3 &corner0 = p[0];
  unsigned a = getClipMask(box, corner0);
  if (!a)
    return true;
  const Vector3 &corner1 = p[1];
  unsigned b = getClipMask(box, corner1);
  if (!b)
    return true;
  const Vector3 &corner2 = p[2];
  unsigned c = getClipMask(box, corner2);
  if (!c)
    return true;
  const Vector3 &corner3 = p[3];
  unsigned d = getClipMask(box, corner3);
  if (!d)
    return true;
  if (a & b & c & d)
    return false;
  if (FUN_14291e990(box, LineSegment(corner0, corner1)) ||
      FUN_14291e990(box, LineSegment(corner1, corner2)) ||
      FUN_14291e990(box, LineSegment(corner2, corner3)) ||
      FUN_14291e990(box, LineSegment(corner3, corner0)))
    return true;
  Vector3 ac;
  ac.v[0] = corner2.v[0] - corner0.v[0];
  ac.v[1] = corner2.v[1] - corner0.v[1];
  ac.v[2] = corner2.v[2] - corner0.v[2];
  Vector3 ab = corner1 - corner0;
  Vector3 normal = ab.cross(ac);
  Vector3 nearCorner(0, 0, 0), farCorner(0, 0, 0);
  for (int axis = 0; axis < 3; ++axis) {
    if (!(unsigned(floatBits(normal.v[axis])) & 0x80000000u)) {
      nearCorner.v[axis] = box.minimum.v[axis];
      farCorner.v[axis] = box.maximum.v[axis];
    } else {
      farCorner.v[axis] = box.minimum.v[axis];
      nearCorner.v[axis] = box.maximum.v[axis];
    }
  }
  return FUN_14291dc40(LineSegment(nearCorner, farCorner), quad);
}
} // namespace Umbra
}   // namespace f4m_14291ebf0
