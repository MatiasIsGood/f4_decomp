// src/f4staging/f4blk_1419f0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x1419f6010
namespace f4m_1419f6010 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1419f6010 {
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

// src: PC_PDB_2019 0x1419f6010
template <>
void hkArrayBase<Elem_1419f6010>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1419f6010)));
    }
    m_size = n;
}
}   // namespace f4m_1419f6010

// @f4 0x1419f6070
namespace f4m_1419f6070 {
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
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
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
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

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

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x1419f6070
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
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
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

namespace hkgpCgoInternal
{
    // A 48-byte edge record; construction clears its two flag bits.
    struct EdgeInfo
    {
        EdgeInfo()
        {
            m_flagA = 0;
            m_flagB = 0;
        }

        uint64_t     unk00;
        uint64_t     unk08;
        uint64_t     unk10;
        uint64_t     unk18;
        unsigned int unk20;
        unsigned int m_flagA : 1;
        unsigned int m_flagB : 1;
        unsigned int m_bits : 30;
        uint64_t     unk28;
    };
}

template void hkArrayBase<hkgpCgoInternal::EdgeInfo>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_1419f6070

// @f4 0x1419f6100
namespace f4m_1419f6100 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1419f6100 {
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

// src: PC_PDB_2019 0x1419f6100
template <>
void hkArrayBase<Elem_1419f6100>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1419f6100)));
    }
    m_size = n;
}
}   // namespace f4m_1419f6100

// @f4 0x1419f6160
namespace f4m_1419f6160 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1419f6160 {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1419f6160
template <>
void hkArrayBase<Elem_1419f6160>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1419f6160)));
    }
    m_size = n;
}
}   // namespace f4m_1419f6160

// @f4 0x1419f61c0
namespace f4m_1419f61c0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};

struct hkResult {
    hkResult() {}
    hkResult(int e) : m_enum(e) {}
    int m_enum;
};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

    template <typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i) {
            ::new (static_cast<void*>(t + i)) T();
        }
    }

    template <typename T>
    static void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i) {
            t[i].~T();
        }
    }
};

template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int cap = getCapacity();
        if (cap < n) {
            int cap2 = 2 * cap;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return hkResult(0);
    }

    void _setSize(hkMemoryAllocator& alloc, int n);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    _reserve(alloc, n);
    hkArrayUtil::destruct(m_data + n, m_size - n);
    hkArrayUtil::construct(m_data + m_size, n - m_size);
    m_size = n;
}

namespace hkgpCgoInternal {
struct VertexInfo {
    ~VertexInfo();

    hkArrayBase<int> m_a;
    hkArrayBase<int> m_b;
    hkArrayBase<int> m_c;
    char m_pad30[0x10];
};
}

// src: PC_PDB_2019 0x1419f61c0
template void hkArrayBase<hkgpCgoInternal::VertexInfo>::_setSize(hkMemoryAllocator&, int);
}   // namespace f4m_1419f61c0

// @f4 0x1419f62b0
namespace f4m_1419f62b0 {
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

    // Copy-constructs n elements from tcopy (the non-POD path).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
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
    // src: PC_PDB_2019 0x1419f62b0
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


class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

template void hkArrayBase<hkAabb>::_setSize(hkMemoryAllocator& alloc, int n, hkAabb const& fill);
}   // namespace f4m_1419f62b0

// @f4 0x1419f63e0
namespace f4m_1419f63e0 {
class hkVector4f
{
public:
    __m128 m_quad;
};

class hkgpCgoInternal
{
public:
    struct EdgeInfo;
    struct TriangleInfo
    {
        hkVector4f m_plane;
        EdgeInfo* m_edges[3];
        int m_planes[3];
        int m_cid;
        bool m_removed;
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

// src: PC_PDB_2019 0x1419f63e0
template <>
hkgpCgoInternal::TriangleInfo& hkArray<hkgpCgoInternal::TriangleInfo, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(hkgpCgoInternal::TriangleInfo));
    return m_data[m_size++];
}
}   // namespace f4m_1419f63e0

