// src/f4staging/f4blk_141f30000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include <cstdint>

// @f4 0x141f33040
namespace f4m_141f33040 {
struct HashSlot_141f32fa0;
struct HashTable_141f32fa0;

struct HashSlot_141f33040
{
    uint32_t value;
};

struct HashTable_141f33040
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_141f32fa0*,void*,HashTable_141f32fa0*,int,int);

HashSlot_141f33040* FUN_141f33040(HashTable_141f33040* table, HashSlot_141f33040* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141f32fa0*)slot, key, (HashTable_141f32fa0*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141f33040

// @f4 0x141f33090
namespace f4m_141f33090 {
struct HashSlot_141f32fa0;
struct HashTable_141f32fa0;

struct HashSlot_141f33090
{
    uint32_t value;
};

struct HashTable_141f33090
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_141f32fa0*,void*,HashTable_141f32fa0*,int,int);

HashSlot_141f33090* FUN_141f33090(HashTable_141f33090* table, HashSlot_141f33090* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141f32fa0*)slot, key, (HashTable_141f32fa0*)table, capacity, 0x1C);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141f33090

// @f4 0x141f330e0
namespace f4m_141f330e0 {
// src: placeholder name FUN_141f330e0 (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkArrayStub_141f330e0 {
    void *data; int size; int capacityAndFlags;
    hkResult FUN_141f330e0(hkMemoryAllocator &allocator, int numElem);
};
hkResult hkArrayStub_141f330e0::FUN_141f330e0(hkMemoryAllocator &allocator, int numElem)
{
    if ((capacityAndFlags & 0x3fffffff) < numElem)
        return hkArrayUtil::_reserve(allocator, this, numElem, 8);
    return hkResult(0);
}
}   // namespace f4m_141f330e0

// @f4 0x141f33130
namespace f4m_141f33130 {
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
    // src: PC_PDB_2019 0x141f33130
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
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

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

class hkcdPlanarSolid
{
public:
    struct NodeIdDiscriminant;
};

typedef hkHandle<unsigned int, 0xFFFFFFFF, hkcdPlanarSolid::NodeIdDiscriminant> NodeId;

template void hkArrayBase<NodeId>::_setSize(hkMemoryAllocator& alloc, int n, NodeId const& fill);
}   // namespace f4m_141f33130

// @f4 0x141f331c0
namespace f4m_141f331c0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141f331c0 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f331c0
template <>
void hkArrayBase<Elem_141f331c0>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141f331c0)));
    }
    m_size = n;
}
}   // namespace f4m_141f331c0

// @f4 0x141f33240
namespace f4m_141f33240 {
template <class T, T N, class D>
struct hkHandle
{
    T m_value;
};

struct hkcdPlanarSolid
{
    struct ArrayIdDiscriminant {};
    struct ArraySlot
    {
        void* m_value;
    };
    struct ArrayMgr;
};

template <class T>
struct hkDefaultFreeListArrayOperations {};

template <class T, class Handle, int N, class Ops>
struct hkFreeListArray
{
    void grow(int n);

    int allocate()
    {
        if (m_firstFree < 0)
            grow(N);
        int id = m_firstFree;
        T* slot = &m_elements[id];
        m_firstFree = (int)(intptr_t)slot->m_value;
        *slot = T();
        return id;
    }
    T* m_elements;          // 0x00
    int m_numElements;      // 0x08
    int m_lastFree;         // 0x0c
    int m_firstFree;        // 0x10 (relative offsets inside the array)
};

typedef hkHandle<unsigned int, 0xFFFFFFFFu, hkcdPlanarSolid::ArrayIdDiscriminant> ArrayId;

struct hkcdPlanarSolid::ArrayMgr
{
    ArrayId allocArraySlot();

    char pad[0xd90];
    hkFreeListArray<hkcdPlanarSolid::ArraySlot, ArrayId, 128, hkDefaultFreeListArrayOperations<hkcdPlanarSolid::ArraySlot> > m_arrays;
};

// src: PC_PDB_2019 0x141f33240
ArrayId hkcdPlanarSolid::ArrayMgr::allocArraySlot()
{
    ArrayId result;
    result.m_value = m_arrays.allocate();
    return result;
}
}   // namespace f4m_141f33240

// @f4 0x141f33290
namespace f4m_141f33290 {
// Allocates storage for one polygon array of a planar solid and copies the polygon ids into it,
// keeping the flag bits of each storage word and marking the last entry as the end of the array.

typedef unsigned int hkUint32;

struct hkContainerHeapAllocator;

template <typename T, typename Allocator>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    hkUint32 m_memSizeAndRefCount;
};

