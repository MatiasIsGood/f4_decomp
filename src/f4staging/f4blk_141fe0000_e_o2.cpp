// src/f4staging/f4blk_141fe0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x141fee0d0
namespace f4m_141fee0d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141fed690(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141fee0d0(void* self, uint32_t flags) {
    FUN_141fed690(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x30);
    }
    return self;
}
}   // namespace f4m_141fee0d0

// @f4 0x141fee120
namespace f4m_141fee120 {
// src: PC_PDB_2019 0x141fee120

struct hkMemoryAllocator_141fee120 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141fee120 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_141fee120(hkArrayBase_141fee120* self, hkMemoryAllocator_141fee120* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_141fee120

// @f4 0x141fee170
namespace f4m_141fee170 {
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

    // Appends n uninitialized elements and returns the first (POD).
    // src: PC_PDB_2019 0x141fee170
    T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdBspBooleanImpl { 
struct StackEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};
} 

template hkcdBspBooleanImpl::StackEntry* hkArrayBase<hkcdBspBooleanImpl::StackEntry>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_141fee170

// @f4 0x141fee1e0
namespace f4m_141fee1e0 {
// src: PC_PDB_2019 0x141fee1e0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

namespace hkcdBspBooleanImpl
{
	struct StackEntry
	{
		char m_pad[24];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141fee1e0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkcdBspBooleanImpl::StackEntry>;
}   // namespace f4m_141fee1e0

// @f4 0x141fee230
namespace f4m_141fee230 {
struct HashSlot_141fe7980;
struct HashTable_141fe7980;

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
void FUN_1414d7140(HashSlot_141fe7980*,void*,HashTable_141fe7980*,int,int);

HashSlot* FUN_141fee230(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141fe7980*)slot, key, (HashTable_141fe7980*)table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141fee230

// @f4 0x141fee2b0
namespace f4m_141fee2b0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141fee2b0)

struct hkMemoryAllocator_141fee2b0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141fee2b0 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_141fee2b0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141fee2b0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141fee2b0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141fee2b0<Elem_141fee2b0>;
}   // namespace f4m_141fee2b0

// @f4 0x141fee310
namespace f4m_141fee310 {
typedef uint8_t hkUint8;
typedef int8_t hkInt8;
typedef uint16_t hkUint16;
typedef int16_t hkInt16;
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }

    T* m_pntr;
};

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    STORAGE m_storage;
};

template<typename BITS, typename STORAGE>
class hkFlags
{
public:
    STORAGE m_storage;
};

class hkBool
{
public:
    char m_bool;
};

template<typename T>
class hkArrayBase
{
public:
    // Element-wise assignment of n objects.
    // src: PC_PDB_2019 0x141fee310
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkcdPlanarGeometry : public hkReferencedObject
{
};

class hkcdPlanarCsgOperand
{
public:
    struct GeomSource
    {
        hkRefPtr<hkcdPlanarGeometry> m_geometry;
        int m_materialOffset;
        int m_numMaterialIds;
        hkUint32 m_flipPolygons;
    };
};

template void hkArrayBase<hkcdPlanarCsgOperand::GeomSource>::copy(hkcdPlanarCsgOperand::GeomSource* dst, const hkcdPlanarCsgOperand::GeomSource* src, int n);
}   // namespace f4m_141fee310

// @f4 0x141fee3e0
namespace f4m_141fee3e0 {
class hkMemoryAllocator {};

struct hkResult {
    int32_t m_enum;
    hkResult() {}
};

struct hkArrayUtil {
    static hkResult __cdecl _reserve(hkMemoryAllocator& a, void* array, int32_t reqElem, int32_t sizeElem);
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    hkStringPtr();
    hkStringPtr(const hkStringPtr& other);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& other);
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject() {}
    virtual void calcContentStatistics(void*, void*) const {}
    virtual void pad2() {}
    virtual void deleteThis() const = 0;

    union RefCountWord {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        volatile long m_word;
    };
    mutable RefCountWord m_refCount;

    __forceinline void addReference() const
    {
        if (m_refCount.m_memSizeAndFlags != 0) {
            long cur, next;
            do {
                cur = m_refCount.m_word;
                next = (((cur + 1) ^ cur) & 0xffff) ^ cur;
            } while (_InterlockedCompareExchange(&m_refCount.m_word, next, cur) != cur);
        }
    }