// @f4 0x1419f65c0
namespace f4m_1419f65c0 {
void FUN_14197f4c0(int64_t *a1,int a2);
void FUN_1419f6630(int64_t *a1,int a2);

int32_t FUN_1419f65c0(int64_t *a1,int64_t *a2)
{
  if ((int32_t)a1[3] == 0) {
    FUN_14197f4c0(a1,0x10);
  }
  int32_t i1 = (int32_t)a1[3];
  int64_t nodes = a1[0];
  uint32_t freeIndex = *(uint32_t*)((uint8_t*)nodes + ((int64_t)(int32_t)a1[3] + (int64_t)(int32_t)a1[3] * 2) * 8 + 0x10);
  *(int32_t*)((uint8_t*)a1 + 0x18) = (int32_t)freeIndex;
  *(int64_t*)((uint8_t*)nodes + ((int64_t)i1 + (int64_t)i1 * 2) * 8) = *a2;
  FUN_1419f6630(a1,i1);
  ++*(int32_t*)((uint8_t*)a1 + 0x10);
  return i1;
}
}   // namespace f4m_1419f65c0

// @f4 0x1419f6720
namespace f4m_1419f6720 {
// src: PC_PDB_2019 0x1419f6720 - only the declarations this function needs.
namespace hkgpIndexedMeshDefinitions {

struct Edge {
    uint64_t data[2];  // size 0x10
};

} // namespace hkgpIndexedMeshDefinitions

namespace hkgpIndexedMesh {

// src: PC_PDB_2019 0x1419f6720 - barrier interface, virtual function slot 1.
struct EdgeBarrier {
    virtual bool isBlocked(hkgpIndexedMeshDefinitions::Edge e) const;
};

} // namespace hkgpIndexedMesh

bool hkgpIndexedMesh::EdgeBarrier::isBlocked(hkgpIndexedMeshDefinitions::Edge e) const // src: PC_PDB_2019 0x1419f6720
{
    return false;
}
}   // namespace f4m_1419f6720

// @f4 0x1419f6730
namespace f4m_1419f6730 {
// src: PC_PDB_2019 0x1419f6730
//
// hkgpCgoInternal::Action::isLocked: an action counts as locked while it is
// neither flipped nor collapsed.

// Havok's boolean value type.
class hkBool
{
public:
	hkBool(bool a_value) : m_bool(a_value) {}

	char m_bool;
};

namespace hkgpCgoInternal
{
	class Action
	{
	public:
		hkBool isLocked() const;

	private:
		unsigned int m_flip     : 1;   // +0x00 bit 0
		unsigned int m_collapse : 1;   // +0x00 bit 1
	};
}

hkBool hkgpCgoInternal::Action::isLocked() const
{
	return hkBool((m_flip | m_collapse) == 0);
}
}   // namespace f4m_1419f6730

// @f4 0x1419f6750
namespace f4m_1419f6750 {
// FUN_1419f6750: appends an 8-byte element to an array, growing the buffer through the container allocator first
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

    void FUN_1419f6750(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_1419f6750(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_1419f6750(const uint64_t& t);
}   // namespace f4m_1419f6750

// @f4 0x1419f67b0
namespace f4m_1419f67b0 {
struct PtrArray_1419f5d30;

struct EntryArray_1419f67b0 {
    uint64_t* items;          
    int32_t size;             
    uint32_t sizeAndFlags;    
};

extern uint8_t DAT_14382a4d0;
void FUN_1414d7200(void*,PtrArray_1419f5d30*,int32_t);

void FUN_1419f67b0(EntryArray_1419f67b0* array, const uint64_t* value)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (PtrArray_1419f5d30*)array, 8);

    uint64_t* slot = &array->items[array->size];
    if (slot != 0)
        *slot = *value;
    ++array->size;
}
}   // namespace f4m_1419f67b0

// @f4 0x1419f6810
namespace f4m_1419f6810 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
    uint8_t pad14[0x4];
    int m18; // +0x18
};

void FUN_1419f6930(void*, int);