class hkcdPlanarGeometryPolygonCollection
{
public:
    struct PolygonIdDiscriminant;
    typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;
};

namespace hkcdPlanarGeometryPrimitives
{
    // src: RTTI (hkcdPlanarGeometryPrimitives::Collection<28>)
    template <int NBITS>
    class Collection : public hkReferencedObject
    {
    public:
        // src: PC_PDB_2019 0x141f18920
        hkUint32 blockAlloc(hkUint32& blockSize);

        hkArray<hkUint32, hkContainerHeapAllocator> m_storage;  // src: reasoned name
        hkUint32 m_primaryBitmap;                               // src: reasoned name
        hkUint32 m_secondaryBitmaps[NBITS - 2];                 // src: reasoned name
        hkUint32 m_freeBlocks[NBITS - 2][32];                   // src: reasoned name
    };
}

namespace hkcdPlanarSolid
{
    struct ArrayIdDiscriminant;
    typedef hkHandle<hkUint32, 0xFFFFFFFF, ArrayIdDiscriminant> ArrayId;

    // src: reasoned name
    struct ArraySlot
    {
        hkUint32 m_offset;  // src: reasoned name
        int m_size;         // src: reasoned name
    };

    // src: RTTI (hkcdPlanarSolid::ArrayMgr)
    struct ArrayMgr : public hkcdPlanarGeometryPrimitives::Collection<28>
    {
        void allocArrayStorage(ArrayId arrayId, const hkArray<hkcdPlanarGeometryPolygonCollection::PolygonId, hkContainerHeapAllocator>& polygonIds);

        hkArray<ArraySlot, hkContainerHeapAllocator> m_arrays;  // src: reasoned name
        int m_firstFreeArray;                                  // src: reasoned name
    };

    // src: PC_PDB_2019 0x141f33290
    void ArrayMgr::allocArrayStorage(ArrayId arrayId, const hkArray<hkcdPlanarGeometryPolygonCollection::PolygonId, hkContainerHeapAllocator>& polygonIds)
    {
        const int numPolygons = polygonIds.m_size;
        const hkcdPlanarGeometryPolygonCollection::PolygonId* srcIds = polygonIds.m_data;
        ArraySlot& slot = m_arrays.m_data[(int)arrayId.m_value];

        hkUint32 blockSize = (hkUint32)numPolygons < 4 ? 4 : (hkUint32)numPolygons;
        slot.m_offset = blockAlloc(blockSize);
        slot.m_size = numPolygons;

        hkUint32* dstIds = &m_storage.m_data[(int)slot.m_offset];
        for (int k = numPolygons - 1; k >= 0; k--)
        {
            dstIds[k] = (dstIds[k] & 0xE0000000) | (srcIds[k].m_value & 0x1FFFFFFF);
        }
        dstIds[numPolygons - 1] |= 0x20000000;
    }
}
}   // namespace f4m_141f33290

// @f4 0x141f33340
namespace f4m_141f33340 {
// Allocates storage for one polygon array of a planar solid and copies the given polygon ids into it,
// keeping the flag bits of each storage word and marking the last entry as the end of the array.

typedef unsigned int hkUint32;

struct hkContainerHeapAllocator;

template <typename T, typename Allocator>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    hkUint32 m_memSizeAndRefCount;
};

class hkcdPlanarGeometryPolygonCollection
{
public:
    struct PolygonIdDiscriminant;
    typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;
};

namespace hkcdPlanarGeometryPrimitives
{
    // src: RTTI (hkcdPlanarGeometryPrimitives::Collection<28>)
    template <int NBITS>
    class Collection : public hkReferencedObject
    {
    public:
        // src: PC_PDB_2019 0x141f18920
        hkUint32 blockAlloc(hkUint32& blockSize);

        hkArray<hkUint32, hkContainerHeapAllocator> m_storage;  // src: reasoned name
        hkUint32 m_primaryBitmap;                               // src: reasoned name
        hkUint32 m_secondaryBitmaps[NBITS - 2];                 // src: reasoned name
        hkUint32 m_freeBlocks[NBITS - 2][32];                   // src: reasoned name
    };
}

namespace hkcdPlanarSolid
{
    struct ArrayIdDiscriminant;
    typedef hkHandle<hkUint32, 0xFFFFFFFF, ArrayIdDiscriminant> ArrayId;

