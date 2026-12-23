// src/f4staging/f4blk_141800000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"

// @f4 0x14180f7b0
namespace f4m_14180f7b0 {
// src: PC_PDB_2019 0x14180f7b0
// Havok/Common/Internal/GeometryProcessing/hkGeometryProcessing.cpp

class hkMemoryAllocator {};
extern "C" { extern hkMemoryAllocator DAT_14382a4d0; }

struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int size);
};

struct hkContainerHeapAllocator {};

namespace hkGeometryProcessingInternals {
struct HashedEdgeValue { int m_a; int m_b; int m_c; };
}

namespace hkGeometryProcessing {

template <typename T, typename A>
struct hkArray { void* m_data; int m_size; int m_capacityAndFlags; };

template <typename T, typename A>
class HashTable {
public:
    hkArray<T, A> m_buckets;
    int m_numItems;
    T* insert(T const& value);
};

template <typename T, typename A>
T* HashTable<T, A>::insert(T const& value)
{
    unsigned int hash = ((unsigned int)value.m_b * 0x1b96a1u) ^ ((unsigned int)value.m_a * 0x6753du);
    ++this->m_numItems;
    hash &= 0x7fffffffu;
    int idx = (int)(hash % (unsigned int)this->m_buckets.m_size);
    hkArray<T, A>* bucket = &((hkArray<T, A>*)this->m_buckets.m_data)[idx];

    if (bucket->m_size == (bucket->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(DAT_14382a4d0, bucket, sizeof(T));

    T* data = (T*)bucket->m_data;
    T* p = &data[bucket->m_size];
    if (p) { p->m_a = -1; p->m_b = -1; p->m_c = -1; }
    T* result = &((T*)bucket->m_data)[bucket->m_size];
    ++bucket->m_size;
    result->m_a = value.m_a;
    result->m_b = value.m_b;
    result->m_c = value.m_c;
    return &((T*)bucket->m_data)[bucket->m_size - 1];
}

template hkGeometryProcessingInternals::HashedEdgeValue*
HashTable<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>::insert(
    hkGeometryProcessingInternals::HashedEdgeValue const&);

}
}   // namespace f4m_14180f7b0

// @f4 0x14180f880
namespace f4m_14180f880 {
struct QwordArray_14180ec30;

struct Object_14180f880 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct Bucket_14180f880 {
    Object_14180f880* items;   
    int32_t size;             
    uint32_t sizeAndFlags;    
};

struct Map_14180f880 {
    Bucket_14180f880* buckets;   
    uint32_t bucketCount;        
    uint32_t unk08;              
    uint32_t count;              
};

extern uint8_t DAT_14382a4d0[];
void FUN_1414d7200(void*, QwordArray_14180ec30*, uint32_t);

Object_14180f880* FUN_14180f880(Map_14180f880* map, uint32_t key, const Object_14180f880* entry)
{
    ++map->count;
    uint32_t index = key % map->bucketCount;
    Bucket_14180f880* bucket = &map->buckets[(int32_t)index];

    if (bucket->size == (int32_t)(bucket->sizeAndFlags & 0x3fffffff))
        FUN_1414d7200(reinterpret_cast<uint8_t*>(DAT_14382a4d0), reinterpret_cast<QwordArray_14180ec30*>(bucket), 0xc);

    Object_14180f880* slot = &bucket->items[bucket->size];
    if (slot != 0)
    {
        slot->unk00 = 0xffffffff;
        slot->unk04 = 0xffffffff;
        slot->unk08 = 0xffffffff;
    }

    int32_t newIndex = bucket->size;
    Object_14180f880* dest = &bucket->items[newIndex];
    bucket->size = newIndex + 1;

    dest->unk00 = entry->unk00;
    dest->unk04 = entry->unk04;
    dest->unk08 = entry->unk08;

    return &bucket->items[bucket->size - 1];
}
}   // namespace f4m_14180f880

// @f4 0x14180f930
namespace f4m_14180f930 {
namespace hkGeometryProcessingInternals
{
    // Entry of the cluster merging queue: the cluster it stands for and the cost it was queued with.
    struct ClusterQueueNode
    {
        unsigned int m_index;   // +0, the cluster
        int          m_value;   // +4, the sort key
    };
}

template <typename T>
class hkContainerHeapAllocator
{
};

template <typename T, typename ALLOCATOR>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    T& operator[](int index) { return m_data[index]; }
};

class hkSortedTreeBase
{
public:
    // Pseudo random number source used to pick a replacement leaf.
    struct Prng
    {
        unsigned int m_seed;
        unsigned int m_state;
        unsigned int m_counter;
        unsigned int m_unknown0;
        unsigned int m_unknown1;
    };

