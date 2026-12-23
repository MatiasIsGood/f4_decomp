// src/f4staging/f4blk_141d10000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141d1dce0
namespace f4m_141d1dce0 {
extern "C" bool FUN_141d1dce0(const float* self, const float* other)
{
    if (self[0] == other[0] &&
        self[1] == other[1] &&
        self[2] == other[2] &&
        self[3] == other[3] &&
        self[4] == other[4] &&
        self[5] == other[5])
    {
        return true;
    }
    return false;
}
}   // namespace f4m_141d1dce0