    // src: reasoned name
    struct ArraySlot
    {
        hkUint32 m_offset;  // src: reasoned name
        int m_size;         // src: reasoned name
    };

    // src: RTTI (hkcdPlanarSolid::ArrayMgr)
    struct ArrayMgr : public hkcdPlanarGeometryPrimitives::Collection<28>
    {
        void allocArrayStorage(ArrayId arrayId, const hkcdPlanarGeometryPolygonCollection::PolygonId* __restrict polygonIds, int numPolygons);

        hkArray<ArraySlot, hkContainerHeapAllocator> m_arrays;  // src: reasoned name
        int m_firstFreeArray;                                  // src: reasoned name
    };

    // src: PC_PDB_2019 0x141f33340
    void ArrayMgr::allocArrayStorage(ArrayId arrayId, const hkcdPlanarGeometryPolygonCollection::PolygonId* __restrict polygonIds, int numPolygons)
    {
        ArraySlot& slot = m_arrays.m_data[(int)arrayId.m_value];

        hkUint32 blockSize = (hkUint32)numPolygons < 4 ? 4 : (hkUint32)numPolygons;
        slot.m_offset = blockAlloc(blockSize);
        slot.m_size = numPolygons;

        hkUint32* dstIds = &m_storage.m_data[(int)slot.m_offset];
        for (int k = numPolygons - 1; k >= 0; k--)
        {
            dstIds[k] = (dstIds[k] & 0xE0000000) | (polygonIds[k].m_value & 0x1FFFFFFF);
        }
        dstIds[numPolygons - 1] |= 0x20000000;
    }
}
}   // namespace f4m_141f33340

// @f4 0x141f333f0
namespace f4m_141f333f0 {
class hkcdPlanarSolid {
public:
    struct ArrayIdDiscriminant;
    struct ArraySlot {
        union {
            int m_nextFree;
            unsigned m_planeId;
        };
        unsigned m_nodeId;
    };
};

template <class T>
struct hkDefaultFreeListArrayOperations;

template <class T, class Handle, int GrowSize, class Operations>
class hkFreeListArray {
public:
    Handle allocate();
    void grow(int count);

private:
    hkArray<T, hkContainerHeapAllocator> m_elements;
    int m_firstFree;
};

typedef hkHandle<unsigned, 0xffffffffu, hkcdPlanarSolid::ArrayIdDiscriminant> ArrayId;
typedef hkFreeListArray<hkcdPlanarSolid::ArraySlot, ArrayId, 128,
    hkDefaultFreeListArrayOperations<hkcdPlanarSolid::ArraySlot> > PlanarFreeList;

// src: PC_PDB_2019 0x141f333f0
template <>
ArrayId PlanarFreeList::allocate()
{
    if (m_firstFree < 0)
        grow(128);
    const int next = m_elements[m_firstFree].m_nextFree;
    const int index = m_firstFree;
    m_firstFree = next;
    return ArrayId(index);
}
}   // namespace f4m_141f333f0

// @f4 0x141f33430
namespace f4m_141f33430 {
class hkcdPlanarSolid {
public:
    struct NodeIdDiscriminant;
    typedef hkHandle<unsigned int, 4294967295u, NodeIdDiscriminant> NodeId;

    struct Node {
        Node() : m_planeId(0xffffffffu), m_typeAndFlags(15) {}

        unsigned int m_planeId;
        unsigned int m_left;
        unsigned int m_right;
        NodeId m_nextFreeNodeId;
        unsigned int m_parent;
        unsigned int m_material;
        unsigned int m_typeAndFlags;
    };

    struct NodeStorage : public hkReferencedObject {
        NodeId allocate();

        hkArray<Node> m_storage;
        NodeId m_firstFreeNodeId;
    };
};

// src: PC_PDB_2019 0x141f33430
hkcdPlanarSolid::NodeId hkcdPlanarSolid::NodeStorage::allocate() {
    if (m_firstFreeNodeId.isValid()) {
        const NodeId freeId = m_firstFreeNodeId;
        m_firstFreeNodeId = m_storage[m_firstFreeNodeId.value()].m_nextFreeNodeId;
        m_storage[freeId.value()].m_nextFreeNodeId = NodeId(0xffffffffu);
        return freeId;
    }
    Node& node = m_storage.expandOne();
    node.m_nextFreeNodeId = NodeId(0xffffffffu);
    return NodeId(m_storage.getSize() - 1);
}
}   // namespace f4m_141f33430

