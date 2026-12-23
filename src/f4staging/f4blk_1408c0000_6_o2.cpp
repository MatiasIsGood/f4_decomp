// src/f4staging/f4blk_1408c0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1408c6df0
namespace f4m_1408c6df0 {
struct BoundsAABB {
    int type;
    float min[3];
    float max[3];
};

inline float AxisSqrDistance(float value, const float& lo, const float& hi)
{
    if (!(value >= lo))
        return (lo - value) * (lo - value);
    if (value > hi)
        return (value - hi) * (value - hi);
    return 0.0f;
}

// src: reasoned name (squared distance from a point to an axis-aligned box)
float BoundsAABB_SqrDistanceToPoint(const BoundsAABB* box, const float* point)
{
    float sum = AxisSqrDistance(point[0], box->min[0], box->max[0]);
    sum += AxisSqrDistance(point[1], box->min[1], box->max[1]);
    sum += AxisSqrDistance(point[2], box->min[2], box->max[2]);
    return sum;
}
}   // namespace f4m_1408c6df0

// @f4 0x1408c6ea0
namespace f4m_1408c6ea0 {
struct Point_1408c6ea0
{
    float x, y, z;
};

// An axis-aligned box.
struct Box_1408c6ea0
{
    float FUN_1408c6ea0(const Box_1408c6ea0& other) const;

    uint32_t        unk00;
    Point_1408c6ea0 min; // 0x04
    Point_1408c6ea0 max; // 0x10
};

// The squared distance between this box and the other; zero when they touch or overlap.
float Box_1408c6ea0::FUN_1408c6ea0(const Box_1408c6ea0& other) const
{
    float total;
    float gapSquared;
    if (!(max.x >= other.min.x))
    {
        float gap = other.min.x - max.x;
        total = gap * gap;
    }
    else if (min.x > other.max.x)
    {
        float gap = min.x - other.max.x;
        total = gap * gap;
    }
    else
    {
        total = 0.0f;
    }
    if (!(max.y >= other.min.y))
    {
        float gap = other.min.y - max.y;
        gapSquared = gap * gap;
    }
    else if (min.y > other.max.y)
    {
        float gap = min.y - other.max.y;
        gapSquared = gap * gap;
    }
    else
    {
        gapSquared = 0.0f;
    }
    total += gapSquared;
    if (!(max.z >= other.min.z))
    {
        float gap = other.min.z - max.z;
        gapSquared = gap * gap;
    }
    else if (min.z > other.max.z)
    {
        float gap = min.z - other.max.z;
        gapSquared = gap * gap;
    }
    else
    {
        gapSquared = 0.0f;
    }
    return gapSquared + total;
}
}   // namespace f4m_1408c6ea0
