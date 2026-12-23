// src/f4staging/f4blk_140930000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14093d170
namespace f4m_14093d170 {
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

Vec3 FUN_1408cb980(const void* source, const Vec3* direction);

// Offsets a point by each frame axis that faces against the direction, and subtracts it from a derived point.
Vec3 FUN_14093d170(const void* source, const Frame* frame, const Vec3* direction)
{
    Vec3 base = FUN_1408cb980(source, direction);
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
}   // namespace f4m_14093d170

// @f4 0x14093d460
namespace f4m_14093d460 {
struct Vec3_14093d460 {
    float x;
    float y;
    float z;
    Vec3_14093d460() {}
    Vec3_14093d460(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_14093d460 operator-() const { return Vec3_14093d460(-x, -y, -z); }
    Vec3_14093d460 operator-(const Vec3_14093d460& o) const { return Vec3_14093d460(x - o.x, y - o.y, z - o.z); }
    Vec3_14093d460 operator+(const Vec3_14093d460& o) const { return Vec3_14093d460(x + o.x, y + o.y, z + o.z); }
    Vec3_14093d460& operator+=(const Vec3_14093d460& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_14093d460& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_14093d460& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_14093d460 {
    Vec3_14093d460 minPt;
    Vec3_14093d460 maxPt;
    Vec3_14093d460 Support(const Vec3_14093d460& d) const {
        return Vec3_14093d460(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_14093d460 {
    Vec3_14093d460 pt;
    Vec3_14093d460 Support(const Vec3_14093d460&) const { return pt; }
};

extern Vec3_14093d460 FUN_1408cb980(const void* shape, const Vec3_14093d460& dir);
struct ShapeB_14093d460 {
    uint64_t headerData[1];
    AABB_14093d460 box;
    Vec3_14093d460 sweep1;
    Vec3_14093d460 Support(const Vec3_14093d460& d) const {
        Vec3_14093d460 p = box.Support(d);
        if (sweep1.Dot(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs aabb(s1))
Vec3_14093d460 ComputeSupportDiff_14093d460(const void* a, const ShapeB_14093d460& b, const Vec3_14093d460& dir) {
    Vec3_14093d460 supA = FUN_1408cb980(a, dir);
    Vec3_14093d460 negDir = -dir;
    Vec3_14093d460 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace f4m_14093d460

// @f4 0x14093d5b0
namespace f4m_14093d5b0 {
struct Vec3_14093d5b0 {
    float x;
    float y;
    float z;

    Vec3_14093d5b0() {}
    Vec3_14093d5b0(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri_14093d5b0 {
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
    Vec3_14093d5b0 normal;
};

extern "C" Vec3_14093d5b0* FUN_1408cb980(Vec3_14093d5b0* out, void* a2, const Vec3_14093d5b0* dir);
extern "C" Vec3_14093d5b0* FUN_1408cbc50(Vec3_14093d5b0* out, const void* m, const Vec3_14093d5b0* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3_14093d5b0* FUN_14093d5b0(Vec3_14093d5b0* out, void* a2, const Tri_14093d5b0* tri, const Vec3_14093d5b0* dir) {
    Vec3_14093d5b0 a;
    FUN_1408cb980(&a, a2, dir);
    Vec3_14093d5b0 b;
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    Vec3_14093d5b0 negDir(nx, ny, nz);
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
}   // namespace f4m_14093d5b0

// @f4 0x14093d6e0
namespace f4m_14093d6e0 {
struct Vec3_14093d6e0 {
    float x;
    float y;
    float z;

    Vec3_14093d6e0() {}
    Vec3_14093d6e0(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri_14093d6e0 {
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
    Vec3_14093d6e0 normal;
};

extern "C" Vec3_14093d6e0* FUN_1408cb980(Vec3_14093d6e0* out, void* a2, const Vec3_14093d6e0* dir);
extern "C" Vec3_14093d6e0* FUN_1408cb860(Vec3_14093d6e0* out, const void* m, const Vec3_14093d6e0* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3_14093d6e0* FUN_14093d6e0(Vec3_14093d6e0* out, void* a2, const Tri_14093d6e0* tri, const Vec3_14093d6e0* dir) {
    Vec3_14093d6e0 a;
    FUN_1408cb980(&a, a2, dir);
    Vec3_14093d6e0 b;
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    Vec3_14093d6e0 negDir(nx, ny, nz);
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
}   // namespace f4m_14093d6e0

// @f4 0x14093d810
namespace f4m_14093d810 {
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

void FUN_1408cb980(Vector3* result, const void* context, const Vector3* direction);
void FUN_1408cb980(Vector3* result, const void* block, const Vector3* direction);

// Subtracts a projected vector from a callee-built vector, adding a normal when it faces the direction.
Vector3 FUN_14093d810(const void* context, const Planes* planes, const Vector3* direction) {
    Vector3 start;
    FUN_1408cb980(&start, context, direction);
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
}   // namespace f4m_14093d810

// @f4 0x14093d940
namespace f4m_14093d940 {
struct Vec3_14093d940 {
    float x;
    float y;
    float z;

    Vec3_14093d940() {}
    Vec3_14093d940(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri_14093d940 {
    uint32_t u00;
    uint32_t m00;
    uint32_t m04;
    uint32_t m08;
    uint32_t m0c;
    uint32_t m10;
    uint32_t m14;
    uint32_t m18;
    uint32_t m1c;
    Vec3_14093d940 normal;
};

extern "C" Vec3_14093d940* FUN_1408cb980(Vec3_14093d940* out, void* a2, const Vec3_14093d940* dir);
extern "C" Vec3_14093d940* FUN_1408cbe90(Vec3_14093d940* out, const void* m, const Vec3_14093d940* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3_14093d940* FUN_14093d940(Vec3_14093d940* out, void* a2, const Tri_14093d940* tri, const Vec3_14093d940* dir) {
    Vec3_14093d940 a;
    FUN_1408cb980(&a, a2, dir);
    Vec3_14093d940 b;
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    Vec3_14093d940 negDir(nx, ny, nz);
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
}   // namespace f4m_14093d940

// @f4 0x14093da70
namespace f4m_14093da70 {
struct Vec3_14093da70 {
    float x;
    float y;
    float z;
    Vec3_14093da70() {}
    Vec3_14093da70(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_14093da70 operator-() const { return Vec3_14093da70(-x, -y, -z); }
    Vec3_14093da70 operator-(const Vec3_14093da70& o) const { return Vec3_14093da70(x - o.x, y - o.y, z - o.z); }
    Vec3_14093da70 operator+(const Vec3_14093da70& o) const { return Vec3_14093da70(x + o.x, y + o.y, z + o.z); }
    Vec3_14093da70& operator+=(const Vec3_14093da70& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_14093da70& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_14093da70& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_14093da70 {
    Vec3_14093da70 minPt;
    Vec3_14093da70 maxPt;
    Vec3_14093da70 Support(const Vec3_14093da70& d) const {
        return Vec3_14093da70(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_14093da70 {
    Vec3_14093da70 pt;
    Vec3_14093da70 Support(const Vec3_14093da70&) const { return pt; }
};

extern Vec3_14093da70 FUN_1408cb980(const void* shape, const Vec3_14093da70& dir);
struct ShapeB_14093da70 {
    uint64_t headerData[1];
    Point_14093da70 base;
    Vec3_14093da70 sweep1;
    Vec3_14093da70 Support(const Vec3_14093da70& d) const {
        Vec3_14093da70 p = base.Support(d);
        if (sweep1.Dot(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs point(s1))
Vec3_14093da70 ComputeSupportDiff_14093da70(const void* a, const ShapeB_14093da70& b, const Vec3_14093da70& dir) {
    Vec3_14093da70 supA = FUN_1408cb980(a, dir);
    Vec3_14093da70 negDir = -dir;
    Vec3_14093da70 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace f4m_14093da70

// @f4 0x14093db50
namespace f4m_14093db50 {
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

extern Vec3 FUN_1408cb980(const void* shapeA, const Vec3& dir);

Vec3 FUN_14093db50(const void* shapeA, const BoxShape* box, const Vec3& dir) {
    Vec3 pointA = FUN_1408cb980(shapeA, dir);
    Vec3 pointB = box->Support(-dir);
    return pointA - pointB;
}

}   // namespace f4m_14093db50

// @f4 0x14093dc10
namespace f4m_14093dc10 {
struct Object;

struct Vector3 {
    float x;
    float y;
    float z;
};

void FUN_1408cb980(Vector3* result, Object* object, const Vector3* vector);
void FUN_1408cbc50(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 FUN_14093dc10(Object* first, Object* second, const Vector3& vector)
{
    Vector3 base;
    FUN_1408cb980(&base, first, &vector);
    Vector3 negated = { -vector.x, -vector.y, -vector.z };
    Vector3 offset;
    FUN_1408cbc50(&offset, second, &negated);
    Vector3 result = { base.x - offset.x, base.y - offset.y, base.z - offset.z };
    return result;
}
}   // namespace f4m_14093dc10

// @f4 0x14093dcc0
namespace f4m_14093dcc0 {
struct Vec3_14093dcc0
{
    float x, y, z;
};

Vec3_14093dcc0* FUN_1408cb980(Vec3_14093dcc0* result, void* a, const Vec3_14093dcc0* v);
Vec3_14093dcc0* FUN_1408cb860(Vec3_14093dcc0* result, void* b, const Vec3_14093dcc0* v);

Vec3_14093dcc0* FUN_14093dcc0(Vec3_14093dcc0* result, void* a, void* b, const Vec3_14093dcc0* v)
{
    Vec3_14093dcc0 first;
    FUN_1408cb980(&first, a, v);
    Vec3_14093dcc0 negated = { -v->x, -v->y, -v->z };
    Vec3_14093dcc0 second;
    FUN_1408cb860(&second, b, &negated);
    result->x = first.x - second.x;
    result->y = first.y - second.y;
    result->z = first.z - second.z;
    return result;
}
}   // namespace f4m_14093dcc0

// @f4 0x14093dd70
namespace f4m_14093dd70 {
struct Object;

struct Vector3 {
    float x;
    float y;
    float z;
};

void FUN_1408cb980(Vector3* result, Object* object, const Vector3* vector);
void FUN_1408cbe90(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 FUN_14093dd70(Object* first, Object* second, const Vector3& vector)
{
    Vector3 base;
    FUN_1408cb980(&base, first, &vector);
    Vector3 negated = { -vector.x, -vector.y, -vector.z };
    Vector3 offset;
    FUN_1408cbe90(&offset, second, &negated);
    Vector3 result = { base.x - offset.x, base.y - offset.y, base.z - offset.z };
    return result;
}
}   // namespace f4m_14093dd70

// @f4 0x14093df20
namespace f4m_14093df20 {
struct Vec3 { float x; float y; float z; };
struct Arg2 {
    float f00; float f04; float f08; float f0c;
    float f10; float f14; float f18; float f1c;
    float f20; float f24; float f28; float f2c;
};
void FUN_1408cbe90(Vec3* out, float* a, Vec3* dir);

Vec3* FUN_14093df20(Vec3* out, Arg2* a, Vec3* dir)
{
    FUN_1408cbe90(out, &a->f04, dir);
    float dot = a->f24 * dir->x + a->f28 * dir->y + a->f2c * dir->z;
    if (dot > 0.0f) {
        float& yr = out->y;
        float yv = yr;
        out->x += a->f24;
        yr = a->f28 + yv;
        __m128 vz = _mm_load_ss(&a->f2c);
        vz = _mm_add_ss(vz, _mm_load_ss(&out->z));
        _mm_store_ss(&out->z, vz);
    }
    return out;
}
}   // namespace f4m_14093df20

// @f4 0x14093dfb0
namespace f4m_14093dfb0 {
struct Point3 {
    Point3() {}
    Point3(float x, float y, float z) : x(x), y(y), z(z) {}

    Point3 operator-() const { return Point3(-x, -y, -z); }
    Point3 operator-(const Point3& other) const { return Point3(x - other.x, y - other.y, z - other.z); }

    float x;
    float y;
    float z;
};

struct Shape;

// The point of a shape that lies furthest along a direction.
Point3 FUN_1408cbe90(const Shape& shape, const Point3& direction);

// The furthest point of the first shape along the direction minus the furthest point of the second shape against
// it.
Point3 FUN_14093dfb0(const Shape& first, const Shape& second, const Point3& direction)
{
    Point3 firstPoint = FUN_1408cbe90(first, direction);
    Point3 secondPoint = FUN_1408cbe90(second, -direction);
    return firstPoint - secondPoint;
}
}   // namespace f4m_14093dfb0