// @f4 0x141f335f0
namespace f4m_141f335f0 {
// src: PC_PDB_2019 0x141f335f0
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

struct CellLike_141f335f0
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

// src: PC_PDB_2019 0x141f335f0
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<CellLike_141f335f0>;
}   // namespace f4m_141f335f0

// @f4 0x141f336b0
namespace f4m_141f336b0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f336b0)

struct hkMemoryAllocator_141f336b0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141f336b0 {
    uint32_t f;
};

template <typename T>
struct hkArray_141f336b0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f336b0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f336b0<Elem_141f336b0>;
}   // namespace f4m_141f336b0

// @f4 0x141f33710
namespace f4m_141f33710 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141f33710)

struct hkMemoryAllocator_141f33710 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141f33710 {
    uint32_t f[5];
};

template <typename T>
struct hkArray_141f33710 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141f33710() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f33710*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f33710<Elem_141f33710>;
}   // namespace f4m_141f33710

// @f4 0x141f33770
namespace f4m_141f33770 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f33770)

struct hkMemoryAllocator_141f33770 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141f33770 {
    uint64_t f;
};

template <typename T>
struct hkArray_141f33770 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f33770*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f33770<Elem_141f33770>;
}   // namespace f4m_141f33770

// @f4 0x141f337d0
namespace f4m_141f337d0 {
// src: PC_PDB_2019 0x141572400 (twin 0x141f337d0)

extern "C" void* DAT_14382a4d0;

struct hkMemoryAllocator_141f337d0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr_141f337d0 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    

    ~InnerArr_141f337d0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f337d0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray_141f337d0 {
    InnerArr_141f337d0* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141f337d0();
};

hkArray_141f337d0::~hkArray_141f337d0() {
    InnerArr_141f337d0* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr_141f337d0();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator_141f337d0*>(&DAT_14382a4d0)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr_141f337d0)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141f337d0

// @f4 0x141f33890
namespace f4m_141f33890 {
// src: PC_PDB_2019 0x141f33890
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;
class hkArrayUtil { public: static void _reduce(hkMemoryAllocator& a, void* arr, int elemSize, char* defaultVal, int n); };
struct Node { char b[0x1c]; };
struct hkcdPlanarSolid {
  struct NodeStorage {
    virtual void v0();
    int refInfo[2];
    struct Arr { Node* m_data; int m_size; int m_capAndFlags; } m_storage;
    unsigned int m_firstFreeNodeId;
    void compact();
  };
};
void hkcdPlanarSolid::NodeStorage::compact()
{
  NodeStorage::Arr* a = &m_storage;
  if (a->m_size < (a->m_capAndFlags & 0x3fffffff))
    hkArrayUtil::_reduce(DAT_14382a4d0, a, 0x1c, 0, a->m_size);
  m_firstFreeNodeId = 0xffffffff;
}
}   // namespace f4m_141f33890

// @f4 0x141f338d0
namespace f4m_141f338d0 {
// Havok 2014.1 hkcdPlanarEntity, hkcdPlanarSolid, only what this function uses.
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;

class hkcdPlanarEntity : public hkReferencedObject
{
	public:

		hkcdPlanarEntityDebugger* m_debugger;
};

class hkcdPlanarSolid : public hkcdPlanarEntity
{
	public:

		struct NodeIdDiscriminant {};
		typedef hkHandle<hkUint32, 0xFFFFFFFFU, NodeIdDiscriminant> NodeId;
		typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

		enum NodeTypes
		{
			NODE_TYPE_INTERNAL	= 0x0,
			NODE_TYPE_IN		= 0x1,
			NODE_TYPE_OUT		= 0x2,
			NODE_TYPE_UNKNOWN	= 0x3,
			NODE_TYPE_INVALID	= 0x4,
			NODE_TYPE_FREE		= 0xF,
		};

		struct Node
		{
			__forceinline Node()
			:	m_parent(NodeId::invalid())
			,	m_typeAndFlags(NODE_TYPE_FREE)
			{}

			NodeId	m_parent;
			NodeId	m_left;
			NodeId	m_right;
			NodeId	m_nextFreeNodeId;
			PlaneId m_planeId;
			hkUint32 m_data;
			hkUint32 m_typeAndFlags;
		};

		struct NodeStorage : public hkReferencedObject
		{
			__forceinline const Node& getNode(NodeId nodeId) const	{ return m_storage[nodeId.value()]; }
			__forceinline Node& accessNode(NodeId nodeId)			{ return m_storage[nodeId.value()]; }

