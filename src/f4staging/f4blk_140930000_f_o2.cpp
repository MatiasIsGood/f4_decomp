// src/f4staging/f4blk_140930000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14093f000
namespace f4m_14093f000 {
// Generic: a point from one helper, offset by a second helper's result when a dot product is positive,
// and the difference written to the output.
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Context_record {
    uint32_t field_00;
    Vector3 field_04;
    uint32_t field_10;
    uint32_t field_14;
    uint32_t field_18;
    uint32_t field_1c;
    uint32_t field_20;
    Vector3 field_24;
};

void FUN_1408cbe90(Vector3* result, const void* context, const Vector3* point);
void FUN_1408cbe90(Vector3* result, const Vector3* origin, const Vector3* direction);

Vector3* FUN_14093f000(Vector3* result, const void* context, Context_record* record, const Vector3* input)
{
    Vector3 base;
    FUN_1408cbe90(&base, context, input);
    float negatedX = -input->x;
    float negatedY = -input->y;
    float negatedZ = -input->z;
    Vector3 negated = { negatedX, negatedY, negatedZ };
    Vector3 offset;
    FUN_1408cbe90(&offset, &record->field_04, &negated);
    if (record->field_24.x * negatedX + record->field_24.y * negatedY + record->field_24.z * negatedZ > 0.0f) {
        offset.x += record->field_24.x;
        offset.y += record->field_24.y;
        offset.z += record->field_24.z;
    }
    result->x = base.x - offset.x;
    result->y = base.y - offset.y;
    result->z = base.z - offset.z;
    return result;
}
}   // namespace f4m_14093f000

