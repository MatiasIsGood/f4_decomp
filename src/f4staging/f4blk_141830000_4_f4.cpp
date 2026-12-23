// src/f4staging/f4blk_141830000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141834580
namespace f4m_141834580 {
// A node of the geometry graph: its vertex and its outgoing edges. The copy constructor starts with an empty edge
// array and copies the vertex index and the edges (each edge with its own copy constructor and assignment).

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

class hkGeometryUtils
{
public:
    struct Node
    {
        struct Triangle
        {
            hkUint32 m_indices[3];
            hkUint32 m_sortedIndices[3];
        };

        struct Edge
        {
            Edge(const Edge& other);
            Edge& operator=(const Edge& other);

            hkUint32 m_endpointIndex;
            hkArray<Triangle, ContainerHeap> m_triangles;
            hkArray<hkUint32, ContainerHeap> m_triangleIndices;
            int m_numIncoming;
            int m_numOutgoing;
            bool m_nonManifold;
            bool m_inconsistentWinding;
            bool m_processed;
        };

        Node(const Node& other);
        Node& operator=(const Node& other);

        hkUint32 m_vertexIndex;
        hkArray<Edge, ContainerHeap> m_edges;
    };
};

// src: PC_PDB_2019 0x141834580
hkGeometryUtils::Node::Node(const Node& other)
{
    m_vertexIndex = other.m_vertexIndex;
    m_edges = other.m_edges;
}
}   // namespace f4m_141834580

// @f4 0x141834740
namespace f4m_141834740 {
// A node of the geometry graph: its vertex and its outgoing edges. Assignment copies the vertex index and the edge
// array (edges are copied with their own copy constructor and assignment).

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

class hkGeometryUtils
{
public:
    struct Node
    {
        struct Triangle
        {
            hkUint32 m_indices[3];
            hkUint32 m_sortedIndices[3];
        };

        struct Edge
        {
            Edge(const Edge& other);
            Edge& operator=(const Edge& other);

            hkUint32 m_endpointIndex;
            hkArray<Triangle, ContainerHeap> m_triangles;
            hkArray<hkUint32, ContainerHeap> m_triangleIndices;
            int m_numIncoming;
            int m_numOutgoing;
            bool m_nonManifold;
            bool m_inconsistentWinding;
            bool m_processed;
        };

        Node& operator=(const Node& other);

        hkUint32 m_vertexIndex;
        hkArray<Edge, ContainerHeap> m_edges;
    };
};

// src: PC_PDB_2019 0x141834740
hkGeometryUtils::Node& hkGeometryUtils::Node::operator=(const Node& other)
{
    m_vertexIndex = other.m_vertexIndex;
    m_edges = other.m_edges;
    return *this;
}
}   // namespace f4m_141834740

// @f4 0x141834f50
namespace f4m_141834f50 {
// Recording a triangle edge at a geometry graph node: an existing edge to the same endpoint gets the triangle added
// and its winding/manifold flags updated; otherwise a new edge is created for it.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

class hkGeometryUtils
{
public:
    struct Node
    {
        struct Triangle
        {
            hkUint32 m_indices[3];
            hkUint32 m_sortedIndices[3];
        };

        struct Edge
        {
            Edge(hkUint32 endpointIndex, const Triangle& triangle, hkUint32 triangleIndex);
            Edge(const Edge& other);
            Edge& operator=(const Edge& other);

            hkUint32 m_endpointIndex;
            hkArray<Triangle, ContainerHeap> m_triangles;
            hkArray<hkUint32, ContainerHeap> m_triangleIndices;
            int m_numIncoming;
            int m_numOutgoing;
            bool m_nonManifold;
            bool m_inconsistentWinding;
            bool m_processed;
        };

        Edge* findEdge(hkUint32 endpointIndex);
        void addEdge(hkUint32 endpointIndex, const Triangle& triangle, hkUint32 triangleIndex, bool incoming);

        hkUint32 m_vertexIndex;
        hkArray<Edge, ContainerHeap> m_edges;
    };
};

// src: PC_PDB_2019 0x141834f50
void hkGeometryUtils::Node::addEdge(hkUint32 endpointIndex, const Triangle& triangle, hkUint32 triangleIndex, bool incoming)
{
    Edge* edge = findEdge(endpointIndex);
    if (edge)
    {
        if (incoming)
            edge->m_numIncoming++;
        else
            edge->m_numOutgoing++;
        if (edge->m_numIncoming > 1 || edge->m_numOutgoing > 1)
            edge->m_inconsistentWinding = true;
        edge->m_triangleIndices.pushBack(triangleIndex);
        edge->m_triangles.pushBack(triangle);
        if (edge->m_triangleIndices.getSize() > 2)
            edge->m_nonManifold = true;
    }
    else
    {
        Edge e(endpointIndex, triangle, triangleIndex);
        if (incoming)
            e.m_numIncoming++;
        else
            e.m_numOutgoing++;
        m_edges.pushBack(e);
    }
}
}   // namespace f4m_141834f50
