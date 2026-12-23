// src/f4staging/f4blk_141540000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x141541500
namespace f4m_141541500 {
// Stand-in for the object whose 16-bit field at +0x20 is consulted here.
struct TargetObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint16_t unk20;
};

void FUN_14153f0d0(TargetObject* self, int* out, uint32_t field, bool flag,
                   uint32_t arg4, uint32_t arg5);
void FUN_14153cab0(TargetObject* self);

// FUN_141541500
int* FUN_141541500(TargetObject* self, int* result, uint32_t flags,
                   uint32_t arg4, uint32_t arg5)
{
    int out;
    FUN_14153f0d0(self, &out, self->unk20, (uint8_t)flags & 1, arg4, arg5);
    if (out != 0) {
        *result = 1;
    } else {
        if ((uint8_t)flags & 2)
            FUN_14153cab0(self);
        *result = 0;
    }
    return result;
}
}   // namespace f4m_141541500

// @f4 0x141541590
namespace f4m_141541590 {
// A dynamic array of 32-byte records: block pointer at +0x0, size at +0x8, a capacity word
// at +0xC whose two high bits are flags (0x80000000 marks the array as holding no block),
// and a short tail field at +0x10.
struct Container {
    void* elements;         // +0x00
    unsigned int size;      // +0x08
    int capacity;           // +0x0C
    unsigned short field10; // +0x10
};

// The global memory manager, laid out as the game stores it until the shared headers define
// its class: the first field points to the dispatch table, whose fifth entry releases a block.
struct MemManager;
struct MemManagerVtbl {
    void (*slot0)(MemManager*);
    void (*slot1)(MemManager*);
    void (*slot2)(MemManager*);
    void (*slot3)(MemManager*);
    void (*Free)(MemManager* self, void* block, unsigned int byteSize); // vtable +0x20
};
struct MemManager {
    MemManagerVtbl* vfptr;
};
extern MemManager DAT_14382a4d0;

// Empties the array: releases the record block when the capacity word says one was
// allocated, then resets the array to the empty state.
void FUN_141541590(Container* a1) {
    a1->size = 0;
    if (a1->capacity >= 0) {
        DAT_14382a4d0.vfptr->Free(&DAT_14382a4d0, a1->elements, (a1->capacity & 0x3FFFFFFF) * 32);
    }
    a1->elements = 0;
    a1->capacity = (int)0x80000000;
    a1->field10 = 0;
}
}   // namespace f4m_141541590

// @f4 0x141541610
namespace f4m_141541610 {
// Source: disassembly of 0x141541610 (and of its same-unit callee 0x14153d9d0) + pdb_class hkcdDynamicTree Tree/DynamicStorage/Codec32 layouts; hkPlanarPrelude.h

// Layouts: PC_PDB_2019 class records for hkcdDynamicTree (Tree, DynamicStorage, Codec32); hkAabb from the shared header
namespace hkcdDynamicTree
{
	struct Codec32
	{
		typedef hkUint16 Index;

		__forceinline Index getParent() const { return (Index)m_aabb.m_min.getInt16W(); }
		__forceinline void setParent(Index i) { m_aabb.m_min.setInt24W(i); }
		__forceinline Index getChild(int i) const { return (reinterpret_cast<const Index*>(&m_aabb.m_max))[6 + i]; }
		__forceinline void setChild(int i, Index c) { (reinterpret_cast<Index*>(&m_aabb.m_max))[6 + i] = c; }
		__forceinline Index getNext() const { return *reinterpret_cast<const Index*>(this); }
		__forceinline void setNext(Index i) { *reinterpret_cast<Index*>(this) = i; }
		__forceinline void getAabb(hkAabb& aabbOut) const { aabbOut.m_max.setXYZ_0(m_aabb.m_max); aabbOut.m_min = m_aabb.m_min; }
		__forceinline void setAabb(const hkAabb& aabb) { m_aabb.m_min.setXYZ(aabb.m_min); m_aabb.m_max.setXYZ(aabb.m_max); }

		hkAabb m_aabb;
	};

	struct AnisotropicMetric
	{
	};

	template <int N, typename METRIC, typename CODEC>
	struct DynamicStorage : public METRIC
	{
		typedef CODEC Node;
		typedef typename CODEC::Index Index;

