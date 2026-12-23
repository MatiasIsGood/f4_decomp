// src/f4staging/f4blk_140980000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14098f080
namespace f4m_14098f080 {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t DAT_145a5cfb8;
void FUN_14090e770(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void FUN_14098f080(SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = DAT_145a5cfb8;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    FUN_14090e770(&segment);
}
}   // namespace f4m_14098f080

// @f4 0x14098f130
namespace f4m_14098f130 {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t DAT_145a5cfb8;
void FUN_14090eae0(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void FUN_14098f130(SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = DAT_145a5cfb8;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    FUN_14090eae0(&segment);
}
}   // namespace f4m_14098f130

// @f4 0x14098f1e0
namespace f4m_14098f1e0 {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t DAT_145a5cfb8;
void FUN_14090ee50(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void FUN_14098f1e0(SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = DAT_145a5cfb8;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    FUN_14090ee50(&segment);
}
}   // namespace f4m_14098f1e0

// @f4 0x14098f290
namespace f4m_14098f290 {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t DAT_145a5cfb8;
void FUN_14090f1c0(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void FUN_14098f290(SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = DAT_145a5cfb8;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    FUN_14090f1c0(&segment);
}
}   // namespace f4m_14098f290

// @f4 0x14098f340
namespace f4m_14098f340 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char DAT_145a5cfb8;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(DAT_145a5cfb8), flags(0) {}
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const NiPoint3 &from, const NiPoint3 &to, float r)
      : axis(from, to), radius(r) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
template<class A, class B> class CalculateDistanceDispatcher3 {
public:
  static float CalculateDistance(const A&, const B&);
};
extern float FUN_1408c5a80(const SweptShape<Capsule>&, const Capsule&);

template<>
// src: PC_PDB_2019 0x14098f340
float CalculateDistanceDispatcher3<SweptShape<Sphere>, SweptShape<Capsule> >::CalculateDistance(
    const SweptShape<Sphere>& arShape1, const SweptShape<Capsule>& arShape2)
{
  const Sphere& sphere = arShape1.baseShape;
  Capsule capsule(sphere.center, sphere.center + arShape1.sweep, sphere.radius);
  return FUN_1408c5a80(arShape2, capsule);
}
}
}   // namespace f4m_14098f340

// @f4 0x14098f3f0
namespace f4m_14098f3f0 {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t DAT_145a5cfb8;
void FUN_14090f530(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void FUN_14098f3f0(SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = DAT_145a5cfb8;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    FUN_14090f530(&segment);
}
}   // namespace f4m_14098f3f0

// @f4 0x14098f4a0
namespace f4m_14098f4a0 {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t DAT_145a5cfb8;
void FUN_14090f8a0(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void FUN_14098f4a0(SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = DAT_145a5cfb8;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    FUN_14090f8a0(&segment);
}
}   // namespace f4m_14098f4a0

// @f4 0x14098f550
namespace f4m_14098f550 {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t DAT_145a5cfb8;
void FUN_14090fc10(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void FUN_14098f550(SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = DAT_145a5cfb8;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    FUN_14090fc10(&segment);
}
}   // namespace f4m_14098f550

// @f4 0x14098f600
namespace f4m_14098f600 {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t DAT_145a5cfb8;
void FUN_140910140(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void FUN_14098f600(SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = DAT_145a5cfb8;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    FUN_140910140(&segment);
}
}   // namespace f4m_14098f600

// @f4 0x14098f6b0
namespace f4m_14098f6b0 {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t DAT_145a5cfb8;
void FUN_140910670(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void FUN_14098f6b0(SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = DAT_145a5cfb8;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    FUN_140910670(&segment);
}
}   // namespace f4m_14098f6b0

// @f4 0x14098f850
namespace f4m_14098f850 {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t DAT_145a5cfb8;
void FUN_140910b70(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void FUN_14098f850(SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = DAT_145a5cfb8;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    FUN_140910b70(&segment);
}
}   // namespace f4m_14098f850

// @f4 0x14098f900
namespace f4m_14098f900 {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t DAT_145a5cfb8;
void FUN_140911070(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void FUN_14098f900(SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = DAT_145a5cfb8;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    FUN_140911070(&segment);
}
}   // namespace f4m_14098f900

// @f4 0x14098fb90
namespace f4m_14098fb90 {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t DAT_145a5cfb8;
uint64_t FUN_1409084f0(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t FUN_14098fb90(void* context, SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = DAT_145a5cfb8;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    return FUN_1409084f0(context, &segment);
}
}   // namespace f4m_14098fb90

// @f4 0x14098fdd0
namespace f4m_14098fdd0 {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t DAT_145a5cfb8;
uint64_t FUN_14090c880(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t FUN_14098fdd0(void* context, SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = DAT_145a5cfb8;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    return FUN_14090c880(context, &segment);
}
}   // namespace f4m_14098fdd0
