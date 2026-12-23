// src/f4staging/f4blk_142550000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint3.h"

// @f4 0x14255d620
namespace f4m_14255d620 {
typedef unsigned short TriangleIndex;
const TriangleIndex invalidTriangle = 0xffff;
struct BSNavmeshTriangle {
    TriangleIndex Vertices[3], Triangles[3];
    float fHeight;
    unsigned TriangleFlags;
    unsigned char ucTraversalFlags;
    void SetTriangle(unsigned edge, TriangleIndex index) {
        ClearPortal(edge);
        Triangles[edge] = index;
    }
    void ClearPortal(int edge) {
        TriangleFlags &= ~(1u << edge);
        Triangles[edge] = invalidTriangle;
    }
    void SetPortal(int edge, TriangleIndex portal) {
        TriangleFlags |= 1u << edge;
        Triangles[edge] = portal;
    }
    bool IsPortal(int edge) const { return (TriangleFlags & (1u << edge)) != 0; }
    bool HasFlag(unsigned bit) const { return ((TriangleFlags >> bit) & 1) != 0; }
};
template <class T> struct NavArray : BSTArray<T, BSTArrayHeapAllocator> {
    T &operator[](unsigned index) const { return static_cast<T *>(data)[index]; }
};
struct BSNavmeshVertex;
class BSNavmesh : public BSIntrusiveRefCounted {
  public:
    virtual ~BSNavmesh();
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    NavArray<BSNavmeshTriangle> Triangles;
    TriangleIndex AddTriangle(const BSNavmeshTriangle &);
    void CloneTriangleSettings(TriangleIndex, TriangleIndex);
    void DisablePortal(TriangleIndex, int);
    void SetPortalSwap(TriangleIndex, int, TriangleIndex, int);
    unsigned short GetCoverIndexForEdge(TriangleIndex, int) const;
};

// @f4-second-body 0x14255fe30
bool FUN_14255fe30(BSNavmesh &arNavmesh, TriangleIndex ausTriIndex, int aiEdgeIndex,
                   TriangleIndex &arusOutAdjTriIndex, int &ariOutAdjEdgeIndex) {
    arusOutAdjTriIndex = invalidTriangle;
    ariOutAdjEdgeIndex = -1;
    const BSNavmeshTriangle &tri = arNavmesh.Triangles[ausTriIndex];
    if (!tri.IsPortal(aiEdgeIndex)) {
        TriangleIndex adjacent = tri.Triangles[static_cast<unsigned>(aiEdgeIndex)];
        if (adjacent != invalidTriangle && adjacent < arNavmesh.Triangles.size) {
            const BSNavmeshTriangle *other = &arNavmesh.Triangles[adjacent];
            if (other) {
                for (int edge = 0; edge < 3; ++edge) {
                    if (!other->IsPortal(edge) && other->Triangles[edge] == ausTriIndex) {
                        arusOutAdjTriIndex = adjacent;
                        ariOutAdjEdgeIndex = edge;
                        break;
                    }
                }
            }
        }
    }
    return arusOutAdjTriIndex != invalidTriangle && ariOutAdjEdgeIndex != -1;
}

class BSNavmeshObstacleCutter {
    friend void FUN_14255dae0(BSNavmeshObstacleCutter *, BSNavmesh &, TriangleIndex, int, TriangleIndex,
                              TriangleIndex &, TriangleIndex &);
    void DisableTriangle(BSNavmesh &, TriangleIndex);
    void SetEdge(BSNavmesh &, TriangleIndex, int, TriangleIndex);
    void AddCoverToEdge(BSNavmesh &, TriangleIndex, int, TriangleIndex);
    void SplitEdge(BSNavmesh &, TriangleIndex, int, TriangleIndex);
    __forceinline void CopyCover(BSNavmesh &mesh, const BSNavmeshTriangle &tri, TriangleIndex from, int edge,
                                 TriangleIndex to) {
        if (!tri.IsPortal(edge) && tri.Triangles[static_cast<unsigned>(edge)] == invalidTriangle) {
            TriangleIndex cover = mesh.GetCoverIndexForEdge(from, edge);
            if (cover != invalidTriangle)
                AddCoverToEdge(mesh, to, edge, cover);
        }
    }
};

// The cutter arrives first at both split calls and is forwarded to SetEdge and DisableTriangle.
// @f4-second-body 0x14255dae0
void FUN_14255dae0(BSNavmeshObstacleCutter *self, BSNavmesh &arNavmesh, TriangleIndex ausTriIndex,
                   int aiSplitEdgeIndex, TriangleIndex ausCutVertIndex, TriangleIndex &arusOutTri0,
                   TriangleIndex &arusOutTri1) {
    const BSNavmeshTriangle &source = arNavmesh.Triangles[ausTriIndex];
    TriangleIndex startVertex = source.Vertices[static_cast<unsigned>(aiSplitEdgeIndex)];
    TriangleIndex endVertex = source.Vertices[static_cast<unsigned>((aiSplitEdgeIndex + 1) % 3)];
    TriangleIndex oppositeVertex = source.Vertices[static_cast<unsigned>((aiSplitEdgeIndex + 2) % 3)];

    BSNavmeshTriangle tri0, tri1;
    TriangleIndex ustri0Verts[3] = {invalidTriangle, invalidTriangle, invalidTriangle};
    ustri0Verts[aiSplitEdgeIndex % 3] = startVertex;
    ustri0Verts[(aiSplitEdgeIndex + 1) % 3] = ausCutVertIndex;
    ustri0Verts[(aiSplitEdgeIndex + 2) % 3] = oppositeVertex;
    tri0.Vertices[0] = ustri0Verts[0];
    tri0.Vertices[1] = ustri0Verts[1];
    tri0.Vertices[2] = ustri0Verts[2];

    TriangleIndex ustri1Verts[3];
    ustri1Verts[aiSplitEdgeIndex % 3] = ausCutVertIndex;
    ustri1Verts[(aiSplitEdgeIndex + 1) % 3] = endVertex;
    ustri1Verts[(aiSplitEdgeIndex + 2) % 3] = oppositeVertex;
    tri1.Vertices[0] = ustri1Verts[0];
    tri1.Vertices[1] = ustri1Verts[1];
    tri1.Vertices[2] = ustri1Verts[2];

    arusOutTri0 = arNavmesh.AddTriangle(tri0);
    arusOutTri1 = arNavmesh.AddTriangle(tri1);
    arNavmesh.CloneTriangleSettings(ausTriIndex, arusOutTri0);
    arNavmesh.CloneTriangleSettings(ausTriIndex, arusOutTri1);

    const int prev = (aiSplitEdgeIndex + 2) % 3;
    const int next = (aiSplitEdgeIndex + 1) % 3;
    BSNavmeshTriangle &orig = arNavmesh.Triangles[ausTriIndex];
    BSNavmeshTriangle &a = arNavmesh.Triangles[arusOutTri0];
    BSNavmeshTriangle &b = arNavmesh.Triangles[arusOutTri1];
    if (orig.IsPortal(aiSplitEdgeIndex))
        arNavmesh.DisablePortal(ausTriIndex, aiSplitEdgeIndex);
    a.SetTriangle(aiSplitEdgeIndex, invalidTriangle);
    a.SetTriangle(next, arusOutTri1);
    TriangleIndex adj;
    int edge;
    if (orig.IsPortal(prev)) {
        arNavmesh.SetPortalSwap(ausTriIndex, prev, arusOutTri0, prev);
        a.SetPortal(prev, orig.Triangles[prev]);
    } else {
        TriangleIndex adjacent = orig.Triangles[static_cast<unsigned>(prev)];
        a.SetTriangle(prev, adjacent);
        if (FUN_14255fe30(arNavmesh, ausTriIndex, prev, adj, edge))
            self->SetEdge(arNavmesh, adj, edge, arusOutTri0);
    }

    b.SetTriangle(aiSplitEdgeIndex, invalidTriangle);
    if (orig.IsPortal(next)) {
        arNavmesh.SetPortalSwap(ausTriIndex, next, arusOutTri1, next);
        b.SetPortal(next, orig.Triangles[next]);
    } else {
        TriangleIndex adjacent = orig.Triangles[static_cast<unsigned>(next)];
        b.SetTriangle(next, adjacent);
        if (FUN_14255fe30(arNavmesh, ausTriIndex, next, adj, edge))
            self->SetEdge(arNavmesh, adj, edge, arusOutTri1);
    }
    b.SetTriangle(prev, arusOutTri0);
    self->DisableTriangle(arNavmesh, ausTriIndex);
}

// src: PC_PDB_2019 0x14255d620
void BSNavmeshObstacleCutter::SplitEdge(BSNavmesh &arNavmesh, TriangleIndex ausPrimaryTriIndex,
                                        int aiPrimarySplitEdgeIndex, TriangleIndex ausCutVertIndex) {
    TriangleIndex usnewPrimaryTriIndex0 = invalidTriangle, usnewPrimaryTriIndex1 = invalidTriangle;
    TriangleIndex usprevPrimaryAdjTris[2] = {invalidTriangle, invalidTriangle};
    int usprevPrimaryAdjEdges[2] = {-1, -1};
    FUN_14255fe30(arNavmesh, ausPrimaryTriIndex, (aiPrimarySplitEdgeIndex + 2) % 3, usprevPrimaryAdjTris[0],
                  usprevPrimaryAdjEdges[0]);
    FUN_14255fe30(arNavmesh, ausPrimaryTriIndex, (aiPrimarySplitEdgeIndex + 1) % 3, usprevPrimaryAdjTris[1],
                  usprevPrimaryAdjEdges[1]);
    if (arNavmesh.Triangles[ausPrimaryTriIndex]
            .Vertices[static_cast<unsigned>((aiPrimarySplitEdgeIndex + 2) % 3)] == ausCutVertIndex)
        return;

    TriangleIndex usnewSecondaryTriIndex0 = invalidTriangle, usnewSecondaryTriIndex1 = invalidTriangle;
    TriangleIndex usprevSecondaryAdjTris[2] = {invalidTriangle, invalidTriangle};
    int usprevSecondaryAdjEdges[2] = {-1, -1};
    TriangleIndex secondaryIndex = invalidTriangle;
    int secondaryEdge = -1;
    bool cutAtVertex = false;
    if (FUN_14255fe30(arNavmesh, ausPrimaryTriIndex, aiPrimarySplitEdgeIndex, secondaryIndex, secondaryEdge)) {
        const BSNavmeshTriangle *other = &arNavmesh.Triangles[secondaryIndex];
        if (!other->HasFlag(5)) {
            FUN_14255fe30(arNavmesh, secondaryIndex, (secondaryEdge + 2) % 3, usprevSecondaryAdjTris[0],
                          usprevSecondaryAdjEdges[0]);
            FUN_14255fe30(arNavmesh, secondaryIndex, (secondaryEdge + 1) % 3, usprevSecondaryAdjTris[1],
                          usprevSecondaryAdjEdges[1]);
            cutAtVertex = other->Vertices[static_cast<unsigned>((secondaryEdge + 2) % 3)] == ausCutVertIndex;
        } else {
            secondaryIndex = invalidTriangle;
            secondaryEdge = -1;
        }
    }
    if (cutAtVertex)
        return;

    FUN_14255dae0(this, arNavmesh, ausPrimaryTriIndex, aiPrimarySplitEdgeIndex, ausCutVertIndex,
                  usnewPrimaryTriIndex0, usnewPrimaryTriIndex1);
    if (secondaryIndex != invalidTriangle && static_cast<unsigned>(secondaryEdge) <= 2)
        FUN_14255dae0(this, arNavmesh, secondaryIndex, secondaryEdge, ausCutVertIndex, usnewSecondaryTriIndex0,
                      usnewSecondaryTriIndex1);
    SetEdge(arNavmesh, usnewPrimaryTriIndex0, aiPrimarySplitEdgeIndex, usnewSecondaryTriIndex1);
    SetEdge(arNavmesh, usnewPrimaryTriIndex1, aiPrimarySplitEdgeIndex, usnewSecondaryTriIndex0);
    SetEdge(arNavmesh, usnewSecondaryTriIndex0, secondaryEdge, usnewPrimaryTriIndex1);
    SetEdge(arNavmesh, usnewSecondaryTriIndex1, secondaryEdge, usnewPrimaryTriIndex0);

    const BSNavmeshTriangle &primaryTriangle = arNavmesh.Triangles[ausPrimaryTriIndex];
    const BSNavmeshTriangle *secondaryTriangle =
        secondaryIndex != invalidTriangle ? &arNavmesh.Triangles[secondaryIndex] : 0;
    int prevPrimary = (aiPrimarySplitEdgeIndex + 2) % 3;
    int nextPrimary = (aiPrimarySplitEdgeIndex + 1) % 3;
    if (!primaryTriangle.IsPortal(prevPrimary) &&
        primaryTriangle.Triangles[static_cast<unsigned>(prevPrimary)] == invalidTriangle) {
        TriangleIndex cover = arNavmesh.GetCoverIndexForEdge(ausPrimaryTriIndex, prevPrimary);
        if (cover != invalidTriangle)
            AddCoverToEdge(arNavmesh, usnewPrimaryTriIndex0, prevPrimary, cover);
    }
    if (!primaryTriangle.IsPortal(nextPrimary) &&
        primaryTriangle.Triangles[static_cast<unsigned>(nextPrimary)] == invalidTriangle) {
        TriangleIndex cover = arNavmesh.GetCoverIndexForEdge(ausPrimaryTriIndex, nextPrimary);
        if (cover != invalidTriangle)
            AddCoverToEdge(arNavmesh, usnewPrimaryTriIndex1, nextPrimary, cover);
    }
    unsigned nextSecondary = (secondaryEdge + 1) % 3, prevSecondary = (secondaryEdge + 2) % 3;
    if (usnewSecondaryTriIndex0 != invalidTriangle && secondaryTriangle)
        CopyCover(arNavmesh, *secondaryTriangle, secondaryIndex, prevSecondary, usnewSecondaryTriIndex0);
    if (usnewSecondaryTriIndex1 != invalidTriangle && secondaryTriangle)
        CopyCover(arNavmesh, *secondaryTriangle, secondaryIndex, nextSecondary, usnewSecondaryTriIndex1);
}
}   // namespace f4m_14255d620

