// src/f4staging/f4blk_141970000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419789d0
namespace f4m_1419789d0 {
struct hkgpIndexedMeshDefinitions {
    struct Triangle;
    struct Edge {
        hkUint64 a;
        hkUint64 b;
    };
};

class hkgpIndexedMesh {
public:
    struct IEdgeCollapse;

    void getBothRings(hkgpIndexedMeshDefinitions::Edge edge, hkArray<hkgpIndexedMeshDefinitions::Triangle*, hkContainerHeapAllocator>& rings) const;
    void collapseEdge(const hkArray<hkgpIndexedMeshDefinitions::Triangle*, hkContainerHeapAllocator>& rings, hkgpIndexedMeshDefinitions::Edge edge, hkgpIndexedMeshDefinitions::Edge* outEdge, IEdgeCollapse* cb);

    void FUN_1419789d0(hkgpIndexedMeshDefinitions::Edge edge, hkgpIndexedMeshDefinitions::Edge* outEdge, IEdgeCollapse* cb);
};

void hkgpIndexedMesh::FUN_1419789d0(hkgpIndexedMeshDefinitions::Edge edge, hkgpIndexedMeshDefinitions::Edge* outEdge, IEdgeCollapse* cb) {
    hkInplaceArray<hkgpIndexedMeshDefinitions::Triangle*, 64> rings;
    getBothRings(edge, rings);
    collapseEdge(rings, edge, outEdge, cb);
}
}   // namespace f4m_1419789d0
