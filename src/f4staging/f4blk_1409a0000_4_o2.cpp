// src/f4staging/f4blk_1409a0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1409a41c0
namespace f4m_1409a41c0 {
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
uint64_t FUN_14096cd40(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t FUN_1409a41c0(void* context, SegmentSource* source) {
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
    return FUN_14096cd40(context, &segment);
}
}   // namespace f4m_1409a41c0

// @f4 0x1409a42f0
namespace f4m_1409a42f0 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c6df0(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool FUN_1409a42f0(const void* shape, SphereShape* sphere)
{
    float radius = sphere->radius;
    return FUN_1408c6df0(shape, sphere->center) <= radius * radius;
}
}   // namespace f4m_1409a42f0

// @f4 0x1409a4400
namespace f4m_1409a4400 {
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
uint64_t FUN_140970200(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t FUN_1409a4400(void* context, SegmentSource* source) {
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
    return FUN_140970200(context, &segment);
}
}   // namespace f4m_1409a4400

// @f4 0x1409a4500
namespace f4m_1409a4500 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c6f50(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool FUN_1409a4500(const void* shape, SphereShape* sphere)
{
    float distanceSquared = FUN_1408c6f50(shape, sphere->center);
    return distanceSquared <= sphere->radius * sphere->radius;
}
}   // namespace f4m_1409a4500

// @f4 0x1409a4530
namespace f4m_1409a4530 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

float FUN_1408c5f50(const float* first, const float* second);  // squared distance between the two segments

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool FUN_1409a4530(CapsuleShape* capsuleFirst, CapsuleShape* capsuleSecond)
{
    float radius = capsuleFirst->radius + capsuleSecond->radius;
    return FUN_1408c5f50(capsuleFirst->segment, capsuleSecond->segment) <= radius * radius;
}
}   // namespace f4m_1409a4530

// @f4 0x1409a4750
namespace f4m_1409a4750 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float FUN_1408c5e00(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-overlap template). True when the point lies inside the capsule
// (squared distance to the segment at most the radius squared).
bool FUN_1409a4750(CapsuleShape* capsule, PointShape* other)
{
    float radius = capsule->radius;
    return FUN_1408c5e00(capsule->segment, other->point) <= radius * radius;
}
}   // namespace f4m_1409a4750

// @f4 0x1409a4780
namespace f4m_1409a4780 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c5e00(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). True when the capsule and the sphere overlap.
bool FUN_1409a4780(CapsuleShape* capsule, SphereShape* sphere)
{
    float radius = capsule->radius + sphere->radius;
    return FUN_1408c5e00(capsule->segment, sphere->center) <= radius * radius;
}
}   // namespace f4m_1409a4780

