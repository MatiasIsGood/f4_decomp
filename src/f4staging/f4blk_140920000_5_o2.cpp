// src/f4staging/f4blk_140920000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <math.h>

// @f4 0x1409250f0
namespace f4m_1409250f0 {
struct _1409250f0_Vec3 {
    float x, y, z;
};

struct _1409250f0_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x28];
    _1409250f0_Vec3 v1;
    _1409250f0_Vec3 v2;
};

struct _1409250f0_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _1409250f0_Vec3 v1;
};

extern "C" {
void FUN_1408cb980(_1409250f0_Vec3* out, void* obj, const _1409250f0_Vec3* dir);
void FUN_1408cb860(_1409250f0_Vec3* out, void* obj, const _1409250f0_Vec3* dir);
}

static __forceinline _1409250f0_Vec3 _1409250f0_SupA(void* inner, const _1409250f0_Vec3& v1, const _1409250f0_Vec3& v2, const _1409250f0_Vec3& dir) {
    _1409250f0_Vec3 s;
    FUN_1408cb980(&s, inner, &dir);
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

static __forceinline _1409250f0_Vec3 _1409250f0_SupB(void* inner, const _1409250f0_Vec3& v, float dx, float dy, float dz) {
    _1409250f0_Vec3 d = { dx, dy, dz };
    _1409250f0_Vec3 s;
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
_1409250f0_Vec3* GetNestedSupportDiff_1409250f0(_1409250f0_Vec3* out, _1409250f0_A* a, _1409250f0_B* b, const _1409250f0_Vec3* dir) {
    _1409250f0_Vec3 sA = _1409250f0_SupA(a->inner, a->v1, a->v2, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _1409250f0_Vec3 sB = _1409250f0_SupB(b->inner, b->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_1409250f0

// @f4 0x1409252e0
namespace f4m_1409252e0 {
struct _1409252e0_Vec3 {
    float x, y, z;
};

struct _1409252e0_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x28];
    _1409252e0_Vec3 v1;
    _1409252e0_Vec3 v2;
};

struct _1409252e0_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _1409252e0_Vec3 v1;
};

extern "C" {
void FUN_1408cb980(_1409252e0_Vec3* out, void* obj, const _1409252e0_Vec3* dir);
}

static __forceinline _1409252e0_Vec3 _1409252e0_SupA(void* inner, const _1409252e0_Vec3& v1, const _1409252e0_Vec3& v2, const _1409252e0_Vec3& dir) {
    _1409252e0_Vec3 s;
    FUN_1408cb980(&s, inner, &dir);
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

static __forceinline _1409252e0_Vec3 _1409252e0_SupB(void* inner, const _1409252e0_Vec3& v, float dx, float dy, float dz) {
    _1409252e0_Vec3 d = { dx, dy, dz };
    _1409252e0_Vec3 s;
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
_1409252e0_Vec3* GetNestedSupportDiff_1409252e0(_1409252e0_Vec3* out, _1409252e0_A* a, _1409252e0_B* b, const _1409252e0_Vec3* dir) {
    _1409252e0_Vec3 sA = _1409252e0_SupA(a->inner, a->v1, a->v2, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _1409252e0_Vec3 sB = _1409252e0_SupB(b->inner, b->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_1409252e0

// @f4 0x1409254d0
namespace f4m_1409254d0 {
struct _1409254d0_Vec3 {
    float x, y, z;
};

struct _1409254d0_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x28];
    _1409254d0_Vec3 v1;
    _1409254d0_Vec3 v2;
};

struct _1409254d0_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _1409254d0_Vec3 v1;
};

extern "C" {
void FUN_1408cb980(_1409254d0_Vec3* out, void* obj, const _1409254d0_Vec3* dir);
void FUN_1408cbe90(_1409254d0_Vec3* out, void* obj, const _1409254d0_Vec3* dir);
}

static __forceinline _1409254d0_Vec3 _1409254d0_SupA(void* inner, const _1409254d0_Vec3& v1, const _1409254d0_Vec3& v2, const _1409254d0_Vec3& dir) {
    _1409254d0_Vec3 s;
    FUN_1408cb980(&s, inner, &dir);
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

static __forceinline _1409254d0_Vec3 _1409254d0_SupB(void* inner, const _1409254d0_Vec3& v, float dx, float dy, float dz) {
    _1409254d0_Vec3 d = { dx, dy, dz };
    _1409254d0_Vec3 s;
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
_1409254d0_Vec3* GetNestedSupportDiff_1409254d0(_1409254d0_Vec3* out, _1409254d0_A* a, _1409254d0_B* b, const _1409254d0_Vec3* dir) {
    _1409254d0_Vec3 sA = _1409254d0_SupA(a->inner, a->v1, a->v2, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _1409254d0_Vec3 sB = _1409254d0_SupB(b->inner, b->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_1409254d0

// @f4 0x1409256c0
namespace f4m_1409256c0 {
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

// src: PC_PDB_2019 0x1409256c0
template <>
NiPoint3 CalculateSupport<
    SweptShape<SweptShape<Cone> >,
    SweptShape<Point>>(
    const SweptShape<SweptShape<Cone> >& arShape1,
    const SweptShape<Point>& arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1 = CalculateSupport(arShape1, arDirection);
    NiPoint3 support2 = CalculateSupport(arShape2, -arDirection);
    return support1 - support2;
}

}  // namespace CombatMathUtilities
}   // namespace f4m_1409256c0

// @f4 0x140925890
namespace f4m_140925890 {
struct Vec3_140925890 {
    float x;
    float y;
    float z;
    Vec3_140925890() {}
    Vec3_140925890(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_140925890 operator-() const { return Vec3_140925890(-x, -y, -z); }
    Vec3_140925890 operator-(const Vec3_140925890& o) const { return Vec3_140925890(x - o.x, y - o.y, z - o.z); }
    Vec3_140925890 operator+(const Vec3_140925890& o) const { return Vec3_140925890(x + o.x, y + o.y, z + o.z); }
    Vec3_140925890& operator+=(const Vec3_140925890& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_140925890& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_140925890& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_140925890 {
    Vec3_140925890 minPt;
    Vec3_140925890 maxPt;
    Vec3_140925890 Support(const Vec3_140925890& d) const {
        return Vec3_140925890(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_140925890 {
    Vec3_140925890 pt;
    Vec3_140925890 Support(const Vec3_140925890&) const { return pt; }
};

extern Vec3_140925890 FUN_1408cb980(const void* shape, const Vec3_140925890& dir);
struct ShapeA_140925890 {
    uint64_t headerData[1];
    uint64_t baseShape[5];
    Vec3_140925890 sweep1;
    Vec3_140925890 sweep2;
};
struct ShapeB_140925890 {
    uint32_t headerData[1];
    AABB_140925890 box;
    Vec3_140925890 Support(const Vec3_140925890& d) const {
        Vec3_140925890 p = box.Support(d);
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s2) vs aabb(s0))
Vec3_140925890 ComputeSupportDiff_140925890(const ShapeA_140925890& a, const ShapeB_140925890& b, const Vec3_140925890& dir) {
    Vec3_140925890 supA = FUN_1408cb980(a.baseShape, dir);
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    if (a.sweep2.Dot(dir) > 0.0f) supA += a.sweep2;
    Vec3_140925890 negDir = -dir;
    Vec3_140925890 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace f4m_140925890

// @f4 0x140925a10
namespace f4m_140925a10 {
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

class Cone : public ShapeT<Cone> {
    NiPoint3 origin, axis;
    float axisLength, baseRadius, topRadius;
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

extern NiPoint3 FUN_1408cb980(const CombatMathUtilities::Cone& arCone, const NiPoint3& arDirection);

extern NiPoint3 FUN_1408cbc50(const CombatMathUtilities::Box& arBox, const NiPoint3& arDirection);

namespace CombatMathUtilities {
template<>
// src: PC_PDB_2019 0x140925a10
NiPoint3 CalculateSupport(const SweptShape<SweptShape<Cone> >& arShape1, const Box& arShape2, const NiPoint3& arDirection)
{
    NiPoint3 support1;
    {
        NiPoint3 point = FUN_1408cb980(arShape1.shape.shape, arDirection);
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
}   // namespace f4m_140925a10

// @f4 0x140925b90
namespace f4m_140925b90 {
struct _140925b90_Vec3 {
    float x, y, z;
};

struct _140925b90_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x28];
    _140925b90_Vec3 v1;
    _140925b90_Vec3 v2;
};

extern "C" {
void FUN_1408cb980(_140925b90_Vec3* out, void* obj, const _140925b90_Vec3* dir);
void FUN_1408cb860(_140925b90_Vec3* out, void* obj, const _140925b90_Vec3* dir);
}

static __forceinline _140925b90_Vec3 _140925b90_SupA(void* inner, const _140925b90_Vec3& v1, const _140925b90_Vec3& v2, const _140925b90_Vec3& dir) {
    _140925b90_Vec3 s;
    FUN_1408cb980(&s, inner, &dir);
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
_140925b90_Vec3* SupportDiff_140925b90(_140925b90_Vec3* out, _140925b90_A* a, void* b, const _140925b90_Vec3* dir) {
    _140925b90_Vec3 sA = _140925b90_SupA(a->inner, a->v1, a->v2, *dir);
    _140925b90_Vec3 sB;
    {
        _140925b90_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        FUN_1408cb860(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140925b90

// @f4 0x140925d10
namespace f4m_140925d10 {
struct _140925d10_Vec3 {
    float x, y, z;
};

struct _140925d10_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x28];
    _140925d10_Vec3 v1;
    _140925d10_Vec3 v2;
};

extern "C" {
void FUN_1408cb980(_140925d10_Vec3* out, void* obj, const _140925d10_Vec3* dir);
}

static __forceinline _140925d10_Vec3 _140925d10_SupA(void* inner, const _140925d10_Vec3& v1, const _140925d10_Vec3& v2, const _140925d10_Vec3& dir) {
    _140925d10_Vec3 s;
    FUN_1408cb980(&s, inner, &dir);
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
_140925d10_Vec3* SupportDiff_140925d10(_140925d10_Vec3* out, _140925d10_A* a, void* b, const _140925d10_Vec3* dir) {
    _140925d10_Vec3 sA = _140925d10_SupA(a->inner, a->v1, a->v2, *dir);
    _140925d10_Vec3 sB;
    {
        _140925d10_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        FUN_1408cb980(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140925d10

// @f4 0x140925e90
namespace f4m_140925e90 {
struct _140925e90_Vec3 {
    float x, y, z;
};

struct _140925e90_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x28];
    _140925e90_Vec3 v1;
    _140925e90_Vec3 v2;
};

extern "C" {
void FUN_1408cb980(_140925e90_Vec3* out, void* obj, const _140925e90_Vec3* dir);
void FUN_1408cbe90(_140925e90_Vec3* out, void* obj, const _140925e90_Vec3* dir);
}

static __forceinline _140925e90_Vec3 _140925e90_SupA(void* inner, const _140925e90_Vec3& v1, const _140925e90_Vec3& v2, const _140925e90_Vec3& dir) {
    _140925e90_Vec3 s;
    FUN_1408cb980(&s, inner, &dir);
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
_140925e90_Vec3* SupportDiff_140925e90(_140925e90_Vec3* out, _140925e90_A* a, void* b, const _140925e90_Vec3* dir) {
    _140925e90_Vec3 sA = _140925e90_SupA(a->inner, a->v1, a->v2, *dir);
    _140925e90_Vec3 sB;
    {
        _140925e90_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        FUN_1408cbe90(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140925e90
