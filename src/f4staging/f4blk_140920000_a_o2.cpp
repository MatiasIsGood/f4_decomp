// src/f4staging/f4blk_140920000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14092a030
namespace f4m_14092a030 {
struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {}
    Vec3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
};

struct Pair3Context {
    Vec3 field_00;
    Vec3 field_0c;
    Vec3 field_18;
    Vec3 field_24;
};

Vec3 FUN_1408cbc50(const void* context, const Vec3& direction);

// Start point from the context, nudged by the vectors that face the direction, minus a helper offset.
Vec3 FUN_14092a030(const Pair3Context* ctx, const void* aux, const Vec3& direction)
{
    Vec3 point = ctx->field_0c;
    if (ctx->field_18.Dot(direction) > 0.0f) {
        point += ctx->field_18;
    }
    if (ctx->field_24.Dot(direction) > 0.0f) {
        point += ctx->field_24;
    }
    Vec3 reversed = -direction;
    Vec3 offset = FUN_1408cbc50(aux, reversed);
    return point - offset;
}
}   // namespace f4m_14092a030

// @f4 0x14092a170
namespace f4m_14092a170 {
struct Vec3_14092a170 {
    float x;
    float y;
    float z;
    Vec3_14092a170() {}
    Vec3_14092a170(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_14092a170 operator-() const { return Vec3_14092a170(-x, -y, -z); }
    Vec3_14092a170 operator-(const Vec3_14092a170& o) const { return Vec3_14092a170(x - o.x, y - o.y, z - o.z); }
    Vec3_14092a170 operator+(const Vec3_14092a170& o) const { return Vec3_14092a170(x + o.x, y + o.y, z + o.z); }
    Vec3_14092a170& operator+=(const Vec3_14092a170& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_14092a170& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_14092a170& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_14092a170 {
    Vec3_14092a170 minPt;
    Vec3_14092a170 maxPt;
    Vec3_14092a170 Support(const Vec3_14092a170& d) const {
        return Vec3_14092a170(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_14092a170 {
    Vec3_14092a170 pt;
    Vec3_14092a170 Support(const Vec3_14092a170&) const { return pt; }
};

extern Vec3_14092a170 FUN_1408cb860(const void* shape, const Vec3_14092a170& dir);
struct ShapeA_14092a170 {
    uint32_t headerData[3];
    Vec3_14092a170 pt;
    Vec3_14092a170 sweep1;
    Vec3_14092a170 sweep2;
};

// src: reasoned name (compute Minkowski support difference for point(s2) vs ext(s0))
Vec3_14092a170 ComputeSupportDiff_14092a170(const ShapeA_14092a170& a, const void* b, const Vec3_14092a170& dir) {
    Vec3_14092a170 supA = a.pt;
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    if (a.sweep2.Dot(dir) > 0.0f) supA += a.sweep2;
    Vec3_14092a170 negDir = -dir;
    Vec3_14092a170 supB = FUN_1408cb860(b, negDir);
    return supA - supB;
}
}   // namespace f4m_14092a170

// @f4 0x14092a2b0
namespace f4m_14092a2b0 {
struct Vec3_14092a2b0 {
    float x;
    float y;
    float z;
    Vec3_14092a2b0() {}
    Vec3_14092a2b0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_14092a2b0 operator-() const { return Vec3_14092a2b0(-x, -y, -z); }
    Vec3_14092a2b0 operator-(const Vec3_14092a2b0& o) const { return Vec3_14092a2b0(x - o.x, y - o.y, z - o.z); }
    Vec3_14092a2b0 operator+(const Vec3_14092a2b0& o) const { return Vec3_14092a2b0(x + o.x, y + o.y, z + o.z); }
    Vec3_14092a2b0& operator+=(const Vec3_14092a2b0& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_14092a2b0& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_14092a2b0& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_14092a2b0 {
    Vec3_14092a2b0 minPt;
    Vec3_14092a2b0 maxPt;
    Vec3_14092a2b0 Support(const Vec3_14092a2b0& d) const {
        return Vec3_14092a2b0(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_14092a2b0 {
    Vec3_14092a2b0 pt;
    Vec3_14092a2b0 Support(const Vec3_14092a2b0&) const { return pt; }
};

extern Vec3_14092a2b0 FUN_1408cb980(const void* shape, const Vec3_14092a2b0& dir);
struct ShapeA_14092a2b0 {
    uint32_t headerData[3];
    Vec3_14092a2b0 pt;
    Vec3_14092a2b0 sweep1;
    Vec3_14092a2b0 sweep2;
};

// src: reasoned name (compute Minkowski support difference for point(s2) vs ext(s0))
Vec3_14092a2b0 ComputeSupportDiff_14092a2b0(const ShapeA_14092a2b0& a, const void* b, const Vec3_14092a2b0& dir) {
    Vec3_14092a2b0 supA = a.pt;
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    if (a.sweep2.Dot(dir) > 0.0f) supA += a.sweep2;
    Vec3_14092a2b0 negDir = -dir;
    Vec3_14092a2b0 supB = FUN_1408cb980(b, negDir);
    return supA - supB;
}
}   // namespace f4m_14092a2b0

// @f4 0x14092a3f0
namespace f4m_14092a3f0 {
struct Vec3_14092a3f0 {
    float x;
    float y;
    float z;
    Vec3_14092a3f0() {}
    Vec3_14092a3f0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_14092a3f0 operator-() const { return Vec3_14092a3f0(-x, -y, -z); }
    Vec3_14092a3f0 operator-(const Vec3_14092a3f0& o) const { return Vec3_14092a3f0(x - o.x, y - o.y, z - o.z); }
    Vec3_14092a3f0 operator+(const Vec3_14092a3f0& o) const { return Vec3_14092a3f0(x + o.x, y + o.y, z + o.z); }
    Vec3_14092a3f0& operator+=(const Vec3_14092a3f0& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_14092a3f0& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_14092a3f0& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_14092a3f0 {
    Vec3_14092a3f0 minPt;
    Vec3_14092a3f0 maxPt;
    Vec3_14092a3f0 Support(const Vec3_14092a3f0& d) const {
        return Vec3_14092a3f0(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_14092a3f0 {
    Vec3_14092a3f0 pt;
    Vec3_14092a3f0 Support(const Vec3_14092a3f0&) const { return pt; }
};

extern Vec3_14092a3f0 FUN_1408cbe90(const void* shape, const Vec3_14092a3f0& dir);
struct ShapeA_14092a3f0 {
    uint32_t headerData[3];
    Vec3_14092a3f0 pt;
    Vec3_14092a3f0 sweep1;
    Vec3_14092a3f0 sweep2;
};

// src: reasoned name (compute Minkowski support difference for point(s2) vs ext(s0))
Vec3_14092a3f0 ComputeSupportDiff_14092a3f0(const ShapeA_14092a3f0& a, const void* b, const Vec3_14092a3f0& dir) {
    Vec3_14092a3f0 supA = a.pt;
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    if (a.sweep2.Dot(dir) > 0.0f) supA += a.sweep2;
    Vec3_14092a3f0 negDir = -dir;
    Vec3_14092a3f0 supB = FUN_1408cbe90(b, negDir);
    return supA - supB;
}
}   // namespace f4m_14092a3f0

// @f4 0x14092a530
namespace f4m_14092a530 {
class NiPoint3 {
public:
  float x, y, z;

  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  float dot(const NiPoint3 &v) const {
    const float projectedX = x * v.x;
    return projectedX + y * v.y + z * v.z;
  }
  NiPoint3 &operator+=(const NiPoint3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
};


namespace CombatMathUtilities {
template<class Derived>
class ShapeT {
    unsigned shapeType;
};


template<class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T shape;
    NiPoint3 sweep;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 point;
};

template<class A, class B>
NiPoint3 CalculateSupport(const A&, const B&, const NiPoint3&);
}


namespace CombatMathUtilities {
template<>
// src: PC_PDB_2019 0x14092a530
NiPoint3 CalculateSupport(const SweptShape<SweptShape<Point> >& arShape1, const Point& arShape2, const NiPoint3& arDirection)
{
    NiPoint3 support1 = arShape1.shape.shape.point;
    if (arShape1.shape.sweep.dot(arDirection) > 0.0f)
        support1 += arShape1.shape.sweep;
    if (arShape1.sweep.dot(arDirection) > 0.0f)
        support1 += arShape1.sweep;
    return support1 - arShape2.point;
}
}
}   // namespace f4m_14092a530
