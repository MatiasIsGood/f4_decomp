// src/f4staging/f4blk_141910000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <stddef.h>

// @f4 0x141918500
namespace f4m_141918500 {
struct __declspec(align(16)) hkAabb16 {
    hkUint16 m_min[3], m_key, m_max[3], m_key1;
};
template<class Key, class Object, class Bounds> class hknpHybridAabbTree {
public:
    struct Node;
    struct NodeManager {
        hkArray<Node> m_nodes;
        hkArray<hkUint32> m_freeList;
        void clear();
    };
    struct LeafData {
        int m_numAabbs;
        hkUint32 m_age;
        Bounds m_aabbs[31];
    };
    NodeManager m_nodeManager;
    hkUint32 m_rootNodeIdx;
    int m_numLeaves, m_numObjects;
    hkArray<LeafData> m_leafDatas;
    hkArray<hkUint32> m_freeLeafDataIdx;
    int m_numObjPerLeaf;
    void clear();
};
// src: PC_PDB_2019 0x141918500
template<> void hknpHybridAabbTree<hkUint32, hkUint32, hkAabb16>::clear() {
    if (m_rootNodeIdx != 0x7fffffffu) m_nodeManager.clear();
    m_rootNodeIdx = 0x7fffffffu;
    m_numLeaves = 0;
    m_numObjects = 0;
    m_freeLeafDataIdx.setSize(128);
    m_leafDatas.setSize(128);
    for (int i = 0; i < 128; ++i) m_freeLeafDataIdx[i] = 127 - i;
}
}   // namespace f4m_141918500

// @f4 0x141918600
namespace f4m_141918600 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0xc];
    int m18; // +0x18
};


int FUN_141918600(Object* apArg1)
{
    apArg1->m8 = 0;
    apArg1->m18 = 0;
    return 0;
}
}   // namespace f4m_141918600

// @f4 0x141918610
namespace f4m_141918610 {
// src: PC_PDB_2019 0x140060630 (twin 0x141918610)

struct hkMemoryAllocator_141918610 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141918610 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141918610 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141918610*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141918610<Elem_141918610>;
}   // namespace f4m_141918610

// @f4 0x141918670
namespace f4m_141918670 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
    virtual void* bufRealloc(void* pold, int oldNumBytes, int& reqNumBytesInOut);
};

extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};


template <typename T, typename Allocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    void clearAndDeallocate();
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkAabb16 {
    uint16_t m_min[4];
    uint16_t m_max[4];
};

template <typename K, typename V, typename A>
class hknpHybridAabbTree {
public:
    struct LeafData {
        uint8_t m_data[512];
    };
};

// src: PC_PDB_2019 0x141918670
template <>
void hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData, hkContainerHeapAllocator>::clearAndDeallocate() {
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141918670

// @f4 0x1419186d0
namespace f4m_1419186d0 {
struct hkAabb16
{
    unsigned char m_padding[0x20];
};

template <class T, class N, class S>
struct hknpHybridAabbTree
{
    struct Node
    {
        unsigned char m_padding[0x20];
    };
};

// Heap allocator singleton; its first member is the vtable.  // src: PDB 1.10.155
struct hkContainerHeapAllocator
{
    void* vtable;
};

extern hkContainerHeapAllocator DAT_14382a4d0;

template <class T, class A>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void clearAndDeallocate();
};

// bufFree(allocator, data, byteCount) is vtable slot 4 (offset 0x20).
typedef void (*BufFreeFn)(void* allocator, void* data, uint32_t byteCount);

// Empties the node array and returns its backing buffer to the heap.
template <>
void hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node,
             hkContainerHeapAllocator>::clearAndDeallocate()  // src: PC_PDB_2019 0x1419186d0
{
    int capacityAndFlags = this->m_capacityAndFlags;
    this->m_size = 0;
    if (capacityAndFlags >= 0)
    {
        ((BufFreeFn*)DAT_14382a4d0.vtable)[4](&DAT_14382a4d0, this->m_data,
                                              32u * (capacityAndFlags & 0x3FFFFFFF));
        this->m_data = nullptr;
        this->m_capacityAndFlags = (int)0x80000000;
    }
    else
    {
        this->m_data = nullptr;
        this->m_capacityAndFlags = (int)0x80000000;
    }
}
}   // namespace f4m_1419186d0

// @f4 0x141918730
namespace f4m_141918730 {
// src: PC_PDB_2019 0x140060630 (twin 0x141918730)

struct hkMemoryAllocator_141918730 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141918730 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141918730 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141918730*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141918730<Elem_141918730>;
}   // namespace f4m_141918730

