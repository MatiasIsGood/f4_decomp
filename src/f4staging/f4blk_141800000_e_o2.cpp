// src/f4staging/f4blk_141800000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <new>

// @f4 0x14180e090
namespace f4m_14180e090 {
class MemoryAllocator_14180e090 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct ItemList_14180e090 {
    void* data;             
    uint32_t size;          
    uint32_t capacity;      
};

struct ListArray_14180e090 {
    ItemList_14180e090* data;   
    uint32_t size;              
    uint32_t unk0c;             
    uint32_t unk10;             
};

extern uint8_t DAT_14382a4d0[];

static inline MemoryAllocator_14180e090* Allocator_14180e090()
{
    return reinterpret_cast<MemoryAllocator_14180e090*>(DAT_14382a4d0);
}

void FUN_14180e090(ListArray_14180e090* array)
{
    ItemList_14180e090* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_14180e090& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator_14180e090()->unk20(entry.data, (capacity & 0x3fffffff) * 12);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t* sizeSlot = &array->size;
    *sizeSlot = 0;
    array->unk10 = 0;
}
}   // namespace f4m_14180e090

// @f4 0x14180e130
namespace f4m_14180e130 {
// src: PC_PDB_2019 0x14180e130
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

class PoolD_14180e130
{
public:
	PoolBlock* m_pFreeList;

	~PoolD_14180e130();
};

// src: PC_PDB_2019 0x14180e130
PoolD_14180e130::~PoolD_14180e130()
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
}   // namespace f4m_14180e130

// @f4 0x14180e1a0
namespace f4m_14180e1a0 {
// src: PC_PDB_2019 0x14180e1a0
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
	char m_data[0x608];
	PoolBlock* m_pPrev;
	PoolBlock* m_pNext;
	char m_tail[8];
};

class Pool_14180e1a0
{
public:
	PoolBlock* m_pFreeList;

	void clear();
};

// src: PC_PDB_2019 0x14180e1a0
void Pool_14180e1a0::clear()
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
}   // namespace f4m_14180e1a0

// @f4 0x14180e250
namespace f4m_14180e250 {
// src: PC_PDB_2019 0x14180e250
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = DAT_14382a4d0;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct CellLike_14180e250
{
	hkArray<int, hkContainerHeapAllocator> m_items;
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x14180e250
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<CellLike_14180e250>;
}   // namespace f4m_14180e250

// @f4 0x14180e2f0
namespace f4m_14180e2f0 {
// src: PC_PDB_2019 0x14180e2f0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = DAT_14382a4d0;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct Edge_14180e2f0
{
	char m_pad[16];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x14180e2f0
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<hkArray<Edge_14180e2f0, hkContainerHeapAllocator> >;
}   // namespace f4m_14180e2f0

// @f4 0x14180e390
namespace f4m_14180e390 {
// src: PC_PDB_2019 0x14180e390
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator DAT_14382a4d0;

struct HashedEdgeValue
{
	char m_pad[12];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = DAT_14382a4d0;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x14180e390
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<hkArray<HashedEdgeValue, hkContainerHeapAllocator> >;
}   // namespace f4m_14180e390

// @f4 0x14180e430
namespace f4m_14180e430 {
namespace hkGeometryProcessingInternals
{
struct ClusterQueueNode
{
    ClusterQueueNode() : clusterIndex(0), cost(0.0f) {}
    int clusterIndex;
    float cost;
};
}

struct hkSortedTreeBase
{
    struct CompareValues {};
    struct Prng
    {
        void reset()
        {
            x = 123456789;
            y = 234567891;
            z = 345678912;
            w = 456789123;
            carry = 0;
        }
        unsigned int x, y, z, w, carry;
    };
};

template <class Value, class Compare, class Index, int BlockSize>
struct hkSortedTree : hkSortedTreeBase
{
    struct Node
    {
        Value value;
        Index parent;
        Index children[2];
    };
    void clear(int numNodes);
    void preAllocateNodes(int numNodes);
    hkArray<Node, hkContainerHeapAllocator> m_nodes;
    int m_size;
    Index m_root;
    Index m_free;
    Prng m_prng;
};

// src: PC_PDB_2019 0x14180e430
template <>
void hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode,
    hkSortedTreeBase::CompareValues, int, 16>::clear(int numNodes)
{
    m_root = 0;
    m_free = 0;
    m_size = 0;
    m_prng.reset();
    m_nodes.clearAndDeallocate();
    m_nodes.expandOne();
    preAllocateNodes(numNodes);
}
}   // namespace f4m_14180e430

// @f4 0x14180e4f0
namespace f4m_14180e4f0 {
// src: PC_PDB_2019 0x140060630 (twin 0x14180e4f0)

struct hkMemoryAllocator_14180e4f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14180e4f0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_14180e4f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14180e4f0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14180e4f0<Elem_14180e4f0>;
}   // namespace f4m_14180e4f0

// @f4 0x14180e550
namespace f4m_14180e550 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14180e550)

struct hkMemoryAllocator_14180e550 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14180e550 {
    uint32_t f[3];
};

template <typename T>
struct hkArray_14180e550 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14180e550() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14180e550*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14180e550<Elem_14180e550>;
}   // namespace f4m_14180e550

// @f4 0x14180e5b0
namespace f4m_14180e5b0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14180e5b0)

