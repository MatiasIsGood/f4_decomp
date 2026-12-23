// src/f4staging/f4blk_141940000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14194f000
#pragma push_macro("g_vectorfConstants")
namespace f4m_14194f000 {
#define g_vectorfConstants DAT_143828450

// src: RTTI hkgpMeshBase template arguments; triangle list and plane layouts from mesh routines.
class hkgpMeshBase
{
public:
    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_previous;
        struct Vertex* m_vertices[3];
        hkUlong m_links[3];
        hkVector4f m_plane;
        int m_partId;
        int m_planeIndex;
        int m_material;
    };

    struct Edge
    {
        Edge(Triangle* triangle, int index) : m_triangle(triangle), m_index(index) {}

        Triangle* m_triangle;
        int m_index;
    };
};

class hkgpMesh : public hkReferencedObject, public hkgpMeshBase
{
public:
    int buildPlaneIndices(float normalThreshold, float distanceThreshold, bool matchMaterials);
    void fetchAreaSortedTriangles(hkArray<Triangle*>& triangles, bool resetPlaneIndices) const;

private:
    char m_vertexList[0x18];
    struct
    {
        void* m_pool;
        Triangle* m_head;
        int m_size;
    } m_triangles;
    char m_meshState[0x20];
    hkArray<hkVector4f> m_planes;
    hkArray<Triangle*> m_planeTriangles;
};

// src: PC_PDB_2019 0x14194f000
int hkgpMesh::buildPlaneIndices(float normalThreshold, float distanceThreshold, bool matchMaterials)
{
    m_planes.clear();
    m_planeTriangles.clear();
    if (m_triangles.m_size == 0)
    {
        return 0;
    }

    hkArray<Triangle*> triangles;
    fetchAreaSortedTriangles(triangles, true);
    hkArray<Edge> pending;
    const hkSimdFloat32 minNormalDot = hkSimdFloat32::fromFloat(normalThreshold);
    const hkSimdFloat32 maxDistance = hkSimdFloat32::fromFloat(distanceThreshold);

    for (int triangleIndex = 0; triangleIndex < triangles.getSize(); ++triangleIndex)
    {
        Triangle* triangle = triangles[triangleIndex];
        if (triangle->m_planeIndex >= 0)
        {
            continue;
        }
        if (triangle->m_plane.isNormalized<3>(1e-4f))
        {
            hkVector4f plane;
            plane.load<4>(&triangle->m_plane(0));
            triangle->m_planeIndex = m_planes.getSize();
            pending.clear();
            const Edge firstEdge(triangle, 0);
            pending.pushBack(firstEdge);
            pending.pushBack(Edge(triangle, 1));
            pending.pushBack(Edge(triangle, 2));
            m_planes.pushBack(plane);
            m_planeTriangles.pushBack(triangle);

            while (pending.getSize() != 0)
            {
                const Edge& edge = pending[pending.getSize() - 1];
                const hkUlong link = edge.m_triangle->m_links[edge.m_index];
                pending.popBack();
                const int neighborEdge = static_cast<int>(link & 3);
                Triangle* neighbor = reinterpret_cast<Triangle*>(link & ~hkUlong(3));
                if (neighbor && neighbor->m_planeIndex == -1 &&
                    (!matchMaterials || neighbor->m_material == triangle->m_material))
                {
                    if (plane.dot<3>(neighbor->m_plane).isGreaterEqual(minNormalDot))
                    {
                        hkSimdFloat32 distance;
                        distance.setAbs(plane.getComponent<3>() - neighbor->m_plane.getComponent<3>());
                        if (!distance.isGreater(maxDistance))
                        {
                            neighbor->m_planeIndex = triangle->m_planeIndex;
                            const int edgeShift = 2 * neighborEdge;
                            pending.pushBack(Edge(neighbor, (0x09 >> edgeShift) & 3));
                            pending.pushBack(Edge(neighbor, (0x12 >> edgeShift) & 3));
                        }
                    }
                }
            }
        }
    }
    return m_planes.getSize();
}
}   // namespace f4m_14194f000
#pragma pop_macro("g_vectorfConstants")
