// src/f4staging/f4blk_141950000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141951510
namespace f4m_141951510 {
// src: PC_PDB_2019 mesh types; reasoned names for the linked lists and tagged adjacency.
struct hkgpMeshBase
{
    struct Vertex;

    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        hkUlong m_links[3];
    };

    struct Edge
    {
        Triangle* m_triangle;
        int m_index;

        static int nextIndex(int index)
        {
            // Two bits per index encode the successor sequence 1, 2, 0.
            return static_cast<int>((hkLong(9) >> (index << 1)) & 3);
        }

        bool isNaked() const
        {
            return (m_triangle->m_links[m_index] & ~hkUlong(3)) == 0;
        }

        Vertex* start() const
        {
            return m_triangle->m_vertices[m_index];
        }

        Vertex* end() const
        {
            return m_triangle->m_vertices[nextIndex(m_index)];
        }

        void bind(const Edge& other) const
        {
            if (m_triangle)
            {
                m_triangle->m_links[m_index] =
                    reinterpret_cast<hkUlong>(other.m_triangle) + static_cast<hkUint32>(other.m_index);
            }
        }
    };
};

// src: PC_PDB_2019 mesh base; reasoned names for the pool-backed lists.
template <class Edge, class Vertex, class Triangle, class Allocator>
class hkgpAbstractMesh
{
protected:
    virtual ~hkgpAbstractMesh();

    template <class Item>
    struct List
    {
        struct Pool;
        Pool* m_pools;
        Item* m_freeItems;
        Item* m_head;
    };

    List<Vertex> m_vertices;
    List<Triangle> m_triangles;
};

// src: PC_PDB_2019
class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex,
                                      hkgpMeshBase::Triangle, hkContainerHeapAllocator>
{
public:
    bool bindEdge(hkgpMeshBase::Edge edge, bool onlyToNaked, bool mustMatch);
};

// src: PC_PDB_2019 0x141951510
bool hkgpMesh::bindEdge(hkgpMeshBase::Edge edge, bool onlyToNaked, bool mustMatch)
{
    const int sourceIndex = edge.m_index;
    hkgpMeshBase::Triangle* const sourceTriangle = edge.m_triangle;
    const hkBool requireNaked(onlyToNaked);
    if ((sourceTriangle->m_links[sourceIndex] & ~hkUlong(3)) == 0)
    {
        hkgpMeshBase::Vertex* start = sourceTriangle->m_vertices[sourceIndex];
        hkgpMeshBase::Vertex* end = sourceTriangle->m_vertices[hkgpMeshBase::Edge::nextIndex(sourceIndex)];
        hkgpMeshBase::Triangle* triangle = m_triangles.m_head;
        if (triangle)
        {
            do
            {
                int index = 0;
                do
                {
                    const hkgpMeshBase::Edge opposite = {triangle, index};
                    if ((!requireNaked || opposite.isNaked()) && opposite.end() == start && opposite.start() == end)
                    {
                        opposite.bind(edge);
                        edge.bind(opposite);
                        return true;
                    }
                } while (++index < 3);
                triangle = triangle->m_next;
            } while (triangle);
        }
        if (mustMatch)
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Unmatched edge";
            if (hkError::messageError(0x1fb636c8, assertBuf, "GeometryProcessing\\Mesh\\hkgpMesh.cpp", 2469))
            {
                __debugbreak();
            }
        }
        return false;
    }
    return true;
}
}   // namespace f4m_141951510
