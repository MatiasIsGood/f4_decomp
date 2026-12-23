// src/f4staging/f4blk_1415b0000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1415bcfb0
namespace f4m_1415bcfb0 {
// src: PDB 1.10.155

struct Quad_1415bcfb0 {
    float a;
    float b;
    float score;
};
struct LessQuad_1415bcfb0 {
    __forceinline bool operator()(const Quad_1415bcfb0& a, const Quad_1415bcfb0& b) const {
        return a.score < b.score;
    }
};

void quickSortRecursive_1415bcfb0(Quad_1415bcfb0* pArr, int d, int h, LessQuad_1415bcfb0 cmpLess) {
    int i, j;
    __declspec(align(16)) Quad_1415bcfb0 str;
begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];
    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;
        if (i >= j) {
            if (i != j) {
                Quad_1415bcfb0& a = pArr[i];
                Quad_1415bcfb0& b = pArr[j];
                __declspec(align(16)) Quad_1415bcfb0 t = a;
                a = b;
                b = t;
            }
            i--;
            j++;
        }
    } while (j <= i);
    if (d < i) quickSortRecursive_1415bcfb0(pArr, d, i, cmpLess);
    if (j < h) { d = j; goto begin; }
}
}   // namespace f4m_1415bcfb0
