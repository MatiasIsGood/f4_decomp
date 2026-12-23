// src/f4staging/f4blk_141970000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141979050
namespace f4m_141979050 {
namespace hkgpIndexedMeshDefinitions {
struct Vertex {
    Vertex *m_next, *m_prev;
    hkUlong m_index;
    int m_lidx, m_numRefs;
};
struct Triangle {
    Triangle *m_next, *m_prev;
    Vertex *m_vertices[3];
    hkUlong m_links[3];
    Triangle *neighbor(int edgeIndex, unsigned &oppositeIndex) const {
        hkUlong link = m_links[edgeIndex];
        oppositeIndex = static_cast<unsigned>(link) & 3;
        return reinterpret_cast<Triangle *>(link & ~hkUlong(3));
    }
    void setVertices(Vertex *a, Vertex *b, Vertex *c) {
        m_vertices[0] = a;
        m_vertices[1] = b;
        m_vertices[2] = c;
    }
};
struct Edge {
    Triangle *m_triangle;
    unsigned m_index;
    Edge(Triangle *triangle = 0, unsigned index = 0) : m_triangle(triangle), m_index(index) {}
    Edge next() const { return Edge(m_triangle, (9 >> (2 * m_index)) & 3); }
    Edge prev() const { return Edge(m_triangle, (18 >> (2 * m_index)) & 3); }
    Vertex *start() const { return m_triangle->m_vertices[int(m_index)]; }
    Vertex *apex() const { return m_triangle->m_vertices[(hkLong(18) >> hkLong(2 * m_index)) & 3]; }
    Edge link() const {
        Edge other;
        other.m_triangle = m_triangle->neighbor(int(m_index), other.m_index);
        return other;
    }
    hkUlong packed() const { return reinterpret_cast<hkUlong>(m_triangle) + m_index; }
    void bind(const Edge &other) const {
        m_triangle->m_links[int(m_index)] = other.packed();
        if (other.m_triangle) other.m_triangle->m_links[int(other.m_index)] = packed();
    }
};
}
using namespace hkgpIndexedMeshDefinitions;
class hkgpIndexedMesh {
public:
    Edge flipEdge(Edge edge);
};

// src: PC_PDB_2019 0x141979050
Edge hkgpIndexedMesh::flipEdge(Edge edge) {
    Edge opposite = edge.link();
    Triangle *left = edge.m_triangle, *right = opposite.m_triangle;
    Edge leftNext = edge.next().link(), leftPrev = edge.prev().link();
    Edge rightNext = opposite.next().link(), rightPrev = opposite.prev().link();
    Vertex *a = edge.start(), *b = opposite.start();
    Vertex *c = edge.apex(), *d = opposite.apex();
    --a->m_numRefs;
    --b->m_numRefs;
    ++c->m_numRefs;
    ++d->m_numRefs;
    left->setVertices(d, c, a);
    right->setVertices(c, d, b);
    Edge(left, 0).bind(Edge(right, 0));
    Edge(left, 1).bind(leftPrev);
    Edge(left, 2).bind(rightNext);
    Edge(right, 1).bind(rightPrev);
    Edge(right, 2).bind(leftNext);
    return Edge(left, 0);
}
}   // namespace f4m_141979050

// @f4 0x141979670
namespace f4m_141979670 {
// src: PC_PDB_2019 0x141979670

namespace hkgpIndexedMeshDefinitions
{
    struct Triangle;

    struct Vertex
    {
        char  m_pad00[0x1c];
        int   m_numTriangles;      // +0x1c
    };

    struct Triangle
    {
        Triangle* m_next;          // +0x00
        char      m_pad08[0x08];
        Vertex*   m_vertices[3];   // +0x10
    };

