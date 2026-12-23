// src/f4staging/f4blk_140e20000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140e25840
namespace f4m_140e25840 {
bool FUN_140e25840(const float* first, const float* second)
{
    bool equal = true;
    for (uint32_t index = 0; index < 3 && equal; ++index)
        equal = (first[index] == second[index]);
    return equal;
}
}   // namespace f4m_140e25840

// @f4 0x140e258a0
namespace f4m_140e258a0 {
// Reasoned: whether all three components are zero.
struct FUN_140e258a0_Vector
{
    bool FUN_140e258a0() const;
    float v[3];
};

bool FUN_140e258a0_Vector::FUN_140e258a0() const
{
    bool zero = true;
    const float* p = v;
    for (uint32_t i = 0; i < 3; ++i, ++p)
    {
        if (!zero)
            break;
        zero = *p == 0.0f;
    }
    return zero;
}
}   // namespace f4m_140e258a0
