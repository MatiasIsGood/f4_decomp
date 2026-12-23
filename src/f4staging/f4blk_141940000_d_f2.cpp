// src/f4staging/f4blk_141940000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14194d900
namespace f4m_14194d900 {
struct hkgpMeshBase {
    struct Vertex;
    struct Triangle;
    struct Edge;
};

struct hkgpMeshBase::Vertex {
    Vertex *m_next, *m_prev;
    hkVector4f m_source, m_position;
};

struct hkgpMeshBase::Triangle {
    Triangle *m_next, *m_prev;
    Vertex *m_vertices[3];
    hkUlong m_links[3];
    hkVector4f m_plane;
    int m_partId;
};

struct hkgpMeshBase::Edge {
    Triangle *m_triangle;
    int m_index;
    Triangle *opposite() const {
        return reinterpret_cast<Triangle *>(m_triangle->m_links[m_index] & ~hkUlong(3));
    }
    Vertex *start() const { return m_triangle->m_vertices[m_index]; }
    // Two bits per edge encode the next and previous vertex indices.
    Vertex *end() const { return m_triangle->m_vertices[(hkLong(9) >> (m_index * 2)) & 3]; }
    Vertex *apex() const { return m_triangle->m_vertices[(hkLong(18) >> (m_index * 2)) & 3]; }
    Edge nextEdge() const {
        Edge e = {m_triangle, (9 >> (m_index * 2)) & 3};
        return e;
    }
    // The two low bits of the link identify the edge on the other triangle.
    Edge twin() const {
        const hkUlong link = m_triangle->m_links[m_index];
        Edge other;
        other.m_index = int(link & 3);
        other.m_triangle = reinterpret_cast<Triangle *>(link & ~hkUlong(3));
        return other;
    }
};

template <class E, class V, class T, class A> class hkgpAbstractMesh : public hkReferencedObject {
  public:
    template <class Item> struct List {
        void *m_allocator;
        Item *m_first;
        int m_size;
    };
    List<V> m_vertices;
    List<T> m_triangles;
    class TriangleIterator {
        T *m_current;

      public:
        TriangleIterator(T *t) : m_current(t) {}
        operator const void *() const { return m_current ? this : 0; }
        T *operator->() const { return m_current; }
        void operator++() { m_current = m_current->m_next; }
    };
    struct EdgeIterator {
        E m_edge;

        static int compare(const V *a, const V *b) {
            for (int i = 0; i < 3; ++i) {
                if (a->m_position(i) < b->m_position(i))
                    return -1;
                if (a->m_position(i) > b->m_position(i))
                    return 1;
            }
            return 0;
        }
        EdgeIterator(E first) : m_edge(first) {
            if (m_edge.m_triangle && compare(m_edge.start(), m_edge.end()) > 0 && m_edge.opposite())
                FUN_141973900(this);
        }
        operator const void *() const { return m_edge.m_triangle ? this : 0; }
        EdgeIterator &operator++() {
            if (m_edge.m_triangle)
                FUN_141973900(this);
            return *this;
        }
    };
    EdgeIterator getEdgeIterator() const {
        E first = {m_triangles.m_first, 0};
        return EdgeIterator(first);
    }
};

typedef hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle,
                         hkContainerHeapAllocator>::EdgeIterator Iterator;
typedef hkgpMeshBase::Edge Edge;

// The edge iterator is the sole argument of the advancement method.
// @f4-second-body 0x141973900
void FUN_141973900(Iterator *self) {
    Edge &edge = self->m_edge;
    if (!self->m_edge.m_triangle)
        return;
    for (;;) {
        do {
            self->m_edge = self->m_edge.nextEdge();
        } while (edge.m_index && Iterator::compare(edge.start(), edge.end()) > 0 &&
                 edge.opposite());
        if (edge.m_index && !(Iterator::compare(edge.start(), edge.end()) > 0 && edge.opposite()))
            return;
        // Wrapping to index zero exhausts this triangle.
        Edge first = {edge.m_triangle->m_next, 0};
        edge = first;
        if (!edge.m_triangle ||
            !(Iterator::compare(edge.start(), edge.end()) > 0 && edge.opposite()))
            return;
    }
}
class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex,
                                         hkgpMeshBase::Triangle, hkContainerHeapAllocator> {
  public:
    int setPartIdAsConvexQuads(float minCosAngle);
};

// src: PC_PDB_2019 0x14194d900
int hkgpMesh::setPartIdAsConvexQuads(float minCosAngle) {
    for (TriangleIterator t(m_triangles.m_first); t; ++t)
        t->m_partId = -1;
    int i = 0;
    for (EdgeIterator it = getEdgeIterator(); it; ++it) {
        const hkgpMeshBase::Edge &edge = it.m_edge;
        hkgpMeshBase::Triangle *triangle = edge.m_triangle;
        hkgpMeshBase::Triangle *other = edge.opposite();
        const hkVector4f &normal = triangle->m_plane;
        if (other && triangle->m_partId == -1 && other->m_partId == -1 &&
            other->m_plane.dot<3>(normal).isGreaterEqual(hkSimdFloat32::fromFloat(minCosAngle))) {
            // Test the two new corners across the other diagonal.
            const hkgpMeshBase::Vertex *quad[4] = {edge.start(), edge.end(), edge.apex(),
                                                   edge.twin().apex()};
            hkVector4f first, second;
            {
                const hkVector4f &q = quad[1]->m_position, &p = quad[3]->m_position,
                                 &origin = quad[2]->m_position;
                hkVector4f u, v;
                u.setSub(p, origin);
                v.setSub(q, origin);
                first.setCross(u, v);
            }
            {
                const hkVector4f &q = quad[0]->m_position, &p = quad[2]->m_position,
                                 &origin = quad[3]->m_position;
                hkVector4f u, v;
                u.setSub(p, origin);
                v.setSub(q, origin);
                second.setCross(u, v);
            }
            if (first.dot<3>(normal).isGreaterZero() && second.dot<3>(normal).isGreaterZero())
                triangle->m_partId = other->m_partId = i++;
        }
    }
    for (TriangleIterator t(m_triangles.m_first); t; ++t)
        if (t->m_partId == -1)
            t->m_partId = i++;
    return i;
}
}   // namespace f4m_14194d900
