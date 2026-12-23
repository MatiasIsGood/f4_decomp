// src/f4staging/f4blk_1406f0000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1406f1e50
namespace f4m_1406f1e50 {
struct Point2
{
    float x;
    float y;
};

bool FUN_1406f1e50(const Point2* first, const Point2* second, float tolerance)
{
    return fabsf(first->x - second->x) < tolerance && fabsf(first->y - second->y) < tolerance;
}
}   // namespace f4m_1406f1e50
