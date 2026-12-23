// src/f4staging/f4blk_141940000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141949910
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141949910 {
// The SSE constants are shared within this Havok unit.
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450

extern const hkSimdFloat32 DAT_143828680; // Float epsilon, broadcast to four lanes.

struct hkgpMeshBase
{
    struct MeshVertex
    {
        MeshVertex* m_next;
        MeshVertex* m_previous;
        char m_geometryPrefix[0x10];
        hkVector4f m_position;
        char m_attributes[0x24];
        int m_tag;
    };

    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_previous;
        MeshVertex* m_vertices[3];
        // Each link packs the adjacent triangle pointer and its edge index in the low two bits.
        hkUlong m_links[3];
    };

    struct Edge;
};

namespace hkgpTopology
{
template<class MeshBase, class Vertex, class Triangle, class VertexHandle>
struct Edge
{
    typedef typename MeshBase::Edge MeshEdge;

    Edge() {}
    Edge(Triangle* triangle, int index) : m_triangle(triangle), m_index(index) {}
    explicit Edge(hkUlong packed)
    {
        m_index = int(packed) & 3;
        m_triangle = linkedTriangle(packed);
    }

    // Two bits per edge encode the cycles 1, 2, 0 and 2, 0, 1.
    static hkLong nextIndex(int index) { return (hkLong(9) >> (index * 2)) & 3; }
    static int nextLinkIndex(int index) { return (9 >> (index * 2)) & 3; }
    static int previousIndex(int index) { return (0x12 >> (index * 2)) & 3; }
    static Triangle* linkedTriangle(hkUlong link) { return reinterpret_cast<Triangle*>(link & ~hkUlong(3)); }

    VertexHandle start() const { return m_triangle->m_vertices[m_index]; }
    VertexHandle end() const { return m_triangle->m_vertices[nextIndex(m_index)]; }
    hkUlong link() const { return m_triangle->m_links[m_index]; }
    MeshEdge next() const { return MeshEdge(m_triangle, nextLinkIndex(m_index)); }
    MeshEdge previous() const { return MeshEdge(m_triangle, previousIndex(m_index)); }
    Triangle* adjacentTriangle() const { return linkedTriangle(link()); }
    bool isValid() const { return m_triangle != 0; }

    MeshEdge inverse() const { return MeshEdge(link()); }
    MeshEdge nextAroundStart() const { return previous().inverse(); }

    MeshEdge previousAroundStart() const
    {
        hkUlong neighbor = link();
        return MeshEdge(linkedTriangle(neighbor), nextLinkIndex(int(neighbor & 3)));
    }

    hkUlong key() const { return hkUint32(m_index) + reinterpret_cast<hkUlong>(m_triangle); }

    template<class Operation>
    __forceinline void applyFan(Operation& operation) const
    {
        const MeshEdge first(m_triangle, m_index);
        MeshEdge edge = first;
        do
        {
            operation(edge);
            const MeshEdge next = edge.nextAroundStart();
            edge = next;
            if (!next.isValid() || next.key() == first.key())
                break;
        } while (true);

        if (!edge.isValid())
        {
            for (edge = first.previousAroundStart(); edge.isValid(); edge = edge.previousAroundStart())
            {
                operation(edge);
            }
        }
    }

    Triangle* m_triangle;
    int m_index;
};
}

struct hkgpMeshBase::Edge : hkgpTopology::Edge<hkgpMeshBase, MeshVertex, Triangle, MeshVertex*>
{
    typedef hkgpTopology::Edge<hkgpMeshBase, MeshVertex, Triangle, MeshVertex*> Base;

    Edge() {}
    Edge(Triangle* triangle, int index) : Base(triangle, index) {}
    explicit Edge(hkUlong packed) : Base(packed) {}
};

class hkgpMesh : public hkReferencedObject
{
public:
    struct SimplifyConfig
    {
        hkSimdFloat32 m_minNormalDot;
        hkSimdFloat32 m_maxAreaChange;
    };

    void simplify(const SimplifyConfig& config);
    bool setPlane(const hkgpMeshBase::Triangle* triangle, hkVector4f& plane, bool normalize);
    void collapseEdge(hkgpMeshBase::Edge edge, bool updatePlanes);
    int removeOrphanVertices();
    void invalidateConvexHull();
    void setVerticesTag(int tag);

private:
    typedef hkgpMeshBase::Edge Edge;
    typedef hkgpMeshBase::Triangle Triangle;
    typedef hkgpMeshBase::MeshVertex Vertex;

    struct FanEdgeCollector
    {
        __forceinline void operator()(const Edge& edge)
        {
            m_edges.pushBack(edge);
        }

        __forceinline void setVerticesTag(int tag) const
        {
            for (int i = 0; i < m_edges.getSize(); ++i)
                m_edges[i].end()->m_tag = tag;
        }

        hkInplaceArray<Edge, 16> m_edges;
    };

