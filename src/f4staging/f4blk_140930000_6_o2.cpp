// src/f4staging/f4blk_140930000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <math.h>

// @f4 0x140936040
namespace f4m_140936040 {
struct _140936040_Vec3 {
    float x, y, z;
};

struct _140936040_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _140936040_Vec3 ext;
};

extern "C" {
void FUN_1408cbe90(_140936040_Vec3* out, void* obj, const _140936040_Vec3* dir);
void FUN_1408cb860(_140936040_Vec3* out, void* obj, const _140936040_Vec3* dir);
}

static inline _140936040_Vec3 _140936040_SupA(void* inner, const _140936040_Vec3& v, const _140936040_Vec3& dir) {
    _140936040_Vec3 s;
    FUN_1408cbe90(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
_140936040_Vec3* FUN_140936040(_140936040_Vec3* out, _140936040_A* a, void* b, const _140936040_Vec3* dir) {
    _140936040_Vec3 sA = _140936040_SupA(a->inner, a->ext, *dir);
    _140936040_Vec3 sB;
    {
        _140936040_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        FUN_1408cb860(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140936040

// @f4 0x140936170
namespace f4m_140936170 {
struct _140936170_Vec3 {
    float x, y, z;
};

struct _140936170_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _140936170_Vec3 ext;
};

extern "C" {
void FUN_1408cbe90(_140936170_Vec3* out, void* obj, const _140936170_Vec3* dir);
void FUN_1408cb980(_140936170_Vec3* out, void* obj, const _140936170_Vec3* dir);
}

static inline _140936170_Vec3 _140936170_SupA(void* inner, const _140936170_Vec3& v, const _140936170_Vec3& dir) {
    _140936170_Vec3 s;
    FUN_1408cbe90(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
_140936170_Vec3* FUN_140936170(_140936170_Vec3* out, _140936170_A* a, void* b, const _140936170_Vec3* dir) {
    _140936170_Vec3 sA = _140936170_SupA(a->inner, a->ext, *dir);
    _140936170_Vec3 sB;
    {
        _140936170_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        FUN_1408cb980(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140936170

// @f4 0x1409362a0
namespace f4m_1409362a0 {
struct _1409362a0_Vec3 {
    float x, y, z;
};

struct _1409362a0_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _1409362a0_Vec3 ext;
};

extern "C" {
void FUN_1408cbe90(_1409362a0_Vec3* out, void* obj, const _1409362a0_Vec3* dir);
void FUN_1408cbe90(_1409362a0_Vec3* out, void* obj, const _1409362a0_Vec3* dir);
}

static inline _1409362a0_Vec3 _1409362a0_SupA(void* inner, const _1409362a0_Vec3& v, const _1409362a0_Vec3& dir) {
    _1409362a0_Vec3 s;
    FUN_1408cbe90(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
_1409362a0_Vec3* FUN_1409362a0(_1409362a0_Vec3* out, _1409362a0_A* a, void* b, const _1409362a0_Vec3* dir) {
    _1409362a0_Vec3 sA = _1409362a0_SupA(a->inner, a->ext, *dir);
    _1409362a0_Vec3 sB;
    {
        _1409362a0_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        FUN_1408cbe90(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_1409362a0

// @f4 0x1409363d0
namespace f4m_1409363d0 {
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

class Plane {
    NiPoint3 Normal;
    float fPosition;
};

class HalfSpace : public ShapeT<HalfSpace> {
    Plane m_Plane;
    NiPoint3 Point;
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

extern NiPoint3 FUN_1408cbe90(const CombatMathUtilities::HalfSpace& arHalfSpace, const NiPoint3& arDirection);

namespace CombatMathUtilities {
template<>
// src: PC_PDB_2019 0x1409363d0
NiPoint3 CalculateSupport(const SweptShape<HalfSpace>& arShape1, const Point& arShape2, const NiPoint3& arDirection)
{
    NiPoint3 support1 = FUN_1408cbe90(arShape1.shape, arDirection);
    if (arShape1.sweep.dot(arDirection) > 0.0f)
        support1 += arShape1.sweep;
    return support1 - arShape2.point;
}
}
}   // namespace f4m_1409363d0

// @f4 0x140936490
namespace f4m_140936490 {
// src: reasoned name. Three floats.
struct Float3 {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

// src: reasoned name. A shape with a part at +4 and a direction at +0x24.
struct DirectedShape24 {
    uint32_t unk00;      // 00
    char part[0x20];     // 04
    Float3 direction;    // 24
};

Float3* FUN_14093f4e0(Float3* result, void* part, const Float3* along);  // the part's extreme point along the vector

// src: reasoned name (one instance of a template). The shape's extreme point along the vector: the part's own, moved
// by the direction when the direction points along the vector.
Float3* FUN_140936490(Float3* result, void* object, const Float3* along)
{
    DirectedShape24* shape = static_cast<DirectedShape24*>(object);
    FUN_14093f4e0(result, shape->part, along);
    if (shape->direction.x * along->x + shape->direction.y * along->y + shape->direction.z * along->z > 0.0f) {
        result->x += shape->direction.x;
        result->y += shape->direction.y;
        result->z += shape->direction.z;
    }
    return result;
}
}   // namespace f4m_140936490

// @f4 0x140936520
namespace f4m_140936520 {
struct Vec3_140936520 {
    float x;
    float y;
    float z;
    Vec3_140936520() {}
    Vec3_140936520(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_140936520 operator-() const { return Vec3_140936520(-x, -y, -z); }
    Vec3_140936520 operator-(const Vec3_140936520& o) const { return Vec3_140936520(x - o.x, y - o.y, z - o.z); }
    Vec3_140936520 operator+(const Vec3_140936520& o) const { return Vec3_140936520(x + o.x, y + o.y, z + o.z); }
    Vec3_140936520& operator+=(const Vec3_140936520& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_140936520& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_140936520& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_140936520 {
    Vec3_140936520 minPt;
    Vec3_140936520 maxPt;
    Vec3_140936520 Support(const Vec3_140936520& d) const {
        return Vec3_140936520(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_140936520 {
    Vec3_140936520 pt;
    Vec3_140936520 Support(const Vec3_140936520&) const { return pt; }
};

struct ShapeA_140936520 {
    uint64_t headerData[1];
    Vec3_140936520 pt;
    Vec3_140936520 sweep1;
};
struct ShapeB_140936520 {
    uint64_t headerData[1];
    Point_140936520 base;
    Vec3_140936520 sweep1;
    Vec3_140936520 Support(const Vec3_140936520& d) const {
        Vec3_140936520 p = base.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for point(s1) vs point(s1))
Vec3_140936520 ComputeSupportDiff_140936520(const ShapeA_140936520& a, const ShapeB_140936520& b, const Vec3_140936520& dir) {
    Vec3_140936520 supA = a.pt;
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3_140936520 negDir = -dir;
    Vec3_140936520 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace f4m_140936520

// @f4 0x140936670
namespace f4m_140936670 {
class NiMatrix3 {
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
    NiPoint3 Axis;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
    float fRadius;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
    float fRadius;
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

__forceinline NiPoint3 CalculateSupport(const SweptShape<Point>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = arSweptShape.mShape.Position;
    if (arSweptShape.Translation.Dot(arDirection) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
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

template <class T>
__forceinline NiPoint3 CalculateSupport(const SweptShape<T>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = CalculateSupport(arSweptShape.mShape, arDirection);
    if (arSweptShape.Translation.Dot(arDirection) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class S1, class S2>
NiPoint3 CalculateSupport(const S1& arShape1, const S2& arShape2, const NiPoint3& arDirection);

// src: PC_PDB_2019 0x140936670
template <>
NiPoint3 CalculateSupport<
    SweptShape<Point>,
    SweptShape<SweptShape<AABB> >>(
    const SweptShape<Point>& arShape1,
    const SweptShape<SweptShape<AABB> >& arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1 = CalculateSupport(arShape1, arDirection);
    NiPoint3 support2 = CalculateSupport(arShape2, -arDirection);
    return support1 - support2;
}

}  // namespace CombatMathUtilities
}   // namespace f4m_140936670

// @f4 0x140936870
namespace f4m_140936870 {
struct _140936870_Vec3 {
    float x, y, z;
};

struct _140936870_A {
    uint8_t pad00[0x8];
    _140936870_Vec3 c08;
    _140936870_Vec3 v1;
};

struct _140936870_B {
    uint8_t pad00[0x20];
    uint8_t inner[0x60];
    _140936870_Vec3 v1;
    uint8_t pad_bv[0x4];
    _140936870_Vec3 v2;
};

extern "C" void FUN_1408cbc50(_140936870_Vec3* out, void* obj, const _140936870_Vec3* dir);

static __forceinline _140936870_Vec3 _140936870_SupA(const _140936870_Vec3& c08, const _140936870_Vec3& v1, const _140936870_Vec3& dir) {
    _140936870_Vec3 s = c08;
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    return s;
}

static __forceinline _140936870_Vec3 _140936870_SupB(void* inner, const _140936870_Vec3& v1, const _140936870_Vec3& v2, float dx, float dy, float dz) {
    _140936870_Vec3 d = { dx, dy, dz };
    _140936870_Vec3 s;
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

// Returns support vertex difference between box A and nested two-extent shape B.
// src: reasoned name
_140936870_Vec3* SupportDiff_140936870(_140936870_Vec3* out, const _140936870_A* a, _140936870_B* b, const _140936870_Vec3* dir) {
    _140936870_Vec3 sA = _140936870_SupA(a->c08, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140936870_Vec3 sB = _140936870_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140936870

// @f4 0x140936a60
namespace f4m_140936a60 {
struct _140936a60_Vec3 {
    float x, y, z;
};

struct _140936a60_A {
    uint8_t pad00[0x8];
    _140936a60_Vec3 c08;
    _140936a60_Vec3 v1;
};

struct _140936a60_B {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    _140936a60_Vec3 v1;
    _140936a60_Vec3 v2;
};

extern "C" void FUN_1408cb860(_140936a60_Vec3* out, void* obj, const _140936a60_Vec3* dir);

static __forceinline _140936a60_Vec3 _140936a60_SupA(const _140936a60_Vec3& c08, const _140936a60_Vec3& v1, const _140936a60_Vec3& dir) {
    _140936a60_Vec3 s = c08;
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    return s;
}

static __forceinline _140936a60_Vec3 _140936a60_SupB(void* inner, const _140936a60_Vec3& v1, const _140936a60_Vec3& v2, float dx, float dy, float dz) {
    _140936a60_Vec3 d = { dx, dy, dz };
    _140936a60_Vec3 s;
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

// Returns support vertex difference between box A and nested two-extent shape B.
// src: reasoned name
_140936a60_Vec3* SupportDiff_140936a60(_140936a60_Vec3* out, const _140936a60_A* a, _140936a60_B* b, const _140936a60_Vec3* dir) {
    _140936a60_Vec3 sA = _140936a60_SupA(a->c08, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140936a60_Vec3 sB = _140936a60_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140936a60

// @f4 0x140936c30
namespace f4m_140936c30 {
struct _140936c30_Vec3 {
    float x, y, z;
};

struct _140936c30_A {
    uint8_t pad00[0x8];
    _140936c30_Vec3 c08;
    _140936c30_Vec3 v1;
};

struct _140936c30_B {
    uint8_t pad00[0x8];
    uint8_t inner[0x28];
    _140936c30_Vec3 v1;
    _140936c30_Vec3 v2;
};

extern "C" void FUN_1408cb980(_140936c30_Vec3* out, void* obj, const _140936c30_Vec3* dir);

static __forceinline _140936c30_Vec3 _140936c30_SupA(const _140936c30_Vec3& c08, const _140936c30_Vec3& v1, const _140936c30_Vec3& dir) {
    _140936c30_Vec3 s = c08;
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    return s;
}

static __forceinline _140936c30_Vec3 _140936c30_SupB(void* inner, const _140936c30_Vec3& v1, const _140936c30_Vec3& v2, float dx, float dy, float dz) {
    _140936c30_Vec3 d = { dx, dy, dz };
    _140936c30_Vec3 s;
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

// Returns support vertex difference between box A and nested two-extent shape B.
// src: reasoned name
_140936c30_Vec3* SupportDiff_140936c30(_140936c30_Vec3* out, const _140936c30_A* a, _140936c30_B* b, const _140936c30_Vec3* dir) {
    _140936c30_Vec3 sA = _140936c30_SupA(a->c08, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140936c30_Vec3 sB = _140936c30_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140936c30

// @f4 0x140936e00
namespace f4m_140936e00 {
struct _140936e00_Vec3 {
    float x, y, z;
};

struct _140936e00_A {
    uint8_t pad00[0x8];
    _140936e00_Vec3 c08;
    _140936e00_Vec3 v1;
};

struct _140936e00_B {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    _140936e00_Vec3 v1;
    _140936e00_Vec3 v2;
};

extern "C" void FUN_1408cbe90(_140936e00_Vec3* out, void* obj, const _140936e00_Vec3* dir);

static __forceinline _140936e00_Vec3 _140936e00_SupA(const _140936e00_Vec3& c08, const _140936e00_Vec3& v1, const _140936e00_Vec3& dir) {
    _140936e00_Vec3 s = c08;
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    return s;
}

static __forceinline _140936e00_Vec3 _140936e00_SupB(void* inner, const _140936e00_Vec3& v1, const _140936e00_Vec3& v2, float dx, float dy, float dz) {
    _140936e00_Vec3 d = { dx, dy, dz };
    _140936e00_Vec3 s;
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

// Returns support vertex difference between box A and nested two-extent shape B.
// src: reasoned name
_140936e00_Vec3* SupportDiff_140936e00(_140936e00_Vec3* out, const _140936e00_A* a, _140936e00_B* b, const _140936e00_Vec3* dir) {
    _140936e00_Vec3 sA = _140936e00_SupA(a->c08, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140936e00_Vec3 sB = _140936e00_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140936e00

// @f4 0x140936fd0
namespace f4m_140936fd0 {
struct Vec3_140936fd0 {
    float x;
    float y;
    float z;
    Vec3_140936fd0() {}
    Vec3_140936fd0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_140936fd0 operator-() const { return Vec3_140936fd0(-x, -y, -z); }
    Vec3_140936fd0 operator-(const Vec3_140936fd0& o) const { return Vec3_140936fd0(x - o.x, y - o.y, z - o.z); }
    Vec3_140936fd0 operator+(const Vec3_140936fd0& o) const { return Vec3_140936fd0(x + o.x, y + o.y, z + o.z); }
    Vec3_140936fd0& operator+=(const Vec3_140936fd0& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_140936fd0& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_140936fd0& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_140936fd0 {
    Vec3_140936fd0 minPt;
    Vec3_140936fd0 maxPt;
    Vec3_140936fd0 Support(const Vec3_140936fd0& d) const {
        return Vec3_140936fd0(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_140936fd0 {
    Vec3_140936fd0 pt;
    Vec3_140936fd0 Support(const Vec3_140936fd0&) const { return pt; }
};

struct ShapeA_140936fd0 {
    uint64_t headerData[1];
    Vec3_140936fd0 pt;
    Vec3_140936fd0 sweep1;
};
struct ShapeB_140936fd0 {
    uint32_t headerData[3];
    Vec3_140936fd0 pt;
    Vec3_140936fd0 sweep1;
    Vec3_140936fd0 sweep2;
};

// src: reasoned name (compute Minkowski support difference for point(s1) vs point(s2))
Vec3_140936fd0 ComputeSupportDiff_140936fd0(const ShapeA_140936fd0& a, const ShapeB_140936fd0& b, const Vec3_140936fd0& dir) {
    Vec3_140936fd0 supA = a.pt;
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3_140936fd0 negDir = -dir;
    Vec3_140936fd0 supB = b.pt;
    if (b.sweep1.DotYXZ(negDir) > 0.0f) supB += b.sweep1;
    if (b.sweep2.DotYXZ(negDir) > 0.0f) supB += b.sweep2;
    return supA - supB;
}
}   // namespace f4m_140936fd0
