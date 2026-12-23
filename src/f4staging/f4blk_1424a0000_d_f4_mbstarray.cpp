// src/f4staging/f4blk_1424a0000_d_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Setting.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include <new>

// @f4 0x1424ad210
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1424ad210 {
#define BSTARRAY_SPECIAL_MEMBERS

// Sets the thread's memory context for as long as it lives.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }
};

// src: PC_PDB_2019 (BSNavmeshTriangle, 0x18 bytes: vertices, neighbouring triangles per edge, edge flags at 0x10)
struct BSNavmeshTriangle
{
    unsigned short usVertices[3];     // 0x00
    unsigned short usTriangles[3];    // 0x06 (on an edge with extra info: the index of that info)
    char cData0C[4];
    unsigned int uiEdgeFlags;         // 0x10 (bits 0-2: the edge has extra info)
    char cData14[4];

    bool HasEdgeExtraInfo(int aiEdge) const { return (uiEdgeFlags & (1 << aiEdge)) != 0; }
    void SetEdgeExtraInfo(int aiEdge) { uiEdgeFlags |= 1 << aiEdge; }
    void ClearEdgeExtraInfo(int aiEdge) { uiEdgeFlags &= ~(1 << aiEdge); }
};

// src: PC_PDB_2019 (BSNavmeshEdgeExtraInfo, 12 bytes)
struct BSNavmeshEdgeExtraInfo
{
    int iType;                    // 0x00
    unsigned int uiPortalFormID;  // 0x04
    unsigned short usTriangle;    // 0x08
};

struct BSNavmeshVertex;

// src: PC_PDB_2019 (BSNavmesh: Vertices 0x10, Triangles 0x28, ExtraEdgeInfo 0x40)
class BSNavmesh
{
public:
    void DeleteExtraEdgeInfo(unsigned short aiExtraInfo);

    char cData00[0x10];
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;                 // 0x10
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;              // 0x28
    BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> ExtraEdgeInfo;     // 0x40
};

