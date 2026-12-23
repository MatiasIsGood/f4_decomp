// src/f4staging/f4blk_141bd0000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141bdab20
namespace f4m_141bdab20 {
// Back-to-front depth sort of the accumulated geometry list.
//
// The geometry pointers live in m_ppkItems and their view-space sort values in
// m_pfDepths; both arrays are kept in lockstep. This is Hoare partitioning with a
// median-of-three pivot: the scans move `high` down while it is still greater than
// the pivot and `low` up while it is still smaller, then the two elements swap.
// When the scans meet, the left part is sorted recursively and the right part is
// handled by looping, so only one of the two halves costs a stack frame. A split
// that lands on `r` itself would recurse on the whole range, so that case only
// shrinks `r` instead.

class BSGeometry;

class NiBackToFrontAccumulator
{
public:
    char m_pad0[0x38];
    BSGeometry** m_ppkItems;   // +0x38: geometry pointers, index-parallel to the depths
    float* m_pfDepths;         // +0x40: sort values, indexed by depth

protected:
    void SortObjectsByDepth(int l, int r);
};

// src: PC_PDB_2019 0x141bdab20
void NiBackToFrontAccumulator::SortObjectsByDepth(int l, int r)
{
    while (r > l)
    {
        int low = l - 1;
        int high = r + 1;
        int mid = (r + l) >> 1;

        // Median of the first, middle and last sort value.
        float fPivot;
        if (m_pfDepths[l] < m_pfDepths[mid])
        {
            if (m_pfDepths[mid] < m_pfDepths[r])
                fPivot = m_pfDepths[mid];
            else if (m_pfDepths[l] < m_pfDepths[r])
                fPivot = m_pfDepths[r];
            else
                fPivot = m_pfDepths[l];
        }
        else
        {
            if (m_pfDepths[l] < m_pfDepths[r])
                fPivot = m_pfDepths[l];
            else if (m_pfDepths[mid] < m_pfDepths[r])
                fPivot = m_pfDepths[r];
            else
                fPivot = m_pfDepths[mid];
        }

        for (;;)
        {
            // Walk down past everything that belongs on the right of the pivot.
            do
            {
                --high;
            } while (fPivot < m_pfDepths[high]);

            // Walk up past everything that belongs on the left of it.
            do
            {
                ++low;
            } while (fPivot > m_pfDepths[low]);

            if (low >= high)
                break;

            BSGeometry* pkItem = m_ppkItems[low];
            m_ppkItems[low] = m_ppkItems[high];
            m_ppkItems[high] = pkItem;

            float fTempDepth = m_pfDepths[low];
            m_pfDepths[low] = m_pfDepths[high];
            m_pfDepths[high] = fTempDepth;
        }

        if (high == r)
        {
            r = high - 1;
        }
        else
        {
            SortObjectsByDepth(l, high);
            l = high + 1;
        }
    }
}
}   // namespace f4m_141bdab20