    __forceinline void removeReference() const
    {
        if (m_refCount.m_memSizeAndFlags != 0) {
            long cur, next;
            do {
                cur = m_refCount.m_word;
                next = (((cur - 1) ^ cur) & 0xffff) ^ cur;
            } while (_InterlockedCompareExchange(&m_refCount.m_word, next, cur) != cur);
            if (static_cast<uint16_t>(next) == 0) {
                deleteThis();
            }
        }
    }
};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;

    __forceinline hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        m_pntr = rp.m_pntr;
    }

    __forceinline ~hkRefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

namespace hkTrait {
template <bool B>
struct TraitBool {};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    static __forceinline void destruct(T* p, int32_t n)
    {
        for (int32_t i = n - 1; i >= 0; --i) {
            p[i].~T();
        }
    }

    static __forceinline void copy(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    static __forceinline void construct(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            new (&dst[i]) T(src[i]);
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<false>);
};

struct hkcdPlanarCsgOperand {
    struct GeomSource {
        hkRefPtr<hkReferencedObject> m_geometry;
        uint32_t m_unk08;
        uint32_t m_unk0c;
        uint32_t m_unk10;
        ~GeomSource();
        GeomSource& operator=(const GeomSource& other);
    };
};

// src: PC_PDB_2019 0x141fee3e0
template <>
hkArrayBase<hkcdPlanarCsgOperand::GeomSource>&
hkArrayBase<hkcdPlanarCsgOperand::GeomSource>::copyFromArray(
    hkMemoryAllocator& a,
    const hkArrayBase<hkcdPlanarCsgOperand::GeomSource>& other,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = other.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(a, this, nextCap, sizeof(hkcdPlanarCsgOperand::GeomSource));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, other.m_data, common);
    construct(m_data + common, other.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace f4m_141fee3e0

// @f4 0x141fee540
namespace f4m_141fee540 {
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

		NodeId createNode(PlaneId splitPlaneId, NodeId leftChild, NodeId rightChild);

		hkRefPtr<NodeStorage> m_nodes;
		hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
		NodeId m_rootNodeId;
};

// src: PC_PDB_2019 0x141fee540
hkcdPlanarSolid::NodeId hkcdPlanarSolid::createNode(PlaneId splitPlaneId, NodeId leftChild, NodeId rightChild)
{
	const NodeId nodeId = m_nodes->allocate();
	Node& node = accessNode(nodeId);

	node.m_planeId		= splitPlaneId;
	node.m_left			= leftChild;
	node.m_right		= rightChild;
	node.m_typeAndFlags	= NODE_TYPE_INTERNAL;
	node.m_data			= 0;
	return nodeId;
}
}   // namespace f4m_141fee540

// @f4 0x141fee660
namespace f4m_141fee660 {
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

