// src/f4staging/f4blk_141810000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x1418100f0
namespace f4m_1418100f0 {
// hkGeometryProcessing::Prng::nextBaryCenter3D(hkVector4f&)
// src: PC_PDB_2019 0x1418100f0 (function name)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h (Prng: nextUint32, nextReal, nextBaryCenter3D)
// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h (every line used here reads the same)

struct hkGeometryProcessing
{
    /// KISS Based PRNG (http://www.cs.ucl.ac.uk/staff/d.jones/GoodPracticeRNG.pdf)
    struct Prng
    {
        /// Return the next unsigned int, range: [0,4294967295]
        __forceinline hkUint32 nextUint32()
        {
            m_y ^= (m_y << 5);
            m_y ^= (m_y >> 7);
            m_y ^= (m_y << 22);
            const hkInt32 t = (hkInt32)(m_z + m_w + m_c);
            m_z = m_w;
            m_c = t < 0 ? 1 : 0;
            m_w = (hkUint32)(t & 2147483647);
            m_x += 1411392427;

            return m_x + m_y + m_w;
        }

        /// Return the next hkReal, range: [0,1]
        __forceinline hkReal nextReal()
        {
            return nextUint32() / 4294967296.0f;
        }

        /// Return the next 3d bary-center.
        void nextBaryCenter3D(hkVector4f& bc);

        hkUint32 m_x, m_y, m_z, m_w, m_c;
    };
};

void hkGeometryProcessing::Prng::nextBaryCenter3D(hkVector4f& bc)
{
    const hkSimdReal x = hkSimdReal::fromFloat(nextReal()).sqrt<HK_ACC_FULL, HK_SQRT_SET_ZERO>();
    const hkSimdReal y = hkSimdReal::fromFloat(nextReal());
    bc.set(hkSimdReal::getConstant<HK_QUADREAL_1>() - x, x * (hkSimdReal::getConstant<HK_QUADREAL_1>() - y), x * y, hkSimdReal::getConstant<HK_QUADREAL_0>());
}
}   // namespace f4m_1418100f0

// @f4 0x141810420
namespace f4m_141810420 {
extern "C" {
extern unsigned char DAT_14382a4d0[];
void FUN_1414d7140(void* result, unsigned char* alloc, void** data, int n, int elemSize);
}

struct hkResult { int m_res; };

#pragma pack(push, 4)
struct Node {
    unsigned __int64 m_value;
    int m_children[2];
    int m_parent;
};
#pragma pack(pop)

struct hkArray {
    Node* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    __forceinline int getSize() const { return m_size; }

    __forceinline void reserve(int n) {
        int capacity = getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkResult result;
            FUN_1414d7140(&result, DAT_14382a4d0, (void**)this, newSize, sizeof(Node));
        }
    }

    __forceinline void expandBy(int n) {
        int oldSize = m_size;
        reserve(m_size + n);
        Node* p = m_data + m_size;
        __int64 count64 = n;
        if (n > 0) {
            do {
                if (p)
                    p->m_value = 0;
                ++p;
            } while (--count64 != 0);
        }
        m_size += n;
    }

    __forceinline Node& operator[](int idx) { return m_data[idx]; }
};

struct SortedTree {
    hkArray m_nodes;
    int m_size;
    int m_root;
    int m_free;
};

// src: PC_PDB_2019 0x141810420
void FUN_141810420(SortedTree* self, int count) {
    if (count) {
        int first = self->m_nodes.getSize();
        int last = first + count - 1;
        self->m_nodes.expandBy(count);
        for (int i = first; i < last; ++i) {
            self->m_nodes[i].m_parent = i + 1;
            self->m_nodes[i].m_children[0] = i;
        }
        self->m_nodes[last].m_parent = self->m_free;
        self->m_nodes[last].m_children[0] = last;
        self->m_free = first;
    }
}
}   // namespace f4m_141810420

// @f4 0x1418107c0
namespace f4m_1418107c0 {
struct IntArray_1418107c0
{
    int32_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t DAT_14382a4d0;

void FUN_1414d7200(void* lockBase, IntArray_1418107c0* array, uint32_t allocatorTag);

int32_t* FUN_1418107c0(IntArray_1418107c0* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 4);

    int64_t index = (int64_t)(int32_t)array->size;
    int32_t* slot = array->data + index;
    array->size = (int32_t)array->size + 1;
    return slot;
}
}   // namespace f4m_1418107c0

