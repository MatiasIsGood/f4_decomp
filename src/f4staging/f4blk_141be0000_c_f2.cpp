// src/f4staging/f4blk_141be0000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141becf90
namespace f4m_141becf90 {
struct Point
{
    float x;
    float y;
    float z;

    Point operator-(const Point& other) const
    {
        Point difference = {x - other.x, y - other.y, z - other.z};
        return difference;
    }

    Point operator*(float scale) const
    {
        Point scaled = {x * scale, y * scale, z * scale};
        return scaled;
    }

    bool operator==(const Point& other) const
    {
        return x == other.x && y == other.y && z == other.z;
    }
};

struct Segment
{
    Point start;
    Point direction;
};

struct CapsuleGeometry
{
    Segment axis;
    float radius;
};

struct CollisionCapsule
{
    const CapsuleGeometry& Geometry() const
    {
        const size_t geometryOffset = 0x24;
        return *reinterpret_cast<const CapsuleGeometry*>(reinterpret_cast<const unsigned char*>(this) + geometryOffset);
    }
};

struct CollisionSphere
{
    const void* dispatch;
    Point center;
    float radius;
};

extern Point DAT_145c08da0;

float FUN_141bff460(const Point& point, const Segment& segment, float& segmentTime);
float FUN_141bff550(const Segment& moving, const Segment& target, float& movingTime, float& targetTime);

bool FUN_141becf90(float fraction, const CollisionCapsule* capsule, const Point* start,
                   const CollisionSphere* sphere, const Point* end)
{
    const Point delta = *end - *start;
    float movingTime;
    float targetTime;
    float distanceSquared;
    if (delta == DAT_145c08da0)
    {
        distanceSquared = FUN_141bff460(sphere->center, capsule->Geometry().axis, movingTime);
    }
    else
    {
        const Segment path = {sphere->center, delta * fraction};
        distanceSquared = FUN_141bff550(path, capsule->Geometry().axis, movingTime, targetTime);
    }

    const float radius = capsule->Geometry().radius + sphere->radius;
    return radius * radius >= distanceSquared;
}
}   // namespace f4m_141becf90
