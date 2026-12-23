// src/f4staging/f4blk_140920000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x14092f0c0
namespace f4m_14092f0c0 {
struct _14092f0c0_Vec3 {
    float x, y, z;
};

struct _14092f0c0_A {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _14092f0c0_Vec3 v1;
};

struct _14092f0c0_B {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    _14092f0c0_Vec3 v1;
    _14092f0c0_Vec3 v2;
};

extern "C" {
void FUN_1408cbc50(_14092f0c0_Vec3* out, void* obj, const _14092f0c0_Vec3* dir);
void FUN_1408cbe90(_14092f0c0_Vec3* out, void* obj, const _14092f0c0_Vec3* dir);
}

static inline _14092f0c0_Vec3 _14092f0c0_SupA(void* inner, const _14092f0c0_Vec3& v, const _14092f0c0_Vec3& dir) {
    _14092f0c0_Vec3 s;
    FUN_1408cbc50(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline _14092f0c0_Vec3 _14092f0c0_SupB(void* inner, const _14092f0c0_Vec3& v1, const _14092f0c0_Vec3& v2, float dx, float dy, float dz) {
    _14092f0c0_Vec3 d = { dx, dy, dz };
    _14092f0c0_Vec3 s;
    FUN_1408cbe90(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_14092f0c0_Vec3* GetNestedSupportDiff_14092f0c0(_14092f0c0_Vec3* out, _14092f0c0_A* a, _14092f0c0_B* b, const _14092f0c0_Vec3* dir) {
    _14092f0c0_Vec3 sA = _14092f0c0_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _14092f0c0_Vec3 sB = _14092f0c0_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_14092f0c0

// @f4 0x14092f2b0
namespace f4m_14092f2b0 {
struct _14092f2b0_Vec3 {
    float x, y, z;
};

struct _14092f2b0_A {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _14092f2b0_Vec3 v1;
};

struct _14092f2b0_B {
    uint8_t pad00[0xc];
    _14092f2b0_Vec3 c0c;
    _14092f2b0_Vec3 v1;
    _14092f2b0_Vec3 v2;
};

extern "C" void FUN_1408cbc50(_14092f2b0_Vec3* out, void* obj, const _14092f2b0_Vec3* dir);

static inline _14092f2b0_Vec3 _14092f2b0_SupA(void* inner, const _14092f2b0_Vec3& v, const _14092f2b0_Vec3& dir) {
    _14092f2b0_Vec3 s;
    FUN_1408cbc50(&s, inner, &dir);
    float d = v.x * dir.x;
    d += v.y * dir.y;
    d += v.z * dir.z;
    if (d > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline _14092f2b0_Vec3 _14092f2b0_SupB(const _14092f2b0_B* b, float dx, float dy, float dz) {
    _14092f2b0_Vec3 s = b->c0c;
    float d1 = b->v1.y * dy;
    d1 += b->v1.x * dx;
    d1 += b->v1.z * dz;
    if (d1 > 0.0f) {
        s.x += b->v1.x;
        s.y += b->v1.y;
        s.z += b->v1.z;
    }
    float d2 = b->v2.y * dy;
    d2 += b->v2.x * dx;
    d2 += b->v2.z * dz;
    if (d2 > 0.0f) {
        s.x += b->v2.x;
        s.y += b->v2.y;
        s.z += b->v2.z;
    }
    return s;
}

// Returns support vertex difference between translated shape A and two-extent box B.
// src: reasoned name
_14092f2b0_Vec3* SupportDiff_14092f2b0(_14092f2b0_Vec3* out, _14092f2b0_A* a, const _14092f2b0_B* b, const _14092f2b0_Vec3* dir) {
    _14092f2b0_Vec3 sA = _14092f2b0_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _14092f2b0_Vec3 sB = _14092f2b0_SupB(b, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_14092f2b0

// @f4 0x14092f6b0
namespace f4m_14092f6b0 {
struct Vec3_14092f6b0 {
    float x;
    float y;
    float z;
    Vec3_14092f6b0() {}
    Vec3_14092f6b0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_14092f6b0 operator-() const { return Vec3_14092f6b0(-x, -y, -z); }
    Vec3_14092f6b0 operator-(const Vec3_14092f6b0& o) const { return Vec3_14092f6b0(x - o.x, y - o.y, z - o.z); }
    Vec3_14092f6b0 operator+(const Vec3_14092f6b0& o) const { return Vec3_14092f6b0(x + o.x, y + o.y, z + o.z); }
    Vec3_14092f6b0& operator+=(const Vec3_14092f6b0& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_14092f6b0& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_14092f6b0& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_14092f6b0 {
    Vec3_14092f6b0 minPt;
    Vec3_14092f6b0 maxPt;
    Vec3_14092f6b0 Support(const Vec3_14092f6b0& d) const {
        return Vec3_14092f6b0(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_14092f6b0 {
    Vec3_14092f6b0 pt;
    Vec3_14092f6b0 Support(const Vec3_14092f6b0&) const { return pt; }
};

extern Vec3_14092f6b0 FUN_1408cbc50(const void* shape, const Vec3_14092f6b0& dir);
struct ShapeA_14092f6b0 {
    uint64_t headerData[2];
    uint64_t baseShape[12];
    Vec3_14092f6b0 sweep1;
};
struct ShapeB_14092f6b0 {
    uint64_t headerData[1];
    AABB_14092f6b0 box;
    Vec3_14092f6b0 sweep1;
    Vec3_14092f6b0 Support(const Vec3_14092f6b0& d) const {
        Vec3_14092f6b0 p = box.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs aabb(s1))
Vec3_14092f6b0 ComputeSupportDiff_14092f6b0(const ShapeA_14092f6b0& a, const ShapeB_14092f6b0& b, const Vec3_14092f6b0& dir) {
    Vec3_14092f6b0 supA = FUN_1408cbc50(a.baseShape, dir);
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3_14092f6b0 negDir = -dir;
    Vec3_14092f6b0 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace f4m_14092f6b0

// @f4 0x14092f8a0
namespace f4m_14092f8a0 {
struct _14092f8a0_Vec3 {
    float x, y, z;
};

struct _14092f8a0_A {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _14092f8a0_Vec3 ext;
};

struct _14092f8a0_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _14092f8a0_Vec3 ext;
};

extern "C" {
void FUN_1408cbc50(_14092f8a0_Vec3* out, void* obj, const _14092f8a0_Vec3* dir);
void FUN_1408cb860(_14092f8a0_Vec3* out, void* obj, const _14092f8a0_Vec3* dir);
}

static inline _14092f8a0_Vec3 _14092f8a0_SupA(void* inner, const _14092f8a0_Vec3& v, const _14092f8a0_Vec3& dir) {
    _14092f8a0_Vec3 s;
    FUN_1408cbc50(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _14092f8a0_Vec3 _14092f8a0_SupB(void* inner, const _14092f8a0_Vec3& v, float dx, float dy, float dz) {
    _14092f8a0_Vec3 d = { dx, dy, dz };
    _14092f8a0_Vec3 s;
    FUN_1408cb860(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
_14092f8a0_Vec3* FUN_14092f8a0(_14092f8a0_Vec3* out, _14092f8a0_A* a, _14092f8a0_B* b, const _14092f8a0_Vec3* dir) {
    _14092f8a0_Vec3 sA = _14092f8a0_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _14092f8a0_Vec3 sB = _14092f8a0_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_14092f8a0

// @f4 0x14092fa50
namespace f4m_14092fa50 {
struct _14092fa50_Vec3 {
    float x, y, z;
};

struct _14092fa50_A {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _14092fa50_Vec3 ext;
};

struct _14092fa50_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _14092fa50_Vec3 ext;
};

extern "C" {
void FUN_1408cbc50(_14092fa50_Vec3* out, void* obj, const _14092fa50_Vec3* dir);
void FUN_1408cb980(_14092fa50_Vec3* out, void* obj, const _14092fa50_Vec3* dir);
}

static inline _14092fa50_Vec3 _14092fa50_SupA(void* inner, const _14092fa50_Vec3& v, const _14092fa50_Vec3& dir) {
    _14092fa50_Vec3 s;
    FUN_1408cbc50(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _14092fa50_Vec3 _14092fa50_SupB(void* inner, const _14092fa50_Vec3& v, float dx, float dy, float dz) {
    _14092fa50_Vec3 d = { dx, dy, dz };
    _14092fa50_Vec3 s;
    FUN_1408cb980(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
_14092fa50_Vec3* FUN_14092fa50(_14092fa50_Vec3* out, _14092fa50_A* a, _14092fa50_B* b, const _14092fa50_Vec3* dir) {
    _14092fa50_Vec3 sA = _14092fa50_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _14092fa50_Vec3 sB = _14092fa50_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_14092fa50

// @f4 0x14092fc00
namespace f4m_14092fc00 {
struct _14092fc00_Vec3 {
    float x, y, z;
};

struct _14092fc00_A {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _14092fc00_Vec3 ext;
};

struct _14092fc00_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _14092fc00_Vec3 ext;
};

extern "C" {
void FUN_1408cbc50(_14092fc00_Vec3* out, void* obj, const _14092fc00_Vec3* dir);
void FUN_1408cbe90(_14092fc00_Vec3* out, void* obj, const _14092fc00_Vec3* dir);
}

static inline _14092fc00_Vec3 _14092fc00_SupA(void* inner, const _14092fc00_Vec3& v, const _14092fc00_Vec3& dir) {
    _14092fc00_Vec3 s;
    FUN_1408cbc50(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _14092fc00_Vec3 _14092fc00_SupB(void* inner, const _14092fc00_Vec3& v, float dx, float dy, float dz) {
    _14092fc00_Vec3 d = { dx, dy, dz };
    _14092fc00_Vec3 s;
    FUN_1408cbe90(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
_14092fc00_Vec3* FUN_14092fc00(_14092fc00_Vec3* out, _14092fc00_A* a, _14092fc00_B* b, const _14092fc00_Vec3* dir) {
    _14092fc00_Vec3 sA = _14092fc00_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _14092fc00_Vec3 sB = _14092fc00_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_14092fc00

// @f4 0x14092fdb0
namespace f4m_14092fdb0 {
struct Vec3_14092fdb0 {
    float x;
    float y;
    float z;
    Vec3_14092fdb0() {}
    Vec3_14092fdb0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_14092fdb0 operator-() const { return Vec3_14092fdb0(-x, -y, -z); }
    Vec3_14092fdb0 operator-(const Vec3_14092fdb0& o) const { return Vec3_14092fdb0(x - o.x, y - o.y, z - o.z); }
    Vec3_14092fdb0 operator+(const Vec3_14092fdb0& o) const { return Vec3_14092fdb0(x + o.x, y + o.y, z + o.z); }
    Vec3_14092fdb0& operator+=(const Vec3_14092fdb0& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_14092fdb0& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_14092fdb0& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_14092fdb0 {
    Vec3_14092fdb0 minPt;
    Vec3_14092fdb0 maxPt;
    Vec3_14092fdb0 Support(const Vec3_14092fdb0& d) const {
        return Vec3_14092fdb0(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_14092fdb0 {
    Vec3_14092fdb0 pt;
    Vec3_14092fdb0 Support(const Vec3_14092fdb0&) const { return pt; }
};

extern Vec3_14092fdb0 FUN_1408cbc50(const void* shape, const Vec3_14092fdb0& dir);
struct ShapeA_14092fdb0 {
    uint64_t headerData[2];
    uint64_t baseShape[12];
    Vec3_14092fdb0 sweep1;
};
struct ShapeB_14092fdb0 {
    uint64_t headerData[1];
    Point_14092fdb0 base;
    Vec3_14092fdb0 sweep1;
    Vec3_14092fdb0 Support(const Vec3_14092fdb0& d) const {
        Vec3_14092fdb0 p = base.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs point(s1))
Vec3_14092fdb0 ComputeSupportDiff_14092fdb0(const ShapeA_14092fdb0& a, const ShapeB_14092fdb0& b, const Vec3_14092fdb0& dir) {
    Vec3_14092fdb0 supA = FUN_1408cbc50(a.baseShape, dir);
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3_14092fdb0 negDir = -dir;
    Vec3_14092fdb0 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace f4m_14092fdb0

// @f4 0x14092ff40
namespace f4m_14092ff40 {
struct Vec3_14092ff40 {
    float x;
    float y;
    float z;
    Vec3_14092ff40() {}
    Vec3_14092ff40(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_14092ff40 operator-() const { return Vec3_14092ff40(-x, -y, -z); }
    Vec3_14092ff40 operator-(const Vec3_14092ff40& o) const { return Vec3_14092ff40(x - o.x, y - o.y, z - o.z); }
    Vec3_14092ff40 operator+(const Vec3_14092ff40& o) const { return Vec3_14092ff40(x + o.x, y + o.y, z + o.z); }
    Vec3_14092ff40& operator+=(const Vec3_14092ff40& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_14092ff40& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_14092ff40& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_14092ff40 {
    Vec3_14092ff40 minPt;
    Vec3_14092ff40 maxPt;
    Vec3_14092ff40 Support(const Vec3_14092ff40& d) const {
        return Vec3_14092ff40(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_14092ff40 {
    Vec3_14092ff40 pt;
    Vec3_14092ff40 Support(const Vec3_14092ff40&) const { return pt; }
};

extern Vec3_14092ff40 FUN_1408cbc50(const void* shape, const Vec3_14092ff40& dir);
struct ShapeA_14092ff40 {
    uint64_t headerData[2];
    uint64_t baseShape[12];
    Vec3_14092ff40 sweep1;
};
struct ShapeB_14092ff40 {
    uint32_t headerData[1];
    AABB_14092ff40 box;
    Vec3_14092ff40 Support(const Vec3_14092ff40& d) const {
        Vec3_14092ff40 p = box.Support(d);
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs aabb(s0))
Vec3_14092ff40 ComputeSupportDiff_14092ff40(const ShapeA_14092ff40& a, const ShapeB_14092ff40& b, const Vec3_14092ff40& dir) {
    Vec3_14092ff40 supA = FUN_1408cbc50(a.baseShape, dir);
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3_14092ff40 negDir = -dir;
    Vec3_14092ff40 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace f4m_14092ff40
