// src/f4staging/f4blk_141940000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141949440
namespace f4m_141949440 {
// src: PC_PDB_2019 (mesh and allocator symbols)
namespace hkgpMeshBase
{
struct BaseVertex;
struct Vertex;
struct Triangle;
struct Edge;
}

namespace hkGeometryProcessing
{
template <class T, int BlockSize, class Allocator>
struct PoolAllocator
{
    struct Pool;
    Pool* m_pools;
    T* m_free;
};
}

namespace hkgpAbstractMeshDefinitions
{
template <class T, class Base, class Allocator>
struct List
{
    struct Item;
    T* allocate(const T& source);

    T* m_head;
    Allocator m_allocator;
};
}

namespace hkgpMeshBase
{
struct Triangle
{
    Triangle* m_next; // src: reasoned from the list links
    Triangle* m_prev;
    Vertex* m_vertices[3]; // src: reasoned from the three triangle corners
    uintptr_t m_links[3]; // src: reasoned from the packed neighboring edges

    void setVertices(Vertex* const& a, Vertex* const& b, Vertex* const& c)
    {
        m_vertices[0] = a;
        m_vertices[1] = b;
        m_vertices[2] = c;
    }
};

struct Edge
{
    Triangle* m_triangle;
    int m_index;

    Edge() : m_triangle(0), m_index(0) {}
    Edge(Triangle* triangle, int index) : m_triangle(triangle), m_index(index) {}
    explicit Edge(uintptr_t link)
    {
        m_index = static_cast<int>(link) & 3;
        m_triangle = reinterpret_cast<Triangle*>(link & ~uintptr_t(3));
    }

    static int nextIndex(int index)
    {
        return (0x12 >> (2 * index)) & 3;
    }

    Edge next() const
    {
        return Edge(m_triangle, nextIndex(m_index));
    }

    Edge link() const
    {
        return Edge(m_triangle->m_links[m_index]);
    }

    Vertex*& start() const
    {
        return m_triangle->m_vertices[m_index];
    }

    Vertex*& end() const
    {
        return m_triangle->m_vertices[(hkLong(0x12) >> (2 * m_index)) & 3];
    }

    Vertex*& apex() const
    {
        return m_triangle->m_vertices[(hkLong(9) >> (2 * m_index)) & 3];
    }

    uintptr_t packed() const
    {
        return reinterpret_cast<uintptr_t>(m_triangle) + static_cast<unsigned int>(m_index);
    }

