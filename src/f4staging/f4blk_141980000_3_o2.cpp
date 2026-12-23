// src/f4staging/f4blk_141980000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x141983840
namespace f4m_141983840 {
namespace hkGeometryProcessing
{
    template<class T, int N, class Alloc>
    struct PoolAllocator
    {
        struct Item
        {
            __declspec(align(16)) unsigned char m_data[sizeof(T)];
            __declspec(align(16)) void* m_pool;
        };
        struct Pool
        {
            Item m_items[N];
            Item* m_free;
            Pool* m_links[2];
            int m_used;
        };
        Pool* m_firstPool;

        inline T* allocate()
        {
            Pool* p = m_firstPool;
            if (!p || !p->m_free)
                p = allocateNewPool();
            if (p)
            {
                Item* item = p->m_free;
                p->m_free = *reinterpret_cast<Item**>(item->m_data);
                item->m_pool = p;
                ++p->m_used;
                return new (item->m_data) T();
            }
            return 0;
        }
    private:
        Pool* allocateNewPool();
    };
}

namespace hkgpAbstractMeshDefinitions
{
    template<class T, class Base, class Pool = hkGeometryProcessing::PoolAllocator<T, 32, hkContainerHeapAllocator> >
    struct List
    {
        struct Item : Base
        {
            T* m_next;
            T* m_prev;
            inline void operator=(const Item&) {}
        };
        Pool m_allocator;
        T* m_used;
        int m_numUsed;
        unsigned m_uid;

        T* allocate();
        inline T* allocateInline()
        {
            T* t = m_allocator.allocate();
            if (t)
            {
                t->m_prev = 0;
                t->m_next = m_used;
                if (m_used) m_used->m_prev = t;
                ++m_numUsed;
                m_used = t;
            }
            return t;
        }
    };

    template<class V, class B>
    struct Vertex : List<V, B>::Item {};

    template<class T, class B, class P>
    struct Triangle : List<T, B>::Item
    {
        P m_vertices[3];
        hkUint64 m_links[3];
    };
}

class hkgpConvexHull : public hkReferencedObject
{
public:
    struct BuildConfig
    {
        bool m_allowLowerDimensions;
        bool m_alwaysComputeProjectionPlane;
        float m_minCosAngle;
        bool m_setSourceIndices;
        bool m_buildIndices;
        bool m_buildMassProperties;
        bool m_sortInputs;
        bool m_internalInputs;
        bool m_checkForDegeneratedMassProperties;
        bool m_ensurePlaneEnclosing;
    };
    struct Vertex {};
    struct Triangle {};
};

template<class E, class V, class T, class Alloc>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef typename hkgpAbstractMeshDefinitions::List<V, hkgpConvexHull::Vertex>::Item Item;
    hkgpAbstractMeshDefinitions::List<V, Item> m_vertices;
    hkgpAbstractMeshDefinitions::List<T, Item> m_triangles;
};

namespace hkgpTopology
{
    template<class E, class V, class T, class P>
    struct Edge
    {
        T* m_triangle;
        unsigned m_index;
    };
}

class hkFourTransposedPointsf;

class hkgpConvexHullImpl
{
public:
    struct Vertex : hkgpAbstractMeshDefinitions::Vertex<Vertex, hkgpConvexHull::Vertex>
    {
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs;
        int m_index;

        Vertex() : m_scratch(0.0f), m_index(-1) {}
    };

    struct Plane
    {
        int m_c[3];
        hkInt64 m_d;
        int m_index;

        Plane() : m_index(-1) {}

        hkInt64 evaluate(const Vertex& x) const
        {
            return hkInt64(m_c[1]) * x.m_x[1] + hkInt64(m_c[2]) * x.m_x[2]
                 + hkInt64(m_c[0]) * x.m_x[0] + m_d;
        }

        __forceinline void set(const Vertex& o, const Vertex& a, const Vertex& b)
        {
            const int ox = o.m_x[0];
            const int oy = o.m_x[1];
            const int oz = o.m_x[2];
            const int ax = a.m_x[0] - ox;
            const int ay = a.m_x[1] - oy;
            const int az = a.m_x[2] - oz;
            const int bx = b.m_x[0] - ox;
            const int by = b.m_x[1] - oy;
            const int bz = b.m_x[2] - oz;
            m_c[0] = bz * ay - by * az;
            m_c[1] = bx * az - bz * ax;
            m_c[2] = by * ax - bx * ay;
            m_d = 0;
            if (m_c[0] | m_c[1] | m_c[2])
            {
                m_d = -(hkInt64(m_c[0]) * o.m_x[0]
                      + hkInt64(m_c[1]) * o.m_x[1]
                      + hkInt64(m_c[2]) * o.m_x[2]);
            }
        }
    };

