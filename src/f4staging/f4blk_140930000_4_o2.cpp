// src/f4staging/f4blk_140930000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1409340b0
namespace f4m_1409340b0 {
struct _1409340b0_Vec3 {
    float x, y, z;
};

struct _1409340b0_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _1409340b0_Vec3 ext;
};

extern "C" {
void FUN_1408cb980(_1409340b0_Vec3* out, void* obj, const _1409340b0_Vec3* dir);
void FUN_1408cb860(_1409340b0_Vec3* out, void* obj, const _1409340b0_Vec3* dir);
}

static inline _1409340b0_Vec3 _1409340b0_SupA(void* inner, const _1409340b0_Vec3& v, const _1409340b0_Vec3& dir) {
    _1409340b0_Vec3 s;
    FUN_1408cb980(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
_1409340b0_Vec3* FUN_1409340b0(_1409340b0_Vec3* out, _1409340b0_A* a, void* b, const _1409340b0_Vec3* dir) {
    _1409340b0_Vec3 sA = _1409340b0_SupA(a->inner, a->ext, *dir);
    _1409340b0_Vec3 sB;
    {
        _1409340b0_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        FUN_1408cb860(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_1409340b0

// @f4 0x1409341e0
namespace f4m_1409341e0 {
struct _1409341e0_Vec3 {
    float x, y, z;
};

struct _1409341e0_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _1409341e0_Vec3 ext;
};

extern "C" {
void FUN_1408cb980(_1409341e0_Vec3* out, void* obj, const _1409341e0_Vec3* dir);
void FUN_1408cb980(_1409341e0_Vec3* out, void* obj, const _1409341e0_Vec3* dir);
}

static inline _1409341e0_Vec3 _1409341e0_SupA(void* inner, const _1409341e0_Vec3& v, const _1409341e0_Vec3& dir) {
    _1409341e0_Vec3 s;
    FUN_1408cb980(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
_1409341e0_Vec3* FUN_1409341e0(_1409341e0_Vec3* out, _1409341e0_A* a, void* b, const _1409341e0_Vec3* dir) {
    _1409341e0_Vec3 sA = _1409341e0_SupA(a->inner, a->ext, *dir);
    _1409341e0_Vec3 sB;
    {
        _1409341e0_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        FUN_1408cb980(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_1409341e0

// @f4 0x140934310
namespace f4m_140934310 {
struct _140934310_Vec3 {
    float x, y, z;
};

struct _140934310_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _140934310_Vec3 ext;
};

extern "C" {
void FUN_1408cb980(_140934310_Vec3* out, void* obj, const _140934310_Vec3* dir);
void FUN_1408cbe90(_140934310_Vec3* out, void* obj, const _140934310_Vec3* dir);
}

static inline _140934310_Vec3 _140934310_SupA(void* inner, const _140934310_Vec3& v, const _140934310_Vec3& dir) {
    _140934310_Vec3 s;
    FUN_1408cb980(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
_140934310_Vec3* FUN_140934310(_140934310_Vec3* out, _140934310_A* a, void* b, const _140934310_Vec3* dir) {
    _140934310_Vec3 sA = _140934310_SupA(a->inner, a->ext, *dir);
    _140934310_Vec3 sB;
    {
        _140934310_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        FUN_1408cbe90(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140934310

// @f4 0x140934440
namespace f4m_140934440 {
struct Vec3
{
    float x;
    float y;
    float z;
};

struct AInner
{
    char pad[0x28];
};

struct A
{
    char pad[4];
    AInner inner;
    float vx;
    float vy;
    float vz;
};

struct B
{
    float pad;
    float x;
    float y;
    float z;
};

void FUN_1408cb980(Vec3* out, AInner* a, const Vec3* dir);

Vec3* FUN_140934440(Vec3* result, A* a, B* b, const Vec3* dir)
{
    Vec3 local;
    FUN_1408cb980(&local, &a->inner, dir);

    float dot = a->vy * dir->y + a->vx * dir->x + a->vz * dir->z;

    if (dot > 0.0f)
    {
        local.x += a->vx;
        local.y += a->vy;
        local.z += a->vz;
    }

    Vec3 tmp;
    tmp.x = local.x - b->x;
    tmp.y = local.y - b->y;
    tmp.z = local.z - b->z;
    *result = tmp;
    return result;
}
}   // namespace f4m_140934440

// @f4 0x140934500
namespace f4m_140934500 {
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}

    float Dot(const NiPoint3& rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }

    NiPoint3& operator+=(const NiPoint3& rhs)
    {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
};

// Inner convex shape swept along an offset (0x30 bytes).
struct SweptCore
{
    uint32_t unk00;
    uint8_t core[0x20];
    NiPoint3 offset;
};

struct SweptShape
{
    uint32_t unk00;
    SweptCore inner;
    NiPoint3 offset;
};

NiPoint3 FUN_14093df20(const SweptCore& shape, const NiPoint3& direction);

// Support point in a direction: the inner shape's, moved by the offset when it faces that direction.
NiPoint3 FUN_140934500(const SweptShape& shape, const NiPoint3& direction)
{
    NiPoint3 support = FUN_14093df20(shape.inner, direction);
    if (shape.offset.Dot(direction) > 0.0f)
        support += shape.offset;
    return support;
}
}   // namespace f4m_140934500

// @f4 0x140934590
namespace f4m_140934590 {
struct _140934590_Vec3 {
    float x, y, z;
};

struct _140934590_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _140934590_Vec3 ext;
};

struct _140934590_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _140934590_Vec3 ext;
};

extern "C" {
void FUN_1408cbe90(_140934590_Vec3* out, void* obj, const _140934590_Vec3* dir);
void FUN_1408cbe90(_140934590_Vec3* out, void* obj, const _140934590_Vec3* dir);
}

static inline _140934590_Vec3 _140934590_SupA(void* inner, const _140934590_Vec3& v, const _140934590_Vec3& dir) {
    _140934590_Vec3 s;
    FUN_1408cbe90(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _140934590_Vec3 _140934590_SupB(void* inner, const _140934590_Vec3& v, float dx, float dy, float dz) {
    _140934590_Vec3 d = { dx, dy, dz };
    _140934590_Vec3 s;
    FUN_1408cbe90(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
_140934590_Vec3* FUN_140934590(_140934590_Vec3* out, _140934590_A* a, _140934590_B* b, const _140934590_Vec3* dir) {
    _140934590_Vec3 sA = _140934590_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140934590_Vec3 sB = _140934590_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140934590

// @f4 0x140934740
namespace f4m_140934740 {
struct SupportVector {
  float x, y, z;

  SupportVector(float x, float y, float z) : x(x), y(y), z(z) {}
  float dot(const SupportVector &v) const {
    const float projectedX = x * v.x;
    return projectedX + y * v.y + z * v.z;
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
  unsigned shapeType;
  Plane plane;
  SupportVector sweep;
};

extern SupportVector FUN_1408cbe90(const Plane &plane, const SupportVector &direction);

struct SweptBounds {
  SupportVector normal, minimum, maximum, edge[2];
};

SupportVector FUN_140934740(const SweptPlane &swept,
                            const SweptBounds &bounds,
                            const SupportVector &direction) {
  SupportVector left = FUN_1408cbe90(swept.plane, direction);
  if (swept.sweep.dot(direction) > 0.0f)
    left += swept.sweep;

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
}   // namespace f4m_140934740

// @f4 0x140934980
namespace f4m_140934980 {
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
  unsigned type;
  Point normal;
  float planeConstant;
  Point origin;
};
struct SweptPlane {
  unsigned shapeType;
  Plane plane;
  Point sweep;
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
Point FUN_140934980(const SweptPlane &swept,
                                       const SweptOrientedBox &other,
                                       const Point &direction) {
  Point first;
  {
    Point supportPoint = FUN_1408cbe90(swept.plane, direction);
    if (swept.sweep.dot(direction) > 0.0f)
      supportPoint += swept.sweep;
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
}   // namespace f4m_140934980

// @f4 0x140934b90
namespace f4m_140934b90 {
struct _140934b90_Vec3 {
    float x, y, z;
};

struct _140934b90_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _140934b90_Vec3 v1;
};

struct _140934b90_B {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    _140934b90_Vec3 v1;
    _140934b90_Vec3 v2;
};

extern "C" {
void FUN_1408cbe90(_140934b90_Vec3* out, void* obj, const _140934b90_Vec3* dir);
void FUN_1408cb860(_140934b90_Vec3* out, void* obj, const _140934b90_Vec3* dir);
}

static inline _140934b90_Vec3 _140934b90_SupA(void* inner, const _140934b90_Vec3& v, const _140934b90_Vec3& dir) {
    _140934b90_Vec3 s;
    FUN_1408cbe90(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline _140934b90_Vec3 _140934b90_SupB(void* inner, const _140934b90_Vec3& v1, const _140934b90_Vec3& v2, float dx, float dy, float dz) {
    _140934b90_Vec3 d = { dx, dy, dz };
    _140934b90_Vec3 s;
    FUN_1408cb860(&s, inner, &d);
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
_140934b90_Vec3* GetNestedSupportDiff_140934b90(_140934b90_Vec3* out, _140934b90_A* a, _140934b90_B* b, const _140934b90_Vec3* dir) {
    _140934b90_Vec3 sA = _140934b90_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140934b90_Vec3 sB = _140934b90_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140934b90

// @f4 0x140934d80
namespace f4m_140934d80 {
struct _140934d80_Vec3 {
    float x, y, z;
};

struct _140934d80_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _140934d80_Vec3 v1;
};

struct _140934d80_B {
    uint8_t pad00[0x8];
    uint8_t inner[0x28];
    _140934d80_Vec3 v1;
    _140934d80_Vec3 v2;
};

extern "C" {
void FUN_1408cbe90(_140934d80_Vec3* out, void* obj, const _140934d80_Vec3* dir);
void FUN_1408cb980(_140934d80_Vec3* out, void* obj, const _140934d80_Vec3* dir);
}

static inline _140934d80_Vec3 _140934d80_SupA(void* inner, const _140934d80_Vec3& v, const _140934d80_Vec3& dir) {
    _140934d80_Vec3 s;
    FUN_1408cbe90(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline _140934d80_Vec3 _140934d80_SupB(void* inner, const _140934d80_Vec3& v1, const _140934d80_Vec3& v2, float dx, float dy, float dz) {
    _140934d80_Vec3 d = { dx, dy, dz };
    _140934d80_Vec3 s;
    FUN_1408cb980(&s, inner, &d);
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
_140934d80_Vec3* GetNestedSupportDiff_140934d80(_140934d80_Vec3* out, _140934d80_A* a, _140934d80_B* b, const _140934d80_Vec3* dir) {
    _140934d80_Vec3 sA = _140934d80_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140934d80_Vec3 sB = _140934d80_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140934d80

// @f4 0x140934f70
namespace f4m_140934f70 {
struct _140934f70_Vec3 {
    float x, y, z;
};

struct _140934f70_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _140934f70_Vec3 v1;
};

struct _140934f70_B {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    _140934f70_Vec3 v1;
    _140934f70_Vec3 v2;
};

extern "C" {
void FUN_1408cbe90(_140934f70_Vec3* out, void* obj, const _140934f70_Vec3* dir);
}

static inline _140934f70_Vec3 _140934f70_SupA(void* inner, const _140934f70_Vec3& v, const _140934f70_Vec3& dir) {
    _140934f70_Vec3 s;
    FUN_1408cbe90(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline _140934f70_Vec3 _140934f70_SupB(void* inner, const _140934f70_Vec3& v1, const _140934f70_Vec3& v2, float dx, float dy, float dz) {
    _140934f70_Vec3 d = { dx, dy, dz };
    _140934f70_Vec3 s;
    FUN_1408cbe90(&s, inner, &d);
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
_140934f70_Vec3* GetNestedSupportDiff_140934f70(_140934f70_Vec3* out, _140934f70_A* a, _140934f70_B* b, const _140934f70_Vec3* dir) {
    _140934f70_Vec3 sA = _140934f70_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140934f70_Vec3 sB = _140934f70_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140934f70
