// src/f4staging/f4blk_141970000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>

// @f4 0x141977540
namespace f4m_141977540 {
struct Object;

struct Object
{
    uint8_t pad0[0x460];
    unsigned char m460; // +0x460
};

void FUN_14195e4a0(void*);

void FUN_141977540(Object* apArg1)
{
    FUN_14195e4a0(&apArg1->m460);
}
}   // namespace f4m_141977540

// @f4 0x141977550
namespace f4m_141977550 {
extern __m128 DAT_143828460;

struct Object_141977550
{
    uint8_t unk00[0x50];   
    __m128 field50;        
};

void FUN_141977550(Object_141977550* obj)
{
    obj->field50 = DAT_143828460;
}
}   // namespace f4m_141977550

// @f4 0x141977560
namespace f4m_141977560 {
void FUN_1419ed500(void*);

void* FUN_141977560(void* apArg1)
{
    FUN_1419ed500(apArg1);
    return apArg1;
}
}   // namespace f4m_141977560

// @f4 0x1419776a0
namespace f4m_1419776a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
};

extern unsigned char DAT_14382a4d0[];
void FUN_1414d7140(void*, void*, Object*, int, int);

void FUN_1419776a0(Object* apArg1, int apArg2)
{
    int tmp;
    if (((int)(apArg1->mc & 0x3fffffff)) < apArg2)
    {
        FUN_1414d7140(&tmp, DAT_14382a4d0, apArg1, (apArg2 < ((int)((apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff))) ? (apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff) : apArg2), 8);
        apArg1->m8 = apArg2;
        return;
    }
    apArg1->m8 = apArg2;
}
}   // namespace f4m_1419776a0

// @f4 0x141977700
namespace f4m_141977700 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;     // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator {};

struct hkResult { hkResult() : m_enum(0) {} int m_enum; };
struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int minCapacity, int sizeElem);
};

struct hkgpMeshBase { struct Vertex; };

template <class T, class A>
class hkArray
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    void setSize(int size, const T& fill);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141977700
template <>
void hkArray<hkgpMeshBase::Vertex*, hkContainerHeapAllocator>::setSize(int size, hkgpMeshBase::Vertex* const& fill)
{
    int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < size)
    {
        int newCapacity = size < capacity * 2 ? capacity * 2 : size;
        hkArrayUtil::_reserve(DAT_14382a4d0, this, newCapacity, sizeof(hkgpMeshBase::Vertex*));
    }
    int count = size - m_size;
    __int64 n = count;
    hkgpMeshBase::Vertex** p = m_data + m_size;
    __int64 i = 0;
    if (count > 0)
    {
        do
        {
            p[i] = fill;
            ++i;
        } while (i < n);
    }
    m_size = size;
}
}   // namespace f4m_141977700

// @f4 0x1419777a0
namespace f4m_1419777a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
};

extern unsigned char DAT_14382a4d0[];
void FUN_1414d7140(void*, void*, Object*, int, int);

void FUN_1419777a0(Object* apArg1, int apArg2)
{
    int tmp;
    if (((int)(apArg1->mc & 0x3fffffff)) < apArg2)
    {
        FUN_1414d7140(&tmp, DAT_14382a4d0, apArg1, (apArg2 < ((int)((apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff))) ? (apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff) : apArg2), 8);
        apArg1->m8 = apArg2;
        return;
    }
    apArg1->m8 = apArg2;
}
}   // namespace f4m_1419777a0

// @f4 0x141977a00
namespace f4m_141977a00 {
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
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n)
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
    // src: PC_PDB_2019 0x141977a00
    void setSize(int n)
    {
        this->_setSize(Allocator::get(this), n);
    }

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

class hkgpMesh
{
public:
    // A 40-byte edge record.
    struct SingleEdge
    {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
    };
};

template void hkArray<hkArray<hkgpMesh::SingleEdge, hkContainerHeapAllocator>, hkContainerHeapAllocator>::setSize(int n);
}   // namespace f4m_141977a00

// @f4 0x141977b00
namespace f4m_141977b00 {
struct hkResult
{
	hkResult() {}
	int m_enum;
};

// src: Havok 2014 SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0; // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

struct hkArrayUtil
{
	static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

	template <typename T> static __forceinline void destruct(T* array, int numElements)
	{
		for (int i = numElements - 1; i >= 0; --i)
			array[i].~T();
	}

