// src/f4staging/f4blk_141040000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141046290
namespace f4m_141046290 {
extern "C" uint32_t FUN_141046290(float* rcx, float* rdx)
{
    float val_rdx = *rdx;
    uint32_t result = 0xFFFFFFFFU;

    if (val_rdx < *rcx)
    {
        result = 1;
    }

    return result;
}
}   // namespace f4m_141046290