    // Three way comparison of two keys: negative, zero or positive.
    struct CompareValues
    {
        static int compare(const int& a, const int& b)
        {
            if (a < b) return -1;
            if (b < a) return 1;
            return 0;
        }
    };
};

// Binary search tree over node indices, stored inside one array of fixed size nodes.
template <typename VALUE, typename COMPARE, typename INDEX, int NODE_SIZE>
class hkSortedTree : public hkSortedTreeBase
{
public:
    struct Node
    {
        VALUE m_value;        // +0
        INDEX m_children[2];  // +8
        INDEX m_parent;       // +16
    };

    hkArray<Node, hkContainerHeapAllocator<Node> > m_nodes;   // +0
    int m_size;                                              // +16
    INDEX m_root;                                            // +20
    INDEX m_free;                                            // +24
    hkSortedTreeBase::Prng m_prng;                            // +28

    int insert(const VALUE& value);
    void preAllocateNodes(int numNodes);
};

// src: PC_PDB_2019 0x14180f930
template <>
int hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::insert(
    const hkGeometryProcessingInternals::ClusterQueueNode& value)
{
    typedef hkGeometryProcessingInternals::ClusterQueueNode VALUE;
    typedef hkSortedTreeBase::CompareValues COMPARE;
    typedef int INDEX;
    enum { NODE_SIZE = 16 };

    // The free list is a stack of unused node indices, linked through m_parent.
    if (m_free == 0)
    {
        preAllocateNodes(NODE_SIZE);
    }

    // Pop the first free node and give it the new key.
    const INDEX nodeIndex = m_free;
    m_free = m_nodes[m_free].m_parent;
    m_nodes[nodeIndex].m_value = value;

    Node& node = m_nodes[nodeIndex];
    INDEX current = m_root;
    if (current != 0)
    {
        // Walk down from the root to the leaf slot the key belongs in.
        for (;;)
        {
            int compareResult = COMPARE::compare(node.m_value.m_value, m_nodes[current].m_value.m_value);
            INDEX child = (compareResult >= 0);
            Node& currentNode = m_nodes[current];
            INDEX next = currentNode.m_children[child];
            if (next == 0)
            {
                // Empty slot: hang the node there.
                currentNode.m_children[child] = nodeIndex;
                node.m_parent = current;
                break;
            }
            current = next;
        }
    }
    else
    {
        // Empty tree: the node becomes the root.
        m_root = nodeIndex;
        node.m_parent = 0;
    }

    node.m_children[0] = 0;
    node.m_children[1] = 0;
    ++m_size;
    return nodeIndex;
}
}   // namespace f4m_14180f930

// @f4 0x14180fa20
namespace f4m_14180fa20 {
namespace hkGeometryProcessingInternals
{
    // Entry of the cluster merging queue: the cost it was queued with and the cluster it stands for.
    struct ClusterQueueNode
    {
        float m_cost;    // +0
        int   m_index;   // +4, the sort key
    };
}

template <typename T>
class hkContainerHeapAllocator
{
};

template <typename T, typename ALLOCATOR>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    T& operator[](int index) { return m_data[index]; }
};

class hkSortedTreeBase
{
public:
    // Pseudo random number source used to pick a replacement leaf.
    struct Prng
    {
        unsigned int m_seed;
        unsigned int m_state;
        unsigned int m_counter;
        unsigned int m_unknown0;
        unsigned int m_unknown1;
    };

    // Three way comparison of two keys: negative, zero or positive.
    struct CompareValues
    {
        static int compare(const int& a, const int& b)
        {
            if (a < b) return -1;
            if (b < a) return 1;
            return 0;
        }
    };
};