    struct Edge
    {
        Edge() {}
        Edge(Triangle* t, int i) : m_triangle(t), m_index(i) {}
        Edge next() const { return Edge(m_triangle, (9 >> (m_index + m_index)) & 3); }
        Triangle* m_triangle;      // +0x00
        int       m_index;         // +0x08
    };
}

namespace hkgpIndexedMeshInternals
{
    class TriangleSortLess
    {
    public:
        bool operator()(const hkgpIndexedMeshDefinitions::Triangle*,
                        const hkgpIndexedMeshDefinitions::Triangle*) const;
    };
}

namespace hkAlgorithm
{
    template <typename T, typename LESS>
    void quickSortRecursive(T* elems, int first, int last, LESS less);
}

struct TriIter
{
    TriIter(hkgpIndexedMeshDefinitions::Triangle* t) : m_t(t) {}
    operator const void*() const { return m_t ? this : 0; }
    hkgpIndexedMeshDefinitions::Triangle* m_t;
};

class hkgpIndexedMesh
{
public:
    int  getReachableRing(hkgpIndexedMeshDefinitions::Edge edge,
                          hkArray<hkgpIndexedMeshDefinitions::Triangle*, hkContainerHeapAllocator>& ring) const;

    void getBothRings(hkgpIndexedMeshDefinitions::Edge edge,
                      hkArray<hkgpIndexedMeshDefinitions::Triangle*, hkContainerHeapAllocator>& ring) const;

private:
    char m_pad00[0x30];
    hkgpIndexedMeshDefinitions::Triangle* m_triangles;   // +0x30
};

void hkgpIndexedMesh::getBothRings(hkgpIndexedMeshDefinitions::Edge edge,
                                   hkArray<hkgpIndexedMeshDefinitions::Triangle*, hkContainerHeapAllocator>& ring) const
{
    hkgpIndexedMeshInternals::TriangleSortLess sortLess;

    hkgpIndexedMeshDefinitions::Triangle* tri = edge.m_triangle;
    hkgpIndexedMeshDefinitions::Vertex* v0 = tri->m_vertices[edge.m_index];
    hkgpIndexedMeshDefinitions::Vertex* v1 = tri->m_vertices[(9 >> (edge.m_index + edge.m_index)) & 3];

    ring.clear();
    ring.reserve(v1->m_numTriangles + v0->m_numTriangles);

    bool ok0 = (v0->m_numTriangles == getReachableRing(edge, ring));

    bool ok1 = (v1->m_numTriangles == getReachableRing(edge.next(), ring));

    if (!ok0 || !ok1)
    {
        for (TriIter it(m_triangles); it; it.m_t = it.m_t->m_next)
        {
            hkgpIndexedMeshDefinitions::Triangle* t = it.m_t;
            if (t->m_vertices[0] == v0 || t->m_vertices[0] == v1 ||
                t->m_vertices[1] == v0 || t->m_vertices[1] == v1 ||
                t->m_vertices[2] == v0 || t->m_vertices[2] == v1)
            {
                ring.pushBack(t);
            }
        }
    }

    if (ring.getSize() > 1)
        hkAlgorithm::quickSortRecursive(ring.begin(), 0, ring.getSize() - 1, sortLess);

    for (int ti = 0; ti < ring.getSize() - 1; ++ti)
    {
        if (ring[ti] == ring[ti + 1])
        {
            ring.removeAtAndCopy(ti);
            --ti;
        }
    }
}
}   // namespace f4m_141979670

