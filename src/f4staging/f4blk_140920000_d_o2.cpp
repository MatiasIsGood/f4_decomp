// src/f4staging/f4blk_140920000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x14092d020
namespace f4m_14092d020 {
uint64_t FUN_1409382c0(uint64_t, uint64_t);

uint64_t FUN_14092d020(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    FUN_1409382c0(arg1, (arg2 + 4));
    const float value2 = *reinterpret_cast<const float*>(arg2 + 0x30);
    const float value3 = *reinterpret_cast<const float*>(arg3 + 0x4);
    const float value4 = *reinterpret_cast<const float*>(arg3 + 0x8);
    const float value5 = *reinterpret_cast<const float*>(arg2 + 0x34);
    const float value6 = *reinterpret_cast<const float*>(arg2 + 0x38);
    const float value7 = *reinterpret_cast<const float*>(arg3);
    if (!((((value3 * value5) + (value2 * value7)) + (value4 * value6)) > _mm_cvtss_f32(_mm_setzero_ps()))) {
        return arg1;
    }
    const float value8 = *reinterpret_cast<const float*>(arg1 + 0x4);
    const float value9 = *reinterpret_cast<const float*>(arg1);
    *reinterpret_cast<float*>(arg1) = (value2 + value9);
    const float value11 = *reinterpret_cast<const float*>(arg2 + 0x34);
    *reinterpret_cast<float*>(arg1 + 0x4) = (value8 + value11);
    const float value13 = *reinterpret_cast<const float*>(arg2 + 0x38);
    const float value14 = *reinterpret_cast<const float*>(arg1 + 0x8);
    *reinterpret_cast<float*>(arg1 + 0x8) = (value13 + value14);
    return arg1;
}
}   // namespace f4m_14092d020