// @f4 0x1409a48a0
namespace f4m_1409a48a0 {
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
uint64_t FUN_140977a30(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t FUN_1409a48a0(void* context, SegmentSource* source) {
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
    return FUN_140977a30(context, &segment);
}
}   // namespace f4m_1409a48a0

// @f4 0x1409a49a0
namespace f4m_1409a49a0 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c6a40(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool FUN_1409a49a0(const void* shape, SphereShape* sphere)
{
    float distanceSquared = FUN_1408c6a40(shape, sphere->center);
    return distanceSquared <= sphere->radius * sphere->radius;
}
}   // namespace f4m_1409a49a0

// @f4 0x1409a4ab0
namespace f4m_1409a4ab0 {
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
uint64_t FUN_14097b320(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t FUN_1409a4ab0(void* context, SegmentSource* source) {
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
    return FUN_14097b320(context, &segment);
}
}   // namespace f4m_1409a4ab0

// @f4 0x1409a4cf0
namespace f4m_1409a4cf0 {
extern uint8_t DAT_145a5cfb8;

namespace CombatMathUtilities
{

class LineSegment
{
public:
    NiPoint3 Start;
    NiPoint3 Vector;
    float fSquaredLength;
};

float CalculateDistanceSquared(const LineSegment& arSegment, const NiPoint3& arPoint);

template <class T>
class ShapeT
{
public:
    uint32_t header;    // 0x00
};

class Point : public ShapeT<Point>
{
public:
    NiPoint3 m_Point;   // 0x04
};

class Sphere : public ShapeT<Sphere>
{
public:
    NiPoint3 Center;    // 0x04
    float fRadius;      // 0x10
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> >
{
public:
    T mShape;           // 0x04
    NiPoint3 Translation;
};

struct Capsule
{
    uint16_t usID;
    uint8_t ucType;
    uint8_t Flags;
    LineSegment Segment;
    float fRadius;
};

template <class A, class B> struct CheckIntersectionDispatcher3
{
    static bool CheckIntersection(const A& arShape1, const B& arShape2);
};

// src: PC_PDB_2019 0x1409a4cf0
template <>
bool CheckIntersectionDispatcher3<Point, SweptShape<Sphere> >::CheckIntersection(const Point& arShape1, const SweptShape<Sphere>& arShape2)
{
    const Sphere& sphere = arShape2.mShape;
    Capsule capsule;
    capsule.usID = 0;
    capsule.ucType = DAT_145a5cfb8;
    capsule.Flags = 0;
    NiPoint3 end;
    end.x = sphere.Center.x + arShape2.Translation.x;
    end.y = sphere.Center.y + arShape2.Translation.y;
    end.z = sphere.Center.z + arShape2.Translation.z;
    capsule.Segment.Vector.x = end.x - sphere.Center.x;
    capsule.Segment.Vector.y = end.y - sphere.Center.y;
    capsule.Segment.Start = sphere.Center;
    capsule.Segment.Vector.z = end.z - sphere.Center.z;
    capsule.Segment.fSquaredLength = capsule.Segment.Vector.x * capsule.Segment.Vector.x
        + capsule.Segment.Vector.y * capsule.Segment.Vector.y
        + capsule.Segment.Vector.z * capsule.Segment.Vector.z;
    float radius = sphere.fRadius;
    capsule.fRadius = radius;
    float distance = CalculateDistanceSquared(capsule.Segment, arShape1.m_Point);
    return distance <= radius * radius;
}

}
}   // namespace f4m_1409a4cf0

// @f4 0x1409a4e00
namespace f4m_1409a4e00 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c5e00(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). True when the point lies inside the capsule.
bool FUN_1409a4e00(PointShape* other, CapsuleShape* capsule)
{
    float radius = capsule->radius;
    return FUN_1408c5e00(capsule->segment, other->point) <= radius * radius;
}
}   // namespace f4m_1409a4e00

// @f4 0x1409a4f20
namespace f4m_1409a4f20 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c6df0(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool FUN_1409a4f20(SphereShape* sphere, const void* shape)
{
    float radius = sphere->radius;
    return FUN_1408c6df0(shape, sphere->center) <= radius * radius;
}
}   // namespace f4m_1409a4f20

// @f4 0x1409a4f60
namespace f4m_1409a4f60 {
extern "C" {
    float FUN_1408c6f50(void* param1, void* param2);
}

struct TargetObject {
    uint8_t unk_0[16];
    float unk_10;
};

bool FUN_1409a4f60(TargetObject* self, void* param2) {
    float result_val = FUN_1408c6f50(param2, (uint8_t*)self + 4);
    float self_val = self->unk_10;
    return (self_val * self_val) >= result_val;
}
}   // namespace f4m_1409a4f60

// @f4 0x1409a4f90
namespace f4m_1409a4f90 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c5e00(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). True when the sphere and the capsule overlap.
bool FUN_1409a4f90(SphereShape* sphere, CapsuleShape* capsule)
{
    float radius = capsule->radius + sphere->radius;
    return FUN_1408c5e00(capsule->segment, sphere->center) <= radius * radius;
}
}   // namespace f4m_1409a4f90

// @f4 0x1409a4fd0
namespace f4m_1409a4fd0 {
extern "C" {
    float FUN_1408c6a40(void* param1, void* param2);
}

struct TargetObject {
    uint8_t unk_0[16];
    float unk_10;
};

bool FUN_1409a4fd0(TargetObject* self, void* param2) {
    float result_val = FUN_1408c6a40(param2, (uint8_t*)self + 4);
    float self_val = self->unk_10;
    return (self_val * self_val) >= result_val;
}
}   // namespace f4m_1409a4fd0
