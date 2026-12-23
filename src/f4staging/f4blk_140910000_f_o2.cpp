// src/f4staging/f4blk_140910000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x14091f070
namespace f4m_14091f070 {
struct _14091f070_Vec3 {
    float x, y, z;
};

struct _14091f070_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x2c];
    _14091f070_Vec3 ext;
};

extern "C" {
void FUN_1409382c0(_14091f070_Vec3* out, void* obj, const _14091f070_Vec3* dir);
void FUN_1408cbe90(_14091f070_Vec3* out, void* obj, const _14091f070_Vec3* dir);
}

static inline _14091f070_Vec3 _14091f070_SupA(void* inner, const _14091f070_Vec3& v, const _14091f070_Vec3& dir) {
    _14091f070_Vec3 s;
    FUN_1409382c0(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
_14091f070_Vec3* FUN_14091f070(_14091f070_Vec3* out, _14091f070_A* a, void* b, const _14091f070_Vec3* dir) {
    _14091f070_Vec3 sA = _14091f070_SupA(a->inner, a->ext, *dir);
    _14091f070_Vec3 sB;
    {
        _14091f070_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        FUN_1408cbe90(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_14091f070

// @f4 0x14091f1a0
namespace f4m_14091f1a0 {
struct Point3
{
    float x;
    float y;
    float z;
};

struct SupportBox
{
    float margin;
    float scale;
    Point3 minimum;
    Point3 maximum;
    Point3 offset;
};

struct SweptSupportShape
{
    uint32_t type;
    SupportBox box;
    Point3 sweep;
};

struct SupportOrigin
{
    uint32_t type;
    Point3 origin;
};

void FUN_1409382c0(Point3* support, const SupportBox& box, const Point3& direction);

Point3 FUN_14091f1a0(const SweptSupportShape& shape, const SupportOrigin& frame, const Point3& direction)
{
    Point3 support;
    FUN_1409382c0(&support, shape.box, direction);
    const float sweepY = shape.sweep.y;
    const float sweepX = shape.sweep.x;
    const float sweepZ = shape.sweep.z;
    const float projection = sweepY * direction.y + sweepX * direction.x + sweepZ * direction.z;
    if (projection > 0.0f)
    {
        support.x += sweepX;
        support.y += sweepY;
        support.z += sweepZ;
    }

    Point3 relative = {
        support.x - frame.origin.x,
        support.y - frame.origin.y,
        support.z - frame.origin.z
    };
    return relative;
}
}   // namespace f4m_14091f1a0

// @f4 0x14091f260
namespace f4m_14091f260 {
struct _14091f260_Vec3 {
    float x, y, z;
};

struct _14091f260_A {
    uint8_t pad00[0x20];
    uint8_t inner[0x60];
    _14091f260_Vec3 v1;
    uint8_t pad_va[0x4];
    _14091f260_Vec3 v2;
};

struct _14091f260_B {
    uint8_t pad00[0x20];
    uint8_t inner[0x60];
    _14091f260_Vec3 v1;
    uint8_t pad_vb[0x4];
    _14091f260_Vec3 v2;
};

extern "C" {
void FUN_1408cbc50(_14091f260_Vec3* out, void* obj, const _14091f260_Vec3* dir);
}

static __forceinline _14091f260_Vec3 _14091f260_SupA(void* inner, const _14091f260_Vec3& v1, const _14091f260_Vec3& v2, const _14091f260_Vec3& dir) {
    _14091f260_Vec3 s;
    FUN_1408cbc50(&s, inner, &dir);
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

static __forceinline _14091f260_Vec3 _14091f260_SupB(void* inner, const _14091f260_Vec3& v1, const _14091f260_Vec3& v2, float dx, float dy, float dz) {
    _14091f260_Vec3 d = { dx, dy, dz };
    _14091f260_Vec3 s;
    FUN_1408cbc50(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_14091f260_Vec3* GetNestedSupportDiff_14091f260(_14091f260_Vec3* out, _14091f260_A* a, _14091f260_B* b, const _14091f260_Vec3* dir) {
    _14091f260_Vec3 sA = _14091f260_SupA(a->inner, a->v1, a->v2, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _14091f260_Vec3 sB = _14091f260_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_14091f260

// @f4 0x14091f4d0
namespace f4m_14091f4d0 {
struct Point {
  float x, y, z;
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &rhs) {
    z = rhs.z;
    y = rhs.y;
    x = rhs.x;
  }
  float dot(Point rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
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

struct BoxAxis {
  float x, y, z, w;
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

struct SweptBox {
  Point center, minimum, maximum, edges[2];
};
Point FUN_14091f4d0(const SweptOrientedBox &oriented, const SweptBox &box,
                    const Point &direction) {
  Point first = FUN_1408cbc50(oriented.box, direction);
  for (unsigned i = 0; i < 2; ++i) {
    const Point &edge = oriented.edges[i].value;
    if (edge.dot(direction) > 0.0f)
      first += edge;
  }
  Point opposite(direction);
  opposite = -opposite;
  Point second(opposite.x > 0.0f ? box.maximum.x : box.minimum.x,
               opposite.y > 0.0f ? box.maximum.y : box.minimum.y,
               opposite.z > 0.0f ? box.maximum.z : box.minimum.z);
  for (unsigned i = 0; i < 2; ++i) {
    const Point &edge = box.edges[i];
    if (edge.dot(opposite) > 0.0f)
      second += edge;
  }
  return first - second;
}
}   // namespace f4m_14091f4d0

// @f4 0x14091f760
namespace f4m_14091f760 {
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

struct BoxAxis {
  float x, y, z;
  float w;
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

Point FUN_14091f760(const SweptOrientedBox &swept, const SweptCapsule &other,
                    const Point &direction) {
  Point first;
  {
    Point supportPoint = FUN_1408cbc50(swept.box, direction);
    if (swept.edges[0].value.dot(direction) > 0.0f)
      supportPoint += swept.edges[0].value;
    if (swept.edges[1].value.dot(direction) > 0.0f)
      supportPoint += swept.edges[1].value;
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
}   // namespace f4m_14091f760

// @f4 0x14091f9b0
namespace f4m_14091f9b0 {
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

struct BoxAxis {
  float x, y, z;
  float w;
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

Point FUN_14091f9b0(const SweptOrientedBox &swept, const SweptCone &other,
                    const Point &direction) {
  Point first;
  {
    Point supportPoint = FUN_1408cbc50(swept.box, direction);
    if (swept.edges[0].value.dot(direction) > 0.0f)
      supportPoint += swept.edges[0].value;
    if (swept.edges[1].value.dot(direction) > 0.0f)
      supportPoint += swept.edges[1].value;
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
}   // namespace f4m_14091f9b0

// @f4 0x14091fc00
namespace f4m_14091fc00 {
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

Point FUN_14091fc00(const SweptOrientedBox &swept, const SweptPlane &other,
                    const Point &direction) {
  Point first;
  {
    Point supportPoint = FUN_1408cbc50(swept.box, direction);
    if (swept.edges[0].value.dot(direction) > 0.0f)
      supportPoint += swept.edges[0].value;
    if (swept.edges[1].value.dot(direction) > 0.0f)
      supportPoint += swept.edges[1].value;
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
}   // namespace f4m_14091fc00

// @f4 0x14091fe50
namespace f4m_14091fe50 {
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

Point FUN_14091fe50(const SweptOrientedBox &swept, const Patch &patch,
                    const Point &direction) {
  Point first = FUN_1408cbc50(swept.box, direction);
  if (swept.edges[0].value.dot(direction) > 0.0f)
    first += swept.edges[0].value;
  if (swept.edges[1].value.dot(direction) > 0.0f)
    first += swept.edges[1].value;
  Point opposite(-direction.x, -direction.y, -direction.z);
  Point second = patch.origin;
  for (unsigned i = 0; i < 2; ++i) {
    const Point &edge = patch.edges[i];
    if (edge.dot(opposite) > 0.0f)
      second += edge;
  }
  return first - second;
}
}   // namespace f4m_14091fe50
