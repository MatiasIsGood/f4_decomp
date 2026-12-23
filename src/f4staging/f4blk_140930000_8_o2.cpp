// src/f4staging/f4blk_140930000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x140938050
namespace f4m_140938050 {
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

Float3* FUN_1409407f0(Float3* result, void* part, const Float3* along);  // the part's extreme point along the vector

// src: reasoned name (one instance of a template). The shape's extreme point along the vector: the part's own, moved
// by the direction when the direction points along the vector.
Float3* FUN_140938050(Float3* result, void* object, const Float3* along)
{
    DirectedShape28* shape = static_cast<DirectedShape28*>(object);
    FUN_1409407f0(result, shape->part, along);
    if (shape->direction.x * along->x + shape->direction.y * along->y + shape->direction.z * along->z > 0.0f) {
        result->x += shape->direction.x;
        result->y += shape->direction.y;
        result->z += shape->direction.z;
    }
    return result;
}
}   // namespace f4m_140938050

// @f4 0x1409382c0
namespace f4m_1409382c0 {
// src: PDB 1.10.155
namespace CombatMathUtilities
{
struct NiPoint3
{
    float x;
    float y;
    float z;
};

// src: PDB 1.10.155
struct AABB
{
    NiPoint3 Min;
    NiPoint3 Max;
};

// src: PDB 1.10.155
template <typename Shape>
struct SweptShape
{
    uint32_t m_unk000;
    uint32_t m_unk004;
    Shape mShape;
    NiPoint3 Translation;
};
} // namespace CombatMathUtilities

// Support point of the swept shape in the direction of travel: the far extent of
// the box for every axis that the move advances along, plus the translation when
// the move carries the shape forward.  // src: PDB 1.10.155
CombatMathUtilities::NiPoint3* FUN_1409382c0(CombatMathUtilities::NiPoint3* apResult,
                                             const CombatMathUtilities::SweptShape<CombatMathUtilities::AABB>* apSweptShape,
                                             const CombatMathUtilities::NiPoint3* apDirection)
{
    const CombatMathUtilities::AABB& rShape = apSweptShape->mShape;

    float fDirectionZ = apDirection->z;
    float fBoundZ = fDirectionZ > 0.0f ? rShape.Max.z : rShape.Min.z;

    float fDirectionY = apDirection->y;
    float fBoundY = fDirectionY > 0.0f ? rShape.Max.y : rShape.Min.y;

    float fDirectionX = apDirection->x;
    float fBoundX = fDirectionX > 0.0f ? rShape.Max.x : rShape.Min.x;

    float fTranslationX = apSweptShape->Translation.x;
    float fTranslationY = apSweptShape->Translation.y;
    float fTranslationZ = apSweptShape->Translation.z;

    apResult->x = fBoundX;
    apResult->y = fBoundY;
    apResult->z = fBoundZ;

    // The translation only pushes the extent outward when the shape moves along the direction.
    if (fTranslationX * fDirectionX + fTranslationY * fDirectionY + fTranslationZ * fDirectionZ > 0.0f)
    {
        apResult->x = fTranslationX + fBoundX;
        apResult->y = fTranslationY + fBoundY;
        apResult->z = fTranslationZ + fBoundZ;
    }

    return apResult;
}
}   // namespace f4m_1409382c0

// @f4 0x1409383b0
namespace f4m_1409383b0 {
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator-(const NiPoint3& o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
    NiPoint3& operator+=(const NiPoint3& o)
    {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
    float Dot(const NiPoint3& o) const { return x * o.x + y * o.y + z * o.z; }
};

// Axis-aligned box shape: support point is the corner furthest along the direction.
struct BoxShape
{
    uint32_t type;
    NiPoint3 min;
    NiPoint3 max;

    NiPoint3 GetSupport(const NiPoint3& dir) const
    {
        return NiPoint3(dir.x > 0.0f ? max.x : min.x, dir.y > 0.0f ? max.y : min.y, dir.z > 0.0f ? max.z : min.z);
    }
};

// A shape swept along a vector.
template <class T>
struct SweptShape
{
    uint32_t type;
    T shape;
    NiPoint3 sweep;

    NiPoint3 GetSupport(const NiPoint3& dir) const
    {
        NiPoint3 support = shape.GetSupport(dir);
        if (sweep.Dot(dir) > 0.0f)
            support += sweep;
        return support;
    }
};

// Support point of the Minkowski difference box - twice-swept box along dir.
NiPoint3 FUN_1409383b0(const BoxShape& a, const SweptShape<SweptShape<BoxShape> >& b, const NiPoint3& dir)
{
    NiPoint3 supportA = a.GetSupport(dir);
    NiPoint3 supportB = b.GetSupport(-dir);
    return supportA - supportB;
}
}   // namespace f4m_1409383b0

// @f4 0x140938590
namespace f4m_140938590 {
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

// src: PC_PDB_2019 0x140938590
template <>
NiPoint3 CalculateSupport<
    AABB,
    SweptShape<SweptShape<Box> >>(
    const AABB& arShape1,
    const SweptShape<SweptShape<Box> >& arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1 = CalculateSupport(arShape1, arDirection);
    NiPoint3 support2 = CalculateSupport(arShape2, -arDirection);
    return support1 - support2;
}

}  // namespace CombatMathUtilities
}   // namespace f4m_140938590