	template <typename T> static __forceinline void construct(T* array, int numElements)
	{
		for (int i = 0; i < numElements; ++i)
			::new (array + i) T();
	}
};

template <typename T> class hkArrayBase
{
public:
	enum
	{
		CAPACITY_MASK = 0x3FFFFFFF,
		DONT_DEALLOCATE_FLAG = 0x80000000
	};

	hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
	int getCapacity() const { return m_capacityAndFlags & static_cast<int>(CAPACITY_MASK); }

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

template <typename T, typename Allocator> class hkArray : public hkArrayBase<T>
{
public:
	hkArray() {}
	~hkArray() { releaseMemory(); }

	void releaseMemory()
	{
		this->m_size = 0;
		if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
			Allocator::get(this).bufFree(this->m_data, this->getCapacity() * sizeof(T));
		this->m_data = 0;
		this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
	}

	void setSize(int n);
};

// src: Havok 2014 SDK (hkArray.inl)
template <typename T, typename Allocator> void hkArray<T, Allocator>::setSize(int n)
{
	const int cap = this->getCapacity();
	if (cap < n)
	{
		const int cap2 = 2 * cap;
		const int newSize = (n < cap2) ? cap2 : n;
		hkArrayUtil::_reserve(Allocator::get(this), this, newSize, sizeof(T));
	}
	hkArrayUtil::destruct(this->m_data + n, this->m_size - n);
	hkArrayUtil::construct(this->m_data + this->m_size, n - this->m_size);
	this->m_size = n;
}

namespace hkgpMeshInternals
{
	struct VertexPointer
	{
		void* m_vertex;
		int m_index;
	};
}

// src: PC_PDB_2019 0x141977b00 (Havok hkgpMesh.cpp)
template void hkArray<hkArray<hkgpMeshInternals::VertexPointer, hkContainerHeapAllocator>, hkContainerHeapAllocator>::setSize(int n);
}   // namespace f4m_141977b00

// @f4 0x141977c40
namespace f4m_141977c40 {
struct Object_141977c40 {
    void* object;      
    uint32_t flags;    
    uint32_t unk0c;    
};

struct Container_141977c40 {
    Object_141977c40* entries;  
    int count;                 
};

struct Target_141977c40 {
    char unk00[0x54];
    int value;                 
};

void FUN_141977c40(Container_141977c40* container, int amount)
{
    int index = 0;
    if (container->count > 0) {
        uint64_t offset = 0;
        do {
            Object_141977c40* base = container->entries;
            uint32_t shift = *(uint32_t*)((char*)base + offset + 8) * 2;
            int slot = (9 >> shift) & 3;
            void* object = *(void**)((char*)base + offset);
            Target_141977c40* target = *(Target_141977c40**)((char*)object + slot * 8 + 0x10);
            target->value = amount;
            ++index;
            offset += 0x10;
        } while (index < container->count);
    }
}
}   // namespace f4m_141977c40

// @f4 0x141977e20
namespace f4m_141977e20 {
namespace hkgpMeshBase
{
    struct Vertex;

    struct Triangle
    {
        char reserved[0x10];
        Vertex* m_vertices[3];
        unsigned __int64 m_links[3];
    };

    static __forceinline unsigned int ip1mod3(int i)
    {
        return (unsigned int)(((__int64)9 >> (i << 1)) & 3);
    }

    struct Edge
    {
        Triangle* m_triangle;
        unsigned int m_index;

        __forceinline bool isValid() const { return m_triangle != nullptr; }

        __forceinline Vertex*& start() const { return m_triangle->m_vertices[(int)m_index]; }

        __forceinline Vertex*& end() const { return m_triangle->m_vertices[ip1mod3((int)m_index)]; }

        __forceinline unsigned __int64 uid() const { return (unsigned __int64)m_triangle + m_index; }

        __forceinline bool canBind(const Edge& edge) const
        {
            return (!edge.isValid()) || ((start() == edge.end()) && (end() == edge.start()));
        }

        __forceinline void bind(const Edge& edge) const
        {
            m_triangle->m_links[(int)m_index] = edge.uid();
            if (edge.isValid())
                edge.m_triangle->m_links[(int)edge.m_index] = uid();
        }
    };
}

namespace hkgpTopology
{
    template <typename E, typename V, typename T, typename P>
    struct Edge : E
    {
        bool tryBind(Edge const& edge) const;
    };
}

// src: PC_PDB_2019 0x141977e20
template <>
bool hkgpTopology::Edge<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkgpMeshBase::Vertex*>::tryBind(
    hkgpTopology::Edge<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkgpMeshBase::Vertex*> const& edge) const
{
    const bool cb(canBind(edge));
    if (cb)
        bind(edge);
    return cb;
}
}   // namespace f4m_141977e20
