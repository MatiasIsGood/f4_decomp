// src/f4staging/f4blk_140920000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include <cstdint>

// @f4 0x14092e050
namespace f4m_14092e050 {
// Generic: a point from one helper, offset by a second helper's result when a dot product is positive,
// and the difference written to the output.
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Context_record {
    uint32_t field_00;
    Vector3 field_04;
    uint32_t field_10;
    uint32_t field_14;
    uint32_t field_18;
    uint32_t field_1c;
    uint32_t field_20;
    Vector3 field_24;
};

void FUN_1409382c0(Vector3* result, const void* context, const Vector3* point);
void FUN_1408cbe90(Vector3* result, const Vector3* origin, const Vector3* direction);

Vector3* FUN_14092e050(Vector3* result, const void* context, Context_record* record, const Vector3* input)
{
    Vector3 base;
    FUN_1409382c0(&base, context, input);
    float negatedX = -input->x;
    float negatedY = -input->y;
    float negatedZ = -input->z;
    Vector3 negated = { negatedX, negatedY, negatedZ };
    Vector3 offset;
    FUN_1408cbe90(&offset, &record->field_04, &negated);
    if (record->field_24.x * negatedX + record->field_24.y * negatedY + record->field_24.z * negatedZ > 0.0f) {
        offset.x += record->field_24.x;
        offset.y += record->field_24.y;
        offset.z += record->field_24.z;
    }
    result->x = base.x - offset.x;
    result->y = base.y - offset.y;
    result->z = base.z - offset.z;
    return result;
}
}   // namespace f4m_14092e050