		__forceinline Node& getNode(Index i) { return m_nodes[i]; }
		__forceinline const Node& getNode(Index i) const { return m_nodes[i]; }
		__forceinline Index getIndex(const Node& n) const { return (Index)(&n - m_nodes.begin()); }
		__forceinline void releaseNode(Index i) { getNode(i).setNext(m_firstFree); m_firstFree = i; }

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		hkUint16 m_firstFree;
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : public DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStorage16 : public DefaultDynamicStorage<Codec32>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;
		typedef typename STORAGE::Index Index;

	protected:
		Index internalRemove(Index leafIndex);

	public:
		void remove(Index leafIndex);

		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Index m_root;
	};

	// @f4-second-body 0x14153d9d0
	template <typename STORAGE>
	__forceinline typename Tree<STORAGE>::Index Tree<STORAGE>::internalRemove(Index leafIndex)
	{
		hkAabb aabb; getNode(leafIndex).getAabb(aabb);
		if (leafIndex != m_root)
		{
			Node& leaf = getNode(leafIndex);
			Node& parent = getNode(leaf.getParent());
			Node& sibling = getNode(parent.getChild(1 - (parent.getChild(1) == leafIndex)));
			if (parent.getParent())
			{
				sibling.setParent(parent.getParent());
				Index grand = parent.getParent();
				getNode(grand).setChild(getNode(grand).getChild(1) == leaf.getParent(), getIndex(sibling));
				releaseNode(leaf.getParent());
				Node* node = &getNode(sibling.getParent());
				do
				{
					Index next = node->getParent();
					Index idx = getIndex(*node);
					Node& current = getNode(idx);
					hkAabb a, b, merged;
					getNode(current.getChild(0)).getAabb(a);
					getNode(current.getChild(1)).getAabb(b);
					merged.setUnion(a, b);
					current.setAabb(merged);
					hkVector4Comparison maxComp = aabb.m_max.lessEqual(merged.m_max);
					hkVector4Comparison minComp = merged.m_min.lessEqual(aabb.m_min);
					hkVector4Comparison both; both.setAnd(minComp, maxComp);
					if (both.allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
					{
						return idx;
					}
					node = next ? &getNode(next) : 0;
				} while (node);
			}
			else
			{
				releaseNode(m_root);
				m_root = getIndex(sibling);
				sibling.setParent(0);
			}
		}
		else
		{
			m_root = 0;
		}
		return m_root;
	}

	// src: PC_PDB_2019 0x141541610
	template <>
	void Tree<DynamicStorage16>::remove(hkUint16 leafIndex)
	{
		internalRemove(leafIndex);
		releaseNode(leafIndex);
		m_numLeaves--;
	}
}
}   // namespace f4m_141541610

// @f4 0x141541870
namespace f4m_141541870 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7140(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* FUN_141541870(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, DAT_14382a4d0, self, (numElem < cap2) ? cap2 : numElem, 0x20);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141541870

// @f4 0x1415418d0
namespace f4m_1415418d0 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7140(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* FUN_1415418d0(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, DAT_14382a4d0, self, (numElem < cap2) ? cap2 : numElem, 0x18);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1415418d0

// @f4 0x141541930
namespace f4m_141541930 {
extern "C" void FUN_1414d7140(void* self, const float* value, void* param_r8, uint32_t param_r9d, uint32_t param_stack);
extern "C" float DAT_14382a4d0;

struct FUN_141541930_Struct {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" void* FUN_141541930(FUN_141541930_Struct* self, void* out, int32_t count)
{
    int32_t value = (int32_t)(self->unk0c & 0x3FFFFFFF);
    if (value < count) {
        FUN_1414d7140(out, &DAT_14382a4d0, self, (uint32_t)count, 0x20);
        return out;
    }
    *(uint32_t*)out = 0;
    return out;
}
}   // namespace f4m_141541930

// @f4 0x141541980
namespace f4m_141541980 {
void FUN_1415419a0(void* object, void* result, int count);

// src: reasoned; FUN_1415419a0 with the count doubled, returning the result pointer. Name unknown.
void* FUN_141541980(void* object, void* result, int count)
{
    FUN_1415419a0(object, result, count * 2);
    return result;
}
}   // namespace f4m_141541980

// @f4 0x1415419a0
namespace f4m_1415419a0 {
void FUN_1416550c0(void* destination, int value, int byteCount); // src: reasoned hkMemUtil::memSet

namespace hkcdDynamicTree
{
    struct AnisotropicMetric;

    struct __declspec(align(16)) Codec32
    {
        typedef hkUint16 Index;
        union {
            Index m_nextFreeNode;
            float m_min[4];
        };
        float m_max[4];
    };

    template <class Codec>
    class NodeArray : public hkArray<Codec, hkContainerHeapAllocator>
    {
    public:
        __forceinline void expandAndClear(int count)
        {
            const int oldSize = this->m_size;
            const int requestedSize = this->m_size + count;
            const int capacity = this->getCapacity();
            if (capacity < requestedSize) {
                const int doubledCapacity = capacity * 2;
                const int newCapacity = requestedSize < doubledCapacity ? doubledCapacity : requestedSize;
                hkArrayUtil::_reserve(hkContainerHeapAllocator::s_alloc, this, newCapacity, sizeof(Codec));
            }
            this->m_size += count;
            FUN_1416550c0(this->m_data + oldSize, 0, (this->m_size - oldSize) * sizeof(Codec));
        }
    };

    template <int Mode, class Metric, class Codec>
    class DynamicStorage
    {
    public:
        hkResult reserveNodes(int additionalNodes);

    private:
        NodeArray<Codec> m_nodes;
        typename Codec::Index m_firstFreeNode;
    };

    // src: PC_PDB_2019
    template <>
    hkResult DynamicStorage<0, AnisotropicMetric, Codec32>::reserveNodes(int additionalNodes)
    {
        if (additionalNodes) {
            const int firstNewNode = hkMath::max2(1, m_nodes.getSize());
            if (m_nodes.reserve(additionalNodes + 1 + m_nodes.getSize()) != HK_SUCCESS) {
                return HK_FAILURE;
            }

            m_nodes.expandAndClear(m_nodes.getCapacity() - m_nodes.getSize());

            const int lastNewNode = m_nodes.getSize() - 1;
            for (int node = firstNewNode; node <= lastNewNode; ++node) {
                m_nodes[node].m_nextFreeNode = node < lastNewNode ? static_cast<Codec32::Index>(node + 1) : m_firstFreeNode;
            }
            m_firstFreeNode = static_cast<Codec32::Index>(firstNewNode);
        }
        return HK_SUCCESS;
    }
}
}   // namespace f4m_1415419a0

// @f4 0x141541b10
namespace f4m_141541b10 {
// FUN_141541b10: calls virtual function 2 of the object held at +0x48.
// src: reasoned (name unknown)
class Inner_141541b10 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();  // 10
};

struct Object_141541b10 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    Inner_141541b10* inner;  // 48

    void FUN_141541b10();
};

void Object_141541b10::FUN_141541b10()
{
    inner->Unk02();
}
}   // namespace f4m_141541b10

// @f4 0x141541b20
namespace f4m_141541b20 {
struct hkVector4f
{
    __m128 v;

    void setXYZ(const hkVector4f& value)
    {
        __m128 hi = _mm_unpackhi_ps(value.v, v);
        v = _mm_shuffle_ps(value.v, hi, 0xc4);
    }
};

struct hkAabb
{
    hkVector4f m_min;
    hkVector4f m_max;
};

struct Codec32
{
    hkAabb m_aabb;
    void FUN_141541b20(const hkAabb& aabb);
};

void Codec32::FUN_141541b20(const hkAabb& aabb)
{
    m_aabb.m_min.setXYZ(aabb.m_min);
    m_aabb.m_max.setXYZ(aabb.m_max);
}
}   // namespace f4m_141541b20

// @f4 0x141541b50
namespace f4m_141541b50 {
// src: reasoned - writes an indexed 16-bit slot after fourteen leading slots.
void SetIndexedWord(unsigned short* values, int index, unsigned short value)
{
    values[static_cast<__int64>(index) + 14] = value;
}
}   // namespace f4m_141541b50

// @f4 0x141541b60
namespace f4m_141541b60 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct Node
{
    __m128 unknown000;
    __m128 unknown010;
};

struct NodeContext
{
    __m128 unknown000;
    __m128 unknown010;
    const Node* node;
    uint16_t slot;
};

struct Tree
{
    const Node* nodes;
};

void FUN_141541b60(const Tree* tree, const uint16_t& slot, NodeContext& context, bool)
{
    context.slot = slot;
    context.node = &tree->nodes[slot];
    context.unknown010 = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(context.node->unknown010), 4), 4));
    context.unknown000 = context.node->unknown000;
}
}   // namespace f4m_141541b60

