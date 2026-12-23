// src/f4staging/f4blk_141970000_9_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141979210
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma push_macro("NDEBUG")
namespace f4m_141979210 {
#define NDEBUG
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_OLD_VECTOR4_INTERFACE

// src: PC_PDB_2019 0x141979210, 0x14197c100, 0x14197c180 (Mathisto edec9b8).
extern "C" unsigned DAT_145b07ea0;
namespace hkgpIndexedMeshDefinitions { struct Edge; }
extern "C" hkgpIndexedMeshDefinitions::Edge DAT_145b07e90;
namespace hkGeometryProcessing
{
    template<class T, int N, class Alloc> struct PoolAllocator
    {
        struct Pool;
        Pool* m_firstPool;
    };
    template<class T, class Alloc> struct HashTable
    {
        hkArray<hkArray<T,Alloc>,Alloc> m_buckets;
        int m_numItems;
    };
}
namespace hkgpAbstractMeshDefinitions
{
    template<class T, class Base, class Pool = hkGeometryProcessing::PoolAllocator<T,32,hkContainerHeapAllocator> >
    struct List
    {
        struct Item : Base { T* m_next; T* m_prev; };
        Pool m_allocator;
        T* m_used;
        int m_numUsed;
        unsigned m_uid;
        T* allocate();
    };
    template<class V, class B> struct Vertex : List<V,B>::Item {};
    template<class T, class B, class P> struct Triangle : List<T,B>::Item
    {
        P m_vertices[3];
        hkUint64 m_links[3];
    };
}
namespace hkgpTopology
{
    template<class E, class V, class T, class P> struct Edge
    {
        T* m_triangle;
        unsigned m_index;
    };
}
namespace hkgpIndexedMeshDefinitions
{
    struct VertexBase {};
    struct BaseTriangle {};
    struct Vertex : hkgpAbstractMeshDefinitions::Vertex<Vertex,VertexBase>
    {
        hkUint64 m_index;
        int m_lidx, m_numRefs;
    };
    struct Triangle : hkgpAbstractMeshDefinitions::Triangle<Triangle,BaseTriangle,Vertex*>
    {
        hkUint64 m_index;
        int m_set, m_material, m_flags, m_lidx;
    };

    struct Edge : hkgpTopology::Edge<Edge,Vertex,Triangle,Vertex*>
    {
        Edge() { m_triangle = 0; m_index = 0; }
        Edge(Triangle* t, unsigned i) { m_triangle = t; m_index = i; }
        Edge(const Edge& e) { m_triangle = e.m_triangle; m_index = e.m_index; }

        int index() const { return int(m_index); }
        Vertex* start() const { return m_triangle->m_vertices[index()]; }
        Vertex* end() const { return m_triangle->m_vertices[(9 >> (m_index * 2)) & 3]; }
        Vertex* apex() const { return m_triangle->m_vertices[(18 >> (m_index * 2)) & 3]; }
        Edge next() const { return Edge(m_triangle,(9 >> (index() * 2)) & 3); }
        Edge prev() const { return Edge(m_triangle,(18 >> (index() * 2)) & 3); }
        Edge link() const
        {
            const hkUlong value = m_triangle->m_links[index()];
            Edge e;
            e.m_index = unsigned(value) & 3;
            e.m_triangle = reinterpret_cast<Triangle*>(value & ~hkUlong(3));
            return e;
        }
        void bind(const Edge& e) const
        {
            m_triangle->m_links[index()] = hkUlong(e.m_triangle) + e.m_index;
            if (e.m_triangle)
                e.m_triangle->m_links[e.index()] = hkUlong(m_triangle) + m_index;
        }
        static const Edge& nullEdge()
        {
            // One-time initialization of the boundary edge sentinel.
            if (!(DAT_145b07ea0 & 1))
            {
                DAT_145b07ea0 |= 1;
                DAT_145b07e90.m_triangle = 0;
                DAT_145b07e90.m_index = 0;
            }
            return DAT_145b07e90;
        }
    };
}

template<class E, class V, class T, class Alloc>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef typename hkgpAbstractMeshDefinitions::List<V,hkgpIndexedMeshDefinitions::VertexBase>::Item Item;
    hkgpAbstractMeshDefinitions::List<V,Item> m_vertices;
    hkgpAbstractMeshDefinitions::List<T,Item> m_triangles;
};