    struct Triangle : hkgpAbstractMeshDefinitions::Triangle<Triangle, hkgpConvexHull::Triangle, Vertex*>
    {
        Plane m_plane;
        int m_pid;
        int m_index;

        Triangle() : m_index(-1) {}

        __forceinline void set(Vertex* v, Vertex* a, Vertex* b)
        {
            m_vertices[0] = v;
            m_vertices[1] = a;
            m_vertices[2] = b;
            m_pid = 0;
            m_index = -1;
            ++v->m_refs;
            ++a->m_refs;
            ++b->m_refs;
            m_plane.set(*v, *a, *b);
        }
    };

    struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
    {
        Edge(Triangle* t = 0, unsigned side = 0)
        {
            m_triangle = t;
            m_index = side;
        }

        int index() const { return int(m_index); }
        int nextIndex() const { return (9 >> (index() * 2)) & 3; }
        Edge next() const { return Edge(m_triangle, nextIndex()); }
        hkUint64 tag() const { return hkUlong(m_triangle) + m_index; }
        bool linked() const { return (m_triangle->m_links[index()] & ~hkUlong(3)) != 0; }

        Edge opposite() const
        {
            const hkUint64 link = m_triangle->m_links[index()];
            return Edge(reinterpret_cast<Triangle*>(link & ~hkUlong(3)), unsigned(link & 3));
        }

        void nextBoundary()
        {
            Edge e = next();
            while (e.linked())
            {
                e = e.opposite().next();
            }
            *this = e;
        }

        Vertex* start() const { return m_triangle->m_vertices[index()]; }
        Vertex* end() const { return m_triangle->m_vertices[nextIndex()]; }

        void bind(const Edge& other) const
        {
            m_triangle->m_links[index()] = other.tag();
            if (other.m_triangle)
            {
                other.m_triangle->m_links[other.index()] = tag();
            }
        }
    };

    hkgpConvexHull::BuildConfig m_config;
    hkgpConvexHull* m_hull;
    hkgpAbstractMesh<Edge, Vertex, Triangle, hkContainerHeapAllocator> m_mesh;
    hkArray<Vertex> m_pendings;
    hkArray<hkVector4f> m_planes;
    hkArray<hkFourTransposedPointsf> m_supportCache;
    hkVector4f m_centroids[2];
    hkAabb m_boundingBoxes[2];
    hkVector4f m_projectionAxis;
    hkVector4f m_projectionPlane;
    hkVector4f m_origin;
    hkVector4f m_scale;
    hkVector4f m_scaleInv;
    hkTransformf m_localTransform;
    hkVector4f m_inertia;
    hkMatrix3f m_inertiaMatrix;
    hkSimdFloat32 m_volume;
    hkSimdFloat32 m_surface;
    int m_dimensions;
    int m_pid;
    unsigned m_uid;
    bool m_hasMassProperties;
    bool m_degeneratedMassProperties;
    bool m_hasIndexing;

    __forceinline void initFace(Triangle* face, Vertex* v, const Edge& horizon)
    {
        face->set(v, horizon.end(), horizon.start());
        horizon.bind(Edge(face, 1));
    }

    void clearHorizon(const Vertex& vertex, const Edge& root, Edge& horizon);
    bool insert(const Vertex& x);
};

// src: PC_PDB_2019 0x141983840
bool hkgpConvexHullImpl::insert(const Vertex& x)
{
    Triangle* t = m_mesh.m_triangles.m_used;
    for (; t; t = t->m_next)
    {
        if (t->m_plane.evaluate(x) > 0)
            break;
    }
    if (!t)
        return false;

    Vertex* v = m_mesh.m_vertices.allocate();
    Edge horizon;
    *v = x;
    v->m_refs = 0;
    ++m_pid;

    clearHorizon(*v, Edge(t, 0), horizon);
    while (horizon.linked())
    {
        horizon = horizon.next();
    }

    Triangle* first = 0;
    Triangle* last = 0;
    const hkUint64 start = horizon.tag();
    for (;;)
    {
        horizon.nextBoundary();
        if (start == horizon.tag())
            break;

        Triangle* face = m_mesh.m_triangles.allocateInline();
        initFace(face, v, horizon);
        if (last)
            Edge(last, 0).bind(Edge(face, 2));
        else
            first = face;
        last = face;
    }

    Triangle* face = m_mesh.m_triangles.allocate();
    initFace(face, v, horizon);
    Edge(last, 0).bind(Edge(face, 2));
    Edge(face, 0).bind(Edge(first, 2));
    return true;
}
}   // namespace f4m_141983840