// @f4 0x14255dae0
namespace f4m_14255dae0 {
struct BSNavmeshVertex { NiPoint3 Location; };
class BSNavmeshObstacleData;
class BSNavmeshObstacleUndoData;
template<class T> class NiPointer;
template<> class NiPointer<BSNavmeshObstacleData>
{
public:
    BSNavmeshObstacleData* m_pObject;
};

// src: PC_PDB_2019 BSNavmeshTriangle
struct BSNavmeshTriangle {
    unsigned short GetVert(unsigned int aiVertIndex) const { return Vertices[aiVertIndex]; }   // 0x140023a80

    __forceinline void SetTri(unsigned index, unsigned short adjacent)
    {
        ClearPortal(int(index));
        Triangles[index] = adjacent;
    }
    __forceinline void ClearPortal(int index)
    {
        TriangleFlags &= ~(1u << index);
        Triangles[index] = 0xffff;
    }
    __forceinline void SetPortal(int index, unsigned short portal)
    {
        TriangleFlags |= 1u << index;
        Triangles[index] = portal;
    }
    unsigned short Vertices[3];
    unsigned short Triangles[3];
    float fHeight;
    unsigned int TriangleFlags;
    unsigned char ucTraversalFlags;
};

// src: PC_PDB_2019 BSNavmesh (members up to Triangles)
class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    unsigned short AddTriangle(const BSNavmeshTriangle& aTriangle);
    void CloneTriangleSettings(unsigned short ausSource, unsigned short ausDest);
    void DisablePortal(unsigned short ausTri, int aiEdge);
    void SetPortalSwap(unsigned short ausTri, int aiEdge, unsigned short ausSwapTri, int aiSwapEdge);

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
};

