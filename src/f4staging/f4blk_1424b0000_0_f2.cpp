// src/f4staging/f4blk_1424b0000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x1424b06b0
namespace f4m_1424b06b0 {
struct BSNavmeshVertex {
    NiPoint3 location;
};
struct BSNavmeshTriangle {
    unsigned short vertices[3];
    unsigned short triangles[3];
    float fCeiling;
    unsigned char pad[8];
};

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](unsigned int i) { return static_cast<T*>(data)[i]; }
    const T& operator[](unsigned int i) const { return static_cast<const T*>(data)[i]; }
};

class BSIntrusiveRefCounted {
public:
    unsigned int uiRefCount;
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
    unsigned int GetTriangleCount() const { return Triangles.size; }
    const BSNavmeshTriangle& GetTriangle(unsigned short aTriangle) const { return Triangles[aTriangle]; }
    const NiPoint3& GetVertexLocation(unsigned short aVertex) const { return Vertices[aVertex].location; }
    bool ComputeLogicalBounds(NiPoint3& arRetMin, NiPoint3& arRetMax);
};

// src: PC_PDB_2019 0x1424b06b0
// Q14: member-wise point copies (the game's NiPoint3 copies member by member here; the shared header's is trivial)
bool BSNavmesh::ComputeLogicalBounds(NiPoint3& arRetMin, NiPoint3& arRetMax) {
    if (GetTriangleCount()) {
        const NiPoint3& first = GetVertexLocation(GetTriangle(0).vertices[0]);
        NiPoint3 max; max.x = first.x; max.y = first.y; max.z = first.z;
        NiPoint3 min; min.x = max.x; min.y = max.y; min.z = max.z;
        for (unsigned int i = 0; i < GetTriangleCount(); ++i) {
            const BSNavmeshTriangle& tri = GetTriangle((unsigned short)i);
            for (int j = 0; j < 3; ++j) {
                const NiPoint3& loc = GetVertexLocation(tri.vertices[j]);
                NiPoint3 v; v.x = loc.x; v.y = loc.y; v.z = loc.z;
                float top = (tri.fCeiling == 3.402823466e+38f) ? 3.402823466e+38f : tri.fCeiling + v.z;
                if (!(v.x >= min.x)) min.x = v.x;
                if (!(v.y >= min.y)) min.y = v.y;
                if (!(v.z >= min.z)) min.z = v.z;
                if (v.x > max.x) max.x = v.x;
                if (v.y > max.y) max.y = v.y;
                if (top > max.z) max.z = top;
            }
        }
        arRetMin.x = min.x; arRetMin.y = min.y; arRetMin.z = min.z;
        arRetMax.x = max.x; arRetMax.y = max.y; arRetMax.z = max.z;
        return true;
    }
    return false;
}
}   // namespace f4m_1424b06b0