    void bind(const Edge& other) const
    {
        m_triangle->m_links[m_index] = other.packed();
        if (other.m_triangle)
            other.m_triangle->m_links[other.m_index] = packed();
    }
};
}

template <class Edge, class Vertex, class Triangle, class Allocator>
class hkgpAbstractMesh
{
    typedef hkgpAbstractMeshDefinitions::List<
        Vertex, hkgpMeshBase::BaseVertex, hkGeometryProcessing::PoolAllocator<Vertex, 32, Allocator>
    > VertexList;
    typedef hkgpAbstractMeshDefinitions::List<
        Triangle, typename VertexList::Item, hkGeometryProcessing::PoolAllocator<Triangle, 32, Allocator>
    > TriangleList;

public:
    virtual ~hkgpAbstractMesh();

protected:
    Allocator* m_allocator; // src: reasoned from the mesh allocation context
    VertexList m_vertices;
    TriangleList m_triangles;
};

class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle,
                                        hkContainerHeapAllocator>
{
public:
    hkgpMeshBase::Edge splitEdge(hkgpMeshBase::Edge edge, hkgpMeshBase::Vertex* vertex, bool updatePlanes);
    bool updatePlane(hkgpMeshBase::Triangle* triangle);
};

using hkgpMeshBase::Edge;
using hkgpMeshBase::Triangle;

extern Edge DAT_145b07e60; // src: PC_PDB_2019, empty edge
extern unsigned int DAT_145b07e70; // src: reasoned from the empty edge initialization flag

// src: PC_PDB_2019 0x141949440
Edge hkgpMesh::splitEdge(Edge edge, hkgpMeshBase::Vertex* vertex, bool updatePlanes)
{
    const uintptr_t oppositeLink = edge.m_triangle->m_links[edge.m_index];
    if ((oppositeLink & ~uintptr_t(3)) == 0)
    {
        Triangle* first = m_triangles.allocate(*edge.m_triangle);
        first->setVertices(vertex, edge.end(), edge.start());
        edge.start() = vertex;

        Edge(first, 1).bind(edge.next().link());
        Edge(first, 0).bind(edge.next());
        const unsigned int flags = DAT_145b07e70;
        if ((flags & 1) == 0)
        {
            DAT_145b07e70 = flags | 1;
            DAT_145b07e60.m_triangle = 0;
            DAT_145b07e60.m_index = 0;
        }
        Edge(first, 2).bind(DAT_145b07e60);

        if (updatePlanes)
        {
            updatePlane(first);
            updatePlane(edge.m_triangle);
        }
    }
    else
    {
        Edge opposite;
        opposite.m_index = static_cast<int>(oppositeLink) & 3;
        opposite.m_triangle = reinterpret_cast<Triangle*>(oppositeLink / 4 * 4);
        Triangle* first = m_triangles.allocate(*edge.m_triangle);
        Triangle* second = m_triangles.allocate(*opposite.m_triangle);
        first->setVertices(vertex, edge.end(), opposite.apex());
        second->setVertices(vertex, opposite.end(), edge.apex());
        edge.start() = vertex;
        opposite.start() = vertex;

        Edge(first, 1).bind(edge.next().link());
        const Edge oppositeNext = opposite.next();
        Edge(second, 1).bind(oppositeNext.link());
        Edge(first, 0).bind(edge.next());
        Edge(second, 0).bind(oppositeNext);
        Edge(first, 2).bind(opposite);
        Edge(second, 2).bind(edge);

        if (updatePlanes)
        {
            updatePlane(first);
            updatePlane(second);
            updatePlane(edge.m_triangle);
            updatePlane(opposite.m_triangle);
        }
    }

    return edge.next();
}
}   // namespace f4m_141949440

// @f4 0x1419497a0
namespace f4m_1419497a0 {
namespace hkgpMeshBase
{
    struct Edge
    {
        unsigned __int64 first;
        unsigned __int64 second;
    };

    struct Vertex;
}

struct VertexFields
{
    char pad0[0x20];
    hkVector4f m_position; // src: PDB 1.10.155
    char pad1[0x10];
    hkVector4f m_data; // src: PDB 1.10.155
};

class hkgpMesh
{
public:
    char pad0[0x10];
    char m_vertices[1];

    hkgpMeshBase::Edge splitEdge(hkgpMeshBase::Edge edge, hkVector4f const& position, bool updatePlanes); // src: PC_PDB_2019 0x1419497a0
};

extern "C" hkgpMeshBase::Vertex* FUN_141965a70(void* vertices);
extern "C" void FUN_141949440(hkgpMesh* mesh, hkgpMeshBase::Edge* result, hkgpMeshBase::Edge edge, hkgpMeshBase::Vertex* vertex, bool updatePlanes);

hkgpMeshBase::Edge hkgpMesh::splitEdge(hkgpMeshBase::Edge edge, hkVector4f const& position, bool updatePlanes)
{
    hkgpMeshBase::Vertex* vertex = FUN_141965a70(&this->m_vertices);
    VertexFields* vertexFields = reinterpret_cast<VertexFields*>(vertex);
    vertexFields->m_data.m_quad = _mm_setzero_ps();
    vertexFields->m_position = position;
    hkgpMeshBase::Edge edgeCopy = edge;
    hkgpMeshBase::Edge result;
    FUN_141949440(this, &result, edgeCopy, vertex, updatePlanes);
    return result;
}
}   // namespace f4m_1419497a0

// @f4 0x141949820
namespace f4m_141949820 {
// Havok geometry-processing mesh (Common/Internal/GeometryProcessing/Mesh/hkgpMesh.h) and its topology
// (Common/Internal/GeometryProcessing/Topology/hkgpTopology.h); the Edge is the one verified in bindSides 0x1419664b0.

namespace hkgpMeshBase
{
struct Edge;
struct Vertex;
struct Triangle;
}

namespace hkgpTopology
{
template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER>
struct Edge
{
    typedef unsigned __int64 Uid;

