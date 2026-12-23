// src/f4staging/f4blk_140930000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x140931050
namespace f4m_140931050 {
struct _140931050_Vec3 {
    float x, y, z;
};

struct _140931050_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _140931050_Vec3 v1;
};

struct _140931050_B {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    _140931050_Vec3 v1;
    _140931050_Vec3 v2;
};

extern "C" {
void FUN_1408cb860(_140931050_Vec3* out, void* obj, const _140931050_Vec3* dir);
void FUN_1408cbe90(_140931050_Vec3* out, void* obj, const _140931050_Vec3* dir);
}

static inline _140931050_Vec3 _140931050_SupA(void* inner, const _140931050_Vec3& v, const _140931050_Vec3& dir) {
    _140931050_Vec3 s;
    FUN_1408cb860(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline _140931050_Vec3 _140931050_SupB(void* inner, const _140931050_Vec3& v1, const _140931050_Vec3& v2, float dx, float dy, float dz) {
    _140931050_Vec3 d = { dx, dy, dz };
    _140931050_Vec3 s;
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
_140931050_Vec3* GetNestedSupportDiff_140931050(_140931050_Vec3* out, _140931050_A* a, _140931050_B* b, const _140931050_Vec3* dir) {
    _140931050_Vec3 sA = _140931050_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140931050_Vec3 sB = _140931050_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140931050

// @f4 0x140931240
namespace f4m_140931240 {
struct _140931240_Vec3 {
    float x, y, z;
};

struct _140931240_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _140931240_Vec3 v1;
};

struct _140931240_B {
    uint8_t pad00[0xc];
    _140931240_Vec3 c0c;
    _140931240_Vec3 v1;
    _140931240_Vec3 v2;
};

extern "C" void FUN_1408cb860(_140931240_Vec3* out, void* obj, const _140931240_Vec3* dir);

static inline _140931240_Vec3 _140931240_SupA(void* inner, const _140931240_Vec3& v, const _140931240_Vec3& dir) {
    _140931240_Vec3 s;
    FUN_1408cb860(&s, inner, &dir);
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

static __forceinline _140931240_Vec3 _140931240_SupB(const _140931240_B* b, float dx, float dy, float dz) {
    _140931240_Vec3 s = b->c0c;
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
_140931240_Vec3* SupportDiff_140931240(_140931240_Vec3* out, _140931240_A* a, const _140931240_B* b, const _140931240_Vec3* dir) {
    _140931240_Vec3 sA = _140931240_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140931240_Vec3 sB = _140931240_SupB(b, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140931240

// @f4 0x140931640
namespace f4m_140931640 {
struct Vec3_140931640 {
    float x;
    float y;
    float z;
    Vec3_140931640() {}
    Vec3_140931640(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_140931640 operator-() const { return Vec3_140931640(-x, -y, -z); }
    Vec3_140931640 operator-(const Vec3_140931640& o) const { return Vec3_140931640(x - o.x, y - o.y, z - o.z); }
    Vec3_140931640 operator+(const Vec3_140931640& o) const { return Vec3_140931640(x + o.x, y + o.y, z + o.z); }
    Vec3_140931640& operator+=(const Vec3_140931640& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_140931640& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_140931640& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_140931640 {
    Vec3_140931640 minPt;
    Vec3_140931640 maxPt;
    Vec3_140931640 Support(const Vec3_140931640& d) const {
        return Vec3_140931640(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_140931640 {
    Vec3_140931640 pt;
    Vec3_140931640 Support(const Vec3_140931640&) const { return pt; }
};

extern Vec3_140931640 FUN_1408cb860(const void* shape, const Vec3_140931640& dir);
struct ShapeA_140931640 {
    uint32_t headerData[1];
    uint32_t baseShape[9];
    Vec3_140931640 sweep1;
};
struct ShapeB_140931640 {
    uint64_t headerData[1];
    AABB_140931640 box;
    Vec3_140931640 sweep1;
    Vec3_140931640 Support(const Vec3_140931640& d) const {
        Vec3_140931640 p = box.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs aabb(s1))
Vec3_140931640 ComputeSupportDiff_140931640(const ShapeA_140931640& a, const ShapeB_140931640& b, const Vec3_140931640& dir) {
    Vec3_140931640 supA = FUN_1408cb860(a.baseShape, dir);
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3_140931640 negDir = -dir;
    Vec3_140931640 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace f4m_140931640

// @f4 0x140931830
namespace f4m_140931830 {
struct _140931830_Vec3 {
    float x, y, z;
};

struct _140931830_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _140931830_Vec3 ext;
};

struct _140931830_B {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _140931830_Vec3 ext;
};

extern "C" {
void FUN_1408cb860(_140931830_Vec3* out, void* obj, const _140931830_Vec3* dir);
void FUN_1408cbc50(_140931830_Vec3* out, void* obj, const _140931830_Vec3* dir);
}

static inline _140931830_Vec3 _140931830_SupA(void* inner, const _140931830_Vec3& v, const _140931830_Vec3& dir) {
    _140931830_Vec3 s;
    FUN_1408cb860(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _140931830_Vec3 _140931830_SupB(void* inner, const _140931830_Vec3& v, float dx, float dy, float dz) {
    _140931830_Vec3 d = { dx, dy, dz };
    _140931830_Vec3 s;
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
_140931830_Vec3* FUN_140931830(_140931830_Vec3* out, _140931830_A* a, _140931830_B* b, const _140931830_Vec3* dir) {
    _140931830_Vec3 sA = _140931830_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140931830_Vec3 sB = _140931830_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140931830

// @f4 0x1409319e0
namespace f4m_1409319e0 {
struct _1409319e0_Vec3 {
    float x, y, z;
};

struct _1409319e0_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _1409319e0_Vec3 ext;
};

struct _1409319e0_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _1409319e0_Vec3 ext;
};

extern "C" {
void FUN_1408cb860(_1409319e0_Vec3* out, void* obj, const _1409319e0_Vec3* dir);
void FUN_1408cb980(_1409319e0_Vec3* out, void* obj, const _1409319e0_Vec3* dir);
}

static inline _1409319e0_Vec3 _1409319e0_SupA(void* inner, const _1409319e0_Vec3& v, const _1409319e0_Vec3& dir) {
    _1409319e0_Vec3 s;
    FUN_1408cb860(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _1409319e0_Vec3 _1409319e0_SupB(void* inner, const _1409319e0_Vec3& v, float dx, float dy, float dz) {
    _1409319e0_Vec3 d = { dx, dy, dz };
    _1409319e0_Vec3 s;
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
_1409319e0_Vec3* FUN_1409319e0(_1409319e0_Vec3* out, _1409319e0_A* a, _1409319e0_B* b, const _1409319e0_Vec3* dir) {
    _1409319e0_Vec3 sA = _1409319e0_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _1409319e0_Vec3 sB = _1409319e0_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_1409319e0

// @f4 0x140931b90
namespace f4m_140931b90 {
struct _140931b90_Vec3 {
    float x, y, z;
};

struct _140931b90_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _140931b90_Vec3 ext;
};

struct _140931b90_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _140931b90_Vec3 ext;
};

extern "C" {
void FUN_1408cb860(_140931b90_Vec3* out, void* obj, const _140931b90_Vec3* dir);
void FUN_1408cbe90(_140931b90_Vec3* out, void* obj, const _140931b90_Vec3* dir);
}

static inline _140931b90_Vec3 _140931b90_SupA(void* inner, const _140931b90_Vec3& v, const _140931b90_Vec3& dir) {
    _140931b90_Vec3 s;
    FUN_1408cb860(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _140931b90_Vec3 _140931b90_SupB(void* inner, const _140931b90_Vec3& v, float dx, float dy, float dz) {
    _140931b90_Vec3 d = { dx, dy, dz };
    _140931b90_Vec3 s;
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
_140931b90_Vec3* FUN_140931b90(_140931b90_Vec3* out, _140931b90_A* a, _140931b90_B* b, const _140931b90_Vec3* dir) {
    _140931b90_Vec3 sA = _140931b90_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140931b90_Vec3 sB = _140931b90_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140931b90

// @f4 0x140931d40
namespace f4m_140931d40 {
struct Vec3_140931d40 {
    float x;
    float y;
    float z;
    Vec3_140931d40() {}
    Vec3_140931d40(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_140931d40 operator-() const { return Vec3_140931d40(-x, -y, -z); }
    Vec3_140931d40 operator-(const Vec3_140931d40& o) const { return Vec3_140931d40(x - o.x, y - o.y, z - o.z); }
    Vec3_140931d40 operator+(const Vec3_140931d40& o) const { return Vec3_140931d40(x + o.x, y + o.y, z + o.z); }
    Vec3_140931d40& operator+=(const Vec3_140931d40& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_140931d40& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_140931d40& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_140931d40 {
    Vec3_140931d40 minPt;
    Vec3_140931d40 maxPt;
    Vec3_140931d40 Support(const Vec3_140931d40& d) const {
        return Vec3_140931d40(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_140931d40 {
    Vec3_140931d40 pt;
    Vec3_140931d40 Support(const Vec3_140931d40&) const { return pt; }
};

extern Vec3_140931d40 FUN_1408cb860(const void* shape, const Vec3_140931d40& dir);
struct ShapeA_140931d40 {
    uint32_t headerData[1];
    uint32_t baseShape[9];
    Vec3_140931d40 sweep1;
};
struct ShapeB_140931d40 {
    uint64_t headerData[1];
    Point_140931d40 base;
    Vec3_140931d40 sweep1;
    Vec3_140931d40 Support(const Vec3_140931d40& d) const {
        Vec3_140931d40 p = base.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs point(s1))
Vec3_140931d40 ComputeSupportDiff_140931d40(const ShapeA_140931d40& a, const ShapeB_140931d40& b, const Vec3_140931d40& dir) {
    Vec3_140931d40 supA = FUN_1408cb860(a.baseShape, dir);
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3_140931d40 negDir = -dir;
    Vec3_140931d40 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace f4m_140931d40

// @f4 0x140931ed0
namespace f4m_140931ed0 {
struct Vec3_140931ed0 {
    float x;
    float y;
    float z;
    Vec3_140931ed0() {}
    Vec3_140931ed0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_140931ed0 operator-() const { return Vec3_140931ed0(-x, -y, -z); }
    Vec3_140931ed0 operator-(const Vec3_140931ed0& o) const { return Vec3_140931ed0(x - o.x, y - o.y, z - o.z); }
    Vec3_140931ed0 operator+(const Vec3_140931ed0& o) const { return Vec3_140931ed0(x + o.x, y + o.y, z + o.z); }
    Vec3_140931ed0& operator+=(const Vec3_140931ed0& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_140931ed0& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_140931ed0& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_140931ed0 {
    Vec3_140931ed0 minPt;
    Vec3_140931ed0 maxPt;
    Vec3_140931ed0 Support(const Vec3_140931ed0& d) const {
        return Vec3_140931ed0(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_140931ed0 {
    Vec3_140931ed0 pt;
    Vec3_140931ed0 Support(const Vec3_140931ed0&) const { return pt; }
};

extern Vec3_140931ed0 FUN_1408cb860(const void* shape, const Vec3_140931ed0& dir);
struct ShapeA_140931ed0 {
    uint32_t headerData[1];
    uint32_t baseShape[9];
    Vec3_140931ed0 sweep1;
};
struct ShapeB_140931ed0 {
    uint32_t headerData[1];
    AABB_140931ed0 box;
    Vec3_140931ed0 Support(const Vec3_140931ed0& d) const {
        Vec3_140931ed0 p = box.Support(d);
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs aabb(s0))
Vec3_140931ed0 ComputeSupportDiff_140931ed0(const ShapeA_140931ed0& a, const ShapeB_140931ed0& b, const Vec3_140931ed0& dir) {
    Vec3_140931ed0 supA = FUN_1408cb860(a.baseShape, dir);
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3_140931ed0 negDir = -dir;
    Vec3_140931ed0 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace f4m_140931ed0

// @f4 0x140931ff0
namespace f4m_140931ff0 {
struct _140931ff0_Vec3 {
    float x, y, z;
};

struct _140931ff0_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _140931ff0_Vec3 ext;
};

extern "C" {
void FUN_1408cb860(_140931ff0_Vec3* out, void* obj, const _140931ff0_Vec3* dir);
void FUN_1408cbc50(_140931ff0_Vec3* out, void* obj, const _140931ff0_Vec3* dir);
}

static inline _140931ff0_Vec3 _140931ff0_SupA(void* inner, const _140931ff0_Vec3& v, const _140931ff0_Vec3& dir) {
    _140931ff0_Vec3 s;
    FUN_1408cb860(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
_140931ff0_Vec3* FUN_140931ff0(_140931ff0_Vec3* out, _140931ff0_A* a, void* b, const _140931ff0_Vec3* dir) {
    _140931ff0_Vec3 sA = _140931ff0_SupA(a->inner, a->ext, *dir);
    _140931ff0_Vec3 sB;
    {
        _140931ff0_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        FUN_1408cbc50(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140931ff0
