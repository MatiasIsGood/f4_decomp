// src/f4staging/f4blk_1424b0000_0_f5_mbstarray-nipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <float.h>
#include <math.h>
#include <new>

// @f4 0x1424b09f0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1424b09f0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiPoint2 {
public:
    NiPoint2() {}
    NiPoint2(float afX, float afY) : x(afX), y(afY) {}

    float x;
    float y;
};

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T &operator[](uint32_t auiIndex) const { return static_cast<T *>(this->data)[auiIndex]; }
    uint32_t AddUninitialized() {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, this->capacity, sizeof(T));
    }
    void Add(const T &arItem) {
        const uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff)
            new (&(*this)[uiIndex]) T(arItem);
    }
};

struct BSNavmeshVertex {
    NiPoint3 Location;
};

struct BSNavmeshTriangle {
    unsigned short Vertices[3];
    unsigned short Triangles[3];
    float fHeight;
    unsigned int TriangleFlags;
    unsigned char ucTraversalFlags;
};

class BSNavmeshGrid {
public:
    void Clear();
    void SetBoundingExtents(const NiPoint3 &aMin, const NiPoint3 &aMax, unsigned int aiNumTriangles);
    NiPoint3 GetGridPosition(unsigned int aiColumn, unsigned int aiRow);
    BSTArray<unsigned short> &GetCell(unsigned int aiColumn, unsigned int aiRow) { return pGridData[GridSize * aiRow + aiColumn]; }

    unsigned int GridSize;
    float fColumnSectionLen;
    float fRowSectionLen;
    NiPoint3 GridBoundsMin;
    NiPoint3 GridBoundsMax;
    BSTArray<unsigned short> *pGridData;
};

struct FindTriangleForLocationFilter {
    virtual ~FindTriangleForLocationFilter() {}
    virtual bool Accept(unsigned short asTriangle, float afDelta);
};

struct FindTriangleForLocationFilterCheckDeltaZ : FindTriangleForLocationFilter {
    FindTriangleForLocationFilterCheckDeltaZ(float afMaxDeltaZ) : fBestDeltaZ(FLT_MAX), fMaxDeltaZ(afMaxDeltaZ) {}
    virtual bool Accept(unsigned short asTriangle, float afDelta);

    float fBestDeltaZ;
    float fMaxDeltaZ;
};

class BSNavmeshMath {
public:
    static bool Find2DIntersection(const NiPoint2 &aSegment1Start, const NiPoint2 &aSegment1End, const NiPoint2 &aSegment2Start, const NiPoint2 &aSegment2End);
};