			__forceinline NodeId allocate()
			{
				// Check if space
				if ( m_firstFreeNodeId.isValid() )
				{
					const NodeId ret	= m_firstFreeNodeId;
					m_firstFreeNodeId	= getNode(m_firstFreeNodeId).m_nextFreeNodeId;
					accessNode(ret).m_nextFreeNodeId = NodeId::invalid();
					return ret;
				}
				else
				{
					m_storage.expandOne().m_nextFreeNodeId = NodeId::invalid();
					return NodeId(m_storage.getSize() - 1);
				}
			}

			hkArray<Node> m_storage;
			NodeId m_firstFreeNodeId;
		};

		__forceinline Node& accessNode(NodeId nodeId) { return m_nodes->accessNode(nodeId); }

		NodeId createInsideNode(NodeId parentId);

		hkRefPtr<NodeStorage> m_nodes;
		hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
		NodeId m_rootNodeId;
};

// src: PC_PDB_2019 0x141f338d0
hkcdPlanarSolid::NodeId hkcdPlanarSolid::createInsideNode(NodeId parentId)
{
	NodeId inNodeId			= m_nodes->allocate();
	Node& nodeIn				= accessNode(inNodeId);
	nodeIn.m_left				= NodeId::invalid();
	nodeIn.m_right				= NodeId::invalid();
	nodeIn.m_typeAndFlags		= NODE_TYPE_IN;
	nodeIn.m_planeId			= PlaneId::invalid();
	nodeIn.m_parent			= parentId;
	nodeIn.m_data				= 0;
	return inNodeId;
}
}   // namespace f4m_141f338d0

// @f4 0x141f339d0
namespace f4m_141f339d0 {
// Havok 2014.1 hkcdPlanarEntity, hkcdPlanarSolid, only what this function uses.
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;

class hkcdPlanarEntity : public hkReferencedObject
{
	public:

		hkcdPlanarEntityDebugger* m_debugger;
};

class hkcdPlanarSolid : public hkcdPlanarEntity
{
	public:

		struct NodeIdDiscriminant {};
		typedef hkHandle<hkUint32, 0xFFFFFFFFU, NodeIdDiscriminant> NodeId;
		typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

		enum NodeTypes
		{
			NODE_TYPE_INTERNAL	= 0x0,
			NODE_TYPE_IN		= 0x1,
			NODE_TYPE_OUT		= 0x2,
			NODE_TYPE_UNKNOWN	= 0x3,
			NODE_TYPE_INVALID	= 0x4,
			NODE_TYPE_FREE		= 0xF,
		};

		struct Node
		{
			__forceinline Node()
			:	m_parent(NodeId::invalid())
			,	m_typeAndFlags(NODE_TYPE_FREE)
			{}

			NodeId	m_parent;
			NodeId	m_left;
			NodeId	m_right;
			NodeId	m_nextFreeNodeId;
			PlaneId m_planeId;
			hkUint32 m_data;
			hkUint32 m_typeAndFlags;
		};

		struct NodeStorage : public hkReferencedObject
		{
			__forceinline const Node& getNode(NodeId nodeId) const	{ return m_storage[nodeId.value()]; }
			__forceinline Node& accessNode(NodeId nodeId)			{ return m_storage[nodeId.value()]; }

			__forceinline NodeId allocate()
			{
				// Check if space
				if ( m_firstFreeNodeId.isValid() )
				{
					const NodeId ret	= m_firstFreeNodeId;
					m_firstFreeNodeId	= getNode(m_firstFreeNodeId).m_nextFreeNodeId;
					accessNode(ret).m_nextFreeNodeId = NodeId::invalid();
					return ret;
				}
				else
				{
					m_storage.expandOne().m_nextFreeNodeId = NodeId::invalid();
					return NodeId(m_storage.getSize() - 1);
				}
			}

			hkArray<Node> m_storage;
			NodeId m_firstFreeNodeId;
		};

		__forceinline Node& accessNode(NodeId nodeId) { return m_nodes->accessNode(nodeId); }

		NodeId createOutsideNode(NodeId parentId);