// Binary search tree over node indices, stored inside one array of fixed size nodes.
template <typename VALUE, typename COMPARE, typename INDEX, int NODE_SIZE>
class hkSortedTree : public hkSortedTreeBase
{
public:
    struct Node
    {
        VALUE m_value;        // +0
        INDEX m_children[2];  // +8
        INDEX m_parent;       // +16
    };

    hkArray<Node, hkContainerHeapAllocator<Node> > m_nodes;   // +0
    int m_size;                                              // +16
    INDEX m_root;                                            // +20
    INDEX m_free;                                            // +24
    hkSortedTreeBase::Prng m_prng;                            // +28

    void insertNode(INDEX nodeIndex);
};

// src: PC_PDB_2019 0x14180fa20
template <typename VALUE, typename COMPARE, typename INDEX, int NODE_SIZE>
void hkSortedTree<VALUE, COMPARE, INDEX, NODE_SIZE>::insertNode(INDEX nodeIndex)
{
    Node& node = m_nodes[nodeIndex];
    INDEX current = m_root;
    // Walk down from the root to the leaf slot the key belongs in.
    while (current != 0)
    {
        int compareResult = COMPARE::compare(node.m_value.m_index, m_nodes[current].m_value.m_index);
        INDEX child = (compareResult >= 0);
        Node& currentNode = m_nodes[current];
        INDEX next = currentNode.m_children[child];
        if (next == 0)
        {
            // Empty slot: hang the node there and give it no children of its own.
            currentNode.m_children[child] = nodeIndex;
            node.m_parent = current;
            node.m_children[0] = 0;
            node.m_children[1] = 0;
            return;
        }
        current = next;
    }

    // Empty tree: the node becomes the root and starts unlinked.
    m_root = nodeIndex;
    Node& root = m_nodes[nodeIndex];
    root.m_parent = 0;
    root.m_children[0] = 0;
    root.m_children[1] = 0;
}

template class hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>;
}   // namespace f4m_14180fa20

// @f4 0x14180ff80
namespace f4m_14180ff80 {
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h and hkgpAbstractMesh.inl (EdgeIterator, getEdgeIterator), Topology/hkgpTopology.h, IndexedMesh/hkgpIndexedMesh.h (hkgpIndexedMeshDefinitions)

class hkgpTopology
{
public:
    static __forceinline hkUlong uid2ulong(void* t, hkUint32 i) { return (*(const hkUlong*)&t) + (hkUlong)i; }
    template <typename T>
    static __forceinline void ulong2uid(hkUlong uid, T*& t, hkUint32& i)
    {
        i = (hkUint32)(uid & 3);
        uid = hkClearBits(uid, 3);
        t = *(T**)&uid;
    }

    typedef hkUlong Uid;

    static __forceinline Uid packUid(void* t, hkUint32 i) { return uid2ulong(t, i); }
    template <typename T>
    static __forceinline void unpackUid(Uid uid, T*& t, hkUint32& i) { ulong2uid(uid, t, i); }

    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
    struct Edge
    {
    public:
        typedef VERTEX tVertex;
        typedef VERTEX_MEMBER tMVertex;
        typedef TRIANGLE tTriangle;

    protected:
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }
        static __forceinline unsigned ip2mod3(unsigned i) { return ((0x12 >> (i << 1)) & 3); }

    public:
        __forceinline Edge() {}
        __forceinline Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

        __forceinline EDGE next() const { return (EDGE(m_triangle, ip1mod3(m_index))); }
        __forceinline EDGE link() const { return (EDGE(m_triangle->link(m_index))); }
        __forceinline TRIANGLE* triangle() const { return (m_triangle); }
        __forceinline int index() const { return ((int)m_index); }
        __forceinline tMVertex& start() const { return (m_triangle->vertex(m_index)); }
        __forceinline tMVertex& end() const { return (m_triangle->vertex(ip1mod3(m_index))); }
        __forceinline bool isValid() const { return (triangle() != 0); }
        __forceinline bool isNaked() const { return (!link().isValid()); }
        __forceinline bool isMaster() const { return (tVertex::isOrdered(start(), end()) || isNaked()); }

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

struct hkGeometryProcessing
{
    template <typename T, const int PoolSize, typename ItemAlloc = hkContainerHeapAllocator>
    struct PoolAllocator
    {
        struct Pool;

