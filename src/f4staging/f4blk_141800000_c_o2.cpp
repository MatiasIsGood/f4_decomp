// src/f4staging/f4blk_141800000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <cstdint>

// @f4 0x14180c080
namespace f4m_14180c080 {
// src: PC_PDB_2019 0x14180c080

// The sorted tree and its node type are not in the shared headers; only the header fields this
// constructor initialises are declared here.
namespace hkGeometryProcessingInternals
{
struct ClusterQueueNode;
}

struct hkSortedTreeBase
{
    struct CompareValues;

    struct Prng
    {
        unsigned int state[5];  // 0x00
    };
};

template <typename T, typename C, typename I, int N>
struct hkSortedTree : hkSortedTreeBase
{
    struct Node;

    T* m_nodes;            // 0x00
    int m_numNodes;        // 0x08
    int m_size;            // 0x0c
    int m_root;            // 0x10
    int m_free;            // 0x14
    int m_unk18;           // 0x18
    hkSortedTreeBase::Prng m_prng;  // 0x1c

    hkSortedTree(int numNodes);
};

void FUN_14180e430(void* tree, int numNodes);

hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::
    hkSortedTree(int numNodes)
{
    m_size = 0x80000000;
    m_nodes = 0;
    m_numNodes = 0;
    m_prng.state[0] = 0x75bcd15;
    m_prng.state[1] = 0xdfb38d3;
    m_prng.state[2] = 0x149aa440;
    *reinterpret_cast<unsigned __int64*>(&m_prng.state[3]) = 0x1b3a0c83;
    FUN_14180e430(this, numNodes);
}
}   // namespace f4m_14180c080

// @f4 0x14180c0d0
namespace f4m_14180c0d0 {
namespace hkcdDynamicTree
{
    // One node of a dynamic AABB tree: its box, parent and two children (a leaf has no first child).
    // src: PC_PDB_2019 (hkcdDynamicTree::CodecRawUint, 0x30 bytes); the box is not read here
    struct CodecRawUint
    {
        unsigned char m_aabb[0x20];      // 0x00 hkAabb
        unsigned int m_parent;           // 0x20
        unsigned int m_children[2];      // 0x24
        unsigned int m_pad2c;            // 0x2c
    };

    // src: PC_PDB_2019 (hkcdDynamicTree::DynamicStorage32, 0x18 bytes): the node array and its free list
    struct DynamicStorage32
    {
        typedef unsigned int Index;

        CodecRawUint* m_nodes;           // 0x00 hkArray data
        int m_size;                      // 0x08
        int m_capacityAndFlags;          // 0x0c
        unsigned int m_firstFree;        // 0x10
        unsigned int m_pad14;            // 0x14
    };

    // src: PC_PDB_2019 (hkcdDynamicTree::Tree<STORAGE>)
    template <class STORAGE>
    struct Tree : public STORAGE
    {
        typedef typename STORAGE::Index Index;

        // The node after the leaf aLeaf in a depth-first walk of the branch below aRoot, or 0 at the walk's end.
        // src: reasoned name
        Index getNextAfterLeaf(Index aLeaf, Index aRoot) const
        {
            Index parent = this->m_nodes[aLeaf].m_parent;
            Index last = aLeaf;
            while (parent != aRoot && this->m_nodes[parent].m_children[1] == last)
            {
                last = parent;
                parent = this->m_nodes[parent].m_parent;
            }
            const Index next = parent ? this->m_nodes[parent].m_children[1] : last;
            if (parent == aRoot && next == last)
                return 0;
            return next;
        }

        unsigned int m_numLeaves;        // 0x18
        unsigned int m_path;             // 0x1c
        Index m_root;                    // 0x20
        unsigned int m_pad24;            // 0x24
    };
}

namespace hkGeometryProcessingInternals
{
    // A branch of the tree waiting to be clustered, with its leaf count.  src: PC_PDB_2019 (ClusterQueueNode, 8 bytes)
    struct ClusterQueueNode
    {
        ClusterQueueNode(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>& tree, unsigned int index);

        unsigned int m_index;   // 0x0
        int m_value;            // 0x4
    };

