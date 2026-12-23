// src/f4staging/f4blk_141a80000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a85bb0
namespace f4m_141a85bb0 {
// src: rebuilt from the listing and PDB; algorithm from Havok 2014 SDK Common/Base/Algorithm/Sort/hkSort.inl:91-139 (quickSortRecursive)
struct IndexedLess
{
    const hkVector2f* const& m_v;
    bool operator()(int a, int b) const
    {
        const hkVector2f& va = m_v[a];
        const hkVector2f& vb = m_v[b];
        return va.x < vb.x || (va.x == vb.x && va.y < vb.y);
    }
};
void FUN_141a85bb0(int* pArr, int d, int h, IndexedLess cmpLess)
{
    int i, j;
    int str;
begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];
    do {
        while (cmpLess(pArr[j], str)) { j++; }
        while (cmpLess(str, pArr[i])) { i--; }
        if (i >= j)
        {
            if (i != j)
            {
                int zal;
                int& pi = pArr[i];
                int& pj = pArr[j];
                zal = pi; pi = pj; pj = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);
    if (d < i) { FUN_141a85bb0(pArr, d, i, cmpLess); }
    if (j < h) { d = j; goto begin; }
}
}   // namespace f4m_141a85bb0