		hkRefPtr<NodeStorage> m_nodes;
		hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
		NodeId m_rootNodeId;
};

// src: PC_PDB_2019 0x141f339d0
hkcdPlanarSolid::NodeId hkcdPlanarSolid::createOutsideNode(NodeId parentId)
{
	NodeId outNodeId			= m_nodes->allocate();
	Node& nodeOut				= accessNode(outNodeId);
	nodeOut.m_left				= NodeId::invalid();
	nodeOut.m_right				= NodeId::invalid();
	nodeOut.m_typeAndFlags		= NODE_TYPE_OUT;
	nodeOut.m_planeId			= PlaneId::invalid();
	nodeOut.m_parent			= parentId;
	nodeOut.m_data				= 0;
	return outNodeId;
}
}   // namespace f4m_141f339d0

// @f4 0x141f33ad0
namespace f4m_141f33ad0 {
struct hkResult
{
    hkResult() throw() {}
    int m_enum;
};

class hkMemoryAllocator;

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

extern hkMemoryAllocator DAT_14382a4d0;

namespace hkcdBspImpl
{
    struct Job
    {
        uint32_t m_nodeId;
        uint32_t m_arrays[4];
    };
}

template <typename T>
class hkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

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

    T* m_data;              // 0x00
    int m_size;             // 0x08
    int m_capacityAndFlags; // 0x0c
};

struct hkContainerHeapAllocator {};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    T* expandBy(int n);
};

// src: PC_PDB_2019 0x141f33ad0
template <>
hkcdBspImpl::Job* hkArray<hkcdBspImpl::Job, hkContainerHeapAllocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    this->_reserve(DAT_14382a4d0, oldSize + n);
    this->m_size += n;
    return this->m_data + oldSize;
}
}   // namespace f4m_141f33ad0

// @f4 0x141f33b60
namespace f4m_141f33b60 {
class hkcdPlanarSolid
{
public:
    struct NodeIdDiscriminant;
    struct ArrayIdDiscriminant;
};

template <class Storage, Storage InvalidValue, class Discriminant>
struct hkHandle
{
    Storage m_value;
};

class hkcdBspImpl
{
public:
    struct Job
    {
        hkHandle<unsigned int, 0xffffffffu, hkcdPlanarSolid::NodeIdDiscriminant> m_nodeId;
        hkHandle<unsigned int, 0xffffffffu, hkcdPlanarSolid::ArrayIdDiscriminant> m_arrays[4];
    };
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

// src: PC_PDB_2019 0x141f33b60
template <>
hkcdBspImpl::Job& hkArray<hkcdBspImpl::Job, hkContainerHeapAllocator>::expandOne()
{
    const int capacityMask = 0x3fffffff;
    if (m_size == (m_capacityAndFlags & capacityMask))
        hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(hkcdBspImpl::Job));
    return m_data[m_size++];
}
}   // namespace f4m_141f33b60

// @f4 0x141f33bb0
namespace f4m_141f33bb0 {
struct QwordArray_141f3b360;

struct Object_141f33bb0
{
    int32_t unk00;      
    uint8_t unk04[0x14];
    int32_t unk18;      
};

struct EntryArray_141f33bb0
{
    Object_141f33bb0* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t DAT_14382a4d0;
void FUN_1414d7200(void*,QwordArray_141f3b360*,uint32_t);

Object_141f33bb0* FUN_141f33bb0(EntryArray_141f33bb0* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (QwordArray_141f3b360*)array, 0x1c);

    Object_141f33bb0* entry = array->data + array->size;
    if (entry != 0)
    {
        entry->unk00 = -1;
        entry->unk18 = 0xf;
    }

    return array->data + array->size++;
}
}   // namespace f4m_141f33bb0

// @f4 0x141f33c10
namespace f4m_141f33c10 {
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
    // src: PC_PDB_2019 0x141f33c10
    T& expandOne()
    {
        return this->_expandOne(Allocator::get(this));
    }

    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

namespace hkcdPlanarGeometryPrimitives
{
    struct PlaneIdDiscriminant;
}

typedef hkArray<hkHandle<unsigned int, 0x0FFFFFFF, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator> PlaneIdArray;
template PlaneIdArray& hkArray<PlaneIdArray, hkContainerHeapAllocator>::expandOne();
}   // namespace f4m_141f33c10

// @f4 0x141f33c70
namespace f4m_141f33c70 {
namespace hkcdPlanarGeometryPrimitives
{
template <int NumBits>
class Collection : public hkReferencedObject
{
public:
    void blockFree(hkUint32 offset, hkUint32 size);

private:
    hkArray<hkUint32> m_storage;
    hkUint32 m_firstLevelMask;
    hkUint32 m_secondLevelMasks[NumBits - 2];
    hkUint32 m_freeBlockHeads[NumBits - 2][32];
};
}

template <class T>
union hkFreeListArrayElement
{
    T m_value;
    int m_nextFree;
};

template <class T>
struct hkDefaultFreeListArrayOperations;

template <class T, class Handle, int GrowSize, class Operations = hkDefaultFreeListArrayOperations<T>>
class hkFreeListArray
{
public:
    const T& operator[](Handle id) const { return m_elements[static_cast<int>(id.value())].m_value; }

