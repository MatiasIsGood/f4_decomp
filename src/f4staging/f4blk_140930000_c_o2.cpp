// src/f4staging/f4blk_140930000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14093c110
namespace f4m_14093c110 {
struct Vec3_14093c110 {
    float x;
    float y;
    float z;

    Vec3_14093c110() {}
    Vec3_14093c110(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri_14093c110 {
    uint32_t u00;
    uint32_t m00;
    uint32_t m04;
    uint32_t m08;
    uint32_t m0c;
    uint32_t m10;
    uint32_t m14;
    uint32_t m18;
    uint32_t m1c;
    Vec3_14093c110 normal;
};

extern "C" Vec3_14093c110* FUN_1408cb860(Vec3_14093c110* out, void* a2, const Vec3_14093c110* dir);
extern "C" Vec3_14093c110* FUN_1408cbe90(Vec3_14093c110* out, const void* m, const Vec3_14093c110* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3_14093c110* FUN_14093c110(Vec3_14093c110* out, void* a2, const Tri_14093c110* tri, const Vec3_14093c110* dir) {
    Vec3_14093c110 a;
    FUN_1408cb860(&a, a2, dir);
    Vec3_14093c110 b;
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    Vec3_14093c110 negDir(nx, ny, nz);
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
}   // namespace f4m_14093c110

// @f4 0x14093c240
namespace f4m_14093c240 {
struct Vec3_14093c240 {
    float x;
    float y;
    float z;
    Vec3_14093c240() {}
    Vec3_14093c240(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_14093c240 operator-() const { return Vec3_14093c240(-x, -y, -z); }
    Vec3_14093c240 operator-(const Vec3_14093c240& o) const { return Vec3_14093c240(x - o.x, y - o.y, z - o.z); }
    Vec3_14093c240 operator+(const Vec3_14093c240& o) const { return Vec3_14093c240(x + o.x, y + o.y, z + o.z); }
    Vec3_14093c240& operator+=(const Vec3_14093c240& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_14093c240& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_14093c240& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_14093c240 {
    Vec3_14093c240 minPt;
    Vec3_14093c240 maxPt;
    Vec3_14093c240 Support(const Vec3_14093c240& d) const {
        return Vec3_14093c240(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_14093c240 {
    Vec3_14093c240 pt;
    Vec3_14093c240 Support(const Vec3_14093c240&) const { return pt; }
};

extern Vec3_14093c240 FUN_1408cb860(const void* shape, const Vec3_14093c240& dir);
struct ShapeB_14093c240 {
    uint64_t headerData[1];
    Point_14093c240 base;
    Vec3_14093c240 sweep1;
    Vec3_14093c240 Support(const Vec3_14093c240& d) const {
        Vec3_14093c240 p = base.Support(d);
        if (sweep1.Dot(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs point(s1))
Vec3_14093c240 ComputeSupportDiff_14093c240(const void* a, const ShapeB_14093c240& b, const Vec3_14093c240& dir) {
    Vec3_14093c240 supA = FUN_1408cb860(a, dir);
    Vec3_14093c240 negDir = -dir;
    Vec3_14093c240 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace f4m_14093c240

// @f4 0x14093c490
namespace f4m_14093c490 {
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

extern Vec3 FUN_1408cb860(const void* shapeA, const Vec3& dir);

Vec3 FUN_14093c490(const void* shapeA, const BoxShape* box, const Vec3& dir) {
    Vec3 pointA = FUN_1408cb860(shapeA, dir);
    Vec3 pointB = box->Support(-dir);
    return pointA - pointB;
}

}   // namespace f4m_14093c490

// @f4 0x14093c550
namespace f4m_14093c550 {
struct Object;

struct Vector3 {
    float x;
    float y;
    float z;
};

void FUN_1408cb860(Vector3* result, Object* object, const Vector3* vector);
void FUN_1408cbc50(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 FUN_14093c550(Object* first, Object* second, const Vector3& vector)
{
    Vector3 base;
    FUN_1408cb860(&base, first, &vector);
    Vector3 negated = { -vector.x, -vector.y, -vector.z };
    Vector3 offset;
    FUN_1408cbc50(&offset, second, &negated);
    Vector3 result = { base.x - offset.x, base.y - offset.y, base.z - offset.z };
    return result;
}
}   // namespace f4m_14093c550

// @f4 0x14093c600
namespace f4m_14093c600 {
struct Vec146 {
    float x;
    float y;
    float z;
};

extern void FUN_1408cb860(void*, void*, void*);
extern void FUN_1408cb980(void*, void*, void*);

Vec146 FUN_14093c600(void* p2, void* p3, Vec146* v)
{
    Vec146 o1;
    FUN_1408cb860(&o1, p2, v);
    Vec146 o2;
    o2.x = -v->x;
    o2.y = -v->y;
    o2.z = -v->z;
    Vec146 o3;
    FUN_1408cb980(&o3, p3, &o2);
    Vec146 r;
    r.x = o1.x - o3.x;
    r.y = o1.y - o3.y;
    r.z = o1.z - o3.z;
    return r;
}
}   // namespace f4m_14093c600

// @f4 0x14093c6b0
namespace f4m_14093c6b0 {
struct Object;

struct Vector3 {
    float x;
    float y;
    float z;
};

void FUN_1408cb860(Vector3* result, Object* object, const Vector3* vector);
void FUN_1408cbe90(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 FUN_14093c6b0(Object* first, Object* second, const Vector3& vector)
{
    Vector3 base;
    FUN_1408cb860(&base, first, &vector);
    Vector3 negated = { -vector.x, -vector.y, -vector.z };
    Vector3 offset;
    FUN_1408cbe90(&offset, second, &negated);
    Vector3 result = { base.x - offset.x, base.y - offset.y, base.z - offset.z };
    return result;
}
}   // namespace f4m_14093c6b0

// @f4 0x14093c860
namespace f4m_14093c860 {
// src: reasoned name. Three floats.
struct Float3 {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

// src: reasoned name. A shape with a part at +4 and a direction at +0x2c.
struct DirectedShape2c {
    uint32_t unk00;      // 00
    char part[0x28];     // 04
    Float3 direction;    // 2C
};

Float3* FUN_1408cb980(Float3* result, void* part, const Float3* along);  // the part's extreme point along the vector

// src: reasoned name (one instance of a template). The shape's extreme point along the vector: the part's own, moved
// by the direction when the direction points along the vector.
Float3* FUN_14093c860(Float3* result, void* object, const Float3* along)
{
    DirectedShape2c* shape = static_cast<DirectedShape2c*>(object);
    FUN_1408cb980(result, shape->part, along);
    if (shape->direction.x * along->x + shape->direction.y * along->y + shape->direction.z * along->z > 0.0f) {
        result->x += shape->direction.x;
        result->y += shape->direction.y;
        result->z += shape->direction.z;
    }
    return result;
}
}   // namespace f4m_14093c860

// @f4 0x14093c8f0
namespace f4m_14093c8f0 {
struct Object;

struct Vector3 {
    float x;
    float y;
    float z;
};

void FUN_1408cb980(Vector3* result, Object* object, const Vector3* vector);
void FUN_1408cb980(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 FUN_14093c8f0(Object* first, Object* second, const Vector3& vector)
{
    Vector3 base;
    FUN_1408cb980(&base, first, &vector);
    Vector3 negated = { -vector.x, -vector.y, -vector.z };
    Vector3 offset;
    FUN_1408cb980(&offset, second, &negated);
    Vector3 result = { base.x - offset.x, base.y - offset.y, base.z - offset.z };
    return result;
}
}   // namespace f4m_14093c8f0

// @f4 0x14093c9a0
namespace f4m_14093c9a0 {
struct Vec3_14093c9a0 {
    float x;
    float y;
    float z;
    Vec3_14093c9a0() {}
    Vec3_14093c9a0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_14093c9a0 operator-() const { return Vec3_14093c9a0(-x, -y, -z); }
    Vec3_14093c9a0 operator-(const Vec3_14093c9a0& o) const { return Vec3_14093c9a0(x - o.x, y - o.y, z - o.z); }
    Vec3_14093c9a0 operator+(const Vec3_14093c9a0& o) const { return Vec3_14093c9a0(x + o.x, y + o.y, z + o.z); }
    Vec3_14093c9a0& operator+=(const Vec3_14093c9a0& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_14093c9a0& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_14093c9a0& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_14093c9a0 {
    Vec3_14093c9a0 minPt;
    Vec3_14093c9a0 maxPt;
    Vec3_14093c9a0 Support(const Vec3_14093c9a0& d) const {
        return Vec3_14093c9a0(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_14093c9a0 {
    Vec3_14093c9a0 pt;
    Vec3_14093c9a0 Support(const Vec3_14093c9a0&) const { return pt; }
};

extern Vec3_14093c9a0 FUN_1408cb980(const void* shape, const Vec3_14093c9a0& dir);
struct ShapeB_14093c9a0 {
    uint32_t headerData[3];
    AABB_14093c9a0 box;
    Vec3_14093c9a0 sweep1;
    Vec3_14093c9a0 sweep2;
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs aabb(s2))
Vec3_14093c9a0 ComputeSupportDiff_14093c9a0(const void* a, const ShapeB_14093c9a0& b, const Vec3_14093c9a0& dir) {
    Vec3_14093c9a0 supA = FUN_1408cb980(a, dir);
    Vec3_14093c9a0 negDir = -dir;
    Vec3_14093c9a0 supB = b.box.Support(negDir);
    if (b.sweep1.Dot(negDir) > 0.0f) supB += b.sweep1;
    if (b.sweep2.Dot(negDir) > 0.0f) supB += b.sweep2;
    return supA - supB;
}
}   // namespace f4m_14093c9a0

// @f4 0x14093cb50
namespace f4m_14093cb50 {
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
Vec3 FUN_1408cb980(void* owner, const Vec3* direction);
void FUN_1408cbc50(Vec3* result, const Vec3* first, const Vec3* second);

// Offsets a point against a direction relative to a placement.
Vec3 FUN_14093cb50(void* owner, const Placement* placement, const Vec3* direction)
{
    Vec3 base = FUN_1408cb980(owner, direction);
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
}   // namespace f4m_14093cb50

// @f4 0x14093ccf0
namespace f4m_14093ccf0 {
// Minkowski difference support mapping for convex shape vs normalized dual-swept shape  // src: reasoned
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
struct ConvexShapeA;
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
extern "C" void FUN_1408cb980(NiPoint3* outSupport, const ConvexShapeA* shapeA, const NiPoint3& direction);
// src: reasoned
extern "C" void FUN_1408cb860(NiPoint3* outSupport, const NormalizedBaseShape* shapeB, NiPoint3 direction);

// ComputeConvexVsNormalizedDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeConvexVsNormalizedDualSweptMinkowskiSupport(
    const ConvexShapeA* shapeA,
    const DualSweptNormalizedShape* shapeB,
    const NiPoint3& direction) {
    NiPoint3 supportA;
    FUN_1408cb980(&supportA, shapeA, direction);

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
}   // namespace f4m_14093ccf0

// @f4 0x14093ce70
namespace f4m_14093ce70 {
// Minkowski difference support mapping for convex shape vs convex dual-swept shape  // src: reasoned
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
extern "C" void FUN_1408cb980(NiPoint3* outSupport, const ConvexBaseShape* shape, const NiPoint3& direction);

// ComputeConvexVsConvexDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeConvexVsConvexDualSweptMinkowskiSupport(
    const ConvexBaseShape* shapeA,
    const DualSweptConvexShape* shapeB,
    const NiPoint3& direction) {
    NiPoint3 supportA;
    FUN_1408cb980(&supportA, shapeA, direction);

    NiPoint3 negDir = -direction;
    NiPoint3 supportB;
    FUN_1408cb980(&supportB, &shapeB->baseShape, -direction);

    if (shapeB->sweepAxis1.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis1;
    }
    if (shapeB->sweepAxis2.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis2;
    }

    return supportA - supportB;
}
}   // namespace f4m_14093ce70

// @f4 0x14093cff0
namespace f4m_14093cff0 {
// Minkowski difference support mapping for GJK collision shapes  // src: reasoned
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

struct ConvexShapeA;
struct SweptBaseShape {
    uint64_t shapeWords[4];
};

struct ExtrudedShapeB {
    uint64_t headerWord00;
    SweptBaseShape baseShape;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

extern "C" void FUN_1408cb980(NiPoint3* outSupport, const ConvexShapeA* shapeA, const NiPoint3& direction);
extern "C" void FUN_1408cbe90(NiPoint3* outSupport, const SweptBaseShape* shapeB, NiPoint3 direction);

// ComputeMinkowskiSupport  // src: reasoned
NiPoint3 ComputeMinkowskiSupport(
    const ConvexShapeA* shapeA,
    const ExtrudedShapeB* shapeB,
    const NiPoint3& direction) {
    NiPoint3 supportA;
    FUN_1408cb980(&supportA, shapeA, direction);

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
}   // namespace f4m_14093cff0
