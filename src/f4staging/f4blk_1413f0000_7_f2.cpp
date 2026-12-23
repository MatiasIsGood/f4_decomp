// src/f4staging/f4blk_1413f0000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1413f7d20
namespace f4m_1413f7d20 {
// The lower-bound setter.  src: traced callee
extern "C" void FUN_1403b0b40(void* a3, float f);

// The upper-bound setter.  src: traced callee
extern "C" void FUN_1403b0bb0(void* a3, float f);

// Stores the ordered pair of the two floats on the object.  src: reasoned name
void FUN_1413f7d20(void* a1, float a2, void* a3, float a4, float a5)
{
    float lo = a4 < a5 ? a4 : a5;
    float hi = a4 > a5 ? a4 : a5;

    FUN_1403b0b40(a3, lo);
    FUN_1403b0bb0(a3, hi);
}
}   // namespace f4m_1413f7d20
