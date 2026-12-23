// src/f4staging/f4blk_140920000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x1409210b0
namespace f4m_1409210b0 {
struct _1409210b0_Vec3 {
    float x, y, z;
};

struct _1409210b0_A {
    uint8_t pad00[0x20];
    uint8_t inner[0x60];
    _1409210b0_Vec3 v1;
    uint8_t pad_va[0x4];
    _1409210b0_Vec3 v2;
};

extern "C" {
void FUN_1408cbc50(_1409210b0_Vec3* out, void* obj, const _1409210b0_Vec3* dir);
}

static __forceinline _1409210b0_Vec3 _1409210b0_SupA(void* inner, const _1409210b0_Vec3& v1, const _1409210b0_Vec3& v2, const _1409210b0_Vec3& dir) {
    _1409210b0_Vec3 s;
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

// Returns support vertex difference between two-extent translated shape A and shape B.
// src: reasoned name
_1409210b0_Vec3* SupportDiff_1409210b0(_1409210b0_Vec3* out, _1409210b0_A* a, void* b, const _1409210b0_Vec3* dir) {
    _1409210b0_Vec3 sA = _1409210b0_SupA(a->inner, a->v1, a->v2, *dir);
    _1409210b0_Vec3 sB;
    {
        _1409210b0_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        FUN_1408cbc50(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_1409210b0

// @f4 0x140921250
namespace f4m_140921250 {
struct _140921250_Vec3 {
    float x, y, z;
};

struct _140921250_A {
    uint8_t pad00[0x20];
    uint8_t inner[0x60];
    _140921250_Vec3 v1;
    uint8_t pad_va[0x4];
    _140921250_Vec3 v2;
};

extern "C" {
void FUN_1408cbc50(_140921250_Vec3* out, void* obj, const _140921250_Vec3* dir);
void FUN_1408cb860(_140921250_Vec3* out, void* obj, const _140921250_Vec3* dir);
}

static __forceinline _140921250_Vec3 _140921250_SupA(void* inner, const _140921250_Vec3& v1, const _140921250_Vec3& v2, const _140921250_Vec3& dir) {
    _140921250_Vec3 s;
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

// Returns support vertex difference between two-extent translated shape A and shape B.
// src: reasoned name
_140921250_Vec3* SupportDiff_140921250(_140921250_Vec3* out, _140921250_A* a, void* b, const _140921250_Vec3* dir) {
    _140921250_Vec3 sA = _140921250_SupA(a->inner, a->v1, a->v2, *dir);
    _140921250_Vec3 sB;
    {
        _140921250_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        FUN_1408cb860(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140921250

// @f4 0x1409213f0
namespace f4m_1409213f0 {
struct _1409213f0_Vec3 {
    float x, y, z;
};

struct _1409213f0_A {
    uint8_t pad00[0x20];
    uint8_t inner[0x60];
    _1409213f0_Vec3 v1;
    uint8_t pad_va[0x4];
    _1409213f0_Vec3 v2;
};

extern "C" {
void FUN_1408cbc50(_1409213f0_Vec3* out, void* obj, const _1409213f0_Vec3* dir);
void FUN_1408cb980(_1409213f0_Vec3* out, void* obj, const _1409213f0_Vec3* dir);
}

static __forceinline _1409213f0_Vec3 _1409213f0_SupA(void* inner, const _1409213f0_Vec3& v1, const _1409213f0_Vec3& v2, const _1409213f0_Vec3& dir) {
    _1409213f0_Vec3 s;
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

// Returns support vertex difference between two-extent translated shape A and shape B.
// src: reasoned name
_1409213f0_Vec3* SupportDiff_1409213f0(_1409213f0_Vec3* out, _1409213f0_A* a, void* b, const _1409213f0_Vec3* dir) {
    _1409213f0_Vec3 sA = _1409213f0_SupA(a->inner, a->v1, a->v2, *dir);
    _1409213f0_Vec3 sB;
    {
        _1409213f0_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        FUN_1408cb980(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_1409213f0

// @f4 0x140921590
namespace f4m_140921590 {
struct _140921590_Vec3 {
    float x, y, z;
};

struct _140921590_A {
    uint8_t pad00[0x20];
    uint8_t inner[0x60];
    _140921590_Vec3 v1;
    uint8_t pad_va[0x4];
    _140921590_Vec3 v2;
};

extern "C" {
void FUN_1408cbc50(_140921590_Vec3* out, void* obj, const _140921590_Vec3* dir);
void FUN_1408cbe90(_140921590_Vec3* out, void* obj, const _140921590_Vec3* dir);
}

static __forceinline _140921590_Vec3 _140921590_SupA(void* inner, const _140921590_Vec3& v1, const _140921590_Vec3& v2, const _140921590_Vec3& dir) {
    _140921590_Vec3 s;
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

// Returns support vertex difference between two-extent translated shape A and shape B.
// src: reasoned name
_140921590_Vec3* SupportDiff_140921590(_140921590_Vec3* out, _140921590_A* a, void* b, const _140921590_Vec3* dir) {
    _140921590_Vec3 sA = _140921590_SupA(a->inner, a->v1, a->v2, *dir);
    _140921590_Vec3 sB;
    {
        _140921590_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        FUN_1408cbe90(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140921590

// @f4 0x140921730
namespace f4m_140921730 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  NiPoint3 &operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

namespace CombatMathUtilities {
class Point {
public:
    unsigned type;
    NiPoint3 position;
};
struct BoxAxis { float x, y, z, w; };
class __declspec(align(16)) Box {
public:
    BoxAxis origin, axes[3];
    NiPoint3 center;
    float extents[3];
};
template<class Shape> class SweptShape {
public:
    unsigned type;
    Shape shape;
    NiPoint3 sweep;
};

extern NiPoint3 FUN_1408cbc50(const Box& arBox, const NiPoint3& arDirection);
template<class A, class B>
NiPoint3 CalculateSupport(const A&, const B&, const NiPoint3&);

template<>
// src: PC_PDB_2019 0x140921730
NiPoint3 CalculateSupport(const SweptShape<SweptShape<Box> >& arShape1,
                          const Point& arShape2, const NiPoint3& arDirection) {
    NiPoint3 support1 = FUN_1408cbc50(arShape1.shape.shape, arDirection);
    if (arShape1.shape.sweep.dot(arDirection) > 0.0f)
        support1 += arShape1.shape.sweep;
    if (arShape1.sweep.dot(arDirection) > 0.0f)
        support1 += arShape1.sweep;
    return support1 - arShape2.position;
}
}
}   // namespace f4m_140921730

// @f4 0x140921860
namespace f4m_140921860 {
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

Point FUN_140921860(const SweptCapsule &swept, const SweptCapsule &other,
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
}   // namespace f4m_140921860

// @f4 0x140921aa0
namespace f4m_140921aa0 {
struct Vec3_140921aa0 {
    float x;
    float y;
    float z;
    Vec3_140921aa0() {}
    Vec3_140921aa0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_140921aa0 operator-() const { return Vec3_140921aa0(-x, -y, -z); }
    Vec3_140921aa0 operator-(const Vec3_140921aa0& o) const { return Vec3_140921aa0(x - o.x, y - o.y, z - o.z); }
    Vec3_140921aa0 operator+(const Vec3_140921aa0& o) const { return Vec3_140921aa0(x + o.x, y + o.y, z + o.z); }
    Vec3_140921aa0& operator+=(const Vec3_140921aa0& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_140921aa0& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_140921aa0& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_140921aa0 {
    Vec3_140921aa0 minPt;
    Vec3_140921aa0 maxPt;
    Vec3_140921aa0 Support(const Vec3_140921aa0& d) const {
        return Vec3_140921aa0(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_140921aa0 {
    Vec3_140921aa0 pt;
    Vec3_140921aa0 Support(const Vec3_140921aa0&) const { return pt; }
};

extern Vec3_140921aa0 FUN_1408cb860(const void* shape, const Vec3_140921aa0& dir);
struct ShapeA_140921aa0 {
    uint64_t headerData[1];
    uint32_t baseShape[9];
    Vec3_140921aa0 sweep1;
    Vec3_140921aa0 sweep2;
};
struct ShapeB_140921aa0 {
    uint32_t headerData[3];
    AABB_140921aa0 box;
    Vec3_140921aa0 sweep1;
    Vec3_140921aa0 sweep2;
};

// src: reasoned name (compute Minkowski support difference for ext(s2) vs aabb(s2))
Vec3_140921aa0 ComputeSupportDiff_140921aa0(const ShapeA_140921aa0& a, const ShapeB_140921aa0& b, const Vec3_140921aa0& dir) {
    Vec3_140921aa0 supA = FUN_1408cb860(a.baseShape, dir);
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    if (a.sweep2.Dot(dir) > 0.0f) supA += a.sweep2;
    Vec3_140921aa0 negDir = -dir;
    Vec3_140921aa0 supB = b.box.Support(negDir);
    if (b.sweep1.DotYXZ(negDir) > 0.0f) supB += b.sweep1;
    if (b.sweep2.DotYXZ(negDir) > 0.0f) supB += b.sweep2;
    return supA - supB;
}
}   // namespace f4m_140921aa0

// @f4 0x140921d20
namespace f4m_140921d20 {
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
Point SweptCapsuleBoxSupportDifference(const SweptCapsule &swept,
                                       const SweptOrientedBox &other,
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
}   // namespace f4m_140921d20

// @f4 0x140921f70
namespace f4m_140921f70 {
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
Point SweptCapsuleConeSupportDifference(const SweptCapsule &swept, const SweptCone &other,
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
}   // namespace f4m_140921f70
