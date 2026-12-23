// src/f4staging/f4blk_140920000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140929430
namespace f4m_140929430 {
struct Vec3_140929430 {
    float x;
    float y;
    float z;
    Vec3_140929430() {}
    Vec3_140929430(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_140929430 operator-() const { return Vec3_140929430(-x, -y, -z); }
    Vec3_140929430 operator-(const Vec3_140929430& o) const { return Vec3_140929430(x - o.x, y - o.y, z - o.z); }
    Vec3_140929430 operator+(const Vec3_140929430& o) const { return Vec3_140929430(x + o.x, y + o.y, z + o.z); }
    Vec3_140929430& operator+=(const Vec3_140929430& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_140929430& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_140929430& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_140929430 {
    Vec3_140929430 minPt;
    Vec3_140929430 maxPt;
    Vec3_140929430 Support(const Vec3_140929430& d) const {
        return Vec3_140929430(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_140929430 {
    Vec3_140929430 pt;
    Vec3_140929430 Support(const Vec3_140929430&) const { return pt; }
};

struct ShapeA_140929430 {
    uint32_t headerData[3];
    Vec3_140929430 pt;
    Vec3_140929430 sweep1;
    Vec3_140929430 sweep2;
};
struct ShapeB_140929430 {
    uint64_t headerData[1];
    AABB_140929430 box;
    Vec3_140929430 sweep1;
    Vec3_140929430 Support(const Vec3_140929430& d) const {
        Vec3_140929430 p = box.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for point(s2) vs aabb(s1))
Vec3_140929430 ComputeSupportDiff_140929430(const ShapeA_140929430& a, const ShapeB_140929430& b, const Vec3_140929430& dir) {
    Vec3_140929430 supA = a.pt;
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    if (a.sweep2.Dot(dir) > 0.0f) supA += a.sweep2;
    Vec3_140929430 negDir = -dir;
    Vec3_140929430 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace f4m_140929430

// @f4 0x140929620
namespace f4m_140929620 {
struct Vec3_140929620 {
    float x;
    float y;
    float z;
    Vec3_140929620() {}
    Vec3_140929620(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_140929620 operator-() const { return Vec3_140929620(-x, -y, -z); }
    Vec3_140929620 operator-(const Vec3_140929620& o) const { return Vec3_140929620(x - o.x, y - o.y, z - o.z); }
    Vec3_140929620 operator+(const Vec3_140929620& o) const { return Vec3_140929620(x + o.x, y + o.y, z + o.z); }
    Vec3_140929620& operator+=(const Vec3_140929620& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_140929620& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_140929620& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_140929620 {
    Vec3_140929620 minPt;
    Vec3_140929620 maxPt;
    Vec3_140929620 Support(const Vec3_140929620& d) const {
        return Vec3_140929620(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_140929620 {
    Vec3_140929620 pt;
    Vec3_140929620 Support(const Vec3_140929620&) const { return pt; }
};

extern Vec3_140929620 FUN_1408cbc50(const void* shape, const Vec3_140929620& dir);
struct ShapeA_140929620 {
    uint32_t headerData[3];
    Vec3_140929620 pt;
    Vec3_140929620 sweep1;
    Vec3_140929620 sweep2;
};
struct ShapeB_140929620 {
    uint64_t headerData[2];
    uint64_t baseShape[12];
    Vec3_140929620 sweep1;
};

// src: reasoned name (compute Minkowski support difference for point(s2) vs ext(s1))
Vec3_140929620 ComputeSupportDiff_140929620(const ShapeA_140929620& a, const ShapeB_140929620& b, const Vec3_140929620& dir) {
    Vec3_140929620 supA = a.pt;
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    if (a.sweep2.Dot(dir) > 0.0f) supA += a.sweep2;
    Vec3_140929620 negDir = -dir;
    Vec3_140929620 supB = FUN_1408cbc50(b.baseShape, Vec3_140929620(negDir));
    if (b.sweep1.Dot(negDir) > 0.0f) supB += b.sweep1;
    return supA - supB;
}
}   // namespace f4m_140929620

// @f4 0x1409297f0
namespace f4m_1409297f0 {
struct Vec3_1409297f0 {
    float x;
    float y;
    float z;
    Vec3_1409297f0() {}
    Vec3_1409297f0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_1409297f0 operator-() const { return Vec3_1409297f0(-x, -y, -z); }
    Vec3_1409297f0 operator-(const Vec3_1409297f0& o) const { return Vec3_1409297f0(x - o.x, y - o.y, z - o.z); }
    Vec3_1409297f0 operator+(const Vec3_1409297f0& o) const { return Vec3_1409297f0(x + o.x, y + o.y, z + o.z); }
    Vec3_1409297f0& operator+=(const Vec3_1409297f0& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_1409297f0& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_1409297f0& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_1409297f0 {
    Vec3_1409297f0 minPt;
    Vec3_1409297f0 maxPt;
    Vec3_1409297f0 Support(const Vec3_1409297f0& d) const {
        return Vec3_1409297f0(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_1409297f0 {
    Vec3_1409297f0 pt;
    Vec3_1409297f0 Support(const Vec3_1409297f0&) const { return pt; }
};

extern Vec3_1409297f0 FUN_1408cb860(const void* shape, const Vec3_1409297f0& dir);
struct ShapeA_1409297f0 {
    uint32_t headerData[3];
    Vec3_1409297f0 pt;
    Vec3_1409297f0 sweep1;
    Vec3_1409297f0 sweep2;
};
struct ShapeB_1409297f0 {
    uint32_t headerData[1];
    uint32_t baseShape[9];
    Vec3_1409297f0 sweep1;
};

// src: reasoned name (compute Minkowski support difference for point(s2) vs ext(s1))
Vec3_1409297f0 ComputeSupportDiff_1409297f0(const ShapeA_1409297f0& a, const ShapeB_1409297f0& b, const Vec3_1409297f0& dir) {
    Vec3_1409297f0 supA = a.pt;
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    if (a.sweep2.Dot(dir) > 0.0f) supA += a.sweep2;
    Vec3_1409297f0 negDir = -dir;
    Vec3_1409297f0 supB = FUN_1408cb860(b.baseShape, Vec3_1409297f0(negDir));
    if (b.sweep1.Dot(negDir) > 0.0f) supB += b.sweep1;
    return supA - supB;
}
}   // namespace f4m_1409297f0

// @f4 0x1409299c0
namespace f4m_1409299c0 {
struct Vec3_1409299c0 {
    float x;
    float y;
    float z;
    Vec3_1409299c0() {}
    Vec3_1409299c0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_1409299c0 operator-() const { return Vec3_1409299c0(-x, -y, -z); }
    Vec3_1409299c0 operator-(const Vec3_1409299c0& o) const { return Vec3_1409299c0(x - o.x, y - o.y, z - o.z); }
    Vec3_1409299c0 operator+(const Vec3_1409299c0& o) const { return Vec3_1409299c0(x + o.x, y + o.y, z + o.z); }
    Vec3_1409299c0& operator+=(const Vec3_1409299c0& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_1409299c0& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_1409299c0& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_1409299c0 {
    Vec3_1409299c0 minPt;
    Vec3_1409299c0 maxPt;
    Vec3_1409299c0 Support(const Vec3_1409299c0& d) const {
        return Vec3_1409299c0(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_1409299c0 {
    Vec3_1409299c0 pt;
    Vec3_1409299c0 Support(const Vec3_1409299c0&) const { return pt; }
};

extern Vec3_1409299c0 FUN_1408cb980(const void* shape, const Vec3_1409299c0& dir);
struct ShapeA_1409299c0 {
    uint32_t headerData[3];
    Vec3_1409299c0 pt;
    Vec3_1409299c0 sweep1;
    Vec3_1409299c0 sweep2;
};
struct ShapeB_1409299c0 {
    uint32_t headerData[1];
    uint32_t baseShape[10];
    Vec3_1409299c0 sweep1;
};

// src: reasoned name (compute Minkowski support difference for point(s2) vs ext(s1))
Vec3_1409299c0 ComputeSupportDiff_1409299c0(const ShapeA_1409299c0& a, const ShapeB_1409299c0& b, const Vec3_1409299c0& dir) {
    Vec3_1409299c0 supA = a.pt;
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    if (a.sweep2.Dot(dir) > 0.0f) supA += a.sweep2;
    Vec3_1409299c0 negDir = -dir;
    Vec3_1409299c0 supB = FUN_1408cb980(b.baseShape, Vec3_1409299c0(negDir));
    if (b.sweep1.Dot(negDir) > 0.0f) supB += b.sweep1;
    return supA - supB;
}
}   // namespace f4m_1409299c0

// @f4 0x140929b90
namespace f4m_140929b90 {
struct Vec3_140929b90 {
    float x;
    float y;
    float z;
    Vec3_140929b90() {}
    Vec3_140929b90(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_140929b90 operator-() const { return Vec3_140929b90(-x, -y, -z); }
    Vec3_140929b90 operator-(const Vec3_140929b90& o) const { return Vec3_140929b90(x - o.x, y - o.y, z - o.z); }
    Vec3_140929b90 operator+(const Vec3_140929b90& o) const { return Vec3_140929b90(x + o.x, y + o.y, z + o.z); }
    Vec3_140929b90& operator+=(const Vec3_140929b90& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_140929b90& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_140929b90& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_140929b90 {
    Vec3_140929b90 minPt;
    Vec3_140929b90 maxPt;
    Vec3_140929b90 Support(const Vec3_140929b90& d) const {
        return Vec3_140929b90(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_140929b90 {
    Vec3_140929b90 pt;
    Vec3_140929b90 Support(const Vec3_140929b90&) const { return pt; }
};

extern Vec3_140929b90 FUN_1408cbe90(const void* shape, const Vec3_140929b90& dir);
struct ShapeA_140929b90 {
    uint32_t headerData[3];
    Vec3_140929b90 pt;
    Vec3_140929b90 sweep1;
    Vec3_140929b90 sweep2;
};
struct ShapeB_140929b90 {
    uint32_t headerData[1];
    uint32_t baseShape[8];
    Vec3_140929b90 sweep1;
};

// src: reasoned name (compute Minkowski support difference for point(s2) vs ext(s1))
Vec3_140929b90 ComputeSupportDiff_140929b90(const ShapeA_140929b90& a, const ShapeB_140929b90& b, const Vec3_140929b90& dir) {
    Vec3_140929b90 supA = a.pt;
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    if (a.sweep2.Dot(dir) > 0.0f) supA += a.sweep2;
    Vec3_140929b90 negDir = -dir;
    Vec3_140929b90 supB = FUN_1408cbe90(b.baseShape, Vec3_140929b90(negDir));
    if (b.sweep1.Dot(negDir) > 0.0f) supB += b.sweep1;
    return supA - supB;
}
}   // namespace f4m_140929b90

// @f4 0x140929d60
namespace f4m_140929d60 {
struct Vec3_140929d60 {
    float x;
    float y;
    float z;
    Vec3_140929d60() {}
    Vec3_140929d60(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_140929d60 operator-() const { return Vec3_140929d60(-x, -y, -z); }
    Vec3_140929d60 operator-(const Vec3_140929d60& o) const { return Vec3_140929d60(x - o.x, y - o.y, z - o.z); }
    Vec3_140929d60 operator+(const Vec3_140929d60& o) const { return Vec3_140929d60(x + o.x, y + o.y, z + o.z); }
    Vec3_140929d60& operator+=(const Vec3_140929d60& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_140929d60& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_140929d60& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_140929d60 {
    Vec3_140929d60 minPt;
    Vec3_140929d60 maxPt;
    Vec3_140929d60 Support(const Vec3_140929d60& d) const {
        return Vec3_140929d60(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_140929d60 {
    Vec3_140929d60 pt;
    Vec3_140929d60 Support(const Vec3_140929d60&) const { return pt; }
};

struct ShapeA_140929d60 {
    uint32_t headerData[3];
    Vec3_140929d60 pt;
    Vec3_140929d60 sweep1;
    Vec3_140929d60 sweep2;
};
struct ShapeB_140929d60 {
    uint64_t headerData[1];
    Point_140929d60 base;
    Vec3_140929d60 sweep1;
    Vec3_140929d60 Support(const Vec3_140929d60& d) const {
        Vec3_140929d60 p = base.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for point(s2) vs point(s1))
Vec3_140929d60 ComputeSupportDiff_140929d60(const ShapeA_140929d60& a, const ShapeB_140929d60& b, const Vec3_140929d60& dir) {
    Vec3_140929d60 supA = a.pt;
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    if (a.sweep2.Dot(dir) > 0.0f) supA += a.sweep2;
    Vec3_140929d60 negDir = -dir;
    Vec3_140929d60 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace f4m_140929d60

// @f4 0x140929ef0
namespace f4m_140929ef0 {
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

// Axis-aligned box: the support point picks the bound facing the direction on each axis.
struct BoxShape
{
    uint32_t type;
    NiPoint3 min;
    NiPoint3 max;

    NiPoint3 GetSupport(const NiPoint3& direction) const
    {
        return NiPoint3(direction.x > 0.0f ? max.x : min.x, direction.y > 0.0f ? max.y : min.y, direction.z > 0.0f ? max.z : min.z);
    }
};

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

// Support point of the Minkowski difference of a twice-swept point and a box.
NiPoint3 FUN_140929ef0(const SweptShape<SweptShape<PointShape> >& first, const BoxShape& second, const NiPoint3& direction)
{
    NiPoint3 a = first.GetSupport(direction);
    NiPoint3 b = second.GetSupport(-direction);
    return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z);
}
}   // namespace f4m_140929ef0
