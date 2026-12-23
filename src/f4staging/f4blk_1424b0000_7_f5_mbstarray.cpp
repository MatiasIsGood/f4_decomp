// src/f4staging/f4blk_1424b0000_7_f5_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <math.h>
#include <new>

// @f4 0x1424b7020
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1424b7020 {
#define BSTARRAY_SPECIAL_MEMBERS

extern "C" const float DAT_142c48d60;

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    void RemoveAll()
    {
        if (QBuffer())
            size = 0;
    }

    T* AddUninitialized()
    {
        const uint32_t index = BSTArrayBase::AddUninitialized(
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), QAllocSize(), sizeof(T));
        return static_cast<T*>(QBuffer()) + index;
    }
};

struct BSNavmeshTriangle
{
    unsigned short usVertices[3];
    unsigned short usLinks[3];
    char pad0C[12];
};

struct BSNavmeshVertex
{
    NiPoint3 Location;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(data)[index]; }
};

class BSNavmeshGrid
{
public:
    bool IsTriangleInGridCell(unsigned short triangleIndex, unsigned int cellIndex) const;
    unsigned int uiGridSize;
    float fColumnSectionLen;
    float fRowSectionLen;
    NiPoint3 GridBoundsMin;
};

class BSNavmesh
{
public:
    unsigned int GetGridIndicesForTriangle(unsigned short ausTriangleIndex,
                                           BSScrapArray<unsigned int>& arGridCells) const;

private:
    char pad00[0x10];
    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
    char pad40[0x90];
    BSNavmeshGrid MeshGrid;
};

static inline unsigned int ClampGridCoordinate(int coordinate, int lastCell)
{
    if (coordinate > lastCell)
        return lastCell;
    return coordinate < 0 ? 0 : coordinate;
}

// src: PC_PDB_2019 0x1424b7020
unsigned int BSNavmesh::GetGridIndicesForTriangle(unsigned short ausTriangleIndex,
                                                BSScrapArray<unsigned int>& arGridCells) const
{
    const unsigned short* vertexIndex = Triangles[ausTriangleIndex].usVertices;
    arGridCells.RemoveAll();

    unsigned int minRow = UINT32_MAX;
    unsigned int maxRow = 0;
    unsigned int minColumn = UINT32_MAX;
    unsigned int maxColumn = 0;

    const BSNavmeshVertex* vertices = static_cast<const BSNavmeshVertex*>(Vertices.data);
    const BSNavmeshGrid& grid = MeshGrid;
    const float originY = grid.GridBoundsMin.y;
    const float originX = grid.GridBoundsMin.x;
    const float invHeight = DAT_142c48d60 / grid.fRowSectionLen;
    const float invWidth = DAT_142c48d60 / grid.fColumnSectionLen;
    const int lastCell = static_cast<int>(grid.uiGridSize) - 1;

    for (size_t remaining = 3; remaining != 0; --remaining, ++vertexIndex)
    {
        const NiPoint3& location = vertices[*vertexIndex].Location;
        const float relativeX = (location.x - originX) * invWidth;
        const float relativeY = (location.y - originY) * invHeight;
        const unsigned int column = ClampGridCoordinate(static_cast<int>(floorf(relativeX)), lastCell);
        const unsigned int row = ClampGridCoordinate(static_cast<int>(floorf(relativeY)), lastCell);

        maxRow = maxRow > row ? maxRow : row;
        minRow = minRow < row ? minRow : row;
        maxColumn = maxColumn > column ? maxColumn : column;
        minColumn = minColumn < column ? minColumn : column;
    }

    for (unsigned int row = minRow; row < maxRow + 1; ++row)
    {
        for (unsigned int column = minColumn; column < maxColumn + 1; ++column)
        {
            const unsigned int cell = column + row * grid.uiGridSize;
            if (grid.IsTriangleInGridCell(ausTriangleIndex, cell))
            {
                const unsigned int gridSize = grid.uiGridSize;
                new (arGridCells.AddUninitialized()) unsigned int(gridSize * row + column);
            }
        }
    }
    return arGridCells.size;
}
}   // namespace f4m_1424b7020
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
