// src/f4staging/f4blk_1419f0000_3_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419f34f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419f34f0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkgpIndexedMeshDefinitions {
struct Vertex {
    Vertex *m_next, *m_prev;
    hkUlong m_index;
};
struct Triangle {
    Triangle *m_next, *m_prev;
    Vertex *m_vertices[3];
    hkUlong m_links[3], m_index;
};
struct Edge {
    Triangle *m_triangle;
    unsigned m_index;
    Edge() {}
    Edge(Triangle *t, unsigned index) : m_triangle(t), m_index(index) {}

    // Each two-bit field gives the adjacent corner for one of the three edge indices.
    unsigned nextIndex() const { return (9 >> (2 * m_index)) & 3; }
    unsigned prevIndex() const { return (18 >> (2 * m_index)) & 3; }
    Edge next() const { return Edge(m_triangle, nextIndex()); }
    Edge prev() const { return Edge(m_triangle, prevIndex()); }
    void set(Triangle *t, unsigned i) {
        m_triangle = t;
        m_index = i;
    }

    // The low bits encode the edge index in the neighboring triangle.
    Edge link() const {
        const hkUlong link = m_triangle->m_links[int(m_index)];
        Edge other;
        other.m_index = unsigned(link) & 3;
        other.m_triangle = reinterpret_cast<Triangle *>(link & ~hkUlong(3));
        return other;
    }

    int start() const { return int(m_triangle->m_vertices[int(m_index)]->m_index); }
    int apex() const {
        return int(m_triangle->m_vertices[(hkLong(18) >> hkLong(2 * m_index)) & 3]->m_index);
    }
};
} // namespace hkgpIndexedMeshDefinitions
using hkgpIndexedMeshDefinitions::Edge;
using hkgpIndexedMeshDefinitions::Triangle;
class hkgpIndexedMesh : public hkReferencedObject {
  public:
    char m_topologyStorage[128];
    Edge flipEdge(Edge edge);
};
class hkgpCgoInternal {
  public:
    struct EdgeInfo {
        Edge m_edge;
    };
    struct HTriangle {
        Triangle *m_triangle;
        HTriangle(Triangle *t) : m_triangle(t) {}
        bool operator==(const HTriangle &t) const { return m_triangle == t.m_triangle; }
        bool operator<(const HTriangle &t) const { return m_triangle->m_index < t.m_triangle->m_index; }
    };
    struct VertexInfo {
        hkArray<int> m_planes;
        hkArray<HTriangle> m_ring;
        hkArray<int> m_cluster;
        float m_error;
        bool m_isFixed, m_isNaked;
        int m_material;
    };
    struct TriangleInfo {
        hkVector4f m_plane;
        EdgeInfo *m_edges[3];
        int m_planes[3], m_cid;
        bool m_removed;
    };

    char m_config[80];
    void *m_cstMetric, *m_geometry;
    hkgpIndexedMesh m_topology;
    hkArray<VertexInfo> m_vertices;
    hkArray<TriangleInfo> m_triangles;

    EdgeInfo *getEdgeInfo(Edge edge) const;
    void setEdgeInfo(Edge edge, EdgeInfo *edgeInfo);
    void updatePlane(const Triangle *triangle);
    void invalidateEdgeInfo(EdgeInfo *edgeInfo);
    void flipEdge(EdgeInfo *e);
};

extern void FUN_1419f4660(const hkArray<hkgpCgoInternal::HTriangle> &left,
                          const hkArray<hkgpCgoInternal::HTriangle> &right,
                          hkArray<hkgpCgoInternal::HTriangle> &merged);

namespace hkAlgorithm {
template <class T> class less {
  public:
    bool operator()(const T &a, const T &b) const { return a < b; }
};
} // namespace hkAlgorithm

extern void FUN_1419f51c0(hkgpCgoInternal::HTriangle *pArr, int d, int h,
                          hkAlgorithm::less<hkgpCgoInternal::HTriangle> cmpLess);

static inline void sortRing(hkgpCgoInternal::HTriangle *data, int count,
                            hkAlgorithm::less<hkgpCgoInternal::HTriangle> cmpLess =
                                hkAlgorithm::less<hkgpCgoInternal::HTriangle>()) {
    if (count > 1)
        FUN_1419f51c0(data, 0, count - 1, cmpLess);
}

// src: PC_PDB_2019 0x1419f34f0
void hkgpCgoInternal::flipEdge(EdgeInfo *e) {
    Edge edge = e->m_edge;
    Edge opposite = edge.link();
    Triangle *old[] = {edge.m_triangle, opposite.m_triangle};

    EdgeInfo *neighbors[4];
    Edge adjacent;
    adjacent.set(edge.m_triangle, edge.nextIndex());
    neighbors[0] = getEdgeInfo(adjacent);
    adjacent.set(edge.m_triangle, edge.prevIndex());
    neighbors[1] = getEdgeInfo(adjacent);
    adjacent.set(opposite.m_triangle, opposite.nextIndex());
    neighbors[2] = getEdgeInfo(adjacent);
    adjacent.set(opposite.m_triangle, opposite.prevIndex());
    neighbors[3] = getEdgeInfo(adjacent);

    // The first pair loses the diagonal and the opposite corners gain it.
    VertexInfo *vertices[4];
    vertices[0] = &m_vertices[edge.start()];
    vertices[1] = &m_vertices[opposite.start()];
    vertices[2] = &m_vertices[edge.apex()];
    vertices[3] = &m_vertices[opposite.apex()];

    edge = m_topology.flipEdge(e->m_edge);
    opposite = edge.link();
    setEdgeInfo(edge, e);
    setEdgeInfo(edge.next(), neighbors[1]);
    setEdgeInfo(edge.prev(), neighbors[2]);
    setEdgeInfo(opposite.next(), neighbors[3]);
    setEdgeInfo(opposite.prev(), neighbors[0]);
    updatePlane(edge.m_triangle);
    updatePlane(edge.link().m_triangle);

    vertices[0]->m_ring.removeAtAndCopy(vertices[0]->m_ring.indexOf(old[1]));
    vertices[1]->m_ring.removeAtAndCopy(vertices[1]->m_ring.indexOf(old[0]));
    vertices[2]->m_ring.pushBack(old[1]);
    vertices[3]->m_ring.pushBack(old[0]);
    {
        const int count = vertices[2]->m_ring.getSize();
        sortRing(vertices[2]->m_ring.begin(), count);
    }
    {
        const int count = vertices[3]->m_ring.getSize();
        sortRing(vertices[3]->m_ring.begin(), count);
    }

    hkArray<HTriangle> ring01;
    FUN_1419f4660(vertices[0]->m_ring, vertices[1]->m_ring, ring01);
    hkArray<HTriangle> ring23;
    FUN_1419f4660(vertices[2]->m_ring, vertices[3]->m_ring, ring23);
    hkArray<HTriangle> ring;
    FUN_1419f4660(ring01, ring23, ring);
    for (int i = 0; i < ring.getSize(); ++i) {
        invalidateEdgeInfo(m_triangles[int(ring[i].m_triangle->m_index)].m_edges[0]);
        invalidateEdgeInfo(m_triangles[int(ring[i].m_triangle->m_index)].m_edges[1]);
        invalidateEdgeInfo(m_triangles[int(ring[i].m_triangle->m_index)].m_edges[2]);
    }
}
}   // namespace f4m_1419f34f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
