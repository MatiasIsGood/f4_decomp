// src/f4staging/f4blk_141910000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1419190e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419190e0 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?leafLeafCollision@?$hknpHybridAabbTree@IIUhkAabb16@@@@SAHAEBULeafData@1@0PEBUNode@1@1PEAUKeyPair@1@H@Z
// unit:   -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// source: Havok/Physics/Internal/Collide/BroadPhase/Hybrid/hknpHybridAabbTree.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0, class T1, class T2> class hknpHybridAabbTree;
template<class T0, class T1> class hk1AxisSweepT;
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
	struct KeyPair;
	struct LeafData;
	struct Node;
	class NodeManager;
	class NodeManager
	{
	public:
		hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node,hkContainerHeapAllocator> m_nodes;
		hkArray<unsigned int,hkContainerHeapAllocator> m_freeList;
	};
	struct LeafData
	{
		int m_numAabbs;
		unsigned int m_age;
		unsigned char pad_0008[0x8];
		hkAabb16 m_aabbs[32];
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
	struct KeyPair
	{
		unsigned int m_a;
		unsigned int m_b;
	};
	static int leafLeafCollision(hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::LeafData const & leafDataA, hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::LeafData const & leafDataB, hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node const * nodeA, hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node const * nodeB, hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::KeyPair * currentPair, int capacity);
	hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::NodeManager m_nodeManager;
	unsigned int m_rootNodeIdx;
	int m_numLeaves;
	int m_numObjects;
	hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::LeafData,hkContainerHeapAllocator> m_leafDatas;
	hkArray<unsigned int,hkContainerHeapAllocator> m_freeLeafDataIdx;
	int m_numObjPerLeaf;
};
template<> class hk1AxisSweepT<unsigned int,hkAabb16>
{
public:
	struct KeyPair;
	static int collidePadding2(hkAabb16 const * pa, int numA, hk1AxisSweepT<unsigned int,hkAabb16>::KeyPair * __restrict pairsOut, int maxNumPairs, hkPadSpu<int> & numPairsSkippedOut);
	static int collidePadding2(hkAabb16 const * pa, int numA, hkAabb16 const * pb, int numB, hk1AxisSweepT<unsigned int,hkAabb16>::KeyPair * __restrict pairsOut, int maxNumPairs, hkPadSpu<int> & numPairsSkipped);
};
int hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::leafLeafCollision(LeafData const & leafDataA, LeafData const & leafDataB, Node const * __restrict nodeA, Node const * nodeB, KeyPair * currentPair, int capacity)
{
	typedef hk1AxisSweepT<unsigned int,hkAabb16> Sweep;
	if (nodeA == nodeB)
	{
		hkPadSpu<int> numPairsSkipped(0);
		return Sweep::collidePadding2(leafDataA.m_aabbs, leafDataA.m_numAabbs, (Sweep::KeyPair*)currentPair, capacity, numPairsSkipped);
	}
	__m128i va;
	va = _mm_load_si128((const __m128i*)&nodeA->m_volume);
	__m128i isect;
	isect = _mm_min_epi16(va, *(const __m128i*)&nodeB->m_volume);
	__m128i vmax = _mm_max_epi16(va, *(const __m128i*)&nodeB->m_volume);
	_mm_store_si128(&isect, _mm_min_epi16(va, *(const __m128i*)&nodeB->m_volume));
	*(__m128i*)&isect = _mm_castpd_si128(_mm_load_sd((const double*)&vmax));
	const unsigned short* im;
	hkAabb16 aabbDataA[31];
	im = (const uint16_t*)&isect;
	hkAabb16 aabbDataB[31];
	const hkAabb16* a = leafDataA.m_aabbs;
	const hkAabb16* __restrict b = leafDataB.m_aabbs;
	while (a->m_max[0] < b->m_min[0])
	{
		++a;
	}
	hkAabb16* dest = aabbDataA;
	while (a->m_min[0] <= im[4])
	{
		unsigned int d0 = *(const unsigned int*)&im[5] - *(const unsigned int*)&a->m_min[1];
		unsigned int d1 = *(const unsigned int*)&a->m_max[1] - *(const uint32_t*)&im[1];
		if (!((d0 | d1) & 0x80008000))
		{
			_mm_store_ps((float*)dest, _mm_load_ps((const float*)a));
			dest++;
		}
		++a;
	}
	dest[0].m_min[0] = 0xffff;
	dest[1].m_min[0] = 0xffff;
	dest[0].m_max[0] = 0;
	unsigned int numA;
	numA = (int)(dest - aabbDataA);
	while (b->m_max[0] < im[0])
	{
		++b;
	}
	hkAabb16* destB = aabbDataB;
	while (b->m_min[0] <= im[4])
	{
		unsigned int d0 = *(const unsigned int*)&im[5] - *(const unsigned int*)&b->m_min[1];
		unsigned int d1 = *(const unsigned int*)&b->m_max[1u] - *(const unsigned int*)&im[1];
		if (!((d0 | d1) & 0x80008000))
		{
			_mm_store_ps((float*)destB, _mm_load_ps((const float*)b));
			++destB;
		}
		++b;
	}
	destB[0].m_min[0] = 0xffff;
	destB[1].m_min[0] = 0xffff;
	int numB;
	numB = (int)(destB - aabbDataB);
	hkPadSpu<int> numPairsSkipped(0);
	return Sweep::collidePadding2(aabbDataA, numA, aabbDataB, numB, (Sweep::KeyPair*)currentPair, capacity, numPairsSkipped);
}
}   // namespace f4m_1419190e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419192d0
namespace f4m_1419192d0 {
struct __declspec(align(16)) hkAabb16
{
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

template <class Index, class Key, class Aabb>
class hknpHybridAabbTree
{
public:
    struct Node
    {
        Aabb m_aabb;
        Index m_children[2];
        int m_numLeaves;
    };

