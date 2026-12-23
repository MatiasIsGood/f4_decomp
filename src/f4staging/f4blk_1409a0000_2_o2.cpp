// src/f4staging/f4blk_1409a0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1409a20d0
namespace f4m_1409a20d0 {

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
uint64_t FUN_14094f8e0(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t FUN_1409a20d0(void* context, SegmentSource* source) {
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
    return FUN_14094f8e0(context, &segment);
}
}   // namespace f4m_1409a20d0

// @f4 0x1409a22b0
namespace f4m_1409a22b0 {
struct Point
{
    float x, y, z;

    Point operator+(const Point& other) const
    {
        Point sum = { x + other.x, y + other.y, z + other.z };
        return sum;
    }

    Point operator-(const Point& other) const
    {
        Point difference = { x - other.x, y - other.y, z - other.z };
        return difference;
    }

    float LengthSquared() const { return x * x + y * y + z * z; }
};

struct SearchInput
{
    uintptr_t searchDescriptor;
    Point origin;
    float radius;
    Point offset;
};

struct SearchQuery
{
    uint16_t flags;
    uint8_t mode;
    uint8_t reserved;
    Point origin;
    Point direction;
    float distanceSquared;
    float radius;
};

struct SearchContext;
extern uint8_t DAT_145a5cfb8;
bool FUN_140952b00(SearchContext* context, const SearchQuery* query);

bool FUN_1409a22b0(SearchContext* context, const SearchInput* input)
{
    const Point origin = input->origin;
    SearchQuery query;
    query.reserved = 0;
    query.flags = 0;
    query.mode = DAT_145a5cfb8;
    const Point end = origin + input->offset;
    query.direction = end - origin;
    query.origin = origin;
    query.distanceSquared = query.direction.LengthSquared();
    query.radius = input->radius;
    return FUN_140952b00(context, &query);
}
}   // namespace f4m_1409a22b0

// @f4 0x1409a2490
namespace f4m_1409a2490 {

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
uint64_t FUN_140955d20(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t FUN_1409a2490(void* context, SegmentSource* source) {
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
    return FUN_140955d20(context, &segment);
}
}   // namespace f4m_1409a2490

// @f4 0x1409a2670
namespace f4m_1409a2670 {
struct Point
{
    float x, y, z;

    Point operator+(const Point& other) const
    {
        Point sum = { x + other.x, y + other.y, z + other.z };
        return sum;
    }

    Point operator-(const Point& other) const
    {
        Point difference = { x - other.x, y - other.y, z - other.z };
        return difference;
    }

    float LengthSquared() const { return x * x + y * y + z * z; }
};

struct SearchInput
{
    uintptr_t unknown00;
    Point origin;
    float radius;
    Point offset;
};

struct SearchQuery
{
    uint16_t flags;
    uint8_t mode;
    uint8_t reserved;
    Point origin;
    Point direction;
    float distanceSquared;
    float radius;
};

struct SearchContext;
extern uint8_t DAT_145a5cfb8;
bool FUN_140959300(SearchContext* context, const SearchQuery* query);

bool FUN_1409a2670(SearchContext* context, const SearchInput* input)
{
    const Point origin = input->origin;
    SearchQuery query;
    query.reserved = 0;
    query.flags = 0;
    query.mode = DAT_145a5cfb8;
    const Point end = origin + input->offset;
    query.direction = end - origin;
    query.origin = origin;
    query.distanceSquared = query.direction.LengthSquared();
    query.radius = input->radius;
    return FUN_140959300(context, &query);
}
}   // namespace f4m_1409a2670

// @f4 0x1409a2850
namespace f4m_1409a2850 {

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
uint64_t FUN_14095ca80(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t FUN_1409a2850(void* context, SegmentSource* source) {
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
    return FUN_14095ca80(context, &segment);
}
}   // namespace f4m_1409a2850

// @f4 0x1409a2ca0
namespace f4m_1409a2ca0 {
struct QueryResult {
    uint16_t unk00;
    uint8_t flag;
    uint8_t unk03;
    float x;
    float y;
    float z;
    float dx;
    float dy;
    float dz;
    float distSq;
    float extra;
};

struct QueryInput {
    uint32_t unk00;
    uint32_t unk04;
    float x;
    float y;
    float z;
    float extra;
    float ex;
    float ey;
    float ez;
};

extern "C" uint8_t DAT_145a5cfb8;
extern "C" void FUN_140962eb0(void* self, QueryResult* result);

void FUN_1409a2ca0(void* self, const QueryInput* in)
{
    float x = in->x;
    float y = in->y;
    float z = in->z;
    float dx = (x + in->ex) - x;
    float dy = (y + in->ey) - y;
    float dz = (z + in->ez) - z;
    float distSq = dy * dy + dx * dx + dz * dz;
    float extra = in->extra;
    QueryResult r = {0, DAT_145a5cfb8, 0, x, y, z, dx, dy, dz, distSq, extra};
    FUN_140962eb0(self, &r);
}
}   // namespace f4m_1409a2ca0

// @f4 0x1409a2e80
namespace f4m_1409a2e80 {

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
uint64_t FUN_140966050(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t FUN_1409a2e80(void* context, SegmentSource* source) {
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
    return FUN_140966050(context, &segment);
}
}   // namespace f4m_1409a2e80
