// src/f4staging/f4blk_140920000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <math.h>

// @f4 0x1409202f0
namespace f4m_1409202f0 {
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
  unsigned shapeData[2];
  Point minimum, maximum, sweep;
};
Point FUN_1409202f0(const SweptOrientedBox &oriented, const SweptBox &box,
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
  if (box.sweep.dot(opposite) > 0.0f)
    second += box.sweep;
  return first - second;
}
}   // namespace f4m_1409202f0

// @f4 0x140920530
namespace f4m_140920530 {
struct _140920530_Vec3 {
    float x, y, z;
};

struct _140920530_A {
    uint8_t pad00[0x20];
    uint8_t inner[0x60];
    _140920530_Vec3 v1;
    uint8_t pad_va[0x4];
    _140920530_Vec3 v2;
};

struct _140920530_B {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _140920530_Vec3 v1;
};

extern "C" {
void FUN_1408cbc50(_140920530_Vec3* out, void* obj, const _140920530_Vec3* dir);
}

static __forceinline _140920530_Vec3 _140920530_SupA(void* inner, const _140920530_Vec3& v1, const _140920530_Vec3& v2, const _140920530_Vec3& dir) {
    _140920530_Vec3 s;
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

static __forceinline _140920530_Vec3 _140920530_SupB(void* inner, const _140920530_Vec3& v, float dx, float dy, float dz) {
    _140920530_Vec3 d = { dx, dy, dz };
    _140920530_Vec3 s;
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
_140920530_Vec3* FUN_140920530(_140920530_Vec3* out, _140920530_A* a, _140920530_B* b, const _140920530_Vec3* dir) {
    _140920530_Vec3 sA = _140920530_SupA(a->inner, a->v1, a->v2, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140920530_Vec3 sB = _140920530_SupB(b->inner, b->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140920530

// @f4 0x140920730
namespace f4m_140920730 {
struct _140920730_Vec3 {
    float x, y, z;
};

struct _140920730_A {
    uint8_t pad00[0x20];
    uint8_t inner[0x60];
    _140920730_Vec3 v1;
    uint8_t pad_va[0x4];
    _140920730_Vec3 v2;
};

struct _140920730_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _140920730_Vec3 v1;
};

extern "C" {
void FUN_1408cbc50(_140920730_Vec3* out, void* obj, const _140920730_Vec3* dir);
void FUN_1408cb860(_140920730_Vec3* out, void* obj, const _140920730_Vec3* dir);
}

static __forceinline _140920730_Vec3 _140920730_SupA(void* inner, const _140920730_Vec3& v1, const _140920730_Vec3& v2, const _140920730_Vec3& dir) {
    _140920730_Vec3 s;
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

static __forceinline _140920730_Vec3 _140920730_SupB(void* inner, const _140920730_Vec3& v, float dx, float dy, float dz) {
    _140920730_Vec3 d = { dx, dy, dz };
    _140920730_Vec3 s;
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
_140920730_Vec3* FUN_140920730(_140920730_Vec3* out, _140920730_A* a, _140920730_B* b, const _140920730_Vec3* dir) {
    _140920730_Vec3 sA = _140920730_SupA(a->inner, a->v1, a->v2, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140920730_Vec3 sB = _140920730_SupB(b->inner, b->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140920730

// @f4 0x140920930
namespace f4m_140920930 {
struct _140920930_Vec3 {
    float x, y, z;
};

struct _140920930_A {
    uint8_t pad00[0x20];
    uint8_t inner[0x60];
    _140920930_Vec3 v1;
    uint8_t pad_va[0x4];
    _140920930_Vec3 v2;
};

struct _140920930_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _140920930_Vec3 v1;
};

extern "C" {
void FUN_1408cbc50(_140920930_Vec3* out, void* obj, const _140920930_Vec3* dir);
void FUN_1408cb980(_140920930_Vec3* out, void* obj, const _140920930_Vec3* dir);
}

static __forceinline _140920930_Vec3 _140920930_SupA(void* inner, const _140920930_Vec3& v1, const _140920930_Vec3& v2, const _140920930_Vec3& dir) {
    _140920930_Vec3 s;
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

static __forceinline _140920930_Vec3 _140920930_SupB(void* inner, const _140920930_Vec3& v, float dx, float dy, float dz) {
    _140920930_Vec3 d = { dx, dy, dz };
    _140920930_Vec3 s;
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
_140920930_Vec3* GetNestedSupportDiff_140920930(_140920930_Vec3* out, _140920930_A* a, _140920930_B* b, const _140920930_Vec3* dir) {
    _140920930_Vec3 sA = _140920930_SupA(a->inner, a->v1, a->v2, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140920930_Vec3 sB = _140920930_SupB(b->inner, b->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140920930

// @f4 0x140920b30
namespace f4m_140920b30 {
struct _140920b30_Vec3 {
    float x, y, z;
};

struct _140920b30_A {
    uint8_t pad00[0x20];
    uint8_t inner[0x60];
    _140920b30_Vec3 v1;
    uint8_t pad_va[0x4];
    _140920b30_Vec3 v2;
};

struct _140920b30_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _140920b30_Vec3 v1;
};

extern "C" {
void FUN_1408cbc50(_140920b30_Vec3* out, void* obj, const _140920b30_Vec3* dir);
void FUN_1408cbe90(_140920b30_Vec3* out, void* obj, const _140920b30_Vec3* dir);
}

static __forceinline _140920b30_Vec3 _140920b30_SupA(void* inner, const _140920b30_Vec3& v1, const _140920b30_Vec3& v2, const _140920b30_Vec3& dir) {
    _140920b30_Vec3 s;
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

static __forceinline _140920b30_Vec3 _140920b30_SupB(void* inner, const _140920b30_Vec3& v, float dx, float dy, float dz) {
    _140920b30_Vec3 d = { dx, dy, dz };
    _140920b30_Vec3 s;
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
_140920b30_Vec3* GetNestedSupportDiff_140920b30(_140920b30_Vec3* out, _140920b30_A* a, _140920b30_B* b, const _140920b30_Vec3* dir) {
    _140920b30_Vec3 sA = _140920b30_SupA(a->inner, a->v1, a->v2, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140920b30_Vec3 sB = _140920b30_SupB(b->inner, b->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140920b30

// @f4 0x140920d30
namespace f4m_140920d30 {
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

// src: PC_PDB_2019 0x140920d30
template <>
NiPoint3 CalculateSupport<
    SweptShape<SweptShape<Box> >,
    SweptShape<Point>>(
    const SweptShape<SweptShape<Box> >& arShape1,
    const SweptShape<Point>& arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1 = CalculateSupport(arShape1, arDirection);
    NiPoint3 support2 = CalculateSupport(arShape2, -arDirection);
    return support1 - support2;
}

}  // namespace CombatMathUtilities
}   // namespace f4m_140920d30

// @f4 0x140920f10
namespace f4m_140920f10 {
struct NiPoint3
{
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    float Dot(const NiPoint3& other) const { return x * other.x + y * other.y + z * other.z; }

    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }

    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }

    float x;
    float y;
    float z;
};

struct BoxExtents
{
    uint32_t unk00;
    NiPoint3 min;
    NiPoint3 max;
};

struct ShapeTransform_140920f10
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

struct OrientedShape
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    ShapeTransform_140920f10 transform;
    NiPoint3 axisA;
    uint32_t unk8C;
    NiPoint3 axisB;
};

NiPoint3 FUN_1408cbc50(const void* transform, const NiPoint3& dir);

NiPoint3 FUN_140920f10(const OrientedShape* shape, const BoxExtents* box, const NiPoint3& dir)
{
    NiPoint3 p = FUN_1408cbc50(&shape->transform, dir);
    if (shape->axisA.Dot(dir) > 0.0f) {
        p += shape->axisA;
    }
    if (shape->axisB.Dot(dir) > 0.0f) {
        p += shape->axisB;
    }
    NiPoint3 back = -dir;
    NiPoint3 corner;
    corner.z = back.z > 0.0f ? box->max.z : box->min.z;
    corner.y = back.y > 0.0f ? box->max.y : box->min.y;
    corner.x = back.x > 0.0f ? box->max.x : box->min.x;
    return p - corner;
}
}   // namespace f4m_140920f10