class hkgpIndexedMesh : public hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge,hkgpIndexedMeshDefinitions::Vertex,hkgpIndexedMeshDefinitions::Triangle,hkContainerHeapAllocator>
{
public:
    struct EdgeMatch { hkgpIndexedMeshDefinitions::Edge m_edge; };
    struct SetInfos { hkArray<int> m_links; };
    hkPointerMap<hkUint64,hkgpIndexedMeshDefinitions::Vertex*> m_vMap;
    hkGeometryProcessing::HashTable<EdgeMatch,hkContainerHeapAllocator> m_eMap;
    hkArray<hkUint64> m_invalidTriangles;
    int m_nakedEdges;
    hkArray<SetInfos> m_sets;
    hkgpIndexedMeshDefinitions::Edge splitEdge(hkgpIndexedMeshDefinitions::Edge edge);
};

static_assert(sizeof(hkgpIndexedMeshDefinitions::Triangle)==88 && sizeof(hkgpIndexedMeshDefinitions::Vertex)==32,"Mesh elements");
static_assert(sizeof(hkgpIndexedMesh)==144 && sizeof(hkgpIndexedMeshDefinitions::Edge)==16,"Mesh and edge");

// src: PC_PDB_2019 0x141979210
hkgpIndexedMeshDefinitions::Edge hkgpIndexedMesh::splitEdge(hkgpIndexedMeshDefinitions::Edge edge)
{
    using namespace hkgpIndexedMeshDefinitions;

    const hkUlong across = edge.m_triangle->m_links[edge.index()];
    const bool paired = (across & ~hkUlong(3)) != 0;
    if (paired)
    {
        Edge link = edge.link();
        Triangle* t = edge.m_triangle;
        Triangle* l = link.m_triangle;

        const Edge& en = edge.next().link();
        const Edge& ep = edge.prev().link();
        const Edge& ln = link.next().link();
        const Edge& lp = link.prev().link();

        Vertex* v0 = edge.start();
        Vertex* v1 = link.start();
        Vertex* v2 = edge.apex();
        Vertex* v3 = link.apex();
        ++v2->m_numRefs;
        ++v3->m_numRefs;

        Vertex* nv = m_vertices.allocate();
        nv->m_numRefs = 4;
        nv->m_index = v0->m_index;

        Triangle* nt1 = m_triangles.allocate();
        Triangle* nt2 = m_triangles.allocate();

        nt1->m_index = t->m_index;
        nt1->m_material = t->m_material;
        nt2->m_index = l->m_index;
        nt2->m_material = l->m_material;

        t->m_vertices[0] = nv;
        t->m_vertices[1] = v2;
        t->m_vertices[2] = v0;
        l->m_vertices[0] = nv;
        l->m_vertices[1] = v0;
        l->m_vertices[2] = v3;
        nt1->m_vertices[0] = nv;
        nt1->m_vertices[1] = v1;
        nt1->m_vertices[2] = v2;
        nt2->m_vertices[0] = nv;
        nt2->m_vertices[1] = v3;
        nt2->m_vertices[2] = v1;

        Edge(t, 1).bind(ep);
        Edge(l, 1).bind(ln);
        Edge(nt1, 1).bind(en);
        Edge(nt2, 1).bind(lp);
        Edge(t, 2).bind(Edge(l, 0));
        Edge(nt1, 0).bind(Edge(nt2, 2));
        Edge(t, 0).bind(Edge(nt1, 2));
        Edge(l, 2).bind(Edge(nt2, 0));

        return Edge(t, 2);
    }

    Triangle* t = edge.m_triangle;
    Edge en = edge.next().link();
    Edge ep = edge.prev().link();
    Vertex* v0 = edge.start();

    Vertex* v1 = edge.end();
    Vertex* v2 = edge.apex();
    ++v2->m_numRefs;

    Vertex* nv = m_vertices.allocate();
    nv->m_numRefs = 2;
    nv->m_index = v0->m_index;

    Triangle* nt = m_triangles.allocate();
    nt->m_index = t->m_index;
    nt->m_material = t->m_material;

    t->m_vertices[0] = nv;
    t->m_vertices[1] = v2;
    t->m_vertices[2] = v0;
    nt->m_vertices[0] = nv;
    nt->m_vertices[1] = v1;
    nt->m_vertices[2] = v2;

    Edge(t, 1).bind(ep);
    Edge(nt, 1).bind(en);
    Edge(t, 0).bind(Edge(nt, 2));
    Edge(t, 2).bind(Edge::nullEdge());
    Edge(nt, 0).bind(Edge::nullEdge());

    return Edge(t, 2);
}
}   // namespace f4m_141979210
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma pop_macro("NDEBUG")
