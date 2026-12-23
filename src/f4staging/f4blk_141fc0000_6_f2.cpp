// src/f4staging/f4blk_141fc0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141fc6b90
namespace f4m_141fc6b90 {
struct Knots_141fc6b90 {
    float* data;
};

bool* FUN_141fc6b90(bool* out, int index, const Knots_141fc6b90* knots, int count)
{
    if (index != count && knots->data[index] == knots->data[index + 1]) {
        *out = false;
        return out;
    }
    *out = true;
    return out;
}
}   // namespace f4m_141fc6b90

// @f4 0x141fc6eb0
namespace f4m_141fc6eb0 {
int FUN_141fc6eb0(float** arr, int n) {
    if (n <= 0) return -1;
    float* a = *arr;
    float minVal = a[0];
    int minIdx = 0;
    for (int i = 1; i < n; ++i) {
        if (a[i] < minVal) {
            minVal = a[i];
            minIdx = i;
        }
    }
    return minIdx;
}
}   // namespace f4m_141fc6eb0