    // Appends n uninitialized elements and returns the first (POD). (Havok declares this HK_FORCE_INLINE.)
    __forceinline T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdBspBooleanImpl { 
struct StackEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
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
    // src: PC_PDB_2019 0x141fee660
    T* expandBy(int n)
    {
        return this->_expandBy(Allocator::get(this), n);
    }
};

template hkcdBspBooleanImpl::StackEntry* hkArray<hkcdBspBooleanImpl::StackEntry, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace f4m_141fee660

// @f4 0x141fee6d0
namespace f4m_141fee6d0 {
class hkcdBspBooleanImpl
{
public:
    struct StackEntry
    {
        unsigned int m_nodeIdA;
        unsigned int m_nodeIdB;
        unsigned int m_parentNodeIdA;
        unsigned int m_parentNodeIdB;
        unsigned int m_regionId;
        unsigned int m_flags;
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

// src: PC_PDB_2019 0x141fee6d0
template <>
hkcdBspBooleanImpl::StackEntry& hkArray<hkcdBspBooleanImpl::StackEntry, hkContainerHeapAllocator>::expandOne()
{
    const int capacityMask = 0x3fffffff;
    if (m_size == (m_capacityAndFlags & capacityMask))
        hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(hkcdBspBooleanImpl::StackEntry));
    return m_data[m_size++];
}
}   // namespace f4m_141fee6d0

// @f4 0x141fee770
namespace f4m_141fee770 {
class hkcdPlanarCsgOperand;

namespace hkcdPlanarGeometryBooleanUtil {
enum Operation { OP_UNION, OP_INTERSECTION, OP_DIFFERENCE };
}

class hkcdConvexCellsTree2D;

class hkcdBspBooleanImpl {
public:
    void FUN_141fee770(const hkcdPlanarCsgOperand* operand, hkcdPlanarGeometryBooleanUtil::Operation op, bool flag);

protected:
    template <class T>
    void mergeInPlace(T* other, const hkcdPlanarCsgOperand* operand, hkcdPlanarGeometryBooleanUtil::Operation op,
                      bool flag);

private:
    unsigned char m_head[0x10];
    hkcdConvexCellsTree2D* m_pTree;   // +0x10
};

// src: PC_PDB_2019 0x141fee770
void hkcdBspBooleanImpl::FUN_141fee770(const hkcdPlanarCsgOperand* operand, hkcdPlanarGeometryBooleanUtil::Operation op,
                                       bool flag)
{
    mergeInPlace<hkcdConvexCellsTree2D>(m_pTree, operand, op, flag);
}
}   // namespace f4m_141fee770

// @f4 0x141fee790
namespace f4m_141fee790 {
// src: PC_PDB_2019 0x141fee790

class hkcdPlanarCsgOperand;
class hkcdConvexCellsTree3D;

// The boolean operation to apply.
enum Operation
{
    OPERATION_UNION,
    OPERATION_INTERSECTION,
    OPERATION_DIFFERENCE
};

class hkcdBspBooleanImpl
{
public:
    void mergeInPlace(hkcdPlanarCsgOperand const* operandToMergeWith, Operation op, bool collapse);

private:
    unsigned char unknown_00[8];    // 0x00
    hkcdConvexCellsTree3D* m_pTree; // 0x08
};

// The typed merge, called by its original address.
extern void FUN_141feced0(hkcdBspBooleanImpl* pThis, hkcdConvexCellsTree3D* pTree,
                          hkcdPlanarCsgOperand const* operandToMergeWith, int op, bool collapse);

// Merges the operand into this tree through the typed helper.
void hkcdBspBooleanImpl::mergeInPlace(hkcdPlanarCsgOperand const* operandToMergeWith, Operation op,
                                      bool collapse)
{
    FUN_141feced0(this, m_pTree, operandToMergeWith, op, collapse);
}
}   // namespace f4m_141fee790

// @f4 0x141fee800
namespace f4m_141fee800 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141fee800 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141fee800 {
    uint8_t unk00[24];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x141fee800
template <>
hkResult hkArray<Elem_141fee800, Alloc_141fee800>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_141fee800::get(), this, newCap, static_cast<int>(sizeof(Elem_141fee800)));
    }
    return hkResult(0);
}
}   // namespace f4m_141fee800

// @f4 0x141fee8c0
namespace f4m_141fee8c0 {
// src: PC_PDB_2019 0x141fee8c0

namespace hkcdPlanarGeometryPolygonCollection
{
    struct PolygonIdDiscriminant
    {
    };
}

namespace hkcdPlanarGeometryPrimitives
{
    struct PlaneIdDiscriminant
    {
    };
}

namespace hkcdPlanarGeometryPredicates
{
    // Which side of a plane a cell lies on.
    enum Orientation
    {
        ORIENTATION_INVALID,
        ORIENTATION_INSIDE,
        ORIENTATION_OUTSIDE,
        ORIENTATION_SPLIT
    };
}

// An index into one of the geometry's collections.
template <typename T, unsigned int MaxValue, typename Discriminant>
struct hkHandle
{
public:
    T m_value;
};

typedef hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> PolygonId;
typedef hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;

class hkcdPlanarSolid;

class hkcdPlanarGeometry
{
public:
    hkcdPlanarGeometryPredicates::Orientation classify(PolygonId polygonId, PlaneId planeId) const;
    void split(PolygonId polygonId, PlaneId planeId, PolygonId& insidePolygonIdOut, PolygonId& outsidePolygonIdOut);
};

class hkcdConvexCellsTree2D
{
public:
    void splitCell(hkcdPlanarSolid* solid, PolygonId cellId, PlaneId splitPlaneId,
                   PolygonId& insideCellIdOut, PolygonId& outsideCellIdOut);

private:
    unsigned char m_pad0[0x18];
    hkcdPlanarGeometry* m_geometry;          // +0x18
    unsigned char m_pad1[0x08];
    PlaneId m_supportPlaneId;                // +0x28
    unsigned char m_pad2[0x04];
};

void hkcdConvexCellsTree2D::splitCell(hkcdPlanarSolid* solid, PolygonId cellId, PlaneId splitPlaneId,
                                      PolygonId& insideCellIdOut, PolygonId& outsideCellIdOut)
{
    hkcdPlanarGeometryPredicates::Orientation orientation = m_geometry->classify(cellId, splitPlaneId);

    switch (orientation)
    {
    case hkcdPlanarGeometryPredicates::ORIENTATION_INVALID:
        insideCellIdOut.m_value = 0;
        outsideCellIdOut.m_value = 0;
        break;
    case hkcdPlanarGeometryPredicates::ORIENTATION_INSIDE:
        insideCellIdOut.m_value = 0;
        outsideCellIdOut.m_value = cellId.m_value;
        break;
    case hkcdPlanarGeometryPredicates::ORIENTATION_OUTSIDE:
        insideCellIdOut.m_value = cellId.m_value;
        outsideCellIdOut.m_value = 0;
        break;
    default:
        m_geometry->split(cellId, splitPlaneId, insideCellIdOut, outsideCellIdOut);
        break;
    }
}
}   // namespace f4m_141fee8c0

