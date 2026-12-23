// src/f4staging/f4blk_140930000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x140935160
namespace f4m_140935160 {
struct _140935160_Vec3 {
    float x, y, z;
};

struct _140935160_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _140935160_Vec3 v1;
};

struct _140935160_B {
    uint8_t pad00[0xc];
    _140935160_Vec3 c0c;
    _140935160_Vec3 v1;
    _140935160_Vec3 v2;
};

extern "C" void FUN_1408cbe90(_140935160_Vec3* out, void* obj, const _140935160_Vec3* dir);

static inline _140935160_Vec3 _140935160_SupA(void* inner, const _140935160_Vec3& v, const _140935160_Vec3& dir) {
    _140935160_Vec3 s;
    FUN_1408cbe90(&s, inner, &dir);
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

static __forceinline _140935160_Vec3 _140935160_SupB(const _140935160_B* b, float dx, float dy, float dz) {
    _140935160_Vec3 s = b->c0c;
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
_140935160_Vec3* SupportDiff_140935160(_140935160_Vec3* out, _140935160_A* a, const _140935160_B* b, const _140935160_Vec3* dir) {
    _140935160_Vec3 sA = _140935160_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140935160_Vec3 sB = _140935160_SupB(b, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140935160

// @f4 0x140935560
namespace f4m_140935560 {
struct Vec3_140935560 {
    float x;
    float y;
    float z;
    Vec3_140935560() {}
    Vec3_140935560(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_140935560 operator-() const { return Vec3_140935560(-x, -y, -z); }
    Vec3_140935560 operator-(const Vec3_140935560& o) const { return Vec3_140935560(x - o.x, y - o.y, z - o.z); }
    Vec3_140935560 operator+(const Vec3_140935560& o) const { return Vec3_140935560(x + o.x, y + o.y, z + o.z); }
    Vec3_140935560& operator+=(const Vec3_140935560& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_140935560& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_140935560& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_140935560 {
    Vec3_140935560 minPt;
    Vec3_140935560 maxPt;
    Vec3_140935560 Support(const Vec3_140935560& d) const {
        return Vec3_140935560(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_140935560 {
    Vec3_140935560 pt;
    Vec3_140935560 Support(const Vec3_140935560&) const { return pt; }
};

extern Vec3_140935560 FUN_1408cbe90(const void* shape, const Vec3_140935560& dir);
struct ShapeA_140935560 {
    uint32_t headerData[1];
    uint32_t baseShape[8];
    Vec3_140935560 sweep1;
};
struct ShapeB_140935560 {
    uint32_t headerData[2];
    AABB_140935560 box;
    Vec3_140935560 sweep1;
    Vec3_140935560 Support(const Vec3_140935560& d) const {
        Vec3_140935560 p = box.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs aabb(s1))
Vec3_140935560 ComputeSupportDiff_140935560(const ShapeA_140935560& a, const ShapeB_140935560& b, const Vec3_140935560& dir) {
    Vec3_140935560 supA = FUN_1408cbe90(a.baseShape, dir);
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3_140935560 negDir = -dir;
    Vec3_140935560 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace f4m_140935560

// @f4 0x140935750
namespace f4m_140935750 {
struct _140935750_Vec3 {
    float x, y, z;
};

struct _140935750_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _140935750_Vec3 ext;
};

struct _140935750_B {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _140935750_Vec3 ext;
};

extern "C" {
void FUN_1408cbe90(_140935750_Vec3* out, void* obj, const _140935750_Vec3* dir);
void FUN_1408cbc50(_140935750_Vec3* out, void* obj, const _140935750_Vec3* dir);
}

static inline _140935750_Vec3 _140935750_SupA(void* inner, const _140935750_Vec3& v, const _140935750_Vec3& dir) {
    _140935750_Vec3 s;
    FUN_1408cbe90(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _140935750_Vec3 _140935750_SupB(void* inner, const _140935750_Vec3& v, float dx, float dy, float dz) {
    _140935750_Vec3 d = { dx, dy, dz };
    _140935750_Vec3 s;
    FUN_1408cbc50(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
_140935750_Vec3* FUN_140935750(_140935750_Vec3* out, _140935750_A* a, _140935750_B* b, const _140935750_Vec3* dir) {
    _140935750_Vec3 sA = _140935750_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140935750_Vec3 sB = _140935750_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140935750

// @f4 0x140935900
namespace f4m_140935900 {
struct _140935900_Vec3 {
    float x, y, z;
};

struct _140935900_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _140935900_Vec3 ext;
};

struct _140935900_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _140935900_Vec3 ext;
};

extern "C" {
void FUN_1408cbe90(_140935900_Vec3* out, void* obj, const _140935900_Vec3* dir);
void FUN_1408cb860(_140935900_Vec3* out, void* obj, const _140935900_Vec3* dir);
}

static inline _140935900_Vec3 _140935900_SupA(void* inner, const _140935900_Vec3& v, const _140935900_Vec3& dir) {
    _140935900_Vec3 s;
    FUN_1408cbe90(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _140935900_Vec3 _140935900_SupB(void* inner, const _140935900_Vec3& v, float dx, float dy, float dz) {
    _140935900_Vec3 d = { dx, dy, dz };
    _140935900_Vec3 s;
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
_140935900_Vec3* FUN_140935900(_140935900_Vec3* out, _140935900_A* a, _140935900_B* b, const _140935900_Vec3* dir) {
    _140935900_Vec3 sA = _140935900_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140935900_Vec3 sB = _140935900_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140935900

// @f4 0x140935ab0
namespace f4m_140935ab0 {
struct _140935ab0_Vec3 {
    float x, y, z;
};

struct _140935ab0_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _140935ab0_Vec3 ext;
};

struct _140935ab0_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _140935ab0_Vec3 ext;
};

extern "C" {
void FUN_1408cbe90(_140935ab0_Vec3* out, void* obj, const _140935ab0_Vec3* dir);
void FUN_1408cb980(_140935ab0_Vec3* out, void* obj, const _140935ab0_Vec3* dir);
}

static inline _140935ab0_Vec3 _140935ab0_SupA(void* inner, const _140935ab0_Vec3& v, const _140935ab0_Vec3& dir) {
    _140935ab0_Vec3 s;
    FUN_1408cbe90(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _140935ab0_Vec3 _140935ab0_SupB(void* inner, const _140935ab0_Vec3& v, float dx, float dy, float dz) {
    _140935ab0_Vec3 d = { dx, dy, dz };
    _140935ab0_Vec3 s;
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
_140935ab0_Vec3* FUN_140935ab0(_140935ab0_Vec3* out, _140935ab0_A* a, _140935ab0_B* b, const _140935ab0_Vec3* dir) {
    _140935ab0_Vec3 sA = _140935ab0_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140935ab0_Vec3 sB = _140935ab0_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140935ab0

// @f4 0x140935c60
namespace f4m_140935c60 {
struct Vec3_140935c60 {
    float x;
    float y;
    float z;
    Vec3_140935c60() {}
    Vec3_140935c60(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_140935c60 operator-() const { return Vec3_140935c60(-x, -y, -z); }
    Vec3_140935c60 operator-(const Vec3_140935c60& o) const { return Vec3_140935c60(x - o.x, y - o.y, z - o.z); }
    Vec3_140935c60 operator+(const Vec3_140935c60& o) const { return Vec3_140935c60(x + o.x, y + o.y, z + o.z); }
    Vec3_140935c60& operator+=(const Vec3_140935c60& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_140935c60& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_140935c60& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_140935c60 {
    Vec3_140935c60 minPt;
    Vec3_140935c60 maxPt;
    Vec3_140935c60 Support(const Vec3_140935c60& d) const {
        return Vec3_140935c60(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_140935c60 {
    Vec3_140935c60 pt;
    Vec3_140935c60 Support(const Vec3_140935c60&) const { return pt; }
};

extern Vec3_140935c60 FUN_1408cbe90(const void* shape, const Vec3_140935c60& dir);
struct ShapeA_140935c60 {
    uint32_t headerData[1];
    uint32_t baseShape[8];
    Vec3_140935c60 sweep1;
};
struct ShapeB_140935c60 {
    uint32_t headerData[2];
    Point_140935c60 base;
    Vec3_140935c60 sweep1;
    Vec3_140935c60 Support(const Vec3_140935c60& d) const {
        Vec3_140935c60 p = base.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs point(s1))
Vec3_140935c60 ComputeSupportDiff_140935c60(const ShapeA_140935c60& a, const ShapeB_140935c60& b, const Vec3_140935c60& dir) {
    Vec3_140935c60 supA = FUN_1408cbe90(a.baseShape, dir);
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3_140935c60 negDir = -dir;
    Vec3_140935c60 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace f4m_140935c60

// @f4 0x140935df0
namespace f4m_140935df0 {
struct Vec3_140935df0 {
    float x;
    float y;
    float z;
    Vec3_140935df0() {}
    Vec3_140935df0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_140935df0 operator-() const { return Vec3_140935df0(-x, -y, -z); }
    Vec3_140935df0 operator-(const Vec3_140935df0& o) const { return Vec3_140935df0(x - o.x, y - o.y, z - o.z); }
    Vec3_140935df0 operator+(const Vec3_140935df0& o) const { return Vec3_140935df0(x + o.x, y + o.y, z + o.z); }
    Vec3_140935df0& operator+=(const Vec3_140935df0& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_140935df0& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_140935df0& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_140935df0 {
    Vec3_140935df0 minPt;
    Vec3_140935df0 maxPt;
    Vec3_140935df0 Support(const Vec3_140935df0& d) const {
        return Vec3_140935df0(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_140935df0 {
    Vec3_140935df0 pt;
    Vec3_140935df0 Support(const Vec3_140935df0&) const { return pt; }
};

extern Vec3_140935df0 FUN_1408cbe90(const void* shape, const Vec3_140935df0& dir);
struct ShapeA_140935df0 {
    uint32_t headerData[1];
    uint32_t baseShape[8];
    Vec3_140935df0 sweep1;
};
struct ShapeB_140935df0 {
    uint32_t headerData[1];
    AABB_140935df0 box;
    Vec3_140935df0 Support(const Vec3_140935df0& d) const {
        Vec3_140935df0 p = box.Support(d);
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs aabb(s0))
Vec3_140935df0 ComputeSupportDiff_140935df0(const ShapeA_140935df0& a, const ShapeB_140935df0& b, const Vec3_140935df0& dir) {
    Vec3_140935df0 supA = FUN_1408cbe90(a.baseShape, dir);
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3_140935df0 negDir = -dir;
    Vec3_140935df0 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace f4m_140935df0

// @f4 0x140935f10
namespace f4m_140935f10 {
struct _140935f10_Vec3 {
    float x, y, z;
};

struct _140935f10_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _140935f10_Vec3 ext;
};

extern "C" {
void FUN_1408cbe90(_140935f10_Vec3* out, void* obj, const _140935f10_Vec3* dir);
void FUN_1408cbc50(_140935f10_Vec3* out, void* obj, const _140935f10_Vec3* dir);
}

static inline _140935f10_Vec3 _140935f10_SupA(void* inner, const _140935f10_Vec3& v, const _140935f10_Vec3& dir) {
    _140935f10_Vec3 s;
    FUN_1408cbe90(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
_140935f10_Vec3* FUN_140935f10(_140935f10_Vec3* out, _140935f10_A* a, void* b, const _140935f10_Vec3* dir) {
    _140935f10_Vec3 sA = _140935f10_SupA(a->inner, a->ext, *dir);
    _140935f10_Vec3 sB;
    {
        _140935f10_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        FUN_1408cbc50(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140935f10
