// src/f4staging/f4blk_140930000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14093a030
namespace f4m_14093a030 {
// Minkowski difference support mapping for scaled convex shape vs normalized-base dual-swept shape  // src: reasoned
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float xVal, float yVal, float zVal) : x(xVal), y(yVal), z(zVal) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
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

    float Dot(const NiPoint3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
};

// src: reasoned
struct ScaledConvexShape;
// src: reasoned
struct NormalizedBaseShape {
    uint32_t shapeWords[9];
};

// src: reasoned
struct DualSweptNormalizedShape {
    uint64_t headerWord00;
    NormalizedBaseShape baseShape;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

// src: reasoned
extern "C" void FUN_1408cbc50(NiPoint3* outSupport, const ScaledConvexShape* shapeA, const NiPoint3& direction);
// src: reasoned
extern "C" void FUN_1408cb860(NiPoint3* outSupport, const NormalizedBaseShape* shapeB, NiPoint3 direction);

// ComputeScaledConvexNormalizedDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeScaledConvexNormalizedDualSweptMinkowskiSupport(
    const ScaledConvexShape* shapeA,
    const DualSweptNormalizedShape* shapeB,
    const NiPoint3& direction) {
    NiPoint3 supportA;
    FUN_1408cbc50(&supportA, shapeA, direction);

    NiPoint3 negDir = -direction;
    NiPoint3 supportB;
    FUN_1408cb860(&supportB, &shapeB->baseShape, negDir);

    if (shapeB->sweepAxis1.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis1;
    }
    if (shapeB->sweepAxis2.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis2;
    }

    return supportA - supportB;
}
}   // namespace f4m_14093a030

// @f4 0x14093a1b0
namespace f4m_14093a1b0 {
// Minkowski difference support mapping for scaled convex shape vs convex dual-swept shape  // src: reasoned
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float xVal, float yVal, float zVal) : x(xVal), y(yVal), z(zVal) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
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

    float Dot(const NiPoint3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
};

// src: reasoned
struct ScaledConvexShape;
// src: reasoned
struct ConvexBaseShape {
    uint64_t shapeWords[5];
};

// src: reasoned
struct DualSweptConvexShape {
    uint64_t headerWord00;
    ConvexBaseShape baseShape;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

// src: reasoned
extern "C" void FUN_1408cbc50(NiPoint3* outSupport, const ScaledConvexShape* shapeA, const NiPoint3& direction);
// src: reasoned
extern "C" void FUN_1408cb980(NiPoint3* outSupport, const ConvexBaseShape* shapeB, NiPoint3 direction);

// ComputeScaledConvexVsConvexDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeScaledConvexVsConvexDualSweptMinkowskiSupport(
    const ScaledConvexShape* shapeA,
    const DualSweptConvexShape* shapeB,
    const NiPoint3& direction) {
    NiPoint3 supportA;
    FUN_1408cbc50(&supportA, shapeA, direction);

    NiPoint3 negDir = -direction;
    NiPoint3 supportB;
    FUN_1408cb980(&supportB, &shapeB->baseShape, negDir);

    if (shapeB->sweepAxis1.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis1;
    }
    if (shapeB->sweepAxis2.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis2;
    }

    return supportA - supportB;
}
}   // namespace f4m_14093a1b0

// @f4 0x14093a330
namespace f4m_14093a330 {
// Minkowski difference support mapping for scaled convex shape vs dual-swept shape  // src: reasoned
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float xVal, float yVal, float zVal) : x(xVal), y(yVal), z(zVal) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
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

    float Dot(const NiPoint3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
};

// src: reasoned
struct ScaledConvexShape;
// src: reasoned
struct SweptBaseShape {
    uint64_t shapeWords[4];
};

// src: reasoned
struct DualSweptShape {
    uint64_t headerWord00;
    SweptBaseShape baseShape;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

// src: reasoned
extern "C" void FUN_1408cbc50(NiPoint3* outSupport, const ScaledConvexShape* shapeA, const NiPoint3& direction);
// src: reasoned
extern "C" void FUN_1408cbe90(NiPoint3* outSupport, const SweptBaseShape* shapeB, NiPoint3 direction);

// ComputeScaledConvexDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeScaledConvexDualSweptMinkowskiSupport(
    const ScaledConvexShape* shapeA,
    const DualSweptShape* shapeB,
    const NiPoint3& direction) {
    NiPoint3 supportA;
    FUN_1408cbc50(&supportA, shapeA, direction);

    NiPoint3 negDir = -direction;
    NiPoint3 supportB;
    FUN_1408cbe90(&supportB, &shapeB->baseShape, negDir);

    if (shapeB->sweepAxis1.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis1;
    }
    if (shapeB->sweepAxis2.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis2;
    }

    return supportA - supportB;
}
}   // namespace f4m_14093a330

