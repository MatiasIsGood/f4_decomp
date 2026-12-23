// src/f4staging/f4blk_141ff0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141ffdc60
namespace f4m_141ffdc60 {
typedef int (*CompareFunc_141ffdc60)(void* element, void* context);

int FUN_141ffdc60(void* context, void* base, int count, CompareFunc_141ffdc60 compare)
{
    int lo = 0;
    int hi = count - 1;

    while (hi > lo) {
        int mid = (lo + hi) >> 1;
        void* element = (char*)base + ((int64_t)mid << 4);
        if (compare(element, context))
            lo = mid + 1;
        else
            hi = mid;
    }

    if (lo == hi) {
        void* element = (char*)base + ((int64_t)lo << 4);
        if (!compare(element, context) && !compare(context, element))
            return lo;
    }

    return -1;
}
}   // namespace f4m_141ffdc60