// @f4 0x14092e180
namespace f4m_14092e180 {
struct Vec3_14092e180 {
    float x;
    float y;
    float z;
    Vec3_14092e180() {}
    Vec3_14092e180(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_14092e180 operator-() const { return Vec3_14092e180(-x, -y, -z); }
    Vec3_14092e180 operator-(const Vec3_14092e180& o) const { return Vec3_14092e180(x - o.x, y - o.y, z - o.z); }
    Vec3_14092e180 operator+(const Vec3_14092e180& o) const { return Vec3_14092e180(x + o.x, y + o.y, z + o.z); }
    Vec3_14092e180& operator+=(const Vec3_14092e180& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_14092e180& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_14092e180& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_14092e180 {
    Vec3_14092e180 minPt;
    Vec3_14092e180 maxPt;
    Vec3_14092e180 Support(const Vec3_14092e180& d) const {
        return Vec3_14092e180(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_14092e180 {
    Vec3_14092e180 pt;
    Vec3_14092e180 Support(const Vec3_14092e180&) const { return pt; }
};

extern Vec3_14092e180 FUN_1409382c0(const void* shape, const Vec3_14092e180& dir);
struct ShapeB_14092e180 {
    uint64_t headerData[1];
    Point_14092e180 base;
    Vec3_14092e180 sweep1;
    Vec3_14092e180 Support(const Vec3_14092e180& d) const {
        Vec3_14092e180 p = base.Support(d);
        if (sweep1.Dot(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs point(s1))
Vec3_14092e180 ComputeSupportDiff_14092e180(const void* a, const ShapeB_14092e180& b, const Vec3_14092e180& dir) {
    Vec3_14092e180 supA = FUN_1409382c0(a, dir);
    Vec3_14092e180 negDir = -dir;
    Vec3_14092e180 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace f4m_14092e180

// @f4 0x14092e260
namespace f4m_14092e260 {
struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {}
    Vec3(float x, float y, float z) : x(x), y(y), z(z) {}

    Vec3 operator-() const {
        return Vec3(-x, -y, -z);
    }

    Vec3 operator-(const Vec3& rhs) const {
        return Vec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
};

struct BoxShape {
    uint32_t header;
    Vec3 min;
    Vec3 max;

    Vec3 Support(const Vec3& dir) const {
        return Vec3(
            dir.x > 0.0f ? max.x : min.x,
            dir.y > 0.0f ? max.y : min.y,
            dir.z > 0.0f ? max.z : min.z);
    }
};

extern Vec3 FUN_1409382c0(const void* shapeA, const Vec3& dir);

Vec3 FUN_14092e260(const void* shapeA, const BoxShape* box, const Vec3& dir) {
    Vec3 pointA = FUN_1409382c0(shapeA, dir);
    Vec3 pointB = box->Support(-dir);
    return pointA - pointB;
}
}   // namespace f4m_14092e260

// @f4 0x14092e320
namespace f4m_14092e320 {
struct Object;

struct Vector3 {
    float x;
    float y;
    float z;
};

void FUN_1409382c0(Vector3* result, Object* object, const Vector3* vector);
void FUN_1408cbc50(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 FUN_14092e320(Object* first, Object* second, const Vector3& vector)
{
    Vector3 base;
    FUN_1409382c0(&base, first, &vector);
    Vector3 negated = { -vector.x, -vector.y, -vector.z };
    Vector3 offset;
    FUN_1408cbc50(&offset, second, &negated);
    Vector3 result = { base.x - offset.x, base.y - offset.y, base.z - offset.z };
    return result;
}
}   // namespace f4m_14092e320

// @f4 0x14092e3d0
namespace f4m_14092e3d0 {
struct Object;

struct Vector3 {
    float x;
    float y;
    float z;
};

void FUN_1409382c0(Vector3* result, Object* object, const Vector3* vector);
void FUN_1408cb860(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 FUN_14092e3d0(Object* first, Object* second, const Vector3& vector)
{
    Vector3 base;
    FUN_1409382c0(&base, first, &vector);
    Vector3 negated = { -vector.x, -vector.y, -vector.z };
    Vector3 offset;
    FUN_1408cb860(&offset, second, &negated);
    Vector3 result = { base.x - offset.x, base.y - offset.y, base.z - offset.z };
    return result;
}
}   // namespace f4m_14092e3d0

// @f4 0x14092e480
namespace f4m_14092e480 {
struct Object;

struct Vector3 {
    float x;
    float y;
    float z;
};

void FUN_1409382c0(Vector3* result, Object* object, const Vector3* vector);
void FUN_1408cb980(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 FUN_14092e480(Object* first, Object* second, const Vector3& vector)
{
    Vector3 base;
    FUN_1409382c0(&base, first, &vector);
    Vector3 negated = { -vector.x, -vector.y, -vector.z };
    Vector3 offset;
    FUN_1408cb980(&offset, second, &negated);
    Vector3 result = { base.x - offset.x, base.y - offset.y, base.z - offset.z };
    return result;
}
}   // namespace f4m_14092e480

// @f4 0x14092e530
namespace f4m_14092e530 {
struct Object;

struct Vector3 {
    float x;
    float y;
    float z;
};

void FUN_1409382c0(Vector3* result, Object* object, const Vector3* vector);
void FUN_1408cbe90(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 FUN_14092e530(Object* first, Object* second, const Vector3& vector)
{
    Vector3 base;
    FUN_1409382c0(&base, first, &vector);
    Vector3 negated = { -vector.x, -vector.y, -vector.z };
    Vector3 offset;
    FUN_1408cbe90(&offset, second, &negated);
    Vector3 result = { base.x - offset.x, base.y - offset.y, base.z - offset.z };
    return result;
}
}   // namespace f4m_14092e530

// @f4 0x14092e5e0
namespace f4m_14092e5e0 {
struct NiPoint3
{
    float x, y, z;

    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    NiPoint3 operator-(const NiPoint3& other) const
    {
        return NiPoint3(x - other.x, y - other.y, z - other.z);
    }
};

namespace CombatMathUtilities
{
    class AABB;
    template <class T> class SweptShape;
    class Point
    {
    public:
        unsigned shapeType;
        NiPoint3 position;
    };

    template <class Shape1, class Shape2>
    NiPoint3 CalculateSupport(const Shape1&, const Shape2&, const NiPoint3&);
}

extern NiPoint3 FUN_1409382c0(
    const CombatMathUtilities::SweptShape<CombatMathUtilities::AABB>&, const NiPoint3&);

namespace CombatMathUtilities
{
    template <>
    // src: PC_PDB_2019 0x14092e5e0
    NiPoint3 CalculateSupport<SweptShape<AABB>, Point>(
        const SweptShape<AABB>& arShape1, const Point& arShape2, const NiPoint3& arDirection)
    {
        NiPoint3 support1 = FUN_1409382c0(arShape1, arDirection);
        return support1 - arShape2.position;
    }
}
}   // namespace f4m_14092e5e0

// @f4 0x14092e640
namespace f4m_14092e640 {
uint64_t FUN_140939ba0(uint64_t, uint64_t);

uint64_t FUN_14092e640(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    FUN_140939ba0(arg1, (arg2 + 16));
    const float value2 = *reinterpret_cast<const float*>(arg2 + 0x90);
    const float value3 = *reinterpret_cast<const float*>(arg3 + 0x4);
    const float value4 = *reinterpret_cast<const float*>(arg3 + 0x8);
    const float value5 = *reinterpret_cast<const float*>(arg2 + 0x94);
    const float value6 = *reinterpret_cast<const float*>(arg2 + 0x98);
    const float value7 = *reinterpret_cast<const float*>(arg3);
    if (!((((value3 * value5) + (value2 * value7)) + (value4 * value6)) > _mm_cvtss_f32(_mm_setzero_ps()))) {
        return arg1;
    }
    const float value8 = *reinterpret_cast<const float*>(arg1 + 0x4);
    const float value9 = *reinterpret_cast<const float*>(arg1);
    *reinterpret_cast<float*>(arg1) = (value2 + value9);
    const float value11 = *reinterpret_cast<const float*>(arg2 + 0x94);
    *reinterpret_cast<float*>(arg1 + 0x4) = (value8 + value11);
    const float value13 = *reinterpret_cast<const float*>(arg2 + 0x98);
    const float value14 = *reinterpret_cast<const float*>(arg1 + 0x8);
    *reinterpret_cast<float*>(arg1 + 0x8) = (value13 + value14);
    return arg1;
}
}   // namespace f4m_14092e640

// @f4 0x14092e6e0
namespace f4m_14092e6e0 {
struct _14092e6e0_Vec3 {
    float x, y, z;
};

struct _14092e6e0_A {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _14092e6e0_Vec3 ext;
};

struct _14092e6e0_B {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _14092e6e0_Vec3 ext;
};

extern "C" {
void FUN_1408cbc50(_14092e6e0_Vec3* out, void* obj, const _14092e6e0_Vec3* dir);
void FUN_1408cbc50(_14092e6e0_Vec3* out, void* obj, const _14092e6e0_Vec3* dir);
}

static inline _14092e6e0_Vec3 _14092e6e0_SupA(void* inner, const _14092e6e0_Vec3& v, const _14092e6e0_Vec3& dir) {
    _14092e6e0_Vec3 s;
    FUN_1408cbc50(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _14092e6e0_Vec3 _14092e6e0_SupB(void* inner, const _14092e6e0_Vec3& v, float dx, float dy, float dz) {
    _14092e6e0_Vec3 d = { dx, dy, dz };
    _14092e6e0_Vec3 s;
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
_14092e6e0_Vec3* FUN_14092e6e0(_14092e6e0_Vec3* out, _14092e6e0_A* a, _14092e6e0_B* b, const _14092e6e0_Vec3* dir) {
    _14092e6e0_Vec3 sA = _14092e6e0_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _14092e6e0_Vec3 sB = _14092e6e0_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_14092e6e0

// @f4 0x14092e890
namespace f4m_14092e890 {
struct SupportVector {
  float x, y, z;

  SupportVector(float x, float y, float z) : x(x), y(y), z(z) {}
  float dot(const SupportVector &v) const {
    const float projectedX = x * v.x;
    return projectedX + y * v.y + z * v.z;
  }
  SupportVector operator-() const { return SupportVector(-x, -y, -z); }
  SupportVector &operator+=(const SupportVector &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  SupportVector operator-(const SupportVector &v) const {
    return SupportVector(x - v.x, y - v.y, z - v.z);
  }
};

struct BoxAxis {
  float x, y, z;
  float w;
  operator SupportVector() const { return SupportVector(x, y, z); }
};
struct __declspec(align(16)) OrientedBox {
  BoxAxis origin;
  BoxAxis axes[3];
  SupportVector center;
  float extents[3];
};

struct SweptOrientedBox {
  BoxAxis bounds;
  OrientedBox box;
  SupportVector sweep;
};

extern SupportVector FUN_1408cbc50(const OrientedBox &box, const SupportVector &direction);

struct SweptBounds {
  SupportVector normal, minimum, maximum, edge[2];
};

SupportVector FUN_14092e890(const SweptOrientedBox &swept,
                            const SweptBounds &bounds,
                            const SupportVector &direction) {
  SupportVector left = FUN_1408cbc50(swept.box, direction);
  if (swept.sweep.dot(direction) > 0.0f)
    left += swept.sweep;

  const SupportVector opposite = -direction;
  SupportVector right(opposite.x > 0.0f ? bounds.maximum.x : bounds.minimum.x,
                      opposite.y > 0.0f ? bounds.maximum.y : bounds.minimum.y,
                      opposite.z > 0.0f ? bounds.maximum.z : bounds.minimum.z);

  for (unsigned i = 0; i < 2; ++i) {
    const SupportVector &edge = bounds.edge[i];
    const float projectedY = opposite.y * edge.y;
    if (opposite.x * edge.x + projectedY + opposite.z * edge.z > 0.0f)
      right += edge;
  }

  return left - right;
}
}   // namespace f4m_14092e890

// @f4 0x14092ead0
namespace f4m_14092ead0 {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct BoxAxis {
  float x, y, z;
  float w;
};
struct __declspec(align(16)) OrientedBox {
  BoxAxis origin;
  BoxAxis axes[3];
  Point center;
  float extents[3];
};

struct SweptOrientedBox {
  BoxAxis bounds[2];
  OrientedBox box;
  struct __declspec(align(16)) Edge {
    Point value;
  };
  Edge edges[2];
};

struct SingleSweptBox {
  BoxAxis bounds;
  OrientedBox box;
  Point sweep;
};

extern Point FUN_1408cbc50(const OrientedBox &box, const Point &direction);

Point FUN_14092ead0(const SingleSweptBox &left, const SweptOrientedBox &swept,
                    const Point &direction) {
  Point first;
  {
    Point support = FUN_1408cbc50(left.box, direction);
    if (left.sweep.dot(direction) > 0.0f)
      support += left.sweep;
    first = support;
  }
  Point opposite(-direction.x, -direction.y, -direction.z);
  Point second;
  {
    Point support = FUN_1408cbc50(swept.box, Point(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const Point &edge = swept.edges[i].value;
      if (edge.dot(opposite) > 0.0f)
        support += edge;
    }
    second = support;
  }
  return first - second;
}
}   // namespace f4m_14092ead0

// @f4 0x14092ece0
namespace f4m_14092ece0 {
struct _14092ece0_Vec3 {
    float x, y, z;
};

struct _14092ece0_A {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _14092ece0_Vec3 v1;
};

struct _14092ece0_B {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    _14092ece0_Vec3 v1;
    _14092ece0_Vec3 v2;
};

extern "C" {
void FUN_1408cbc50(_14092ece0_Vec3* out, void* obj, const _14092ece0_Vec3* dir);
void FUN_1408cb860(_14092ece0_Vec3* out, void* obj, const _14092ece0_Vec3* dir);
}

static inline _14092ece0_Vec3 _14092ece0_SupA(void* inner, const _14092ece0_Vec3& v, const _14092ece0_Vec3& dir) {
    _14092ece0_Vec3 s;
    FUN_1408cbc50(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline _14092ece0_Vec3 _14092ece0_SupB(void* inner, const _14092ece0_Vec3& v1, const _14092ece0_Vec3& v2, float dx, float dy, float dz) {
    _14092ece0_Vec3 d = { dx, dy, dz };
    _14092ece0_Vec3 s;
    FUN_1408cb860(&s, inner, &d);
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
_14092ece0_Vec3* GetNestedSupportDiff_14092ece0(_14092ece0_Vec3* out, _14092ece0_A* a, _14092ece0_B* b, const _14092ece0_Vec3* dir) {
    _14092ece0_Vec3 sA = _14092ece0_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _14092ece0_Vec3 sB = _14092ece0_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_14092ece0

// @f4 0x14092eed0
namespace f4m_14092eed0 {
struct _14092eed0_Vec3 {
    float x, y, z;
};

struct _14092eed0_A {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _14092eed0_Vec3 v1;
};

struct _14092eed0_B {
    uint8_t pad00[0x8];
    uint8_t inner[0x28];
    _14092eed0_Vec3 v1;
    _14092eed0_Vec3 v2;
};

extern "C" {
void FUN_1408cbc50(_14092eed0_Vec3* out, void* obj, const _14092eed0_Vec3* dir);
void FUN_1408cb980(_14092eed0_Vec3* out, void* obj, const _14092eed0_Vec3* dir);
}

static inline _14092eed0_Vec3 _14092eed0_SupA(void* inner, const _14092eed0_Vec3& v, const _14092eed0_Vec3& dir) {
    _14092eed0_Vec3 s;
    FUN_1408cbc50(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline _14092eed0_Vec3 _14092eed0_SupB(void* inner, const _14092eed0_Vec3& v1, const _14092eed0_Vec3& v2, float dx, float dy, float dz) {
    _14092eed0_Vec3 d = { dx, dy, dz };
    _14092eed0_Vec3 s;
    FUN_1408cb980(&s, inner, &d);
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
_14092eed0_Vec3* GetNestedSupportDiff_14092eed0(_14092eed0_Vec3* out, _14092eed0_A* a, _14092eed0_B* b, const _14092eed0_Vec3* dir) {
    _14092eed0_Vec3 sA = _14092eed0_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _14092eed0_Vec3 sB = _14092eed0_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_14092eed0