// @f4 0x14093f130
namespace f4m_14093f130 {
struct Vec3_14093f130 {
    float x;
    float y;
    float z;
    Vec3_14093f130() {}
    Vec3_14093f130(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_14093f130 operator-() const { return Vec3_14093f130(-x, -y, -z); }
    Vec3_14093f130 operator-(const Vec3_14093f130& o) const { return Vec3_14093f130(x - o.x, y - o.y, z - o.z); }
    Vec3_14093f130 operator+(const Vec3_14093f130& o) const { return Vec3_14093f130(x + o.x, y + o.y, z + o.z); }
    Vec3_14093f130& operator+=(const Vec3_14093f130& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_14093f130& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_14093f130& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_14093f130 {
    Vec3_14093f130 minPt;
    Vec3_14093f130 maxPt;
    Vec3_14093f130 Support(const Vec3_14093f130& d) const {
        return Vec3_14093f130(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_14093f130 {
    Vec3_14093f130 pt;
    Vec3_14093f130 Support(const Vec3_14093f130&) const { return pt; }
};

extern Vec3_14093f130 FUN_1408cbe90(const void* shape, const Vec3_14093f130& dir);
struct ShapeB_14093f130 {
    uint64_t headerData[1];
    Point_14093f130 base;
    Vec3_14093f130 sweep1;
    Vec3_14093f130 Support(const Vec3_14093f130& d) const {
        Vec3_14093f130 p = base.Support(d);
        if (sweep1.Dot(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs point(s1))
Vec3_14093f130 ComputeSupportDiff_14093f130(const void* a, const ShapeB_14093f130& b, const Vec3_14093f130& dir) {
    Vec3_14093f130 supA = FUN_1408cbe90(a, dir);
    Vec3_14093f130 negDir = -dir;
    Vec3_14093f130 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace f4m_14093f130

// @f4 0x14093f210
namespace f4m_14093f210 {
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

extern Vec3 FUN_1408cbe90(const void* shapeA, const Vec3& dir);

Vec3 FUN_14093f210(const void* shapeA, const BoxShape* box, const Vec3& dir) {
    Vec3 pointA = FUN_1408cbe90(shapeA, dir);
    Vec3 pointB = box->Support(-dir);
    return pointA - pointB;
}
}   // namespace f4m_14093f210

// @f4 0x14093f2d0
namespace f4m_14093f2d0 {
struct Point
{
    float x;
    float y;
    float z;

    Point() {}
    Point(float x, float y, float z) : x(x), y(y), z(z) {}

    Point operator-() const { return Point(-x, -y, -z); }
    Point operator-(const Point& other) const
    {
        return Point(x - other.x, y - other.y, z - other.z);
    }
};

struct FirstShape;
struct SecondShape;

Point FUN_1408cbe90(const FirstShape* shape, const Point& direction);
Point FUN_1408cbc50(const SecondShape* shape, const Point& direction);

Point FUN_14093f2d0(const FirstShape* first, const SecondShape* second, const Point& direction)
{
    Point firstPoint = FUN_1408cbe90(first, direction);
    Point opposite = -direction;
    Point secondPoint = FUN_1408cbc50(second, opposite);
    return firstPoint - secondPoint;
}
}   // namespace f4m_14093f2d0

// @f4 0x14093f380
namespace f4m_14093f380 {
struct Object;

struct Vector3 {
    float x;
    float y;
    float z;
};

void FUN_1408cbe90(Vector3* result, Object* object, const Vector3* vector);
void FUN_1408cb860(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 FUN_14093f380(Object* first, Object* second, const Vector3& vector)
{
    Vector3 base;
    FUN_1408cbe90(&base, first, &vector);
    Vector3 negated = { -vector.x, -vector.y, -vector.z };
    Vector3 offset;
    FUN_1408cb860(&offset, second, &negated);
    Vector3 result = { base.x - offset.x, base.y - offset.y, base.z - offset.z };
    return result;
}
}   // namespace f4m_14093f380

// @f4 0x14093f430
namespace f4m_14093f430 {
struct Object;

struct Vector3 {
    float x;
    float y;
    float z;
};

void FUN_1408cbe90(Vector3* result, Object* object, const Vector3* vector);
void FUN_1408cb980(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 FUN_14093f430(Object* first, Object* second, const Vector3& vector)
{
    Vector3 base;
    FUN_1408cbe90(&base, first, &vector);
    Vector3 negated = { -vector.x, -vector.y, -vector.z };
    Vector3 offset;
    FUN_1408cb980(&offset, second, &negated);
    Vector3 result = { base.x - offset.x, base.y - offset.y, base.z - offset.z };
    return result;
}
}   // namespace f4m_14093f430

// @f4 0x14093f4e0
namespace f4m_14093f4e0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
    float Dot(const NiPoint3& point) const {
        return x * point.x + y * point.y + z * point.z;
    }
    NiPoint3& operator+=(const NiPoint3& other) {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
};

namespace CombatMathUtilities {
    class Point {
    public:
        unsigned int shapeType;
        NiPoint3 position;
    };

    template <class Shape> class SweptShape {
    public:
        unsigned int shapeType;
        Shape shape;
        NiPoint3 sweep;
    };

    template <class Shape>
    NiPoint3 CalculateSupport(const SweptShape<Shape>& arSweptShape, const NiPoint3& arDirection);

    template <>
    // src: PC_PDB_2019 0x14093f4e0
    NiPoint3 CalculateSupport<Point>(const SweptShape<Point>& arSweptShape, const NiPoint3& arDirection)
    {
        NiPoint3 support = arSweptShape.shape.position;
        if (arSweptShape.sweep.Dot(arDirection) > 0.0f)
            support += arSweptShape.sweep;
        return support;
    }
}
}   // namespace f4m_14093f4e0

// @f4 0x14093f5c0
namespace f4m_14093f5c0 {
struct Vec3_14093f5c0 {
    float x;
    float y;
    float z;
    Vec3_14093f5c0() {}
    Vec3_14093f5c0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_14093f5c0 operator-() const { return Vec3_14093f5c0(-x, -y, -z); }
    Vec3_14093f5c0 operator-(const Vec3_14093f5c0& o) const { return Vec3_14093f5c0(x - o.x, y - o.y, z - o.z); }
    Vec3_14093f5c0 operator+(const Vec3_14093f5c0& o) const { return Vec3_14093f5c0(x + o.x, y + o.y, z + o.z); }
    Vec3_14093f5c0& operator+=(const Vec3_14093f5c0& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_14093f5c0& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_14093f5c0& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_14093f5c0 {
    Vec3_14093f5c0 minPt;
    Vec3_14093f5c0 maxPt;
    Vec3_14093f5c0 Support(const Vec3_14093f5c0& d) const {
        return Vec3_14093f5c0(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_14093f5c0 {
    Vec3_14093f5c0 pt;
    Vec3_14093f5c0 Support(const Vec3_14093f5c0&) const { return pt; }
};

struct ShapeA_14093f5c0 {
    uint32_t headerData[1];
    Vec3_14093f5c0 pt;
};
struct ShapeB_14093f5c0 {
    uint32_t headerData[3];
    AABB_14093f5c0 box;
    Vec3_14093f5c0 sweep1;
    Vec3_14093f5c0 sweep2;
};

// src: reasoned name (compute Minkowski support difference for point(s0) vs aabb(s2))
Vec3_14093f5c0 ComputeSupportDiff_14093f5c0(const ShapeA_14093f5c0& a, const ShapeB_14093f5c0& b, const Vec3_14093f5c0& dir) {
    Vec3_14093f5c0 supA = a.pt;
    Vec3_14093f5c0 negDir = -dir;
    Vec3_14093f5c0 supB = b.box.Support(negDir);
    if (b.sweep1.DotYXZ(negDir) > 0.0f) supB += b.sweep1;
    if (b.sweep2.DotYXZ(negDir) > 0.0f) supB += b.sweep2;
    return supA - supB;
}
}   // namespace f4m_14093f5c0

// @f4 0x14093f770
namespace f4m_14093f770 {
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
    if (arSweptShape.Translation.Dot(arDirection) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class T>
__forceinline NiPoint3 CalculateSupport(const SweptShape<T>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = CalculateSupport(arSweptShape.mShape, NiPoint3(arDirection));
    if (arSweptShape.Translation.Dot(arDirection) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class S1, class S2>
NiPoint3 CalculateSupport(const S1& arShape1, const S2& arShape2, const NiPoint3& arDirection);

// src: PC_PDB_2019 0x14093f770
template <>
NiPoint3 CalculateSupport<
    Point,
    SweptShape<SweptShape<Box> >>(
    const Point& arShape1,
    const SweptShape<SweptShape<Box> >& arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1 = GetPointSupport(arShape1);
    NiPoint3 support2 = CalculateSupport(arShape2, -arDirection);
    return support1 - support2;
}

}  // namespace CombatMathUtilities
}   // namespace f4m_14093f770

// @f4 0x14093f920
namespace f4m_14093f920 {
struct Vec3_14093f920 {
    float x;
    float y;
    float z;
    Vec3_14093f920() {}
    Vec3_14093f920(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_14093f920 operator-() const { return Vec3_14093f920(-x, -y, -z); }
    Vec3_14093f920 operator-(const Vec3_14093f920& o) const { return Vec3_14093f920(x - o.x, y - o.y, z - o.z); }
    Vec3_14093f920 operator+(const Vec3_14093f920& o) const { return Vec3_14093f920(x + o.x, y + o.y, z + o.z); }
    Vec3_14093f920& operator+=(const Vec3_14093f920& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_14093f920& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_14093f920& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_14093f920 {
    Vec3_14093f920 minPt;
    Vec3_14093f920 maxPt;
    Vec3_14093f920 Support(const Vec3_14093f920& d) const {
        return Vec3_14093f920(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_14093f920 {
    Vec3_14093f920 pt;
    Vec3_14093f920 Support(const Vec3_14093f920&) const { return pt; }
};

extern Vec3_14093f920 FUN_1408cb860(const void* shape, const Vec3_14093f920& dir);
struct ShapeA_14093f920 {
    uint32_t headerData[1];
    Vec3_14093f920 pt;
};
struct ShapeB_14093f920 {
    uint64_t headerData[1];
    uint32_t baseShape[9];
    Vec3_14093f920 sweep1;
    Vec3_14093f920 sweep2;
};

// src: reasoned name (compute Minkowski support difference for point(s0) vs ext(s2))
Vec3_14093f920 ComputeSupportDiff_14093f920(const ShapeA_14093f920& a, const ShapeB_14093f920& b, const Vec3_14093f920& dir) {
    Vec3_14093f920 supA = a.pt;
    Vec3_14093f920 negDir = -dir;
    Vec3_14093f920 supB = FUN_1408cb860(b.baseShape, Vec3_14093f920(negDir));
    if (b.sweep1.DotYXZ(negDir) > 0.0f) supB += b.sweep1;
    if (b.sweep2.DotYXZ(negDir) > 0.0f) supB += b.sweep2;
    return supA - supB;
}
}   // namespace f4m_14093f920

// @f4 0x14093fab0
namespace f4m_14093fab0 {
struct Vec3_14093fab0 {
    float x;
    float y;
    float z;
    Vec3_14093fab0() {}
    Vec3_14093fab0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_14093fab0 operator-() const { return Vec3_14093fab0(-x, -y, -z); }
    Vec3_14093fab0 operator-(const Vec3_14093fab0& o) const { return Vec3_14093fab0(x - o.x, y - o.y, z - o.z); }
    Vec3_14093fab0 operator+(const Vec3_14093fab0& o) const { return Vec3_14093fab0(x + o.x, y + o.y, z + o.z); }
    Vec3_14093fab0& operator+=(const Vec3_14093fab0& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_14093fab0& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_14093fab0& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_14093fab0 {
    Vec3_14093fab0 minPt;
    Vec3_14093fab0 maxPt;
    Vec3_14093fab0 Support(const Vec3_14093fab0& d) const {
        return Vec3_14093fab0(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_14093fab0 {
    Vec3_14093fab0 pt;
    Vec3_14093fab0 Support(const Vec3_14093fab0&) const { return pt; }
};

extern Vec3_14093fab0 FUN_1408cb980(const void* shape, const Vec3_14093fab0& dir);
struct ShapeA_14093fab0 {
    uint32_t headerData[1];
    Vec3_14093fab0 pt;
};
struct ShapeB_14093fab0 {
    uint64_t headerData[1];
    uint64_t baseShape[5];
    Vec3_14093fab0 sweep1;
    Vec3_14093fab0 sweep2;
};

// src: reasoned name (compute Minkowski support difference for point(s0) vs ext(s2))
Vec3_14093fab0 ComputeSupportDiff_14093fab0(const ShapeA_14093fab0& a, const ShapeB_14093fab0& b, const Vec3_14093fab0& dir) {
    Vec3_14093fab0 supA = a.pt;
    Vec3_14093fab0 negDir = -dir;
    Vec3_14093fab0 supB = FUN_1408cb980(b.baseShape, Vec3_14093fab0(negDir));
    if (b.sweep1.DotYXZ(negDir) > 0.0f) supB += b.sweep1;
    if (b.sweep2.DotYXZ(negDir) > 0.0f) supB += b.sweep2;
    return supA - supB;
}
}   // namespace f4m_14093fab0

// @f4 0x14093fc40
namespace f4m_14093fc40 {
struct Vec3_14093fc40 {
    float x;
    float y;
    float z;
    Vec3_14093fc40() {}
    Vec3_14093fc40(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_14093fc40 operator-() const { return Vec3_14093fc40(-x, -y, -z); }
    Vec3_14093fc40 operator-(const Vec3_14093fc40& o) const { return Vec3_14093fc40(x - o.x, y - o.y, z - o.z); }
    Vec3_14093fc40 operator+(const Vec3_14093fc40& o) const { return Vec3_14093fc40(x + o.x, y + o.y, z + o.z); }
    Vec3_14093fc40& operator+=(const Vec3_14093fc40& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_14093fc40& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_14093fc40& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_14093fc40 {
    Vec3_14093fc40 minPt;
    Vec3_14093fc40 maxPt;
    Vec3_14093fc40 Support(const Vec3_14093fc40& d) const {
        return Vec3_14093fc40(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_14093fc40 {
    Vec3_14093fc40 pt;
    Vec3_14093fc40 Support(const Vec3_14093fc40&) const { return pt; }
};

extern Vec3_14093fc40 FUN_1408cbe90(const void* shape, const Vec3_14093fc40& dir);
struct ShapeA_14093fc40 {
    uint32_t headerData[1];
    Vec3_14093fc40 pt;
};
struct ShapeB_14093fc40 {
    uint64_t headerData[1];
    uint64_t baseShape[4];
    Vec3_14093fc40 sweep1;
    Vec3_14093fc40 sweep2;
};

// src: reasoned name (compute Minkowski support difference for point(s0) vs ext(s2))
Vec3_14093fc40 ComputeSupportDiff_14093fc40(const ShapeA_14093fc40& a, const ShapeB_14093fc40& b, const Vec3_14093fc40& dir) {
    Vec3_14093fc40 supA = a.pt;
    Vec3_14093fc40 negDir = -dir;
    Vec3_14093fc40 supB = FUN_1408cbe90(b.baseShape, Vec3_14093fc40(negDir));
    if (b.sweep1.DotYXZ(negDir) > 0.0f) supB += b.sweep1;
    if (b.sweep2.DotYXZ(negDir) > 0.0f) supB += b.sweep2;
    return supA - supB;
}
}   // namespace f4m_14093fc40

// @f4 0x14093fdd0
namespace f4m_14093fdd0 {
struct Vec3_14093fdd0 {
    float x;
    float y;
    float z;
    Vec3_14093fdd0() {}
    Vec3_14093fdd0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_14093fdd0 operator-() const { return Vec3_14093fdd0(-x, -y, -z); }
    Vec3_14093fdd0 operator-(const Vec3_14093fdd0& o) const { return Vec3_14093fdd0(x - o.x, y - o.y, z - o.z); }
    Vec3_14093fdd0 operator+(const Vec3_14093fdd0& o) const { return Vec3_14093fdd0(x + o.x, y + o.y, z + o.z); }
    Vec3_14093fdd0& operator+=(const Vec3_14093fdd0& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_14093fdd0& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_14093fdd0& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_14093fdd0 {
    Vec3_14093fdd0 minPt;
    Vec3_14093fdd0 maxPt;
    Vec3_14093fdd0 Support(const Vec3_14093fdd0& d) const {
        return Vec3_14093fdd0(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_14093fdd0 {
    Vec3_14093fdd0 pt;
    Vec3_14093fdd0 Support(const Vec3_14093fdd0&) const { return pt; }
};

struct ShapeA_14093fdd0 {
    uint32_t headerData[1];
    Vec3_14093fdd0 pt;
};
struct ShapeB_14093fdd0 {
    uint32_t headerData[3];
    Vec3_14093fdd0 pt;
    Vec3_14093fdd0 sweep1;
    Vec3_14093fdd0 sweep2;
};

// src: reasoned name (compute Minkowski support difference for point(s0) vs point(s2))
Vec3_14093fdd0 ComputeSupportDiff_14093fdd0(const ShapeA_14093fdd0& a, const ShapeB_14093fdd0& b, const Vec3_14093fdd0& dir) {
    Vec3_14093fdd0 supA = a.pt;
    Vec3_14093fdd0 negDir = -dir;
    Vec3_14093fdd0 supB = b.pt;
    if (b.sweep1.DotYXZ(negDir) > 0.0f) supB += b.sweep1;
    if (b.sweep2.DotYXZ(negDir) > 0.0f) supB += b.sweep2;
    return supA - supB;
}
}   // namespace f4m_14093fdd0
