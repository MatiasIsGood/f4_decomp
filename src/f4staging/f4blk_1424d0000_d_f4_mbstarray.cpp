// src/f4staging/f4blk_1424d0000_d_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x1424dd060
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1424dd060 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PC_PDB_2019 (BSNavmeshTriangle, 0x18 bytes: vertices, neighbouring triangles per edge, flags at 0x10)
struct BSNavmeshTriangle
{
    unsigned short usVertices[3];     // 0x00
    unsigned short usTriangles[3];    // 0x06 (0xffff: an open edge)
    char cData0C[4];
    unsigned int uiEdgeFlags;         // 0x10 (bits 0-2: the edge is a portal)
    char cData14[4];
};

// src: PC_PDB_2019 (BSNavmesh: Triangles at 0x28)
class BSNavmesh
{
public:
    int BreakTriangleOnEdge(unsigned short ausTriangle, int aiEdge, unsigned short ausVertex);

    unsigned short GetTriangleCount() const { return static_cast<unsigned short>(Triangles.size); }

    char cData00[0x28];
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;   // 0x28
};

// src: PC_PDB_2019 (BSFastNavmeshEdgeHandle: the navmesh, the triangle, the edge)
struct BSFastNavmeshEdgeHandle
{
    BSFastNavmeshEdgeHandle(BSNavmesh* apNavmesh, unsigned short ausTriangle, int aiEdge)
        : pNavmesh(apNavmesh), usTriangle(ausTriangle), iEdge(aiEdge)
    {
    }

    BSNavmesh* pNavmesh;          // 0x00
    unsigned short usTriangle;    // 0x08
    char cPad0A[6];
    int iEdge;                    // 0x10
    char cPad14[4];
};

namespace DynamicNavmesh
{
    // src: PC_PDB_2019 (DynamicNavmesh::BuildThread)
    class BuildThread
    {
    private:
        void BreakEdgeAndUpdateOpenEdgeList(BSNavmesh* apNavmesh, int aOpenEdgeArrayIndex, unsigned short aVertIndex, BSScrapArray<BSFastNavmeshEdgeHandle>& arOpenEdgesA);
    };

    // Breaks the triangle on an open edge at a new vertex, then lists the open edges of the two triangles that adds.
    // src: PC_PDB_2019 0x1424dd060
    void BuildThread::BreakEdgeAndUpdateOpenEdgeList(BSNavmesh* apNavmesh, int aOpenEdgeArrayIndex, unsigned short aVertIndex, BSScrapArray<BSFastNavmeshEdgeHandle>& arOpenEdgesA)
    {
        const BSFastNavmeshEdgeHandle& rEdge = arOpenEdgesA[aOpenEdgeArrayIndex];
        apNavmesh->BreakTriangleOnEdge(rEdge.usTriangle, rEdge.iEdge, aVertIndex);
        const int iCount = apNavmesh->GetTriangleCount();
        for (unsigned short usTriangle = static_cast<unsigned short>(iCount - 2); usTriangle < iCount; ++usTriangle)
        {
            const BSNavmeshTriangle& rTriangle = apNavmesh->Triangles[usTriangle];
            for (int iSide = 0; iSide < 3; ++iSide)
            {
                if (!(rTriangle.uiEdgeFlags & (1 << iSide)) && rTriangle.usTriangles[iSide] == 0xffff)
                {
                    const uint32_t uiCapacity = arOpenEdgesA.capacity;
                    const uint32_t uiIndex = arOpenEdgesA.AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&arOpenEdgesA), uiCapacity, sizeof(BSFastNavmeshEdgeHandle));
                    new (&arOpenEdgesA[uiIndex]) BSFastNavmeshEdgeHandle(apNavmesh, usTriangle, iSide);
                }
            }
        }
    }
}
}   // namespace f4m_1424dd060
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