void FUN_1419f6810(Object* apArg1, int apArg2)
{
    FUN_1419f6930(apArg1, apArg2);
    (*(int*)((uint8_t*)apArg1->m0 + (3 * (__int64)apArg2) * 8 + 0x10)) = apArg1->m18;
    int value2;
    value2 = apArg1->m18;
    apArg1->m18 = apArg2;
    --apArg1->m10;
}
}   // namespace f4m_1419f6810

// @f4 0x1419f6930
namespace f4m_1419f6930 {
// src: PC_PDB_2019 0x1419f6930

struct  hkSortedTreeBase
{
	 __forceinline void* __cdecl operator new(hk_size_t nbytes) { ; void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkSortedTreeBase)); ; return obj; } __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { if (p) { ; ; hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkSortedTreeBase)); } } __forceinline void* __cdecl operator new(hk_size_t n, void* p){ ; return p; } __forceinline void* __cdecl operator new[](hk_size_t, void* p){ return p; } __forceinline void __cdecl operator delete(void*, void*) { } __forceinline void __cdecl operator delete[](void*, void*) { }  class MustEndWithSemiColon;

	
	
	
	struct CompareValues
	{
		template <typename T>
		static __forceinline int	compare(const T& a, const T& b) { return a < b ? -1 : (b < a ? 1 : 0); }
	};

	
	struct ComparePointers
	{
		template <typename T>
		static __forceinline int	compare(const T& a, const T& b) { return (*a) < (*b) ? -1 : ((*b) < (*a) ? 1 : 0); }
	};

	
	struct Prng
	{
		
		__forceinline				Prng() { reset(); }
		__forceinline void		reset()	{ m_x=123456789; m_y=234567891; m_z=345678912; m_w=456789123; m_c=0; }
		__forceinline hkUint32	nextUint32();
		__forceinline hkInt32		nextInt32() { return hkInt32(nextUint32() >> 1); }
		
		hkUint32	m_x, m_y, m_z, m_w, m_c;
	};
};


template <typename T, typename COMP = hkSortedTreeBase::CompareValues, typename INDEX = int, int GROWTH = 16>
struct	hkSortedTree : hkSortedTreeBase
{
	 __forceinline void* __cdecl operator new(hk_size_t nbytes) { ; void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkSortedTree)); ; return obj; } __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { if (p) { ; ; hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkSortedTree)); } } __forceinline void* __cdecl operator new(hk_size_t n, void* p){ ; return p; } __forceinline void* __cdecl operator new[](hk_size_t, void* p){ return p; } __forceinline void __cdecl operator delete(void*, void*) { } __forceinline void __cdecl operator delete[](void*, void*) { }  class MustEndWithSemiColon;

	
	struct Node
	{
		T		m_value;		
		INDEX	m_children[2];	
		INDEX	m_parent;		
	};	

	
								hkSortedTree(int numNodes = 0) { clear(numNodes); }

	
	__forceinline void					clear(int numNodes = 0);
	
	
	__forceinline int			getSize() const { return m_size; }

	
	__forceinline void					preAllocateNodes(int count);
	
	
	__forceinline INDEX				insert(const T& value);

	
	__forceinline void					update(INDEX nodeIndex);

	
	__forceinline void					update(INDEX nodeIndex, const T& newValue);
	
	
	__forceinline void					remove(INDEX nodeIndex);
	
	
	
	__forceinline void					optimize(int count = 0, int iterations = 1);
	
	
	__forceinline INDEX				find(const T& value) const;

	
	__forceinline INDEX				find(const T& value, INDEX& closest, int& iterations) const;
	
	
	__forceinline INDEX		getRoot() const { return m_root; }
	
	
	__forceinline	const Node&	getNode(INDEX index) const { return m_nodes[index]; }
	
	
	__forceinline	const T&	getValue(INDEX index) const { return getNode(index).m_value; }

	
	__forceinline	T&			getValue(INDEX index) { return m_nodes[index].m_value; }

	
	__forceinline INDEX				getMin() const;
	
	
	__forceinline INDEX				getMax() const;
	
	
	__forceinline INDEX				getFirst() const;
	
	
	__forceinline INDEX				getNext(INDEX nodeIndex) const;

	
	template <typename FUNCTOR>
	__forceinline void					traverseMinMax(FUNCTOR& functor, INDEX root = 0) const;

	
	template <typename FUNCTOR>
	__forceinline void					traverseMaxMin(FUNCTOR& functor, INDEX root = 0) const;

	
	
	
	
	
	__forceinline void					insertNode(INDEX nodeIndex);
	
	
	__forceinline void					removeNode(INDEX nodeIndex);

	
	__forceinline bool					checkIntegrity() const;
	
	hkArray<Node>	m_nodes;	
	int				m_size;		
	INDEX			m_root;		
	INDEX			m_free;		
	Prng			m_prng;		
};










