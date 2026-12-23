// src/f4staging/f4blk_141960000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141968490
namespace f4m_141968490 {
struct Object_141968490
{
    uint64_t unk00;                
    uint64_t unk08;                
    uint64_t unk10;                
    uint64_t unk18;                
    uint64_t unk20;                
    uint64_t unk28;                
    uint64_t unk30;                
    uint64_t unk38;                
    uint64_t unk40;                
    uint64_t unk48;                
    uint32_t unk50;                
    int32_t value54;               
};

struct Element_141968490
{
    Object_141968490* object;      
    uint64_t unk08;                
};

struct Container_141968490
{
    Element_141968490* elements;   
    int32_t count;                 
};

struct Context_141968490
{
    uint64_t unk00;                
    int32_t result;                
    int32_t unk0C;                 
};

extern uint8_t DAT_14382a4d0;

void FUN_1416dcd00(Context_141968490* context, void* data, uint32_t capacity);
int FUN_1416dc990(Context_141968490* context, int64_t value, int flag);
void FUN_1416dca50(Context_141968490* context, void* data, int64_t value, int flag);
void FUN_1416dc710(Context_141968490* context, void* data);
void FUN_1416dc570(Context_141968490* context);

int FUN_141968490(Container_141968490* container)
{
    Context_141968490 context;
    context.unk0C = -1;
    context.unk00 = 0;
    context.result = 0;
    FUN_1416dcd00(&context, &DAT_14382a4d0, 16);

    for (int i = 0; i < container->count; ++i)
    {
        if (FUN_1416dc990(&context, container->elements[i].object->value54, 0) == 0)
            FUN_1416dca50(&context, &DAT_14382a4d0, container->elements[i].object->value54, 1);
    }

    int result = context.result;
    result &= ~(1u << 31);
    FUN_1416dc710(&context, &DAT_14382a4d0);
    FUN_1416dc570(&context);
    return result;
}
}   // namespace f4m_141968490

// @f4 0x141968770
namespace f4m_141968770 {
class hkgpMeshBase
{
public:
    struct Vertex;
    struct Triangle;

    struct Edge
    {
        Triangle* m_triangle;
        int m_index;

        Edge() {}
        Edge(int index, Triangle* triangle) : m_triangle(triangle), m_index(index) {}

        bool hasLink() const;
        bool operator!=(const Edge& other) const { return key() != other.key(); }
        Vertex* start() const;
        Vertex* end() const;
        bool closesWith(const Edge& leading) const;

    private:
        hkUlong key() const { return reinterpret_cast<hkUlong>(m_triangle) + static_cast<hkUint32>(m_index); }
    };

    struct Triangle
    {
        char m_privateHeader[0x10];
        Vertex* m_vertices[3];
        hkUlong m_links[3];   // The low two bits hold the adjacent edge index.
    };
};

inline bool hkgpMeshBase::Edge::hasLink() const
{
    return (m_triangle->m_links[m_index] & ~hkUlong(3)) != 0;
}

inline hkgpMeshBase::Vertex* hkgpMeshBase::Edge::start() const
{
    return m_triangle->m_vertices[m_index];
}

inline hkgpMeshBase::Vertex* hkgpMeshBase::Edge::end() const
{
    // The two-bit fields of 9 encode the next edge: 1, 2, 0.
    return m_triangle->m_vertices[(hkLong(9) >> (2 * m_index)) & 3];
}

__forceinline bool hkgpMeshBase::Edge::closesWith(const Edge& leading) const
{
    const Triangle* triangle = m_triangle;
    if (!triangle) {
        return true;
    }
    const int trailingIndex = m_index;
    const int leadingIndex = leading.m_index;
    const Triangle* leadingTriangle = leading.m_triangle;
    return leadingTriangle->m_vertices[leadingIndex] == triangle->m_vertices[(hkLong(9) >> (2 * trailingIndex)) & 3] &&
           leadingTriangle->m_vertices[(hkLong(9) >> (2 * leadingIndex)) & 3] == triangle->m_vertices[trailingIndex];
}

class hkgpMeshInternals
{
public:
    struct Ring
    {
        __forceinline void* operator new(hk_size_t size)
        {
            return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
        }
        __forceinline void operator delete(void* ring, hk_size_t size)
        {
            hkMemoryRouter::getInstance().heap().blockFree(ring, static_cast<int>(size));
        }
        __forceinline ~Ring() {}

        struct Element
        {
            hkgpMeshBase::Edge m_edge;
            char m_privateData[0x30];
        };

        hkArray<Element> m_edges;
    };

    static Ring* createRing(hkgpMeshBase::Edge edge);
};

// src: PC_PDB_2019 0x141968770
hkgpMeshInternals::Ring* hkgpMeshInternals::createRing(hkgpMeshBase::Edge edge)
{
    Ring* ring = 0;
    if (!edge.hasLink()) {
        const hkgpMeshBase::Edge first = edge;
        ring = new Ring;
        do {
            ring->m_edges.expandOne().m_edge = edge;
            const int index = edge.m_index;
            const int shift = index + index;
            hkgpMeshBase::Triangle* triangle = edge.m_triangle;
            if (triangle->m_vertices[(hkLong(9) >> static_cast<hkUint8>(shift)) & 3] == first.start()) {
                break;
            }
            edge = hkgpMeshBase::Edge((9 >> shift) & 3, triangle);
            while (edge.hasLink()) {
                hkUlong packed = edge.m_triangle->m_links[edge.m_index];
                int linkedIndex = static_cast<int>(packed);
                packed &= ~hkUlong(3);
                linkedIndex &= 3;
                hkgpMeshBase::Triangle* linkedTriangle = reinterpret_cast<hkgpMeshBase::Triangle*>(packed);
                edge = hkgpMeshBase::Edge((9 >> (linkedIndex + linkedIndex)) & 3, linkedTriangle);
            }
        } while (edge != first);

        if (ring->m_edges.getSize() > 0 && ring->m_edges[0].m_edge.start() != ring->m_edges.back().m_edge.end()) {
            ring->m_edges.clear();
        }
        if (ring->m_edges.getSize() < 3) {
            if (ring->m_edges.getSize() != 2 || !ring->m_edges[1].m_edge.closesWith(ring->m_edges[0].m_edge)) {
                ring->~Ring();
                Ring::operator delete(ring, sizeof(Ring));
                ring = 0;
            }
        }
    }
    return ring;
}
}   // namespace f4m_141968770
