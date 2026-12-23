// src/f4staging/f4blk_1424b0000_1_f5_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <float.h>
#include <math.h>

// @f4 0x1424b18a0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1424b18a0 {
#define NIPOINT3_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1424b18a0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumerator names, layouts; the grid helpers'
//      bodies as the game's own kept copies of them have them)
// Private stand-ins over include/ BSTArray.h until include/ has these types.

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_NM_DATA = 0x48
};

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(DAT_146a8c9c0);
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

// NiPoint3 is the kit's shared header (with its three-float constructor).

// src: PDB 1.10.155 (bases, operator[], QSize, RemoveFast, MoveItems and their parameters): a fast removal moves the
// last items into the gap instead of shifting the rest
template <class T, class Heap>
class BSTArray : public Heap, public BSTArrayBase
{
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](uint32_t aiIndex) { return QBuffer()[aiIndex]; }
    uint32_t QSize() const { return size; }

    void RemoveFast(uint32_t aiIndex, uint32_t aiHowMany)
    {
        uint32_t remaining = size - aiIndex - aiHowMany;
        uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
        MoveItems(aiIndex, size - moveCount, moveCount);
        size -= aiHowMany;
    }

    void MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
    {
        BSTArrayBase::MoveItems(QBuffer(), aiDestIndex, aiSrcIndex, aiCount, sizeof(T));
    }
};

// src: PDB 1.10.155 (member)
struct BSNavmeshVertex
{
    NiPoint3 Location;
};

// src: PDB 1.10.155 (member; the range this function does not touch is a gap)
struct BSNavmeshTriangle
{
    unsigned short Vertices[3];
    uint8_t unknown006[0x12];
};

// src: PDB 1.10.155 (members, GetGridRowAndColumn, GetTriangleArray and their parameters)
struct BSNavmeshGrid
{
    // the grid cell of a location, each index clamped to the grid
    void GetGridRowAndColumn(const NiPoint3& aLoc, unsigned int* apRetRow, unsigned int* apRetCol) const
    {
        float fColumn = (aLoc.x - GridBoundsMin.x) / fColumnSectionLen;
        float fRow = (aLoc.y - GridBoundsMin.y) / fRowSectionLen;
        int iColumn = static_cast<int>(floorf(fColumn));
        unsigned int uiLast = iGridSize - 1;
        *apRetCol = iColumn > static_cast<int>(uiLast) ? uiLast : (iColumn < 0 ? 0 : iColumn);
        int iRow = static_cast<int>(floorf(fRow));
        uiLast = iGridSize - 1;
        *apRetRow = iRow > static_cast<int>(uiLast) ? uiLast : (iRow < 0 ? 0 : iRow);
    }

    BSTArray<unsigned short, BSTArrayHeapAllocator>* GetTriangleArray(unsigned int aiColumn, unsigned int aiRow)
    {
        return &GridData[iGridSize * aiRow + aiColumn];
    }

    unsigned int iGridSize;
    float fColumnSectionLen;
    float fRowSectionLen;
    NiPoint3 GridBoundsMin;
    NiPoint3 GridBoundsMax;
    BSTArray<unsigned short, BSTArrayHeapAllocator>* GridData;
};

// src: PDB 1.10.155 (members, RemoveTrianglesFromGrid); the ranges this function does not touch are gaps
class BSNavmesh
{
public:
    virtual ~BSNavmesh();

    bool RemoveTrianglesFromGrid(unsigned short ausFirstTriangleIndex, unsigned short ausLastTriangleIndex);

    uint8_t unknown008[0x8];
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
    uint8_t unknown040[0x90];
    BSNavmeshGrid MeshGrid;
};

// Takes the triangles from ausFirstTriangleIndex to ausLastTriangleIndex out of every grid cell their bounds cover.
bool BSNavmesh::RemoveTrianglesFromGrid(unsigned short ausFirstTriangleIndex, unsigned short ausLastTriangleIndex)
{
    AutoMemContext memContext(MC_NM_DATA, false, __FILE__, __LINE__);

    for (unsigned short usTriangle = ausFirstTriangleIndex; usTriangle <= ausLastTriangleIndex; ++usTriangle)
    {
        NiPoint3 kMin(FLT_MAX, FLT_MAX, FLT_MAX);
        NiPoint3 kMax(-FLT_MAX, -FLT_MAX, -FLT_MAX);
        const BSNavmeshTriangle& kTriangle = Triangles[usTriangle];
        for (int iVertex = 0; iVertex < 3; ++iVertex)
        {
            const NiPoint3& kLocation = Vertices[kTriangle.Vertices[iVertex]].Location;
            if (kLocation.x < kMin.x)
                kMin.x = kLocation.x;
            if (kLocation.x > kMax.x)
                kMax.x = kLocation.x;
            if (kLocation.y < kMin.y)
                kMin.y = kLocation.y;
            if (kLocation.y > kMax.y)
                kMax.y = kLocation.y;
        }

        unsigned int uiFirstRow;
        unsigned int uiFirstColumn;
        unsigned int uiLastRow;
        unsigned int uiLastColumn;
        MeshGrid.GetGridRowAndColumn(kMin, &uiFirstRow, &uiFirstColumn);
        MeshGrid.GetGridRowAndColumn(kMax, &uiLastRow, &uiLastColumn);

        for (unsigned int uiRow = uiFirstRow; uiRow <= uiLastRow; ++uiRow)
        {
            for (unsigned int uiColumn = uiFirstColumn; uiColumn <= uiLastColumn; ++uiColumn)
            {
                BSTArray<unsigned short, BSTArrayHeapAllocator>* ptriangles = MeshGrid.GetTriangleArray(uiColumn, uiRow);
                uint32_t found = 0xFFFFFFFF;
                uint32_t uiSize = ptriangles->QSize(); // Q14: the cell triangle count, kept for the bytes (the PDB lists no such local; reading QSize() in the loop condition, or a break loop, makes the target DIFFER)
                for (uint32_t index = 0; index < uiSize && found == 0xFFFFFFFF; ++index)
                {
                    if ((*ptriangles)[index] == usTriangle)
                        found = index;
                }
                if (found != 0xFFFFFFFF)
                    ptriangles->RemoveFast(found, 1);
            }
        }
    }

    return true;
}
}   // namespace f4m_1424b18a0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
