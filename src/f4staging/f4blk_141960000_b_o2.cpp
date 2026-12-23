// src/f4staging/f4blk_141960000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14196b010
namespace f4m_14196b010 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7200(const void** alloc, void* arr, int elemSize);
struct Elem16 { uint64_t a, b; };
struct hkArray16 { Elem16* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
Elem16* FUN_14196b010(hkArray16* self) {
    if (self->m_size == (self->m_capacityAndFlags & 0x3fffffff)) {
        FUN_1414d7200(DAT_14382a4d0, self, (int)sizeof(Elem16));
    }
    return &self->m_data[self->m_size++];
}
}   // namespace f4m_14196b010

// @f4 0x14196b060
namespace f4m_14196b060 {
void FUN_1414d7200(void* allocator, void* array, int elemSize);
extern char DAT_14382a4d0;

struct Element_14196b060
{
    char data[0x20];
};

struct Array_14196b060
{
    Element_14196b060* FUN_14196b060();

    Element_14196b060* data;    // 0x00
    int size;                   // 0x08
    uint32_t capacityAndFlags;  // 0x0c
};

Element_14196b060* Array_14196b060::FUN_14196b060()
{
    if (size == (int)(capacityAndFlags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, this, 0x20);
    return &data[size++];
}
}   // namespace f4m_14196b060

// @f4 0x14196b120
namespace f4m_14196b120 {
struct HashKey {
    uint64_t low;
    uint64_t high;
};

struct HashItem {
    HashKey key;
    uint64_t value;
    uint64_t unk18;
};

struct HashBucket {
    HashItem* items;
    int32_t count;
    int32_t pad0c;
};

struct HashTable {
    HashItem* FUN_14196b120(uint32_t hash, const HashKey& key);

    HashBucket* buckets;
    uint32_t bucketCount;
};

// Finds the item with the key.
HashItem* HashTable::FUN_14196b120(uint32_t hash, const HashKey& key) {
    HashBucket& bucket = buckets[static_cast<int32_t>(hash % bucketCount)];
    int32_t found = -1;
    for (int32_t i = 0; i < bucket.count; ++i) {
        if (bucket.items[i].key.low == key.low && bucket.items[i].key.high == key.high) {
            found = i;
            break;
        }
    }
    if (found == -1) {
        return 0;
    }
    return &bucket.items[found];
}
}   // namespace f4m_14196b120

// @f4 0x14196b190
namespace f4m_14196b190 {
namespace hkgpMesh {

struct Vertex;

struct SingleEdge
{
    bool operator==(const SingleEdge& o) const
    {
        return (m_a == o.m_a && m_b == o.m_b) || (m_a == o.m_b && m_b == o.m_a);
    }

    const Vertex* m_a;
    const Vertex* m_b;
    char m_e[16];
    int m_refs;
    int pad;
};

}

struct EdgeArray
{
    int indexOf(const hkgpMesh::SingleEdge& t) const
    {
        for (int i = 0; i < m_size; i++)
        {
            if (t == m_data[i])
                return i;
        }
        return -1;
    }

