// src/f4staging/f4blk_141970000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14197a430
namespace f4m_14197a430 {
namespace hkgpIndexedMeshDefinitions {
struct Vertex {
    Vertex *m_next, *m_prev;
    hkUlong m_index;
};
struct Triangle {
    Triangle *m_next, *m_prev;
    Vertex *m_vertices[3];
    hkUlong m_links[3];
    hkUlong m_index;
    int m_set, m_material, m_flags, m_lidx;
    enum { Invalid = 8 };
    static bool isInvalid(int flags) {
        const int masked = flags & Invalid;
        return (masked & hkUint8(masked)) != 0;
    }
    Triangle *linkedTriangle(int edge) const {
        return reinterpret_cast<Triangle *>(m_links[edge] & ~hkUlong(3));
    }
};
struct EdgeBase {
    Triangle *m_triangle;
    unsigned m_index;
    Triangle *neighbor() const { return m_triangle->linkedTriangle(int(m_index)); }
    EdgeBase(Triangle *triangle, int index) : m_triangle(triangle), m_index(index) {}
};
struct Edge : EdgeBase {
    Edge(const EdgeBase &edge) : EdgeBase(edge) {}
};
} // namespace hkgpIndexedMeshDefinitions
using namespace hkgpIndexedMeshDefinitions;
struct EdgeIterator;
// The iterator is the only argument to the out-of-line next method.
extern void FUN_14180ff80(EdgeIterator *self);

struct TriangleIterator {
    Triangle *m_current;
    TriangleIterator(Triangle *triangle) : m_current(triangle) {}
    operator const TriangleIterator *() const { return m_current ? this : 0; }
    void operator++() { m_current = m_current->m_next; }
};
struct EdgeIterator : Edge {
    Vertex *start() const { return m_triangle->m_vertices[int(m_index)]; }
    Vertex *end() const { return m_triangle->m_vertices[(hkLong(9) >> (2 * m_index)) & 3]; }
    bool bound() const { return m_triangle->linkedTriangle(int(m_index)) != 0; }
    static int compare(Vertex *a, Vertex *b) {
        return a->m_index < b->m_index ? -1 : a->m_index > b->m_index ? 1 : 0;
    }
    bool skip() const {
        Vertex *to = end();
        Vertex *from = start();
        int order = compare(from, to);
        if (order < 0)
            return false;
        return order > 0 && bound();
    }
    EdgeIterator(Triangle *first) : Edge(EdgeBase(first, 0)) {
        if (first && skip())
            FUN_14180ff80(this);
    }
    const EdgeIterator *valid(Triangle *current) const { return current ? this : 0; }
    void advance(Triangle *&current) {
        if (current) {
            FUN_14180ff80(this);
            current = m_triangle;
        }
    }
};
template <typename T> struct MeshList {
    void *m_allocator;
    T *m_first;
    int m_size;
};
class hkgpIndexedMesh : public hkReferencedObject {
  public:
    struct EdgeBarrier {
        virtual ~EdgeBarrier();
        virtual bool isBlocked(Edge edge) const = 0;
    };
    struct SetInfos {
        hkArray<int> m_links;
    };
    MeshList<Vertex> m_vertices;
    MeshList<Triangle> m_triangles;
    char m_vertexAndEdgeMaps[40];
    hkArray<hkUlong> m_invalidTriangles;
    hkUlong m_nakedEdges;
    hkArray<SetInfos> m_sets;
    void computeSets(const EdgeBarrier &barriers);
};

// src: PC_PDB_2019 0x14197a430
void hkgpIndexedMesh::computeSets(const EdgeBarrier &barriers) {
    m_sets.clear();
    Triangle *other;
    for (TriangleIterator it(m_triangles.m_first); it; ++it)
        it.m_current->m_set = -1;
    for (TriangleIterator it(m_triangles.m_first); it; ++it) {
        if (it.m_current->m_set != -1)
            continue;
        hkArray<Triangle *> stack;
        stack.pushBack(it.m_current);
        const int set = m_sets.getSize();
        m_sets.expandOne();
        do {
            Triangle *triangle = stack.back();
            stack.popBack();
            if (triangle->m_set == -1) {
                triangle->m_set = set;
                for (int i = 0; i < 3; ++i) {
                    EdgeBase edge(triangle, i);
                    if (!(triangle->m_flags & (1 << i)) && edge.neighbor() &&
                        !barriers.isBlocked(EdgeBase(triangle, i))) {
                        other = edge.neighbor();
                        stack.pushBack(other);
                    }
                }
            }
        } while (stack.getSize() > 0);
    }
    {
        EdgeIterator it(m_triangles.m_first);
        Triangle *triangle = it.m_triangle;
        while (it.valid(triangle)) {
            other = triangle->linkedTriangle(int(it.m_index));
            if (other) {
                const int otherSet = other->m_set;
                if (triangle->m_set != otherSet && !Triangle::isInvalid(triangle->m_flags | other->m_flags)) {
                    hkArray<int> &links = m_sets[triangle->m_set].m_links;
                    hkArray<int> &otherLinks = m_sets[otherSet].m_links;
                    if (links.indexOf(other->m_set) == -1)
                        links.pushBack(other->m_set);
                    if (otherLinks.indexOf(triangle->m_set) == -1)
                        otherLinks.pushBack(triangle->m_set);
                }
            }
            it.advance(triangle);
        }
    }
}
}   // namespace f4m_14197a430

// @f4 0x14197a880
namespace f4m_14197a880 {
namespace hkgpIndexedMeshDefinitions {
    struct Vertex;
    struct Edge;
    struct Triangle {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        hkUlong m_links[3];
        hkUint64 m_index;
        int m_set, m_material, m_flags, m_lidx;
    };
}
template<class E, class V, class T, class A> class hkgpAbstractMesh : public hkReferencedObject {
public:
    template<class Item> struct List { void* m_allocator; Item* m_first; int m_size; };
    List<V> m_vertices;
    List<T> m_triangles;
    struct TriangleIterator {
        T* m_current;
        TriangleIterator(T* first) : m_current(first) {}
        operator const void*() const { return m_current ? this : 0; }
        T* operator->() const { return m_current; }
        void next() { m_current = m_current->m_next; }
    };
};
class hkgpIndexedMesh : public hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator> {
public:
    void getSetVertices(int set, hkArray<hkgpIndexedMeshDefinitions::Vertex*>& vertices) const;
};
// src: PC_PDB_2019 0x14197a880
void hkgpIndexedMesh::getSetVertices(int set, hkArray<hkgpIndexedMeshDefinitions::Vertex*>& vertices) const {
    hkPointerMap<hkgpIndexedMeshDefinitions::Vertex*, int> vMap;
    vMap.reserve(1024);
    for (TriangleIterator ti(m_triangles.m_first); ti; ti.next()) {
        if (ti->m_set == set) {
            for (int i = 0; i < 3; ++i) {
                hkgpIndexedMeshDefinitions::Vertex* vertex = ti->m_vertices[i];
                if (!vMap.getWithDefault(vertex, 0)) {
                    vertices.pushBack(vertex);
                    vMap.insert(vertex, 1);
                }
            }
        }
    }
}
}   // namespace f4m_14197a880
