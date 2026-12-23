// src/f4staging/f4blk_1424d0000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint2.h"

// @f4 0x1424d0a60
namespace f4m_1424d0a60 {
// The quadrant a direction points into, counted counter-clockwise from the positive x axis.
inline int GetQuadrant(const NiPoint2& direction)
{
    int quadrant = 0;
    if (direction.y < 0.0f)
        quadrant = 3;
    if (direction.x < 0.0f)
        quadrant ^= 1;
    return quadrant;
}

// Within a quadrant y alone orders unit directions: it rises with the angle on the right side and falls on the left.
inline bool HasSmallerAngle(const NiPoint2& left, const NiPoint2& right)
{
    int leftQuadrant = GetQuadrant(left);
    int rightQuadrant = GetQuadrant(right);
    if (leftQuadrant < rightQuadrant)
        return true;
    if (leftQuadrant == rightQuadrant)
    {
        if ((leftQuadrant == 0 || leftQuadrant == 3) && left.y < right.y)
            return true;
        if ((leftQuadrant == 1 || leftQuadrant == 2) && left.y > right.y)
            return true;
    }
    return false;
}

inline bool HasLargerAngle(const NiPoint2& left, const NiPoint2& right)
{
    int leftQuadrant = GetQuadrant(left);
    int rightQuadrant = GetQuadrant(right);
    if (leftQuadrant > rightQuadrant)
        return true;
    if (leftQuadrant == rightQuadrant)
    {
        if ((leftQuadrant == 0 || leftQuadrant == 3) && left.y > right.y)
            return true;
        if ((leftQuadrant == 1 || leftQuadrant == 2) && left.y < right.y)
            return true;
    }
    return false;
}

// Sort order for unit directions: the largest angle first.
// src: reasoned name (a comparison by angle that returns 1, -1 or 0, next to FindBestExitAngle)
int CompareDirectionsByAngle(const NiPoint2& left, const NiPoint2& right)
{
    int result = 0;
    if (HasSmallerAngle(left, right))
        result = 1;
    else if (HasLargerAngle(left, right))
        result = -1;
    return result;
}
}   // namespace f4m_1424d0a60