__forceinline hkUint32	hkSortedTreeBase::Prng::nextUint32()
{
	m_y ^= (m_y<<5);
	m_y ^= (m_y>>7);
	m_y ^= (m_y<<22);
	const hkInt32 t = (hkInt32) (m_z + m_w + m_c);
	m_z =	m_w;
	m_c =	t < 0 ? 1 : 0;
	m_w =	(hkUint32) (t & 2147483647);
	m_x +=	1411392427;

	return m_x + m_y + m_w;
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline void					hkSortedTree<T,COMP,INDEX,GROWTH>::clear(int numNodes)
{
	m_root = 0;
	m_free = 0;
	m_size = 0;
	m_prng.reset();
	m_nodes.clearAndDeallocate();
	m_nodes.expandOne();
	preAllocateNodes(numNodes);
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline void	hkSortedTree<T,COMP,INDEX,GROWTH>::preAllocateNodes(int count)
{
	if(count)
	{
		const int	first = m_nodes.getSize();
		const int	last = first + count-1;
		m_nodes.expandBy(count);
		for(int i=first; i< last; ++i)
		{
			m_nodes[i].m_parent			=	i+1;
			m_nodes[i].m_children[0]	=	(INDEX)i;
		}
		m_nodes[last].m_parent		= m_free;
		m_nodes[last].m_children[0]	= (INDEX)last;
		m_free = first;	
	}		
}
	

template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline INDEX	hkSortedTree<T,COMP,INDEX,GROWTH>::insert(const T& value)
{
	if(!m_free) preAllocateNodes(GROWTH);

	INDEX	nodeIndex = m_free; m_free = m_nodes[m_free].m_parent;
		
	m_nodes[nodeIndex].m_value = value;

	insertNode(nodeIndex);

	++m_size;

	return nodeIndex;
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline void		hkSortedTree<T,COMP,INDEX,GROWTH>::update(INDEX nodeIndex)
{
	;

	removeNode(nodeIndex);
	insertNode(nodeIndex);
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline void		hkSortedTree<T,COMP,INDEX,GROWTH>::update(INDEX nodeIndex, const T& newValue)
{
	;

	removeNode(nodeIndex);
	m_nodes[nodeIndex].m_value = newValue;
	insertNode(nodeIndex);
}
	

template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline void		hkSortedTree<T,COMP,INDEX,GROWTH>::remove(INDEX nodeIndex)
{
	;

	removeNode(nodeIndex);
		
	m_nodes[nodeIndex].m_parent	=	m_free;
	m_free						=	nodeIndex;
	--m_size;
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline void		hkSortedTree<T,COMP,INDEX,GROWTH>::optimize(int count, int iterations)
{
	if(count <= 0) count = getSize();

	hkArray<INDEX>	nodes; nodes.reserve(count);
	for(int iteration = 0; iteration < iterations; ++iteration)
	{
		for(int i=0; i<count && m_root; ++i)
		{
			const hkUint32	path = m_prng.nextUint32();
			INDEX			nodeIndex = m_root;
			for(hkUint32 j=0; ;++j)
			{
				const int	side = (path >> (j&31)) & 1;
				const INDEX	next = m_nodes[nodeIndex].m_children[side];
				if(next)
					nodeIndex = next;
				else
					break;
			}
			nodes.pushBackUnchecked(nodeIndex);
			removeNode(nodeIndex);
		}

		while(nodes.getSize())
		{
			const int j = m_prng.nextInt32() % nodes.getSize();
			insertNode(nodes[j]);
			nodes.removeAt(j);
		}
	}
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline INDEX	hkSortedTree<T,COMP,INDEX,GROWTH>::find(const T& value) const
{
	INDEX	nodeIndex = m_root;
	while(nodeIndex)
	{
		const Node&	node = m_nodes[nodeIndex];
		const int	comp = COMP::compare(value, node.m_value);
			
		if(comp == 0)		break;
		else if(comp < 0)	nodeIndex = node.m_children[0];
		else				nodeIndex = node.m_children[1];

	}
	return nodeIndex;
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline INDEX	hkSortedTree<T,COMP,INDEX,GROWTH>::find(const T& value, INDEX& closest, int& iterations) const
{
	INDEX	nodeIndex = m_root;
	closest		=	nodeIndex;
	iterations	=	0;
	while(nodeIndex)
	{
		++iterations;

		const Node&	node = m_nodes[nodeIndex];
		const int	comp = COMP::compare(value, node.m_value);
			
		if(comp == 0)		break;
		else if(comp < 0)	closest = nodeIndex , nodeIndex = node.m_children[0];
		else				closest = nodeIndex , nodeIndex = node.m_children[1];

	}
	return nodeIndex;
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline INDEX	hkSortedTree<T,COMP,INDEX,GROWTH>::getMin() const
{
	INDEX	nodeIndex = m_root;
	while(nodeIndex && m_nodes[nodeIndex].m_children[0]) nodeIndex = m_nodes[nodeIndex].m_children[0];
	return nodeIndex;
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline INDEX	hkSortedTree<T,COMP,INDEX,GROWTH>::getMax() const
{
	INDEX	nodeIndex = m_root;
	while(nodeIndex && m_nodes[nodeIndex].m_children[1]) nodeIndex = m_nodes[nodeIndex].m_children[1];
	return nodeIndex;
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline INDEX		hkSortedTree<T,COMP,INDEX,GROWTH>::getFirst() const
{
	for(int i=1; i<m_nodes.getSize(); ++i) if(m_nodes[i].m_children[0] != (INDEX)i) return (INDEX)i;
	return 0;
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline INDEX		hkSortedTree<T,COMP,INDEX,GROWTH>::getNext(INDEX nodeIndex) const
{
	if(nodeIndex)
	{
		for(int i=nodeIndex+1; i<m_nodes.getSize(); ++i) if(m_nodes[i].m_children[0] != (INDEX)i) return (INDEX)i;
	}
	return 0;	
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
template <typename FUNCTOR>
__forceinline void			hkSortedTree<T,COMP,INDEX,GROWTH>::traverseMinMax(FUNCTOR& functor, INDEX root) const
{
	if(!root) root = m_root;
	if(root)
	{
		const Node& node = m_nodes[root];
		if(node.m_children[0]) traverseMinMax(functor, node.m_children[0]);
		functor(root, node.m_value);
		if(node.m_children[1]) traverseMinMax(functor, node.m_children[1]);
	}
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
template <typename FUNCTOR>
__forceinline void			hkSortedTree<T,COMP,INDEX,GROWTH>::traverseMaxMin(FUNCTOR& functor, INDEX root) const
{
	if(!root) root = m_root;
	if(root)
	{
		const Node& node = m_nodes[root];
		if(node.m_children[1]) traverseMaxMin(functor, node.m_children[1]);
		functor(root, node.m_value);
		if(node.m_children[0]) traverseMaxMin(functor, node.m_children[0]);
	}
}
	

template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline void	hkSortedTree<T,COMP,INDEX,GROWTH>::insertNode(INDEX nodeIndex)
{
	Node&	node = m_nodes[nodeIndex];
	if(m_root)
	{
		INDEX	parentIndex = m_root;
		for(;;)
		{
			Node&		parent = m_nodes[parentIndex];
			const int	side = COMP::compare(node.m_value, parent.m_value) < 0 ? 0 : 1;
				
			if(parent.m_children[side])
			{
				parentIndex = parent.m_children[side];
			}
			else
			{
				parent.m_children[side]	=	nodeIndex;
				node.m_parent			=	parentIndex;
				break;
			}
		}
	}
	else
	{
		m_root			=	nodeIndex;
		node.m_parent	=	0;
	}
	node.m_children[0] =
	node.m_children[1] = 0;
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline void	hkSortedTree<T,COMP,INDEX,GROWTH>::removeNode(INDEX nodeIndex)
{
	Node&	node = m_nodes[nodeIndex];
	INDEX	parentIndex = node.m_parent;
	INDEX&	parentRef = parentIndex ? (m_nodes[parentIndex].m_children[0] == nodeIndex ? m_nodes[parentIndex].m_children[0] : m_nodes[parentIndex].m_children[1]) : m_root;
		
	if(node.m_children[0])
	{
		if(node.m_children[1])
		{
			const int	side = m_prng.nextInt32() & 1;
			const int	opp = 1 - side;
				
			INDEX		sideIndex = node.m_children[side];
			while(m_nodes[sideIndex].m_children[opp]) sideIndex = m_nodes[sideIndex].m_children[opp];
				
			m_nodes[sideIndex].m_children[opp]		=	node.m_children[opp];
			m_nodes[node.m_children[opp]].m_parent	=	sideIndex;

			parentRef					=	node.m_children[side];
			m_nodes[parentRef].m_parent	=	parentIndex;
		}
		else
		{
			parentRef					=	node.m_children[0];
			m_nodes[parentRef].m_parent	=	parentIndex;
		}
	}
	else
	{
		if(node.m_children[1])
		{
			parentRef					=	node.m_children[1];
			m_nodes[parentRef].m_parent	=	parentIndex;
		}
		else
		{
			parentRef	=	0;
		}
	}

	node.m_parent		= 0;
	node.m_children[0]	= nodeIndex;
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline bool			hkSortedTree<T,COMP,INDEX,GROWTH>::checkIntegrity() const
{
	INDEX		minValue = getFirst();
	INDEX		maxValue = getFirst();
	const char*	error = 0;

	

	for(INDEX i=getFirst(); i && !error; i=getNext(i))
	{
		const Node&	node = m_nodes[i];
		
		if(COMP::compare(node.m_value,m_nodes[minValue].m_value) < 0) minValue = i;
		if(COMP::compare(node.m_value,m_nodes[maxValue].m_value) > 0) maxValue = i;

		if(COMP::compare(m_nodes[find(node.m_value)].m_value , node.m_value) != 0)
			{ error = "Failed to lookup by value."; goto catchError; };
		
		if(node.m_children[0])
		{
			const Node&	c0 = m_nodes[node.m_children[0]];
			if(c0.m_parent != i)
				{ error = "Invalid link with left child."; goto catchError; };
			if(COMP::compare(node.m_value, c0.m_value) < 0)
				{ error = "Invalid left value wrt. parent."; goto catchError; };
		}
		if(node.m_children[1])
		{
			const Node&	c1 = m_nodes[node.m_children[1]];
			if(c1.m_parent != i)
				{ error = "Invalid link with right child."; goto catchError; };
			if(COMP::compare(node.m_value, c1.m_value) > 0)	
				{ error = "Invalid right child value wrt. parent."; goto catchError; };
		}
	}

	if(minValue && maxValue)
	{
		if(COMP::compare(getValue(minValue) , getValue(getMin())) != 0)
			{ error = "Invalid min-bound."; goto catchError; };
		if(COMP::compare(getValue(maxValue) , getValue(getMax())) != 0)
			{ error = "Invalid max-bound."; goto catchError; };
	}

	return true;

	
	catchError: {}

	;

	return false;
}

namespace hkgpCgoInternal { struct EdgeInfo { unsigned long long x; }; }
void (hkSortedTree<hkgpCgoInternal::EdgeInfo*, hkSortedTreeBase::CompareValues, int, 10>::* g_rm)(int) = &hkSortedTree<hkgpCgoInternal::EdgeInfo*, hkSortedTreeBase::CompareValues, int, 10>::removeNode;
}   // namespace f4m_1419f6930

// @f4 0x1419f6af0
namespace f4m_1419f6af0 {
namespace hkgpIndexedMeshDefinitions {
struct Vertex;
}

namespace hkgpCgoInternal {

class ICollapse {
public:
    virtual void removeVertex(hkgpIndexedMeshDefinitions::Vertex* vertex);
};

} // namespace hkgpCgoInternal

// src: PC_PDB_2019 0x1419f6af0
void hkgpCgoInternal::ICollapse::removeVertex(hkgpIndexedMeshDefinitions::Vertex* vertex) {}
}   // namespace f4m_1419f6af0

// @f4 0x1419f6b00
namespace f4m_1419f6b00 {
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
    hkResult reserve(int size);
    hkResult reserveImpl(int n) {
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
namespace hkgpCgoInternal { struct EdgeInfo; }

// src: PC_PDB_2019 0x1419f6b00
template <>
hkResult hkArray<hkgpCgoInternal::EdgeInfo*, hkContainerHeapAllocator>::reserve(int size) {
    return reserveImpl(size);
}
}   // namespace f4m_1419f6b00

// @f4 0x1419f6b60
namespace f4m_1419f6b60 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_1419f6b60 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_1419f6b60 {
    uint8_t unk00[16];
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

// src: PC_PDB_2019 0x1419f6b60
template <>
hkResult hkArray<Elem_1419f6b60, Alloc_1419f6b60>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_1419f6b60::get(), this, newCap, static_cast<int>(sizeof(Elem_1419f6b60)));
    }
    return hkResult(0);
}
}   // namespace f4m_1419f6b60

// @f4 0x1419f6bc0
namespace f4m_1419f6bc0 {
struct HashSlot_1419f5d90;
struct HashTable_1419f5d90;
struct HashSlot_1414b1e40;
struct HashTable_1414b1e40;

struct HashSlot_1419f6bc0
{
    uint32_t value;
};

struct HashTable_1419f6bc0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern uint8_t DAT_14382a4d0;
void FUN_1414d7140(HashSlot_1419f5d90*, void*, HashTable_1419f5d90*, int, int);

HashSlot_1419f6bc0* FUN_1419f6bc0(HashTable_1419f6bc0* table, HashSlot_1419f6bc0* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(reinterpret_cast<HashSlot_1419f5d90*>((HashSlot_1414b1e40*)slot), reinterpret_cast<char*>(&DAT_14382a4d0), reinterpret_cast<HashTable_1419f5d90*>((HashTable_1414b1e40*)table), capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1419f6bc0

// @f4 0x1419f6e70
namespace f4m_1419f6e70 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_1419f6e70 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_1419f6e70 {
    uint8_t unk00[8];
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
    void setSize(int n);
};

// src: PC_PDB_2019 0x1419f6e70
template <>
void hkArray<Elem_1419f6e70, Alloc_1419f6e70>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_1419f6e70::get(), this, newCap, static_cast<int>(sizeof(Elem_1419f6e70)));
    }
    m_size = n;
}
}   // namespace f4m_1419f6e70

// @f4 0x1419f6f60
namespace f4m_1419f6f60 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_1419f6f60 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_1419f6f60 {
    uint8_t unk00[8];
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
    void setSize(int n);
};

// src: PC_PDB_2019 0x1419f6f60
template <>
void hkArray<Elem_1419f6f60, Alloc_1419f6f60>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_1419f6f60::get(), this, newCap, static_cast<int>(sizeof(Elem_1419f6f60)));
    }
    m_size = n;
}
}   // namespace f4m_1419f6f60

// @f4 0x1419f6fc0
namespace f4m_1419f6fc0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_1419f6fc0 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_1419f6fc0 {
    uint8_t unk00[64];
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
    void setSize(int n);
};

// src: PC_PDB_2019 0x1419f6fc0
template <>
void hkArray<Elem_1419f6fc0, Alloc_1419f6fc0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_1419f6fc0::get(), this, newCap, static_cast<int>(sizeof(Elem_1419f6fc0)));
    }
    m_size = n;
}
}   // namespace f4m_1419f6fc0