    class NodeManager
    {
    public:
        Node* newNode(Index& newNodeIdx);
        void reserve(Index size);

    private:
        hkArray<Node, hkContainerHeapAllocator> m_nodes;
        hkArray<Index, hkContainerHeapAllocator> m_freeList;
    };
};

// src: PC_PDB_2019 0x1419192d0
template <>
hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node*
hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::NodeManager::newNode(unsigned int& newNodeIdx)
{
    if (m_freeList.getSize() == 0)
        reserve(m_nodes.getSize() + 128);

    newNodeIdx = m_freeList[m_freeList.getSize() - 1];
    m_freeList.popBack();
    return &m_nodes[newNodeIdx];
}
}   // namespace f4m_1419192d0

// @f4 0x141919340
namespace f4m_141919340 {
// FUN_141919340: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_141919340(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_141919340(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_141919340(const uint64_t& t);
}   // namespace f4m_141919340

// @f4 0x1419193a0
namespace f4m_1419193a0 {
// addr: 0x1418a60a0
// src: reasoned from Havok hkArray pushBack of a 32-byte element

struct Entry_1418a60a0
{
    __m128 unk00;   
    __m128 unk10;   
};

struct EntryArray_1418a60a0
{
    Entry_1418a60a0* data;   
    int32_t size;            
    uint32_t capacity;       
};

extern uint8_t DAT_14382a4d0[];
void FUN_1414d7200(void*, void*, int);

void FUN_1419193a0(EntryArray_1418a60a0* array, const Entry_1418a60a0* entry)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 0x20);

    Entry_1418a60a0* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
    }

    ++array->size;
}
}   // namespace f4m_1419193a0

// @f4 0x141919400
namespace f4m_141919400 {
struct __declspec(align(16)) hkAabb16
{
    hkUint16 m_min[4];
    hkUint16 m_max[4];
};

template <typename TKey, typename TValue, typename TAabb>
class hknpHybridAabbTree
{
public:
    struct Node
    {
        TAabb m_aabb;
        TValue m_data[4];
    };

    class NodeManager
    {
    public:
        unsigned int pushBack(Node& node);
        void reserve(unsigned int newCapacity);

    private:
        hkArray<Node, hkContainerHeapAllocator> m_nodes;
        hkArray<unsigned int, hkContainerHeapAllocator> m_freeList;
    };
};

// src: PC_PDB_2019 0x141919400
template <>
unsigned int hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::NodeManager::pushBack(Node& node)
{
    if (m_freeList.isEmpty())
    {
        reserve(m_nodes.getSize() + 128);
    }

    unsigned int myIdx = m_freeList.back();
    m_freeList.popBack();
    m_nodes[myIdx] = node;
    return myIdx;
}
}   // namespace f4m_141919400