// @f4 0x14092d0b0
namespace f4m_14092d0b0 {
struct Vec3_14092d0b0 {
    float x;
    float y;
    float z;
    Vec3_14092d0b0() {}
    Vec3_14092d0b0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_14092d0b0 operator-() const { return Vec3_14092d0b0(-x, -y, -z); }
    Vec3_14092d0b0 operator-(const Vec3_14092d0b0& o) const { return Vec3_14092d0b0(x - o.x, y - o.y, z - o.z); }
    Vec3_14092d0b0 operator+(const Vec3_14092d0b0& o) const { return Vec3_14092d0b0(x + o.x, y + o.y, z + o.z); }
    Vec3_14092d0b0& operator+=(const Vec3_14092d0b0& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_14092d0b0& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_14092d0b0& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_14092d0b0 {
    Vec3_14092d0b0 minPt;
    Vec3_14092d0b0 maxPt;
    Vec3_14092d0b0 Support(const Vec3_14092d0b0& d) const {
        return Vec3_14092d0b0(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_14092d0b0 {
    Vec3_14092d0b0 pt;
    Vec3_14092d0b0 Support(const Vec3_14092d0b0&) const { return pt; }
};

extern Vec3_14092d0b0 FUN_1409382c0(const void* shape, const Vec3_14092d0b0& dir);
struct ShapeB_14092d0b0 {
    uint64_t headerData[1];
    AABB_14092d0b0 box;
    Vec3_14092d0b0 sweep1;
    Vec3_14092d0b0 Support(const Vec3_14092d0b0& d) const {
        Vec3_14092d0b0 p = box.Support(d);
        if (sweep1.Dot(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs aabb(s1))
Vec3_14092d0b0 ComputeSupportDiff_14092d0b0(const void* a, const ShapeB_14092d0b0& b, const Vec3_14092d0b0& dir) {
    Vec3_14092d0b0 supA = FUN_1409382c0(a, dir);
    Vec3_14092d0b0 negDir = -dir;
    Vec3_14092d0b0 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace f4m_14092d0b0

// @f4 0x14092d200
namespace f4m_14092d200 {
struct Vec3_14092d200 {
    float x;
    float y;
    float z;
    Vec3_14092d200() {}
    Vec3_14092d200(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_14092d200 operator-() const { return Vec3_14092d200(-x, -y, -z); }
    Vec3_14092d200 operator-(const Vec3_14092d200& o) const { return Vec3_14092d200(x - o.x, y - o.y, z - o.z); }
    Vec3_14092d200 operator+(const Vec3_14092d200& o) const { return Vec3_14092d200(x + o.x, y + o.y, z + o.z); }
    Vec3_14092d200& operator+=(const Vec3_14092d200& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_14092d200& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_14092d200& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_14092d200 {
    Vec3_14092d200 minPt;
    Vec3_14092d200 maxPt;
    Vec3_14092d200 Support(const Vec3_14092d200& d) const {
        return Vec3_14092d200(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_14092d200 {
    Vec3_14092d200 pt;
    Vec3_14092d200 Support(const Vec3_14092d200&) const { return pt; }
};

extern Vec3_14092d200 FUN_1409382c0(const void* shape, const Vec3_14092d200& dir);
struct ShapeB_14092d200 {
    uint32_t headerData[3];
    AABB_14092d200 box;
    Vec3_14092d200 sweep1;
    Vec3_14092d200 sweep2;
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs aabb(s2))
Vec3_14092d200 ComputeSupportDiff_14092d200(const void* a, const ShapeB_14092d200& b, const Vec3_14092d200& dir) {
    Vec3_14092d200 supA = FUN_1409382c0(a, dir);
    Vec3_14092d200 negDir = -dir;
    Vec3_14092d200 supB = b.box.Support(negDir);
    if (b.sweep1.Dot(negDir) > 0.0f) supB += b.sweep1;
    if (b.sweep2.Dot(negDir) > 0.0f) supB += b.sweep2;
    return supA - supB;
}
}   // namespace f4m_14092d200

// @f4 0x14092d3b0
namespace f4m_14092d3b0 {
struct Vec3 {
    Vec3() {}
    float x;
    float y;
    float z;
};

struct Placement {
    uint32_t field_00[8];
    Vec3 anchor;
    uint32_t field_2c[21];
    Vec3 axisA;
    uint32_t field_8c;
    Vec3 axisB;
};

extern float DAT_142c49190;
Vec3 FUN_1409382c0(void* owner, const Vec3* direction);
void FUN_1408cbc50(Vec3* result, const Vec3* first, const Vec3* second);

// Offsets a point against a direction relative to a placement.
Vec3 FUN_14092d3b0(void* owner, const Placement* placement, const Vec3* direction)
{
    Vec3 base = FUN_1409382c0(owner, direction);
    float reversedX = -direction->x;
    float reversedY = -direction->y;
    float reversedZ = -direction->z;
    Vec3 reversed;
    reversed.x = reversedX;
    reversed.y = reversedY;
    reversed.z = reversedZ;
    Vec3 offset;
    FUN_1408cbc50(&offset, &placement->anchor, &reversed);
    if (placement->axisA.x * reversedX + placement->axisA.y * reversedY + placement->axisA.z * reversedZ > 0) {
        offset.x += placement->axisA.x;
        offset.y += placement->axisA.y;
        offset.z += placement->axisA.z;
    }
    if (placement->axisB.x * reversedX + placement->axisB.y * reversedY + placement->axisB.z * reversedZ > 0) {
        offset.x += placement->axisB.x;
        offset.y += placement->axisB.y;
        offset.z += placement->axisB.z;
    }
    Vec3 result;
    result.x = base.x - offset.x;
    result.y = base.y - offset.y;
    result.z = base.z - offset.z;
    return result;
}
}   // namespace f4m_14092d3b0

// @f4 0x14092d550
namespace f4m_14092d550 {
// Minkowski difference support mapping for swept AABB vs normalized-base dual-swept shape  // src: reasoned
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
struct SweptAabbShape;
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
extern "C" void FUN_1409382c0(NiPoint3* outSupport, const SweptAabbShape* shapeA, const NiPoint3& direction);
// src: reasoned
extern "C" void FUN_1408cb860(NiPoint3* outSupport, const NormalizedBaseShape* shapeB, NiPoint3 direction);

// ComputeSweptAabbNormalizedDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeSweptAabbNormalizedDualSweptMinkowskiSupport(
    const SweptAabbShape* shapeA,
    const DualSweptNormalizedShape* shapeB,
    const NiPoint3& direction) {
    NiPoint3 supportA;
    FUN_1409382c0(&supportA, shapeA, direction);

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
}   // namespace f4m_14092d550

// @f4 0x14092d6d0
namespace f4m_14092d6d0 {
// Minkowski difference support mapping for swept AABB vs convex dual-swept shape  // src: reasoned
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
struct SweptAabbShape;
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
extern "C" void FUN_1409382c0(NiPoint3* outSupport, const SweptAabbShape* shapeA, const NiPoint3& direction);
// src: reasoned
extern "C" void FUN_1408cb980(NiPoint3* outSupport, const ConvexBaseShape* shapeB, NiPoint3 direction);

// ComputeSweptAabbConvexDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeSweptAabbConvexDualSweptMinkowskiSupport(
    const SweptAabbShape* shapeA,
    const DualSweptConvexShape* shapeB,
    const NiPoint3& direction) {
    NiPoint3 supportA;
    FUN_1409382c0(&supportA, shapeA, direction);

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
}   // namespace f4m_14092d6d0

// @f4 0x14092d850
namespace f4m_14092d850 {
// Minkowski difference support mapping for swept AABB vs dual-swept shape  // src: reasoned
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
struct SweptAabbShape;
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
extern "C" void FUN_1409382c0(NiPoint3* outSupport, const SweptAabbShape* shapeA, const NiPoint3& direction);
// src: reasoned
extern "C" void FUN_1408cbe90(NiPoint3* outSupport, const SweptBaseShape* shapeB, NiPoint3 direction);

// ComputeSweptAabbMinkowskiSupport  // src: reasoned
NiPoint3 ComputeSweptAabbMinkowskiSupport(
    const SweptAabbShape* shapeA,
    const DualSweptShape* shapeB,
    const NiPoint3& direction) {
    NiPoint3 supportA;
    FUN_1409382c0(&supportA, shapeA, direction);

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
}   // namespace f4m_14092d850

// @f4 0x14092d9d0
namespace f4m_14092d9d0 {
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

Vec3 FUN_1409382c0(const void* source, const Vec3* direction);

// Offsets a point by each frame axis that faces against the direction, and subtracts it from a derived point.
Vec3 FUN_14092d9d0(const void* source, const Frame* frame, const Vec3* direction)
{
    Vec3 base = FUN_1409382c0(source, direction);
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
}   // namespace f4m_14092d9d0

// @f4 0x14092dcc0
namespace f4m_14092dcc0 {
struct Vec3_14092dcc0 {
    float x;
    float y;
    float z;

    Vec3_14092dcc0() {}
    Vec3_14092dcc0(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri_14092dcc0 {
    uint64_t u00;
    uint64_t u08;
    uint64_t u10;
    uint64_t u18;
    uint64_t u20;
    uint64_t u28;
    uint64_t u30;
    uint64_t u38;
    uint64_t u40;
    uint64_t u48;
    uint64_t u50;
    uint64_t u58;
    uint64_t u60;
    uint64_t u68;
    Vec3_14092dcc0 normal;
};

extern "C" Vec3_14092dcc0* FUN_1409382c0(Vec3_14092dcc0* out, void* a2, const Vec3_14092dcc0* dir);
extern "C" Vec3_14092dcc0* FUN_1408cbc50(Vec3_14092dcc0* out, const void* m, const Vec3_14092dcc0* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3_14092dcc0* FUN_14092dcc0(Vec3_14092dcc0* out, void* a2, const Tri_14092dcc0* tri, const Vec3_14092dcc0* dir) {
    Vec3_14092dcc0 a;
    FUN_1409382c0(&a, a2, dir);
    Vec3_14092dcc0 b;
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    Vec3_14092dcc0 negDir(nx, ny, nz);
    FUN_1408cbc50(&b, &tri->u10, &negDir);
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
}   // namespace f4m_14092dcc0

// @f4 0x14092ddf0
namespace f4m_14092ddf0 {
struct Vec3_14092ddf0 {
    float x;
    float y;
    float z;

    Vec3_14092ddf0() {}
    Vec3_14092ddf0(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri_14092ddf0 {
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
    Vec3_14092ddf0 normal;
};

extern "C" Vec3_14092ddf0* FUN_1409382c0(Vec3_14092ddf0* out, void* a2, const Vec3_14092ddf0* dir);
extern "C" Vec3_14092ddf0* FUN_1408cb860(Vec3_14092ddf0* out, const void* m, const Vec3_14092ddf0* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3_14092ddf0* FUN_14092ddf0(Vec3_14092ddf0* out, void* a2, const Tri_14092ddf0* tri, const Vec3_14092ddf0* dir) {
    Vec3_14092ddf0 a;
    FUN_1409382c0(&a, a2, dir);
    Vec3_14092ddf0 b;
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    Vec3_14092ddf0 negDir(nx, ny, nz);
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
}   // namespace f4m_14092ddf0

// @f4 0x14092df20
namespace f4m_14092df20 {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Planes {
    char field_00[4];
    char block[0x28];
    Vector3 normal;
};

inline float Dot(const Vector3& left, float x, float y, float z) {
    return left.x * x + left.y * y + left.z * z;
}

inline Vector3& operator+=(Vector3& left, const Vector3& right) {
    left.x += right.x;
    left.y += right.y;
    left.z += right.z;
    return left;
}

void FUN_1409382c0(Vector3* result, const void* context, const Vector3* direction);
void FUN_1408cb980(Vector3* result, const void* block, const Vector3* direction);

// Subtracts a projected vector from a callee-built vector, adding a normal when it faces the direction.
Vector3 FUN_14092df20(const void* context, const Planes* planes, const Vector3* direction) {
    Vector3 start;
    FUN_1409382c0(&start, context, direction);
    float nx = -direction->x;
    float ny = -direction->y;
    float nz = -direction->z;
    Vector3 negated = { nx, ny, nz };
    Vector3 vector;
    FUN_1408cb980(&vector, planes->block, &negated);
    if (Dot(planes->normal, nx, ny, nz) > 0.0f) {
        vector += planes->normal;
    }
    Vector3 result = { start.x - vector.x, start.y - vector.y, start.z - vector.z };
    return result;
}
}   // namespace f4m_14092df20
