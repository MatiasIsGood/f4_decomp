// src/f4staging/f4blk_141940000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1419474c0
namespace f4m_1419474c0 {
// src: PC_PDB_2019 0x1419474c0

// An array whose initial buffer comes from the thread's stack allocator.
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = hkAllocateStack<T>(capacity, "hkLocalArray");
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
        {
            this->m_size = 0;
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

struct hkgpMeshBase
{
    typedef hkUlong Uid;

    struct Triangle
    {
        __forceinline Uid& link(int i) { return m_links[i]; }

        Triangle* m_next;      // 00
        Triangle* m_prev;      // 08
        void* m_vertices[3];   // 10
        Uid m_links[3];        // 28
    };

    // A triangle side: the triangle and the side index (0-2), packed in a Uid as pointer plus index.
    struct Edge
    {
        __forceinline Edge(Triangle* t, unsigned int i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(Uid uid)
        {
            m_index = static_cast<unsigned int>(uid & 3);
            m_triangle = reinterpret_cast<Triangle*>(uid & ~(Uid)3);
        }

        __forceinline static int prev(int i) { return (0x12 >> (i << 1)) & 3; }
        __forceinline Uid uid() const { return reinterpret_cast<Uid>(m_triangle) + m_index; }
        __forceinline Triangle* triangle() const { return m_triangle; }
        __forceinline bool isValid() const { return m_triangle != 0; }
        __forceinline bool operator!=(const Edge& e) const { return uid() != e.uid(); }
        __forceinline Edge prev() const { return Edge(m_triangle, prev(m_index)); }
        __forceinline Edge link() const { return Edge(m_triangle->link(m_index)); }

        Triangle* m_triangle;   // 00
        unsigned int m_index;   // 08
    };
};

class hkgpMesh
{
public:
    struct Location
    {
        struct Region
        {
            enum eType
            {
                NONE,       // src: reasoned
                TRIANGLE,   // src: reasoned
                EDGE,       // src: reasoned
                VERTEX      // src: reasoned
            };

            static unsigned int hasCommonSuperset(const Region* const* regions, int numRegions);

            eType m_type;                  // 00
            hkgpMeshBase::Edge m_feature;  // 08
        };
    };
};

unsigned int hkgpMesh::Location::Region::hasCommonSuperset(const Region* const* regions, int numRegions)
{
    hkLocalArray<hkgpMeshBase::Triangle*> atoms(64);
    for (int i = 0; i < numRegions; ++i)
    {
        hkgpMeshBase::Edge edge = regions[i]->m_feature;
        switch (regions[i]->m_type)
        {
        case TRIANGLE:
            atoms.pushBack(edge.m_triangle);
            break;
        case EDGE:
            atoms.pushBack(edge.m_triangle);
            edge = edge.link();
            if (edge.isValid())
            {
                atoms.pushBack(edge.m_triangle);
            }
            break;
        case VERTEX:
            do
            {
                atoms.pushBack(edge.m_triangle);
                edge = edge.prev().link();
                if (!edge.isValid())
                {
                    break;
                }
            } while (edge != regions[i]->m_feature);
            break;
        }
    }
    for (int i = 0; i < numRegions; ++i)
    {
        if (atoms.indexOf(regions[i]->m_feature.triangle()) == -1)
        {
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_1419474c0

// @f4 0x141947820
namespace f4m_141947820 {
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

struct hkgpMeshBase {
    struct Edge;
    struct Vertex;
    struct Triangle;
};

template <class Item>
struct hkgpMeshPool {
    struct Block;
    Block* m_blocks;
    Item* m_free;
    int m_numItems;

    hkgpMeshPool() : m_blocks(0), m_free(0), m_numItems(0) {}
};

template <class Edge, class Vertex, class Triangle, class Allocator>
class hkgpAbstractMesh : public hkReferencedObject {
public:
    virtual void reset() = 0;

protected:
    hkgpMeshPool<Vertex> m_vertices;
    hkgpMeshPool<Triangle> m_triangles;
};

class hkgpConvexHull;

class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle,
                                        hkContainerHeapAllocator> {
public:
    class IConvexOverlap;

    hkgpMesh();
    virtual ~hkgpMesh();
    virtual void reset();

private:
    struct TriangleTree {
        struct Node {
            hkAabb m_bounds;
            unsigned char nodeLinks[32];
        };

        hkArray<Node> m_nodes;
        Node* m_root;
        Node* m_free;
        unsigned __int64 m_numLeaves;

        __forceinline TriangleTree() : m_root(0)
        {
            m_nodes._clearAndDeallocate(DAT_14382a4d0);
            m_root = 0;
            m_numLeaves = 0;
            m_free = 0;
        }

        static void* operator new(hk_size_t size) throw()
        {
            hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
            return router->heap().blockAlloc(static_cast<int>(size));
        }
    };

    const IConvexOverlap* m_iconvexoverlap;
    TriangleTree* m_trianglesTree;
    hkArray<hkVector4f> m_randSamples;
    hkArray<hkVector4f> m_planes;
    hkArray<hkgpMeshBase::Triangle*> m_planeRoots;
    hkgpConvexHull* m_convexHull;
    bool m_hasErrors;
    bool m_hasPerVertexNormals;
    float m_epsMinEdgeSqLength;
    float m_epsMinTwiceTriangleArea;
};

extern const hkgpMesh::IConvexOverlap DAT_1438382d0;

// src: PC_PDB_2019 0x141947820
hkgpMesh::hkgpMesh()
    : m_convexHull(0), m_epsMinEdgeSqLength(1.0e-10f), m_epsMinTwiceTriangleArea(8.660254e-11f)
{
    m_iconvexoverlap = &DAT_1438382d0;
    m_trianglesTree = new TriangleTree;
    reset();
}
}   // namespace f4m_141947820