    // src: PC_PDB_2019 0x14180c0d0
    // Queues a branch with the number of leaves below it (the walk of Tree::countLeaves, kept copy 0x14180e9e0).
    ClusterQueueNode::ClusterQueueNode(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>& tree,
                                       unsigned int index)
    {
        m_index = index;
        int numLeaves = 0;
        if (index)
        {
            unsigned int node = tree.m_nodes[index].m_children[0];
            if (node)
            {
                do
                {
                    const unsigned int child = tree.m_nodes[node].m_children[0];
                    numLeaves += (child == 0);
                    node = child ? child : tree.getNextAfterLeaf(node, index);
                } while (node);
                m_value = numLeaves;
                return;
            }
            m_value = 1;
            return;
        }
        m_value = numLeaves;
    }
}
}   // namespace f4m_14180c0d0

// @f4 0x14180c200
namespace f4m_14180c200 {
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
        EdgeIterator(Edge first);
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
IndexedMeshBase::EdgeIterator::EdgeIterator(Edge first) : m_edge(first)
{
    if (m_edge.isValid() && !m_edge.isMaster()) next();
}
}   // namespace f4m_14180c200

// @f4 0x14180c310
namespace f4m_14180c310 {
class hkSimdFloat32
{
public:
    __m128 m_real;
};

class hkVector4f
{
public:
    hkVector4f& operator=(const hkVector4f& other)
    {
        m_quad = other.m_quad;
        return *this;
    }

    __m128 m_quad;
};

template <class T>
class hkArray
{
public:
    T& operator[](int index) const { return m_data[index]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint32_t m_memSizeAndRefCount;
};

struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        int m_a, m_b, m_c, m_material;
    };

    hkArray<hkVector4f> m_vertices;   // +0x10
    hkArray<Triangle> m_triangles;    // +0x20
};

struct hkgpIndexedMeshDefinitions
{
    struct Vertex
    {
        Vertex* m_prev;
        Vertex* m_next;
        int m_index;  // +0x10
    };

    struct Triangle
    {
        Triangle* m_prev;
        Triangle* m_next;
        Vertex* m_vertices[3];  // +0x10
    };

    struct Edge
    {
        // Successor and predecessor of a corner index (0..2), packed two bits per entry.
        static int NextIndex(int index) { return static_cast<int>((static_cast<int64_t>(9) >> (index * 2)) & 3); }
        static int PrevIndex(int index) { return static_cast<int>((static_cast<int64_t>(0x12) >> (index * 2)) & 3); }

        Vertex* start() const { return m_triangle->m_vertices[m_index]; }
        Vertex* end() const { return m_triangle->m_vertices[NextIndex(m_index)]; }
        Vertex* apex() const { return m_triangle->m_vertices[PrevIndex(m_index)]; }

        Triangle* m_triangle;
        int m_index;
    };
};

namespace hkGeometryProcessingInternals
{
    struct TJunctionsQuery
    {
        TJunctionsQuery(const hkSimdFloat32& distanceSq, hkGeometry& geometry, hkgpIndexedMeshDefinitions::Edge edge);

        bool m_found;                                // +0x00
        hkSimdFloat32 m_distanceSq;                  // +0x10
        hkGeometry& m_geometry;                      // +0x20
        hkgpIndexedMeshDefinitions::Edge m_edge;     // +0x28
        int m_verticesIndex[3];                      // +0x38
        hkVector4f m_verticesPosition[3];            // +0x50
    };

    // src: PC_PDB_2019 0x14180c310
    TJunctionsQuery::TJunctionsQuery(const hkSimdFloat32& distanceSq, hkGeometry& geometry, hkgpIndexedMeshDefinitions::Edge edge)
        : m_found(false), m_distanceSq(distanceSq), m_geometry(geometry), m_edge(edge)
    {
        const int startIndex = edge.start()->m_index;
        m_verticesIndex[0] = startIndex;
        const int endIndex = edge.end()->m_index;
        m_verticesIndex[1] = endIndex;
        const int apexIndex = edge.apex()->m_index;
        m_verticesIndex[2] = apexIndex;
        m_verticesPosition[0] = m_geometry.m_vertices[startIndex];
        m_verticesPosition[1] = m_geometry.m_vertices[endIndex];
        m_verticesPosition[2] = m_geometry.m_vertices[apexIndex];
    }
}
}   // namespace f4m_14180c310

