// src/f4staging/f4blk_142500000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <BSTArray.h>
#include <math.h>

// @f4 0x14250c420
namespace f4m_14250c420 {
// src: PC_PDB_2019 0x14250c420
// BSPathfinding/BSNavmeshGrid.cpp

template <class T, class Alloc>
class BSTArray
{
public:
    Alloc    m_allocator;   // +0x00
    uint32_t m_size;        // +0x10
    char     m_pad0[4];
};

struct BSNavmeshGrid
{
    void GetTriangleData(const NiPoint3& aLoc, BSTArray<unsigned short, BSTArrayHeapAllocator> const*& apArray) const;

    unsigned int  iGridSize;          // +0x00
    float         fColumnSectionLen;  // +0x04
    float         fRowSectionLen;     // +0x08
    NiPoint3      GridBoundsMin;      // +0x0c
    NiPoint3      GridBoundsMax;      // +0x18
    BSTArray<unsigned short, BSTArrayHeapAllocator>* GridData;  // +0x28
};

void BSNavmeshGrid::GetTriangleData(const NiPoint3& aLoc, BSTArray<unsigned short, BSTArrayHeapAllocator> const*& apArray) const
{
    if (aLoc.x < GridBoundsMin.x || aLoc.x > GridBoundsMax.x ||
        aLoc.y < GridBoundsMin.y || aLoc.y > GridBoundsMax.y)
    {
        apArray = 0;
        return;
    }

    unsigned int iColumn = (unsigned int)floorf((aLoc.x - GridBoundsMin.x) / fColumnSectionLen);
    unsigned int iRow = (unsigned int)floorf((aLoc.y - GridBoundsMin.y) / fRowSectionLen);

    if (iColumn >= iGridSize)
        iColumn = iGridSize - 1;

    if (iRow >= iGridSize)
        iRow = iGridSize - 1;

    apArray = &GridData[iRow * iGridSize + iColumn];
}
}   // namespace f4m_14250c420
