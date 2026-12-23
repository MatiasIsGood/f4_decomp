// src/f4staging/f4blk_1400c0000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1400c08d0
namespace f4m_1400c08d0 {
struct FloatCmp_08d0 {
    char pad[0x18];
    float field18;
};

bool FUN_1400c08d0(FloatCmp_08d0* a, FloatCmp_08d0* b)
{
    return b->field18 != a->field18;
}
}   // namespace f4m_1400c08d0

// @f4 0x1400c08f0
namespace f4m_1400c08f0 {
struct FloatCmp_08f0 {
    char pad[0x18];
    float field18;
};

bool FUN_1400c08f0(FloatCmp_08f0* a, FloatCmp_08f0* b)
{
    return b->field18 != a->field18;
}
}   // namespace f4m_1400c08f0
