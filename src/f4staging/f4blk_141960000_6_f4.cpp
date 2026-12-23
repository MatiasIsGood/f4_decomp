// src/f4staging/f4blk_141960000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419668f0
namespace f4m_1419668f0 {
struct hkgpAbstractMeshDefinitions
{
    enum Error
    {
        TOPOLOGY_OK,
        UNUSED_VERTEX,
        VERTEX_NOT_IN_MESH,
        TRIANGLE_NOT_IN_MESH,
        DUPLICATE_TRIANGLE,
        EDGE_VERTEX_MISMATCH,
        SELF_LINKED_TRIANGLE,
        DEGENERATE_EDGE
    };

    template <typename T>
    struct List
    {
        struct Pool;
        Pool* m_pool;
        T* m_first;
        int m_size;

        bool contains(const T* item) const
        {
            for (const T* current = m_first; current; current = current->m_next) {
                if (current == item) {
                    return true;
                }
            }
            return false;
        }
    };
};

struct hkgpMeshBase
{
    struct Vertex;

    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        hkUlong m_links[3];
    };

    struct Edge
    {
        Edge(const Triangle* triangle, int index) : m_triangle(triangle), m_index(index) {}

        explicit Edge(hkUlong packed)
        {
            m_index = static_cast<int>(packed) & 3;
            m_triangle = reinterpret_cast<const Triangle*>(packed & ~hkUlong(3));
        }

        Edge link() const { return Edge(m_triangle->m_links[m_index]); }

        const Vertex* start() const { return m_triangle->m_vertices[m_index]; }
        // Each two-bit field selects a triangle corner for the given edge.
        const Vertex* end() const
        {
            const hkUlong shift = static_cast<unsigned>(m_index) << 1;
            return m_triangle->m_vertices[(hkLong(0x09) >> shift) & 3];
        }

        const Vertex* apex() const
        {
            const hkUlong shift = static_cast<unsigned>(m_index) << 1;
            return m_triangle->m_vertices[(hkLong(0x12) >> shift) & 3];
        }

        const Triangle* m_triangle;
        int m_index;
    };
};

struct hkgpMeshBase::Vertex
{
    Vertex* m_next;
    Vertex* m_prev;
};

template <typename E, typename V, typename T, typename Allocator>
class hkgpAbstractMesh : public hkReferencedObject, public hkgpAbstractMeshDefinitions
{
public:
    Error checkTopology(bool checkUnusedVertices) const;

private:
    List<V> m_vertices;
    List<T> m_triangles;
};

// src: PC_PDB_2019 0x1419668f0
template <>
hkgpAbstractMeshDefinitions::Error
hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkContainerHeapAllocator>::checkTopology(
    bool checkUnusedVertices) const
{
    typedef hkgpMeshBase::Edge E;
    typedef hkgpMeshBase::Vertex V;
    typedef hkgpMeshBase::Triangle T;
    const T* triangle = m_triangles.m_first;
    hkPointerMap<const V*, const V*, hkContainerHeapAllocator> vertices;
    hkPointerMap<const T*, const T*, hkContainerHeapAllocator> triangles;
    for (; triangle; triangle = triangle->m_next) {
        for (int i = 0; i < 3; ++i) {
            const E edge(triangle, i);
            const E linked = edge.link();
            if (!vertices.hasKey(edge.start())) {
                const V* vertex = edge.start();
                const V* current = m_vertices.m_first;
                while (current && vertex != current) {
                    current = current->m_next;
                }
                if (!current) {
                    return VERTEX_NOT_IN_MESH;
                }
                vertices.insert(vertex, vertex);
            }
            if (edge.start() == edge.end()) {
                return DEGENERATE_EDGE;
            }
            if (linked.m_triangle) {
                if (triangle == linked.m_triangle) {
                    return SELF_LINKED_TRIANGLE;
                }
                if (!triangles.hasKey(linked.m_triangle)) {
                    if (!m_triangles.contains(linked.m_triangle)) {
                        return TRIANGLE_NOT_IN_MESH;
                    }
                    triangles.insert(linked.m_triangle, linked.m_triangle);
                }
                if (edge.start() != linked.end() || linked.start() != edge.end()) {
                    return EDGE_VERTEX_MISMATCH;
                }
                if (edge.apex() == linked.apex()) {
                    return DUPLICATE_TRIANGLE;
                }
            }
        }
    }
    if (checkUnusedVertices && vertices.getSize() != m_vertices.m_size) {
        return UNUSED_VERTEX;
    }
    return TOPOLOGY_OK;
}
}   // namespace f4m_1419668f0
