// src/f4staging/f4blk_140930000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140937360
namespace f4m_140937360 {
struct Vec3_140937360 {
    float x;
    float y;
    float z;
    Vec3_140937360() {}
    Vec3_140937360(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_140937360 operator-() const { return Vec3_140937360(-x, -y, -z); }
    Vec3_140937360 operator-(const Vec3_140937360& o) const { return Vec3_140937360(x - o.x, y - o.y, z - o.z); }
    Vec3_140937360 operator+(const Vec3_140937360& o) const { return Vec3_140937360(x + o.x, y + o.y, z + o.z); }
    Vec3_140937360& operator+=(const Vec3_140937360& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_140937360& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_140937360& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_140937360 {
    Vec3_140937360 minPt;
    Vec3_140937360 maxPt;
    Vec3_140937360 Support(const Vec3_140937360& d) const {
        return Vec3_140937360(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_140937360 {
    Vec3_140937360 pt;
    Vec3_140937360 Support(const Vec3_140937360&) const { return pt; }
};

struct ShapeA_140937360 {
    uint64_t headerData[1];
    Vec3_140937360 pt;
    Vec3_140937360 sweep1;
};
struct ShapeB_140937360 {
    uint64_t headerData[1];
    AABB_140937360 box;
    Vec3_140937360 sweep1;
    Vec3_140937360 Support(const Vec3_140937360& d) const {
        Vec3_140937360 p = box.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for point(s1) vs aabb(s1))
Vec3_140937360 ComputeSupportDiff_140937360(const ShapeA_140937360& a, const ShapeB_140937360& b, const Vec3_140937360& dir) {
    Vec3_140937360 supA = a.pt;
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3_140937360 negDir = -dir;
    Vec3_140937360 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace f4m_140937360

// @f4 0x140937510
namespace f4m_140937510 {
struct Vec3_140937510 {
    float x;
    float y;
    float z;
    Vec3_140937510() {}
    Vec3_140937510(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_140937510 operator-() const { return Vec3_140937510(-x, -y, -z); }
    Vec3_140937510 operator-(const Vec3_140937510& o) const { return Vec3_140937510(x - o.x, y - o.y, z - o.z); }
    Vec3_140937510 operator+(const Vec3_140937510& o) const { return Vec3_140937510(x + o.x, y + o.y, z + o.z); }
    Vec3_140937510& operator+=(const Vec3_140937510& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_140937510& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_140937510& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_140937510 {
    Vec3_140937510 minPt;
    Vec3_140937510 maxPt;
    Vec3_140937510 Support(const Vec3_140937510& d) const {
        return Vec3_140937510(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_140937510 {
    Vec3_140937510 pt;
    Vec3_140937510 Support(const Vec3_140937510&) const { return pt; }
};

extern Vec3_140937510 FUN_1408cbc50(const void* shape, const Vec3_140937510& dir);
struct ShapeA_140937510 {
    uint64_t headerData[1];
    Vec3_140937510 pt;
    Vec3_140937510 sweep1;
};
struct ShapeB_140937510 {
    uint64_t headerData[2];
    uint64_t baseShape[12];
    Vec3_140937510 sweep1;
};

// src: reasoned name (compute Minkowski support difference for point(s1) vs ext(s1))
Vec3_140937510 ComputeSupportDiff_140937510(const ShapeA_140937510& a, const ShapeB_140937510& b, const Vec3_140937510& dir) {
    Vec3_140937510 supA = a.pt;
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3_140937510 negDir = -dir;
    Vec3_140937510 supB = FUN_1408cbc50(b.baseShape, Vec3_140937510(negDir));
    if (b.sweep1.Dot(negDir) > 0.0f) supB += b.sweep1;
    return supA - supB;
}
}   // namespace f4m_140937510

// @f4 0x140937690
namespace f4m_140937690 {
struct Vec3_140937690 {
    float x;
    float y;
    float z;
    Vec3_140937690() {}
    Vec3_140937690(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_140937690 operator-() const { return Vec3_140937690(-x, -y, -z); }
    Vec3_140937690 operator-(const Vec3_140937690& o) const { return Vec3_140937690(x - o.x, y - o.y, z - o.z); }
    Vec3_140937690 operator+(const Vec3_140937690& o) const { return Vec3_140937690(x + o.x, y + o.y, z + o.z); }
    Vec3_140937690& operator+=(const Vec3_140937690& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_140937690& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_140937690& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_140937690 {
    Vec3_140937690 minPt;
    Vec3_140937690 maxPt;
    Vec3_140937690 Support(const Vec3_140937690& d) const {
        return Vec3_140937690(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_140937690 {
    Vec3_140937690 pt;
    Vec3_140937690 Support(const Vec3_140937690&) const { return pt; }
};

extern Vec3_140937690 FUN_1408cb860(const void* shape, const Vec3_140937690& dir);
struct ShapeA_140937690 {
    uint64_t headerData[1];
    Vec3_140937690 pt;
    Vec3_140937690 sweep1;
};
struct ShapeB_140937690 {
    uint32_t headerData[1];
    uint32_t baseShape[9];
    Vec3_140937690 sweep1;
};

// src: reasoned name (compute Minkowski support difference for point(s1) vs ext(s1))
Vec3_140937690 ComputeSupportDiff_140937690(const ShapeA_140937690& a, const ShapeB_140937690& b, const Vec3_140937690& dir) {
    Vec3_140937690 supA = a.pt;
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3_140937690 negDir = -dir;
    Vec3_140937690 supB = FUN_1408cb860(b.baseShape, Vec3_140937690(negDir));
    if (b.sweep1.Dot(negDir) > 0.0f) supB += b.sweep1;
    return supA - supB;
}
}   // namespace f4m_140937690

// @f4 0x140937810
namespace f4m_140937810 {
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float Dot(const NiPoint3& other) const { return x * other.x + y * other.y + z * other.z; }
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator-(const NiPoint3& o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
};

// Point shape: support point is the point itself.
struct PointShape
{
    float radius;
    NiPoint3 point;

    NiPoint3 GetSupport(const NiPoint3&) const { return point; }
};

// Disc-like shape whose support point is computed out of line.
struct DiscShape
{
    float unk00;
    NiPoint3 center;
    NiPoint3 axis;
    float unk1C;
    float radius;
    float unk24;

    NiPoint3 GetSupport(const NiPoint3& direction) const;
};

NiPoint3 FUN_1408cb980(const DiscShape& shape, NiPoint3 direction);

inline NiPoint3 DiscShape::GetSupport(const NiPoint3& direction) const
{
    return FUN_1408cb980(*this, direction);
}

// Shape swept along a translation: the support point moves by the sweep when it faces the direction.
template <class T>
struct SweptShape
{
    uint32_t type;
    T shape;
    NiPoint3 sweep;

    NiPoint3 GetSupport(const NiPoint3& direction) const
    {
        NiPoint3 support = shape.GetSupport(direction);
        if (sweep.Dot(direction) > 0.0f)
            support += sweep;
        return support;
    }
};

// Support point of the Minkowski difference of a swept point and a swept disc.
NiPoint3 FUN_140937810(const SweptShape<PointShape>& first, const SweptShape<DiscShape>& second, const NiPoint3& direction)
{
    NiPoint3 a = first.GetSupport(direction);
    NiPoint3 b = second.GetSupport(-direction);
    return a - b;
}
}   // namespace f4m_140937810

// @f4 0x140937990
namespace f4m_140937990 {
struct Vec3_140937990 {
    float x;
    float y;
    float z;
    Vec3_140937990() {}
    Vec3_140937990(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_140937990 operator-() const { return Vec3_140937990(-x, -y, -z); }
    Vec3_140937990 operator-(const Vec3_140937990& o) const { return Vec3_140937990(x - o.x, y - o.y, z - o.z); }
    Vec3_140937990 operator+(const Vec3_140937990& o) const { return Vec3_140937990(x + o.x, y + o.y, z + o.z); }
    Vec3_140937990& operator+=(const Vec3_140937990& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_140937990& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_140937990& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_140937990 {
    Vec3_140937990 minPt;
    Vec3_140937990 maxPt;
    Vec3_140937990 Support(const Vec3_140937990& d) const {
        return Vec3_140937990(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_140937990 {
    Vec3_140937990 pt;
    Vec3_140937990 Support(const Vec3_140937990&) const { return pt; }
};

extern Vec3_140937990 FUN_1408cbe90(const void* shape, const Vec3_140937990& dir);
struct ShapeA_140937990 {
    uint32_t headerData[2];
    Vec3_140937990 pt;
    Vec3_140937990 sweep1;
};
struct ShapeB_140937990 {
    uint32_t headerData[1];
    uint32_t baseShape[8];
    Vec3_140937990 sweep1;
};

// src: reasoned name (compute Minkowski support difference for point(s1) vs ext(s1))
Vec3_140937990 ComputeSupportDiff_140937990(const ShapeA_140937990& a, const ShapeB_140937990& b, const Vec3_140937990& dir) {
    Vec3_140937990 supA = a.pt;
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3_140937990 negDir = -dir;
    Vec3_140937990 supB = FUN_1408cbe90(b.baseShape, Vec3_140937990(negDir));
    if (b.sweep1.Dot(negDir) > 0.0f) supB += b.sweep1;
    return supA - supB;
}
}   // namespace f4m_140937990

// @f4 0x140937b10
namespace f4m_140937b10 {
struct Vec3_140937b10 {
    float x;
    float y;
    float z;
    Vec3_140937b10() {}
    Vec3_140937b10(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_140937b10 operator-() const { return Vec3_140937b10(-x, -y, -z); }
    Vec3_140937b10 operator-(const Vec3_140937b10& o) const { return Vec3_140937b10(x - o.x, y - o.y, z - o.z); }
    Vec3_140937b10 operator+(const Vec3_140937b10& o) const { return Vec3_140937b10(x + o.x, y + o.y, z + o.z); }
    Vec3_140937b10& operator+=(const Vec3_140937b10& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_140937b10& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_140937b10& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_140937b10 {
    Vec3_140937b10 minPt;
    Vec3_140937b10 maxPt;
    Vec3_140937b10 Support(const Vec3_140937b10& d) const {
        return Vec3_140937b10(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_140937b10 {
    Vec3_140937b10 pt;
    Vec3_140937b10 Support(const Vec3_140937b10&) const { return pt; }
};

struct ShapeA_140937b10 {
    uint64_t headerData[1];
    Vec3_140937b10 pt;
    Vec3_140937b10 sweep1;
};
struct ShapeB_140937b10 {
    uint32_t headerData[1];
    AABB_140937b10 box;
    Vec3_140937b10 Support(const Vec3_140937b10& d) const {
        Vec3_140937b10 p = box.Support(d);
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for point(s1) vs aabb(s0))
Vec3_140937b10 ComputeSupportDiff_140937b10(const ShapeA_140937b10& a, const ShapeB_140937b10& b, const Vec3_140937b10& dir) {
    Vec3_140937b10 supA = a.pt;
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3_140937b10 negDir = -dir;
    Vec3_140937b10 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace f4m_140937b10

// @f4 0x140937c10
namespace f4m_140937c10 {
struct Vec3 {
    Vec3() {}
    Vec3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}
    Vec3(const Vec3& other) : x(other.x), y(other.y), z(other.z) {}

    Vec3& operator=(const Vec3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& other) const { return Vec3(x - other.x, y - other.y, z - other.z); }
    Vec3& operator+=(const Vec3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    float Dot(const Vec3& other) const { return x * other.x + y * other.y + z * other.z; }

    float x;
    float y;
    float z;
};

struct PlaneObject {
    uint64_t field_0000;
    Vec3 origin;
    Vec3 extent;
};

struct Transform;

Vec3 FUN_1408cbc50(const Transform* transform, const Vec3& vector);

// Returns the origin (advanced by the extent when the direction points along it) minus the transformed, negated direction.
Vec3 FUN_140937c10(const PlaneObject* plane, const Transform* transform, const Vec3& direction)
{
    Vec3 corner = plane->origin;
    if (plane->extent.Dot(direction) > 0.0f) {
        corner += plane->extent;
    }
    Vec3 rotated = FUN_1408cbc50(transform, -direction);
    return corner - rotated;
}
}   // namespace f4m_140937c10

// @f4 0x140937d00
namespace f4m_140937d00 {
struct Vec3 {
    Vec3() {}
    Vec3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}
    Vec3(const Vec3& other) : x(other.x), y(other.y), z(other.z) {}

    Vec3& operator=(const Vec3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& other) const { return Vec3(x - other.x, y - other.y, z - other.z); }
    Vec3& operator+=(const Vec3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    float Dot(const Vec3& other) const { return x * other.x + y * other.y + z * other.z; }

    float x;
    float y;
    float z;
};

struct PlaneObject {
    uint64_t field_0000;
    Vec3 origin;
    Vec3 extent;
};

struct Transform;

Vec3 FUN_1408cb860(const Transform* transform, const Vec3& vector);

// Returns the origin (advanced by the extent when the direction points along it) minus the transformed, negated direction.
Vec3 FUN_140937d00(const PlaneObject* plane, const Transform* transform, const Vec3& direction)
{
    Vec3 corner = plane->origin;
    if (plane->extent.Dot(direction) > 0.0f) {
        corner += plane->extent;
    }
    Vec3 rotated = FUN_1408cb860(transform, -direction);
    return corner - rotated;
}
}   // namespace f4m_140937d00

// @f4 0x140937df0
namespace f4m_140937df0 {
struct NiPoint3 {
    NiPoint3() {}
    NiPoint3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    float Dot(const NiPoint3& other) const { return x * other.x + y * other.y + z * other.z; }

    float x;
    float y;
    float z;
};

struct BoundsPlane {
    uint64_t field_0000;
    NiPoint3 origin;
    NiPoint3 extent;
};

struct Transform;

NiPoint3 FUN_1408cb980(const Transform* transform, const NiPoint3& vector);

// Returns the plane's origin (advanced by its extent when the direction points along it) minus the transformed,
// negated direction.
NiPoint3 FUN_140937df0(const BoundsPlane* plane, const Transform* transform, const NiPoint3& direction)
{
    NiPoint3 corner = plane->origin;
    if (plane->extent.Dot(direction) > 0.0f) {
        corner += plane->extent;
    }
    NiPoint3 rotated = FUN_1408cb980(transform, -direction);
    return corner - rotated;
}
}   // namespace f4m_140937df0

// @f4 0x140937ee0
namespace f4m_140937ee0 {
struct Vec3 {
    Vec3() {}
    Vec3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}
    Vec3(const Vec3& other) : x(other.x), y(other.y), z(other.z) {}

    Vec3& operator=(const Vec3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& other) const { return Vec3(x - other.x, y - other.y, z - other.z); }
    Vec3& operator+=(const Vec3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    float Dot(const Vec3& other) const { return x * other.x + y * other.y + z * other.z; }

    float x;
    float y;
    float z;
};

struct PlaneObject {
    uint64_t field_0000;
    Vec3 origin;
    Vec3 extent;
};

struct Transform;

Vec3 FUN_1408cbe90(const Transform* transform, const Vec3& vector);

// Returns the origin (advanced by the extent when the direction points along it) minus the transformed, negated direction.
Vec3 FUN_140937ee0(const PlaneObject* plane, const Transform* transform, const Vec3& direction)
{
    Vec3 corner = plane->origin;
    if (plane->extent.Dot(direction) > 0.0f) {
        corner += plane->extent;
    }
    Vec3 rotated = FUN_1408cbe90(transform, -direction);
    return corner - rotated;
}
}   // namespace f4m_140937ee0
