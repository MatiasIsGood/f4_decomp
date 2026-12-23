// src/f4staging/f4blk_141820000_7_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x141827e60
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141827e60 {
// src: PC_PDB_2019 0x141827e60 (hkgpConvexHullImpl::clone, hkgpConvexHullInternals.h:280-344 per the PDB line map)
// callees bind by their real decorated names (List<Triangle,Vertex::tBase,...>::allocate(const Triangle&), PoolAllocator<Vertex,32>::allocateNewPool).
// ref: Havok 2014.1 SDK Common/Internal/GeometryProcessing/hkGeometryProcessing.h:157-187 (PoolAllocator; allocate(const T&) HKGP_FORCE_INLINE at :175),
//      Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h/.inl (List, Triangle vertex()/link()),
//      Common/Internal/GeometryProcessing/Topology/hkgpTopology.h:21-23 (uid2ulong/ulong2uid HKGP_FORCE_INLINE), :66-104 (Edge ctor/link/uid/isValid),
//      Topology/hkgpTopology.inl:27-47 (Edge::bind). HKGP_FORCE_INLINE == HK_FORCE_INLINE (hkGeometryProcessing.h:25-31).
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

class hkgpConvexHullImpl;
class hkgpConvexHull
{
public:
    struct Vertex {};
    struct Triangle {};
};

struct hkGeometryProcessing
{
    template<class T, int N, class A = hkContainerHeapAllocator> struct PoolAllocator
    {
        struct Item
        {
            hkUint8 m_data[sizeof(T)];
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
        inline Item* allocateItem()   // hkGeometryProcessing.inl:107 (plain inline)
        {
            Pool* pool = (m_firstPool && m_firstPool->m_free) ? m_firstPool : allocateNewPool();
            if (pool)
            {
                Item* item = pool->m_free;
                pool->m_free = *(Item**)item;
                item->m_pool = pool;
                ++pool->m_used;
                return item;
            }
            return 0;
        }
        __forceinline T* allocate(const T& value) { return new(allocateItem()) T(value); }
    private:
        Pool* allocateNewPool();
        Pool* m_firstPool;
    };
};

struct hkgpAbstractMeshDefinitions
{
    typedef hkUint64 Uid;
    template<typename T, typename BASE, typename ALLOCATOR = hkGeometryProcessing::PoolAllocator<T, 32> >
    struct List
    {
        struct Item : public BASE
        {
            __forceinline T* next() const { return m_next; }
            __forceinline T*& next() { return m_next; }
            __forceinline T* prev() const { return m_prev; }
            __forceinline T*& prev() { return m_prev; }
            Item() : BASE() {}
            Item& operator=(const Item&) { return *this; }
        protected:
            Item(const Item& other) : BASE(other) {}
        private:
            T* m_next;
            T* m_prev;
        };
        List() : m_used(0), m_numUsed(0) {}
        inline T* allocate(const T& value)
        {
            T* item = m_allocator.allocate(value);
            if (item)
            {
                item->prev() = 0;
                item->next() = m_used;
                if (m_used) m_used->prev() = item;
                m_used = item;
                m_numUsed++;
            }
            return item;
        }
        __forceinline T* getFirst() const { return m_used; }
        __forceinline T* getLast() const { T* t = getFirst(); if (t) { while (t->next()) t = t->next(); } return t; }
        __forceinline int getSize() const { return m_numUsed; }
    private:
        ALLOCATOR m_allocator;
        T* m_used;
        int m_numUsed;
        hkUint32 m_uid;
    };
    template<typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
    };
    template<typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE, hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, hkContainerHeapAllocator> >::Item
    {
        __forceinline VERTEX vertex(int i) const { return m_vertices[i]; }
        __forceinline VERTEX& vertex(int i) { return m_vertices[i]; }
        __forceinline Uid link(int i) const { return m_links[i]; }
        __forceinline Uid& link(int i) { return m_links[i]; }
    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };
};

class hkgpConvexHullImpl
{
public:
    struct Plane { int m_c[3]; __int64 m_d; int m_index; };
    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, hkgpConvexHull::Vertex>
    {
        Vertex() : m_scratch(0.0f), m_index(-1) {}
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs;
        int m_index;
    };
    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, hkgpConvexHull::Triangle, Vertex*>
    {
        Plane m_plane;
        int m_pid;
        int m_index;
    };
    // hkgpAbstractMesh.h:270-271: both lists take VERTEX::tBase as BASE
    typedef hkgpAbstractMeshDefinitions::List<Vertex, Vertex::tBase, hkGeometryProcessing::PoolAllocator<Vertex, 32> > VertexList;
    typedef hkgpAbstractMeshDefinitions::List<Triangle, Vertex::tBase, hkGeometryProcessing::PoolAllocator<Triangle, 32> > TriangleList;

    struct BuildConfig
    {
        hkBool m_allowLowerDimensions;
        hkBool m_alwaysComputeProjectionPlane;
        float m_minCosAngle;
        hkBool m_setSourceIndices;
        hkBool m_buildIndices;
        hkBool m_buildMassProperties;
        hkBool m_sortInputs;
        hkBool m_internalInputs;
        hkBool m_checkForDegeneratedMassProperties;
        hkBool m_ensurePlaneEnclosing;
    };

    __forceinline void* __cdecl operator new(hk_size_t nbytes) { void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkgpConvexHullImpl)); return obj; }
    __forceinline void* __cdecl operator new(hk_size_t n, void* p) { return p; }
    __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { if (p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkgpConvexHullImpl)); } }
    __forceinline void __cdecl operator delete(void*, void*) { }
    hkgpConvexHullImpl();
    hkgpConvexHullImpl* clone() const;

    BuildConfig m_config;
    void* m_hull;
    char m_meshHeader[0x10];
    VertexList m_vertices;
    TriangleList m_triangles;
    hkArray<Vertex, hkContainerHeapAllocator> m_pendings;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_planes;
    char m_supportCache[0x10];
    hkVector4f m_centroids[2];
    char m_boundingBoxes[0x40];
    hkVector4f m_projectionAxis;
    hkVector4f m_projectionPlane;
    hkVector4f m_origin;
    hkVector4f m_scale;
    hkVector4f m_scaleInv;
    hkTransformf m_localTransform;
    hkVector4f m_inertia;
    char m_inertiaMatrix[0x30];
    hkVector4f m_volume;
    hkVector4f m_surface;
    int m_dimensions;
    int m_pid;
    unsigned int m_uid;
    bool m_hasMassProperties;
    bool m_degeneratedMassProperties;
    bool m_hasIndexing;
};