// @f4 0x141979a20
namespace f4m_141979a20 {
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

namespace hkGeometryProcessing
{
template <typename T, const int N, typename Allocator = hkContainerHeapAllocator>
struct PoolAllocator
{
    struct Item
    {
        uint8_t m_data[sizeof(T)];
        __declspec(align(16)) void* m_pool;
    };
    struct Pool
    {
        Item m_items[N];
        Item* m_free;
        Pool* m_links[2];
        int m_used;
    };
    PoolAllocator() : m_firstPool(0) {}
    void release(T* object)
    {
        if (object)
        {
            Item* item = (Item*)object;
            Pool* pool = (Pool*)item->m_pool;
            if (0 == --pool->m_used)
                releasePool(pool);
        }
    }
    void releasePool(Pool* pool)
    {
        hkMemoryAllocator& allocator = DAT_14382a4d0;
        if (pool->m_links[0])
            pool->m_links[0]->m_links[1] = pool->m_links[1];
        else
            m_firstPool = pool->m_links[1];
        if (pool->m_links[1])
            pool->m_links[1]->m_links[0] = pool->m_links[0];
        allocator.blockFree(pool, sizeof(Pool));
    }
    Pool* m_firstPool;
};
}

namespace hkgpAbstractMeshDefinitions
{
typedef unsigned __int64 Uid;

template <typename T, typename BASE, typename ALLOCATOR = hkGeometryProcessing::PoolAllocator<T, 32> >
struct List
{
    struct Item : public BASE
    {
        T* next() const { return m_next; }
        T*& next() { return m_next; }
        T* prev() const { return m_prev; }
        T*& prev() { return m_prev; }
        Item() : BASE() {}
    protected:
        Item(const Item& other) : BASE(other) {}
    private:
        T* m_next;
        T* m_prev;
    };
    List() : m_allocator(), m_used(0), m_numUsed(0), m_uid(0) {}
    void release(T* item)
    {
        T* n = item->next();
        T* p = item->prev();
        if (n)
            n->prev() = p;
        if (p)
            p->next() = n;
        else
            m_used = n;
        --m_numUsed;
        m_allocator.release(item);
    }
    ALLOCATOR m_allocator;
    T* m_used;
    int m_numUsed;
    unsigned int m_uid;
};

template <typename VERTEX, typename BASE>
struct Vertex : public List<VERTEX, BASE>::Item
{
    typedef typename List<VERTEX, BASE>::Item tBase;
};

template <typename TRIANGLE, typename BASE, typename VERTEX>
struct Triangle : public List<TRIANGLE, BASE>::Item
{
    typedef typename List<TRIANGLE, BASE>::Item tBase;
    VERTEX vertex(int i) const { return m_vertices[i]; }
    VERTEX& vertex(int i) { return m_vertices[i]; }
    Uid link(int i) const { return m_links[i]; }
    Uid& link(int i) { return m_links[i]; }
private:
    VERTEX m_vertices[3];
    Uid m_links[3];
};
}

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename ALLOCATOR = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef ALLOCATOR Allocator;
    typedef TRIANGLE Triangle;
    typedef VERTEX Vertex;
    typedef EDGE Edge;
    typedef hkGeometryProcessing::PoolAllocator<VERTEX, 32, ALLOCATOR> VertexPoolAllocator;
    typedef hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, ALLOCATOR> TrianglePoolAllocator;
    typedef hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase, VertexPoolAllocator> VertexList;
    typedef hkgpAbstractMeshDefinitions::List<TRIANGLE, typename TRIANGLE::tBase, TrianglePoolAllocator> TriangleList;
    VertexList m_vertices;
    TriangleList m_triangles;
};

namespace hkgpIndexedMeshDefinitions
{
struct VertexBase
{
};
struct BaseTriangle
{
};
struct Vertex;
struct Triangle;
struct Edge;
}

namespace hkgpIndexedMeshDefinitions
{
struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBase>
{
    unsigned __int64 m_index;
    int m_lidx;
    int m_numRefs;
};

struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, BaseTriangle, Vertex*>
{
    unsigned __int64 m_index;
    int m_set;
    int m_material;
    int m_flags;
    int m_lidx;
};

struct Edge
{
    Edge(Triangle* triangle, int index) : m_index(index), m_triangle(triangle) {}
    Edge(unsigned __int64 uid) : m_index((int)(uid & 3)), m_triangle((Triangle*)(uid & ~(unsigned __int64)3)) {}
    Edge link() const { return Edge(m_triangle->link(m_index)); }
    bool isNaked() const { return (m_triangle->link(m_index) & ~(unsigned __int64)3) == 0; }
    void unbind()
    {
        if (!isNaked())
        {
            Edge l = link();
            l.m_triangle->link(l.m_index) = 0;
        }
        m_triangle->link(m_index) = 0;
    }
    int m_index;
    Triangle* m_triangle;
};
}

