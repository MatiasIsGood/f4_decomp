// src/f4staging/f4blk_141950000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141955c00
namespace f4m_141955c00 {
// hkgpMesh::checkEdgeCollapseConvex (0x141955c00); minimal class copy (PDB layouts: Triangle vertex ptrs at 0x10, links at 0x28; Vertex position at 0x20)
// ref: Havok 2014.1 SDK Common/Internal/GeometryProcessing/Topology/hkgpTopology.h:21-23 (uid2ulong/ulong2uid), :54-100 (Edge next/link), hkgpTopology.inl:14,22 (ip1mod3/ip2mod3)

struct hkgpMeshBase
{
    struct Vertex
    {
        char m_head[0x20];
        hkVector4f m_position;
        char m_tail[0x40];
    };
    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        hkUlong m_links[3];
        char m_rest[0x48];
        __forceinline Vertex* vertex(int i) const { return m_vertices[i]; }
        __forceinline hkUlong link(int i) const { return m_links[i]; }
    };
    struct Edge
    {
        __forceinline Edge(Triangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(hkUlong uid) { m_index = (hkUint32)(uid & 3); uid = hkClearBits(uid, 3); m_triangle = *(Triangle**)&uid; }
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }
        static __forceinline unsigned ip2mod3(unsigned i) { return ((0x12 >> (i << 1)) & 3); }
        __forceinline Edge next() const { return Edge(m_triangle, ip1mod3(m_index)); }
        __forceinline Edge link() const { return Edge(m_triangle->link(m_index)); }
        __forceinline Vertex* start() const { return m_triangle->vertex(m_index); }
        __forceinline Vertex* end() const { return m_triangle->vertex(ip1mod3(m_index)); }
        Triangle* m_triangle;
        hkUint32 m_index;
    };
};

class hkgpMesh
{
public:
    struct FanEdgeCollector
    {
        hkInplaceArray<hkgpMeshBase::Edge, 16, hkContainerHeapAllocator> m_edges;
    };
    hkBool checkEdgeCollapseConvex(const FanEdgeCollector& fan, hkgpMeshBase::Edge edge) const;
};

hkBool hkgpMesh::checkEdgeCollapseConvex(const FanEdgeCollector& fan, hkgpMeshBase::Edge edge) const
{
    const hkgpMeshBase::Triangle* t0 = edge.m_triangle;
    const hkgpMeshBase::Triangle* t1 = edge.link().m_triangle;
    const hkVector4f& p = edge.end()->m_position;
    for (int i = 0; i < fan.m_edges.getSize(); ++i)
    {
        hkgpMeshBase::Edge e = fan.m_edges[i];
        if (e.m_triangle == t0 || e.m_triangle == t1) continue;
        const hkVector4f& a = e.start()->m_position;
        const hkVector4f& b = e.m_triangle->vertex(hkgpMeshBase::Edge::ip1mod3(e.m_index))->m_position;
        const hkVector4f& c = e.m_triangle->vertex(hkgpMeshBase::Edge::ip2mod3(e.m_index))->m_position;
        hkVector4f e0, e1, n0, f0, f1, n1;
        e0.setSub(b, a);
        e1.setSub(c, a);
        n0.setCross(e0, e1);
        f0.setSub(b, p);
        f1.setSub(c, p);
        n1.setCross(f0, f1);
        hkSimdFloat32 z; z.setZero();
        if (n1.dot<3>(n0).isLess(z)) return false;
    }
    return true;
}
}   // namespace f4m_141955c00
