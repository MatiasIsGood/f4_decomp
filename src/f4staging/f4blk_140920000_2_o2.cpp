// src/f4staging/f4blk_140920000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x1409221b0
namespace f4m_1409221b0 {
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
// src: support calls for both shapes and projections onto the sweep edges
Point SweptCapsulePlaneSupportDifference(const SweptCapsule &swept, const SweptPlane &other,
         const Point &direction) {
  Point first;
  {
    Point supportPoint = FUN_1408cb860(swept.capsule, direction);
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
}   // namespace f4m_1409221b0

// @f4 0x1409223f0
namespace f4m_1409223f0 {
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

Point FUN_1409223f0(const SweptCapsule &swept, const Patch &patch,
                    const Point &direction) {
  Point first = FUN_1408cb860(swept.capsule, direction);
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
}   // namespace f4m_1409223f0

// @f4 0x140922870
namespace f4m_140922870 {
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

struct SweptBox {
  unsigned shapeData[2];
  Point minimum, maximum, sweep;
};
Point FUN_140922870(const SweptCapsule &swept, const SweptBox &box,
                    const Point &direction) {
  Point first = FUN_1408cb860(swept.capsule, direction);
  for (unsigned i = 0; i < 2; ++i) {
    const Point &edge = swept.edges[i];
    if (edge.dot(direction) > 0.0f)
      first += edge;
  }
  Point opposite(direction);
  opposite = -opposite;
  Point second(opposite.x > 0.0f ? box.maximum.x : box.minimum.x,
               opposite.y > 0.0f ? box.maximum.y : box.minimum.y,
               opposite.z > 0.0f ? box.maximum.z : box.minimum.z);
  if (box.sweep.dot(opposite) > 0.0f)
    second += box.sweep;
  return first - second;
}
}   // namespace f4m_140922870

// @f4 0x140922aa0
namespace f4m_140922aa0 {
struct _140922aa0_Vec3 {
    float x, y, z;
};

struct _140922aa0_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    _140922aa0_Vec3 v1;
    _140922aa0_Vec3 v2;
};

struct _140922aa0_B {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _140922aa0_Vec3 v1;
};

extern "C" {
void FUN_1408cb860(_140922aa0_Vec3* out, void* obj, const _140922aa0_Vec3* dir);
void FUN_1408cbc50(_140922aa0_Vec3* out, void* obj, const _140922aa0_Vec3* dir);
}

static __forceinline _140922aa0_Vec3 _140922aa0_SupA(void* inner, const _140922aa0_Vec3& v1, const _140922aa0_Vec3& v2, const _140922aa0_Vec3& dir) {
    _140922aa0_Vec3 s;
    FUN_1408cb860(&s, inner, &dir);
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

static __forceinline _140922aa0_Vec3 _140922aa0_SupB(void* inner, const _140922aa0_Vec3& v, float dx, float dy, float dz) {
    _140922aa0_Vec3 d = { dx, dy, dz };
    _140922aa0_Vec3 s;
    FUN_1408cbc50(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_140922aa0_Vec3* FUN_140922aa0(_140922aa0_Vec3* out, _140922aa0_A* a, _140922aa0_B* b, const _140922aa0_Vec3* dir) {
    _140922aa0_Vec3 sA = _140922aa0_SupA(a->inner, a->v1, a->v2, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140922aa0_Vec3 sB = _140922aa0_SupB(b->inner, b->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140922aa0

// @f4 0x140922c90
namespace f4m_140922c90 {
struct _140922c90_Vec3 {
    float x, y, z;
};

struct _140922c90_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    _140922c90_Vec3 v1;
    _140922c90_Vec3 v2;
};

struct _140922c90_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _140922c90_Vec3 v1;
};

extern "C" {
void FUN_1408cb860(_140922c90_Vec3* out, void* obj, const _140922c90_Vec3* dir);
}

static __forceinline _140922c90_Vec3 _140922c90_SupA(void* inner, const _140922c90_Vec3& v1, const _140922c90_Vec3& v2, const _140922c90_Vec3& dir) {
    _140922c90_Vec3 s;
    FUN_1408cb860(&s, inner, &dir);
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

static __forceinline _140922c90_Vec3 _140922c90_SupB(void* inner, const _140922c90_Vec3& v, float dx, float dy, float dz) {
    _140922c90_Vec3 d = { dx, dy, dz };
    _140922c90_Vec3 s;
    FUN_1408cb860(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_140922c90_Vec3* FUN_140922c90(_140922c90_Vec3* out, _140922c90_A* a, _140922c90_B* b, const _140922c90_Vec3* dir) {
    _140922c90_Vec3 sA = _140922c90_SupA(a->inner, a->v1, a->v2, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140922c90_Vec3 sB = _140922c90_SupB(b->inner, b->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140922c90

// @f4 0x140922e80
namespace f4m_140922e80 {
struct _140922e80_Vec3 {
    float x, y, z;
};

struct _140922e80_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    _140922e80_Vec3 v1;
    _140922e80_Vec3 v2;
};

struct _140922e80_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _140922e80_Vec3 v1;
};

extern "C" {
void FUN_1408cb860(_140922e80_Vec3* out, void* obj, const _140922e80_Vec3* dir);
void FUN_1408cb980(_140922e80_Vec3* out, void* obj, const _140922e80_Vec3* dir);
}

static __forceinline _140922e80_Vec3 _140922e80_SupA(void* inner, const _140922e80_Vec3& v1, const _140922e80_Vec3& v2, const _140922e80_Vec3& dir) {
    _140922e80_Vec3 s;
    FUN_1408cb860(&s, inner, &dir);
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

static __forceinline _140922e80_Vec3 _140922e80_SupB(void* inner, const _140922e80_Vec3& v, float dx, float dy, float dz) {
    _140922e80_Vec3 d = { dx, dy, dz };
    _140922e80_Vec3 s;
    FUN_1408cb980(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_140922e80_Vec3* FUN_140922e80(_140922e80_Vec3* out, _140922e80_A* a, _140922e80_B* b, const _140922e80_Vec3* dir) {
    _140922e80_Vec3 sA = _140922e80_SupA(a->inner, a->v1, a->v2, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140922e80_Vec3 sB = _140922e80_SupB(b->inner, b->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140922e80