// @f4 0x141983d70
namespace f4m_141983d70 {
struct hkgpConvexHullImpl
{
    struct Vertex;
    struct Plane;
    struct Triangle;

    static bool makeTriangle(Vertex* a, Vertex* b, Vertex* c, Triangle* t);
};

struct hkgpConvexHullImpl::Vertex
{
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    int m_x[3];             // pdb: int[12B] m_x (integer coordinates)
    float m_scratch;
    int m_refs;
    int m_index;
};

struct hkgpConvexHullImpl::Plane
{
    int m_n[3];             // guessed name: integer normal x, y, z
    int iUnknown0C;         // meaning unknown
    int64_t m_d;            // guessed name: plane offset
    uint64_t uiUnknown18;   // meaning unknown
};

struct hkgpConvexHullImpl::Triangle
{
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    Vertex* m_vertices[3];  // guessed name: corner vertices (base class field)
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    Plane m_plane;
    int m_pid;
    int m_index;
};

// src: PC_PDB_2019 0x141983d70
bool hkgpConvexHullImpl::makeTriangle(Vertex* a, Vertex* b, Vertex* c, Triangle* t)
{
    t->m_vertices[0] = a;
    t->m_vertices[1] = b;
    t->m_vertices[2] = c;
    t->m_pid = 0;
    t->m_index = -1;

    Plane& p = t->m_plane;
    a->m_refs++;
    b->m_refs++;
    c->m_refs++;

    const int ab[3] = { b->m_x[0] - a->m_x[0], b->m_x[1] - a->m_x[1], b->m_x[2] - a->m_x[2] };
    const int ac[3] = { c->m_x[0] - a->m_x[0], c->m_x[1] - a->m_x[1], c->m_x[2] - a->m_x[2] };

    p.m_n[0] = ab[1] * ac[2] - ab[2] * ac[1];
    p.m_n[1] = ab[2] * ac[0] - ab[0] * ac[2];
    p.m_n[2] = ab[0] * ac[1] - ab[1] * ac[0];
    p.m_d = 0;
    if (p.m_n[0] | p.m_n[1] | p.m_n[2])
    {
        p.m_d = -((int64_t)p.m_n[0] * a->m_x[0] + (int64_t)p.m_n[1] * a->m_x[1] + (int64_t)p.m_n[2] * a->m_x[2]);
        return true;
    }
    return false;
}
}   // namespace f4m_141983d70

// @f4 0x141983ee0
namespace f4m_141983ee0 {
class hkgpConvexHullImpl {
public:
    struct Triangle {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uintptr_t m_links[3];
    };

    struct Edge {
        Triangle* m_triangle;
        int m_index;

        Edge() {}
        Edge(Triangle* t, int i) : m_triangle(t), m_index(i) {}

        static int ip1mod3(int i) {
            return (9 >> (i + i)) & 3;
        }

        Edge next() const {
            return Edge(m_triangle, ip1mod3(m_index));
        }

        Edge link() const {
            uintptr_t raw = m_triangle->m_links[m_index];
            return Edge(reinterpret_cast<Triangle*>(raw & ~uintptr_t(3)), static_cast<int>(raw & 3));
        }

        bool isBound() const {
            return (m_triangle->m_links[m_index] & ~uintptr_t(3)) != 0;
        }
    };

    static Edge nextHorizon(const Edge& horizon);
};

// src: PC_PDB_2019 0x141983ee0
hkgpConvexHullImpl::Edge hkgpConvexHullImpl::nextHorizon(const Edge& horizon) {
    Edge e;
    e.m_triangle = horizon.m_triangle;
    e.m_index = Edge::ip1mod3(horizon.m_index);
    while (e.isBound()) {
        e = e.link().next();
    }
    return e;
}
}   // namespace f4m_141983ee0