// @f4 0x14093a4b0
namespace f4m_14093a4b0 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
};

struct Frame {
    float field_00;
    float field_04;
    float field_08;
    Vec3 origin;
    Vec3 axis0;
    Vec3 axis1;
};

Vec3 FUN_1408cbc50(const void* source, const Vec3* direction);

// Offsets a point by each frame axis that faces against the direction, and subtracts it from a derived point.
Vec3 FUN_14093a4b0(const void* source, const Frame* frame, const Vec3* direction)
{
    Vec3 base = FUN_1408cbc50(source, direction);
    float dx = -direction->x;
    float dy = -direction->y;
    float dz = -direction->z;
    float px = frame->origin.x;
    float py = frame->origin.y;
    float pz = frame->origin.z;
    if (frame->axis0.x * dx + frame->axis0.y * dy + frame->axis0.z * dz > 0.0f) {
        px += frame->axis0.x;
        py += frame->axis0.y;
        pz += frame->axis0.z;
    }
    if (frame->axis1.x * dx + frame->axis1.y * dy + frame->axis1.z * dz > 0.0f) {
        px += frame->axis1.x;
        py += frame->axis1.y;
        pz += frame->axis1.z;
    }
    Vec3 result;
    result.x = base.x - px;
    result.y = base.y - py;
    result.z = base.z - pz;
    return result;
}
}   // namespace f4m_14093a4b0