// @f4 0x141541ba0
namespace f4m_141541ba0 {
struct Object;

struct Object
{
	char pad00[0x3c];
	unsigned int u3c;
};



void FUN_141541ba0(Object* apThis, unsigned int auiArg1)
{
	apThis->u3c = (unsigned int)auiArg1 | 0x3f000000;
}
}   // namespace f4m_141541ba0

// @f4 0x141541bb0
namespace f4m_141541bb0 {
// src: reasoned layout: a packed 32-bit value at +0xc
struct Packed_141541bb0 {
    void* unk00;          // 00
    unsigned int unk08;   // 08
    unsigned int packed;  // 0c
};

// src: reasoned; stores the 16-bit value with 0x3f000000 in the upper bits. Name unknown.
void FUN_141541bb0(Packed_141541bb0* object, unsigned short value)
{
    object->packed = value | 0x3f000000;
}
}   // namespace f4m_141541bb0

// @f4 0x141541bc0
namespace f4m_141541bc0 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, filling new ones with a copy of fill.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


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
    // src: PC_PDB_2019 0x141541bc0
    void setSize(int n, const T& fill)
    {
        this->_setSize(Allocator::get(this), n, fill);
    }
};

template void hkArray<unsigned short, hkContainerHeapAllocator>::setSize(int n, unsigned short const& fill);
}   // namespace f4m_141541bc0

