// src/f4staging/f4blk_140930000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x1409331d0
namespace f4m_1409331d0 {
struct _1409331d0_Vec3 {
    float x, y, z;
};

struct _1409331d0_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _1409331d0_Vec3 v1;
};

struct _1409331d0_B {
    uint8_t pad00[0xc];
    _1409331d0_Vec3 c0c;
    _1409331d0_Vec3 v1;
    _1409331d0_Vec3 v2;
};

extern "C" void FUN_1408cb980(_1409331d0_Vec3* out, void* obj, const _1409331d0_Vec3* dir);

static inline _1409331d0_Vec3 _1409331d0_SupA(void* inner, const _1409331d0_Vec3& v, const _1409331d0_Vec3& dir) {
    _1409331d0_Vec3 s;
    FUN_1408cb980(&s, inner, &dir);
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

static __forceinline _1409331d0_Vec3 _1409331d0_SupB(const _1409331d0_B* b, float dx, float dy, float dz) {
    _1409331d0_Vec3 s = b->c0c;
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
_1409331d0_Vec3* SupportDiff_1409331d0(_1409331d0_Vec3* out, _1409331d0_A* a, const _1409331d0_B* b, const _1409331d0_Vec3* dir) {
    _1409331d0_Vec3 sA = _1409331d0_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _1409331d0_Vec3 sB = _1409331d0_SupB(b, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_1409331d0

// @f4 0x1409335d0
namespace f4m_1409335d0 {
struct Vec3_1409335d0 {
    float x;
    float y;
    float z;
    Vec3_1409335d0() {}
    Vec3_1409335d0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_1409335d0 operator-() const { return Vec3_1409335d0(-x, -y, -z); }
    Vec3_1409335d0 operator-(const Vec3_1409335d0& o) const { return Vec3_1409335d0(x - o.x, y - o.y, z - o.z); }
    Vec3_1409335d0 operator+(const Vec3_1409335d0& o) const { return Vec3_1409335d0(x + o.x, y + o.y, z + o.z); }
    Vec3_1409335d0& operator+=(const Vec3_1409335d0& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_1409335d0& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_1409335d0& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_1409335d0 {
    Vec3_1409335d0 minPt;
    Vec3_1409335d0 maxPt;
    Vec3_1409335d0 Support(const Vec3_1409335d0& d) const {
        return Vec3_1409335d0(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_1409335d0 {
    Vec3_1409335d0 pt;
    Vec3_1409335d0 Support(const Vec3_1409335d0&) const { return pt; }
};

extern Vec3_1409335d0 FUN_1408cb980(const void* shape, const Vec3_1409335d0& dir);
struct ShapeA_1409335d0 {
    uint32_t headerData[1];
    uint32_t baseShape[10];
    Vec3_1409335d0 sweep1;
};
struct ShapeB_1409335d0 {
    uint32_t headerData[2];
    AABB_1409335d0 box;
    Vec3_1409335d0 sweep1;
    Vec3_1409335d0 Support(const Vec3_1409335d0& d) const {
        Vec3_1409335d0 p = box.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs aabb(s1))
Vec3_1409335d0 ComputeSupportDiff_1409335d0(const ShapeA_1409335d0& a, const ShapeB_1409335d0& b, const Vec3_1409335d0& dir) {
    Vec3_1409335d0 supA = FUN_1408cb980(a.baseShape, dir);
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3_1409335d0 negDir = -dir;
    Vec3_1409335d0 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace f4m_1409335d0

// @f4 0x1409337c0
namespace f4m_1409337c0 {
struct _1409337c0_Vec3 {
    float x, y, z;
};

struct _1409337c0_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _1409337c0_Vec3 ext;
};

struct _1409337c0_B {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _1409337c0_Vec3 ext;
};

extern "C" {
void FUN_1408cb980(_1409337c0_Vec3* out, void* obj, const _1409337c0_Vec3* dir);
void FUN_1408cbc50(_1409337c0_Vec3* out, void* obj, const _1409337c0_Vec3* dir);
}

static inline _1409337c0_Vec3 _1409337c0_SupA(void* inner, const _1409337c0_Vec3& v, const _1409337c0_Vec3& dir) {
    _1409337c0_Vec3 s;
    FUN_1408cb980(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _1409337c0_Vec3 _1409337c0_SupB(void* inner, const _1409337c0_Vec3& v, float dx, float dy, float dz) {
    _1409337c0_Vec3 d = { dx, dy, dz };
    _1409337c0_Vec3 s;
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
_1409337c0_Vec3* FUN_1409337c0(_1409337c0_Vec3* out, _1409337c0_A* a, _1409337c0_B* b, const _1409337c0_Vec3* dir) {
    _1409337c0_Vec3 sA = _1409337c0_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _1409337c0_Vec3 sB = _1409337c0_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_1409337c0

// @f4 0x140933970
namespace f4m_140933970 {
struct _140933970_Vec3 {
    float x, y, z;
};

struct _140933970_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _140933970_Vec3 ext;
};

struct _140933970_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _140933970_Vec3 ext;
};

extern "C" {
void FUN_1408cb980(_140933970_Vec3* out, void* obj, const _140933970_Vec3* dir);
void FUN_1408cb860(_140933970_Vec3* out, void* obj, const _140933970_Vec3* dir);
}

static inline _140933970_Vec3 _140933970_SupA(void* inner, const _140933970_Vec3& v, const _140933970_Vec3& dir) {
    _140933970_Vec3 s;
    FUN_1408cb980(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _140933970_Vec3 _140933970_SupB(void* inner, const _140933970_Vec3& v, float dx, float dy, float dz) {
    _140933970_Vec3 d = { dx, dy, dz };
    _140933970_Vec3 s;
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
_140933970_Vec3* FUN_140933970(_140933970_Vec3* out, _140933970_A* a, _140933970_B* b, const _140933970_Vec3* dir) {
    _140933970_Vec3 sA = _140933970_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140933970_Vec3 sB = _140933970_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140933970

// @f4 0x140933b20
namespace f4m_140933b20 {
struct _140933b20_Vec3 {
    float x, y, z;
};

struct _140933b20_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _140933b20_Vec3 ext;
};

struct _140933b20_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _140933b20_Vec3 ext;
};

extern "C" {
void FUN_1408cb980(_140933b20_Vec3* out, void* obj, const _140933b20_Vec3* dir);
void FUN_1408cbe90(_140933b20_Vec3* out, void* obj, const _140933b20_Vec3* dir);
}

static inline _140933b20_Vec3 _140933b20_SupA(void* inner, const _140933b20_Vec3& v, const _140933b20_Vec3& dir) {
    _140933b20_Vec3 s;
    FUN_1408cb980(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _140933b20_Vec3 _140933b20_SupB(void* inner, const _140933b20_Vec3& v, float dx, float dy, float dz) {
    _140933b20_Vec3 d = { dx, dy, dz };
    _140933b20_Vec3 s;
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
_140933b20_Vec3* FUN_140933b20(_140933b20_Vec3* out, _140933b20_A* a, _140933b20_B* b, const _140933b20_Vec3* dir) {
    _140933b20_Vec3 sA = _140933b20_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140933b20_Vec3 sB = _140933b20_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140933b20

// @f4 0x140933cd0
namespace f4m_140933cd0 {
struct Vec3_140933cd0 {
    float x;
    float y;
    float z;
    Vec3_140933cd0() {}
    Vec3_140933cd0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_140933cd0 operator-() const { return Vec3_140933cd0(-x, -y, -z); }
    Vec3_140933cd0 operator-(const Vec3_140933cd0& o) const { return Vec3_140933cd0(x - o.x, y - o.y, z - o.z); }
    Vec3_140933cd0 operator+(const Vec3_140933cd0& o) const { return Vec3_140933cd0(x + o.x, y + o.y, z + o.z); }
    Vec3_140933cd0& operator+=(const Vec3_140933cd0& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_140933cd0& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_140933cd0& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_140933cd0 {
    Vec3_140933cd0 minPt;
    Vec3_140933cd0 maxPt;
    Vec3_140933cd0 Support(const Vec3_140933cd0& d) const {
        return Vec3_140933cd0(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_140933cd0 {
    Vec3_140933cd0 pt;
    Vec3_140933cd0 Support(const Vec3_140933cd0&) const { return pt; }
};

extern Vec3_140933cd0 FUN_1408cb980(const void* shape, const Vec3_140933cd0& dir);
struct ShapeA_140933cd0 {
    uint32_t headerData[1];
    uint32_t baseShape[10];
    Vec3_140933cd0 sweep1;
};
struct ShapeB_140933cd0 {
    uint32_t headerData[2];
    Point_140933cd0 base;
    Vec3_140933cd0 sweep1;
    Vec3_140933cd0 Support(const Vec3_140933cd0& d) const {
        Vec3_140933cd0 p = base.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs point(s1))
Vec3_140933cd0 ComputeSupportDiff_140933cd0(const ShapeA_140933cd0& a, const ShapeB_140933cd0& b, const Vec3_140933cd0& dir) {
    Vec3_140933cd0 supA = FUN_1408cb980(a.baseShape, dir);
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3_140933cd0 negDir = -dir;
    Vec3_140933cd0 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace f4m_140933cd0

// @f4 0x140933e60
namespace f4m_140933e60 {
struct Vec3_140933e60 {
    float x;
    float y;
    float z;
    Vec3_140933e60() {}
    Vec3_140933e60(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_140933e60 operator-() const { return Vec3_140933e60(-x, -y, -z); }
    Vec3_140933e60 operator-(const Vec3_140933e60& o) const { return Vec3_140933e60(x - o.x, y - o.y, z - o.z); }
    Vec3_140933e60 operator+(const Vec3_140933e60& o) const { return Vec3_140933e60(x + o.x, y + o.y, z + o.z); }
    Vec3_140933e60& operator+=(const Vec3_140933e60& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_140933e60& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_140933e60& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_140933e60 {
    Vec3_140933e60 minPt;
    Vec3_140933e60 maxPt;
    Vec3_140933e60 Support(const Vec3_140933e60& d) const {
        return Vec3_140933e60(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_140933e60 {
    Vec3_140933e60 pt;
    Vec3_140933e60 Support(const Vec3_140933e60&) const { return pt; }
};

extern Vec3_140933e60 FUN_1408cb980(const void* shape, const Vec3_140933e60& dir);
struct ShapeA_140933e60 {
    uint32_t headerData[1];
    uint32_t baseShape[10];
    Vec3_140933e60 sweep1;
};
struct ShapeB_140933e60 {
    uint32_t headerData[1];
    AABB_140933e60 box;
    Vec3_140933e60 Support(const Vec3_140933e60& d) const {
        Vec3_140933e60 p = box.Support(d);
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs aabb(s0))
Vec3_140933e60 ComputeSupportDiff_140933e60(const ShapeA_140933e60& a, const ShapeB_140933e60& b, const Vec3_140933e60& dir) {
    Vec3_140933e60 supA = FUN_1408cb980(a.baseShape, dir);
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3_140933e60 negDir = -dir;
    Vec3_140933e60 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace f4m_140933e60

// @f4 0x140933f80
namespace f4m_140933f80 {
struct _140933f80_Vec3 {
    float x, y, z;
};

struct _140933f80_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _140933f80_Vec3 ext;
};

extern "C" {
void FUN_1408cb980(_140933f80_Vec3* out, void* obj, const _140933f80_Vec3* dir);
void FUN_1408cbc50(_140933f80_Vec3* out, void* obj, const _140933f80_Vec3* dir);
}

static inline _140933f80_Vec3 _140933f80_SupA(void* inner, const _140933f80_Vec3& v, const _140933f80_Vec3& dir) {
    _140933f80_Vec3 s;
    FUN_1408cb980(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
_140933f80_Vec3* FUN_140933f80(_140933f80_Vec3* out, _140933f80_A* a, void* b, const _140933f80_Vec3* dir) {
    _140933f80_Vec3 sA = _140933f80_SupA(a->inner, a->ext, *dir);
    _140933f80_Vec3 sB;
    {
        _140933f80_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        FUN_1408cbc50(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_140933f80
