// src/f4staging/f4blk_142300000_4_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142304dd0
namespace f4m_142304dd0 {
namespace {
struct Range {
    uint16_t Index;
    uint16_t Length;
};

struct RangeLess {
    bool operator()(const Range& a, const Range& b) const { return a.Index < b.Index; }
};

template <class T>
struct Array {
    T* Data;
    uint64_t Size;
    uint64_t Policy;
    T& operator[](int64_t i) { return Data[i]; }
};

inline void Swap(Range& a, Range& b)
{
    Range tmp = a;
    a = b;
    b = tmp;
}
}

void FUN_142304dd0(Array<Range>& arr, uint64_t start, uint64_t end, RangeLess less)
{
    const int64_t Threshold = 9;
    if (end - start < 2)
        return;

    int64_t stack[80];
    int64_t* top = stack;
    int64_t base = (int64_t)start;
    int64_t limit = (int64_t)end;

    for (;;) {
        int64_t len = limit - base;
        int64_t i, j, pivot;
        if (len > Threshold) {
            pivot = base + len / 2;
            Swap(arr[base], arr[pivot]);

            i = base + 1;
            j = limit - 1;

            if (less(arr[j], arr[i]))
                Swap(arr[j], arr[i]);
            if (less(arr[base], arr[i]))
                Swap(arr[base], arr[i]);
            if (less(arr[j], arr[base]))
                Swap(arr[j], arr[base]);

            for (;;) {
                do i++; while (less(arr[i], arr[base]));
                do j--; while (less(arr[base], arr[j]));
                if (i > j)
                    break;
                Swap(arr[i], arr[j]);
            }
            Swap(arr[base], arr[j]);

            if (j - base > limit - i) {
                top[0] = base;
                top[1] = j;
                base = i;
            } else {
                top[0] = i;
                top[1] = limit;
                limit = j;
            }
            top += 2;
        } else {
            j = base;
            i = j + 1;
            for (; i < limit; j = i, i++) {
                for (; less(arr[j + 1], arr[j]); j--) {
                    Swap(arr[j + 1], arr[j]);
                    if (j == base)
                        break;
                }
            }
            if (top > stack) {
                top -= 2;
                base = top[0];
                limit = top[1];
            } else {
                break;
            }
        }
    }
}
}   // namespace f4m_142304dd0