// @f4 0x141918790
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141918790 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?collectLeaves@?$hknpHybridAabbTree@IIUhkAabb16@@@@SAXIPEBV1@AEAV?$hkArray@IUhkContainerHeapAllocator@@@@@Z
// unit:   -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// source: Havok/Physics/Internal/Collide/BroadPhase/Hybrid/hknpHybridAabbTree.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0, class T1, class T2> class hknpHybridAabbTree;
struct hkAabb16;
struct hkAabb16
{
	unsigned short m_min[3];
	unsigned short m_key;
	unsigned short m_max[3];
	unsigned short m_key1;
};
template<> class hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>
{
public:
	struct LeafData;
	struct Node;
	class NodeManager;
	class NodeManager
	{
	public:
		hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node,hkContainerHeapAllocator> m_nodes;
		hkArray<unsigned int,hkContainerHeapAllocator> m_freeList;
	};
	static void collectLeaves(unsigned int rootIdx, hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16> const * tree, hkArray<unsigned int,hkContainerHeapAllocator> & leafIdxOut);
	hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::NodeManager m_nodeManager;
	unsigned int m_rootNodeIdx;
	int m_numLeaves;
	int m_numObjects;
	hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::LeafData,hkContainerHeapAllocator> m_leafDatas;
	hkArray<unsigned int,hkContainerHeapAllocator> m_freeLeafDataIdx;
	int m_numObjPerLeaf;
};
struct hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node
{
    unsigned char pad_0000[0x10];
    unsigned int m_children[2];   // 0x10
    unsigned char pad_0018[0x8];
    bool isLeaf() const { return m_children[1] == 0x7fffffff; }
};

void hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::collectLeaves(unsigned int rootIdx, hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16> const * tree, hkArray<unsigned int,hkContainerHeapAllocator> & leafIdxOut) throw()
{
    if (rootIdx != 0x7fffffff)
    {
        hkInplaceArray<unsigned int,128,hkContainerHeapAllocator> stack;
        stack.pushBack(rootIdx);
        while (stack.getSize() != 0)
        {
            unsigned int nodeIdx = stack.back();
            stack.popBack();
            const Node& node = tree->m_nodeManager.m_nodes[(int)nodeIdx];
            if (node.isLeaf())
            {
                leafIdxOut.pushBack(nodeIdx);
            }
            else
            {
                unsigned int l = node.m_children[0];
                stack.pushBack(l);
                unsigned int r = node.m_children[1];
                stack.pushBack(r);
            }
        }
    }
}
}   // namespace f4m_141918790
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141918920
namespace f4m_141918920 {
extern "C" {
extern unsigned __int64 DAT_14382a4d0;
void FUN_1414d7200(void* alloc, void* array, int elemSize);
}

// src: PDB 1.10.155
struct hkAabb16 {
    unsigned __int64 m_pad[2];
};

// src: PDB 1.10.155
struct hkContainerHeapAllocator {
};

template <typename T, typename Alloc>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct StackArray {
    const void** m_data;
    int m_size;
    int m_capacityAndFlags;
    const void* m_storage[128];
};

typedef void (*FreeFn)(void*, void*, int);

template <typename I, typename S, typename A>
struct __declspec(align(8)) hknpHybridAabbTree {
    // src: PDB 1.10.155
    struct Node {
        unsigned __int64 m_volume[2];
        int m_childIdx[2];
        int m_totalNumberOfLeafs;
    };

    // src: PC_PDB_2019 0x141918920
    static void collectLeaves(const Node* root,
                              const hknpHybridAabbTree* tree,
                              hkArray<const Node*, hkContainerHeapAllocator>& leaves)
    {
        if (root == nullptr)
            return;

        StackArray stack;
        stack.m_storage[0] = root;
        stack.m_data = stack.m_storage;
        stack.m_capacityAndFlags = 0x80000080;
        stack.m_size = 1;

        for (;;)
        {
            const Node* node = (const Node*)stack.m_data[stack.m_size - 1];
            --stack.m_size;

            if (node->m_childIdx[1] == 0x7fffffff)
            {
                if (leaves.m_size == (leaves.m_capacityAndFlags & 0x3fffffff))
                    FUN_1414d7200(&DAT_14382a4d0, &leaves, 8);
                leaves.m_data[leaves.m_size++] = node;
            }
            else
            {
                const Node* child0 = &tree->m_nodes.m_data[node->m_childIdx[0]];
                if (stack.m_size == (stack.m_capacityAndFlags & 0x3fffffff))
                    FUN_1414d7200(&DAT_14382a4d0, &stack, 8);
                stack.m_data[stack.m_size++] = child0;

                const Node* child1 = &tree->m_nodes.m_data[node->m_childIdx[1]];
                if (stack.m_size == (stack.m_capacityAndFlags & 0x3fffffff))
                    FUN_1414d7200(&DAT_14382a4d0, &stack, 8);
                stack.m_data[stack.m_size++] = child1;
            }

            if (stack.m_size == 0)
                break;
        }

        stack.m_size = 0;
        if (stack.m_capacityAndFlags >= 0)
        {
            ((FreeFn*)DAT_14382a4d0)[4](&DAT_14382a4d0, (void*)stack.m_data,
                                        (stack.m_capacityAndFlags & 0x3fffffff) * 8);
        }
    }

    hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

template struct hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>;
}   // namespace f4m_141918920

// @f4 0x141918ec0
namespace f4m_141918ec0 {
struct hkAabb16;

template <class Key, class Value, class Bounds>
class hknpHybridAabbTree
{
public:
    struct PtrPair;
};

class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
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
    Element& expandOne();
};

// src: PC_PDB_2019 0x141918ec0
template <>
hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair& hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair, hkContainerHeapAllocator>::expandOne()
{
    const int elementSize = 16;
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(DAT_14382a4d0, this, elementSize);
    unsigned char* data = reinterpret_cast<unsigned char*>(m_data);
    return *reinterpret_cast<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair*>(data + elementSize * static_cast<ptrdiff_t>(m_size++));
}
}   // namespace f4m_141918ec0

// @f4 0x141918f10
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141918f10 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?fixupVolume@?$hknpHybridAabbTree@IIUhkAabb16@@@@QEAAHPEAUNode@1@@Z
// unit:   -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// source: Havok/Physics/Internal/Collide/BroadPhase/Hybrid/hknpHybridAabbTree.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0, class T1, class T2> class hknpHybridAabbTree;
struct hkAabb16;
struct hkAabb16
{
	unsigned short m_min[3];
	unsigned short m_key;
	unsigned short m_max[3];
	unsigned short m_key1;
};
template<> class hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>
{
public:
	struct LeafData;
	struct Node;
	class NodeManager;
	class NodeManager
	{
	public:
		hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node,hkContainerHeapAllocator> m_nodes;
		hkArray<unsigned int,hkContainerHeapAllocator> m_freeList;
	};
	struct Node
	{
		struct NodeDataType;
		struct NodeLeafType;
		struct NodeDataType
		{
			unsigned int m_childIdx[2];
		};
		struct NodeLeafType
		{
			unsigned int m_leafArrayIdx;
			unsigned int m_leafFlg;
		};
		hkAabb16 m_volume;
		union
		{
			hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node::NodeDataType m_nodeData;
			hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node::NodeLeafType m_leafData;
		};
		int m_totalNumberOfLeafs;
		unsigned char pad_001c[0x4];
	};
	int fixupVolume(hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node * __restrict node) throw();
	hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::NodeManager m_nodeManager;
	unsigned int m_rootNodeIdx;
	int32_t m_numLeaves;
	int m_numObjects;
	hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::LeafData,hkContainerHeapAllocator> m_leafDatas;
	hkArray<unsigned int,hkContainerHeapAllocator> m_freeLeafDataIdx;
	int m_numObjPerLeaf;
};
inline void hknpHybridAabbTreeUtil_combine(hkAabb16 & out, hkAabb16 const & a, hkAabb16 const & b)
{
	_mm_store_si128((__m128i *)&out, _mm_castps_si128(_mm_load_ps((float const *)&a)));
	out.m_max[0] = (out.m_max[0] > b.m_max[0]) ? out.m_max[0] : b.m_max[0];
	out.m_max[1] = (out.m_max[1] > b.m_max[1]) ? out.m_max[1] : b.m_max[1];
	out.m_max[2] = (out.m_max[2] > b.m_max[2]) ? out.m_max[2] : b.m_max[2];
	out.m_min[0] = (out.m_min[0] < b.m_min[0]) ? out.m_min[0] : b.m_min[0];
	out.m_min[1] = (out.m_min[1] < b.m_min[1]) ? out.m_min[1] : b.m_min[1];
	unsigned short t2 = out.m_min[2];
	out.m_min[2] = (t2 < b.m_min[2]) ? t2 : b.m_min[2];
}int hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::fixupVolume(hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node * __restrict node)
{
	if (node->m_leafData.m_leafFlg == 0x7fffffff)
	{
		return 1;
	}
	Node & child0 = m_nodeManager.m_nodes[(int)node->m_nodeData.m_childIdx[0]];
	Node & child1 = m_nodeManager.m_nodes[(int)node->m_nodeData.m_childIdx[1]];
	int32_t numA = fixupVolume(&child0);
	int numB = fixupVolume(&child1);
	int sum = numA + numB;
	node->m_totalNumberOfLeafs = sum;
	hknpHybridAabbTreeUtil_combine(node->m_volume, child0.m_volume, child1.m_volume);
	return sum;
}
}   // namespace f4m_141918f10
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
