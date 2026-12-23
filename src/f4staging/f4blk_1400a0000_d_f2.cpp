// src/f4staging/f4blk_1400a0000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1400ad0e0
namespace f4m_1400ad0e0 {
struct Vec3 {
    float x;
    float y;
    float z;
};

bool FUN_1400ad0e0(const Vec3* a, const Vec3* b)
{
    return a->x == b->x && a->y == b->y && a->z == b->z;
}
}   // namespace f4m_1400ad0e0

// @f4 0x1400ad200
namespace f4m_1400ad200 {
struct Vec3Cmp {
    float x;
    float y;
    float z;
};

static bool equal3(const Vec3Cmp& a, const Vec3Cmp& b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

bool FUN_1400ad200(const Vec3Cmp* a, const Vec3Cmp* b)
{
    return !equal3(*a, *b);
}
}   // namespace f4m_1400ad200