// @f4 0x14093a7a0
namespace f4m_14093a7a0 {
struct Vec3_14093a7a0 {
    float x;
    float y;
    float z;
    Vec3_14093a7a0() {}
    Vec3_14093a7a0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_14093a7a0 operator-() const { return Vec3_14093a7a0(-x, -y, -z); }
    Vec3_14093a7a0 operator-(const Vec3_14093a7a0& o) const { return Vec3_14093a7a0(x - o.x, y - o.y, z - o.z); }
    Vec3_14093a7a0 operator+(const Vec3_14093a7a0& o) const { return Vec3_14093a7a0(x + o.x, y + o.y, z + o.z); }
    Vec3_14093a7a0& operator+=(const Vec3_14093a7a0& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_14093a7a0& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_14093a7a0& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_14093a7a0 {
    Vec3_14093a7a0 minPt;
    Vec3_14093a7a0 maxPt;
    Vec3_14093a7a0 Support(const Vec3_14093a7a0& d) const {
        return Vec3_14093a7a0(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_14093a7a0 {
    Vec3_14093a7a0 pt;
    Vec3_14093a7a0 Support(const Vec3_14093a7a0&) const { return pt; }
};

extern Vec3_14093a7a0 FUN_1408cbc50(const void* shape, const Vec3_14093a7a0& dir);
struct ShapeB_14093a7a0 {
    uint64_t headerData[1];
    AABB_14093a7a0 box;
    Vec3_14093a7a0 sweep1;
    Vec3_14093a7a0 Support(const Vec3_14093a7a0& d) const {
        Vec3_14093a7a0 p = box.Support(d);
        if (sweep1.Dot(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs aabb(s1))
Vec3_14093a7a0 ComputeSupportDiff_14093a7a0(const void* a, const ShapeB_14093a7a0& b, const Vec3_14093a7a0& dir) {
    Vec3_14093a7a0 supA = FUN_1408cbc50(a, dir);
    Vec3_14093a7a0 negDir = -dir;
    Vec3_14093a7a0 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace f4m_14093a7a0

// @f4 0x14093a8f0
namespace f4m_14093a8f0 {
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
// src: PC_PDB_2019 0x14093a8f0
NiPoint3 CalculateSupport(const Box& arShape1, const SweptShape<Box>& arShape2,
                          const NiPoint3& arDirection) {
    NiPoint3 support1 = FUN_1408cbc50(arShape1, arDirection);
    NiPoint3 opposite(-arDirection.x, -arDirection.y, -arDirection.z);
    NiPoint3 support2 = FUN_1408cbc50(arShape2.shape, NiPoint3(opposite));
    if (arShape2.sweep.dot(opposite) > 0.0f)
        support2 += arShape2.sweep;
    return support1 - support2;
}
}
}   // namespace f4m_14093a8f0

// @f4 0x14093aa20
namespace f4m_14093aa20 {
struct Vec3_14093aa20 {
    float x;
    float y;
    float z;

    Vec3_14093aa20() {}
    Vec3_14093aa20(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri_14093aa20 {
    uint32_t u00;
    uint32_t m00;
    uint32_t m04;
    uint32_t m08;
    uint32_t m0c;
    uint32_t m10;
    uint32_t m14;
    uint32_t m18;
    uint32_t m1c;
    uint32_t m20;
    Vec3_14093aa20 normal;
};

extern "C" Vec3_14093aa20* FUN_1408cbc50(Vec3_14093aa20* out, void* a2, const Vec3_14093aa20* dir);
extern "C" Vec3_14093aa20* FUN_1408cb860(Vec3_14093aa20* out, const void* m, const Vec3_14093aa20* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3_14093aa20* FUN_14093aa20(Vec3_14093aa20* out, void* a2, const Tri_14093aa20* tri, const Vec3_14093aa20* dir) {
    Vec3_14093aa20 a;
    FUN_1408cbc50(&a, a2, dir);
    Vec3_14093aa20 b;
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    Vec3_14093aa20 negDir(nx, ny, nz);
    FUN_1408cb860(&b, &tri->m00, &negDir);
    if (tri->normal.x * nx + tri->normal.y * ny + tri->normal.z * nz > 0.0f) {
        b.x += tri->normal.x;
        b.y += tri->normal.y;
        b.z += tri->normal.z;
    }
    out->x = a.x - b.x;
    out->y = a.y - b.y;
    out->z = a.z - b.z;
    return out;
}
}   // namespace f4m_14093aa20

// @f4 0x14093ab50
namespace f4m_14093ab50 {
struct Vec3_14093ab50 {
    float x;
    float y;
    float z;

    Vec3_14093ab50() {}
    Vec3_14093ab50(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri_14093ab50 {
    uint32_t u00;
    uint32_t m00;
    uint32_t m04;
    uint32_t m08;
    uint32_t m0c;
    uint32_t m10;
    uint32_t m14;
    uint32_t m18;
    uint32_t m1c;
    uint32_t m20;
    uint32_t m24;
    Vec3_14093ab50 normal;
};

extern "C" Vec3_14093ab50* FUN_1408cbc50(Vec3_14093ab50* out, void* a2, const Vec3_14093ab50* dir);
extern "C" Vec3_14093ab50* FUN_1408cb980(Vec3_14093ab50* out, const void* m, const Vec3_14093ab50* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3_14093ab50* FUN_14093ab50(Vec3_14093ab50* out, void* a2, const Tri_14093ab50* tri, const Vec3_14093ab50* dir) {
    Vec3_14093ab50 a;
    FUN_1408cbc50(&a, a2, dir);
    Vec3_14093ab50 b;
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    Vec3_14093ab50 negDir(nx, ny, nz);
    FUN_1408cb980(&b, &tri->m00, &negDir);
    if (tri->normal.x * nx + tri->normal.y * ny + tri->normal.z * nz > 0.0f) {
        b.x += tri->normal.x;
        b.y += tri->normal.y;
        b.z += tri->normal.z;
    }
    out->x = a.x - b.x;
    out->y = a.y - b.y;
    out->z = a.z - b.z;
    return out;
}
}   // namespace f4m_14093ab50

// @f4 0x14093ac80
namespace f4m_14093ac80 {
struct Vec3_14093ac80 {
    float x;
    float y;
    float z;

    Vec3_14093ac80() {}
    Vec3_14093ac80(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri_14093ac80 {
    uint32_t u00;
    uint32_t m00;
    uint32_t m04;
    uint32_t m08;
    uint32_t m0c;
    uint32_t m10;
    uint32_t m14;
    uint32_t m18;
    uint32_t m1c;
    Vec3_14093ac80 normal;
};

extern "C" Vec3_14093ac80* FUN_1408cbc50(Vec3_14093ac80* out, void* a2, const Vec3_14093ac80* dir);
extern "C" Vec3_14093ac80* FUN_1408cbe90(Vec3_14093ac80* out, const void* m, const Vec3_14093ac80* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3_14093ac80* FUN_14093ac80(Vec3_14093ac80* out, void* a2, const Tri_14093ac80* tri, const Vec3_14093ac80* dir) {
    Vec3_14093ac80 a;
    FUN_1408cbc50(&a, a2, dir);
    Vec3_14093ac80 b;
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    Vec3_14093ac80 negDir(nx, ny, nz);
    FUN_1408cbe90(&b, &tri->m00, &negDir);
    if (tri->normal.x * nx + tri->normal.y * ny + tri->normal.z * nz > 0.0f) {
        b.x += tri->normal.x;
        b.y += tri->normal.y;
        b.z += tri->normal.z;
    }
    out->x = a.x - b.x;
    out->y = a.y - b.y;
    out->z = a.z - b.z;
    return out;
}
}   // namespace f4m_14093ac80

// @f4 0x14093adb0
namespace f4m_14093adb0 {
struct Vec3_14093adb0 {
    float x;
    float y;
    float z;
    Vec3_14093adb0() {}
    Vec3_14093adb0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_14093adb0 operator-() const { return Vec3_14093adb0(-x, -y, -z); }
    Vec3_14093adb0 operator-(const Vec3_14093adb0& o) const { return Vec3_14093adb0(x - o.x, y - o.y, z - o.z); }
    Vec3_14093adb0 operator+(const Vec3_14093adb0& o) const { return Vec3_14093adb0(x + o.x, y + o.y, z + o.z); }
    Vec3_14093adb0& operator+=(const Vec3_14093adb0& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_14093adb0& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_14093adb0& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_14093adb0 {
    Vec3_14093adb0 minPt;
    Vec3_14093adb0 maxPt;
    Vec3_14093adb0 Support(const Vec3_14093adb0& d) const {
        return Vec3_14093adb0(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_14093adb0 {
    Vec3_14093adb0 pt;
    Vec3_14093adb0 Support(const Vec3_14093adb0&) const { return pt; }
};

extern Vec3_14093adb0 FUN_1408cbc50(const void* shape, const Vec3_14093adb0& dir);
struct ShapeB_14093adb0 {
    uint64_t headerData[1];
    Point_14093adb0 base;
    Vec3_14093adb0 sweep1;
    Vec3_14093adb0 Support(const Vec3_14093adb0& d) const {
        Vec3_14093adb0 p = base.Support(d);
        if (sweep1.Dot(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs point(s1))
Vec3_14093adb0 ComputeSupportDiff_14093adb0(const void* a, const ShapeB_14093adb0& b, const Vec3_14093adb0& dir) {
    Vec3_14093adb0 supA = FUN_1408cbc50(a, dir);
    Vec3_14093adb0 negDir = -dir;
    Vec3_14093adb0 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace f4m_14093adb0

// @f4 0x14093ae90
namespace f4m_14093ae90 {
struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {}
    Vec3(float x, float y, float z) : x(x), y(y), z(z) {}

    Vec3 operator-() const {
        return Vec3(-x, -y, -z);
    }

    Vec3 operator-(const Vec3& rhs) const {
        return Vec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
};

struct BoxShape {
    uint32_t header;
    Vec3 min;
    Vec3 max;

    Vec3 Support(const Vec3& dir) const {
        return Vec3(
            dir.x > 0.0f ? max.x : min.x,
            dir.y > 0.0f ? max.y : min.y,
            dir.z > 0.0f ? max.z : min.z);
    }
};

extern Vec3 FUN_1408cbc50(const void* shapeA, const Vec3& dir);

Vec3 FUN_14093ae90(const void* shapeA, const BoxShape* box, const Vec3& dir) {
    Vec3 pointA = FUN_1408cbc50(shapeA, dir);
    Vec3 pointB = box->Support(-dir);
    return pointA - pointB;
}
}   // namespace f4m_14093ae90

// @f4 0x14093af50
namespace f4m_14093af50 {
struct Object;

struct Vector3 {
    float x;
    float y;
    float z;
};

void FUN_1408cbc50(Vector3* result, Object* object, const Vector3* vector);
void FUN_1408cb860(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 FUN_14093af50(Object* first, Object* second, const Vector3& vector)
{
    Vector3 base;
    FUN_1408cbc50(&base, first, &vector);
    Vector3 negated = { -vector.x, -vector.y, -vector.z };
    Vector3 offset;
    FUN_1408cb860(&offset, second, &negated);
    Vector3 result = { base.x - offset.x, base.y - offset.y, base.z - offset.z };
    return result;
}
}   // namespace f4m_14093af50
