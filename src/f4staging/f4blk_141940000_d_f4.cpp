// src/f4staging/f4blk_141940000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x14194d250
namespace f4m_14194d250 {
// src: Havok SDK (hkgpMesh::appendFromConvexHull): appends the triangles of a convex hull to the mesh by building its
// geometry into a temporary hkGeometry.

// src: Havok SDK
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// hkContainerHeapAllocator::s_alloc
class hkContainerHeapAllocatorImpl : public hkMemoryAllocator
{
public:
    virtual ~hkContainerHeapAllocatorImpl();
};
extern hkContainerHeapAllocatorImpl DAT_14382a4d0;

// src: Havok SDK
struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// src: Havok SDK (hkArray layout and flags)
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    ~hkArray()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;               // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0C
};

// src: Havok SDK
class hkVector4f
{
public:
    __m128 m_quad;
};

// src: Havok SDK
class hkTransformf
{
public:
    hkVector4f m_rotation[3];
    hkVector4f m_translation;
};

extern const hkTransformf DAT_143828620;   // the identity transform

// src: Havok SDK
class hkReferencedObject
{
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    virtual ~hkReferencedObject() {}

    unsigned int m_memSizeAndRefCount;   // 08
};

// src: RTTI (hkGeometry), Havok SDK
struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    hkArray<hkVector4f> m_vertices;   // 10
    hkArray<Triangle> m_triangles;    // 20
};

// src: Havok SDK
class hkgpConvexHull
{
public:
    enum Inputs
    {
        SOURCE_VERTICES,
        INTERNAL_VERTICES
    };

    void generateGeometry(Inputs source, hkGeometry& geometryOut, int material = -1, bool batchMode = true) const;
};

// src: Havok SDK
class hkgpMesh
{
public:
    void appendFromGeometry(const hkGeometry& geometry, const hkTransformf& transform, int material, bool flipOrientation,
                            bool weld);
    void appendFromConvexHull(const hkgpConvexHull* hull);
};

void hkgpMesh::appendFromConvexHull(const hkgpConvexHull* hull)
{
    hkGeometry geometry;
    hull->generateGeometry(hkgpConvexHull::SOURCE_VERTICES, geometry);
    appendFromGeometry(geometry, DAT_143828620, -1, false, true);
}
}   // namespace f4m_14194d250

// @f4 0x14194d4c0
namespace f4m_14194d4c0 {
extern const char DAT_142de10f0[];  // "Butterflies found: "
extern const char DAT_142de1098[];  // source file name for the report

namespace hkgpTopology
{
template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_PTR>
struct Edge
{
    EDGE next() const { return EDGE(m_triangle, (9 >> (m_index << 1)) & 3); }
    EDGE prev() const { return EDGE(m_triangle, (18 >> (m_index << 1)) & 3); }
    EDGE link() const
    {
        return EDGE(m_triangle->m_links[m_index]);
    }
    EDGE turnCw() const { return link().next(); }
    EDGE turnCcw() const { return prev().link(); }
    VERTEX* start() const { return m_triangle->m_vertices[m_index]; }
    bool isValid() const { return m_triangle != 0; }
    hkUlong uid() const { return hkUlong(m_triangle) + unsigned(m_index); }
    bool operator!=(const Edge& other) const { return uid() != other.uid(); }

    template <typename T>
    __forceinline bool applyFan(T& functor) const
    {
        const EDGE root(m_triangle, m_index);
        EDGE e = root;
        do
        {
            if (!functor(e))
                return false;
            e = e.turnCcw();
        } while (e.isValid() && e != root);
        if (!e.isValid())
        {
            for (e = root.turnCw(); e.isValid(); e = e.turnCw())
            {
                if (!functor(e))
                    return false;
            }
        }
        return true;
    }