class hkgpIndexedMesh : public hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>
{
public:
    struct IVertexRemoval
    {
        virtual ~IVertexRemoval() {}
        virtual void vertexRemoved(hkgpIndexedMeshDefinitions::Vertex*) {}
    };
    struct ITriangleRemoval : public IVertexRemoval
    {
        virtual void triangleRemoved(hkgpIndexedMeshDefinitions::Triangle*) {}
    };
    void removeTriangle(hkgpIndexedMeshDefinitions::Triangle* triangle, ITriangleRemoval* itrf);
};

// src: PC_PDB_2019 0x141979a20
void hkgpIndexedMesh::removeTriangle(hkgpIndexedMeshDefinitions::Triangle* triangle, ITriangleRemoval* itrf)
{
    if (itrf)
        itrf->triangleRemoved(triangle);

    for (int i = 0; i < 3; ++i)
    {
        Edge(triangle, i).unbind();

        if (--triangle->vertex(i)->m_numRefs == 0)
        {
            if (itrf)
                itrf->vertexRemoved(triangle->vertex(i));
            m_vertices.release(triangle->vertex(i));
        }
    }

    m_triangles.release(triangle);
}
}   // namespace f4m_141979a20

// @f4 0x141979bf0
namespace f4m_141979bf0 {
namespace hkgpIndexedMeshDefinitions
{
struct Vertex;
struct Triangle
{
    // src: reasoned names from the mesh adjacency layout
    Vertex* m_vertices[3];
    Triangle* m_prev;
    Triangle* m_next;
    hkUlong m_neighbors[3];
    hkUlong m_userData;
    int m_material;
    int m_set;
    unsigned int m_flags;

    enum { STRIP_VISITED = 0x10 };
};

struct Edge
{
    // src: reasoned names from the triangle pointer and local edge index
    Triangle* m_triangle;
    int m_index;

    Edge(Triangle* triangle, int index) : m_triangle(triangle), m_index(index)
    {
    }

    explicit Edge(hkUlong neighbor)
    {
        m_index = static_cast<int>(neighbor) & 3;
        m_triangle = reinterpret_cast<Triangle*>(neighbor & ~hkUlong(3));
    }

    Edge next() const
    {
        return Edge(m_triangle, (9 >> (2 * m_index)) & 3);
    }

    Edge prev() const
    {
        return Edge(m_triangle, (0x12 >> (2 * m_index)) & 3);
    }

    Edge link() const
    {
        return Edge(m_triangle->m_neighbors[m_index]);
    }
};
}

class hkgpIndexedMesh
{
public:
    // src: PC_PDB_2019 0x141979bf0
    struct StripConfig
    {
        int m_minLength;
        int m_maxLength;
        int m_searchPasses;
    };

    void growStrip(hkgpIndexedMeshDefinitions::Edge root,
                   hkArray<hkgpIndexedMeshDefinitions::Edge, hkContainerHeapAllocator>& strip,
                   const StripConfig& config) const;
};

// src: PC_PDB_2019 0x141979bf0
void hkgpIndexedMesh::growStrip(
    hkgpIndexedMeshDefinitions::Edge root,
    hkArray<hkgpIndexedMeshDefinitions::Edge, hkContainerHeapAllocator>& strip,
    const StripConfig& config) const
{
    using hkgpIndexedMeshDefinitions::Triangle;

    const int set = root.m_triangle->m_set;
    strip.clear();
    strip.pushBack(root);
    root.m_triangle->m_flags |= Triangle::STRIP_VISITED;

    while (strip.getSize() + 2 < config.m_maxLength)
    {
        if (strip.getSize() & 1)
        {
            root = root.next().link();
        }
        else
        {
            root = root.prev().link();
        }
        if (!root.m_triangle || (root.m_triangle->m_flags & Triangle::STRIP_VISITED) ||
            root.m_triangle->m_set != set)
        {
            break;
        }

        strip.pushBack(root);
        root.m_triangle->m_flags |= Triangle::STRIP_VISITED;
    }
}
}   // namespace f4m_141979bf0