    Edge(TRIANGLE* t, int i) : m_triangle(t), m_index(i) {}
    // Q14: the index is decoded before the triangle (the game keeps the link in the triangle register and copies it for the index)
    Edge(Uid uid) { m_index = (int)(uid & 3); m_triangle = (TRIANGLE*)(uid & ~(Uid)3); }

    // Q14: the index is widened as unsigned in the uid (the game zero-extends it here, sign-extends it as a subscript)
    Uid uid() const { return (Uid)m_triangle + (unsigned int)m_index; }
    bool isValid() const { return m_triangle != 0; }
    EDGE link() const { return EDGE(m_triangle->m_links[m_index]); }
    void bind(const EDGE& e) const
    {
        m_triangle->m_links[m_index] = e.uid();
        if (e.isValid())
            e.m_triangle->m_links[e.m_index] = uid();
    }

    TRIANGLE* m_triangle;
    int m_index;
};
}

namespace hkgpMeshBase
{
// src: reasoned layout (list links first; position at +0x20, data at +0x40)
struct Vertex
{
    Vertex* m_prev;
    Vertex* m_next;
    hkVector4f m_source;
    hkVector4f m_position;
    hkVector4f m_normal;
    hkVector4f m_data;
    int m_refs;
    int m_tag;
};

// src: PC_PDB_2019 layout (size 112: the base's list links, vertices and edge links, then the fields from +0x40)
struct Triangle
{
    Triangle* m_prev;
    Triangle* m_next;
    Vertex* m_vertices[3];
    unsigned __int64 m_links[3];
    hkVector4f m_plane;
    int m_partId;
    int m_planeId;
    int m_material;
    unsigned __int64 m_tag;
    unsigned __int64 m_leafIdx;
};

struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
{
    typedef hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*> tBase;
    Edge(Triangle* t, int i) : tBase(t, i) {}
    Edge(tBase::Uid uid) : tBase(uid) {}
};
}

// src: reasoned layout (the abstract mesh's pooled vertex and triangle lists)
struct hkgpMeshVertexList
{
    void* m_firstPool;
    hkgpMeshBase::Vertex* m_used;
    int m_numUsed;
    unsigned m_uid;
};

struct hkgpMeshTriangleList
{
    void* m_firstPool;
    hkgpMeshBase::Triangle* m_used;
    int m_numUsed;
    unsigned m_uid;
};

class hkgpMesh : public hkReferencedObject
{
public:
    void splitTriangle(hkgpMeshBase::Triangle* triangle, const hkVector4f& position, bool updatePlanes);

    hkgpMeshVertexList m_vertices;
    hkgpMeshTriangleList m_triangles;
};

// List<Vertex,...>::allocate and List<Triangle,...>::allocate
hkgpMeshBase::Vertex* FUN_141965a70(hkgpMeshVertexList* list);
hkgpMeshBase::Triangle* FUN_1419657d0(hkgpMeshTriangleList* list, const hkgpMeshBase::Triangle& value);

// src: PC_PDB_2019 0x141949820
void hkgpMesh::splitTriangle(hkgpMeshBase::Triangle* triangle, const hkVector4f& position, bool updatePlanes)
{
    typedef hkgpMeshBase::Edge Edge;
    hkgpMeshBase::Vertex* vertex = FUN_141965a70(&m_vertices);
    vertex->m_data.setZero();
    vertex->m_position = position;

    hkgpMeshBase::Triangle* t1 = FUN_1419657d0(&m_triangles, *triangle);
    hkgpMeshBase::Triangle* t2 = FUN_1419657d0(&m_triangles, *triangle);

    triangle->m_vertices[0] = vertex;
    t1->m_vertices[1] = vertex;
    t2->m_vertices[2] = vertex;

    Edge(t1, 2).bind(Edge(triangle, 2).link());
    Edge(t2, 0).bind(Edge(triangle, 0).link());
    Edge(triangle, 0).bind(Edge(t2, 1));
    Edge(t1, 0).bind(Edge(t2, 2));
    Edge(t1, 1).bind(Edge(triangle, 2));
}
}   // namespace f4m_141949820
