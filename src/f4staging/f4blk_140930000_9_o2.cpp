// src/f4staging/f4blk_140930000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140939140
namespace f4m_140939140 {
struct Vec3_140939140 {
    float x;
    float y;
    float z;
    Vec3_140939140() {}
    Vec3_140939140(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_140939140 operator-() const { return Vec3_140939140(-x, -y, -z); }
    Vec3_140939140 operator-(const Vec3_140939140& o) const { return Vec3_140939140(x - o.x, y - o.y, z - o.z); }
    Vec3_140939140 operator+(const Vec3_140939140& o) const { return Vec3_140939140(x + o.x, y + o.y, z + o.z); }
    Vec3_140939140& operator+=(const Vec3_140939140& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_140939140& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_140939140& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_140939140 {
    Vec3_140939140 minPt;
    Vec3_140939140 maxPt;
    Vec3_140939140 Support(const Vec3_140939140& d) const {
        return Vec3_140939140(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_140939140 {
    Vec3_140939140 pt;
    Vec3_140939140 Support(const Vec3_140939140&) const { return pt; }
};

extern Vec3_140939140 FUN_1408cbc50(const void* shape, const Vec3_140939140& dir);
struct ShapeA_140939140 {
    uint32_t headerData[1];
    AABB_140939140 box;
};
struct ShapeB_140939140 {
    uint64_t headerData[2];
    uint64_t baseShape[12];
    Vec3_140939140 sweep1;
};

// src: reasoned name (compute Minkowski support difference for aabb(s0) vs ext(s1))
Vec3_140939140 ComputeSupportDiff_140939140(const ShapeA_140939140& a, const ShapeB_140939140& b, const Vec3_140939140& dir) {
    Vec3_140939140 supA = a.box.Support(dir);
    Vec3_140939140 negDir = -dir;
    Vec3_140939140 supB = FUN_1408cbc50(b.baseShape, Vec3_140939140(negDir));
    if (b.sweep1.Dot(negDir) > 0.0f) supB += b.sweep1;
    return supA - supB;
}
}   // namespace f4m_140939140

// @f4 0x1409392b0
namespace f4m_1409392b0 {
struct Vec3_1409392b0 {
    float x;
    float y;
    float z;
    Vec3_1409392b0() {}
    Vec3_1409392b0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_1409392b0 operator-() const { return Vec3_1409392b0(-x, -y, -z); }
    Vec3_1409392b0 operator-(const Vec3_1409392b0& o) const { return Vec3_1409392b0(x - o.x, y - o.y, z - o.z); }
    Vec3_1409392b0 operator+(const Vec3_1409392b0& o) const { return Vec3_1409392b0(x + o.x, y + o.y, z + o.z); }
    Vec3_1409392b0& operator+=(const Vec3_1409392b0& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_1409392b0& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_1409392b0& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_1409392b0 {
    Vec3_1409392b0 minPt;
    Vec3_1409392b0 maxPt;
    Vec3_1409392b0 Support(const Vec3_1409392b0& d) const {
        return Vec3_1409392b0(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_1409392b0 {
    Vec3_1409392b0 pt;
    Vec3_1409392b0 Support(const Vec3_1409392b0&) const { return pt; }
};

extern Vec3_1409392b0 FUN_1408cb860(const void* shape, const Vec3_1409392b0& dir);
struct ShapeA_1409392b0 {
    uint32_t headerData[1];
    AABB_1409392b0 box;
};
struct ShapeB_1409392b0 {
    uint32_t headerData[1];
    uint32_t baseShape[9];
    Vec3_1409392b0 sweep1;
};

// src: reasoned name (compute Minkowski support difference for aabb(s0) vs ext(s1))
Vec3_1409392b0 ComputeSupportDiff_1409392b0(const ShapeA_1409392b0& a, const ShapeB_1409392b0& b, const Vec3_1409392b0& dir) {
    Vec3_1409392b0 supA = a.box.Support(dir);
    Vec3_1409392b0 negDir = -dir;
    Vec3_1409392b0 supB = FUN_1408cb860(b.baseShape, Vec3_1409392b0(negDir));
    if (b.sweep1.Dot(negDir) > 0.0f) supB += b.sweep1;
    return supA - supB;
}
}   // namespace f4m_1409392b0

// @f4 0x140939420
namespace f4m_140939420 {
struct Vec3_140939420 {
    float x;
    float y;
    float z;
    Vec3_140939420() {}
    Vec3_140939420(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_140939420 operator-() const { return Vec3_140939420(-x, -y, -z); }
    Vec3_140939420 operator-(const Vec3_140939420& o) const { return Vec3_140939420(x - o.x, y - o.y, z - o.z); }
    Vec3_140939420 operator+(const Vec3_140939420& o) const { return Vec3_140939420(x + o.x, y + o.y, z + o.z); }
    Vec3_140939420& operator+=(const Vec3_140939420& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_140939420& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_140939420& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_140939420 {
    Vec3_140939420 minPt;
    Vec3_140939420 maxPt;
    Vec3_140939420 Support(const Vec3_140939420& d) const {
        return Vec3_140939420(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_140939420 {
    Vec3_140939420 pt;
    Vec3_140939420 Support(const Vec3_140939420&) const { return pt; }
};

extern Vec3_140939420 FUN_1408cb980(const void* shape, const Vec3_140939420& dir);
struct ShapeA_140939420 {
    uint32_t headerData[1];
    AABB_140939420 box;
};
struct ShapeB_140939420 {
    uint32_t headerData[1];
    uint32_t baseShape[10];
    Vec3_140939420 sweep1;
};

// src: reasoned name (compute Minkowski support difference for aabb(s0) vs ext(s1))
Vec3_140939420 ComputeSupportDiff_140939420(const ShapeA_140939420& a, const ShapeB_140939420& b, const Vec3_140939420& dir) {
    Vec3_140939420 supA = a.box.Support(dir);
    Vec3_140939420 negDir = -dir;
    Vec3_140939420 supB = FUN_1408cb980(b.baseShape, Vec3_140939420(negDir));
    if (b.sweep1.Dot(negDir) > 0.0f) supB += b.sweep1;
    return supA - supB;
}
}   // namespace f4m_140939420

// @f4 0x140939590
namespace f4m_140939590 {
struct Vec3_140939590 {
    float x;
    float y;
    float z;
    Vec3_140939590() {}
    Vec3_140939590(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_140939590 operator-() const { return Vec3_140939590(-x, -y, -z); }
    Vec3_140939590 operator-(const Vec3_140939590& o) const { return Vec3_140939590(x - o.x, y - o.y, z - o.z); }
    Vec3_140939590 operator+(const Vec3_140939590& o) const { return Vec3_140939590(x + o.x, y + o.y, z + o.z); }
    Vec3_140939590& operator+=(const Vec3_140939590& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_140939590& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_140939590& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_140939590 {
    Vec3_140939590 minPt;
    Vec3_140939590 maxPt;
    Vec3_140939590 Support(const Vec3_140939590& d) const {
        return Vec3_140939590(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_140939590 {
    Vec3_140939590 pt;
    Vec3_140939590 Support(const Vec3_140939590&) const { return pt; }
};

extern Vec3_140939590 FUN_1408cbe90(const void* shape, const Vec3_140939590& dir);
struct ShapeA_140939590 {
    uint32_t headerData[1];
    AABB_140939590 box;
};
struct ShapeB_140939590 {
    uint32_t headerData[1];
    uint32_t baseShape[8];
    Vec3_140939590 sweep1;
};

// src: reasoned name (compute Minkowski support difference for aabb(s0) vs ext(s1))
Vec3_140939590 ComputeSupportDiff_140939590(const ShapeA_140939590& a, const ShapeB_140939590& b, const Vec3_140939590& dir) {
    Vec3_140939590 supA = a.box.Support(dir);
    Vec3_140939590 negDir = -dir;
    Vec3_140939590 supB = FUN_1408cbe90(b.baseShape, Vec3_140939590(negDir));
    if (b.sweep1.Dot(negDir) > 0.0f) supB += b.sweep1;
    return supA - supB;
}
}   // namespace f4m_140939590

// @f4 0x140939700
namespace f4m_140939700 {
struct Vec3_140939700 {
    float x;
    float y;
    float z;
    Vec3_140939700() {}
    Vec3_140939700(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_140939700 operator-() const { return Vec3_140939700(-x, -y, -z); }
    Vec3_140939700 operator-(const Vec3_140939700& o) const { return Vec3_140939700(x - o.x, y - o.y, z - o.z); }
    Vec3_140939700 operator+(const Vec3_140939700& o) const { return Vec3_140939700(x + o.x, y + o.y, z + o.z); }
    Vec3_140939700& operator+=(const Vec3_140939700& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_140939700& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_140939700& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_140939700 {
    Vec3_140939700 minPt;
    Vec3_140939700 maxPt;
    Vec3_140939700 Support(const Vec3_140939700& d) const {
        return Vec3_140939700(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_140939700 {
    Vec3_140939700 pt;
    Vec3_140939700 Support(const Vec3_140939700&) const { return pt; }
};

struct ShapeA_140939700 {
    uint32_t headerData[1];
    AABB_140939700 box;
};
struct ShapeB_140939700 {
    uint64_t headerData[1];
    Point_140939700 base;
    Vec3_140939700 sweep1;
    Vec3_140939700 Support(const Vec3_140939700& d) const {
        Vec3_140939700 p = base.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for aabb(s0) vs point(s1))
Vec3_140939700 ComputeSupportDiff_140939700(const ShapeA_140939700& a, const ShapeB_140939700& b, const Vec3_140939700& dir) {
    Vec3_140939700 supA = a.box.Support(dir);
    Vec3_140939700 negDir = -dir;
    Vec3_140939700 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace f4m_140939700

// @f4 0x140939820
namespace f4m_140939820 {
struct Vec3_140939820 {
    float x;
    float y;
    float z;
    Vec3_140939820() {}
    Vec3_140939820(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_140939820 operator-() const { return Vec3_140939820(-x, -y, -z); }
    Vec3_140939820 operator-(const Vec3_140939820& o) const { return Vec3_140939820(x - o.x, y - o.y, z - o.z); }
    Vec3_140939820 operator+(const Vec3_140939820& o) const { return Vec3_140939820(x + o.x, y + o.y, z + o.z); }
    Vec3_140939820& operator+=(const Vec3_140939820& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_140939820& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_140939820& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_140939820 {
    Vec3_140939820 minPt;
    Vec3_140939820 maxPt;
    Vec3_140939820 Support(const Vec3_140939820& d) const {
        return Vec3_140939820(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_140939820 {
    Vec3_140939820 pt;
    Vec3_140939820 Support(const Vec3_140939820&) const { return pt; }
};

extern Vec3_140939820 FUN_1408cbc50(const void* shape, const Vec3_140939820& dir);
struct ShapeA_140939820 {
    uint32_t headerData[1];
    AABB_140939820 box;
};

// src: reasoned name (compute Minkowski support difference for aabb(s0) vs ext(s0))
Vec3_140939820 ComputeSupportDiff_140939820(const ShapeA_140939820& a, const void* b, const Vec3_140939820& dir) {
    Vec3_140939820 supA = a.box.Support(dir);
    Vec3_140939820 negDir = -dir;
    Vec3_140939820 supB = FUN_1408cbc50(b, negDir);
    return supA - supB;
}
}   // namespace f4m_140939820

// @f4 0x140939900
namespace f4m_140939900 {
struct Vec3_140939900 {
    float x;
    float y;
    float z;
    Vec3_140939900() {}
    Vec3_140939900(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_140939900 operator-() const { return Vec3_140939900(-x, -y, -z); }
    Vec3_140939900 operator-(const Vec3_140939900& o) const { return Vec3_140939900(x - o.x, y - o.y, z - o.z); }
    Vec3_140939900 operator+(const Vec3_140939900& o) const { return Vec3_140939900(x + o.x, y + o.y, z + o.z); }
    Vec3_140939900& operator+=(const Vec3_140939900& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_140939900& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_140939900& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_140939900 {
    Vec3_140939900 minPt;
    Vec3_140939900 maxPt;
    Vec3_140939900 Support(const Vec3_140939900& d) const {
        return Vec3_140939900(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_140939900 {
    Vec3_140939900 pt;
    Vec3_140939900 Support(const Vec3_140939900&) const { return pt; }
};

extern Vec3_140939900 FUN_1408cb860(const void* shape, const Vec3_140939900& dir);
struct ShapeA_140939900 {
    uint32_t headerData[1];
    AABB_140939900 box;
};

// src: reasoned name (compute Minkowski support difference for aabb(s0) vs ext(s0))
Vec3_140939900 ComputeSupportDiff_140939900(const ShapeA_140939900& a, const void* b, const Vec3_140939900& dir) {
    Vec3_140939900 supA = a.box.Support(dir);
    Vec3_140939900 negDir = -dir;
    Vec3_140939900 supB = FUN_1408cb860(b, negDir);
    return supA - supB;
}
}   // namespace f4m_140939900

// @f4 0x1409399e0
namespace f4m_1409399e0 {
struct Vec3_1409399e0 {
    float x;
    float y;
    float z;
    Vec3_1409399e0() {}
    Vec3_1409399e0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_1409399e0 operator-() const { return Vec3_1409399e0(-x, -y, -z); }
    Vec3_1409399e0 operator-(const Vec3_1409399e0& o) const { return Vec3_1409399e0(x - o.x, y - o.y, z - o.z); }
    Vec3_1409399e0 operator+(const Vec3_1409399e0& o) const { return Vec3_1409399e0(x + o.x, y + o.y, z + o.z); }
    Vec3_1409399e0& operator+=(const Vec3_1409399e0& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_1409399e0& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_1409399e0& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_1409399e0 {
    Vec3_1409399e0 minPt;
    Vec3_1409399e0 maxPt;
    Vec3_1409399e0 Support(const Vec3_1409399e0& d) const {
        return Vec3_1409399e0(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_1409399e0 {
    Vec3_1409399e0 pt;
    Vec3_1409399e0 Support(const Vec3_1409399e0&) const { return pt; }
};

extern Vec3_1409399e0 FUN_1408cb980(const void* shape, const Vec3_1409399e0& dir);
struct ShapeA_1409399e0 {
    uint32_t headerData[1];
    AABB_1409399e0 box;
};

// src: reasoned name (compute Minkowski support difference for aabb(s0) vs ext(s0))
Vec3_1409399e0 ComputeSupportDiff_1409399e0(const ShapeA_1409399e0& a, const void* b, const Vec3_1409399e0& dir) {
    Vec3_1409399e0 supA = a.box.Support(dir);
    Vec3_1409399e0 negDir = -dir;
    Vec3_1409399e0 supB = FUN_1408cb980(b, negDir);
    return supA - supB;
}
}   // namespace f4m_1409399e0

// @f4 0x140939ac0
namespace f4m_140939ac0 {
struct Vec3_140939ac0 {
    float x;
    float y;
    float z;
    Vec3_140939ac0() {}
    Vec3_140939ac0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_140939ac0 operator-() const { return Vec3_140939ac0(-x, -y, -z); }
    Vec3_140939ac0 operator-(const Vec3_140939ac0& o) const { return Vec3_140939ac0(x - o.x, y - o.y, z - o.z); }
    Vec3_140939ac0 operator+(const Vec3_140939ac0& o) const { return Vec3_140939ac0(x + o.x, y + o.y, z + o.z); }
    Vec3_140939ac0& operator+=(const Vec3_140939ac0& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_140939ac0& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_140939ac0& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_140939ac0 {
    Vec3_140939ac0 minPt;
    Vec3_140939ac0 maxPt;
    Vec3_140939ac0 Support(const Vec3_140939ac0& d) const {
        return Vec3_140939ac0(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_140939ac0 {
    Vec3_140939ac0 pt;
    Vec3_140939ac0 Support(const Vec3_140939ac0&) const { return pt; }
};

extern Vec3_140939ac0 FUN_1408cbe90(const void* shape, const Vec3_140939ac0& dir);
struct ShapeA_140939ac0 {
    uint32_t headerData[1];
    AABB_140939ac0 box;
};

// src: reasoned name (compute Minkowski support difference for aabb(s0) vs ext(s0))
Vec3_140939ac0 ComputeSupportDiff_140939ac0(const ShapeA_140939ac0& a, const void* b, const Vec3_140939ac0& dir) {
    Vec3_140939ac0 supA = a.box.Support(dir);
    Vec3_140939ac0 negDir = -dir;
    Vec3_140939ac0 supB = FUN_1408cbe90(b, negDir);
    return supA - supB;
}
}   // namespace f4m_140939ac0

// @f4 0x140939ba0
namespace f4m_140939ba0 {
struct Vec3_140939ba0
{
    Vec3_140939ba0() {}
    Vec3_140939ba0(const Vec3_140939ba0& other) : x(other.x), y(other.y), z(other.z) {}
    float x, y, z;
};

struct Object_140939ba0
{
    char pad00[0x10];
    char sub[0x60];                 // 0x10
    float nx, ny, nz;               // 0x70
};

Vec3_140939ba0 FUN_1408cbc50(const void* sub);

Vec3_140939ba0 FUN_140939ba0(const Object_140939ba0* self, const Vec3_140939ba0* direction)
{
    Vec3_140939ba0 result = FUN_1408cbc50(self->sub);
    if (self->nx * direction->x + self->ny * direction->y + self->nz * direction->z > 0.0f)
    {
        result.x = self->nx + result.x;
        result.y = result.y + self->ny;
        result.z = self->nz + result.z;
    }
    return result;
}
}   // namespace f4m_140939ba0

// @f4 0x140939c30
namespace f4m_140939c30 {
struct Object;

struct Vector3 {
    float x;
    float y;
    float z;
};

void FUN_1408cbc50(Vector3* result, Object* object, const Vector3* vector);
void FUN_1408cbc50(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 FUN_140939c30(Object* first, Object* second, const Vector3& vector)
{
    Vector3 base;
    FUN_1408cbc50(&base, first, &vector);
    Vector3 negated = { -vector.x, -vector.y, -vector.z };
    Vector3 offset;
    FUN_1408cbc50(&offset, second, &negated);
    Vector3 result = { base.x - offset.x, base.y - offset.y, base.z - offset.z };
    return result;
}
}   // namespace f4m_140939c30

// @f4 0x140939ce0
namespace f4m_140939ce0 {
struct Vec3_140939ce0 {
    float x;
    float y;
    float z;
    Vec3_140939ce0() {}
    Vec3_140939ce0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_140939ce0 operator-() const { return Vec3_140939ce0(-x, -y, -z); }
    Vec3_140939ce0 operator-(const Vec3_140939ce0& o) const { return Vec3_140939ce0(x - o.x, y - o.y, z - o.z); }
    Vec3_140939ce0 operator+(const Vec3_140939ce0& o) const { return Vec3_140939ce0(x + o.x, y + o.y, z + o.z); }
    Vec3_140939ce0& operator+=(const Vec3_140939ce0& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_140939ce0& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_140939ce0& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_140939ce0 {
    Vec3_140939ce0 minPt;
    Vec3_140939ce0 maxPt;
    Vec3_140939ce0 Support(const Vec3_140939ce0& d) const {
        return Vec3_140939ce0(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_140939ce0 {
    Vec3_140939ce0 pt;
    Vec3_140939ce0 Support(const Vec3_140939ce0&) const { return pt; }
};

extern Vec3_140939ce0 FUN_1408cbc50(const void* shape, const Vec3_140939ce0& dir);
struct ShapeB_140939ce0 {
    uint32_t headerData[3];
    AABB_140939ce0 box;
    Vec3_140939ce0 sweep1;
    Vec3_140939ce0 sweep2;
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs aabb(s2))
Vec3_140939ce0 ComputeSupportDiff_140939ce0(const void* a, const ShapeB_140939ce0& b, const Vec3_140939ce0& dir) {
    Vec3_140939ce0 supA = FUN_1408cbc50(a, dir);
    Vec3_140939ce0 negDir = -dir;
    Vec3_140939ce0 supB = b.box.Support(negDir);
    if (b.sweep1.Dot(negDir) > 0.0f) supB += b.sweep1;
    if (b.sweep2.Dot(negDir) > 0.0f) supB += b.sweep2;
    return supA - supB;
}
}   // namespace f4m_140939ce0

// @f4 0x140939e90
namespace f4m_140939e90 {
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
Vec3 FUN_1408cbc50(void* owner, const Vec3* direction);
void FUN_1408cbc50(Vec3* result, const Vec3* first, const Vec3* second);

// Offsets a point against a direction relative to a placement.
Vec3 FUN_140939e90(void* owner, const Placement* placement, const Vec3* direction)
{
    Vec3 base = FUN_1408cbc50(owner, direction);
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
}   // namespace f4m_140939e90