// @f4 0x14180c570
namespace f4m_14180c570 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_14180c570 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList_14180c570 {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_14180c570 {
    ItemList_14180c570* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t DAT_14382a4d0[];

static inline MemoryAllocator_14180c570* Allocator_14180c570()
{
    return reinterpret_cast<MemoryAllocator_14180c570*>(DAT_14382a4d0);
}

void FUN_14180c570(ListArray_14180c570* array)
{
    ItemList_14180c570* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_14180c570& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator_14180c570()->Free(entry.data, (capacity & 0x3fffffff) * 16);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_14180c570()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_14180c570

// @f4 0x14180c630
namespace f4m_14180c630 {
// src: PC_PDB_2019 0x1415d7ad0 (twin 0x14180c630)

extern "C" void* DAT_14382a4d0;

struct hkMemoryAllocator_14180c630 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr_14180c630 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~InnerArr_14180c630() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14180c630*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 12);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray_14180c630 {
    InnerArr_14180c630* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14180c630();
};

hkArray_14180c630::~hkArray_14180c630() {
    InnerArr_14180c630* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr_14180c630();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator_14180c630*>(&DAT_14382a4d0)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr_14180c630)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14180c630

// @f4 0x14180c700
namespace f4m_14180c700 {
void FUN_14180c740(void*);
void FUN_141810da0(void*);

void FUN_14180c700(void* apArg1)
{
    FUN_141810da0(apArg1);
    FUN_14180c740(apArg1);
}
}   // namespace f4m_14180c700

// @f4 0x14180c720
namespace f4m_14180c720 {
void FUN_14180c7b0(void*);
void FUN_141810e30(void*);

void FUN_14180c720(void* apArg1)
{
    FUN_141810e30(apArg1);
    FUN_14180c7b0(apArg1);
}
}   // namespace f4m_14180c720

// @f4 0x14180c740
namespace f4m_14180c740 {
// src: PC_PDB_2019 0x14180c740
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

struct PoolBlock
{
	char m_data[0xe08];
	PoolBlock* m_pPrev;
	PoolBlock* m_pNext;
	char m_tail[8];
};

class PoolD_14180c740
{
public:
	PoolBlock* m_pFreeList;

	~PoolD_14180c740();
};

// src: PC_PDB_2019 0x14180c740
PoolD_14180c740::~PoolD_14180c740()
{
	while (m_pFreeList)
	{
		PoolBlock* p = m_pFreeList;
		if (p->m_pPrev)
			p->m_pPrev->m_pNext = p->m_pNext;
		else
			m_pFreeList = p->m_pNext;
		if (p->m_pNext)
			p->m_pNext->m_pPrev = p->m_pPrev;
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(p, sizeof(PoolBlock));
	}
}
}   // namespace f4m_14180c740

// @f4 0x14180c7b0
namespace f4m_14180c7b0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4c8;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return DAT_14382a4c8; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
namespace hkgpIndexedMeshDefinitions { struct Vertex; }
namespace hkGeometryProcessing {
template <class T, int N, class Allocator>
class PoolAllocator {
public:
    struct Block {
        uint8_t m_storage[0x608];
        Block* m_prev;        // 608
        Block* m_next;        // 610
        uint64_t m_numUsed;   // 618
    };
    ~PoolAllocator();
    void releaseBlock(Block* b) {
        if (b->m_prev)
            b->m_prev->m_next = b->m_next;
        else
            m_firstBlock = b->m_next;
        if (b->m_next)
            b->m_next->m_prev = b->m_prev;
        Allocator::get().blockFree(b, sizeof(Block));
    }
    Block* m_firstBlock;
};
}
typedef hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator> VertexPool;

// src: PC_PDB_2019 0x14180c7b0
template <>
VertexPool::~PoolAllocator() {
    while (m_firstBlock)
        releaseBlock(m_firstBlock);
}
}   // namespace f4m_14180c7b0

// @f4 0x14180c820
namespace f4m_14180c820 {
// src: PC_PDB_2019 0x140060630 (twin 0x14180c820)

struct hkMemoryAllocator_14180c820 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14180c820 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_14180c820 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14180c820*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14180c820<Elem_14180c820>;
}   // namespace f4m_14180c820

// @f4 0x14180c880
namespace f4m_14180c880 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14180c880)

struct hkMemoryAllocator_14180c880 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14180c880 {
    uint32_t f[3];
};

template <typename T>
struct hkArray_14180c880 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14180c880() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14180c880*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14180c880<Elem_14180c880>;
}   // namespace f4m_14180c880

