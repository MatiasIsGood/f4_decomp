// src/f4staging/f4blk_140930000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x140930060
namespace f4m_140930060 {
struct _140930060_Vec3 {
    float x, y, z;
};

struct _140930060_A {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _140930060_Vec3 ext;
};

extern "C" {
void FUN_1408cbc50(_140930060_Vec3* out, void* obj, const _140930060_Vec3* dir);
void FUN_1408cbc50(_140930060_Vec3* out, void* obj, const _140930060_Vec3* dir);
}

static inline _140930060_Vec3 _140930060_SupA(void* inner, const _140930060_Vec3& v, const _140930060_Vec3& dir) {
    _140930060_Vec3 s;
    FUN_1408cbc50(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
_140930060_Vec3* FUN_140930060(_140930060_Vec3* out, _140930060_A* a, void* b, const _140930060_Vec3* dir) {
    _140930060_Vec3 sA = _140930060_SupA(a->inner, a->ext, *dir);
    _140930060_Vec3 sB;
    {
        _140930060_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        FUN_1408cbc50(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140930060

// @f4 0x140930190
namespace f4m_140930190 {
struct _140930190_Vec3 {
    float x, y, z;
};

struct _140930190_A {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _140930190_Vec3 ext;
};

extern "C" {
void FUN_1408cbc50(_140930190_Vec3* out, void* obj, const _140930190_Vec3* dir);
void FUN_1408cb860(_140930190_Vec3* out, void* obj, const _140930190_Vec3* dir);
}

static inline _140930190_Vec3 _140930190_SupA(void* inner, const _140930190_Vec3& v, const _140930190_Vec3& dir) {
    _140930190_Vec3 s;
    FUN_1408cbc50(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
_140930190_Vec3* FUN_140930190(_140930190_Vec3* out, _140930190_A* a, void* b, const _140930190_Vec3* dir) {
    _140930190_Vec3 sA = _140930190_SupA(a->inner, a->ext, *dir);
    _140930190_Vec3 sB;
    {
        _140930190_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        FUN_1408cb860(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140930190

// @f4 0x1409302c0
namespace f4m_1409302c0 {
struct _1409302c0_Vec3 {
    float x, y, z;
};

struct _1409302c0_A {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _1409302c0_Vec3 ext;
};

extern "C" {
void FUN_1408cbc50(_1409302c0_Vec3* out, void* obj, const _1409302c0_Vec3* dir);
void FUN_1408cb980(_1409302c0_Vec3* out, void* obj, const _1409302c0_Vec3* dir);
}

static inline _1409302c0_Vec3 _1409302c0_SupA(void* inner, const _1409302c0_Vec3& v, const _1409302c0_Vec3& dir) {
    _1409302c0_Vec3 s;
    FUN_1408cbc50(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
_1409302c0_Vec3* FUN_1409302c0(_1409302c0_Vec3* out, _1409302c0_A* a, void* b, const _1409302c0_Vec3* dir) {
    _1409302c0_Vec3 sA = _1409302c0_SupA(a->inner, a->ext, *dir);
    _1409302c0_Vec3 sB;
    {
        _1409302c0_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        FUN_1408cb980(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_1409302c0

// @f4 0x1409303f0
namespace f4m_1409303f0 {
struct _1409303f0_Vec3 {
    float x, y, z;
};

struct _1409303f0_A {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _1409303f0_Vec3 ext;
};

extern "C" {
void FUN_1408cbc50(_1409303f0_Vec3* out, void* obj, const _1409303f0_Vec3* dir);
void FUN_1408cbe90(_1409303f0_Vec3* out, void* obj, const _1409303f0_Vec3* dir);
}

static inline _1409303f0_Vec3 _1409303f0_SupA(void* inner, const _1409303f0_Vec3& v, const _1409303f0_Vec3& dir) {
    _1409303f0_Vec3 s;
    FUN_1408cbc50(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
_1409303f0_Vec3* FUN_1409303f0(_1409303f0_Vec3* out, _1409303f0_A* a, void* b, const _1409303f0_Vec3* dir) {
    _1409303f0_Vec3 sA = _1409303f0_SupA(a->inner, a->ext, *dir);
    _1409303f0_Vec3 sB;
    {
        _1409303f0_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        FUN_1408cbe90(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_1409303f0

// @f4 0x140930520
namespace f4m_140930520 {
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

class Box : public ShapeT<Box> {
    __declspec(align(16)) float Orientation[3][4];
    NiPoint3 Center, HalfExtents;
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

extern NiPoint3 FUN_1408cbc50(const CombatMathUtilities::Box& arBox, const NiPoint3& arDirection);

namespace CombatMathUtilities {
template<>
// src: PC_PDB_2019 0x140930520
NiPoint3 CalculateSupport(const SweptShape<Box>& arShape1, const Point& arShape2, const NiPoint3& arDirection)
{
    NiPoint3 support1 = FUN_1408cbc50(arShape1.shape, arDirection);
    if (arShape1.sweep.dot(arDirection) > 0.0f)
        support1 += arShape1.sweep;
    return support1 - arShape2.point;
}
}
}   // namespace f4m_140930520

// @f4 0x1409305e0
namespace f4m_1409305e0 {
// src: reasoned name. Three floats.
struct Float3 {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

// src: reasoned name. A shape with a part at +4 and a direction at +0x38.
struct DirectedShape38 {
    uint32_t unk00;      // 00
    char part[0x34];     // 04
    Float3 direction;    // 38
};

Float3* FUN_14093b160(Float3* result, void* part, const Float3* along);  // the part's extreme point along the vector

// src: reasoned name (one instance of a template). The shape's extreme point along the vector: the part's own, moved
// by the direction when the direction points along the vector.
Float3* FUN_1409305e0(Float3* result, void* object, const Float3* along)
{
    DirectedShape38* shape = static_cast<DirectedShape38*>(object);
    FUN_14093b160(result, shape->part, along);
    if (shape->direction.x * along->x + shape->direction.y * along->y + shape->direction.z * along->z > 0.0f) {
        result->x += shape->direction.x;
        result->y += shape->direction.y;
        result->z += shape->direction.z;
    }
    return result;
}
}   // namespace f4m_1409305e0

// @f4 0x140930670
namespace f4m_140930670 {
struct _140930670_Vec3 {
    float x, y, z;
};

struct _140930670_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _140930670_Vec3 ext;
};

struct _140930670_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _140930670_Vec3 ext;
};

extern "C" {
void FUN_1408cb860(_140930670_Vec3* out, void* obj, const _140930670_Vec3* dir);
void FUN_1408cb860(_140930670_Vec3* out, void* obj, const _140930670_Vec3* dir);
}

static inline _140930670_Vec3 _140930670_SupA(void* inner, const _140930670_Vec3& v, const _140930670_Vec3& dir) {
    _140930670_Vec3 s;
    FUN_1408cb860(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _140930670_Vec3 _140930670_SupB(void* inner, const _140930670_Vec3& v, float dx, float dy, float dz) {
    _140930670_Vec3 d = { dx, dy, dz };
    _140930670_Vec3 s;
    FUN_1408cb860(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
_140930670_Vec3* FUN_140930670(_140930670_Vec3* out, _140930670_A* a, _140930670_B* b, const _140930670_Vec3* dir) {
    _140930670_Vec3 sA = _140930670_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140930670_Vec3 sB = _140930670_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140930670

// @f4 0x140930820
namespace f4m_140930820 {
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

struct Capsule {
  unsigned type;
  SupportVector origin, axis;
  float axisLengthSquared, radius;
};
struct SweptCapsule {
  unsigned shapeType;
  Capsule capsule;
  SupportVector sweep;
};

extern SupportVector FUN_1408cb860(const Capsule &capsule, const SupportVector &direction);

struct SweptBounds {
  SupportVector normal, minimum, maximum, edge[2];
};

SupportVector FUN_140930820(const SweptCapsule &swept,
                            const SweptBounds &bounds,
                            const SupportVector &direction) {
  SupportVector left = FUN_1408cb860(swept.capsule, direction);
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
}   // namespace f4m_140930820

// @f4 0x140930a60
namespace f4m_140930a60 {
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
  unsigned shapeType;
  Capsule capsule;
  Point sweep;
};

extern Point FUN_1408cb860(const Capsule &capsule, const Point &direction);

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
Point FUN_140930a60(const SweptCapsule &swept,
                                       const SweptOrientedBox &other,
                                       const Point &direction) {
  Point first;
  {
    Point supportPoint = FUN_1408cb860(swept.capsule, direction);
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
}   // namespace f4m_140930a60

// @f4 0x140930c70
namespace f4m_140930c70 {
struct _140930c70_Vec3 {
    float x, y, z;
};

struct _140930c70_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _140930c70_Vec3 v1;
};

struct _140930c70_B {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    _140930c70_Vec3 v1;
    _140930c70_Vec3 v2;
};

extern "C" {
void FUN_1408cb860(_140930c70_Vec3* out, void* obj, const _140930c70_Vec3* dir);
}

static inline _140930c70_Vec3 _140930c70_SupA(void* inner, const _140930c70_Vec3& v, const _140930c70_Vec3& dir) {
    _140930c70_Vec3 s;
    FUN_1408cb860(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline _140930c70_Vec3 _140930c70_SupB(void* inner, const _140930c70_Vec3& v1, const _140930c70_Vec3& v2, float dx, float dy, float dz) {
    _140930c70_Vec3 d = { dx, dy, dz };
    _140930c70_Vec3 s;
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
_140930c70_Vec3* GetNestedSupportDiff_140930c70(_140930c70_Vec3* out, _140930c70_A* a, _140930c70_B* b, const _140930c70_Vec3* dir) {
    _140930c70_Vec3 sA = _140930c70_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140930c70_Vec3 sB = _140930c70_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140930c70

// @f4 0x140930e60
namespace f4m_140930e60 {
struct _140930e60_Vec3 {
    float x, y, z;
};

struct _140930e60_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _140930e60_Vec3 v1;
};

struct _140930e60_B {
    uint8_t pad00[0x8];
    uint8_t inner[0x28];
    _140930e60_Vec3 v1;
    _140930e60_Vec3 v2;
};

extern "C" {
void FUN_1408cb860(_140930e60_Vec3* out, void* obj, const _140930e60_Vec3* dir);
void FUN_1408cb980(_140930e60_Vec3* out, void* obj, const _140930e60_Vec3* dir);
}

static inline _140930e60_Vec3 _140930e60_SupA(void* inner, const _140930e60_Vec3& v, const _140930e60_Vec3& dir) {
    _140930e60_Vec3 s;
    FUN_1408cb860(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline _140930e60_Vec3 _140930e60_SupB(void* inner, const _140930e60_Vec3& v1, const _140930e60_Vec3& v2, float dx, float dy, float dz) {
    _140930e60_Vec3 d = { dx, dy, dz };
    _140930e60_Vec3 s;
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
_140930e60_Vec3* GetNestedSupportDiff_140930e60(_140930e60_Vec3* out, _140930e60_A* a, _140930e60_B* b, const _140930e60_Vec3* dir) {
    _140930e60_Vec3 sA = _140930e60_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140930e60_Vec3 sB = _140930e60_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140930e60