// @f4 0x141541d60
namespace f4m_141541d60 {
struct Data
{
    uint64_t unknown000;
    uint32_t unknown008;
    uint32_t unknown00c;
};

void FUN_141541d60(Data* firstObject, Data* secondObject)
{
    uint64_t savedQwordFromSecond = secondObject->unknown000;
    uint64_t savedQwordFromFirst = firstObject->unknown000;
    firstObject->unknown000 = savedQwordFromSecond;
    secondObject->unknown000 = savedQwordFromFirst;

    uint32_t savedDword8FromSecond = secondObject->unknown008;
    uint32_t savedDword8FromFirst = firstObject->unknown008;
    firstObject->unknown008 = savedDword8FromSecond;
    secondObject->unknown008 = savedDword8FromFirst;

    uint32_t savedDwordCFromSecond = secondObject->unknown00c;
    uint32_t savedDwordCFromFirst = firstObject->unknown00c;
    firstObject->unknown00c = savedDwordCFromSecond;
    secondObject->unknown00c = savedDwordCFromFirst;
}
}   // namespace f4m_141541d60

// @f4 0x141541d90
namespace f4m_141541d90 {
struct DataBlockSwap
{
    uint64_t field00;
    uint32_t field08;
    uint32_t field0c;
};

extern "C" void FUN_141541d90(DataBlockSwap* dest, DataBlockSwap* src)
{
    uint64_t src_f00 = src->field00;
    uint64_t dest_f00 = dest->field00;
    dest->field00 = src_f00;
    src->field00 = dest_f00;

    uint32_t src_f08 = src->field08;
    uint32_t dest_f08 = dest->field08;
    dest->field08 = src_f08;
    src->field08 = dest_f08;

    uint32_t src_f0c = src->field0c;
    uint32_t dest_f0c = dest->field0c;
    dest->field0c = src_f0c;
    src->field0c = dest_f0c;
}
}   // namespace f4m_141541d90

// @f4 0x141541dc0
namespace f4m_141541dc0 {
uint64_t FUN_1415419a0(uint64_t, uint64_t, uint64_t);

uint16_t FUN_141541dc0(int64_t *argument1,int *argument2)



{

  uint16_t value1;

  int value2;

  int *value3;

  uint8_t auStackX_8 [8];

  

  if ((short)argument1[2] == 0) {

    value3 = (int *)FUN_1415419a0((uint64_t)(argument1),(uint64_t)(auStackX_8),(uint64_t)(1));

    value2 = *value3;

    *argument2 = value2;

    if (value2 != 0) {

      return 0;

    }

  }

  else {

    *argument2 = 0;

  }

  value1 = *(uint16_t *)(argument1 + 2);

  *(uint16_t *)(argument1 + 2) = *(uint16_t *)((uint64_t)value1 * 0x20 + *argument1);

  return value1;

}
}   // namespace f4m_141541dc0