    TRIANGLE* m_triangle;
    int m_index;
};
}

namespace hkgpMeshBase
{
struct BaseVertex;
struct Vertex;
struct Triangle;

struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
{
    Edge() {}
    explicit Edge(hkUlong uid)
    {
        m_index = int(uid & 3);
        m_triangle = reinterpret_cast<Triangle*>(uid & ~hkUlong(3));
    }
    Edge(Triangle* triangle, int index)
    {
        m_triangle = triangle;
        m_index = index;
    }
};

struct Vertex
{
    Vertex* m_next;
    Vertex* m_prev;
    hkVector4f m_position;
    hkVector4f m_normal;
    hkVector4f m_data;
    hkVector4f m_userVector;
    int m_refs;
    int m_tag;
};

struct Triangle
{
    Triangle* m_next;
    Triangle* m_prev;
    Vertex* m_vertices[3];
    hkUlong m_links[3];
};
}

namespace hkgpAbstractMeshDefinitions
{
template <typename T, typename BASE, typename ALLOCATOR>
struct List
{
    struct Item;

    T* allocate(const T& value);

    void* m_allocator;
    T* m_used;
    int m_numUsed;
};
}

namespace hkGeometryProcessing
{
template <typename T, int N, typename ALLOCATOR>
struct PoolAllocator;
}

class hkgpMesh
{
public:
    typedef hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Vertex, 32, hkContainerHeapAllocator> VertexPool;
    typedef hkgpAbstractMeshDefinitions::List<hkgpMeshBase::Vertex, hkgpMeshBase::BaseVertex, VertexPool> VertexBaseList;
    typedef hkgpAbstractMeshDefinitions::List<hkgpMeshBase::Vertex, VertexBaseList::Item, VertexPool> VertexList;

    struct FanEdgeCollector
    {
        bool operator()(const hkgpMeshBase::Edge& e)
        {
            m_edges.pushBack(e);
            return true;
        }

        hkInplaceArray<hkgpMeshBase::Edge, 16> m_edges;
    };

    int removeButterflies(int tag);

    void* m_edgeData[2];
    VertexList m_vertices;
    hkgpAbstractMeshDefinitions::List<hkgpMeshBase::Triangle, void, void> m_triangles;
};

// src: PC_PDB_2019 0x14194d4c0
int hkgpMesh::removeButterflies(int tag)
{
    int numButterflies = 0;
    for (hkgpMeshBase::Vertex* v = m_vertices.m_used; v; v = v->m_next)
        v->m_refs = 0;
    for (hkgpMeshBase::Triangle* t = m_triangles.m_used; t; t = t->m_next)
    {
        t->m_vertices[0]->m_refs++;
        t->m_vertices[1]->m_refs++;
        t->m_vertices[2]->m_refs++;
    }
    for (hkgpMeshBase::Triangle* t = m_triangles.m_used; t; t = t->m_next)
    {
        for (int i = 0; i < 3; ++i)
        {
            hkgpMeshBase::Edge e(t, i);
            FanEdgeCollector fan;
            hkgpMeshBase::Vertex* v = e.m_triangle->m_vertices[e.m_index];
            e.applyFan(fan);
            if (fan.m_edges.getSize() < v->m_refs)
            {
                hkgpMeshBase::Vertex* nv = m_vertices.allocate(*v);
                v->m_refs -= fan.m_edges.getSize();
                v->m_tag = tag;
                nv->m_refs = fan.m_edges.getSize();
                nv->m_tag = tag;
                for (int j = 0; j < fan.m_edges.getSize(); ++j)
                    fan.m_edges[j].m_triangle->m_vertices[fan.m_edges[j].m_index] = nv;
                ++numButterflies;
            }
        }
    }
    if (numButterflies)
    {
        char reportBuf[512];
        hkErrStream ostr(reportBuf, sizeof(reportBuf));
        ostr << DAT_142de10f0 << numButterflies;
        hkError::messageReport(-1, reportBuf, DAT_142de1098, 2411);
    }
    return numButterflies;
}
}   // namespace f4m_14194d4c0
