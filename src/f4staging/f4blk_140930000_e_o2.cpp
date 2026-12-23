// src/f4staging/f4blk_140930000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14093e060
namespace f4m_14093e060 {
struct Vec3_14093e060 {
    float x;
    float y;
    float z;
    Vec3_14093e060() {}
    Vec3_14093e060(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_14093e060 operator-() const { return Vec3_14093e060(-x, -y, -z); }
    Vec3_14093e060 operator-(const Vec3_14093e060& o) const { return Vec3_14093e060(x - o.x, y - o.y, z - o.z); }
    Vec3_14093e060 operator+(const Vec3_14093e060& o) const { return Vec3_14093e060(x + o.x, y + o.y, z + o.z); }
    Vec3_14093e060& operator+=(const Vec3_14093e060& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_14093e060& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_14093e060& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_14093e060 {
    Vec3_14093e060 minPt;
    Vec3_14093e060 maxPt;
    Vec3_14093e060 Support(const Vec3_14093e060& d) const {
        return Vec3_14093e060(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_14093e060 {
    Vec3_14093e060 pt;
    Vec3_14093e060 Support(const Vec3_14093e060&) const { return pt; }
};

extern Vec3_14093e060 FUN_1408cbe90(const void* shape, const Vec3_14093e060& dir);
struct ShapeB_14093e060 {
    uint32_t headerData[3];
    AABB_14093e060 box;
    Vec3_14093e060 sweep1;
    Vec3_14093e060 sweep2;
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs aabb(s2))
Vec3_14093e060 ComputeSupportDiff_14093e060(const void* a, const ShapeB_14093e060& b, const Vec3_14093e060& dir) {
    Vec3_14093e060 supA = FUN_1408cbe90(a, dir);
    Vec3_14093e060 negDir = -dir;
    Vec3_14093e060 supB = b.box.Support(negDir);
    if (b.sweep1.Dot(negDir) > 0.0f) supB += b.sweep1;
    if (b.sweep2.Dot(negDir) > 0.0f) supB += b.sweep2;
    return supA - supB;
}
}   // namespace f4m_14093e060

// @f4 0x14093e210
namespace f4m_14093e210 {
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
Vec3 FUN_1408cbe90(void* owner, const Vec3* direction);
void FUN_1408cbc50(Vec3* result, const Vec3* first, const Vec3* second);

// Offsets a point against a direction relative to a placement.
Vec3 FUN_14093e210(void* owner, const Placement* placement, const Vec3* direction)
{
    Vec3 base = FUN_1408cbe90(owner, direction);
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
}   // namespace f4m_14093e210

// @f4 0x14093e3b0
namespace f4m_14093e3b0 {
// Minkowski difference support mapping for swept base shape vs normalized dual-swept shape  // src: reasoned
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
struct SweptBaseShapeA;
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
extern "C" void FUN_1408cbe90(NiPoint3* outSupport, const SweptBaseShapeA* shapeA, const NiPoint3& direction);
// src: reasoned
extern "C" void FUN_1408cb860(NiPoint3* outSupport, const NormalizedBaseShape* shapeB, NiPoint3 direction);

// ComputeSweptBaseVsNormalizedDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeSweptBaseVsNormalizedDualSweptMinkowskiSupport(
    const SweptBaseShapeA* shapeA,
    const DualSweptNormalizedShape* shapeB,
    const NiPoint3& direction) {
    NiPoint3 supportA;
    FUN_1408cbe90(&supportA, shapeA, direction);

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
}   // namespace f4m_14093e3b0

// @f4 0x14093e530
namespace f4m_14093e530 {
// Minkowski difference support mapping for swept base shape vs convex dual-swept shape  // src: reasoned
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
struct SweptBaseShapeA;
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
extern "C" void FUN_1408cbe90(NiPoint3* outSupport, const SweptBaseShapeA* shapeA, const NiPoint3& direction);
// src: reasoned
extern "C" void FUN_1408cb980(NiPoint3* outSupport, const ConvexBaseShape* shapeB, NiPoint3 direction);

// ComputeSweptBaseVsConvexDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeSweptBaseVsConvexDualSweptMinkowskiSupport(
    const SweptBaseShapeA* shapeA,
    const DualSweptConvexShape* shapeB,
    const NiPoint3& direction) {
    NiPoint3 supportA;
    FUN_1408cbe90(&supportA, shapeA, direction);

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
}   // namespace f4m_14093e530

// @f4 0x14093e6b0
namespace f4m_14093e6b0 {
// Minkowski difference support mapping for swept base shape vs dual-swept shape  // src: reasoned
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
extern "C" void FUN_1408cbe90(NiPoint3* outSupport, const SweptBaseShape* shape, const NiPoint3& direction);

// ComputeSweptBaseVsDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeSweptBaseVsDualSweptMinkowskiSupport(
    const SweptBaseShape* shapeA,
    const DualSweptShape* shapeB,
    const NiPoint3& direction) {
    NiPoint3 supportA;
    FUN_1408cbe90(&supportA, shapeA, direction);

    NiPoint3 negDir = -direction;
    NiPoint3 supportB;
    FUN_1408cbe90(&supportB, &shapeB->baseShape, -direction);

    if (shapeB->sweepAxis1.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis1;
    }
    if (shapeB->sweepAxis2.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis2;
    }

    return supportA - supportB;
}
}   // namespace f4m_14093e6b0

// @f4 0x14093e830
namespace f4m_14093e830 {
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

Vec3 FUN_1408cbe90(const void* source, const Vec3* direction);

// Offsets a point by each frame axis that faces against the direction, and subtracts it from a derived point.
Vec3 FUN_14093e830(const void* source, const Frame* frame, const Vec3* direction)
{
    Vec3 base = FUN_1408cbe90(source, direction);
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
}   // namespace f4m_14093e830

// @f4 0x14093eb20
namespace f4m_14093eb20 {
struct Vec3_14093eb20 {
    float x;
    float y;
    float z;
    Vec3_14093eb20() {}
    Vec3_14093eb20(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_14093eb20 operator-() const { return Vec3_14093eb20(-x, -y, -z); }
    Vec3_14093eb20 operator-(const Vec3_14093eb20& o) const { return Vec3_14093eb20(x - o.x, y - o.y, z - o.z); }
    Vec3_14093eb20 operator+(const Vec3_14093eb20& o) const { return Vec3_14093eb20(x + o.x, y + o.y, z + o.z); }
    Vec3_14093eb20& operator+=(const Vec3_14093eb20& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_14093eb20& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_14093eb20& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_14093eb20 {
    Vec3_14093eb20 minPt;
    Vec3_14093eb20 maxPt;
    Vec3_14093eb20 Support(const Vec3_14093eb20& d) const {
        return Vec3_14093eb20(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_14093eb20 {
    Vec3_14093eb20 pt;
    Vec3_14093eb20 Support(const Vec3_14093eb20&) const { return pt; }
};

extern Vec3_14093eb20 FUN_1408cbe90(const void* shape, const Vec3_14093eb20& dir);
struct ShapeB_14093eb20 {
    uint64_t headerData[1];
    AABB_14093eb20 box;
    Vec3_14093eb20 sweep1;
    Vec3_14093eb20 Support(const Vec3_14093eb20& d) const {
        Vec3_14093eb20 p = box.Support(d);
        if (sweep1.Dot(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs aabb(s1))
Vec3_14093eb20 ComputeSupportDiff_14093eb20(const void* a, const ShapeB_14093eb20& b, const Vec3_14093eb20& dir) {
    Vec3_14093eb20 supA = FUN_1408cbe90(a, dir);
    Vec3_14093eb20 negDir = -dir;
    Vec3_14093eb20 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace f4m_14093eb20

// @f4 0x14093ec70
namespace f4m_14093ec70 {
struct Vec3_14093ec70 {
    float x;
    float y;
    float z;

    Vec3_14093ec70() {}
    Vec3_14093ec70(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri_14093ec70 {
    uint64_t u00;
    uint64_t u08;
    uint64_t m00;
    uint64_t m08;
    uint64_t m10;
    uint64_t m18;
    uint64_t m20;
    uint64_t m28;
    uint64_t m30;
    uint64_t m38;
    uint64_t m40;
    uint64_t m48;
    uint64_t m50;
    uint64_t m58;
    Vec3_14093ec70 normal;
};

extern "C" Vec3_14093ec70* FUN_1408cbe90(Vec3_14093ec70* out, void* a2, const Vec3_14093ec70* dir);
extern "C" Vec3_14093ec70* FUN_1408cbc50(Vec3_14093ec70* out, const void* m, const Vec3_14093ec70* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3_14093ec70* FUN_14093ec70(Vec3_14093ec70* out, void* a2, const Tri_14093ec70* tri, const Vec3_14093ec70* dir) {
    Vec3_14093ec70 a;
    FUN_1408cbe90(&a, a2, dir);
    Vec3_14093ec70 b;
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    Vec3_14093ec70 negDir(nx, ny, nz);
    FUN_1408cbc50(&b, &tri->m00, &negDir);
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
}   // namespace f4m_14093ec70

// @f4 0x14093eda0
namespace f4m_14093eda0 {
struct Vec3_14093eda0 {
    float x;
    float y;
    float z;

    Vec3_14093eda0() {}
    Vec3_14093eda0(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri_14093eda0 {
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
    Vec3_14093eda0 normal;
};

extern "C" Vec3_14093eda0* FUN_1408cbe90(Vec3_14093eda0* out, void* a2, const Vec3_14093eda0* dir);
extern "C" Vec3_14093eda0* FUN_1408cb860(Vec3_14093eda0* out, const void* m, const Vec3_14093eda0* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3_14093eda0* FUN_14093eda0(Vec3_14093eda0* out, void* a2, const Tri_14093eda0* tri, const Vec3_14093eda0* dir) {
    Vec3_14093eda0 a;
    FUN_1408cbe90(&a, a2, dir);
    Vec3_14093eda0 b;
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    Vec3_14093eda0 negDir(nx, ny, nz);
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
}   // namespace f4m_14093eda0

// @f4 0x14093eed0
namespace f4m_14093eed0 {
struct Vec3_14093eed0 {
    float x;
    float y;
    float z;

    Vec3_14093eed0() {}
    Vec3_14093eed0(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri_14093eed0 {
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
    Vec3_14093eed0 normal;
};

extern "C" Vec3_14093eed0* FUN_1408cbe90(Vec3_14093eed0* out, void* a2, const Vec3_14093eed0* dir);
extern "C" Vec3_14093eed0* FUN_1408cb980(Vec3_14093eed0* out, const void* m, const Vec3_14093eed0* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3_14093eed0* FUN_14093eed0(Vec3_14093eed0* out, void* a2, const Tri_14093eed0* tri, const Vec3_14093eed0* dir) {
    Vec3_14093eed0 a;
    FUN_1408cbe90(&a, a2, dir);
    Vec3_14093eed0 b;
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    Vec3_14093eed0 negDir(nx, ny, nz);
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
}   // namespace f4m_14093eed0