// @f4 0x141feebb0
namespace f4m_141feebb0 {
struct hkContainerHeapAllocator {};
class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarEntityDebugger;
class hkcdVertexGeometry;
struct EdgePolyPair { char pad[16]; };
struct hkcdPlanarGeometryPrimitives { struct PlaneIdDiscriminant; };
struct VPolygonIdDiscriminant;
template <typename T, T invalid, typename D> struct hkHandle { hkHandle() : m_value(invalid) {} T m_value; };

template <class T> struct hkRefPtr { T* m_pntr; };

template <class T, class A>
class hkArray
{
public:
    hkArray() throw() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkcdPlanarEntity
{
public:
    virtual ~hkcdPlanarEntity();
    char pad08[0x8];
    hkcdPlanarEntityDebugger* m_debugger;                       // 0x10
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;      // 0x18
};

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    hkcdPlanarGeometry(hkcdPlanarGeometryPlanesCollection* planes, int numPlanes, hkcdPlanarEntityDebugger* debugger) throw();
    char pad28[0x30 - 0x20];
};

class hkcdPlanarSolid : public hkcdPlanarEntity
{
public:
    hkcdPlanarSolid(const hkcdPlanarGeometryPlanesCollection* planes, int numPlanes, hkcdPlanarEntityDebugger* debugger) throw();
    char pad20[0x30 - 0x20];
};

class hkcdConvexCellsTree2D
{
public:
    hkcdConvexCellsTree2D(hkcdPlanarGeometry* geom, hkHandle<unsigned int, 0xfffffff, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> plane) throw();
    char pad00[0x30];
};

struct hkPseudoRandomGenerator
{
    hkPseudoRandomGenerator() : m_current(13), m_seed(13) {}
    int m_current;
    int m_seed;
};

namespace hkndPlanarSimplificationImpl
{
    class Simplifier
    {
    public:
        Simplifier(hkcdPlanarGeometry* planarGeom, const hkcdVertexGeometry* vertexGeom);

        hkcdPlanarGeometry& m_planarGeom;
        const hkcdVertexGeometry& m_vertexGeom;
        hkArray<EdgePolyPair, hkContainerHeapAllocator> m_edgePolyPairs;
        hkArray<hkHandle<unsigned int, 0, VPolygonIdDiscriminant>, hkContainerHeapAllocator> m_polyGroupIds;
        hkArray<hkHandle<unsigned int, 0xfffffff, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator> m_boundaryPlanes;
        hkcdPlanarGeometry m_workingGeom;
        hkcdPlanarSolid m_workingSolid;
        hkcdConvexCellsTree2D m_workingRegions;
        hkPseudoRandomGenerator m_rng;
    };
}

// src: PC_PDB_2019 0x141feebb0
hkndPlanarSimplificationImpl::Simplifier::Simplifier(hkcdPlanarGeometry* planarGeom, const hkcdVertexGeometry* vertexGeom)
    : m_planarGeom(*planarGeom),
      m_vertexGeom(*vertexGeom),
      m_workingGeom(planarGeom->m_planes.m_pntr, 0, planarGeom->m_debugger),
      m_workingSolid(planarGeom->m_planes.m_pntr, 0, planarGeom->m_debugger),
      m_workingRegions(&m_workingGeom, hkHandle<unsigned int, 0xfffffff, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>())
{
}
}   // namespace f4m_141feebb0