struct hkMemoryAllocator_14180e5b0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14180e5b0 {
    uint32_t f[5];
};

template <typename T>
struct hkArray_14180e5b0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14180e5b0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14180e5b0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14180e5b0<Elem_14180e5b0>;
}   // namespace f4m_14180e5b0

// @f4 0x14180e610
namespace f4m_14180e610 {
// src: PC_PDB_2019 0x141572400 (twin 0x14180e610)

extern "C" void* DAT_14382a4d0;

struct hkMemoryAllocator_14180e610 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr_14180e610 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    

    ~InnerArr_14180e610() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14180e610*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray_14180e610 {
    InnerArr_14180e610* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14180e610();
};

hkArray_14180e610::~hkArray_14180e610() {
    InnerArr_14180e610* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr_14180e610();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator_14180e610*>(&DAT_14382a4d0)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr_14180e610)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14180e610

// @f4 0x14180e6d0
namespace f4m_14180e6d0 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_14180e6d0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList_14180e6d0 {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_14180e6d0 {
    ItemList_14180e6d0* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t DAT_14382a4d0[];

static inline MemoryAllocator_14180e6d0* Allocator_14180e6d0()
{
    return reinterpret_cast<MemoryAllocator_14180e6d0*>(DAT_14382a4d0);
}

void FUN_14180e6d0(ListArray_14180e6d0* array)
{
    ItemList_14180e6d0* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_14180e6d0& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator_14180e6d0()->Free(entry.data, (capacity & 0x3fffffff) * 16);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_14180e6d0()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_14180e6d0

// @f4 0x14180e790
namespace f4m_14180e790 {
// src: PC_PDB_2019 0x1415d7ad0 (twin 0x14180e790)

extern "C" void* DAT_14382a4d0;

struct hkMemoryAllocator_14180e790 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr_14180e790 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~InnerArr_14180e790() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14180e790*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 12);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray_14180e790 {
    InnerArr_14180e790* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14180e790();
};

hkArray_14180e790::~hkArray_14180e790() {
    InnerArr_14180e790* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr_14180e790();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator_14180e790*>(&DAT_14382a4d0)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr_14180e790)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14180e790

// @f4 0x14180e850
namespace f4m_14180e850 {
struct TreeNode_80e850 {
    char pad[0x20];
    hkUint32 m_parent;
    hkUint32 m_left;
    hkUint32 m_right;
    hkUint32 m_pad2c;
};

struct Tree_14180e850 {
    TreeNode_80e850* m_nodes;

    hkUint32 nextNode(hkUint32 root, hkUint32 cur) const {
        if (!cur) return 0;
        if (m_nodes[cur].m_left != 0) {
            return m_nodes[cur].m_left;
        }
        hkUint32 p = m_nodes[cur].m_parent;
        hkUint32 c = cur;
        while (p != root && m_nodes[p].m_right == c) {
            c = p;
            p = m_nodes[p].m_parent;
        }
        hkUint32 next = p ? m_nodes[p].m_right : c;
        if (p == root && next == c) {
            return 0;
        }
        return next;
    }

    void FUN_14180e850(hkUint32 root, hkArray<hkUint32>& out) const;
};

void Tree_14180e850::FUN_14180e850(hkUint32 root, hkArray<hkUint32>& out) const {
    if (!root) {
        return;
    }
    if (m_nodes[root].m_left != 0) {
        hkUint32 cur = m_nodes[root].m_left;
        while (cur) {
            if (m_nodes[cur].m_left == 0) {
                out.pushBack(cur);
            }
            cur = nextNode(root, cur);
        }
    } else {
        out.pushBack(root);
    }
}
}   // namespace f4m_14180e850

// @f4 0x14180e9e0
namespace f4m_14180e9e0 {
namespace hkcdDynamicTree {
struct Node {
    float m_aabb[8];            // bounds
    unsigned int m_parent;
    unsigned int m_children0;
    unsigned int m_children1;
    unsigned int m_data;
};
struct DynamicStorage32 {
    Node* m_nodes;
    unsigned int m_pad[4];
};
template <typename S> struct Tree : S {
    unsigned int m_numLeaves;
    unsigned int m_path;
    unsigned int m_root;
    int countLeaves(unsigned int node) const;
};


// Next node in a depth-first walk below root; 0 when the walk is finished.
static inline unsigned int nextLeafStep(const Node* nodes, unsigned int root, unsigned int cur)
{
    unsigned int p = nodes[cur].m_parent;
    unsigned int prev = cur;
    while (p != root && nodes[p].m_children1 == prev) {
        prev = p;
        p = nodes[p].m_parent;
    }
    unsigned int sib = p ? nodes[p].m_children1 : prev;
    if (p == root && sib == prev) return 0;
    return sib;
}

// src: PC_PDB_2019 0x14180e9e0
template <>
int Tree<DynamicStorage32>::countLeaves(unsigned int node) const
{
    int count = 0;
    if (node != 0) {
        const Node* nodes = m_nodes;
        unsigned int cur = nodes[node].m_children0;
        if (cur != 0) {
            do {
                unsigned int child = nodes[cur].m_children0;
                count += (child == 0);
                cur = child ? child : nextLeafStep(nodes, node, cur);
            } while (cur != 0);
        } else {
            return 1;
        }
    }
    return count;
}
}
}   // namespace f4m_14180e9e0

// @f4 0x14180eaf0
namespace f4m_14180eaf0 {
struct Record_14180eaf0
{
    unsigned __int64 unk00;
    float value;
};
float FUN_14180eaf0(const Record_14180eaf0* record)
{
    return record->value;
}
}   // namespace f4m_14180eaf0

// @f4 0x14180eb00
namespace f4m_14180eb00 {
// Real name (PC_PDB_2019): hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unaryStackless<0,hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy> >::evaluate
// Original source file: Havok/Common/Internal/GeometryProcessing/hkGeometryProcessing.cpp
// src: PC_PDB_2019 0x14180eb00

namespace hkcdTreeQueriesStacks
{
    struct Dynamic {};
}

namespace hkcdDynamicTree
{
    struct DynamicStoragePtr {};

    template <class TStorage>
    struct Tree
    {
    public:
        struct NodeContext {};
    };
}

namespace hkGeometryProcessingInternals
{
    struct NearestFeaturePolicy {};
}

template <class TStacks, int a, int b>
class hkcdTreeQueries
{
public:
    template <class TPolicy> struct BaseWrapper {};
    template <class TPolicy> struct ClosestFromPointWrapper : public BaseWrapper<TPolicy> {};

    template <int N, class TTree, class TWrapper>
    class unaryStackless
    {
    public:
        static void evaluate(TTree const&, typename TTree::NodeContext const&, TWrapper&);
    };
};

template <class TStacks, int a, int b>
template <int N, class TTree, class TWrapper>
void hkcdTreeQueries<TStacks, a, b>::unaryStackless<N, TTree, TWrapper>::evaluate(TTree const&, typename TTree::NodeContext const&, TWrapper&)
{
}

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unaryStackless<0,
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy>
>::evaluate(
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> const&,
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext const&,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy>&);
}   // namespace f4m_14180eb00

// @f4 0x14180eb10
namespace f4m_14180eb10 {
void FUN_14180eb10()
{
}
}   // namespace f4m_14180eb10

// @f4 0x14180eb20
namespace f4m_14180eb20 {
// src: PC_PDB_2019 0x14180eb20
// Grows the node array of a sorted tree by n nodes: it makes room for them,
// gives every new node an empty sort key and returns the first new node.
//
// Havok stand-in declarations (Havok/Common/Base/Container/Array/hkArray.h and
// Havok/Common/Internal/GeometryProcessing/hkGeometryProcessing.cpp).


struct hkResult
{
	int m_enum;
	hkResult( int e ) : m_enum( e ) {}
};

class hkMemoryAllocator
{
public:
	virtual void* blockAlloc( int numBytes );
	virtual void  blockFree( void* p, int numBytes );
	virtual void* bufAlloc( int numBytes );
	virtual void  bufFree( void* p, int numBytes );
	virtual void* blockRealloc( void* p, int oldNumBytes, int& newNumBytes );
	virtual int   getAllocatedSize( const void* p );
};

// The array utilities work on the raw storage of any hkArray.
struct hkArrayUtil
{
	static hkResult _reserve( hkMemoryAllocator& alloc, void* array, int numElements, int sizeElem );
};

// The allocator the container heap allocator hands out.
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& getInstance() { return DAT_14382a4d0; }
};

namespace hkGeometryProcessingInternals
{
#pragma pack(push, 4)
	// Sort key of a queued cluster: the sort value and the cluster index.
	struct ClusterQueueNode
	{
		union
		{
			struct Key
			{
				float m_value;      // 0x00
				int   m_index;      // 0x04
			} m_key;
			unsigned long long m_bits;   // the key as one value
		};
	};
#pragma pack(pop)
}

struct hkSortedTreeBase
{
	// Orders two queue nodes: the larger value comes first.
	struct CompareValues
	{
	};
};

template <typename VALUE, typename COMPARE, typename KEY, int N>
struct hkSortedTree
{
	struct Node
	{
		VALUE m_value;         // 0x00
		int   m_children[2];   // 0x08
		int   m_parent;        // 0x10

		Node() : m_value() {}
	};
};

template <typename T>
struct hkArrayBase
{
	T*  m_data;              // 0x00
	int m_size;              // 0x08
	int m_capacityAndFlags;  // 0x0c

	static const int CAPACITY_MASK = 0x3fffffff;
};

template <typename T, typename ALLOCATOR>
struct hkArray : public hkArrayBase<T>
{
	T* expandBy( int n );
};

typedef hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode,
                     hkSortedTreeBase::CompareValues, int, 16>::Node ClusterQueueTreeNode;

template <typename T, typename ALLOCATOR>
T* hkArray<T, ALLOCATOR>::expandBy( int n )
{
	const int size = this->m_size;
	if ( ( this->m_capacityAndFlags & CAPACITY_MASK ) < size + n )
	{
		// At least double, so that repeated growth stays linear.
		const int newCapacity = ( this->m_capacityAndFlags & CAPACITY_MASK ) * 2;
		const int newSize = size + n < newCapacity ? newCapacity : size + n;
		hkArrayUtil::_reserve( ALLOCATOR::getInstance(), this, newSize, (int)sizeof(T) );
	}

	T* p = &this->m_data[this->m_size];
	for ( long long i = 0; i < n; ++i )
	{
		if ( p )
		{
			p->m_value.m_bits = 0;
		}
		++p;
	}
	this->m_size += n;
	return &this->m_data[size];
}

template struct hkArray<ClusterQueueTreeNode, hkContainerHeapAllocator>;
}   // namespace f4m_14180eb20

// @f4 0x14180ebc0
namespace f4m_14180ebc0 {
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
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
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
    void clearAndDeallocate();
    T* expandBy(int n);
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
class hkGeometry { public: struct Triangle { int m_a, m_b, m_c, m_material; }; };

// src: PC_PDB_2019 0x14180ebc0
template <>
hkGeometry::Triangle* hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>::expandBy(int n) {
    int oldsize = this->m_size;
    reserve(oldsize + n);
    this->m_size += n;
    return this->m_data + oldsize;
}
}   // namespace f4m_14180ebc0

// @f4 0x14180ec30
namespace f4m_14180ec30 {
struct QwordArray_14180ec30 {
    uint64_t* data;     
    int32_t size;       
    uint32_t flags;     
};

extern uint8_t DAT_14382a4d0[];

void FUN_1414d7200(void* lockBase, QwordArray_14180ec30* array, uint32_t itemSize);

uint64_t* FUN_14180ec30(QwordArray_14180ec30* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(reinterpret_cast<uint32_t*>(DAT_14382a4d0), array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace f4m_14180ec30

// @f4 0x14180ec80
namespace f4m_14180ec80 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkGeometryProcessingInternals
{
    // An edge hash entry; all fields start invalid (-1).
    struct HashedEdgeValue
    {
        HashedEdgeValue() : m_a(-1), m_b(-1), m_value(-1) {}

        int m_a;
        int m_b;
        int m_value;
    };
}

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return DAT_14382a4d0;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x14180ec80
    T& expandOne()
    {
        return this->_expandOne(Allocator::get(this));
    }
};

template hkGeometryProcessingInternals::HashedEdgeValue& hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>::expandOne();
}   // namespace f4m_14180ec80

// @f4 0x14180ecf0
namespace f4m_14180ecf0 {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkGeometryProcessingInternals
{
    // A cluster-merge candidate (8 bytes, zeroed on construction).
    struct ClusterQueueNode
    {
        ClusterQueueNode() : m_cost(0), m_index(0) {}