// @f4 0x140938760
namespace f4m_140938760 {
struct Vec3_140938760 {
    float x;
    float y;
    float z;
    Vec3_140938760() {}
    Vec3_140938760(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_140938760 operator-() const { return Vec3_140938760(-x, -y, -z); }
    Vec3_140938760 operator-(const Vec3_140938760& o) const { return Vec3_140938760(x - o.x, y - o.y, z - o.z); }
    Vec3_140938760 operator+(const Vec3_140938760& o) const { return Vec3_140938760(x + o.x, y + o.y, z + o.z); }
    Vec3_140938760& operator+=(const Vec3_140938760& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_140938760& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_140938760& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_140938760 {
    Vec3_140938760 minPt;
    Vec3_140938760 maxPt;
    Vec3_140938760 Support(const Vec3_140938760& d) const {
        return Vec3_140938760(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_140938760 {
    Vec3_140938760 pt;
    Vec3_140938760 Support(const Vec3_140938760&) const { return pt; }
};

extern Vec3_140938760 FUN_1408cb860(const void* shape, const Vec3_140938760& dir);
struct ShapeA_140938760 {
    uint32_t headerData[1];
    AABB_140938760 box;
};
struct ShapeB_140938760 {
    uint64_t headerData[1];
    uint32_t baseShape[9];
    Vec3_140938760 sweep1;
    Vec3_140938760 sweep2;
};

// src: reasoned name (compute Minkowski support difference for aabb(s0) vs ext(s2))
Vec3_140938760 ComputeSupportDiff_140938760(const ShapeA_140938760& a, const ShapeB_140938760& b, const Vec3_140938760& dir) {
    Vec3_140938760 supA = a.box.Support(dir);
    Vec3_140938760 negDir = -dir;
    Vec3_140938760 supB = FUN_1408cb860(b.baseShape, Vec3_140938760(negDir));
    if (b.sweep1.DotYXZ(negDir) > 0.0f) supB += b.sweep1;
    if (b.sweep2.DotYXZ(negDir) > 0.0f) supB += b.sweep2;
    return supA - supB;
}
}   // namespace f4m_140938760

// @f4 0x140938910
namespace f4m_140938910 {
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    float Dot(const NiPoint3& other) const { return x * other.x + y * other.y + z * other.z; }
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
};

// Axis-aligned box shape: support point is the corner facing the direction.
struct BoxShape
{
    uint32_t unk00;
    NiPoint3 min;
    NiPoint3 max;

    NiPoint3 GetSupport(const NiPoint3& direction) const
    {
        return NiPoint3(direction.x > 0.0f ? max.x : min.x, direction.y > 0.0f ? max.y : min.y,
                        direction.z > 0.0f ? max.z : min.z);
    }
};

struct InnerShape
{
    uint64_t unk00;
};

// Shape swept along two offsets.
struct SweptShape
{
    uint64_t unk00;
    InnerShape inner;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    NiPoint3 sweepA;
    NiPoint3 sweepB;
};

NiPoint3 FUN_1408cb980(const InnerShape& shape, NiPoint3 direction);

// Support point of the box minus the swept shape (their Minkowski difference) in the given direction:
// the box corner facing the direction less the shape's support point in the opposite direction, each sweep
// offset added when it points that way.
NiPoint3 FUN_140938910(const BoxShape& box, const SweptShape& shape, const NiPoint3& direction)
{
    NiPoint3 boxPoint = box.GetSupport(direction);
    NiPoint3 back = -direction;
    NiPoint3 shapePoint = FUN_1408cb980(shape.inner, back);
    const NiPoint3& sweepA = shape.sweepA;
    if (sweepA.Dot(back) > 0.0f)
        shapePoint += sweepA;
    const NiPoint3& sweepB = shape.sweepB;
    if (sweepB.Dot(back) > 0.0f)
        shapePoint += sweepB;
    return boxPoint - shapePoint;
}
}   // namespace f4m_140938910

// @f4 0x140938ac0
namespace f4m_140938ac0 {
struct Vec3_140938ac0 {
    float x;
    float y;
    float z;
    Vec3_140938ac0() {}
    Vec3_140938ac0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_140938ac0 operator-() const { return Vec3_140938ac0(-x, -y, -z); }
    Vec3_140938ac0 operator-(const Vec3_140938ac0& o) const { return Vec3_140938ac0(x - o.x, y - o.y, z - o.z); }
    Vec3_140938ac0 operator+(const Vec3_140938ac0& o) const { return Vec3_140938ac0(x + o.x, y + o.y, z + o.z); }
    Vec3_140938ac0& operator+=(const Vec3_140938ac0& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_140938ac0& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_140938ac0& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_140938ac0 {
    Vec3_140938ac0 minPt;
    Vec3_140938ac0 maxPt;
    Vec3_140938ac0 Support(const Vec3_140938ac0& d) const {
        return Vec3_140938ac0(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_140938ac0 {
    Vec3_140938ac0 pt;
    Vec3_140938ac0 Support(const Vec3_140938ac0&) const { return pt; }
};

extern Vec3_140938ac0 FUN_1408cbe90(const void* shape, const Vec3_140938ac0& dir);
struct ShapeA_140938ac0 {
    uint32_t headerData[1];
    AABB_140938ac0 box;
};
struct ShapeB_140938ac0 {
    uint64_t headerData[1];
    uint64_t baseShape[4];
    Vec3_140938ac0 sweep1;
    Vec3_140938ac0 sweep2;
};

// src: reasoned name (compute Minkowski support difference for aabb(s0) vs ext(s2))
Vec3_140938ac0 ComputeSupportDiff_140938ac0(const ShapeA_140938ac0& a, const ShapeB_140938ac0& b, const Vec3_140938ac0& dir) {
    Vec3_140938ac0 supA = a.box.Support(dir);
    Vec3_140938ac0 negDir = -dir;
    Vec3_140938ac0 supB = FUN_1408cbe90(b.baseShape, Vec3_140938ac0(negDir));
    if (b.sweep1.DotYXZ(negDir) > 0.0f) supB += b.sweep1;
    if (b.sweep2.DotYXZ(negDir) > 0.0f) supB += b.sweep2;
    return supA - supB;
}
}   // namespace f4m_140938ac0

// @f4 0x140938c70
namespace f4m_140938c70 {
struct Vec3_140938c70 {
    float x;
    float y;
    float z;
    Vec3_140938c70() {}
    Vec3_140938c70(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_140938c70 operator-() const { return Vec3_140938c70(-x, -y, -z); }
    Vec3_140938c70 operator-(const Vec3_140938c70& o) const { return Vec3_140938c70(x - o.x, y - o.y, z - o.z); }
    Vec3_140938c70 operator+(const Vec3_140938c70& o) const { return Vec3_140938c70(x + o.x, y + o.y, z + o.z); }
    Vec3_140938c70& operator+=(const Vec3_140938c70& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_140938c70& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_140938c70& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_140938c70 {
    Vec3_140938c70 minPt;
    Vec3_140938c70 maxPt;
    Vec3_140938c70 Support(const Vec3_140938c70& d) const {
        return Vec3_140938c70(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_140938c70 {
    Vec3_140938c70 pt;
    Vec3_140938c70 Support(const Vec3_140938c70&) const { return pt; }
};

struct ShapeA_140938c70 {
    uint32_t headerData[1];
    AABB_140938c70 box;
};
struct ShapeB_140938c70 {
    uint32_t headerData[3];
    Vec3_140938c70 pt;
    Vec3_140938c70 sweep1;
    Vec3_140938c70 sweep2;
};

// src: reasoned name (compute Minkowski support difference for aabb(s0) vs point(s2))
Vec3_140938c70 ComputeSupportDiff_140938c70(const ShapeA_140938c70& a, const ShapeB_140938c70& b, const Vec3_140938c70& dir) {
    Vec3_140938c70 supA = a.box.Support(dir);
    Vec3_140938c70 negDir = -dir;
    Vec3_140938c70 supB = b.pt;
    if (b.sweep1.DotYXZ(negDir) > 0.0f) supB += b.sweep1;
    if (b.sweep2.DotYXZ(negDir) > 0.0f) supB += b.sweep2;
    return supA - supB;
}
}   // namespace f4m_140938c70

// @f4 0x140938fc0
namespace f4m_140938fc0 {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float px, float py, float pz) : x(px), y(py), z(pz) {}

    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    float Dot(const NiPoint3& other) const { return x * other.x + y * other.y + z * other.z; }
};

// Axis-aligned box shape: the corner furthest along a direction is its support point.
struct BoxShape {
    uint32_t type;
    NiPoint3 min;
    NiPoint3 max;

    NiPoint3 GetSupport(const NiPoint3& direction) const
    {
        return NiPoint3(direction.x > 0.0f ? max.x : min.x, direction.y > 0.0f ? max.y : min.y,
                        direction.z > 0.0f ? max.z : min.z);
    }
};

// Box swept along an offset: the swept end is used when the offset points along the direction.
struct SweptBoxShape {
    uint32_t type;
    BoxShape box;
    NiPoint3 sweep;

    NiPoint3 GetSupport(const NiPoint3& direction) const
    {
        NiPoint3 point = box.GetSupport(direction);
        if (sweep.Dot(direction) > 0.0f)
            point += sweep;
        return point;
    }
};

// Support point of the Minkowski difference of a box and a swept box.
NiPoint3 FUN_140938fc0(const BoxShape& box, const SweptBoxShape& swept, const NiPoint3& direction)
{
    NiPoint3 first = box.GetSupport(direction);
    NiPoint3 second = swept.GetSupport(-direction);
    return NiPoint3(first.x - second.x, first.y - second.y, first.z - second.z);
}
}   // namespace f4m_140938fc0
