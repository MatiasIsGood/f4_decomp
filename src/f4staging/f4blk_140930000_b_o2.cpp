// src/f4staging/f4blk_140930000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14093b000
namespace f4m_14093b000 {
struct Object;

struct Vector3 {
    float x;
    float y;
    float z;
};

void FUN_1408cbc50(Vector3* result, Object* object, const Vector3* vector);
void FUN_1408cb980(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 FUN_14093b000(Object* first, Object* second, const Vector3& vector)
{
    Vector3 base;
    FUN_1408cbc50(&base, first, &vector);
    Vector3 negated = { -vector.x, -vector.y, -vector.z };
    Vector3 offset;
    FUN_1408cb980(&offset, second, &negated);
    Vector3 result = { base.x - offset.x, base.y - offset.y, base.z - offset.z };
    return result;
}
}   // namespace f4m_14093b000

// @f4 0x14093b0b0
namespace f4m_14093b0b0 {
struct Object;

struct Vector3 {
    float x;
    float y;
    float z;
};

void FUN_1408cbc50(Vector3* result, Object* object, const Vector3* vector);
void FUN_1408cbe90(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 FUN_14093b0b0(Object* first, Object* second, const Vector3& vector)
{
    Vector3 base;
    FUN_1408cbc50(&base, first, &vector);
    Vector3 negated = { -vector.x, -vector.y, -vector.z };
    Vector3 offset;
    FUN_1408cbe90(&offset, second, &negated);
    Vector3 result = { base.x - offset.x, base.y - offset.y, base.z - offset.z };
    return result;
}
}   // namespace f4m_14093b0b0

// @f4 0x14093b160
namespace f4m_14093b160 {
// src: reasoned name. Three floats.
struct Float3 {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

// src: reasoned name. A shape with a part at +4 and a direction at +0x28.
struct DirectedShape28 {
    uint32_t unk00;      // 00
    char part[0x24];     // 04
    Float3 direction;    // 28
};

Float3* FUN_1408cb860(Float3* result, void* part, const Float3* along);  // the part's extreme point along the vector

// src: reasoned name (one instance of a template). The shape's extreme point along the vector: the part's own, moved
// by the direction when the direction points along the vector.
Float3* FUN_14093b160(Float3* result, void* object, const Float3* along)
{
    DirectedShape28* shape = static_cast<DirectedShape28*>(object);
    FUN_1408cb860(result, shape->part, along);
    if (shape->direction.x * along->x + shape->direction.y * along->y + shape->direction.z * along->z > 0.0f) {
        result->x += shape->direction.x;
        result->y += shape->direction.y;
        result->z += shape->direction.z;
    }
    return result;
}
}   // namespace f4m_14093b160

// @f4 0x14093b1f0
namespace f4m_14093b1f0 {
struct Point3
{
    float x;
    float y;
    float z;
};

struct Transform;

Point3* FUN_1408cb860(Point3* result, const Transform* transform, const Point3* vector);

// Difference between a vector transformed by one transform and its negation transformed by another.
Point3* FUN_14093b1f0(Point3* result, const Transform* first, const Transform* second, const Point3* vector)
{
    Point3 firstResult;
    FUN_1408cb860(&firstResult, first, vector);
    Point3 negated;
    negated.x = -vector->x;
    negated.y = -vector->y;
    negated.z = -vector->z;
    Point3 secondResult;
    FUN_1408cb860(&secondResult, second, &negated);
    result->x = firstResult.x - secondResult.x;
    result->y = firstResult.y - secondResult.y;
    result->z = firstResult.z - secondResult.z;
    return result;
}
}   // namespace f4m_14093b1f0

// @f4 0x14093b2a0
namespace f4m_14093b2a0 {
struct Vec3_14093b2a0 {
    float x;
    float y;
    float z;
    Vec3_14093b2a0() {}
    Vec3_14093b2a0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_14093b2a0 operator-() const { return Vec3_14093b2a0(-x, -y, -z); }
    Vec3_14093b2a0 operator-(const Vec3_14093b2a0& o) const { return Vec3_14093b2a0(x - o.x, y - o.y, z - o.z); }
    Vec3_14093b2a0 operator+(const Vec3_14093b2a0& o) const { return Vec3_14093b2a0(x + o.x, y + o.y, z + o.z); }
    Vec3_14093b2a0& operator+=(const Vec3_14093b2a0& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_14093b2a0& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_14093b2a0& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_14093b2a0 {
    Vec3_14093b2a0 minPt;
    Vec3_14093b2a0 maxPt;
    Vec3_14093b2a0 Support(const Vec3_14093b2a0& d) const {
        return Vec3_14093b2a0(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_14093b2a0 {
    Vec3_14093b2a0 pt;
    Vec3_14093b2a0 Support(const Vec3_14093b2a0&) const { return pt; }
};

extern Vec3_14093b2a0 FUN_1408cb860(const void* shape, const Vec3_14093b2a0& dir);
struct ShapeB_14093b2a0 {
    uint32_t headerData[3];
    AABB_14093b2a0 box;
    Vec3_14093b2a0 sweep1;
    Vec3_14093b2a0 sweep2;
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs aabb(s2))
Vec3_14093b2a0 ComputeSupportDiff_14093b2a0(const void* a, const ShapeB_14093b2a0& b, const Vec3_14093b2a0& dir) {
    Vec3_14093b2a0 supA = FUN_1408cb860(a, dir);
    Vec3_14093b2a0 negDir = -dir;
    Vec3_14093b2a0 supB = b.box.Support(negDir);
    if (b.sweep1.Dot(negDir) > 0.0f) supB += b.sweep1;
    if (b.sweep2.Dot(negDir) > 0.0f) supB += b.sweep2;
    return supA - supB;
}
}   // namespace f4m_14093b2a0

// @f4 0x14093b450
namespace f4m_14093b450 {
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
Vec3 FUN_1408cb860(void* owner, const Vec3* direction);
void FUN_1408cbc50(Vec3* result, const Vec3* first, const Vec3* second);

// Offsets a point against a direction relative to a placement.
Vec3 FUN_14093b450(void* owner, const Placement* placement, const Vec3* direction)
{
    Vec3 base = FUN_1408cb860(owner, direction);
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
}   // namespace f4m_14093b450

// @f4 0x14093b5f0
namespace f4m_14093b5f0 {
// Minkowski difference support mapping for normalized convex shape vs normalized dual-swept shape  // src: reasoned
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
extern "C" void FUN_1408cb860(NiPoint3* outSupport, const NormalizedBaseShape* shape, const NiPoint3& direction);

// ComputeNormalizedVsNormalizedDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeNormalizedVsNormalizedDualSweptMinkowskiSupport(
    const NormalizedBaseShape* shapeA,
    const DualSweptNormalizedShape* shapeB,
    const NiPoint3& direction) {
    NiPoint3 supportA;
    FUN_1408cb860(&supportA, shapeA, direction);

    NiPoint3 negDir = -direction;
    NiPoint3 supportB;
    FUN_1408cb860(&supportB, &shapeB->baseShape, -direction);

    if (shapeB->sweepAxis1.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis1;
    }
    if (shapeB->sweepAxis2.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis2;
    }

    return supportA - supportB;
}
}   // namespace f4m_14093b5f0

// @f4 0x14093b770
namespace f4m_14093b770 {
// Minkowski difference support mapping for normalized convex shape vs convex dual-swept shape  // src: reasoned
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
struct NormalizedShapeA;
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
extern "C" void FUN_1408cb860(NiPoint3* outSupport, const NormalizedShapeA* shapeA, const NiPoint3& direction);
// src: reasoned
extern "C" void FUN_1408cb980(NiPoint3* outSupport, const ConvexBaseShape* shapeB, NiPoint3 direction);

// ComputeNormalizedConvexVsConvexDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeNormalizedConvexVsConvexDualSweptMinkowskiSupport(
    const NormalizedShapeA* shapeA,
    const DualSweptConvexShape* shapeB,
    const NiPoint3& direction) {
    NiPoint3 supportA;
    FUN_1408cb860(&supportA, shapeA, direction);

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
}   // namespace f4m_14093b770

// @f4 0x14093b8f0
namespace f4m_14093b8f0 {
// Minkowski difference support mapping for normalized convex shape vs dual-swept shape  // src: reasoned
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
struct NormalizedShapeA;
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
extern "C" void FUN_1408cb860(NiPoint3* outSupport, const NormalizedShapeA* shapeA, const NiPoint3& direction);
// src: reasoned
extern "C" void FUN_1408cbe90(NiPoint3* outSupport, const SweptBaseShape* shapeB, NiPoint3 direction);

// ComputeNormalizedShapeDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeNormalizedShapeDualSweptMinkowskiSupport(
    const NormalizedShapeA* shapeA,
    const DualSweptShape* shapeB,
    const NiPoint3& direction) {
    NiPoint3 supportA;
    FUN_1408cb860(&supportA, shapeA, direction);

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
}   // namespace f4m_14093b8f0

// @f4 0x14093ba70
namespace f4m_14093ba70 {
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

Vec3 FUN_1408cb860(const void* source, const Vec3* direction);

// Offsets a point by each frame axis that faces against the direction, and subtracts it from a derived point.
Vec3 FUN_14093ba70(const void* source, const Frame* frame, const Vec3* direction)
{
    Vec3 base = FUN_1408cb860(source, direction);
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
}   // namespace f4m_14093ba70

// @f4 0x14093bd60
namespace f4m_14093bd60 {
struct Vec3_14093bd60 {
    float x;
    float y;
    float z;
    Vec3_14093bd60() {}
    Vec3_14093bd60(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_14093bd60 operator-() const { return Vec3_14093bd60(-x, -y, -z); }
    Vec3_14093bd60 operator-(const Vec3_14093bd60& o) const { return Vec3_14093bd60(x - o.x, y - o.y, z - o.z); }
    Vec3_14093bd60 operator+(const Vec3_14093bd60& o) const { return Vec3_14093bd60(x + o.x, y + o.y, z + o.z); }
    Vec3_14093bd60& operator+=(const Vec3_14093bd60& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_14093bd60& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_14093bd60& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_14093bd60 {
    Vec3_14093bd60 minPt;
    Vec3_14093bd60 maxPt;
    Vec3_14093bd60 Support(const Vec3_14093bd60& d) const {
        return Vec3_14093bd60(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_14093bd60 {
    Vec3_14093bd60 pt;
    Vec3_14093bd60 Support(const Vec3_14093bd60&) const { return pt; }
};

extern Vec3_14093bd60 FUN_1408cb860(const void* shape, const Vec3_14093bd60& dir);
struct ShapeB_14093bd60 {
    uint64_t headerData[1];
    AABB_14093bd60 box;
    Vec3_14093bd60 sweep1;
    Vec3_14093bd60 Support(const Vec3_14093bd60& d) const {
        Vec3_14093bd60 p = box.Support(d);
        if (sweep1.Dot(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs aabb(s1))
Vec3_14093bd60 ComputeSupportDiff_14093bd60(const void* a, const ShapeB_14093bd60& b, const Vec3_14093bd60& dir) {
    Vec3_14093bd60 supA = FUN_1408cb860(a, dir);
    Vec3_14093bd60 negDir = -dir;
    Vec3_14093bd60 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace f4m_14093bd60

// @f4 0x14093beb0
namespace f4m_14093beb0 {
struct Vec3_14093beb0 {
    float x;
    float y;
    float z;

    Vec3_14093beb0() {}
    Vec3_14093beb0(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri_14093beb0 {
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
    Vec3_14093beb0 normal;
};

extern "C" Vec3_14093beb0* FUN_1408cb860(Vec3_14093beb0* out, void* a2, const Vec3_14093beb0* dir);
extern "C" Vec3_14093beb0* FUN_1408cbc50(Vec3_14093beb0* out, const void* m, const Vec3_14093beb0* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3_14093beb0* FUN_14093beb0(Vec3_14093beb0* out, void* a2, const Tri_14093beb0* tri, const Vec3_14093beb0* dir) {
    Vec3_14093beb0 a;
    FUN_1408cb860(&a, a2, dir);
    Vec3_14093beb0 b;
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    Vec3_14093beb0 negDir(nx, ny, nz);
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
}   // namespace f4m_14093beb0

// @f4 0x14093bfe0
namespace f4m_14093bfe0 {
struct Vec3_14093bfe0 {
    float x;
    float y;
    float z;

    Vec3_14093bfe0() {}
    Vec3_14093bfe0(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri_14093bfe0 {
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
    Vec3_14093bfe0 normal;
};

extern "C" Vec3_14093bfe0* FUN_1408cb860(Vec3_14093bfe0* out, void* a2, const Vec3_14093bfe0* dir);
extern "C" Vec3_14093bfe0* FUN_1408cb980(Vec3_14093bfe0* out, const void* m, const Vec3_14093bfe0* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3_14093bfe0* FUN_14093bfe0(Vec3_14093bfe0* out, void* a2, const Tri_14093bfe0* tri, const Vec3_14093bfe0* dir) {
    Vec3_14093bfe0 a;
    FUN_1408cb860(&a, a2, dir);
    Vec3_14093bfe0 b;
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    Vec3_14093bfe0 negDir(nx, ny, nz);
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
}   // namespace f4m_14093bfe0
