// src/f4staging/f4blk_141950000_4_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141954180
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141954180 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" void FUN_141951650(void* mesh, void* edges);

// src: RTTI and bindEdgeList signature
struct hkgpMeshBase
{
    struct Vertex;

    // src: reasoned from triangle traversal and edge adjacency
    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        hkUlong m_links[3];
        hkVector4f m_plane;
        int m_partId;
    };

    // src: reasoned from the stored triangle and edge index
    struct Edge
    {
        Edge() {}
        Edge(Triangle* triangle, int index) : m_triangle(triangle), m_index(index) {}

        Triangle* m_triangle;
        int m_index;

        // src: reasoned from the triangle pointer and index packed together
        hkUlong getLinkBits() const
        {
            return m_triangle->m_links[m_index];
        }

        // src: reasoned from clearing the triangle's link for this side
        void clearLink() const
        {
            m_triangle->m_links[m_index] = 0;
        }

        // src: twin hkgpConvexHullImpl edge unbind
        void unbind() const
        {
            if (getLinkBits() & ~hkUlong(3))
            {
                const hkUlong link = getLinkBits();
                Edge adjacent;
                adjacent.m_index = static_cast<int>(link) & 3;
                adjacent.m_triangle = reinterpret_cast<Triangle*>(link & ~hkUlong(3));
                adjacent.clearLink();
            }
            clearLink();
        }
    };
};

// src: RTTI and the mesh base layout
template <class Edge, class Vertex, class Triangle, class Allocator>
class hkgpAbstractMesh
{
public:
    virtual ~hkgpAbstractMesh();

protected:
    // src: reasoned from the mesh's storage and intrusive lists
    hkArray<Vertex*, Allocator> m_vertexStorage;
    hkArray<Triangle*, Allocator> m_triangleStorage;
    Vertex* m_firstVertex;
    Triangle* m_firstTriangle;
    Triangle* m_lastTriangle;
};

class hkgpConvexHull;

// src: PC_PDB_2019 0x141954180
class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex,
                                          hkgpMeshBase::Triangle, hkContainerHeapAllocator>
{
public:
    void flipPartOrientation(int id);
    // src: PC_PDB_2019 0x141951650
    void bindEdgeList(hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator>& edges);

private:
    struct IConvexOverlap;
    const IConvexOverlap* m_iconvexoverlap;
    void* m_trianglesTree;
    hkArray<hkVector4f> m_randSamples;
    hkArray<hkVector4f> m_planes;
    hkArray<hkgpMeshBase::Triangle*> m_planeRoots;
    hkgpConvexHull* m_convexHull;
    bool m_hasErrors;
    bool m_hasPerVertexNormals;
    float m_epsMinEdgeSqLength;
    float m_epsMinTwiceTriangleArea;
};

// src: PC_PDB_2019 0x141954180
void hkgpMesh::flipPartOrientation(int id)
{
    typedef hkgpMeshBase::Edge Edge;
    typedef hkgpMeshBase::Triangle Triangle;

    Triangle* triangle = m_firstTriangle;
    hkArrayBase<Edge> toBind;
    for (; triangle; triangle = triangle->m_next)
    {
        if (triangle->m_partId == id)
        {
            const __m128i sign = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);
            const __m128 signs = _mm_castsi128_ps(_mm_shuffle_epi32(sign, 0));
            triangle->m_plane.m_quad = _mm_xor_ps(signs, triangle->m_plane.m_quad);
            for (int index = 0; index < 3; ++index)
            {
                toBind._pushBack(hkContainerHeapAllocator::s_alloc, Edge(triangle, index));
            }
            hkMath::swap(triangle->m_vertices[0], triangle->m_vertices[1]);
        }
    }

    int index = 0;
    if (toBind.getSize() > 0)
    {
        do
        {
            const Edge& edge = toBind[index];
            edge.unbind();
            ++index;
        } while (index < toBind.getSize());
    }

    FUN_141951650(this, &toBind);
    m_hasPerVertexNormals = false;
    toBind._clearAndDeallocate(hkContainerHeapAllocator::s_alloc);
}
}   // namespace f4m_141954180
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
