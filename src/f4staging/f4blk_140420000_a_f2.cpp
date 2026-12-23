// src/f4staging/f4blk_140420000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14042a5b0
namespace f4m_14042a5b0 {
struct FUN_14042a5b0_Vector {
    float x;
    float y;
    float z;
};

// True when every component of the two vectors differs by less than the epsilon.
bool FUN_14042a5b0(const FUN_14042a5b0_Vector* first, const FUN_14042a5b0_Vector* second, float epsilon)
{
    if (fabsf(first->x - second->x) < epsilon && fabsf(first->y - second->y) < epsilon && fabsf(first->z - second->z) < epsilon) {
        return true;
    }
    return false;
}
}   // namespace f4m_14042a5b0
