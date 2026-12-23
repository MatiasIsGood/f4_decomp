// src/f4staging/f4blk_141970000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14197f000
namespace f4m_14197f000 {
// src: PC_PDB_2019 0x14197f000

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator DAT_14382a4d0;

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// src: Havok (hkArrayUtil)
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

// src: Havok (hkArray layout and flags)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000,
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }

    void clearAndDeallocate()
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            Allocator::get().bufFree(m_data, getCapacity() * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T& expandOne()
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        }
        return m_data[m_size++];
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkgpCgoInternal
{
    struct EdgeInfo;
}

// src: Havok (hkSortedTree, a randomised binary search tree)
template <typename T, typename COMP, typename INDEX = int, int GROWTH = 16>
struct hkSortedTree
{
    // src: Havok (KISS pseudo random generator)
    struct Prng
    {
        void reset()
        {
            m_x = 123456789;
            m_y = 234567891;
            m_z = 345678912;
            m_w = 456789123;
            m_c = 0;
        }

        unsigned int m_x;  // 00
        unsigned int m_y;  // 04
        unsigned int m_z;  // 08
        unsigned int m_w;  // 0c
        int m_c;           // 10
    };

    struct Node
    {
        T m_value;
        INDEX m_children[2];
        INDEX m_parent;
    };

    void clear(int numNodes);
    void preAllocateNodes(int numNodes);

    hkArray<Node> m_nodes;  // 00
    INDEX m_size;           // 10
    INDEX m_root;           // 14
    INDEX m_free;           // 18
    Prng m_prng;            // 1c
};

template <typename T, typename COMP, typename INDEX, int GROWTH>
void hkSortedTree<T, COMP, INDEX, GROWTH>::clear(int numNodes)
{
    m_root = 0;
    m_free = 0;
    m_size = 0;
    m_prng.reset();
    m_nodes.clearAndDeallocate();
    m_nodes.expandOne();
    preAllocateNodes(numNodes);
}

template void hkSortedTree<hkgpCgoInternal::EdgeInfo*, hkgpCgoInternal::EdgeInfo, int, 16>::clear(int numNodes);
}   // namespace f4m_14197f000

// @f4 0x14197f0b0
namespace f4m_14197f0b0 {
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
    void clearAndDeallocate();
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

// src: PC_PDB_2019 0x14197f0b0
template <>
void hkArray<hkgpCgoInternal::EdgeInfo*, hkContainerHeapAllocator>::clearAndDeallocate() {
    this->m_size = 0;
    releaseMemory();
}
}   // namespace f4m_14197f0b0

// @f4 0x14197f110
namespace f4m_14197f110 {
// src: PC_PDB_2019 0x14197f110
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

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

struct Elem_14197f110
{
	char m_pad[48];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x14197f110
template <typename T, typename A>
hkArray<T, A>::~hkArray()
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
template hkArray<Elem_14197f110, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_14197f110

// @f4 0x14197f170
namespace f4m_14197f170 {
// The heap every array's block comes from: an object with a virtual free entry.
class Object_14197f170 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t DAT_14382a4d0;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray_14197f170 {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void FUN_14197f170(PointerArray_14197f170* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object_14197f170* allocator = reinterpret_cast<Object_14197f170*>(&DAT_14382a4d0);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_14197f170

// @f4 0x14197f1d0
namespace f4m_14197f1d0 {
// src: PC_PDB_2019 0x14197f1d0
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

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

struct Elem_14197f1d0
{
	char m_pad[24];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x14197f1d0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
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
template hkArray<Elem_14197f1d0, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_14197f1d0

// @f4 0x14197f230
namespace f4m_14197f230 {
// The heap every array's block comes from: an object with a virtual free entry.
class Object_14197f230 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t DAT_14382a4d0;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray_14197f230 {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void FUN_14197f230(PointerArray_14197f230* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object_14197f230* allocator = reinterpret_cast<Object_14197f230*>(&DAT_14382a4d0);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_14197f230

// @f4 0x14197f290
namespace f4m_14197f290 {
// src: PC_PDB_2019 0x14197f290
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

struct Elem_14197f290
{
	char m_pad[64];
};

template <typename T, typename A>
class hkArray_14197f290
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

template <typename T, typename A>
void hkArray_14197f290<T, A>::clearAndDeallocate()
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
template void hkArray_14197f290<Elem_14197f290, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_14197f290

// @f4 0x14197f2f0
namespace f4m_14197f2f0 {
// src: PC_PDB_2019 0x14197f2f0
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <typename T>
    void _bufFree(T* p, int numElem) { bufFree(p, numElem * int(sizeof(T))); }
};

// The heap allocator behind hkContainerHeapAllocator (unnamed in the symbol map).
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

namespace hkgpCgoInternal {
struct VertexInfo {
    ~VertexInfo();
    char m_data[0x40];
};
}

namespace hkArrayUtil {
template <typename T>
inline void destruct(T* t, int n)
{
    for (int i = n - 1; i >= 0; --i)
        t[i].~T();
}
}

template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc._bufFree<T>(m_data, getCapacity());
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void clearAndDeallocate() { this->_clearAndDeallocate(Allocator::get()); }
};

template void hkArray<hkgpCgoInternal::VertexInfo, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_14197f2f0

// @f4 0x14197f370
namespace f4m_14197f370 {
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
    // src: PC_PDB_2019 0x14197f370
    T* expandBy(int n)
    {
        return this->_expandBy(Allocator::get(this), n);
    }
};

namespace hkgpCgoInternal
{
    struct EdgeInfo;
}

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

typedef hkSortedTree<hkgpCgoInternal::EdgeInfo*, hkgpCgoInternal::EdgeInfo, int, 16>::Node EdgeTreeNode;

template EdgeTreeNode* hkArray<EdgeTreeNode, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace f4m_14197f370

// @f4 0x14197f3e0
namespace f4m_14197f3e0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one uninitialized element and returns it.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkgpCgoInternal
{
    struct EdgeInfo;
}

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

typedef hkSortedTree<hkgpCgoInternal::EdgeInfo*, hkgpCgoInternal::EdgeInfo, int, 16>::Node EdgeTreeNode;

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
    // src: PC_PDB_2019 0x14197f3e0
    T& expandOne()
    {
        return this->_expandOne(Allocator::get(this));
    }
};

template EdgeTreeNode& hkArray<EdgeTreeNode, hkContainerHeapAllocator>::expandOne();
}   // namespace f4m_14197f3e0

// @f4 0x14197f4c0
namespace f4m_14197f4c0 {
namespace hkgpCgoInternal { struct EdgeInfo; }
template<class T, class Compare, class Index, int Capacity>
class hkSortedTree
{
public:
    struct Node
    {
        T m_value;
        Index m_index;
        Index m_parent;
        Index m_next;
        Index m_right;
    };
    hkArray<Node> m_nodes;
    Index m_root;
    Index m_count;
    Index m_free;
    void preAllocateNodes(int count);
};
// src: PC_PDB_2019 0x14197f4c0
template<>
void hkSortedTree<hkgpCgoInternal::EdgeInfo*, hkgpCgoInternal::EdgeInfo, int, 16>::preAllocateNodes(int count)
{
    if (count)
    {
        const int first = m_nodes.getSize();
        const int last = first + count - 1;
        m_nodes.expandBy(count);
        for (int i = first; i < last; ++i)
        {
            m_nodes[i].m_next = i + 1;
            m_nodes[i].m_index = i;
        }
        m_nodes[last].m_next = m_free;
        m_nodes[last].m_index = last;
        m_free = first;
    }
}
}   // namespace f4m_14197f4c0