// hkgpTopology.h:21-23 (uid2ulong/ulong2uid), :66-104 (Edge), hkgpTopology.inl:27-47 (bind)
struct hkgpTopology
{
    static __forceinline hkUlong uid2ulong(void* t, hkUint32 i) { return (*(const hkUlong*)&t) + (hkUlong)i; }
    template <typename T>
    static __forceinline void ulong2uid(hkUlong uid, T*& t, hkUint32& i) { i = (hkUint32)(uid & 3); uid = hkClearBits(uid, 3); t = *(T**)&uid; }
};
struct Edge
{
    typedef hkgpConvexHullImpl::Triangle Triangle;
    __forceinline Edge(Triangle* t, unsigned i) : m_triangle(t), m_index(i) {}
    __forceinline Edge(const hkUlong& id) { hkgpTopology::ulong2uid(id, m_triangle, m_index); }
    __forceinline Edge link() const { return Edge(m_triangle->link(m_index)); }
    __forceinline hkUlong uid() const { return hkgpTopology::uid2ulong(m_triangle, m_index); }
    __forceinline bool isValid() const { return m_triangle != 0; }
    __forceinline void bind(const Edge& edge) const
    {
        m_triangle->link(m_index) = edge.uid();
        if (edge.isValid()) edge.m_triangle->link(edge.m_index) = uid();
    }
    Triangle* m_triangle;
    hkUint32 m_index;
};

hkgpConvexHullImpl* hkgpConvexHullImpl::clone() const
{
    hkgpConvexHullImpl* c = new hkgpConvexHullImpl();
    c->m_config = m_config;
    c->m_projectionAxis = m_projectionAxis;
    c->m_projectionPlane = m_projectionPlane;
    c->m_origin = m_origin;
    c->m_scale = m_scale;
    c->m_scaleInv = m_scaleInv;
    c->m_localTransform = m_localTransform;
    c->m_inertia = m_inertia;
    c->m_volume = m_volume;
    c->m_surface = m_surface;
    c->m_dimensions = m_dimensions;
    c->m_pid = m_pid;
    c->m_hasMassProperties = m_hasMassProperties;
    c->m_hasIndexing = m_hasIndexing;
    c->m_hull = 0;

    c->m_pendings.setSize(m_pendings.getSize());
    for (int i = 0; i < m_pendings.getSize(); ++i)
        c->m_pendings[i] = m_pendings[i];

    c->m_planes.setSize(m_planes.getSize());
    for (int i = 0; i < m_planes.getSize(); ++i)
        c->m_planes[i] = m_planes[i];

    hkPointerMap<Vertex*, Vertex*> vmap;
    if (m_vertices.getSize())
    {
        vmap.reserve(m_vertices.getSize());
        for (Vertex* v = m_vertices.getLast(); v; v = v->prev())
        {
            vmap.insert(v, c->m_vertices.allocate(*v));
        }
    }

    if (m_triangles.getSize())
    {
        hkPointerMap<hkUlong, hkUlong> emap;
        emap.reserve(m_triangles.getSize());
        for (Triangle* t = m_triangles.getLast(); t; t = t->prev())
        {
            Triangle* nt = c->m_triangles.allocate(*t);
            for (int j = 0; j < 3; ++j)
                nt->vertex(j) = vmap.getWithDefault(nt->vertex(j), 0);
            for (int i = 0; i < 3; ++i)
            {
                Edge e(nt, i);
                Edge o(emap.getWithDefault(e.link().uid(), 0));
                if (o.isValid())
                {
                    emap.remove(e.link().uid());
                    e.bind(o);
                }
                else
                {
                    emap.insert(Edge(t, i).uid(), e.uid());
                }
            }
        }
    }
    return c;
}
}   // namespace f4m_141827e60
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
