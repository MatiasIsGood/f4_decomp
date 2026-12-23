// src/f4staging/f4blk_1409a0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x1409a3060
namespace f4m_1409a3060 {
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
uint64_t FUN_140969470(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t FUN_1409a3060(void* context, SegmentSource* source) {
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
    return FUN_140969470(context, &segment);
}
}   // namespace f4m_1409a3060

// @f4 0x1409a32d0
namespace f4m_1409a32d0 {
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
void FUN_140971320(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void FUN_1409a32d0(SegmentSource* source) {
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
    FUN_140971320(&segment);
}
}   // namespace f4m_1409a32d0

// @f4 0x1409a3380
namespace f4m_1409a3380 {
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
void FUN_1409715b0(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void FUN_1409a3380(SegmentSource* source) {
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
    FUN_1409715b0(&segment);
}
}   // namespace f4m_1409a3380

// @f4 0x1409a3430
namespace f4m_1409a3430 {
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
void FUN_140971840(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void FUN_1409a3430(SegmentSource* source) {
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
    FUN_140971840(&segment);
}
}   // namespace f4m_1409a3430

// @f4 0x1409a34e0
namespace f4m_1409a34e0 {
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
void FUN_140971ad0(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void FUN_1409a34e0(SegmentSource* source) {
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
    FUN_140971ad0(&segment);
}
}   // namespace f4m_1409a34e0

// @f4 0x1409a3590
namespace f4m_1409a3590 {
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
void FUN_140971d60(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void FUN_1409a3590(SegmentSource* source) {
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
    FUN_140971d60(&segment);
}
}   // namespace f4m_1409a3590

// @f4 0x1409a3640
namespace f4m_1409a3640 {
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
void FUN_140971ff0(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void FUN_1409a3640(SegmentSource* source) {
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
    FUN_140971ff0(&segment);
}
}   // namespace f4m_1409a3640

// @f4 0x1409a36f0
namespace f4m_1409a36f0 {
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
void FUN_140972280(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void FUN_1409a36f0(SegmentSource* source) {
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
    FUN_140972280(&segment);
}
}   // namespace f4m_1409a36f0

// @f4 0x1409a37a0
namespace f4m_1409a37a0 {
// A three-component vector used by the pathing code.
struct Vector3 {
    float x;
    float y;
    float z;
};

// The path query handed to the path builder: a start point, the segment
// direction and its squared length, plus the radius of the search.
struct PathingLocation {
    uint16_t flags;
    uint8_t layer;
    uint8_t kind;
    Vector3 start;
    Vector3 end;
    float lengthSq;
    float radius;
};

// A source location: where the search starts, how far it reaches and which
// way it faces.
struct PathingSource {
    uint32_t unk00;
    uint32_t unk04;
    Vector3 position;
    float radius;
    Vector3 direction;
};

extern uint8_t DAT_145a5cfb8;
void FUN_140972510(PathingLocation* location, void* target);

// FUN_1409a37a0: builds the path query for a source location and starts the
// path request.
void FUN_1409a37a0(const PathingSource* source, void* target) {
    PathingLocation location;
    location.kind = 0;
    location.flags = 0;
    location.layer = DAT_145a5cfb8;
    location.start = source->position;
    Vector3 end;
    end.x = location.start.x + source->direction.x;
    end.y = location.start.y + source->direction.y;
    end.z = location.start.z + source->direction.z;
    location.end.x = end.x - location.start.x;
    location.end.y = end.y - location.start.y;
    location.end.z = end.z - location.start.z;
    location.lengthSq = location.end.x * location.end.x + location.end.y * location.end.y +
                        location.end.z * location.end.z;
    location.radius = source->radius;
    FUN_140972510(&location, target);
}
}   // namespace f4m_1409a37a0

// @f4 0x1409a3850
namespace f4m_1409a3850 {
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
void FUN_1409727a0(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void FUN_1409a3850(SegmentSource* source) {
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
    FUN_1409727a0(&segment);
}
}   // namespace f4m_1409a3850

// @f4 0x1409a3a40
namespace f4m_1409a3a40 {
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
void FUN_140972a30(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void FUN_1409a3a40(SegmentSource* source) {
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
    FUN_140972a30(&segment);
}
}   // namespace f4m_1409a3a40

// @f4 0x1409a3af0
namespace f4m_1409a3af0 {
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
void FUN_140972cc0(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void FUN_1409a3af0(SegmentSource* source) {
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
    FUN_140972cc0(&segment);
}
}   // namespace f4m_1409a3af0

// @f4 0x1409a3ba0
namespace f4m_1409a3ba0 {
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
void FUN_140972f50(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void FUN_1409a3ba0(SegmentSource* source) {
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
    FUN_140972f50(&segment);
}
}   // namespace f4m_1409a3ba0

// @f4 0x1409a3c50
namespace f4m_1409a3c50 {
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
void FUN_1409736b0(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void FUN_1409a3c50(SegmentSource* source) {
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
    FUN_1409736b0(&segment);
}
}   // namespace f4m_1409a3c50

// @f4 0x1409a3d00
namespace f4m_1409a3d00 {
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
void FUN_140973b50(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void FUN_1409a3d00(SegmentSource* source) {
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
    FUN_140973b50(&segment);
}
}   // namespace f4m_1409a3d00

// @f4 0x1409a3db0
namespace f4m_1409a3db0 {
struct LineSegment {
    NiPoint3 Start;
    NiPoint3 Vector;
    float fSquaredLength;
};

float SegmentDistanceSquared(const LineSegment& a, const LineSegment& b);

extern uint8_t DAT_145a5cfb8;     // capsule shape type

namespace CombatMathUtilities {

template <class T>
class ShapeT {
public:
    uint16_t usID;
    uint8_t ucType;
    uint8_t ucFlags;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;
};

class Capsule : public ShapeT<Capsule> {
public:
    LineSegment Segment;
    float fRadius;
};

template <class A, class B>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const A& arShape1, const B& arShape2);
};

// Sweeps the sphere into a capsule and tests it against the capsule.
// src: PC_PDB_2019 0x1409a3db0
template <>
bool CheckIntersectionDispatcher3<SweptShape<Sphere>, Capsule>::CheckIntersection(const SweptShape<Sphere>& arShape1, const Capsule& arShape2)
{
    const NiPoint3& start = arShape1.mShape.Center;
    const NiPoint3& offset = arShape1.Translation;
    Capsule capsule;
    capsule.usID = 0;
    capsule.ucType = DAT_145a5cfb8;
    capsule.ucFlags = 0;
    NiPoint3 end;
    end.x = start.x + offset.x;
    end.y = start.y + offset.y;
    end.z = start.z + offset.z;
    capsule.Segment.Vector.x = end.x - start.x;
    capsule.Segment.Vector.y = end.y - start.y;
    capsule.Segment.Start = start;
    capsule.Segment.Vector.z = end.z - start.z;
    capsule.Segment.fSquaredLength = capsule.Segment.Vector.x * capsule.Segment.Vector.x
        + capsule.Segment.Vector.y * capsule.Segment.Vector.y
        + capsule.Segment.Vector.z * capsule.Segment.Vector.z;
    capsule.fRadius = arShape1.mShape.fRadius;
    float fRadiusSum = capsule.fRadius + arShape2.fRadius;
    return SegmentDistanceSquared(capsule.Segment, arShape2.Segment) <= fRadiusSum * fRadiusSum;
}

}
}   // namespace f4m_1409a3db0

// @f4 0x1409a3e80
namespace f4m_1409a3e80 {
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
void FUN_140973fc0(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void FUN_1409a3e80(SegmentSource* source) {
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
    FUN_140973fc0(&segment);
}
}   // namespace f4m_1409a3e80

// @f4 0x1409a3f30
namespace f4m_1409a3f30 {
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
void FUN_140974430(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void FUN_1409a3f30(SegmentSource* source) {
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
    FUN_140974430(&segment);
}
}   // namespace f4m_1409a3f30

// @f4 0x1409a3fe0
namespace f4m_1409a3fe0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) { x = p.x; y = p.y; z = p.z; return *this; }
  NiPoint3 &operator+=(const NiPoint3 &p) { x += p.x; y += p.y; z += p.z; return *this; }
  NiPoint3 &operator-=(const NiPoint3 &p) { x -= p.x; y -= p.y; z -= p.z; return *this; }
  float dot(const NiPoint3 &rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
  float SqrLength() const { return x * x + y * y + z * z; }
  NiPoint3 operator+(const NiPoint3 &p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
  NiPoint3 operator-(const NiPoint3 &p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};

extern unsigned char DAT_145a5cfb8;  // ShapeT<Capsule> type id

namespace CombatMathUtilities {
class Shape {
public:
  Shape(unsigned char aucType) : usID(0), ucType(aucType), Flags(0) {}
  unsigned short usID;
  unsigned char ucType, Flags;
};
class LineSegment {
public:
  LineSegment(const NiPoint3 &arStart, const NiPoint3 &arEnd)
      : Start(arStart), Direction(arEnd - arStart), fLengthSquared(Direction.SqrLength()) {}
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLengthSquared;
};
class Point : public Shape {
public:
  NiPoint3 m_Point;
};
class AABB : public Shape {
public:
  NiPoint3 Min, Max;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public Shape {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
class HalfSpace : public Shape {
public:
  // m_Plane (CombatMathUtilities::Plane: normal, constant) written out here: the bare name Plane is a shared Havok type.
  NiPoint3 m_PlaneNormal;
  float m_fPlaneConstant;
  NiPoint3 Point;
};
class Sphere : public Shape {
public:
  NiPoint3 Center;
  float fRadius;
};
class Capsule : public Shape {
public:
  Capsule(const Sphere &arSphere, const NiPoint3 &arTranslation)
      : Shape(DAT_145a5cfb8), Segment(arSphere.Center, arSphere.Center + arTranslation), fRadius(arSphere.fRadius) {}
  LineSegment Segment;
  float fRadius;
};
template <class T> class SweptShape : public Shape {
public:
  T mShape;
  NiPoint3 Translation;
};
template <class A, class B> bool CheckIntersection(const A &, const B &);
template <class A, class B> struct CheckIntersectionDispatcher2 {
  static bool CheckIntersection(const A &arShape1, const B &arShape2);
};

float CalculateDistanceSquared(const LineSegment &arSegment, const NiPoint3 &arPoint);
inline bool CheckIntersection(const Capsule &arCapsule, const Point &arPoint) {
  float fRadius = arCapsule.fRadius;
  return CalculateDistanceSquared(arCapsule.Segment, arPoint.m_Point) <= fRadius * fRadius;
}
template <class A, class B> struct CheckIntersectionDispatcher3 {
  static bool CheckIntersection(const A &arShape1, const B &arShape2);
};

template <>
// src: PC_PDB_2019 0x1409a3fe0
bool CheckIntersectionDispatcher3<SweptShape<Sphere>, Point>::CheckIntersection(
    const SweptShape<Sphere> &arShape1, const Point &arShape2) {
  return CombatMathUtilities::CheckIntersection(Capsule(arShape1.mShape, arShape1.Translation), arShape2);
}
} // namespace CombatMathUtilities
}   // namespace f4m_1409a3fe0