    hkgpMesh::SingleEdge* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct BucketArray
{
    EdgeArray* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkGeometryProcessing {

template <class T, class A>
class HashTable
{
public:
    T* find(int hash, const T& value);

    BucketArray m_buckets;
    int m_numItems;
};

template <>
hkgpMesh::SingleEdge* HashTable<hkgpMesh::SingleEdge, void>::find(int hash, const hkgpMesh::SingleEdge& value)
{
    int b = (unsigned int)hash % (unsigned int)m_buckets.m_size;
    EdgeArray& bucket = m_buckets.m_data[b];
    int index = bucket.indexOf(value);
    if (index != -1)
        return &bucket.m_data[index];
    return 0;
}

}
}   // namespace f4m_14196b190

// @f4 0x14196b220
namespace f4m_14196b220 {
struct hkVector4f { __m128 m_quad; };
namespace hkgpMeshInternals { struct VertexPointer { const hkVector4f* m_vertex; void* m_data; }; }
struct VPArray { hkgpMeshInternals::VertexPointer* m_data; int m_size; int m_cap; };
struct VPArrayArray { VPArray* m_data; int m_size; int m_cap; };
static inline int indexOfVertex(const VPArray& arr, const hkVector4f& v)
{
    for (int i = 0; i < arr.m_size; i++)
    {
        if ((_mm_movemask_ps(_mm_cmpeq_ps(arr.m_data[i].m_vertex->m_quad, v.m_quad)) & 7) == 7)
            return i;
    }
    return -1;
}
namespace hkGeometryProcessing {
class HashTable
{
public:
    VPArrayArray m_buckets;
    int m_numItems;
    hkgpMeshInternals::VertexPointer* FUN_14196b220(const hkgpMeshInternals::VertexPointer& value);
};
// src: PC_PDB_2019 0x14196b220
hkgpMeshInternals::VertexPointer* HashTable::FUN_14196b220(const hkgpMeshInternals::VertexPointer& value)
{
    const hkVector4f& v = *value.m_vertex;
    float f[3];
    f[0] = ((const float*)&v)[0];
    f[1] = ((const float*)&v)[1];
    f[2] = ((const float*)&v)[2];
    unsigned int h = (*(unsigned int*)&f[0]) * 0x402e2f4bu ^ (*(unsigned int*)&f[1]) * 0x4037bad5u;
    h ^= (*(unsigned int*)&f[2]) * 0x728eebf3u;
    int bi = (int)(h % (unsigned int)m_buckets.m_size);
    VPArray& b = m_buckets.m_data[bi];
    int idx = indexOfVertex(b, v);
    return idx != -1 ? &b.m_data[idx] : 0;
}
}
}   // namespace f4m_14196b220

// @f4 0x14196b2e0
namespace f4m_14196b2e0 {
namespace hkgpMeshInternals {
struct VertexPointer {
	const hkVector4f* m_vertex;
	void* m_data;
};
}

namespace hkGeometryProcessing {
template <typename T, typename A>
class HashTable {
public:
	T* find(int hash, const T& value);
	hkArray<hkArray<T, A>, A> m_buckets;
	int m_numItems;
};

// src: PC_PDB_2019 0x14196b2e0
template <>
hkgpMeshInternals::VertexPointer*
HashTable<hkgpMeshInternals::VertexPointer, hkContainerHeapAllocator>::find(int hash, const hkgpMeshInternals::VertexPointer& value)
{
	hkArray<hkgpMeshInternals::VertexPointer, hkContainerHeapAllocator>& bucket = m_buckets[(unsigned)hash % (unsigned)m_buckets.getSize()];
	int index = -1;
	for (int i = 0; i < bucket.getSize(); i++) {
		if (bucket[i].m_vertex->equal(*value.m_vertex).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
			index = i;
			break;
		}
	}
	if (index == -1) {
		return 0;
	}
	return &bucket[index];
}
}
}   // namespace f4m_14196b2e0

// @f4 0x14196b820
namespace f4m_14196b820 {
namespace hkGeometryProcessing
{
template <class Value, class Allocator>
struct HashTable;

template <class Value, int BlockSize, class Allocator>
struct PoolAllocator
{
    struct Block;
    Block* m_blocks;
};
}

// src: PC_PDB_2019
class hkgpTriangulatorBase
{
public:
    struct VertexBase
    {
    };

    struct TriangleBase
    {
    };

    template <class Allocator>
    struct DefaultEdgeData;

    template <class EdgeData>
    struct EdgeDataPolicy
    {
    };

    template <class EdgeData, class Allocator>
    struct SparseEdgeDataPolicy : EdgeDataPolicy<EdgeData>
    {
        struct EdgeDataBox;
        hkGeometryProcessing::HashTable<EdgeDataBox, Allocator>* m_edgeData;
        hkGeometryProcessing::PoolAllocator<EdgeData, 32, Allocator> m_edgeDataAllocator;

        template <class Edge>
        Edge flipEdge(const Edge& edge) const;
    };
};

// src: reasoned names based on the directed triangle topology
namespace hkgpTopology
{
__forceinline int previousIndex(int index)
{
    return (0x12 >> (2 * index)) & 3;
}

__forceinline int nextIndex(int index)
{
    return (0x09 >> (2 * index)) & 3;
}

template <class Derived, class TriangulationVertex, class TriangulationTriangle, class VertexRef>
struct Edge
{
    TriangulationTriangle* m_triangle;
    int m_index;

    __forceinline Edge(TriangulationTriangle* triangle, int index) : m_triangle(triangle), m_index(index)
    {
    }

    __forceinline explicit Edge(uintptr_t packed)
    {
        m_index = static_cast<int>(packed) & 3;
        m_triangle = reinterpret_cast<TriangulationTriangle*>(packed & ~uintptr_t(3));
    }

    __forceinline Derived previous() const
    {
        const int index = previousIndex(m_index);
        return Derived(m_triangle, index);
    }

    __forceinline Derived next() const
    {
        const int index = nextIndex(m_index);
        return Derived(m_triangle, index);
    }

    __forceinline Derived link() const
    {
        return m_triangle->m_neighbors[m_index].getEdge();
    }

    // src: PC_PDB_2019 0x141973630
    __forceinline Derived master() const
    {
        const int index = m_index;
        const VertexRef destination = end();
        const VertexRef origin = start();
        TriangulationTriangle* const triangle = m_triangle;
        if (origin->compare(*destination) > 0)
        {
            const auto opposite = triangle->m_neighbors[index];
            if (opposite.isValid())
            {
                return opposite.getEdge();
            }
        }
        return Derived(triangle, index);
    }

    __forceinline VertexRef& start() const
    {
        return m_triangle->m_vertices[m_index];
    }

