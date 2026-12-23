// src/f4staging/f4blk_141af0000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141afdbf0
namespace f4m_141afdbf0 {
// src: reasoned; three floats
struct Point_141afdbf0 {
    float x;
    float y;
    float z;
};

// src: reasoned; true when x and y are zero and z is not. Name unknown.
bool FUN_141afdbf0(const Point_141afdbf0* point)
{
    return point->x == 0.0f && point->y == 0.0f && point->z != 0.0f;
}
}   // namespace f4m_141afdbf0
