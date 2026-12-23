// src/f4staging/f4blk_141600000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x141600b00
namespace f4m_141600b00 {
// src: PC_PDB_2019 0x141600b00
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator DAT_14382a4d0;

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct SlotPair_141600b00
{
	char m_pad[96];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& expandOne();
};

// src: PC_PDB_2019 0x141600b00
template <typename T, typename A>
T& hkArray<T, A>::expandOne()
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArray<SlotPair_141600b00, hkContainerHeapAllocator>;
}   // namespace f4m_141600b00

// @f4 0x141600b50
namespace f4m_141600b50 {
// src: PC_PDB_2019 0x141600b50
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator DAT_14382a4d0;

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct SlotPair_141600b50
{
	char m_pad[96];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& expandOne();
};

// src: PC_PDB_2019 0x141600b50
template <typename T, typename A>
T& hkArray<T, A>::expandOne()
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArray<SlotPair_141600b50, hkContainerHeapAllocator>;
}   // namespace f4m_141600b50

// @f4 0x141600ba0
namespace f4m_141600ba0 {
struct Entry
{
    uint8_t data[0x30];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

extern unsigned char DAT_14382a4d0[];

void FUN_1414d7200(void* source, Array* array, int entrySize);

Entry* FUN_141600ba0(Array* array)
{
    if (array->count == (array->capacity & 0x3fffffff))
        FUN_1414d7200(DAT_14382a4d0, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace f4m_141600ba0

// @f4 0x141600bf0
namespace f4m_141600bf0 {
struct Entry
{
    uint8_t data[0x30];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

extern unsigned char DAT_14382a4d0[];

void FUN_1414d7200(void* source, Array* array, int entrySize);

Entry* FUN_141600bf0(Array* array)
{
    if (array->count == (array->capacity & 0x3fffffff))
        FUN_1414d7200(DAT_14382a4d0, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace f4m_141600bf0

// @f4 0x141600c40
namespace f4m_141600c40 {
// Append an element to a hkArray, growing the storage first when the element count has
// reached the stored capacity. The capacity lives in the low 30 bits of the capacity-and-flags
// word; the element size is handed to the growth helper so it can allocate the right block.
// src: PC_PDB_2019 0x141600c40

class hkMemoryAllocator {
public:
    void* vtbl;
};

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& arAllocator, void* pArray, int iElementSize);
};

extern hkMemoryAllocator DAT_14382a4d0;

class hkContainerHeapAllocator {
public:
    void* vtbl;
};

template<class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct BuildEdge {
    unsigned int m_packed;
    unsigned int m_data;
    unsigned int m_extra;
};

template<class T, class Allocator>
class hkArray : public hkArrayBase<T> {
};

extern "C" void FUN_141600c40(hkArray<BuildEdge, hkContainerHeapAllocator>* pArray, const BuildEdge& arEdge) {
    const int iCapacity = pArray->m_capacityAndFlags & 0x3fffffff;

    if (pArray->m_size == iCapacity) {
        hkArrayUtil::_reserveMore(DAT_14382a4d0, pArray, 12);
    }

    BuildEdge* pDest = &pArray->m_data[pArray->m_size];
    if (pDest) {
        *pDest = arEdge;
    }
    pArray->m_size++;
}
}   // namespace f4m_141600c40

// @f4 0x141600cb0
namespace f4m_141600cb0 {
extern "C" {
extern unsigned char DAT_14382a4d0[];
void FUN_1414d7200(void* alloc, void** data, int elemSize);
}

// Havok vector and bounds types  // src: PDB 1.10.155
struct hkVector4f
{
    __m128 m_quad;
};

struct hkAabb
{
    hkVector4f m_min;
    hkVector4f m_max;
};

struct hkContainerHeapAllocator
{
};

namespace hkcdDynamicTree
{
    struct DynamicStoragePtr
    {
    };

    template <typename T>
    struct Tree
    {
        struct NodeContext
        {
            hkAabb m_aabb;
            const void* m_node;
            unsigned __int64 m_index;
        };
    };
}

template <typename T, typename Allocator>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void pushBack(const T& e);
};

typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext NodeContextT;

// hkArray<NodeContext, hkContainerHeapAllocator>::pushBack  // src: PC_PDB_2019 0x141600cb0
void hkArray<NodeContextT, hkContainerHeapAllocator>::pushBack(const NodeContextT& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (void**)&m_data, 48);

    NodeContextT* slot = &m_data[m_size];
    slot->m_aabb = e.m_aabb;
    slot->m_node = e.m_node;
    slot->m_index = e.m_index;
    ++m_size;
}
}   // namespace f4m_141600cb0

// @f4 0x141600d20
namespace f4m_141600d20 {
struct Object_141600d20 {
    uint64_t unk00;     
    uint64_t unk08;     
    uint64_t unk10;     
};

struct EntryArray_141600d20 {
    Object_141600d20* items;   
    int32_t size;             
    uint32_t sizeAndFlags;    
};

extern uint64_t DAT_14382a4d0;

void FUN_1414d7200(void* lock, EntryArray_141600d20* array, int32_t itemSize);

void FUN_141600d20(EntryArray_141600d20* array, const Object_141600d20* entry)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 0x18);

    Object_141600d20* slot = &array->items[array->size];
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk08 = entry->unk08;
        slot->unk10 = entry->unk10;
    }
    ++array->size;
}
}   // namespace f4m_141600d20

// @f4 0x141600d90
namespace f4m_141600d90 {
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

class hkContainerHeapAllocator;
class hkContainerTempAllocator;

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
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
    void pushBack(const Element& e);
};

// src: PC_PDB_2019 0x141600d90
template <>
void hkArray<hkVector4f, hkContainerHeapAllocator>::pushBack(const hkVector4f& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(hkVector4f));
    _mm_store_ps(reinterpret_cast<float*>(m_data + m_size), e.m_quad);
    ++m_size;
}
}   // namespace f4m_141600d90

