// src/f4staging/f4blk_140930000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "NiPoint3.h"

// @f4 0x140932120
namespace f4m_140932120 {
struct _140932120_Vec3 {
    float x, y, z;
};

struct _140932120_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _140932120_Vec3 ext;
};

extern "C" {
void FUN_1408cb860(_140932120_Vec3* out, void* obj, const _140932120_Vec3* dir);
void FUN_1408cb860(_140932120_Vec3* out, void* obj, const _140932120_Vec3* dir);
}

static inline _140932120_Vec3 _140932120_SupA(void* inner, const _140932120_Vec3& v, const _140932120_Vec3& dir) {
    _140932120_Vec3 s;
    FUN_1408cb860(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
_140932120_Vec3* FUN_140932120(_140932120_Vec3* out, _140932120_A* a, void* b, const _140932120_Vec3* dir) {
    _140932120_Vec3 sA = _140932120_SupA(a->inner, a->ext, *dir);
    _140932120_Vec3 sB;
    {
        _140932120_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        FUN_1408cb860(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140932120

// @f4 0x140932250
namespace f4m_140932250 {
struct _140932250_Vec3 {
    float x, y, z;
};

struct _140932250_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _140932250_Vec3 ext;
};

extern "C" {
void FUN_1408cb860(_140932250_Vec3* out, void* obj, const _140932250_Vec3* dir);
void FUN_1408cb980(_140932250_Vec3* out, void* obj, const _140932250_Vec3* dir);
}

static inline _140932250_Vec3 _140932250_SupA(void* inner, const _140932250_Vec3& v, const _140932250_Vec3& dir) {
    _140932250_Vec3 s;
    FUN_1408cb860(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
_140932250_Vec3* FUN_140932250(_140932250_Vec3* out, _140932250_A* a, void* b, const _140932250_Vec3* dir) {
    _140932250_Vec3 sA = _140932250_SupA(a->inner, a->ext, *dir);
    _140932250_Vec3 sB;
    {
        _140932250_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        FUN_1408cb980(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140932250

// @f4 0x140932380
namespace f4m_140932380 {
struct _140932380_Vec3 {
    float x, y, z;
};

struct _140932380_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _140932380_Vec3 ext;
};

extern "C" {
void FUN_1408cb860(_140932380_Vec3* out, void* obj, const _140932380_Vec3* dir);
void FUN_1408cbe90(_140932380_Vec3* out, void* obj, const _140932380_Vec3* dir);
}

static inline _140932380_Vec3 _140932380_SupA(void* inner, const _140932380_Vec3& v, const _140932380_Vec3& dir) {
    _140932380_Vec3 s;
    FUN_1408cb860(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
_140932380_Vec3* FUN_140932380(_140932380_Vec3* out, _140932380_A* a, void* b, const _140932380_Vec3* dir) {
    _140932380_Vec3 sA = _140932380_SupA(a->inner, a->ext, *dir);
    _140932380_Vec3 sB;
    {
        _140932380_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        FUN_1408cbe90(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140932380

// @f4 0x1409324b0
namespace f4m_1409324b0 {
struct Capsule { char m_data[0x24]; };
struct SweptShapeCapsule { int m_shapeType; Capsule mShape; NiPoint3 mTranslation; };
struct Point { int m_pad; NiPoint3 m_Point; };

void FUN_1408cb860(NiPoint3* result, const Capsule* shape, const NiPoint3* direction);

// CombatMathUtilities::CalculateSupport<SweptShape<Capsule>, Point>  // src: PDB 1.10.155
NiPoint3* FUN_1409324b0(NiPoint3* result, const SweptShapeCapsule* arShape1, const Point* arShape2, const NiPoint3* arDirection)
{
    NiPoint3 support1;
    FUN_1408cb860(&support1, &arShape1->mShape, arDirection);

    float dot = arShape1->mTranslation.y * arDirection->y
              + arShape1->mTranslation.x * arDirection->x
              + arShape1->mTranslation.z * arDirection->z;

    if (dot > 0.0f)
    {
        support1.x += arShape1->mTranslation.x;
        support1.y += arShape1->mTranslation.y;
        support1.z += arShape1->mTranslation.z;
    }

    NiPoint3 delta;
    delta.x = support1.x - arShape2->m_Point.x;
    delta.y = support1.y - arShape2->m_Point.y;
    delta.z = support1.z - arShape2->m_Point.z;

    result->x = delta.x;
    result->y = delta.y;
    result->z = delta.z;
    return result;
}
}   // namespace f4m_1409324b0

// @f4 0x140932570
namespace f4m_140932570 {
// src: reasoned name. Three floats.
struct Float3 {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

// src: reasoned name. A shape with a part at +4 and a direction at +0x3c.
struct DirectedShape3c {
    uint32_t unk00;      // 00
    char part[0x38];     // 04
    Float3 direction;    // 3C
};

Float3* FUN_14093c860(Float3* result, void* part, const Float3* along);  // the part's extreme point along the vector

// src: reasoned name (one instance of a template). The shape's extreme point along the vector: the part's own, moved
// by the direction when the direction points along the vector.
Float3* FUN_140932570(Float3* result, void* object, const Float3* along)
{
    DirectedShape3c* shape = static_cast<DirectedShape3c*>(object);
    FUN_14093c860(result, shape->part, along);
    if (shape->direction.x * along->x + shape->direction.y * along->y + shape->direction.z * along->z > 0.0f) {
        result->x += shape->direction.x;
        result->y += shape->direction.y;
        result->z += shape->direction.z;
    }
    return result;
}
}   // namespace f4m_140932570

// @f4 0x140932600
namespace f4m_140932600 {
struct _140932600_Vec3 {
    float x, y, z;
};

struct _140932600_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _140932600_Vec3 ext;
};

struct _140932600_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _140932600_Vec3 ext;
};

extern "C" {
void FUN_1408cb980(_140932600_Vec3* out, void* obj, const _140932600_Vec3* dir);
void FUN_1408cb980(_140932600_Vec3* out, void* obj, const _140932600_Vec3* dir);
}

static inline _140932600_Vec3 _140932600_SupA(void* inner, const _140932600_Vec3& v, const _140932600_Vec3& dir) {
    _140932600_Vec3 s;
    FUN_1408cb980(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _140932600_Vec3 _140932600_SupB(void* inner, const _140932600_Vec3& v, float dx, float dy, float dz) {
    _140932600_Vec3 d = { dx, dy, dz };
    _140932600_Vec3 s;
    FUN_1408cb980(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
_140932600_Vec3* FUN_140932600(_140932600_Vec3* out, _140932600_A* a, _140932600_B* b, const _140932600_Vec3* dir) {
    _140932600_Vec3 sA = _140932600_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140932600_Vec3 sB = _140932600_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140932600

// @f4 0x1409327b0
namespace f4m_1409327b0 {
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

struct ConeAxisSegment {
  SupportVector origin;
  SupportVector axis;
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
  SupportVector sweep;
};

extern SupportVector FUN_1408cb980(const TruncatedCone &cone, const SupportVector &direction);

struct SweptBounds {
  SupportVector normal, minimum, maximum, edge[2];
};

SupportVector FUN_1409327b0(const SweptCone &swept,
                            const SweptBounds &bounds,
                            const SupportVector &direction) {
  SupportVector left = FUN_1408cb980(swept.cone, direction);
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
}   // namespace f4m_1409327b0

// @f4 0x1409329f0
namespace f4m_1409329f0 {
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
  unsigned shapeType;
  TruncatedCone cone;
  Point sweep;
};

extern Point FUN_1408cb980(const TruncatedCone &cone, const Point &direction);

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
Point FUN_1409329f0(const SweptCone &swept,
                                       const SweptOrientedBox &other,
                                       const Point &direction) {
  Point first;
  {
    Point supportPoint = FUN_1408cb980(swept.cone, direction);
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
}   // namespace f4m_1409329f0

// @f4 0x140932c00
namespace f4m_140932c00 {
struct _140932c00_Vec3 {
    float x, y, z;
};

struct _140932c00_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _140932c00_Vec3 v1;
};

struct _140932c00_B {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    _140932c00_Vec3 v1;
    _140932c00_Vec3 v2;
};

extern "C" {
void FUN_1408cb980(_140932c00_Vec3* out, void* obj, const _140932c00_Vec3* dir);
void FUN_1408cb860(_140932c00_Vec3* out, void* obj, const _140932c00_Vec3* dir);
}

static inline _140932c00_Vec3 _140932c00_SupA(void* inner, const _140932c00_Vec3& v, const _140932c00_Vec3& dir) {
    _140932c00_Vec3 s;
    FUN_1408cb980(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline _140932c00_Vec3 _140932c00_SupB(void* inner, const _140932c00_Vec3& v1, const _140932c00_Vec3& v2, float dx, float dy, float dz) {
    _140932c00_Vec3 d = { dx, dy, dz };
    _140932c00_Vec3 s;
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
_140932c00_Vec3* GetNestedSupportDiff_140932c00(_140932c00_Vec3* out, _140932c00_A* a, _140932c00_B* b, const _140932c00_Vec3* dir) {
    _140932c00_Vec3 sA = _140932c00_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140932c00_Vec3 sB = _140932c00_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140932c00

// @f4 0x140932df0
namespace f4m_140932df0 {
struct _140932df0_Vec3 {
    float x, y, z;
};

struct _140932df0_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _140932df0_Vec3 v1;
};

struct _140932df0_B {
    uint8_t pad00[0x8];
    uint8_t inner[0x28];
    _140932df0_Vec3 v1;
    _140932df0_Vec3 v2;
};

extern "C" {
void FUN_1408cb980(_140932df0_Vec3* out, void* obj, const _140932df0_Vec3* dir);
}

static inline _140932df0_Vec3 _140932df0_SupA(void* inner, const _140932df0_Vec3& v, const _140932df0_Vec3& dir) {
    _140932df0_Vec3 s;
    FUN_1408cb980(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline _140932df0_Vec3 _140932df0_SupB(void* inner, const _140932df0_Vec3& v1, const _140932df0_Vec3& v2, float dx, float dy, float dz) {
    _140932df0_Vec3 d = { dx, dy, dz };
    _140932df0_Vec3 s;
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
_140932df0_Vec3* GetNestedSupportDiff_140932df0(_140932df0_Vec3* out, _140932df0_A* a, _140932df0_B* b, const _140932df0_Vec3* dir) {
    _140932df0_Vec3 sA = _140932df0_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140932df0_Vec3 sB = _140932df0_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140932df0

// @f4 0x140932fe0
namespace f4m_140932fe0 {
struct _140932fe0_Vec3 {
    float x, y, z;
};

struct _140932fe0_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _140932fe0_Vec3 v1;
};

struct _140932fe0_B {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    _140932fe0_Vec3 v1;
    _140932fe0_Vec3 v2;
};

extern "C" {
void FUN_1408cb980(_140932fe0_Vec3* out, void* obj, const _140932fe0_Vec3* dir);
void FUN_1408cbe90(_140932fe0_Vec3* out, void* obj, const _140932fe0_Vec3* dir);
}

static inline _140932fe0_Vec3 _140932fe0_SupA(void* inner, const _140932fe0_Vec3& v, const _140932fe0_Vec3& dir) {
    _140932fe0_Vec3 s;
    FUN_1408cb980(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline _140932fe0_Vec3 _140932fe0_SupB(void* inner, const _140932fe0_Vec3& v1, const _140932fe0_Vec3& v2, float dx, float dy, float dz) {
    _140932fe0_Vec3 d = { dx, dy, dz };
    _140932fe0_Vec3 s;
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
_140932fe0_Vec3* GetNestedSupportDiff_140932fe0(_140932fe0_Vec3* out, _140932fe0_A* a, _140932fe0_B* b, const _140932fe0_Vec3* dir) {
    _140932fe0_Vec3 sA = _140932fe0_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140932fe0_Vec3 sB = _140932fe0_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140932fe0
