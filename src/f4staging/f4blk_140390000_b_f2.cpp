// src/f4staging/f4blk_140390000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14039be20
namespace f4m_14039be20 {
extern "C" bool FUN_14039be20(const float* self, const float* other)
{
    if (self[0] == other[0] &&
        self[1] == other[1] &&
        self[2] == other[2] &&
        self[3] == other[3])
    {
        return true;
    }
    return false;
}
}   // namespace f4m_14039be20