    struct CollapseMetric
    {
        __forceinline void operator()(Edge edge)
        {
            Triangle* triangle = edge.m_triangle;
            m_oldArea.add(triangleArea2(triangle));
            hkVector4f oldPlane;
            m_mesh->setPlane(triangle, oldPlane, true);

            hkVector4f oldPosition = edge.start()->m_position;
            edge.start()->m_position = m_position;
            hkSimdFloat32 newArea = triangleArea2(triangle);
            hkVector4f newPlane;
            m_mesh->setPlane(triangle, newPlane, true);
            edge.start()->m_position = oldPosition;

            if (newArea.isGreater(DAT_143828680))
            {
                m_minNormalDot.setMin(m_minNormalDot, oldPlane.dot<3>(newPlane));
                m_newArea.add(newArea);
            }
        }

        static __forceinline hkSimdFloat32 triangleArea2(const Triangle* triangle)
        {
            hkVector4f sideA, sideB, normal;
            sideA.setSub(triangle->m_vertices[1]->m_position, triangle->m_vertices[0]->m_position);
            sideB.setSub(triangle->m_vertices[2]->m_position, triangle->m_vertices[0]->m_position);
            normal.setCross(sideA, sideB);
            return normal.length<3>();
        }

        hkgpMesh* m_mesh;
        hkVector4f m_position;
        hkSimdFloat32 m_minNormalDot;
        hkSimdFloat32 m_oldArea;
        hkSimdFloat32 m_newArea;
    };

    Vertex* m_lastVertex;
    Vertex* m_vertices;
    int m_vertexCount;
    Triangle* m_lastTriangle;
    Triangle* m_triangles;
};

static_assert(sizeof(hkgpMeshBase::Edge) == 0x10, "edge layout");
static_assert(offsetof(hkgpMeshBase::Triangle, m_links) == 0x28, "triangle link layout");
static_assert(offsetof(hkgpMeshBase::MeshVertex, m_position) == 0x20, "vertex position layout");
static_assert(offsetof(hkgpMeshBase::MeshVertex, m_tag) == 0x54, "vertex tag layout");
static_assert(sizeof(hkgpMesh::SimplifyConfig) == 0x20, "simplify configuration layout");

// src: PC_PDB_2019 0x141949910
void hkgpMesh::simplify(const SimplifyConfig& config)
{
    bool changed;
    do
    {
        Triangle* triangle = m_triangles;
        changed = false;
        while (triangle)
        {
            Triangle* nextTriangle = triangle->m_next;
            for (int i = 0; i < 3; ++i)
            {
                const Edge edge(triangle, i);
                const Edge inverse = edge.inverse();
                if (!edge.adjacentTriangle())
                    continue;

                CollapseMetric metric;
                metric.m_mesh = this;
                metric.m_position = edge.end()->m_position;
                metric.m_oldArea = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
                metric.m_newArea = metric.m_oldArea;
                metric.m_minNormalDot = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
                edge.applyFan(metric);

                if (metric.m_minNormalDot.isLess(config.m_minNormalDot))
                    continue;
                hkSimdFloat32 areaChange;
                areaChange.setAbs(metric.m_oldArea - metric.m_newArea);
                if (areaChange.isGreater(config.m_maxAreaChange))
                    continue;

                // Keep boundary vertices intact: the start vertex must have a closed fan.
                FanEdgeCollector startFan;
                edge.applyFan(startFan);
                bool closed = true;
                const int edgeCount = startFan.m_edges.getSize();
                for (hkLong j = 0; j < edgeCount; ++j)
                {
                    const Edge& spoke = startFan.m_edges.begin()[j];
                    if (!spoke.adjacentTriangle() || !spoke.next().adjacentTriangle())
                    {
                        closed = false;
                        break;
                    }
                }
                if (!closed)
                    continue;

                FanEdgeCollector endFan;
                inverse.applyFan(endFan);
                // A tag of three identifies a neighbor common to the two endpoint fans.
                startFan.setVerticesTag(0);
                endFan.setVerticesTag(0);
                for (int j = 0; j < startFan.m_edges.getSize(); ++j)
                    ++startFan.m_edges[j].end()->m_tag;
                for (int j = 0; j < endFan.m_edges.getSize(); ++j)
                    endFan.m_edges[j].end()->m_tag += 2;

                int sharedVertices = 0;
                const int startFanSize = startFan.m_edges.getSize();
                for (int j = 0; j < startFanSize; ++j)
                {
                    if (startFan.m_edges[j].end()->m_tag == 3)
                        ++sharedVertices;
                }
                if (sharedVertices == 2)
                {
                    // Both triangles incident to this edge are about to be removed.
                    if (nextTriangle == triangle || nextTriangle == inverse.m_triangle)
                        nextTriangle = edge.next().adjacentTriangle();
                    collapseEdge(edge, false);
                    changed = true;
                    break;
                }
            }
            triangle = nextTriangle;
        }
    } while (changed);

    removeOrphanVertices();
    invalidateConvexHull();
    setVerticesTag(-1);
}
}   // namespace f4m_141949910
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
