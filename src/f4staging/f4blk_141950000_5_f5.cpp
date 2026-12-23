// src/f4staging/f4blk_141950000_5_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141955f90
namespace f4m_141955f90 {
namespace hkgpTopology {
__forceinline int nextIndex(int i) { return (9 >> (i << 1)) & 3; }
__forceinline unsigned prevIndex(unsigned i) { return (18 >> (i << 1)) & 3; }

template <class EDGE, class VERTEX, class TRIANGLE, class VERTEXPTR>
struct Edge {
    __forceinline Edge() {}
    __forceinline Edge(TRIANGLE* t, int i) : m_triangle(t), m_index(i) {}
    // Q14: index assigned before triangle
    __forceinline Edge(hkUlong uid) { m_index = (int)(uid & 3); m_triangle = (TRIANGLE*)(uid & ~(hkUlong)3); }

    __forceinline hkUlong uid() const { return (hkUlong)m_triangle + (hkUint32)m_index; }
    __forceinline bool isValid() const { return m_triangle != 0; }
    __forceinline bool operator!=(const Edge& e) const { return uid() != e.uid(); }

    __forceinline VERTEXPTR start() const { return m_triangle->vertex(m_index); }
    __forceinline VERTEXPTR end() const { return m_triangle->vertex(nextIndex(m_index)); }
    __forceinline VERTEXPTR apex() const { return prev().start(); }

    __forceinline Edge next() const { return Edge(m_triangle, nextIndex(m_index)); }
    __forceinline Edge prev() const { return Edge(m_triangle, prevIndex(m_index)); }
    __forceinline Edge link() const { return Edge(m_triangle->link(m_index)); }
    __forceinline bool isNaked() const { return !link().isValid(); }
    __forceinline Edge turnCw() const { return link().next(); }
    __forceinline Edge turnCcw() const { return prev().link(); }

    template <class FNC>
    __forceinline bool applyFan(FNC& fnc) const
    {
        Edge base(m_triangle, m_index);
        Edge curr = base;
        do {
            if (!fnc(curr))
                return false;
            curr = curr.turnCcw();
        } while (curr.isValid() && curr != base);
        if (!curr.isValid()) {
            curr = base.turnCw();
            while (curr.isValid()) {
                if (!fnc(curr))
                    return false;
                curr = curr.turnCw();
            }
        }
        return true;
    }

    TRIANGLE* m_triangle;
    int m_index;
};
}

class hkgpMeshBase
{
public:
    struct Vertex
    {
        Vertex* m_prev;
        Vertex* m_next;
        hkUint64 unk10;
        hkUint64 unk18;
        hkVector4f m_position;
    };

    struct Triangle
    {
        __forceinline Vertex* vertex(int i) const { return m_vertices[i]; }
        __forceinline hkUlong link(int i) const { return m_links[i]; }

        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        hkUlong m_links[3];
        hkVector4f m_plane;
        int m_material;
        int m_planeId;
    };

    struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
    {
        __forceinline Edge() {}
        __forceinline Edge(Triangle* t, int i) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(t, i) {}
        __forceinline Edge(const hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>& e) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(e) {}
    };
};

template <class T>
struct hkgpMeshList
{
    __forceinline T* getFirst() const { return m_used; }
    __forceinline int getSize() const { return m_numUsed; }

    void* m_allocator;
    T* m_used;
    int m_numUsed;
};

template <class EdgeType, class VertexType, class TriangleType, class Allocator>
class hkgpAbstractMesh
{
public:
    static __forceinline bool isOrdered(const VertexType* a, const VertexType* b)
    {
        for (int i = 0; i < 3; ++i)
        {
            if (a->m_position(i) < b->m_position(i)) return true;
            if (a->m_position(i) > b->m_position(i)) return false;
        }
        return true;
    }

    struct EdgeIterator
    {
        __forceinline EdgeIterator(const EdgeType& e) : m_edge(e)
        {
            if (m_edge.isValid() && !isOrdered(m_edge.start(), m_edge.end()) && !m_edge.isNaked())
                next();
        }
        __forceinline operator const void*() const { return m_edge.isValid() ? this : 0; }
        __forceinline const EdgeType& operator()() const { return m_edge; }
        __forceinline void operator++() { if (m_edge.isValid()) next(); }

    private:
        void next();

    public:

        EdgeType m_edge;
    };

    __forceinline EdgeIterator getEdgeIterator() const { return EdgeIterator(EdgeType(m_triangles.getFirst(), 0)); }