    __forceinline VertexRef& end() const
    {
        return m_triangle->m_vertices[nextIndex(m_index)];
    }

    __forceinline void bind(const Edge& opposite) const
    {
        m_triangle->m_neighbors[m_index].setEdge(static_cast<const Derived&>(opposite));
        if (opposite.m_triangle)
        {
            opposite.m_triangle->m_neighbors[opposite.m_index].setEdge(
                static_cast<const Derived&>(*this));
        }
    }

    // src: PC_PDB_2019 0x14196b370
    __forceinline Derived flip() const
    {
        const Derived opposite = link();
        const Derived previousEdge = previous();
        const Derived oppositePrevious = opposite.previous();
        start() = oppositePrevious.start();
        opposite.start() = previousEdge.start();

        opposite.bind(previousEdge.link());
        bind(oppositePrevious.link());
        previousEdge.bind(oppositePrevious);

        return previous();
    }
};
}

// src: PC_PDB_2019
template <class Allocator, class VertexData, class TriangleData, class EdgeData,
          class EdgePolicy, int VertexLimit, int VertexAlignment, int Options, int Mode>
class hkgpTriangulatorType
{
public:
    struct TriangulationVertex;
    struct TriangulationTriangle;

    struct Edge : hkgpTopology::Edge<Edge, TriangulationVertex, TriangulationTriangle, TriangulationVertex*>
    {
        typedef hkgpTopology::Edge<Edge, TriangulationVertex, TriangulationTriangle, TriangulationVertex*> Base;

        __forceinline Edge(TriangulationTriangle* triangle, int index) : Base(triangle, index)
        {
        }

        __forceinline explicit Edge(uintptr_t packed) : Base(packed)
        {
        }

        __forceinline int getAndClearConstraint() const
        {
            const Edge edge = this->master();
            const int bit = 1 << edge.m_index;
            const unsigned int mask = static_cast<unsigned int>(bit) & edge.m_triangle->m_constraints;
            edge.m_triangle->m_constraints &= ~mask;
            return static_cast<int>(mask);
        }

        __forceinline void setConstrained() const
        {
            const Edge edge = this->master();
            edge.m_triangle->m_constraints |= 1 << edge.m_index;
        }

        // src: PC_PDB_2019 0x14196b4a0
        __forceinline Edge flip() const
        {
            const int constrained = this->previous().getAndClearConstraint();
            const int oppositeConstrained = this->link().previous().getAndClearConstraint();
            const Edge edge = Base::flip();
            if (constrained)
            {
                edge.link().next().setConstrained();
            }
            if (oppositeConstrained)
            {
                edge.next().setConstrained();
            }
            return edge;
        }
    };

    struct EdgeLink
    {
        uintptr_t m_packedEdge;

        __forceinline bool isValid() const
        {
            return (m_packedEdge >> 2) != 0;
        }

        __forceinline Edge getEdge() const
        {
            return Edge(m_packedEdge);
        }

        __forceinline void setEdge(const Edge& edge)
        {
            m_packedEdge = reinterpret_cast<uintptr_t>(edge.m_triangle) +
                           static_cast<unsigned int>(edge.m_index);
        }
    };

    // src: reasoned names based on the planar coordinates and list links
    struct TriangulationVertex : VertexData
    {
        TriangulationVertex* m_next;
        TriangulationVertex* m_prev;
        int m_x;
        int m_y;

        __forceinline int compare(const TriangulationVertex& other) const
        {
            if (m_x < other.m_x)
            {
                return -1;
            }
            if (m_x > other.m_x)
            {
                return 1;
            }
            if (m_y < other.m_y)
            {
                return -1;
            }
            if (m_y > other.m_y)
            {
                return 1;
            }
            return 0;
        }

    };

    // src: reasoned names based on triangle connectivity and constraint flags
    struct TriangulationTriangle : TriangleData
    {
        TriangulationTriangle* m_next;
        TriangulationTriangle* m_prev;
        TriangulationVertex* m_vertices[3];
        EdgeLink m_neighbors[3];
        unsigned short m_tag;
        unsigned short m_constraints : 3;
    };
};

typedef hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator> MeshEdgeData;
typedef hkgpTriangulatorBase::SparseEdgeDataPolicy<MeshEdgeData, hkContainerHeapAllocator> MeshEdgePolicy;
typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase,
                            hkgpTriangulatorBase::TriangleBase, MeshEdgeData, MeshEdgePolicy,
                            -1, 4, 15, 0>::Edge MeshEdge;

struct MeshEdgePolicyShim
{
    MeshEdge FUN_14196b820(const MeshEdge& edge) const;
};

// src: PC_PDB_2019 0x14196b820
MeshEdge MeshEdgePolicyShim::FUN_14196b820(const MeshEdge& edge) const
{
    return edge.flip();
}
}   // namespace f4m_14196b820
