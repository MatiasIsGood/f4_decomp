// src/f4staging/f4blk_1424b0000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x1424bfbe0
namespace f4m_1424bfbe0 {
struct BSNavmeshGrid
{
public:
    unsigned int GetGridIndex(const NiPoint3& aLoc) const;
private:
    unsigned int iGridSize;
    float fColumnSectionLen;
    float fRowSectionLen;
    NiPoint3 GridBoundsMin;
};

// src: PC_PDB_2019 0x1424bfbe0
unsigned int BSNavmeshGrid::GetGridIndex(const NiPoint3& aLoc) const
{
    const float x = (aLoc.x - GridBoundsMin.x) / fColumnSectionLen;
    const float y = (aLoc.y - GridBoundsMin.y) / fRowSectionLen;
    int column = static_cast<int>(floorf(x));
    const int maximum = iGridSize - 1;
    if (column > maximum)
        column = maximum;
    else if (column < 0)
        column = 0;

    int row = static_cast<int>(floorf(y));
    if (row > maximum)
        row = maximum;
    else if (row < 0)
        row = 0;
    return column + iGridSize * row;
}
}   // namespace f4m_1424bfbe0

// @f4 0x1424bfc90
namespace f4m_1424bfc90 {
struct Grid_1424bfc90
{
    int count;
    float cellW;
    float cellH;
    float originX;
    float originY;

    void FUN_1424bfc90(const float* p, int* outY, int* outX) const;
};

void Grid_1424bfc90::FUN_1424bfc90(const float* p, int* outY, int* outX) const
{
    float nx = (p[0] - originX) / cellW;
    float ny = (p[1] - originY) / cellH;
    int x = (int)(float)floor(nx);
    int cx = count - 1;
    if (x <= count - 1)
        cx = x < 0 ? 0 : x;
    *outX = cx;
    int y = (int)(float)floor(ny);
    int last = count - 1;
    if (y > last)
        *outY = last;
    else
        *outY = y < 0 ? 0 : y;
}
}   // namespace f4m_1424bfc90
