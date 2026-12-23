// src/f4staging/f4blk_1424d0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1424dd190
namespace f4m_1424dd190 {
struct Vec3_1424dd190
{
    Vec3_1424dd190(const Vec3_1424dd190& other) : x(other.x), y(other.y), z(other.z) {}
    float x, y, z;
};

class Target_1424dd190;

uint16_t FUN_1424ad540(Target_1424dd190* target, const Vec3_1424dd190& position);

class Owner_1424dd190
{
public:
    float FUN_1424dd060(Target_1424dd190* target, int a, uint16_t id, void* extra);
    float FUN_1424dd190(Target_1424dd190* target, int a, const Vec3_1424dd190* position, void* extra);
};

float Owner_1424dd190::FUN_1424dd190(Target_1424dd190* target, int a, const Vec3_1424dd190* position, void* extra)
{
    Vec3_1424dd190 pos(*position);
    uint16_t id = FUN_1424ad540(target, pos);
    return FUN_1424dd060(target, a, id, extra);
}
}   // namespace f4m_1424dd190