// the thread's memory context (a thread-local the shared map does not name)
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContextScope {
    unsigned uiPrevious;
    MemoryContextScope(unsigned auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
};

class BSIntrusiveRefCounted {
public:
    long iRefCount;
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    bool ComputeLogicalBounds(NiPoint3 &arRetMin, NiPoint3 &arRetMax);
    bool IsPointInsideTriangle(unsigned short asTriangleIndex, const NiPoint3 &arLocation, FindTriangleForLocationFilter &arFilter, float &arfRetZDiff) const;
    void CreateGrid();

    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
    char navmeshState40[0xd0 - 0x40];
    BSNavmeshGrid MeshGrid;
};

// src: PC_PDB_2019 0x1424b09f0
void BSNavmesh::CreateGrid() {
    MemoryContextScope context(0x48);
    unsigned int uiTriangleCount = Triangles.size;
    MeshGrid.Clear();
    if (uiTriangleCount == 0)
        return;
    NiPoint3 tempMax;
    NiPoint3 tempMin;
    if (!ComputeLogicalBounds(tempMin, tempMax))
        return;
    MeshGrid.SetBoundingExtents(tempMin, tempMax, uiTriangleCount);
    const float fColumnLen = MeshGrid.fColumnSectionLen;
    const float fRowLen = MeshGrid.fRowSectionLen;
    unsigned int uiGridSize = MeshGrid.GridSize;
    for (unsigned int uiTriangle = 0; uiTriangle < uiTriangleCount; ++uiTriangle) {
        const BSNavmeshTriangle &rTriangle = Triangles[(unsigned short)uiTriangle];
        unsigned int vertCell[3][2];
        NiPoint3 verts[3];
        float fMinY = FLT_MAX;
        float fMinX = FLT_MAX;
        float fMaxY = -FLT_MAX;
        float fMaxX = -FLT_MAX;
        for (int i = 0; i < 3; ++i) {
            NiPoint3 vertex = Vertices[rTriangle.Vertices[i]].Location;
            verts[i] = vertex;
            if (verts[i].x < fMinX)
                fMinX = verts[i].x;
            if (verts[i].x > fMaxX)
                fMaxX = verts[i].x;
            if (verts[i].y < fMinY)
                fMinY = verts[i].y;
            if (verts[i].y > fMaxY)
                fMaxY = verts[i].y;
            vertCell[i][0] = (unsigned int)floorf((verts[i].x - tempMin.x) / fColumnLen);
            vertCell[i][1] = (unsigned int)floorf((verts[i].y - tempMin.y) / fRowLen);
            if (vertCell[i][0] >= uiGridSize)
                vertCell[i][0] = uiGridSize - 1;
            if (vertCell[i][1] >= uiGridSize)
                vertCell[i][1] = uiGridSize - 1;
        }
        unsigned int uiMaxColumn = vertCell[0][0];
        unsigned int uiMinColumn = vertCell[0][0];
        unsigned int uiMaxRow = vertCell[0][1];
        unsigned int uiMinRow = vertCell[0][1];
        for (int i = 1; i < 3; ++i) {
            if (vertCell[i][0] < uiMinColumn)
                uiMinColumn = vertCell[i][0];
            if (vertCell[i][0] > uiMaxColumn)
                uiMaxColumn = vertCell[i][0];
            if (vertCell[i][1] < uiMinRow)
                uiMinRow = vertCell[i][1];
            if (vertCell[i][1] > uiMaxRow)
                uiMaxRow = vertCell[i][1];
        }
        if (uiMinColumn == uiMaxColumn && uiMinRow == uiMaxRow) {
            MeshGrid.GetCell(uiMinColumn, uiMinRow).Add((unsigned short)uiTriangle);
        } else {
            for (unsigned int uiColumn = uiMinColumn; uiColumn <= uiMaxColumn; ++uiColumn) {
                for (unsigned int uiRow = uiMinRow; uiRow <= uiMaxRow; ++uiRow) {
                    if ((vertCell[0][0] == uiColumn && vertCell[0][1] == uiRow) || (vertCell[1][0] == uiColumn && vertCell[1][1] == uiRow) ||
                        (vertCell[2][0] == uiColumn && vertCell[2][1] == uiRow)) {
                        MeshGrid.GetCell(uiColumn, uiRow).Add((unsigned short)uiTriangle);
                        continue;
                    }
                    NiPoint3 topLeft;
                    NiPoint3 bottomRight;
                    NiPoint3 bottomLeft;
                    NiPoint3 topRight;
                    bottomLeft = MeshGrid.GetGridPosition(uiColumn, uiRow);
                    bottomRight = MeshGrid.GetGridPosition(uiColumn + 1, uiRow);
                    topLeft = MeshGrid.GetGridPosition(uiColumn, uiRow + 1);
                    topRight = MeshGrid.GetGridPosition(uiColumn + 1, uiRow + 1);
                    // the second vertex is tested against the third vertex's y, as the game does
                    if ((verts[0].x <= topRight.x && verts[0].y <= topRight.y && verts[0].x >= bottomLeft.x && verts[0].y >= bottomLeft.y) ||
                        (verts[1].x <= topRight.x && verts[1].y <= topRight.y && verts[1].x >= bottomLeft.x && verts[2].y >= bottomLeft.y) ||
                        (verts[2].x <= topRight.x && verts[2].y <= topRight.y && verts[2].x >= bottomLeft.x && verts[2].y >= bottomLeft.y)) {
                        MeshGrid.GetCell(uiColumn, uiRow).Add((unsigned short)uiTriangle);
                        continue;
                    }
                    FindTriangleForLocationFilterCheckDeltaZ filter(64.0f);
                    float fdontCare;
                    if (IsPointInsideTriangle((unsigned short)uiTriangle, bottomLeft, filter, fdontCare) ||
                        IsPointInsideTriangle((unsigned short)uiTriangle, bottomRight, filter, fdontCare) ||
                        IsPointInsideTriangle((unsigned short)uiTriangle, topLeft, filter, fdontCare) ||
                        IsPointInsideTriangle((unsigned short)uiTriangle, topRight, filter, fdontCare)) {
                        MeshGrid.GetCell(uiColumn, uiRow).Add((unsigned short)uiTriangle);
                        continue;
                    }
                    bool bIntersects = false;
                    for (unsigned int uiCellEdge = 0; uiCellEdge < 4 && !bIntersects; ++uiCellEdge) {
                        NiPoint3 cellEdge0;
                        NiPoint3 cellEdge1;
                        switch (uiCellEdge) {
                        case 0:
                            cellEdge0 = bottomLeft;
                            cellEdge1 = bottomRight;
                            break;
                        case 1:
                            cellEdge0 = bottomRight;
                            cellEdge1 = topRight;
                            break;
                        case 2:
                            cellEdge0 = topRight;
                            cellEdge1 = topLeft;
                            break;
                        case 3:
                            cellEdge0 = topLeft;
                            cellEdge1 = bottomLeft;
                            break;
                        }
                        for (int iTriEdge = 0; iTriEdge < 3; ++iTriEdge) {
                            NiPoint3 triEdge0;
                            NiPoint3 triEdge1;
                            switch (iTriEdge) {
                            case 0:
                                triEdge0 = verts[0];
                                triEdge1 = verts[1];
                                break;
                            case 1:
                                triEdge0 = verts[1];
                                triEdge1 = verts[2];
                                break;
                            case 2:
                                triEdge0 = verts[2];
                                triEdge1 = verts[0];
                                break;
                            }
                            if (BSNavmeshMath::Find2DIntersection(NiPoint2(cellEdge0.x, cellEdge0.y), NiPoint2(cellEdge1.x, cellEdge1.y),
                                    NiPoint2(triEdge0.x, triEdge0.y), NiPoint2(triEdge1.x, triEdge1.y))) {
                                bIntersects = true;
                                break;
                            }
                        }
                    }
                    if (bIntersects)
                        MeshGrid.GetCell(uiColumn, uiRow).Add((unsigned short)uiTriangle);
                }
            }
        }
    }
}
}   // namespace f4m_1424b09f0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