// @f4 0x141600ea0
namespace f4m_141600ea0 {
struct hkcdRay;
namespace hkcdSimdTree {
struct TransposedPoint { hkVector4f m_x, m_y, m_z; };
}
struct hkcdFourAabb { hkVector4f m_lx, m_hx, m_ly, m_hy, m_lz, m_hz; };

namespace hkcdSimdTreeUtils {
// src: PC_PDB_2019 0x141600ea0
hkVector4fComparison rayCastFourAabbs(const hkcdRay& ray, const hkcdSimdTree::TransposedPoint& orgT,
    const hkcdSimdTree::TransposedPoint& invDirT, const hkVector4f& fractionsIn,
    const hkcdFourAabb* node, hkVector4f* __restrict fractionsOut)
{
    hkVector4f lx, hx, ly, hy, lz, hz;
    lx.setSub(node->m_lx, orgT.m_x);
    hx.setSub(node->m_hx, orgT.m_x);
    ly.setSub(node->m_ly, orgT.m_y);
    hy.setSub(node->m_hy, orgT.m_y);
    lz.setSub(node->m_lz, orgT.m_z);
    hz.setSub(node->m_hz, orgT.m_z);

    hkVector4f nearXt, farXt, nearYt, farYt, nearZt, farZt;
    nearXt.setMul(lx, invDirT.m_x);
    farXt.setMul(hx, invDirT.m_x);
    nearYt.setMul(ly, invDirT.m_y);
    farYt.setMul(hy, invDirT.m_y);
    nearZt.setMul(lz, invDirT.m_z);
    farZt.setMul(hz, invDirT.m_z);

    hkVector4f nearX, farX, nearY, farY, nearZ, farZ;
    nearX.setMin(nearXt, farXt);
    farX.setMax(nearXt, farXt);
    nearY.setMin(nearYt, farYt);
    farY.setMax(nearYt, farYt);
    nearZ.setMin(nearZt, farZt);
    farZ.setMax(nearZt, farZt);

    hkVector4f nearMax, farMin;
    nearMax.setMax(nearX, nearY);
    farMin.setMin(farX, farY);
    nearMax.setMax(nearMax, nearZ);
    farMin.setMin(farMin, farZ);
    farMin.setMin(farMin, fractionsIn);
    nearMax.setMax(nearMax, hkVector4f::getZero());
    hkVector4fComparison result;
    result.setAnd(nearMax.lessEqual(farMin), node->m_lx.lessEqual(node->m_hx));
    *fractionsOut = nearMax;
    return result;
}
}
}   // namespace f4m_141600ea0