// src: PC_PDB_2019 BSNavmeshObstacleCutter
class BSNavmeshObstacleCutter {
    NiPointer<BSNavmeshObstacleData> spObstacle;
    BSNavmeshObstacleUndoData* pUndoData;
    BSTArray<unsigned short, BSTArrayHeapAllocator> OverlappedTriangles;
    void BreakTriangleAlongEdge(BSNavmesh& arNavmesh, unsigned short ausTriIndex, int aiSplitEdgeIndex,
                                unsigned short ausCutVertIndex, unsigned short& arusOutTri0, unsigned short& arusOutTri1);
    void SetEdge(BSNavmesh& arNavmesh, unsigned short ausTri, int aiEdge, unsigned short ausAdjTri);
    void DisableTriangle(BSNavmesh& arNavmesh, unsigned short ausTri);
};

static_assert(sizeof(BSNavmeshTriangle)==24 && sizeof(BSNavmeshObstacleCutter)==40, "navigation layouts");

// src: PC_PDB_2019 0x14255dae0
void BSNavmeshObstacleCutter::BreakTriangleAlongEdge(BSNavmesh& arNavmesh, unsigned short ausTriIndex, int aiSplitEdgeIndex,
                                                     unsigned short ausCutVertIndex, unsigned short& arusOutTri0,
                                                     unsigned short& arusOutTri1)
{
    const BSNavmeshTriangle& kTri = static_cast<BSNavmeshTriangle*>(arNavmesh.Triangles.data)[ausTriIndex];

    const unsigned short usNextVert = kTri.GetVert((aiSplitEdgeIndex + 1) % 3);
    const unsigned short usPrevVert = kTri.GetVert((aiSplitEdgeIndex + 2) % 3);
    BSNavmeshTriangle tri0;
    BSNavmeshTriangle tri1;
    {
        unsigned short ustri0Verts[3] = { 0xFFFF, 0xFFFF, 0xFFFF };
        ustri0Verts[aiSplitEdgeIndex % 3] = kTri.GetVert(aiSplitEdgeIndex);
        ustri0Verts[(aiSplitEdgeIndex + 1) % 3] = ausCutVertIndex;
        ustri0Verts[(aiSplitEdgeIndex + 2) % 3] = usPrevVert;
        tri0.Vertices[0] = ustri0Verts[0];
        tri0.Vertices[1] = ustri0Verts[1];
        tri0.Vertices[2] = ustri0Verts[2];
    }
    {
        unsigned short ustri1Verts[3];
        ustri1Verts[aiSplitEdgeIndex % 3] = ausCutVertIndex;
        ustri1Verts[(aiSplitEdgeIndex + 1) % 3] = usNextVert;
        ustri1Verts[(aiSplitEdgeIndex + 2) % 3] = usPrevVert;
        tri1.Vertices[0] = ustri1Verts[0];
        tri1.Vertices[1] = ustri1Verts[1];
        tri1.Vertices[2] = ustri1Verts[2];
    }

    int iNext = (aiSplitEdgeIndex + 1) % 3;
    int iPrev = (aiSplitEdgeIndex + 2) % 3;
    arusOutTri0 = arNavmesh.AddTriangle(tri0);
    arusOutTri1 = arNavmesh.AddTriangle(tri1);
    arNavmesh.CloneTriangleSettings(ausTriIndex, arusOutTri0);
    arNavmesh.CloneTriangleSettings(ausTriIndex, arusOutTri1);

    BSNavmeshTriangle* pTriangles = static_cast<BSNavmeshTriangle*>(arNavmesh.Triangles.data);
    BSNavmeshTriangle& rTri = pTriangles[ausTriIndex];
    BSNavmeshTriangle& rTri0 = static_cast<BSNavmeshTriangle*>(arNavmesh.Triangles.data)[arusOutTri0]; 
    BSNavmeshTriangle& rTri1 = static_cast<BSNavmeshTriangle*>(arNavmesh.Triangles.data)[arusOutTri1]; 
    if (rTri.TriangleFlags & (1 << aiSplitEdgeIndex))
        arNavmesh.DisablePortal(ausTriIndex, aiSplitEdgeIndex);

    // new triangle 0
    rTri0.SetTri(aiSplitEdgeIndex, 0xFFFF);
    rTri0.SetTri(iNext, arusOutTri1);
    if (rTri.TriangleFlags & (1 << iPrev)) {
        arNavmesh.SetPortalSwap(ausTriIndex, iPrev, arusOutTri0, iPrev);
        rTri0.SetPortal(iPrev, rTri.Triangles[iPrev]);
    } else {
        unsigned short usAdj = rTri.Triangles[(unsigned int)iPrev];
        rTri0.SetTri(iPrev, usAdj);
        const BSNavmeshTriangle& kOld = static_cast<BSNavmeshTriangle*>(arNavmesh.Triangles.data)[ausTriIndex];
        if (!(kOld.TriangleFlags & (1 << iPrev))) {
            unsigned short usAdjTri = kOld.Triangles[(unsigned int)iPrev];
            if (usAdjTri != 0xFFFF && usAdjTri < arNavmesh.Triangles.size) {
                const BSNavmeshTriangle* pAdj = &static_cast<BSNavmeshTriangle*>(arNavmesh.Triangles.data)[usAdjTri];
                if (pAdj) {
                    int iAdjEdge = -1;
                    for (int i = 0; i < 3; ++i) {
                        if (!(pAdj->TriangleFlags & (1 << i)) && pAdj->Triangles[i] == ausTriIndex) {
                            iAdjEdge = i;
                            break;
                        }
                    }
                    if (iAdjEdge != -1)
                        SetEdge(arNavmesh, usAdjTri, iAdjEdge, arusOutTri0);
                }
            }
        }
    }

    // new triangle 1
    rTri1.SetTri(aiSplitEdgeIndex, 0xFFFF);
    if (rTri.TriangleFlags & (1 << iNext)) {
        arNavmesh.SetPortalSwap(ausTriIndex, iNext, arusOutTri1, iNext);
        rTri1.SetPortal(iNext, rTri.Triangles[iNext]);
    } else {
        unsigned short usAdj = rTri.Triangles[(unsigned int)iNext];
        rTri1.SetTri(iNext, usAdj);
        const BSNavmeshTriangle& kOld = static_cast<BSNavmeshTriangle*>(arNavmesh.Triangles.data)[ausTriIndex];
        if (!(kOld.TriangleFlags & (1 << iNext))) {
            unsigned short usAdjTri = kOld.Triangles[(unsigned int)iNext];
            if (usAdjTri != 0xFFFF && usAdjTri < arNavmesh.Triangles.size) {
                const BSNavmeshTriangle* pAdj = &static_cast<BSNavmeshTriangle*>(arNavmesh.Triangles.data)[usAdjTri];
                if (pAdj) {
                    int iAdjEdge = -1;
                    for (int i = 0; i < 3; ++i) {
                        if (!(pAdj->TriangleFlags & (1 << i)) && pAdj->Triangles[i] == ausTriIndex) {
                            iAdjEdge = i;
                            break;
                        }
                    }
                    if (iAdjEdge != -1)
                        SetEdge(arNavmesh, usAdjTri, iAdjEdge, arusOutTri1);
                }
            }
        }
    }
    rTri1.SetTri(iPrev, arusOutTri0);

    DisableTriangle(arNavmesh, ausTriIndex);
}
}   // namespace f4m_14255dae0
