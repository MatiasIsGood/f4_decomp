// src/f4staging/f4blk_140880000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14088d800
namespace f4m_14088d800 {
// src: reasoned name (std::max on floats, written out; the first parameter is unused). Keeps the larger of the two
// values in the first.
void FUN_14088d800(void* owner, float* value, const float* other)
{
    const float* larger = (*value < *other) ? other : value;
    *value = *larger;
}
}   // namespace f4m_14088d800
