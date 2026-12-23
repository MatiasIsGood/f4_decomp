// src/f4staging/f4blk_140920000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <math.h>

// @f4 0x140923070
namespace f4m_140923070 {
struct _140923070_Vec3 {
    float x, y, z;
};

struct _140923070_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    _140923070_Vec3 v1;
    _140923070_Vec3 v2;
};

struct _140923070_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _140923070_Vec3 v1;
};

extern "C" {
void FUN_1408cb860(_140923070_Vec3* out, void* obj, const _140923070_Vec3* dir);
void FUN_1408cbe90(_140923070_Vec3* out, void* obj, const _140923070_Vec3* dir);
}

static __forceinline _140923070_Vec3 _140923070_SupA(void* inner, const _140923070_Vec3& v1, const _140923070_Vec3& v2, const _140923070_Vec3& dir) {
    _140923070_Vec3 s;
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

static __forceinline _140923070_Vec3 _140923070_SupB(void* inner, const _140923070_Vec3& v, float dx, float dy, float dz) {
    _140923070_Vec3 d = { dx, dy, dz };
    _140923070_Vec3 s;
    FUN_1408cbe90(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_140923070_Vec3* GetNestedSupportDiff_140923070(_140923070_Vec3* out, _140923070_A* a, _140923070_B* b, const _140923070_Vec3* dir) {
    _140923070_Vec3 sA = _140923070_SupA(a->inner, a->v1, a->v2, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140923070_Vec3 sB = _140923070_SupB(b->inner, b->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140923070

// @f4 0x140923260
namespace f4m_140923260 {
class __declspec(align(16)) NiMatrix3 {
public:
    float entry[3][4];
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }
    NiPoint3 operator+(const NiPoint3& rhs) const {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    NiPoint3& operator+=(const NiPoint3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
    NiPoint3 operator*(float s) const {
        return NiPoint3(x * s, y * s, z * s);
    }
    float Dot(const NiPoint3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
    float Unitize() {
        float len = sqrtf(x * x + y * y + z * z);
        if (len > 1e-6f) {
            float inv = 1.0f / len;
            x *= inv;
            y *= inv;
            z *= inv;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
        return len;
    }
};

namespace CombatMathUtilities {

template <class Derived>
class ShapeT {
public:
    uint32_t typeTag;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    NiPoint3 P1;
    NiPoint3 P2;
    float fRadius;
    float fLength;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;
};

NiPoint3 CalculateSupport(const Box& arBox, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Capsule& arCapsule, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Cone& arCone, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const HalfSpace& arHalfSpace, const NiPoint3& arDirection);

__forceinline NiPoint3 GetPointSupport(const Point& arPoint) {
    return arPoint.Position;
}

__forceinline NiPoint3 CalculateSupport(const Sphere& arSphere, const NiPoint3& arDirection) {
    NiPoint3 dir = arDirection;
    dir.Unitize();
    return arSphere.Center + dir * arSphere.fRadius;
}

__forceinline NiPoint3 CalculateSupport(const AABB& arAABB, const NiPoint3& arDirection) {
    return NiPoint3(
        (arDirection.x > 0.0f) ? arAABB.Max.x : arAABB.Min.x,
        (arDirection.y > 0.0f) ? arAABB.Max.y : arAABB.Min.y,
        (arDirection.z > 0.0f) ? arAABB.Max.z : arAABB.Min.z);
}

__forceinline NiPoint3 CalculateSupport(const SweptShape<Point>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = GetPointSupport(arSweptShape.mShape);
    if (arDirection.Dot(arSweptShape.Translation) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class T>
__forceinline NiPoint3 CalculateSupport(const SweptShape<T>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = CalculateSupport(arSweptShape.mShape, arDirection);
    if (arDirection.Dot(arSweptShape.Translation) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class S1, class S2>
NiPoint3 CalculateSupport(const S1& arShape1, const S2& arShape2, const NiPoint3& arDirection);

// src: PC_PDB_2019 0x140923260
template <>
NiPoint3 CalculateSupport<
    SweptShape<SweptShape<Capsule> >,
    SweptShape<Point>>(
    const SweptShape<SweptShape<Capsule> >& arShape1,
    const SweptShape<Point>& arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1 = CalculateSupport(arShape1, arDirection);
    NiPoint3 support2 = CalculateSupport(arShape2, -arDirection);
    return support1 - support2;
}

}  // namespace CombatMathUtilities
}   // namespace f4m_140923260

// @f4 0x140923430
namespace f4m_140923430 {
struct Vec3_140923430 {
    float x;
    float y;
    float z;
    Vec3_140923430() {}
    Vec3_140923430(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_140923430 operator-() const { return Vec3_140923430(-x, -y, -z); }
    Vec3_140923430 operator-(const Vec3_140923430& o) const { return Vec3_140923430(x - o.x, y - o.y, z - o.z); }
    Vec3_140923430 operator+(const Vec3_140923430& o) const { return Vec3_140923430(x + o.x, y + o.y, z + o.z); }
    Vec3_140923430& operator+=(const Vec3_140923430& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_140923430& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_140923430& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_140923430 {
    Vec3_140923430 minPt;
    Vec3_140923430 maxPt;
    Vec3_140923430 Support(const Vec3_140923430& d) const {
        return Vec3_140923430(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_140923430 {
    Vec3_140923430 pt;
    Vec3_140923430 Support(const Vec3_140923430&) const { return pt; }
};

extern Vec3_140923430 FUN_1408cb860(const void* shape, const Vec3_140923430& dir);
struct ShapeA_140923430 {
    uint64_t headerData[1];
    uint32_t baseShape[9];
    Vec3_140923430 sweep1;
    Vec3_140923430 sweep2;
};
struct ShapeB_140923430 {
    uint32_t headerData[1];
    AABB_140923430 box;
    Vec3_140923430 Support(const Vec3_140923430& d) const {
        Vec3_140923430 p = box.Support(d);
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s2) vs aabb(s0))
Vec3_140923430 ComputeSupportDiff_140923430(const ShapeA_140923430& a, const ShapeB_140923430& b, const Vec3_140923430& dir) {
    Vec3_140923430 supA = FUN_1408cb860(a.baseShape, dir);
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    if (a.sweep2.Dot(dir) > 0.0f) supA += a.sweep2;
    Vec3_140923430 negDir = -dir;
    Vec3_140923430 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace f4m_140923430

// @f4 0x1409235b0
namespace f4m_1409235b0 {
class NiPoint3 {
public:
  float x, y, z;

  NiPoint3() {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const NiPoint3 &v) const {
    return x * v.x + y * v.y + z * v.z;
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

class Capsule : public ShapeT<Capsule> {
    NiPoint3 origin, axis;
    float lengthSquared, radius;
};

template<class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T shape;
    NiPoint3 sweep;
};

class Box;

template<class A, class B>
NiPoint3 CalculateSupport(const A&, const B&, const NiPoint3&);
}

extern NiPoint3 FUN_1408cb860(const CombatMathUtilities::Capsule& arCapsule, const NiPoint3& arDirection);

extern NiPoint3 FUN_1408cbc50(const CombatMathUtilities::Box& arBox, const NiPoint3& arDirection);

namespace CombatMathUtilities {
template<>
// src: PC_PDB_2019 0x1409235b0
NiPoint3 CalculateSupport(const SweptShape<SweptShape<Capsule> >& arShape1, const Box& arShape2, const NiPoint3& arDirection)
{
    NiPoint3 support1;
    {
        NiPoint3 point = FUN_1408cb860(arShape1.shape.shape, arDirection);
        if (arShape1.shape.sweep.dot(arDirection) > 0.0f)
            point += arShape1.shape.sweep;
        if (arShape1.sweep.dot(arDirection) > 0.0f)
            point += arShape1.sweep;
        support1 = point;
    }
    NiPoint3 support2 = FUN_1408cbc50(arShape2, NiPoint3(-arDirection.x, -arDirection.y, -arDirection.z));
    return support1 - support2;
}
}
}   // namespace f4m_1409235b0

// @f4 0x140923730
namespace f4m_140923730 {
struct _140923730_Vec3 {
    float x, y, z;
};

struct _140923730_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    _140923730_Vec3 v1;
    _140923730_Vec3 v2;
};

extern "C" {
void FUN_1408cb860(_140923730_Vec3* out, void* obj, const _140923730_Vec3* dir);
}

static __forceinline _140923730_Vec3 _140923730_SupA(void* inner, const _140923730_Vec3& v1, const _140923730_Vec3& v2, const _140923730_Vec3& dir) {
    _140923730_Vec3 s;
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

// Returns support vertex difference between two-extent translated shape A and shape B.
// src: reasoned name
_140923730_Vec3* SupportDiff_140923730(_140923730_Vec3* out, _140923730_A* a, void* b, const _140923730_Vec3* dir) {
    _140923730_Vec3 sA = _140923730_SupA(a->inner, a->v1, a->v2, *dir);
    _140923730_Vec3 sB;
    {
        _140923730_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        FUN_1408cb860(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140923730

// @f4 0x1409238b0
namespace f4m_1409238b0 {
struct _1409238b0_Vec3 {
    float x, y, z;
};

struct _1409238b0_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    _1409238b0_Vec3 v1;
    _1409238b0_Vec3 v2;
};

extern "C" {
void FUN_1408cb860(_1409238b0_Vec3* out, void* obj, const _1409238b0_Vec3* dir);
void FUN_1408cb980(_1409238b0_Vec3* out, void* obj, const _1409238b0_Vec3* dir);
}

static __forceinline _1409238b0_Vec3 _1409238b0_SupA(void* inner, const _1409238b0_Vec3& v1, const _1409238b0_Vec3& v2, const _1409238b0_Vec3& dir) {
    _1409238b0_Vec3 s;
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

// Returns support vertex difference between two-extent translated shape A and shape B.
// src: reasoned name
_1409238b0_Vec3* SupportDiff_1409238b0(_1409238b0_Vec3* out, _1409238b0_A* a, void* b, const _1409238b0_Vec3* dir) {
    _1409238b0_Vec3 sA = _1409238b0_SupA(a->inner, a->v1, a->v2, *dir);
    _1409238b0_Vec3 sB;
    {
        _1409238b0_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        FUN_1408cb980(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_1409238b0

// @f4 0x140923a30
namespace f4m_140923a30 {
struct _140923a30_Vec3 {
    float x, y, z;
};

struct _140923a30_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    _140923a30_Vec3 v1;
    _140923a30_Vec3 v2;
};

extern "C" {
void FUN_1408cb860(_140923a30_Vec3* out, void* obj, const _140923a30_Vec3* dir);
void FUN_1408cbe90(_140923a30_Vec3* out, void* obj, const _140923a30_Vec3* dir);
}

static __forceinline _140923a30_Vec3 _140923a30_SupA(void* inner, const _140923a30_Vec3& v1, const _140923a30_Vec3& v2, const _140923a30_Vec3& dir) {
    _140923a30_Vec3 s;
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

// Returns support vertex difference between two-extent translated shape A and shape B.
// src: reasoned name
_140923a30_Vec3* SupportDiff_140923a30(_140923a30_Vec3* out, _140923a30_A* a, void* b, const _140923a30_Vec3* dir) {
    _140923a30_Vec3 sA = _140923a30_SupA(a->inner, a->v1, a->v2, *dir);
    _140923a30_Vec3 sB;
    {
        _140923a30_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        FUN_1408cbe90(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140923a30

// @f4 0x140923bb0
namespace f4m_140923bb0 {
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

class Capsule : public ShapeT<Capsule> {
    NiPoint3 origin, axis;
    float lengthSquared, radius;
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

extern NiPoint3 FUN_1408cb860(const CombatMathUtilities::Capsule& arCapsule, const NiPoint3& arDirection);

namespace CombatMathUtilities {
template<>
// src: PC_PDB_2019 0x140923bb0
NiPoint3 CalculateSupport(const SweptShape<SweptShape<Capsule> >& arShape1, const Point& arShape2, const NiPoint3& arDirection)
{
    NiPoint3 support1 = FUN_1408cb860(arShape1.shape.shape, arDirection);
    if (arShape1.shape.sweep.dot(arDirection) > 0.0f)
        support1 += arShape1.shape.sweep;
    if (arShape1.sweep.dot(arDirection) > 0.0f)
        support1 += arShape1.sweep;
    return support1 - arShape2.point;
}
}
}   // namespace f4m_140923bb0

// @f4 0x140923cc0
namespace f4m_140923cc0 {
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

Point FUN_140923cc0(const SweptCone &swept, const SweptCone &other,
                    const Point &direction) {
  Point first;
  {
    Point supportPoint = FUN_1408cb980(swept.cone, direction);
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
}   // namespace f4m_140923cc0

// @f4 0x140923f00
namespace f4m_140923f00 {
struct SupportVector {
  float x, y, z;

  SupportVector(float x, float y, float z) : x(x), y(y), z(z) {}
  float dot(const SupportVector &v) const {
    return x * v.x + y * v.y + z * v.z;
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
  unsigned shapeData[2];
  TruncatedCone cone;
  SupportVector edges[2];
};

extern SupportVector FUN_1408cb980(const TruncatedCone &cone,
                                   const SupportVector &direction);

struct SweptBounds {
  SupportVector normal, minimum, maximum, edge[2];
};

SupportVector FUN_140923f00(const SweptCone &swept, const SweptBounds &bounds,
                            const SupportVector &direction) {
  SupportVector left = FUN_1408cb980(swept.cone, direction);
  if (swept.edges[0].dot(direction) > 0.0f)
    left += swept.edges[0];
  if (swept.edges[1].dot(direction) > 0.0f)
    left += swept.edges[1];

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
}   // namespace f4m_140923f00