    void release(Handle id)
    {
        m_elements[static_cast<int>(id.value())].m_nextFree = m_firstFree;
        m_firstFree = static_cast<int>(id.value());
    }

private:
    hkArray<hkFreeListArrayElement<T>> m_elements;
    int m_firstFree;
};

class hkcdPlanarSolid
{
public:
    struct ArrayIdDiscriminant;
    typedef hkHandle<hkUint32, 0xffffffffu, ArrayIdDiscriminant> ArrayId;

    struct ArraySlot
    {
        hkUint32 m_offset;
        hkUint32 m_size;
    };

    struct ArrayMgr : hkcdPlanarGeometryPrimitives::Collection<28>
    {
        void freeArray(ArrayId id);

    private:
        hkFreeListArray<ArraySlot, ArrayId, 128> m_arrays;
    };
};

// src: PC_PDB_2019 0x141f33c70
void hkcdPlanarSolid::ArrayMgr::freeArray(ArrayId id)
{
    const ArraySlot& slot = m_arrays[id];
    if (slot.m_offset != 0)
        blockFree(slot.m_offset, slot.m_size);
    m_arrays.release(id);
}
}   // namespace f4m_141f33c70

// @f4 0x141f33da0
namespace f4m_141f33da0 {
// Havok: free-list array of planar-solid array slots; grow() enlarges the storage and threads the new slots onto the free list.

// src: Havok (class name)
struct hkResult {
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;  // src: Havok
};

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;

// src: Havok (class name)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// src: Havok (class name)
class hkArrayUtil {
public:
    // src: PC_PDB_2019 0x1414d7140
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elementSize);
};

// src: Havok (class name)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF  // src: Havok
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void reserveExactly(int n)
    {
        if (getCapacity() < n) {
            hkArrayUtil::_reserve(Allocator::get(), this, n, int(sizeof(T)));
        }
    }

    void expandByUnchecked(int n) { m_size += n; }

    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    explicit hkHandle(int value) : m_value(static_cast<TYPE>(value)) {}
    TYPE value() const { return m_value; }

    TYPE m_value;  // src: Havok
};

// src: Havok (class name)
template <typename T>
struct hkDefaultFreeListArrayOperations {
    // An empty element keeps the index of the next free slot in its first 32 bits.
    static void setEmpty(T& element, uint32_t next) { reinterpret_cast<uint32_t&>(element) = next; }
};

// src: Havok (class name)
class hkcdPlanarSolid {
public:
    // src: Havok (nested type name)
    struct ArrayIdDiscriminant {
    };

    // src: Havok (nested type name)
    struct ArraySlot {
        ArraySlot() {}

        uint32_t unk00;
        uint32_t unk04;
    };
};

// src: Havok (class name)
template <typename ELEMENT, typename INDEX, int GROWTH, typename OPERATIONS>
class hkFreeListArray {
public:
    void grow(int growth);

    hkArray<ELEMENT> m_elements;  // src: Havok
    int m_firstFree;              // src: Havok
};

// src: PC_PDB_2019 0x141f33da0
template <typename ELEMENT, typename INDEX, int GROWTH, typename OPERATIONS>
void hkFreeListArray<ELEMENT, INDEX, GROWTH, OPERATIONS>::grow(int growth)
{
    const int oldCapacity = m_elements.getSize();
    int newCapacity = oldCapacity ? oldCapacity * 2 : 1;
    if (oldCapacity + growth > newCapacity) {
        newCapacity = oldCapacity + growth;
    }
    const int numAdded = newCapacity - oldCapacity;
    m_elements.reserveExactly(newCapacity);
    m_elements.expandByUnchecked(numAdded);

    // Link the new slots into the free list, the last one onto the old head.
    const int lastIndex = newCapacity - 1;
    for (int i = oldCapacity; i <= lastIndex; ++i) {
        ELEMENT* element = &m_elements[INDEX(i).value()];
        const int next = (i < lastIndex) ? i + 1 : m_firstFree;
        new (element) ELEMENT();
        OPERATIONS::setEmpty(*element, next);
    }
    m_firstFree = oldCapacity;
}

