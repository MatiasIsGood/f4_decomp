// src/f4staging/f4blk_141080000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14108e0e0
namespace f4m_14108e0e0 {
struct Cell;
struct WorldPoint
{
    float x;
    float y;
    float z;
    Cell* cell;
};

struct TimedPoint
{
    WorldPoint position;
    float time;
};

struct PointHistory
{
    TimedPoint* points;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    void RemoveUnordered(uint32_t index);
};

struct PositionTracker
{
    PointHistory& History()
    {
        const size_t historyOffset = 0x98;
        return *reinterpret_cast<PointHistory*>(reinterpret_cast<char*>(this) + historyOffset);
    }
};

extern float DAT_145ac7a08;
float FUN_140390da0(const WorldPoint* left, const WorldPoint* right);
void FUN_141b10d10(uint32_t* count, TimedPoint* points, uint32_t destination,
                   uint32_t source, uint32_t moveCount, uint32_t elementSize);

inline void PointHistory::RemoveUnordered(uint32_t index)
{
    const uint32_t following = count - index - 1;
    const uint32_t moveCount = following < 1 ? following : 1;
    FUN_141b10d10(&count, points, index, count - moveCount, moveCount, sizeof(TimedPoint));
    --count;
}

bool FUN_14108e0e0(PositionTracker* tracker, const WorldPoint* position, float radius)
{
    if (radius == -1.0f)
        radius = 16384.0f;
    else
        radius *= radius;

    for (uint32_t index = 0; index < tracker->History().count; ++index)
    {
        TimedPoint& point = tracker->History().points[index];
        if (DAT_145ac7a08 - point.time > 10.0f)
        {
            tracker->History().RemoveUnordered(index);
            --index;
        }
        else if (!(FUN_140390da0(&point.position, position) >= radius))
            return true;
    }
    return false;
}
}   // namespace f4m_14108e0e0
