// src/f4staging/f4blk_140130000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14013e930
namespace f4m_14013e930 {
// src: rounds a fractional value up from its integer part.
float RoundUpToWholeFloat(float value)
{
    float whole = static_cast<float>(static_cast<int>(value));
    if (whole - value < 0.0f)
        whole += 1.0f;
    return whole;
}
}   // namespace f4m_14013e930
