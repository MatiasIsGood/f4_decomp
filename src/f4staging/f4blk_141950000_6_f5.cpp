// src/f4staging/f4blk_141950000_6_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141956ab0
#pragma push_macro("g_vectorfConstants")
namespace f4m_141956ab0 {
#define g_vectorfConstants DAT_143828450

extern unsigned DAT_145b07e70;
namespace hkgpMeshBase {
struct MeshVertex {
  MeshVertex *previous, *next;
  hkVector4f m_source;
  hkVector4f m_position, m_normal, m_data;
};
struct Triangle {
  Triangle *previous, *next;
  MeshVertex *m_vertices[3];
  hkUlong m_links[3];
};
struct Edge {
  Triangle *m_triangle;
  int m_index;
  MeshVertex *start() const { return m_triangle->m_vertices[m_index]; }
  MeshVertex *end() const {
    return m_triangle->m_vertices[(9LL >> (2 * m_index)) & 3];
  }
  bool isBound() const {
    return (m_triangle->m_links[m_index] & ~hkUlong(3)) != 0;
  }
  bool skip() const {
    if (!m_triangle)
      return false;
    MeshVertex *left = start(), *right = end();
    for (unsigned i = 0; int(i) < 3; ++i) {
      float a = left->m_position(i), b = right->m_position(i);
      if (a < b)
        return false;
      if (a > b)
        return true;
    }
    return false;
  }
};
} // namespace hkgpMeshBase
extern hkgpMeshBase::Edge DAT_145b07e60;
extern void FUN_141973900(void *);
struct MeshEdgeIterator : hkgpMeshBase::Edge {
  MeshEdgeIterator(hkgpMeshBase::Edge e) {
    static_cast<hkgpMeshBase::Edge &>(*this) = e;
    if (skip() && isBound())
      FUN_141973900(this);
  }
  operator const void *() const { return m_triangle ? this : 0; }
  void advance() {
    if (m_triangle)
      FUN_141973900(this);
  }
};
class hkgpMesh {
  char vertexListAndAllocator[48];
  hkgpMeshBase::Triangle *m_firstTriangle;

public:
  void simplifyQEM(int, float);
  void collapseEdge(hkgpMeshBase::Edge, bool);
};
// src: PC_PDB_2019 0x141956ab0
void hkgpMesh::simplifyQEM(int numTriangleToRemove, float maxCost) {
  int lastProgress = -1;
  for (int i = 0; i < numTriangleToRemove; ++i) {
    hkSimdFloat32 cost = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    if (!(DAT_145b07e70 & 1)) {
      DAT_145b07e70 |= 1;
      DAT_145b07e60.m_triangle = 0;
      DAT_145b07e60.m_index = 0;
    }
    hkgpMeshBase::Edge best = DAT_145b07e60;
    int progress = i * 100 / numTriangleToRemove;
    if (progress != lastProgress) {
      lastProgress = progress;
      char reportBuf[512];
      hkErrStream ostr(reportBuf, 512);
      ostr << "Progress: " << progress << " %";
      hkError::messageReport(-1, reportBuf,
                             "GeometryProcessing\\Mesh\\hkgpMesh.cpp", 3321);
    }
    hkgpMeshBase::Edge first = {m_firstTriangle, 0};
    for (MeshEdgeIterator e(first); e; e.advance()) {
      if (e.isBound()) {
        const hkVector4f &endData = e.end()->m_data;
        const hkVector4f &startData = e.start()->m_data;
        hkSimdFloat32 sum =
            startData.getComponent<0>() + endData.getComponent<0>();
        if (sum.isLess(cost)) {
          cost = sum;
          best = e;
        }
      }
    }
    if (!best.m_triangle || !cost.isLess(hkSimdFloat32::fromFloat(maxCost)))
      break;
    best.end()->m_data.setComponent<0>(cost);
    best.start()->m_data.setComponent<0>(cost);
    hkgpMeshBase::MeshVertex *a = best.end(), *b = best.start();
    a->m_position.setInterpolate(
        a->m_position, b->m_position,
        hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    collapseEdge(best, false);
  }
}
}   // namespace f4m_141956ab0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141956da0
namespace f4m_141956da0 {

class hkGeometryProcessing
{
public:
    static hkVector4f __cdecl computeMedian(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c);
};

namespace hkgpTopology {
__forceinline unsigned nextIndex(unsigned i) { return (9 >> (i << 1)) & 3; }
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
    __forceinline VERTEXPTR end() const { return next().start(); }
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
    static __forceinline hkVector4f triangleMedian(const Triangle* t)
    {
        return hkGeometryProcessing::computeMedian(t->vertex(0)->m_position, t->vertex(1)->m_position, t->vertex(2)->m_position);
    }
    static __forceinline hkSimdFloat32 triangleArea(const Triangle* t)
    {
        hkVector4f e0; e0.setSub(t->vertex(1)->m_position, t->vertex(0)->m_position);
        hkVector4f e1; e1.setSub(t->vertex(2)->m_position, t->vertex(0)->m_position);
        hkVector4f n; n.setCross(e0, e1);
        return n.length<3>();
    }
    void applyLaplacianSmoothing(float iterations);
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

// src: PC_PDB_2019 0x141956da0
void hkgpMesh::applyLaplacianSmoothing(float iterations)
{
    hkSimdFloat32 its; its.setFromFloat(iterations);
    while (its.isGreaterZero())
    {
        hkSimdFloat32 c; c.setMin(its, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        for (EdgeIterator i = getEdgeIterator(); i; ++i)
        {
            hkInplaceArray<Edge, 16> fan;
            FanCollector collector(fan);
            i().applyFan(collector);
            bool boundary = false;
            // Q14: fan size read once for the boundary scan
            const int numFan = fan.getSize();
            for (int k = 0; k < numFan; ++k)
            {
                if (fan[k].isNaked() || fan[k].next().isNaked())
                {
                    boundary = true;
                    break;
                }
            }
            if (!boundary)
            {
                hkVector4f sumPos; sumPos.setZero();
                hkSimdFloat32 sumW; sumW.setZero();
                for (int k = 0; k < fan.getSize(); ++k)
                {
                    // Q14: median declared then assigned
                    hkVector4f median; median = triangleMedian(fan[k].m_triangle);
                    const hkSimdFloat32 area = triangleArea(fan[k].m_triangle);
                    sumPos.addMul(median, area);
                    sumW.add(area);
                }
                if (sumW.isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
                {
                    sumPos.mul(sumW.reciprocal());
                    hkVector4f& p = i().start()->m_position;
                    p.setInterpolate(p, sumPos, c);
                }
            }
        }
        its.sub(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    }
}
}   // namespace f4m_141956da0