    void* m_vtable;
    hkUint32 m_memSizeAndRefCount;
    hkgpMeshList<VertexType> m_vertices;
    hkgpMeshList<TriangleType> m_triangles;
};

// Q14: stand-in body of the same-unit iterator step, defined so the caller sees what it touches
template <class EdgeType, class VertexType, class TriangleType, class Allocator>
void hkgpAbstractMesh<EdgeType, VertexType, TriangleType, Allocator>::EdgeIterator::next()
{
    if (!m_edge.isValid())
        return;
    for (;;)
    {
        m_edge = EdgeType(m_edge.m_triangle, hkgpTopology::nextIndex(m_edge.m_index));
        if (m_edge.m_index == 0)
        {
            m_edge = EdgeType(m_edge.m_triangle->m_next, 0);
            if (!m_edge.isValid())
                return;
        }
        if (isOrdered(m_edge.start(), m_edge.end()) || m_edge.isNaked())
            return;
    }
}

class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkContainerHeapAllocator>
{
public:
    typedef hkgpMeshBase::Edge Edge;
    typedef hkgpMeshBase::Triangle Triangle;

    void collapseEdge(Edge edge, bool report);
    void simplifyPlanes(bool report);

    const void* m_iconvexoverlap;
    void* m_trianglesTree;
    hkArray<hkVector4f> m_randSamples;
    hkArray<hkVector4f> m_planes;
    hkArray<hkgpMeshBase::Triangle*> m_planeRoots;
    void* m_convexHull;
    bool m_hasErrors;
    bool m_hasPerVertexNormals;
    hkReal m_epsMinEdgeSqLength;
    hkReal m_epsMinTwiceTriangleArea;
};

struct FanCollector
{
    __forceinline FanCollector(hkArray<hkgpMesh::Edge>& fan) : m_fan(fan) {}
    template <class E>
    __forceinline bool operator()(const E& e)
    {
        m_fan.pushBack(e);
        return true;
    }

    hkArray<hkgpMesh::Edge>& m_fan;
};

// src: PC_PDB_2019 0x141955f90
void hkgpMesh::simplifyPlanes(bool report)
{
    const int numTriangles = m_triangles.getSize();
    for (int pass = 0; pass < 1; ++pass)
    {
        for (EdgeIterator i = getEdgeIterator(); i; ++i)
        {
            const Edge e = i();
            if (!e.isNaked())
            {
                hkInplaceArray<Edge, 16> fan;
                FanCollector collector(fan);
                e.applyFan(collector);

                const bool crease = e.m_triangle->m_planeId != e.link().m_triangle->m_planeId;
                int numPlanes;
                {
                    hkPointerMap<int, int> planes;
                    planes.reserve(16);
                    for (int k = 0; k < fan.getSize(); ++k)
                    {
                        if (!planes.getWithDefault(fan[k].m_triangle->m_planeId, 0))
                            planes.insert(fan[k].m_triangle->m_planeId, 1);
                    }
                    numPlanes = planes.getSize();
                }

                bool canCollapse = crease ? numPlanes == 2 : numPlanes == 1;
                // Q14: fan size read once for the boundary scan only
                const int numFan = fan.getSize();
                for (int k = 0; k < numFan; ++k)
                {
                    if (fan[k].isNaked() || fan[k].next().isNaked())
                    {
                        canCollapse = false;
                        break;
                    }
                }
                if (canCollapse)
                {
                    const Triangle* t0 = e.m_triangle;
                    const Triangle* t1 = e.link().m_triangle;
                    const hkVector4f p = e.end()->m_position;
                    for (int k = 0; k < fan.getSize(); ++k)
                    {
                        const Triangle* t = fan[k].m_triangle;
                        if (t == t0 || t == t1)
                            continue;
                        const Edge opposite = fan[k].next();
                        hkVector4f e0; e0.setSub(opposite.start()->m_position, p);
                        hkVector4f e1; e1.setSub(opposite.end()->m_position, p);
                        hkVector4f plane; plane.setCross(e0, e1);
                        plane.setPlaneConstant(p);
                        if (plane.dot<3>(m_planes[t->m_planeId]).isLessEqual(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
                        {
                            canCollapse = false;
                            break;
                        }
                    }
                    if (canCollapse)
                    {
                        while (i && (i().m_triangle == t0 || i().m_triangle == t1))
                            ++i;
                        collapseEdge(e, false);
                        pass = -1;
                    }
                }
            }
        }
    }
    if (report && numTriangles != m_triangles.getSize())
    {
        char reportBuf[512];
        hkErrStream ostr(reportBuf, sizeof(reportBuf));
        ostr << "Planes simplify: " << numTriangles << " => " << m_triangles.getSize();
        hkError::messageReport(-1, reportBuf, "GeometryProcessing\\Mesh\\hkgpMesh.cpp", 3238);
    }
}
}   // namespace f4m_141955f90
