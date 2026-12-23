// src/f4staging/f4blk_1400c0000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1400cbc10
namespace f4m_1400cbc10 {
// src: reasoned name unknown; kept as the placeholder.

// A BSTArray of floats: the heap block, then the element count.
struct FloatArray1400cbc10 : BSTArrayHeapAllocator, BSTArrayBase {};

// Compares two elements for equality.
struct EqualFunctor1400cbc10 {};

// True when both arrays have the same count and every element pair is equal.
bool FUN_1400cbc10(const FloatArray1400cbc10& arArray, const FloatArray1400cbc10& arOtherArray,
                   const EqualFunctor1400cbc10& arFunctor)
{
    bool bEqual;
    if (arOtherArray.size == arArray.size) {
        bEqual = true;
        for (uint32_t i = 0; i < arArray.size && bEqual; ++i)
            bEqual = static_cast<float*>(arArray.data)[i] == static_cast<float*>(arOtherArray.data)[i];
    } else {
        bEqual = false;
    }
    return bEqual;
}
}   // namespace f4m_1400cbc10
