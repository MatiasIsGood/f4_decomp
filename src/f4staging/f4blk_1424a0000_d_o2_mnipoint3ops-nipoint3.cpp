// src/f4staging/f4blk_1424a0000_d_o2_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint3.h"

// @f4 0x1424ade10
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1424ade10 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

template <class T> struct MeshArray : BSTArray<T, BSTArrayHeapAllocator> {
    T &operator[](unsigned index) const { return static_cast<T *>(data)[index]; }
};

static const unsigned short InvalidTriangle = 0xffff;

struct BSNavmeshVertex {
    NiPoint3 Location;
};

struct BSNavmeshTriangle {
    unsigned short Vertices[3], Triangles[3];
    float fHeight;
    unsigned TriangleFlags;
    unsigned char ucTraversalFlags;

    bool Deleted() const { return ((unsigned char)(TriangleFlags >> 5) & 1) != 0; }
    bool IsPortal(int edge) const { return (TriangleFlags & (1u << edge)) != 0; }
    unsigned GetTriangle(int edge) const {
        return IsPortal(edge) ? InvalidTriangle : Triangles[static_cast<unsigned>(edge)];
    }
    void ClearEdge(int edge) {
        TriangleFlags &= ~(1u << edge);
        Triangles[edge] = InvalidTriangle;
    }
    void SetTriangle(unsigned edge, unsigned short index) {
        ClearEdge(edge);
        Triangles[edge] = index;
    }
};

class BSNavmesh : public BSIntrusiveRefCounted {
  public:
    virtual ~BSNavmesh();
    MeshArray<BSNavmeshVertex> Vertices;
    MeshArray<BSNavmeshTriangle> Triangles;
    int BreakTriangleOnEdge(unsigned short ausTriIndex, int aiSplitEdgeIndex, unsigned short ausCutVertIndex);
    void CollapseTriangle(unsigned short aTriIndex);
    BSNavmeshTriangle *FindTriangle(unsigned short index) {
        if (index == InvalidTriangle)
            return 0;
        BSNavmeshTriangle *tri = &Triangles[index];
        return tri && !tri->Deleted() ? tri : 0;
    }
    __forceinline void ReplaceConnection(unsigned short index, unsigned short oldIndex,
                                         unsigned short newIndex) {
        BSNavmeshTriangle *tri = index != InvalidTriangle ? &Triangles[index] : 0;
        if (tri && !tri->Deleted()) {
            for (unsigned edge = 0; edge < 3; ++edge) {
                if (!tri->IsPortal(edge) && tri->Triangles[edge] == oldIndex) {
                    tri->TriangleFlags &= ~(1u << edge);
                    tri->Triangles[edge] = newIndex;
                }
            }
        }
    }
};

static __forceinline bool SameEdge(unsigned short u, unsigned short v, unsigned short a, unsigned short b) {
    return (u == a && v == b) || (v == a && u == b);
}

// src: PC_PDB_2019 0x1424ade10
void BSNavmesh::CollapseTriangle(unsigned short aTriIndex) {
    BSNavmeshTriangle *tri = &Triangles[aTriIndex];
    if (!tri || tri->Deleted())
        return;
    unsigned short vertIndices[3] = {tri->Vertices[0], tri->Vertices[1], tri->Vertices[2]};
    const NiPoint3 &first = Vertices[vertIndices[0]].Location;
    const NiPoint3 &second = Vertices[vertIndices[1]].Location;
    const NiPoint3 &third = Vertices[vertIndices[2]].Location;

    int longest = 0;
    const NiPoint3 &ab = second - first;
    float best = ab.Dot(ab);
    NiPoint3 bc = third - second;
    float length = bc.Dot(bc);
    if (length > best) {
        longest = 1;
        best = length;
    }
    NiPoint3 ca;
    ca.y = first.y - third.y;
    ca.x = first.x - third.x;
    ca.z = first.z - third.z;
    if (ca.Dot(ca) > best)
        longest = 2;

    unsigned short start = vertIndices[longest];
    unsigned short end = vertIndices[(longest + 1) % 3];
    unsigned short cut = vertIndices[(longest + 2) % 3];
    unsigned short opposite = static_cast<unsigned short>(tri->GetTriangle(longest));
    unsigned short firstSplit = InvalidTriangle, secondSplit = InvalidTriangle;
    int splitEdge = -1;

    // Split the adjacent triangle at the vertex opposite the longest edge.
    BSNavmeshTriangle *adjacent = FindTriangle(opposite);
    if (adjacent) {
        for (int i = 0; i < 3; ++i) {
            if (!adjacent->IsPortal(i) && adjacent->Triangles[i] == aTriIndex) {
                firstSplit = static_cast<unsigned short>(Triangles.size);
                secondSplit = firstSplit + 1;
                splitEdge = i;
                unsigned short other2 = static_cast<unsigned short>(adjacent->GetTriangle((splitEdge + 2) % 3));
                ReplaceConnection(other2, opposite, firstSplit);
                unsigned short other1 = static_cast<unsigned short>(adjacent->GetTriangle((splitEdge + 1) % 3));
                ReplaceConnection(other1, opposite, secondSplit);
                BreakTriangleOnEdge(opposite, splitEdge, cut);
                tri = &Triangles[aTriIndex];
                break;
            }
        }
    }

    // Reconnect both remaining sides regardless of the shared edge orientation.
    int firstSide = longest + 1;
    for (int side = 0; side < 2; ++side) {
        int edge = (side + firstSide) % 3;
        unsigned short next = static_cast<unsigned short>(tri->GetTriangle(edge));
        BSNavmeshTriangle *neighbor = FindTriangle(next);
        if (neighbor) {
            for (int incoming = 0; incoming < 3; ++incoming) {
                if (!neighbor->IsPortal(incoming) && neighbor->Triangles[incoming] == aTriIndex) {
                    unsigned short u = neighbor->Vertices[static_cast<unsigned>(incoming)];
                    unsigned short v = neighbor->Vertices[static_cast<unsigned>((incoming + 1) % 3)];
                    if (SameEdge(u, v, start, cut)) {
                        neighbor->SetTriangle(incoming, secondSplit);
                        if (secondSplit != InvalidTriangle)
                            Triangles[secondSplit].SetTriangle(splitEdge, next);
                    } else if (SameEdge(u, v, end, cut)) {
                        neighbor->SetTriangle(incoming, firstSplit);
                        if (firstSplit != InvalidTriangle)
                            Triangles[firstSplit].SetTriangle(splitEdge, next);
                    }
                    break;
                }
            }
        }
    }
    tri->TriangleFlags |= 1u << 5;
}
}   // namespace f4m_1424ade10
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
