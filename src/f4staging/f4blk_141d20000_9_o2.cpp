// src/f4staging/f4blk_141d20000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141d29fa0
namespace f4m_141d29fa0 {
// Logs the point.  src: reasoned name
extern "C" void FUN_141d0b770(void* aLog, float aX, float aY, float aZ, float aW);

// The log channel.  src: reasoned name
extern "C" char DAT_1461e0900[];

// The four-float point.  src: reasoned name
struct Point4
{
    float m_x;  // 0x00
    float m_y;  // 0x04
    float m_z;  // 0x08
    float m_w;  // 0x0c
};

// Logs the point.
// src: reasoned name
void FUN_141d29fa0(Point4* point)
{
    FUN_141d0b770(DAT_1461e0900, point->m_x, point->m_y, point->m_z, point->m_w);
}
}   // namespace f4m_141d29fa0
