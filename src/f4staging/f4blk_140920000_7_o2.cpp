// src/f4staging/f4blk_140920000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <math.h>

// @f4 0x140927130
namespace f4m_140927130 {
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

struct SweptBox {
  unsigned shapeData[2];
  Point minimum, maximum, sweep;
};
Point FUN_140927130(const SweptPlane &swept, const SweptBox &box,
                    const Point &direction) {
  Point first = FUN_1408cbe90(swept.plane, direction);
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
}   // namespace f4m_140927130

// @f4 0x140927360
namespace f4m_140927360 {
struct _140927360_Vec3 {
    float x, y, z;
};

struct _140927360_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    _140927360_Vec3 v1;
    _140927360_Vec3 v2;
};

struct _140927360_B {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _140927360_Vec3 v1;
};

extern "C" {
void FUN_1408cbe90(_140927360_Vec3* out, void* obj, const _140927360_Vec3* dir);
void FUN_1408cbc50(_140927360_Vec3* out, void* obj, const _140927360_Vec3* dir);
}

static __forceinline _140927360_Vec3 _140927360_SupA(void* inner, const _140927360_Vec3& v1, const _140927360_Vec3& v2, const _140927360_Vec3& dir) {
    _140927360_Vec3 s;
    FUN_1408cbe90(&s, inner, &dir);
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

static __forceinline _140927360_Vec3 _140927360_SupB(void* inner, const _140927360_Vec3& v, float dx, float dy, float dz) {
    _140927360_Vec3 d = { dx, dy, dz };
    _140927360_Vec3 s;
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
_140927360_Vec3* GetNestedSupportDiff_140927360(_140927360_Vec3* out, _140927360_A* a, _140927360_B* b, const _140927360_Vec3* dir) {
    _140927360_Vec3 sA = _140927360_SupA(a->inner, a->v1, a->v2, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140927360_Vec3 sB = _140927360_SupB(b->inner, b->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140927360

// @f4 0x140927550
namespace f4m_140927550 {
struct _140927550_Vec3 {
    float x, y, z;
};

struct _140927550_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    _140927550_Vec3 v1;
    _140927550_Vec3 v2;
};

struct _140927550_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _140927550_Vec3 v1;
};

extern "C" {
void FUN_1408cbe90(_140927550_Vec3* out, void* obj, const _140927550_Vec3* dir);
void FUN_1408cb860(_140927550_Vec3* out, void* obj, const _140927550_Vec3* dir);
}

static __forceinline _140927550_Vec3 _140927550_SupA(void* inner, const _140927550_Vec3& v1, const _140927550_Vec3& v2, const _140927550_Vec3& dir) {
    _140927550_Vec3 s;
    FUN_1408cbe90(&s, inner, &dir);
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

static __forceinline _140927550_Vec3 _140927550_SupB(void* inner, const _140927550_Vec3& v, float dx, float dy, float dz) {
    _140927550_Vec3 d = { dx, dy, dz };
    _140927550_Vec3 s;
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
_140927550_Vec3* GetNestedSupportDiff_140927550(_140927550_Vec3* out, _140927550_A* a, _140927550_B* b, const _140927550_Vec3* dir) {
    _140927550_Vec3 sA = _140927550_SupA(a->inner, a->v1, a->v2, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140927550_Vec3 sB = _140927550_SupB(b->inner, b->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140927550

// @f4 0x140927740
namespace f4m_140927740 {
struct _140927740_Vec3 {
    float x, y, z;
};

struct _140927740_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    _140927740_Vec3 v1;
    _140927740_Vec3 v2;
};

struct _140927740_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _140927740_Vec3 v1;
};

extern "C" {
void FUN_1408cbe90(_140927740_Vec3* out, void* obj, const _140927740_Vec3* dir);
void FUN_1408cb980(_140927740_Vec3* out, void* obj, const _140927740_Vec3* dir);
}

static __forceinline _140927740_Vec3 _140927740_SupA(void* inner, const _140927740_Vec3& v1, const _140927740_Vec3& v2, const _140927740_Vec3& dir) {
    _140927740_Vec3 s;
    FUN_1408cbe90(&s, inner, &dir);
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

static __forceinline _140927740_Vec3 _140927740_SupB(void* inner, const _140927740_Vec3& v, float dx, float dy, float dz) {
    _140927740_Vec3 d = { dx, dy, dz };
    _140927740_Vec3 s;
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
_140927740_Vec3* GetNestedSupportDiff_140927740(_140927740_Vec3* out, _140927740_A* a, _140927740_B* b, const _140927740_Vec3* dir) {
    _140927740_Vec3 sA = _140927740_SupA(a->inner, a->v1, a->v2, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140927740_Vec3 sB = _140927740_SupB(b->inner, b->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140927740

// @f4 0x140927930
namespace f4m_140927930 {
struct _140927930_Vec3 {
    float x, y, z;
};

struct _140927930_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    _140927930_Vec3 v1;
    _140927930_Vec3 v2;
};

struct _140927930_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _140927930_Vec3 v1;
};

extern "C" {
void FUN_1408cbe90(_140927930_Vec3* out, void* obj, const _140927930_Vec3* dir);
}

static __forceinline _140927930_Vec3 _140927930_SupA(void* inner, const _140927930_Vec3& v1, const _140927930_Vec3& v2, const _140927930_Vec3& dir) {
    _140927930_Vec3 s;
    FUN_1408cbe90(&s, inner, &dir);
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

static __forceinline _140927930_Vec3 _140927930_SupB(void* inner, const _140927930_Vec3& v, float dx, float dy, float dz) {
    _140927930_Vec3 d = { dx, dy, dz };
    _140927930_Vec3 s;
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
_140927930_Vec3* GetNestedSupportDiff_140927930(_140927930_Vec3* out, _140927930_A* a, _140927930_B* b, const _140927930_Vec3* dir) {
    _140927930_Vec3 sA = _140927930_SupA(a->inner, a->v1, a->v2, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140927930_Vec3 sB = _140927930_SupB(b->inner, b->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140927930

// @f4 0x140927b20
namespace f4m_140927b20 {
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

// src: PC_PDB_2019 0x140927b20
template <>
NiPoint3 CalculateSupport<
    SweptShape<SweptShape<HalfSpace> >,
    SweptShape<Point>>(
    const SweptShape<SweptShape<HalfSpace> >& arShape1,
    const SweptShape<Point>& arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1 = CalculateSupport(arShape1, arDirection);
    NiPoint3 support2 = CalculateSupport(arShape2, -arDirection);
    return support1 - support2;
}

}  // namespace CombatMathUtilities
}   // namespace f4m_140927b20

// @f4 0x140927cf0
namespace f4m_140927cf0 {
struct Vec3_140927cf0 {
    float x;
    float y;
    float z;
    Vec3_140927cf0() {}
    Vec3_140927cf0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_140927cf0 operator-() const { return Vec3_140927cf0(-x, -y, -z); }
    Vec3_140927cf0 operator-(const Vec3_140927cf0& o) const { return Vec3_140927cf0(x - o.x, y - o.y, z - o.z); }
    Vec3_140927cf0 operator+(const Vec3_140927cf0& o) const { return Vec3_140927cf0(x + o.x, y + o.y, z + o.z); }
    Vec3_140927cf0& operator+=(const Vec3_140927cf0& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_140927cf0& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_140927cf0& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_140927cf0 {
    Vec3_140927cf0 minPt;
    Vec3_140927cf0 maxPt;
    Vec3_140927cf0 Support(const Vec3_140927cf0& d) const {
        return Vec3_140927cf0(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_140927cf0 {
    Vec3_140927cf0 pt;
    Vec3_140927cf0 Support(const Vec3_140927cf0&) const { return pt; }
};

extern Vec3_140927cf0 FUN_1408cbe90(const void* shape, const Vec3_140927cf0& dir);
struct ShapeA_140927cf0 {
    uint64_t headerData[1];
    uint64_t baseShape[4];
    Vec3_140927cf0 sweep1;
    Vec3_140927cf0 sweep2;
};
struct ShapeB_140927cf0 {
    uint32_t headerData[1];
    AABB_140927cf0 box;
    Vec3_140927cf0 Support(const Vec3_140927cf0& d) const {
        Vec3_140927cf0 p = box.Support(d);
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s2) vs aabb(s0))
Vec3_140927cf0 ComputeSupportDiff_140927cf0(const ShapeA_140927cf0& a, const ShapeB_140927cf0& b, const Vec3_140927cf0& dir) {
    Vec3_140927cf0 supA = FUN_1408cbe90(a.baseShape, dir);
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    if (a.sweep2.Dot(dir) > 0.0f) supA += a.sweep2;
    Vec3_140927cf0 negDir = -dir;
    Vec3_140927cf0 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace f4m_140927cf0

// @f4 0x140927e70
namespace f4m_140927e70 {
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

class HalfSpace : public ShapeT<HalfSpace> {
    NiPoint3 normal;
    float planeConstant;
    NiPoint3 Point;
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

extern NiPoint3 FUN_1408cbe90(const CombatMathUtilities::HalfSpace& arHalfSpace, const NiPoint3& arDirection);

extern NiPoint3 FUN_1408cbc50(const CombatMathUtilities::Box& arBox, const NiPoint3& arDirection);

namespace CombatMathUtilities {
template<>
// src: PC_PDB_2019 0x140927e70
NiPoint3 CalculateSupport(const SweptShape<SweptShape<HalfSpace> >& arShape1, const Box& arShape2, const NiPoint3& arDirection)
{
    NiPoint3 support1;
    {
        NiPoint3 point = FUN_1408cbe90(arShape1.shape.shape, arDirection);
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
}   // namespace f4m_140927e70

// @f4 0x140927ff0
namespace f4m_140927ff0 {
struct _140927ff0_Vec3 {
    float x, y, z;
};

struct _140927ff0_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    _140927ff0_Vec3 v1;
    _140927ff0_Vec3 v2;
};

extern "C" {
void FUN_1408cbe90(_140927ff0_Vec3* out, void* obj, const _140927ff0_Vec3* dir);
void FUN_1408cb860(_140927ff0_Vec3* out, void* obj, const _140927ff0_Vec3* dir);
}

static __forceinline _140927ff0_Vec3 _140927ff0_SupA(void* inner, const _140927ff0_Vec3& v1, const _140927ff0_Vec3& v2, const _140927ff0_Vec3& dir) {
    _140927ff0_Vec3 s;
    FUN_1408cbe90(&s, inner, &dir);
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
_140927ff0_Vec3* SupportDiff_140927ff0(_140927ff0_Vec3* out, _140927ff0_A* a, void* b, const _140927ff0_Vec3* dir) {
    _140927ff0_Vec3 sA = _140927ff0_SupA(a->inner, a->v1, a->v2, *dir);
    _140927ff0_Vec3 sB;
    {
        _140927ff0_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        FUN_1408cb860(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140927ff0
