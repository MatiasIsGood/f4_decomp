// src/f4staging/f4blk_141820000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141822140
namespace f4m_141822140 {
// src: PDB 1.10.155

struct SortedTriangle_141822140 {
    void* tri;
    float score;
    uint32_t pad;
};
struct LessST_141822140 {
    __forceinline bool operator()(const SortedTriangle_141822140& a, const SortedTriangle_141822140& b) const {
        return (a.score - b.score) > 0.0f;
    }
};

void quickSortRecursive_141822140(
    SortedTriangle_141822140* pArr,
    int d,
    int h,
    LessST_141822140 cmpLess)
{
    int i, j;
    __declspec(align(16)) SortedTriangle_141822140 str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                SortedTriangle_141822140& a = pArr[i];
                SortedTriangle_141822140& b = pArr[j];
                __declspec(align(16)) SortedTriangle_141822140 t = a;
                a = b;
                b = t;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive_141822140(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace f4m_141822140