    private:
        Pool* m_firstPool;
    };
};

struct hkgpAbstractMeshDefinitions
{
    typedef hkgpTopology::Uid Uid;

    template <typename T, typename BASE, typename ListAlloc = hkGeometryProcessing::PoolAllocator<T, 32> >
    struct List
    {
        struct Item : public BASE
        {
            __forceinline T* next() const { return (m_next); }
            __forceinline T* prev() const { return (m_prev); }

        private:
            T* m_next;
            T* m_prev;
        };

        __forceinline T* getFirst() const { return (m_used); }

    private:
        ListAlloc m_allocator;
        T* m_used;
        int m_numUsed;
        hkUint32 m_uid;
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
        static __forceinline bool isOrdered(const VERTEX* a, const VERTEX* b)
        {
            const int c((*a).compare(*b));
            if (c < 0) return (true);
            if (c > 0) return (false);
            return (true);
        }
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE>::Item
    {
        typedef typename List<TRIANGLE, BASE>::Item tBase;

        __forceinline VERTEX vertex(int i) const { return (m_vertices[i]); }
        __forceinline VERTEX& vertex(int i) { return (m_vertices[i]); }
        __forceinline Uid link(int i) const { return (m_links[i]); }
        __forceinline Uid& link(int i) { return (m_links[i]); }

    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename MeshAlloc = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef TRIANGLE Triangle;
    typedef VERTEX Vertex;
    typedef EDGE Edge;

    typedef hkGeometryProcessing::PoolAllocator<VERTEX, 32, MeshAlloc> VertexPoolAllocator;
    typedef hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, MeshAlloc> TrianglePoolAllocator;

    typedef hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase, VertexPoolAllocator> VertexList;
    typedef hkgpAbstractMeshDefinitions::List<TRIANGLE, typename VERTEX::tBase, TrianglePoolAllocator> TriangleList;

    /// Edge iterator
    /// \note Only iterate over master edges
    struct EdgeIterator
    {
    private:
        friend class hkgpAbstractMesh;
        EdgeIterator() {}
        EdgeIterator(Edge first) : m_edge(first) { if (m_edge.isValid() && !m_edge.isMaster()) next(); }
        Edge m_edge;

    private:
        void next();
    };

    __forceinline EdgeIterator getEdgeIterator() const { return (EdgeIterator(EDGE(m_triangles.getFirst(), 0))); }

    VertexList m_vertices;
    TriangleList m_triangles;
};

struct hkgpIndexedMeshDefinitions
{
    struct VertexBase
    {
    };
    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBase>
    {
        __forceinline int compare(const Vertex& other) const { return m_index < other.m_index ? -1 : (m_index > other.m_index ? +1 : 0); }
        hkUlong m_index;
        hkInt32 m_lidx;
        hkInt32 m_numRefs;
    };

    struct BaseTriangle
    {
    };
    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, BaseTriangle, Vertex*>
    {
        hkUlong m_index;
        hkInt32 m_set;
        hkInt32 m_material;
        hkInt32 m_flags;
        hkInt32 m_lidx;
    };

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle>
    {
        Edge() : hkgpTopology::Edge<Edge, Vertex, Triangle>() {}
        Edge(Triangle* t, unsigned e) : hkgpTopology::Edge<Edge, Vertex, Triangle>(t, e) {}
        Edge(hkgpTopology::Uid id) : hkgpTopology::Edge<Edge, Vertex, Triangle>(id) {}
    };
};

typedef hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle> IndexedMeshBase;

template <>
void IndexedMeshBase::EdgeIterator::next()
{
    for (; m_edge.isValid();)
    {
        do
        {
            m_edge = m_edge.next();
        } while (m_edge.index() && !m_edge.isMaster());
        if (m_edge.index() == 0 || !m_edge.isMaster())
        {
            m_edge = Edge(m_edge.triangle()->next(), 0);
            if (m_edge.isValid() && m_edge.isMaster()) break;
        }
        else break;
    }
}
}   // namespace f4m_14180ff80
