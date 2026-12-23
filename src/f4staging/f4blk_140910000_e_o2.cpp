// src/f4staging/f4blk_140910000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x14091e180
namespace f4m_14091e180 {
struct Vec3_14091e180 {
    float x;
    float y;
    float z;
    Vec3_14091e180() {}
    Vec3_14091e180(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_14091e180 operator-() const { return Vec3_14091e180(-x, -y, -z); }
    Vec3_14091e180 operator-(const Vec3_14091e180& o) const { return Vec3_14091e180(x - o.x, y - o.y, z - o.z); }
    Vec3_14091e180 operator+(const Vec3_14091e180& o) const { return Vec3_14091e180(x + o.x, y + o.y, z + o.z); }
    Vec3_14091e180& operator+=(const Vec3_14091e180& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_14091e180& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_14091e180& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_14091e180 {
    Vec3_14091e180 minPt;
    Vec3_14091e180 maxPt;
    Vec3_14091e180 Support(const Vec3_14091e180& d) const {
        return Vec3_14091e180(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_14091e180 {
    Vec3_14091e180 pt;
    Vec3_14091e180 Support(const Vec3_14091e180&) const { return pt; }
};

extern Vec3_14091e180 FUN_1409382c0(const void* shape, const Vec3_14091e180& dir);
struct ShapeA_14091e180 {
    uint32_t headerData[1];
    uint32_t baseShape[11];
    Vec3_14091e180 sweep1;
};
struct ShapeB_14091e180 {
    uint64_t headerData[1];
    AABB_14091e180 box;
    Vec3_14091e180 sweep1;
    Vec3_14091e180 Support(const Vec3_14091e180& d) const {
        Vec3_14091e180 p = box.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs aabb(s1))
Vec3_14091e180 ComputeSupportDiff_14091e180(const ShapeA_14091e180& a, const ShapeB_14091e180& b, const Vec3_14091e180& dir) {
    Vec3_14091e180 supA = FUN_1409382c0(a.baseShape, dir);
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3_14091e180 negDir = -dir;
    Vec3_14091e180 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace f4m_14091e180

// @f4 0x14091e370
namespace f4m_14091e370 {
struct _14091e370_Vec3 {
    float x, y, z;
};

struct _14091e370_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x2c];
    _14091e370_Vec3 ext;
};

struct _14091e370_B {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _14091e370_Vec3 ext;
};

extern "C" {
void FUN_1409382c0(_14091e370_Vec3* out, void* obj, const _14091e370_Vec3* dir);
void FUN_1408cbc50(_14091e370_Vec3* out, void* obj, const _14091e370_Vec3* dir);
}

static inline _14091e370_Vec3 _14091e370_SupA(void* inner, const _14091e370_Vec3& v, const _14091e370_Vec3& dir) {
    _14091e370_Vec3 s;
    FUN_1409382c0(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _14091e370_Vec3 _14091e370_SupB(void* inner, const _14091e370_Vec3& v, float dx, float dy, float dz) {
    _14091e370_Vec3 d = { dx, dy, dz };
    _14091e370_Vec3 s;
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
_14091e370_Vec3* FUN_14091e370(_14091e370_Vec3* out, _14091e370_A* a, _14091e370_B* b, const _14091e370_Vec3* dir) {
    _14091e370_Vec3 sA = _14091e370_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _14091e370_Vec3 sB = _14091e370_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_14091e370

// @f4 0x14091e520
namespace f4m_14091e520 {
struct _14091e520_Vec3 {
    float x, y, z;
};

struct _14091e520_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x2c];
    _14091e520_Vec3 ext;
};

struct _14091e520_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _14091e520_Vec3 ext;
};

extern "C" {
void FUN_1409382c0(_14091e520_Vec3* out, void* obj, const _14091e520_Vec3* dir);
void FUN_1408cb860(_14091e520_Vec3* out, void* obj, const _14091e520_Vec3* dir);
}

static inline _14091e520_Vec3 _14091e520_SupA(void* inner, const _14091e520_Vec3& v, const _14091e520_Vec3& dir) {
    _14091e520_Vec3 s;
    FUN_1409382c0(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _14091e520_Vec3 _14091e520_SupB(void* inner, const _14091e520_Vec3& v, float dx, float dy, float dz) {
    _14091e520_Vec3 d = { dx, dy, dz };
    _14091e520_Vec3 s;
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
_14091e520_Vec3* FUN_14091e520(_14091e520_Vec3* out, _14091e520_A* a, _14091e520_B* b, const _14091e520_Vec3* dir) {
    _14091e520_Vec3 sA = _14091e520_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _14091e520_Vec3 sB = _14091e520_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_14091e520

// @f4 0x14091e6d0
namespace f4m_14091e6d0 {
struct _14091e6d0_Vec3 {
    float x, y, z;
};

struct _14091e6d0_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x2c];
    _14091e6d0_Vec3 ext;
};

struct _14091e6d0_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _14091e6d0_Vec3 ext;
};

extern "C" {
void FUN_1409382c0(_14091e6d0_Vec3* out, void* obj, const _14091e6d0_Vec3* dir);
void FUN_1408cb980(_14091e6d0_Vec3* out, void* obj, const _14091e6d0_Vec3* dir);
}

static inline _14091e6d0_Vec3 _14091e6d0_SupA(void* inner, const _14091e6d0_Vec3& v, const _14091e6d0_Vec3& dir) {
    _14091e6d0_Vec3 s;
    FUN_1409382c0(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _14091e6d0_Vec3 _14091e6d0_SupB(void* inner, const _14091e6d0_Vec3& v, float dx, float dy, float dz) {
    _14091e6d0_Vec3 d = { dx, dy, dz };
    _14091e6d0_Vec3 s;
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
_14091e6d0_Vec3* FUN_14091e6d0(_14091e6d0_Vec3* out, _14091e6d0_A* a, _14091e6d0_B* b, const _14091e6d0_Vec3* dir) {
    _14091e6d0_Vec3 sA = _14091e6d0_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _14091e6d0_Vec3 sB = _14091e6d0_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_14091e6d0

// @f4 0x14091e880
namespace f4m_14091e880 {
struct _14091e880_Vec3 {
    float x, y, z;
};

struct _14091e880_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x2c];
    _14091e880_Vec3 ext;
};

struct _14091e880_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _14091e880_Vec3 ext;
};

extern "C" {
void FUN_1409382c0(_14091e880_Vec3* out, void* obj, const _14091e880_Vec3* dir);
void FUN_1408cbe90(_14091e880_Vec3* out, void* obj, const _14091e880_Vec3* dir);
}

static inline _14091e880_Vec3 _14091e880_SupA(void* inner, const _14091e880_Vec3& v, const _14091e880_Vec3& dir) {
    _14091e880_Vec3 s;
    FUN_1409382c0(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _14091e880_Vec3 _14091e880_SupB(void* inner, const _14091e880_Vec3& v, float dx, float dy, float dz) {
    _14091e880_Vec3 d = { dx, dy, dz };
    _14091e880_Vec3 s;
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
_14091e880_Vec3* FUN_14091e880(_14091e880_Vec3* out, _14091e880_A* a, _14091e880_B* b, const _14091e880_Vec3* dir) {
    _14091e880_Vec3 sA = _14091e880_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _14091e880_Vec3 sB = _14091e880_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_14091e880

// @f4 0x14091ea30
namespace f4m_14091ea30 {
struct Vec3_14091ea30 {
    float x;
    float y;
    float z;
    Vec3_14091ea30() {}
    Vec3_14091ea30(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_14091ea30 operator-() const { return Vec3_14091ea30(-x, -y, -z); }
    Vec3_14091ea30 operator-(const Vec3_14091ea30& o) const { return Vec3_14091ea30(x - o.x, y - o.y, z - o.z); }
    Vec3_14091ea30 operator+(const Vec3_14091ea30& o) const { return Vec3_14091ea30(x + o.x, y + o.y, z + o.z); }
    Vec3_14091ea30& operator+=(const Vec3_14091ea30& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_14091ea30& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_14091ea30& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_14091ea30 {
    Vec3_14091ea30 minPt;
    Vec3_14091ea30 maxPt;
    Vec3_14091ea30 Support(const Vec3_14091ea30& d) const {
        return Vec3_14091ea30(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_14091ea30 {
    Vec3_14091ea30 pt;
    Vec3_14091ea30 Support(const Vec3_14091ea30&) const { return pt; }
};

extern Vec3_14091ea30 FUN_1409382c0(const void* shape, const Vec3_14091ea30& dir);
struct ShapeA_14091ea30 {
    uint32_t headerData[1];
    uint32_t baseShape[11];
    Vec3_14091ea30 sweep1;
};
struct ShapeB_14091ea30 {
    uint64_t headerData[1];
    Point_14091ea30 base;
    Vec3_14091ea30 sweep1;
    Vec3_14091ea30 Support(const Vec3_14091ea30& d) const {
        Vec3_14091ea30 p = base.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs point(s1))
Vec3_14091ea30 ComputeSupportDiff_14091ea30(const ShapeA_14091ea30& a, const ShapeB_14091ea30& b, const Vec3_14091ea30& dir) {
    Vec3_14091ea30 supA = FUN_1409382c0(a.baseShape, dir);
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3_14091ea30 negDir = -dir;
    Vec3_14091ea30 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace f4m_14091ea30

// @f4 0x14091ebc0
namespace f4m_14091ebc0 {
struct Vec3_14091ebc0 {
    float x;
    float y;
    float z;
    Vec3_14091ebc0() {}
    Vec3_14091ebc0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_14091ebc0 operator-() const { return Vec3_14091ebc0(-x, -y, -z); }
    Vec3_14091ebc0 operator-(const Vec3_14091ebc0& o) const { return Vec3_14091ebc0(x - o.x, y - o.y, z - o.z); }
    Vec3_14091ebc0 operator+(const Vec3_14091ebc0& o) const { return Vec3_14091ebc0(x + o.x, y + o.y, z + o.z); }
    Vec3_14091ebc0& operator+=(const Vec3_14091ebc0& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_14091ebc0& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_14091ebc0& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_14091ebc0 {
    Vec3_14091ebc0 minPt;
    Vec3_14091ebc0 maxPt;
    Vec3_14091ebc0 Support(const Vec3_14091ebc0& d) const {
        return Vec3_14091ebc0(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_14091ebc0 {
    Vec3_14091ebc0 pt;
    Vec3_14091ebc0 Support(const Vec3_14091ebc0&) const { return pt; }
};

extern Vec3_14091ebc0 FUN_1409382c0(const void* shape, const Vec3_14091ebc0& dir);
struct ShapeA_14091ebc0 {
    uint32_t headerData[1];
    uint32_t baseShape[11];
    Vec3_14091ebc0 sweep1;
};
struct ShapeB_14091ebc0 {
    uint32_t headerData[1];
    AABB_14091ebc0 box;
    Vec3_14091ebc0 Support(const Vec3_14091ebc0& d) const {
        Vec3_14091ebc0 p = box.Support(d);
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs aabb(s0))
Vec3_14091ebc0 ComputeSupportDiff_14091ebc0(const ShapeA_14091ebc0& a, const ShapeB_14091ebc0& b, const Vec3_14091ebc0& dir) {
    Vec3_14091ebc0 supA = FUN_1409382c0(a.baseShape, dir);
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3_14091ebc0 negDir = -dir;
    Vec3_14091ebc0 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace f4m_14091ebc0

// @f4 0x14091ece0
namespace f4m_14091ece0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  NiPoint3 &operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

namespace CombatMathUtilities {
struct BoxAxis { float x, y, z, w; };
class __declspec(align(16)) Box {
public:
    BoxAxis origin, axes[3];
    NiPoint3 center;
    float extents[3];
};
template<class Shape> class SweptShape {
public:
    unsigned type;
    Shape shape;
    NiPoint3 sweep;
};

extern NiPoint3 FUN_1408cbc50(const Box& arBox, const NiPoint3& arDirection);
template<class A, class B>
NiPoint3 CalculateSupport(const A&, const B&, const NiPoint3&);

class AABB {
public:
    unsigned type;
    NiPoint3 minimum, maximum;
};
extern NiPoint3 FUN_1409382c0(const SweptShape<AABB>& arSweptShape, const NiPoint3& arDirection);

template<>
// src: PC_PDB_2019 0x14091ece0
NiPoint3 CalculateSupport(const SweptShape<SweptShape<AABB> >& arShape1, const Box& arShape2,
                          const NiPoint3& arDirection) {
    NiPoint3 support1;
    {
        NiPoint3 point = FUN_1409382c0(arShape1.shape, arDirection);
        if (arShape1.sweep.dot(arDirection) > 0.0f)
            point += arShape1.sweep;
        support1 = point;
    }
    NiPoint3 support2 = FUN_1408cbc50(arShape2, NiPoint3(-arDirection.x, -arDirection.y, -arDirection.z));
    return support1 - support2;
}
}
}   // namespace f4m_14091ece0

// @f4 0x14091ee10
namespace f4m_14091ee10 {
struct _14091ee10_Vec3 {
    float x, y, z;
};

struct _14091ee10_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x2c];
    _14091ee10_Vec3 ext;
};

extern "C" {
void FUN_1409382c0(_14091ee10_Vec3* out, void* obj, const _14091ee10_Vec3* dir);
void FUN_1408cb860(_14091ee10_Vec3* out, void* obj, const _14091ee10_Vec3* dir);
}

static inline _14091ee10_Vec3 _14091ee10_SupA(void* inner, const _14091ee10_Vec3& v, const _14091ee10_Vec3& dir) {
    _14091ee10_Vec3 s;
    FUN_1409382c0(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
_14091ee10_Vec3* FUN_14091ee10(_14091ee10_Vec3* out, _14091ee10_A* a, void* b, const _14091ee10_Vec3* dir) {
    _14091ee10_Vec3 sA = _14091ee10_SupA(a->inner, a->ext, *dir);
    _14091ee10_Vec3 sB;
    {
        _14091ee10_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        FUN_1408cb860(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_14091ee10

// @f4 0x14091ef40
namespace f4m_14091ef40 {
struct _14091ef40_Vec3 {
    float x, y, z;
};

struct _14091ef40_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x2c];
    _14091ef40_Vec3 ext;
};

extern "C" {
void FUN_1409382c0(_14091ef40_Vec3* out, void* obj, const _14091ef40_Vec3* dir);
void FUN_1408cb980(_14091ef40_Vec3* out, void* obj, const _14091ef40_Vec3* dir);
}

static inline _14091ef40_Vec3 _14091ef40_SupA(void* inner, const _14091ef40_Vec3& v, const _14091ef40_Vec3& dir) {
    _14091ef40_Vec3 s;
    FUN_1409382c0(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
_14091ef40_Vec3* FUN_14091ef40(_14091ef40_Vec3* out, _14091ef40_A* a, void* b, const _14091ef40_Vec3* dir) {
    _14091ef40_Vec3 sA = _14091ef40_SupA(a->inner, a->ext, *dir);
    _14091ef40_Vec3 sB;
    {
        _14091ef40_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        FUN_1408cb980(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_14091ef40