// @f4 0x14180c8e0
namespace f4m_14180c8e0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14180c8e0)

struct hkMemoryAllocator_14180c8e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14180c8e0 {
    uint32_t f[5];
};

template <typename T>
struct hkArray_14180c8e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14180c8e0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14180c8e0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14180c8e0<Elem_14180c8e0>;
}   // namespace f4m_14180c8e0

// @f4 0x14180c940
namespace f4m_14180c940 {
// src: PC_PDB_2019 0x141572400 (twin 0x14180c940)

extern "C" void* DAT_14382a4d0;

struct hkMemoryAllocator_14180c940 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr_14180c940 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    

    ~InnerArr_14180c940() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14180c940*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray_14180c940 {
    InnerArr_14180c940* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14180c940();
};

hkArray_14180c940::~hkArray_14180c940() {
    InnerArr_14180c940* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr_14180c940();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator_14180c940*>(&DAT_14382a4d0)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr_14180c940)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14180c940

// @f4 0x14180ca00
namespace f4m_14180ca00 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_14180ca00 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList_14180ca00 {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_14180ca00 {
    ItemList_14180ca00* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t DAT_14382a4d0[];

static inline MemoryAllocator_14180ca00* Allocator_14180ca00()
{
    return reinterpret_cast<MemoryAllocator_14180ca00*>(DAT_14382a4d0);
}

void FUN_14180ca00(ListArray_14180ca00* array)
{
    ItemList_14180ca00* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_14180ca00& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator_14180ca00()->Free(entry.data, (capacity & 0x3fffffff) * 16);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_14180ca00()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_14180ca00

// @f4 0x14180cac0
namespace f4m_14180cac0 {
// src: PC_PDB_2019 0x1415d7ad0 (twin 0x14180cac0)

extern "C" void* DAT_14382a4d0;

struct hkMemoryAllocator_14180cac0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr_14180cac0 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~InnerArr_14180cac0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14180cac0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 12);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray_14180cac0 {
    InnerArr_14180cac0* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14180cac0();
};

hkArray_14180cac0::~hkArray_14180cac0() {
    InnerArr_14180cac0* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr_14180cac0();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator_14180cac0*>(&DAT_14382a4d0)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr_14180cac0)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14180cac0

// @f4 0x14180cca0
namespace f4m_14180cca0 {
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_14180cca0(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_14382a4d0);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_14180cca0

// @f4 0x14180ccd0
namespace f4m_14180ccd0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14180ccd0)

struct hkMemoryAllocator_14180ccd0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14180ccd0 {
    uint32_t f[5];
};

template <typename T>
struct hkArray_14180ccd0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14180ccd0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14180ccd0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14180ccd0<Elem_14180ccd0>;
}   // namespace f4m_14180ccd0

// @f4 0x14180cd30
namespace f4m_14180cd30 {
extern void* DAT_142dcafd8;
extern void* DAT_142c4a7c0;

struct MeshPartA_14180cd30
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
};

struct MeshPartB_14180cd30
{
    uint64_t unk00;      
};

struct MeshObject_14180cd30
{
    void** vtable;                   
    uint64_t unk08;                  
    MeshPartA_14180cd30 partA;       
    MeshPartB_14180cd30 partB;       
};

void FUN_141810da0(MeshPartB_14180cd30* part);
void FUN_14180c740(MeshPartB_14180cd30* part);
void FUN_141810e30(MeshPartA_14180cd30* part);
void FUN_14180c7b0(MeshPartA_14180cd30* part);

void FUN_14180cd30(MeshObject_14180cd30* self)
{
    self->vtable = &DAT_142dcafd8;
    FUN_141810da0(&self->partB);
    FUN_14180c740(&self->partB);
    FUN_141810e30(&self->partA);
    FUN_14180c7b0(&self->partA);
    self->vtable = &DAT_142c4a7c0;
}
}   // namespace f4m_14180cd30

// @f4 0x14180cd90
namespace f4m_14180cd90 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator DAT_14382a4d0;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void FUN_14180cd90(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &DAT_14382a4d0;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_14180cd90

// @f4 0x14180cdf0
namespace f4m_14180cdf0 {
class Allocator_14180cdf0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

struct Item_14180cdf0 {
    void* data;
    uint32_t size;
    uint32_t capacity;
};

struct Arr_14180cdf0 {
    Item_14180cdf0* data;
    uint32_t size;
    uint32_t capacity;
};

struct Vec_14180cdf0 {
    void* data;
    uint32_t size;
    uint32_t capacity;
};

extern uint8_t DAT_14382a4d0[];
extern uint8_t DAT_142dcafd8[];
extern uint8_t DAT_142c4a7c0[];

static inline Allocator_14180cdf0* alloc_14180cdf0()
{
    return (Allocator_14180cdf0*)DAT_14382a4d0;
}

struct Mesh_14180cdf0 {
    void** vptr;            // 0x00
    uint8_t pad08[8];       // 0x08
    uint8_t m10[0x18];      // 0x10
    uint8_t m28[0x18];      // 0x28
    Arr_14180cdf0 m40;      // 0x40
    Arr_14180cdf0 m50;      // 0x50
    uint8_t pad60[8];       // 0x60
    Vec_14180cdf0 m68;      // 0x68
    uint8_t pad78[8];       // 0x78
    Arr_14180cdf0 m80;      // 0x80
};

void FUN_1416dc710(void* map, void* allocator);
void FUN_1416dc570(void* map);
void FUN_141810da0(void* list);
void FUN_14180c740(void* pool);
void FUN_141810e30(void* list);
void FUN_14180c7b0(void* pool);

// src: PC_PDB_2019 0x14180cdf0
void FUN_14180cdf0(Mesh_14180cdf0* mesh)
{
    Arr_14180cdf0* a80 = &mesh->m80;
    Arr_14180cdf0* a50 = &mesh->m50;
    Item_14180cdf0* items = a80->data;
    for (int i = (int)a80->size - 1; i >= 0; --i) {
        Item_14180cdf0& it = items[i];
        uint32_t cap = it.capacity;
        it.size = 0;
        if ((int)cap >= 0)
            alloc_14180cdf0()->Free(it.data, (cap & 0x3fffffff) * 4);
        it.data = 0;
        it.capacity = 0x80000000;
    }
    uint32_t cap = a80->capacity;
    a80->size = 0;
    if ((int)cap >= 0)
        alloc_14180cdf0()->Free(a80->data, (cap & 0x3fffffff) * 16);
    a80->data = 0;
    a80->capacity = 0x80000000;

    cap = mesh->m68.capacity;
    mesh->m68.size = 0;
    if ((int)cap >= 0)
        alloc_14180cdf0()->Free(mesh->m68.data, (cap & 0x3fffffff) * 8);
    mesh->m68.data = 0;
    mesh->m68.capacity = 0x80000000;

    items = a50->data;
    for (int i = (int)a50->size - 1; i >= 0; --i) {
        Item_14180cdf0& it = items[i];
        cap = it.capacity;
        it.size = 0;
        if ((int)cap >= 0)
            alloc_14180cdf0()->Free(it.data, (cap & 0x3fffffff) * 16);
        it.data = 0;
        it.capacity = 0x80000000;
    }
    cap = a50->capacity;
    a50->size = 0;
    if ((int)cap >= 0)
        alloc_14180cdf0()->Free(a50->data, (cap & 0x3fffffff) * 16);
    a50->data = 0;
    a50->capacity = 0x80000000;

    FUN_1416dc710(&mesh->m40, DAT_14382a4d0);
    FUN_1416dc570(&mesh->m40);
    mesh->vptr = (void**)DAT_142dcafd8;
    FUN_141810da0(&mesh->m28);
    FUN_14180c740(&mesh->m28);
    FUN_141810e30(&mesh->m10);
    FUN_14180c7b0(&mesh->m10);
    mesh->vptr = (void**)DAT_142c4a7c0;
}
}   // namespace f4m_14180cdf0

// @f4 0x14180cff0
namespace f4m_14180cff0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void FUN_14180cff0(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_14180cff0