template void hkFreeListArray<hkcdPlanarSolid::ArraySlot, hkHandle<uint32_t, 0xFFFFFFFF, hkcdPlanarSolid::ArrayIdDiscriminant>,
                              128, hkDefaultFreeListArrayOperations<hkcdPlanarSolid::ArraySlot> >::grow(int);
}   // namespace f4m_141f33da0

// @f4 0x141f33e90
namespace f4m_141f33e90 {
int FUN_141f33e90(const unsigned* left, const unsigned* right)
{
    return *left < *right;
}
}   // namespace f4m_141f33e90

// @f4 0x141f33ea0
namespace f4m_141f33ea0 {
extern uint32_t DAT_14382a4d0;

void FUN_1414d72a0(void* lock, void* array, uint32_t itemSize, uint32_t frontCount, uint32_t minCount);

struct DynamicArray_141f33ea0
{
    void* data;                      
    uint32_t size;                   
    uint32_t capacityBits;           
};

void FUN_141f33ea0(DynamicArray_141f33ea0* array, uint32_t count, uint32_t append)
{
    uint32_t required;
    if (append != 0)
    {
        required = count + array->size;
    }
    else
    {
        uint32_t value = count - 1 + array->size;
        value |= value >> 16;
        value |= value >> 8;
        value |= value >> 4;
        value |= value >> 2;
        value |= value >> 1;
        required = value + 1;
    }

    if ((int32_t)required < (int32_t)(array->capacityBits & 0x3fffffff))
    {
        FUN_1414d72a0(&DAT_14382a4d0, array, 0x1c, 0, required);
    }
}
}   // namespace f4m_141f33ea0

// @f4 0x141f33f20
namespace f4m_141f33f20 {
struct Out_141f33f20 {
    hkUint32* m_0;
    hkUint32* m_8;
    int m_10;
    int m_14;
    hkUint32 m_18;
    hkUint32 m_1c;
};

void FUN_141f33f20(hkArray<hkUint32>* arr, Out_141f33f20* out) {
    int sz = arr->getSize();
    out->m_18 = (*arr)[sz - 2] & 0x80000000u;
    out->m_1c = (*arr)[sz - 1];
    out->m_14 = (*arr)[sz - 2] & 0x7fffffffu;
    out->m_10 = (*arr)[sz - 3];
    out->m_8 = &(*arr)[sz - out->m_14 - 3];
    out->m_0 = &(*arr)[sz - out->m_14 - out->m_10 - 3];
    arr->setSize(sz - out->m_14 - out->m_10 - 3);
}
}   // namespace f4m_141f33f20

// @f4 0x141f33fe0
namespace f4m_141f33fe0 {
// src: PC_PDB_2019 0x141f33fe0

struct hkResult {
    int m_enum;
    hkResult() {}
};

class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

class hkArrayUtil {
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int reqCapacity, int elementSize);
};

template <typename T>
class hkArray {
public:
    void setSize(int n) {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < n) {
            int cap2 = cap + cap;
            hkArrayUtil::_reserve(DAT_14382a4d0, this, (n < cap2) ? cap2 : n, sizeof(T));
        }
        m_size = n;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdBspImpl {

struct StackEntry {
    const int* m_p00;   // +0x00
    const int* m_p08;   // +0x08
    int m_num0;         // +0x10
    int m_num1;         // +0x14
    int m_flag;         // +0x18
    int m_nodeId;       // +0x1c
};

class Stack {
public:
    hkArray<int> m_storage;

    void push(const StackEntry& entryIn);
};

// src: PC_PDB_2019 0x141f33fe0
void Stack::push(const StackEntry& entryIn)
{
    int total = m_storage.m_size + entryIn.m_num0 + entryIn.m_num1 + 3;
    m_storage.setSize(total);

    int n0 = entryIn.m_num0;
    const int* src0 = entryIn.m_p00;
    int* dst0 = &m_storage.m_data[total - n0 - entryIn.m_num1 - 3];
    for (int i = 0; i < n0; ++i) {
        *dst0++ = *src0++;
    }

    int n1 = entryIn.m_num1;
    const int* src1 = entryIn.m_p08;
    int* dst1 = &m_storage.m_data[total - n1 - 3];
    for (int i = 0; i < n1; ++i) {
        *dst1++ = *src1++;
    }

    m_storage.m_data[total - 3] = entryIn.m_num0;
    m_storage.m_data[total - 2] = (entryIn.m_flag ? 0x80000000 : 0) | entryIn.m_num1;
    m_storage.m_data[total - 1] = entryIn.m_nodeId;
}

} // namespace hkcdBspImpl
}   // namespace f4m_141f33fe0