        int m_cost;
        int m_index;
    };
}

struct hkSortedTreeBase
{
    struct CompareValues;
};

template<typename T, typename COMP, typename INDEX, int GROWTH>
struct hkSortedTree
{
    struct Node
    {
        T     m_value;
        INDEX m_children[2];
        INDEX m_parent;
    };
};

typedef hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::Node ClusterTreeNode;
struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return DAT_14382a4d0;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x14180ecf0
    T& expandOne()
    {
        return this->_expandOne(Allocator::get(this));
    }
};

template ClusterTreeNode& hkArray<ClusterTreeNode, hkContainerHeapAllocator>::expandOne();
}   // namespace f4m_14180ecf0

// @f4 0x14180ee20
namespace f4m_14180ee20 {
struct hkContainerHeapAllocator {};

template <class T, class A>
class hkArray
{
public:
    int indexOf(const T& t) const
    {
        for (int i = 0; i < m_size; ++i)
        {
            if (t == m_data[i])
                return i;
        }
        return -1;
    }

    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkGeometryProcessingInternals {
struct HashedEdgeValue
{
    bool operator==(const HashedEdgeValue& o) const { return m_a == o.m_a && m_b == o.m_b; }
    int m_a;
    int m_b;
    int m_c;
};
}

namespace hkGeometryProcessing {
template <class T, class A>
class HashTable
{
public:
    T* find(int hash, const T& value);

    hkArray<hkArray<T, A>, A> m_buckets;
    int m_numItems;
};

// src: PC_PDB_2019 0x14180ee20
template <class T, class A>
T* HashTable<T, A>::find(int hash, const T& value)
{
    hkArray<T, A>& bucket = m_buckets[(unsigned)hash % (unsigned)m_buckets.m_size];
    int index = bucket.indexOf(value);
    if (index == -1)
        return 0;
    return &bucket[index];
}

template class HashTable<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>;
}
}   // namespace f4m_14180ee20

// @f4 0x14180ef10
namespace f4m_14180ef10 {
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

    EdgeIterator getEdgeIterator() const;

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
IndexedMeshBase::EdgeIterator IndexedMeshBase::getEdgeIterator() const
{
    return (EdgeIterator(Edge(m_triangles.getFirst(), 0)));
}
}   // namespace f4m_14180ef10