// @f4 0x141810810
namespace f4m_141810810 {
struct IntArray_1418107c0;

struct QwordArray_141810810 {
    uint64_t* data;     
    int32_t size;       
    uint32_t flags;     
};

extern uint32_t DAT_14382a4d0;
void FUN_1414d7200(void*,IntArray_1418107c0*,uint32_t);

uint64_t* FUN_141810810(QwordArray_141810810* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (IntArray_1418107c0*)array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace f4m_141810810

// @f4 0x141810b00
namespace f4m_141810b00 {
struct Object;

struct Object
{
    void* __restrict m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
    uint8_t pad14[0x4];
    int m18; // +0x18
    void FUN_141810b00(int32_t apArg2);
};

void FUN_141810b40(void*, int);

void Object::FUN_141810b00(int apArg2)
{
    FUN_141810b40(this, apArg2);
    int value2;
    (((int*)this->m0))[(__int64)apArg2 * 5 + 4] = this->m18;
    value2 = this->m18;
    this->m18 = apArg2;
    --this->m10;
}
}   // namespace f4m_141810b00

// @f4 0x141810b40
namespace f4m_141810b40 {
typedef unsigned int hkUint32;
typedef int          hkInt32;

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
    T* m_data;                  // +0
    int m_size;                 // +8
    int m_capacityAndFlags;     // +12

    T& operator[](int index) { return m_data[index]; }
};

class hkSortedTreeBase
{
public:
    // Three way comparison of two keys: negative, zero or positive.
    struct CompareValues
    {
        static int compare(const int& a, const int& b) { return a < b ? -1 : (b < a ? 1 : 0); }
    };

    // Keep it simple random number source: the bit it hands out picks a side of the tree.
    struct Prng
    {
        Prng() { reset(); }
        void reset() { m_x = 123456789; m_y = 234567891; m_z = 345678912; m_w = 456789123; m_c = 0; }

        hkUint32 nextUint32()
        {
            m_y ^= (m_y<<5);
            m_y ^= (m_y>>7);
            m_y ^= (m_y<<22);
            const hkInt32 t = (hkInt32) (m_z + m_w + m_c);
            m_z = m_w;
            m_c = t < 0 ? 1 : 0;
            m_w = (hkUint32) (t & 2147483647);
            m_x += 1411392427;

            return m_x + m_y + m_w;
        }

        hkInt32 nextInt32() { return hkInt32(nextUint32() >> 1); }

        hkUint32 m_x, m_y, m_z, m_w, m_c;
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

    void removeNode(INDEX nodeIndex);
};

// src: PC_PDB_2019 0x141810b40
template <typename VALUE, typename COMPARE, typename INDEX, int NODE_SIZE>
void hkSortedTree<VALUE, COMPARE, INDEX, NODE_SIZE>::removeNode(INDEX nodeIndex)
{
    Node& node = m_nodes[nodeIndex];
    INDEX parentIndex = node.m_parent;
    // Slot that holds this node: one of its parent's children, or the root when it has no parent.
    INDEX& parentRef = parentIndex ? (m_nodes[parentIndex].m_children[0] == nodeIndex ? m_nodes[parentIndex].m_children[0] : m_nodes[parentIndex].m_children[1]) : m_root;

    if (node.m_children[0])
    {
        if (node.m_children[1])
        {
            // Two children: promote the subtree on a random side and hang the other one on its
            // deepest slot, so that repeated removals stay balanced.
            const int side = m_prng.nextInt32() & 1;
            const int opp = 1 - side;

            INDEX sideIndex = node.m_children[side];
            while (m_nodes[sideIndex].m_children[opp]) sideIndex = m_nodes[sideIndex].m_children[opp];

            m_nodes[sideIndex].m_children[opp]      =   node.m_children[opp];
            m_nodes[node.m_children[opp]].m_parent  =   sideIndex;

            parentRef                   =   node.m_children[side];
            m_nodes[parentRef].m_parent =   parentIndex;
        }
        else
        {
            parentRef                   =   node.m_children[0];
            m_nodes[parentRef].m_parent =   parentIndex;
        }
    }
    else
    {
        if (node.m_children[1])
        {
            parentRef                   =   node.m_children[1];
            m_nodes[parentRef].m_parent =   parentIndex;
        }
        else
        {
            parentRef   =   0;
        }
    }

    node.m_parent       =   0;
    node.m_children[0]  =   nodeIndex;
}

template class hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>;
}   // namespace f4m_141810b40

// @f4 0x141810cf0
namespace f4m_141810cf0 {
struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
extern uint32_t DAT_14382a4d0;

void FUN_1414d7140(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* FUN_141810cf0(HashTable* table, HashSlot* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, &DAT_14382a4d0, table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141810cf0

// @f4 0x141810d50
namespace f4m_141810d50 {
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;
struct hkContainerHeapAllocator {};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    hkResult reserveExactly(int size);
};

class hkVector4f { public: __m128 m_quad; };
// src: PC_PDB_2019 0x141810d50
template <>
hkResult hkArray<hkVector4f, hkContainerHeapAllocator>::reserveExactly(int size)
{
    if ((m_capacityAndFlags & 0x3fffffff) < size)
        return hkArrayUtil::_reserve(DAT_14382a4d0, this, size, sizeof(hkVector4f));
    return HK_SUCCESS;
}
}   // namespace f4m_141810d50

// @f4 0x141810da0
namespace f4m_141810da0 {
class hkMemoryAllocator
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Free(void* block, int numBytes) throw();   // 0x10
};

class hkMemoryAllocatorImpl : public hkMemoryAllocator
{
public:
    virtual void Slot0();
};

extern hkMemoryAllocatorImpl DAT_14382a4d0;

struct hkContainerHeapAllocator {};

namespace hkGeometryProcessing {

template <typename T, int N, typename Allocator>
struct PoolAllocator
{
    struct Pool
    {
        char data[0xe08];
        Pool* m_prev;       // 0xe08
        Pool* m_next;       // 0xe10
        char pad[8];
    };

    Pool* m_firstPool;
};

}

namespace hkgpIndexedMeshDefinitions {
struct Triangle { char data[0x10]; };
struct Vertex { char data[0x10]; };
struct VertexBase { char data[0x10]; };
}

namespace hkgpAbstractMeshDefinitions {

template <typename T, typename Base, typename Allocator>
struct List
{
    struct Item : Base { };

    void reset();

    Allocator m_allocator;      // 0x00
    T* m_used;                  // 0x08
    int m_numUsed;              // 0x10
    unsigned int m_uid;         // 0x14
};

}

using namespace hkGeometryProcessing;
using namespace hkgpIndexedMeshDefinitions;
using namespace hkgpAbstractMeshDefinitions;

typedef PoolAllocator<Vertex, 32, hkContainerHeapAllocator> VertexPool;
typedef PoolAllocator<Triangle, 32, hkContainerHeapAllocator> TrianglePool;

// src: PC_PDB_2019 0x141810da0
template <>
void List<Triangle, List<Vertex, VertexBase, VertexPool>::Item, TrianglePool>::reset()
{
    while (m_allocator.m_firstPool)
    {
        TrianglePool::Pool* pool = m_allocator.m_firstPool;
        if (pool->m_prev)
            pool->m_prev->m_next = pool->m_next;
        else
            m_allocator.m_firstPool = pool->m_next;
        if (pool->m_next)
            pool->m_next->m_prev = pool->m_prev;
        hkMemoryAllocator& allocator = DAT_14382a4d0;
        allocator.Free(pool, sizeof(TrianglePool::Pool));
    }
    m_used = 0;
    m_numUsed = 0;
}
}   // namespace f4m_141810da0

// @f4 0x141810e30
namespace f4m_141810e30 {
// Clears a doubly linked list of pool-allocated items and resets its counters.
// src: PC_PDB_2019 0x141810e30

struct hkgpVertexItem {
    char vertex[0x608];
    hkgpVertexItem* pPrev;   // +0x608
    hkgpVertexItem* pNext;   // +0x610
};

struct hkPoolAllocatorVtbl {
    void (*slot0)();
    void (*slot1)();
    void (*deallocate)(void* self, void* p, unsigned int size);
};

struct hkPoolAllocator {
    hkPoolAllocatorVtbl* vtbl;
};

struct hkgpVertexList {
    hkgpVertexItem* pHead;   // +0x00
    uint64_t count;          // +0x08
    uint32_t extra;          // +0x10
};

extern "C" hkPoolAllocator DAT_14382a4d0;

void FUN_141810e30(hkgpVertexList* list)
{
    while (list->pHead != 0)
    {
        hkgpVertexItem* p = list->pHead;
        if (p->pPrev != 0)
            p->pPrev->pNext = p->pNext;
        else
            list->pHead = p->pNext;
        if (p->pNext != 0)
            p->pNext->pPrev = p->pPrev;
        DAT_14382a4d0.vtbl->deallocate(&DAT_14382a4d0, p, 0x620);
    }
    list->count = 0;
    list->extra = 0;
}
}   // namespace f4m_141810e30

// @f4 0x141810ec0
namespace f4m_141810ec0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x17];
    unsigned char m28; // +0x28
};

void FUN_141810da0(void*);
void FUN_141810e30(void*);

void FUN_141810ec0(Object* apArg1)
{
    FUN_141810e30(&apArg1->m10);
    FUN_141810da0(&apArg1->m28);
}
}   // namespace f4m_141810ec0

// @f4 0x141810f10
namespace f4m_141810f10 {
struct Elem12 {
    char pad[12];
};

struct BucketTable {
    hkArray<hkArray<Elem12>> m_buckets;
    int m_count;

    void FUN_141810f10(int numBuckets);
};

void BucketTable::FUN_141810f10(int numBuckets) {
    m_buckets.clear();
    m_count = 0;
    m_buckets.setSize(numBuckets);
    for (int i = 0; i < numBuckets; ++i) {
        m_buckets[i].clear();
    }
}
}   // namespace f4m_141810f10
