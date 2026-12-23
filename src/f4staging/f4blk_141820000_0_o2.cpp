// src/f4staging/f4blk_141820000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418200f0
namespace f4m_1418200f0 {
class hkgpConvexHullImpl // src: PC_PDB_2019 0x1418200f0
{
public:
    struct PositionAsSource {}; // src: PC_PDB_2019 0x1418200f0

    struct HullVertex // src: PDB 1.10.155
    {
        HullVertex* m_next; // src: PDB 1.10.155
        void* m_pad08;
        hkVector4f m_source; // src: PDB 1.10.155
    };

    struct VertexList
    {
        void* m_allocator;
        HullVertex* m_used; // src: PDB 1.10.155
        int m_numUsed; // src: PDB 1.10.155
        unsigned int m_uid;
    };

    struct AbstractMesh
    {
        char m_pad00[0x10];
        VertexList m_vertices; // src: PDB 1.10.155
    };

    char m_pad00[0x18];
    AbstractMesh m_mesh; // src: PDB 1.10.155

    template <typename T>
    void fetchWorldPositions(hkArray<hkVector4f, hkContainerHeapAllocator>& positions) const;
};

// src: PC_PDB_2019 0x1418200f0
template <>
void hkgpConvexHullImpl::fetchWorldPositions<hkgpConvexHullImpl::PositionAsSource>(
    hkArray<hkVector4f, hkContainerHeapAllocator>& positions) const
{
    int count = m_mesh.m_vertices.m_numUsed;
    hkVector4f* dest = positions.expandBy(count);
    for (const HullVertex* vertex = m_mesh.m_vertices.m_used; vertex != 0; vertex = vertex->m_next)
    {
        *dest++ = vertex->m_source;
    }
}
}   // namespace f4m_1418200f0

// @f4 0x141820190
namespace f4m_141820190 {
// hkgpConvexHullImpl::fetchWorldPositions<PositionAsTransform>: appends every hull vertex, transformed back to world space.
// src: PC_PDB_2019 0x141820190

struct hkgpConvexHullImpl
{
    struct HullVertex
    {
        HullVertex* m_next;                 // 00
        char m_pad08[0x18];
        int m_pos[3];                   // 20
    };
    struct PositionAsTransform {};

    template <typename T> __forceinline void fetchWorldPositions(hkArray<hkVector4f, hkContainerHeapAllocator>& positions) const;

    char m_pad00[0x18];
    char m_pad18[0x18];
    HullVertex* m_vertexList;               // 30 (mesh vertex list)
    int m_numVertices;                  // 38
    char m_pad3c[0xd4];
    hkVector4f m_origin;                // 110
    hkVector4f m_scale;                 // 120
    hkVector4f m_scaleInv;              // 130
};

template <>
__forceinline void hkgpConvexHullImpl::fetchWorldPositions<hkgpConvexHullImpl::PositionAsTransform>(hkArray<hkVector4f, hkContainerHeapAllocator>& positions) const
{
    hkVector4f* out = positions.expandBy(m_numVertices);
    for (const HullVertex* v = m_vertexList; v; v = v->m_next)
    {
        hkIntVector iv;
        iv.set(v->m_pos[0], v->m_pos[1], v->m_pos[2], 0);
        hkVector4f p;
        iv.convertS32ToF32(p);
        p.zeroComponent<3>();
        p.mul(m_scaleInv);
        p.add(m_origin);
        *out++ = p;
    }
}

void FUN_141820190(const hkgpConvexHullImpl* self, hkArray<hkVector4f, hkContainerHeapAllocator>& positions)
{
    self->fetchWorldPositions<hkgpConvexHullImpl::PositionAsTransform>(positions);
}
}   // namespace f4m_141820190
