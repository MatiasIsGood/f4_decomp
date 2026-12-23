// src/f4staging/f4blk_141950000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1419565e0
namespace f4m_1419565e0 {
struct hkContainerHeapAllocator;

struct hkgpMeshBase
{
    struct Triangle;
    struct Vertex;

    struct VertexRecord
    {
        VertexRecord* m_next;
        VertexRecord* m_prev;
        void* m_data;
        void* m_userData;
        float m_position[4];
    };

    struct Edge
    {
        Edge() {}
        Edge(Triangle* triangle, int index) : m_triangle(triangle), m_index(index) {}
        Triangle* m_triangle;
        int m_index;
    };

    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_prev;
        VertexRecord* m_vertices[3];
        uintptr_t m_links[3];
    };
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename ALLOCATOR>
class hkgpAbstractMesh
{
public:
    struct EdgeIterator
    {
        EdgeIterator(const EDGE& first) : m_edge(first)
        {
            if (m_edge.m_triangle && !isMaster()) next();
        }

        bool isMaster() const
        {
            const TRIANGLE* triangle = m_edge.m_triangle;
            const hkgpMeshBase::VertexRecord* start = triangle->m_vertices[m_edge.m_index];
            const hkgpMeshBase::VertexRecord* end = triangle->m_vertices[(m_edge.m_index + 1) % 3];
            for (int i = 0; i < 3; ++i)
            {
                if (start->m_position[i] < end->m_position[i]) return true;
                if (start->m_position[i] > end->m_position[i]) { if (triangle->m_links[m_edge.m_index] & ~uintptr_t(3)) return false; return true; }
            }
            return true;
        }

        void next();
        operator const EdgeIterator*() const { return m_edge.m_triangle ? this : 0; }
        EDGE operator()() const { return m_edge; }

        EDGE m_edge;
    };

    EdgeIterator getEdgeIterator() const { return EdgeIterator(EDGE(m_usedTriangles, 0)); }

    void* m_vertexList0;
    void* m_vertexList8;
    void* m_vertexList10;
    void* m_vertexList18;
    void* m_vertexList20;
    void* m_vertexList28;
    TRIANGLE* m_usedTriangles;
    void* m_triangleList38;
};

class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkContainerHeapAllocator>
{
public:
    void initializeQEM();
    void computeQEM(hkgpMeshBase::Edge edge);
};

// src: PC_PDB_2019 0x1419565e0
void hkgpMesh::initializeQEM()
{
    EdgeIterator i = getEdgeIterator();
    hkgpMeshBase::Edge e = i();
    hkgpMeshBase::Triangle* t = e.m_triangle;
    while (t ? &i : 0)
    {
        computeQEM(e);
        if (t) { i.next(); t = i.m_edge.m_triangle; e = i(); }
    }
}
}   // namespace f4m_1419565e0