// Removes one extra edge info: the last one moves into its place, and the triangle edges are relinked.
// src: PC_PDB_2019 0x1424ad210
void BSNavmesh::DeleteExtraEdgeInfo(unsigned short aiExtraInfo)
{
    ScopedMemoryContext kContext(0x48);
    ExtraEdgeInfo.RemoveFast(aiExtraInfo, 1);
    const unsigned int uiCount = Triangles.size;
    for (unsigned int uiTriangle = 0; uiTriangle < uiCount; ++uiTriangle)
    {
        if (Triangles[uiTriangle].uiEdgeFlags & 7)
        {
            for (int iEdge = 0; iEdge < 3; ++iEdge)
            {
                if (Triangles[uiTriangle].HasEdgeExtraInfo(iEdge))
                {
                    const unsigned short usInfo = Triangles[uiTriangle].usTriangles[iEdge];
                    if (usInfo == aiExtraInfo)
                    {
                        BSNavmeshTriangle& rTriangle = Triangles[uiTriangle];
                        rTriangle.ClearEdgeExtraInfo(iEdge);
                        rTriangle.usTriangles[iEdge] = 0xffff;
                    }
                    else if (usInfo == ExtraEdgeInfo.size)
                    {
                        BSNavmeshTriangle& rTriangle = Triangles[uiTriangle];
                        rTriangle.SetEdgeExtraInfo(iEdge);
                        rTriangle.usTriangles[iEdge] = aiExtraInfo;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1424ad210
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424ad820
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1424ad820 {
#define BSTARRAY_SPECIAL_MEMBERS

extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned category) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = category; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

template <class T> class MeshArray : public BSTArray<T, BSTArrayHeapAllocator> {
  public:
    T &operator[](unsigned index) const { return static_cast<T *>(data)[index]; }
    T *GetAt(unsigned index) const { return index < size ? &(*this)[index] : 0; }
    unsigned Add(const T &arItem) {
        unsigned uiAllocSize = capacity;
        unsigned uiIndex =
            AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), uiAllocSize, sizeof(T));
        if (uiIndex != 0xffffffff)
            new (static_cast<T *>(data) + uiIndex) T(arItem);
        return uiIndex;
    }
};

struct BSNavmeshTriangle {
    unsigned short Vertices[3];
    unsigned short Triangles[3];
    float fHeight;
    unsigned TriangleFlags;
    unsigned char ucTraversalFlags;

    unsigned short GetVertex(unsigned auiIndex) const { return Vertices[auiIndex]; }
    void SetVertices(const unsigned short *apVertices) {
        Vertices[0] = apVertices[0];
        Vertices[1] = apVertices[1];
        Vertices[2] = apVertices[2];
    }
    bool IsPortal(int aiEdge) const { return (TriangleFlags & (1 << aiEdge)) != 0; }
    void ClearEdge(int aiEdge) {
        TriangleFlags &= ~(1 << aiEdge);
        Triangles[aiEdge] = 0xffff;
    }
    void SetTriangle(unsigned auiEdge, unsigned short ausTriangle) {
        ClearEdge(auiEdge);
        Triangles[auiEdge] = ausTriangle;
    }
    void SetPortal(int aiEdge, unsigned short ausPortal) {
        TriangleFlags |= 1 << aiEdge;
        Triangles[aiEdge] = ausPortal;
    }
};
struct BSNavmeshVertex;

class BSNavmesh;
struct BSNavmeshTriangleEdgePortal {
    unsigned otherMeshID;
    unsigned short triangle;
    unsigned char edgeIndex;
};
struct BSNavmeshEdgeExtraInfo {
    unsigned type;
    BSNavmeshTriangleEdgePortal portal;
};
class BSNavmeshInfo {
  public:
    bool GetNavMesh(BSNavmesh *&aReturnNavMeshPtr) const;
};
struct BSNavmeshInfoMap {
    virtual ~BSNavmeshInfoMap();
    virtual BSNavmeshInfo *GetNavMeshInfoFixID(unsigned id) = 0;
    virtual BSNavmeshInfo *GetNavmeshInfo(unsigned id) = 0;
};
extern BSNavmeshInfoMap *DAT_145a05f90;

struct BSNavmeshTriangleLocation {
    BSNavmesh *mesh;
    unsigned short triangle;
};
struct BSNavmeshEdgeLocation {
    BSNavmeshTriangleLocation location;
    int index;
};

class BSNavmesh : public BSIntrusiveRefCounted {
  public:
    virtual ~BSNavmesh();
    MeshArray<BSNavmeshVertex> Vertices;
    MeshArray<BSNavmeshTriangle> Triangles;

    MeshArray<BSNavmeshEdgeExtraInfo> ExtraEdgeInfo;

    void ResolvePortal(unsigned short aOriginalTriIndex, int aOriginalEdgeIndex,
                       unsigned short &arOUTRemappedTriIndex, int &arOUTRemappedEdgeIndex) const;
    const BSNavmeshEdgeExtraInfo *GetEdgeExtraInfo(unsigned short index, int edge) const {
        if (static_cast<unsigned>(edge) > 2 || !Triangles[index].IsPortal(edge))
            return 0;
        return ExtraEdgeInfo.GetAt(Triangles[index].Triangles[edge]);
    }
    void CloneTriangleSettings(unsigned short aSourceTriIndex, unsigned short aDestTriIndex);
    void SetPortalSwap(unsigned short aOriginalTriIndex, int aOriginalEdgeIndex, unsigned short aNewTriIndex,
                       int aNewEdgeIndex);
    unsigned AddTriangle(const BSNavmeshTriangle &arTriangle) {
        MemoryContext context(0x48);
        return Triangles.Add(arTriangle);
    }
    void SetAdjacentTriangle(const BSNavmeshEdgeLocation &arEdge, unsigned short ausTriangle) {
        if (arEdge.location.triangle != 0xffff && arEdge.index != -1)
            Triangles[arEdge.location.triangle].SetTriangle(arEdge.index, ausTriangle);
    }
    BSNavmeshTriangle &GetTriangle(unsigned short index) { return Triangles[index]; }
    int BreakTriangleOnEdge(unsigned short ausTriIndex, int aiSplitEdgeIndex, unsigned short ausCutVertIndex);
};

// GetMatchingEdge receives the mesh first and writes all three results by reference.
// @f4-second-body 0x1424af190
bool FUN_1424af190(BSNavmesh *self, unsigned short ausTriangleIndex, int aiEdgeIndex,
                   BSNavmesh *&arpReturnNavMesh, unsigned short &arOtherTriangleIndex, int &arOtherEdgeIndex) {
    bool found = false;
    const BSNavmeshTriangle *triangle =
        ausTriangleIndex < self->Triangles.size ? &self->Triangles[ausTriangleIndex] : 0;
    if (triangle && triangle->Triangles[aiEdgeIndex] != 0xffff) {
        if (triangle->IsPortal(aiEdgeIndex)) {
            const BSNavmeshEdgeExtraInfo *info = self->GetEdgeExtraInfo(ausTriangleIndex, aiEdgeIndex);
            if (info && info->portal.otherMeshID) {
                BSNavmeshInfo *other = DAT_145a05f90->GetNavmeshInfo(info->portal.otherMeshID);
                BSNavmesh *potherMesh;
                if (other && other->GetNavMesh(potherMesh)) {
                    unsigned short otherTriangleIndex = 0xffff;
                    int otherEdgeIndex = -1;
                    potherMesh->ResolvePortal(info->portal.triangle, info->portal.edgeIndex, otherTriangleIndex,
                                              otherEdgeIndex);
                    if (otherTriangleIndex != 0xffff) {
                        if (otherTriangleIndex < potherMesh->Triangles.size &&
                            static_cast<unsigned>(otherEdgeIndex) <= 2) {
                            arpReturnNavMesh = potherMesh;
                            arOtherTriangleIndex = otherTriangleIndex;
                            arOtherEdgeIndex = otherEdgeIndex;
                            found = true;
                        }
                    } else {
                        arpReturnNavMesh = self;
                        arOtherTriangleIndex = otherTriangleIndex;
                    }
                }
            }
        } else {
            arpReturnNavMesh = self;
            arOtherTriangleIndex = triangle->Triangles[static_cast<unsigned>(aiEdgeIndex)];
            if (arOtherTriangleIndex < self->Triangles.size) {
                const BSNavmeshTriangle &other = self->Triangles[arOtherTriangleIndex];
                for (int edge = 0; edge < 3 && !found; ++edge) {
                    if (!other.IsPortal(edge) && other.Triangles[edge] == ausTriangleIndex) {
                        arOtherEdgeIndex = edge;
                        found = true;
                    }
                }
            }
        }
    }
    return found;
}

// src: PC_PDB_2019 0x1424ad820
int BSNavmesh::BreakTriangleOnEdge(unsigned short ausTriIndex, int aiSplitEdgeIndex,
                                   unsigned short ausCutVertIndex) {
    BSNavmeshTriangle &rOldTri = GetTriangle(ausTriIndex);
    unsigned short usVert0 = rOldTri.GetVertex(aiSplitEdgeIndex);
    unsigned short usVert1 = rOldTri.GetVertex((aiSplitEdgeIndex + 1) % 3);
    unsigned short usVert2 = rOldTri.GetVertex((aiSplitEdgeIndex + 2) % 3);

    BSNavmeshEdgeLocation adjTriEdges[3] = {{{this, 0xffff}, -1}, {{this, 0xffff}, -1}, {{this, 0xffff}, -1}};
    for (int i = 0; i < 3; ++i) {
        if (!rOldTri.IsPortal(i))
            FUN_1424af190(this, ausTriIndex, i, adjTriEdges[i].location.mesh, adjTriEdges[i].location.triangle,
                          adjTriEdges[i].index);
    }

    const unsigned uiEdge1 = (aiSplitEdgeIndex + 1) % 3;
    const unsigned uiEdge2 = (aiSplitEdgeIndex + 2) % 3;
    unsigned short usNewTri = static_cast<unsigned short>(Triangles.size);

    unsigned short ustri0Verts[3] = {0xffff, 0xffff, 0xffff};
    ustri0Verts[aiSplitEdgeIndex] = usVert0;
    ustri0Verts[uiEdge1] = ausCutVertIndex;
    ustri0Verts[uiEdge2] = usVert2;
    BSNavmeshTriangle tri0;
    tri0.SetVertices(ustri0Verts);
    tri0.SetTriangle(aiSplitEdgeIndex, 0xffff);
    tri0.SetTriangle(uiEdge1, static_cast<unsigned short>(usNewTri + 1));
    tri0.SetTriangle(uiEdge2, adjTriEdges[uiEdge2].location.triangle);

    unsigned short ustri1Verts[3];
    ustri1Verts[aiSplitEdgeIndex] = ausCutVertIndex;
    ustri1Verts[uiEdge1] = usVert1;
    ustri1Verts[uiEdge2] = usVert2;
    BSNavmeshTriangle tri1;
    tri1.SetVertices(ustri1Verts);
    tri1.SetTriangle(aiSplitEdgeIndex, 0xffff);
    tri1.SetTriangle(uiEdge1, adjTriEdges[uiEdge1].location.triangle);
    tri1.SetTriangle(uiEdge2, usNewTri);

    rOldTri.TriangleFlags |= 0x20;

    unsigned short uiTri0 = static_cast<unsigned short>(AddTriangle(tri0));
    unsigned short uiTri1 = static_cast<unsigned short>(AddTriangle(tri1));
    CloneTriangleSettings(ausTriIndex, uiTri0);
    CloneTriangleSettings(ausTriIndex, uiTri1);

    // Appending can move the triangle array. Reacquire all three references.
    BSNavmeshTriangle &rTri = GetTriangle(ausTriIndex);
    BSNavmeshTriangle &rTri0 = Triangles[uiTri0];
    BSNavmeshTriangle &rTri1 = Triangles[uiTri1];

    if (!rTri.IsPortal(aiSplitEdgeIndex))
        SetAdjacentTriangle(adjTriEdges[aiSplitEdgeIndex], 0xffff);
    else
        SetPortalSwap(ausTriIndex, aiSplitEdgeIndex, 0xffff, 0);

    if (!rTri.IsPortal(uiEdge1)) {
        SetAdjacentTriangle(adjTriEdges[uiEdge1], uiTri1);
    } else {
        SetPortalSwap(ausTriIndex, uiEdge1, uiTri1, uiEdge1);
        rTri1.SetPortal(uiEdge1, rTri.Triangles[static_cast<int>(uiEdge1)]);
    }

    if (!rTri.IsPortal(uiEdge2)) {
        SetAdjacentTriangle(adjTriEdges[uiEdge2], uiTri0);
    } else {
        SetPortalSwap(ausTriIndex, uiEdge2, uiTri0, uiEdge2);
        rTri0.SetPortal(uiEdge2, rTri.Triangles[static_cast<int>(uiEdge2)]);
    }
    return 2;
}
}   // namespace f4m_1424ad820
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
