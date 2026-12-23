// src/f4staging/f4blk_141aa0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>

// @f4 0x141aa8010
namespace f4m_141aa8010 {
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x141aa8010
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkMonitorStreamFrameInfo
{
    hkStringPtr m_name;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};


template void hkArrayBase<hkMonitorStreamFrameInfo>::clear();
}   // namespace f4m_141aa8010

// @f4 0x141aa8060
namespace f4m_141aa8060 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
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
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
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

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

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

    // Destroys the elements.
    // src: PC_PDB_2019 0x141aa8060
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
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

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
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
    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

struct hkMonitorStreamFrameInfo
{
    enum AbsoluteTimeCounter
    {
        ABSOLUTE_TIME_TIMER_0 = 0,
        ABSOLUTE_TIME_TIMER_1 = 1,
        ABSOLUTE_TIME_NOT_TIMED = -1
    };

    hkStringPtr         m_heading;
    int                 m_indexOfTimer0;
    int                 m_indexOfTimer1;
    AbsoluteTimeCounter m_absoluteTimeCounter;
    float               m_timerFactor0;
    float               m_timerFactor1;
    int                 m_threadId;
    int                 m_frameStreamStart;
    int                 m_frameStreamEnd;
};

template void hkArrayBase<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator> >::clear();
}   // namespace f4m_141aa8060

// @f4 0x141aa8150
namespace f4m_141aa8150 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0;
    int m8;
    int mc;
};

struct Object2
{
    unsigned char m0;
};

extern unsigned char DAT_14382a4d8[];
void FUN_1414d7140(void*, void*, Object*, int, int);

void FUN_141aa8150(Object* apArg1)
{
    __int64 tmp;
    if (((int)(apArg1->mc & 0x3fffffff)) < 1)
    {
        FUN_1414d7140(&tmp, DAT_14382a4d8, apArg1, (((int)((apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff))) > 1 ? (apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff) : 1), 1);
    }
    (&apArg1->m8)[0] = 1;
    apArg1->m0->m0 = 0;
}
}   // namespace f4m_141aa8150

// @f4 0x141aa81b0
namespace f4m_141aa81b0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa81b0)

struct hkMemoryAllocator_141aa81b0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141aa81b0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141aa81b0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141aa81b0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141aa81b0<Elem_141aa81b0>;
}   // namespace f4m_141aa81b0

// @f4 0x141aa8210
namespace f4m_141aa8210 {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa8210)

struct hkMemoryAllocator_141aa8210 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141aa8210 {
    uint64_t f;
};

template <typename T>
struct hkArray_141aa8210 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141aa8210*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141aa8210<Elem_141aa8210>;
}   // namespace f4m_141aa8210

// @f4 0x141aa8270
namespace f4m_141aa8270 {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa8270)

struct hkMemoryAllocator_141aa8270 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_141aa8270 {
    uint64_t f;
};

template <typename T>
struct hkArray_141aa8270 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141aa8270*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141aa8270<Elem_141aa8270>;
}   // namespace f4m_141aa8270

// @f4 0x141aa82d0
namespace f4m_141aa82d0 {
// src: PC_PDB_2019 0x141aa82d0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d8;

namespace hkMonitorStreamAnalyzer
{
	class Node
	{
	public:
		~Node();

		char m_pad[152];
	};
}

template <typename T, typename A>
class hkArrayOut_141aa82d0
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut_141aa82d0();
};

// src: PC_PDB_2019 0x141aa82d0
template <typename T, typename A>
hkArrayOut_141aa82d0<T, A>::~hkArrayOut_141aa82d0()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d8;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut_141aa82d0<hkMonitorStreamAnalyzer::Node, hkContainerHeapAllocator>::~hkArrayOut_141aa82d0();
}   // namespace f4m_141aa82d0

// @f4 0x141aa8360
namespace f4m_141aa8360 {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa8360)

struct hkMemoryAllocator_141aa8360 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141aa8360 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141aa8360 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141aa8360*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141aa8360<Elem_141aa8360>;
}   // namespace f4m_141aa8360

// @f4 0x141aa83c0
namespace f4m_141aa83c0 {
// src: PC_PDB_2019 0x141aa83c0
// hkArray<TimerCollector, hkContainerTempAllocator>::clearAndDeallocate

class hkMonitorStreamAnalyzer
{
public:
    struct Node
    {
        ~Node();
        void* m_children[22];    // 00 child array and timing fields; 0xb0 bytes in all
    };
};

// hkContainerTempAllocator::s_alloc, the temp allocator instance.
extern hkContainerTempAllocator::Allocator DAT_14382a4c8;

struct TimerCollectorArray
{
    hkMonitorStreamAnalyzer::Node* m_data;    // 00
    int m_size;                               // 08
    int m_capacityAndFlags;                   // 0c

    void FUN_141aa83c0();
};

void TimerCollectorArray::FUN_141aa83c0()
{
    hkMonitorStreamAnalyzer::Node* elements = m_data;
    for (int index = m_size - 1; index >= 0; --index)
    {
        elements[index].~Node();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0)
    {
        hkMemoryAllocator& allocator = DAT_14382a4c8;
        allocator.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkMonitorStreamAnalyzer::Node));
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141aa83c0

// @f4 0x141aa8450
namespace f4m_141aa8450 {
// src: PC_PDB_2019 0x141aa8450
class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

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

class hkMonitorStreamFrameInfo
{
public:
	hkStringPtr m_name;
	char m_pad[32];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141aa8450
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x141aa8450
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_141aa8450

// @f4 0x141aa84d0
namespace f4m_141aa84d0 {
// src: PC_PDB_2019 0x141aa84d0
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

struct FrameInfoB
{
	hkStringPtr m_str;
	char m_pad[32];

	~FrameInfoB() {}
};

template <typename T, typename A>
class hkArrayInB
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayInB()
	{
		T* pData = m_data;
		for (int i = m_size - 1; i >= 0; --i)
			pData[i].~T();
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

template <typename T, typename A>
class hkArrayOutB
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOutB();
};

// src: PC_PDB_2019 0x141aa84d0
template <typename T, typename A>
hkArrayOutB<T, A>::~hkArrayOutB()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOutB<hkArrayInB<FrameInfoB, hkContainerHeapAllocator>, hkContainerHeapAllocator>::~hkArrayOutB();
}   // namespace f4m_141aa84d0

// @f4 0x141aa8600
namespace f4m_141aa8600 {
// src: PC_PDB_2019 0x141aa8600

struct hkMemoryAllocator_141aa8600 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* bufAlloc(int32_t& reqNumBytesInOut);
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141aa8600 {
    void** m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

hkArrayBase_141aa8600* target_141aa8600(hkArrayBase_141aa8600* self, hkMemoryAllocator_141aa8600& alloc, const hkArrayBase_141aa8600& other) {
    uint32_t capFlags = self->m_capacityAndFlags;
    int32_t cap = static_cast<int32_t>(capFlags & 0x3FFFFFFFu);
    if (cap < other.m_size) {
        if (static_cast<int32_t>(capFlags) >= 0) {
            alloc.blockFree(self->m_data, cap * 8);
        }
        int32_t req = other.m_size * 8;
        self->m_data = static_cast<void**>(alloc.bufAlloc(req));
        self->m_capacityAndFlags = static_cast<uint32_t>(req / 8);
    }
    int32_t n = other.m_size;
    self->m_size = n;
    void** dst = self->m_data;
    void* const* src = other.m_data;
    for (int32_t i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return self;
}
}   // namespace f4m_141aa8600

// @f4 0x141aa86f0
namespace f4m_141aa86f0 {
class hkMemoryAllocator;

struct hkResult
{
    hkResult() throw() {}
    int m_enum;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

extern hkMemoryAllocator DAT_14382a4d8;     // hkContainerDebugAllocator singleton

struct hkContainerHeapAllocator {};
struct hkContainerDebugAllocator {};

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

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray() throw() { this->m_data = 0; this->m_size = 0; this->m_capacityAndFlags = 0x80000000; }
    T* expandBy(int n);
};

namespace hkMonitorStreamAnalyzer
{
    struct Node
    {
        Node() throw() {}
        float m_value[12];                                  // 0x00
        unsigned int m_count[12];                           // 0x30
        hkArray<Node*, hkContainerHeapAllocator> m_children; // 0x60
        double m_absoluteStartTime;                         // 0x70
        Node* m_parent;                                     // 0x78
        const char* m_name;                                 // 0x80
        unsigned int m_userFlags;                           // 0x88
        unsigned int m_totalCallCountForChildren;           // 0x8c
        unsigned short m_type;                              // 0x90
        unsigned short m_flags;                             // 0x92
    };
}

// src: PC_PDB_2019 0x141aa86f0
template <>
hkMonitorStreamAnalyzer::Node* hkArray<hkMonitorStreamAnalyzer::Node, hkContainerDebugAllocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    this->_reserve(DAT_14382a4d8, oldSize + n);
    hkMonitorStreamAnalyzer::Node* p = this->m_data + this->m_size;
    for (int i = 0; i < n; ++i)
        new (p + i) hkMonitorStreamAnalyzer::Node();
    this->m_size += n;
    return this->m_data + oldSize;
}
}   // namespace f4m_141aa86f0

// @f4 0x141aa88b0
namespace f4m_141aa88b0 {
typedef unsigned __int64 hkUlong;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    bool operator==(hkResultEnum e) const { return m_enum == e; }

    hkResultEnum m_enum;
};

struct hkContainerHeapAllocator;

template<typename KEY>
struct hkMapOperations
{
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    hkResult get(KEY key, VAL* out) const;

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    // Looks key up; on success stores its value in out.
    // src: PC_PDB_2019 0x141aa88b0
    hkResult get(K key, V* out) const
    {
        hkUlong tmp;
        if (m_map.get(hkUlong(key), &tmp) == HK_SUCCESS)
        {
            *out = V(tmp);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

typedef const char* ConstCharPtr;

template hkResult hkPointerMap<ConstCharPtr, unsigned int, hkContainerHeapAllocator>::get(ConstCharPtr key, unsigned int* out) const;
}   // namespace f4m_141aa88b0

// @f4 0x141aa8910
namespace f4m_141aa8910 {
typedef unsigned __int64 hkUlong;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    bool operator==(hkResultEnum e) const { return m_enum == e; }

    hkResultEnum m_enum;
};

struct hkContainerHeapAllocator;

template<typename KEY>
struct hkMapOperations
{
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    hkResult get(KEY key, VAL* out) const;

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    // Looks key up; on success stores its value in out.
    // src: PC_PDB_2019 0x141aa8910
    hkResult get(K key, V* out) const
    {
        hkUlong tmp;
        if (m_map.get(hkUlong(key), &tmp) == HK_SUCCESS)
        {
            *out = V(tmp);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

typedef const void* ConstVoidPtr;
typedef const char* ConstCharPtr;

template hkResult hkPointerMap<ConstVoidPtr, ConstCharPtr, hkContainerHeapAllocator>::get(ConstVoidPtr key, ConstCharPtr* out) const;
}   // namespace f4m_141aa8910

// @f4 0x141aa8b40
namespace f4m_141aa8b40 {
struct Record_141aa8b40 { unsigned char unknown[4]; float key; };

bool FUN_141aa8b40(const Record_141aa8b40* left, const Record_141aa8b40* right)
{
    return !(left->key >= right->key);
}
}   // namespace f4m_141aa8b40

// @f4 0x141aa8b50
namespace f4m_141aa8b50 {
extern uint64_t FUN_1416549e0(uint64_t);
extern uint64_t FUN_141aa0940(uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_141aa0c80(uint64_t);
extern void FUN_141aa6e00(uint64_t, uint64_t);

void FUN_141aa8b50(int64_t argument1,uint64_t argument2)
{
  int value1;
  uint64_t value2;
  uint8_t buffera8 [160];

  value2 = FUN_141aa0940((uint64_t)(buffera8), (uint64_t)(0), (uint64_t)(argument2), (uint64_t)(0));
  FUN_141aa6e00((uint64_t)(argument1), (uint64_t)(value2));
  FUN_141aa0c80((uint64_t)(buffera8));
  value1 = (int)FUN_1416549e0((uint64_t)(argument2));
  *(int *)(argument1 + 0x98) = value1 + 1;
  *(uint64_t *)(argument1 + 0xa0) = 0;
  *(uint32_t *)(argument1 + 0xa8) = 0;
  return;
}
}   // namespace f4m_141aa8b50

// @f4 0x141aa8c30
namespace f4m_141aa8c30 {
void FUN_1417c90b0(void*, void*);

void* FUN_141aa8c30(void* apArg1, void* apArg2)
{
    FUN_1417c90b0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141aa8c30

// @f4 0x141aa8ca0
namespace f4m_141aa8ca0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

struct hkContainerDebugAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerDebugAllocator::s_alloc
extern hkContainerDebugAllocator::Allocator DAT_14382a4d8;

inline hkMemoryAllocator& hkContainerDebugAllocator::get(const void*)
{
    return DAT_14382a4d8;
}


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141aa8ca0
    void pushBack(const T& e)
    {
        this->_pushBack(Allocator::get(this), e);
    }
};

template void hkArray<char, hkContainerDebugAllocator>::pushBack(char const& e);
}   // namespace f4m_141aa8ca0

// @f4 0x141aa8cf0
namespace f4m_141aa8cf0 {
// FUN_141aa8cf0: appends an 8-byte element to an array, growing the buffer through the container allocator first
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

    void FUN_141aa8cf0(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_141aa8cf0(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_141aa8cf0(const uint64_t& t);
}   // namespace f4m_141aa8cf0

// @f4 0x141aa8d50
namespace f4m_141aa8d50 {
struct DestEntry_141aa7930;
class Object_141aaae70;
struct SourceEntry_141aa7930;

struct Object_141aa8d50
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct EntryArray_141aa8d50
{
    Object_141aa8d50* data;
    int32_t size;
    uint32_t capacityBits;
};

extern Object_141aaae70 DAT_14382a4d0;

void FUN_1414d7200(void* lock, void* owner, int size);
void FUN_1414b0180(DestEntry_141aa7930*,const SourceEntry_141aa7930*);

void FUN_141aa8d50(EntryArray_141aa8d50* array, const Object_141aa8d50* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 0x10);

    Object_141aa8d50* slot = &array->data[array->size];
    if (slot != 0)
    {
        FUN_1414b0180((DestEntry_141aa7930*)slot, (const SourceEntry_141aa7930*)entry);
        slot->unk08 = entry->unk08;
    }

    ++array->size;
}
}   // namespace f4m_141aa8d50

// @f4 0x141aa8dc0
namespace f4m_141aa8dc0 {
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
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void pushBack(const T& e);
    void pushBackImpl(const T& e) {
        if (this->m_size == this->getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        ::new (static_cast<void*>(this->m_data + this->m_size)) T(e);
        this->m_size++;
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
class hkMonitorStream { public: struct TimerCommand { const char* m_commandAndMonitor; uint64_t m_time; }; };

// src: PC_PDB_2019 0x141aa8dc0
template <>
void hkArray<hkMonitorStream::TimerCommand, hkContainerHeapAllocator>::pushBack(const hkMonitorStream::TimerCommand& e) {
    pushBackImpl(e);
}
}   // namespace f4m_141aa8dc0

// @f4 0x141aa8e40
namespace f4m_141aa8e40 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d8;
struct Alloc_141aa8e40 {
    static hkMemoryAllocator& get() { return DAT_14382a4d8; }
};
struct Elem_141aa8e40 {
    uint8_t unk00[1];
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

// src: PC_PDB_2019 0x141aa8e40
template <>
hkResult hkArray<Elem_141aa8e40, Alloc_141aa8e40>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_141aa8e40::get(), this, newCap, static_cast<int>(sizeof(Elem_141aa8e40)));
    }
    return hkResult(0);
}
}   // namespace f4m_141aa8e40

// @f4 0x141aa8ea0
namespace f4m_141aa8ea0 {
class hkMemoryAllocator;
extern char DAT_14382a4c8[];   // hkContainerTempAllocator::s_alloc
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqCapacity, int sizeElem);
};
struct hkContainerTempAllocator {
    static hkMemoryAllocator& get() { return *reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4c8); }
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int size);
};
struct hkMonitorStreamAnalyzerPrintByTypeInfo;

// src: PC_PDB_2019 0x141aa8ea0
template <>
hkResult hkArray<hkMonitorStreamAnalyzerPrintByTypeInfo*, hkContainerTempAllocator>::reserve(int n) {
    const int capacity = this->getCapacity();
    if (capacity < n) {
        int cap2 = 2 * capacity;
        int newSize = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(hkContainerTempAllocator::get(), this, newSize, sizeof(hkMonitorStreamAnalyzerPrintByTypeInfo*));
    }
    return HK_SUCCESS;
}
}   // namespace f4m_141aa8ea0

// @f4 0x141aa8f00
namespace f4m_141aa8f00 {
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

class hkContainerHeapAllocator;

enum hkResultEnum
{
    HK_SUCCESS
};

struct hkResult
{
    hkResult(hkResultEnum result) : m_enum(result) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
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
    hkResult reserveExactly(int size);
};

class hkMonitorStreamAnalyzer { public: struct Node; };

// src: PC_PDB_2019 0x141aa8f00
template <>
hkResult hkArray<hkMonitorStreamAnalyzer::Node*, hkContainerHeapAllocator>::reserveExactly(int size)
{
    const int capacityMask = 0x3fffffff;
    if ((m_capacityAndFlags & capacityMask) < size)
        return hkArrayUtil::_reserve(DAT_14382a4d0, this, size, sizeof(hkMonitorStreamAnalyzer::Node*));
    return HK_SUCCESS;
}
}   // namespace f4m_141aa8f00

// @f4 0x141aa8f50
namespace f4m_141aa8f50 {
extern unsigned char DAT_14382a4d8[];
extern "C" void FUN_1414d7200(__int64, __int64, int);

static __forceinline void Help_1(__int64& v1043, __int64 v1004, __int64& v1044)
{
    auto t3 = *(int*)((char*)(v1004) + 8);
    v1043 = (__int64)(t3);
    v1044 = (__int64)(v1043 + (__int64)(*(__int64*)((char*)(v1004))));
    *(unsigned char*)((char*)(v1044)) = (unsigned char)((unsigned char)0);
}

static __forceinline void Help_2(__int64 v1004, __int64& v1024)
{
    __int64 v1023;
    auto t2 = *(__int64*)((char*)(v1004));
    v1023 = (__int64)(*(int*)((char*)(v1004) + 8));
    v1024 = (__int64)(v1023 + (__int64)(t2));
}

__int64 FUN_141aa8f50(__int64 a0)
{
    unsigned int v1006;
    unsigned int v1005;

    __int64 v1008;
    unsigned int v1009;

    __int64 v1024;
    unsigned int v1026;
    unsigned int v1025;
    __int64 v1027;
    unsigned int v1028;

    __int64 v1044;
    __int64 v1004;
    {
        __int64 a0_in1 = a0;
        __int64& v1004_in1 = v1004;
        unsigned int& v1005_in1 = v1005;
        v1004_in1 = (__int64)((__int64)(a0_in1));
        *(unsigned char*)((char*)(*(__int64*)((char*)((__int64)(a0_in1)))) + (__int64)(*(int*)((char*)((__int64)(a0_in1)) + 8)) - 1) = (unsigned char)((unsigned char)32);
        v1005_in1 = (unsigned int)(*(int*)((char*)((__int64)(a0_in1)) + 12));
    }
    v1006 = (unsigned int)(v1005 & (int)1073741823);
    if ((int)*(int*)((signed char*)((__int64)(a0)) + 8) == (int)(v1006)) {
        __int64 v1007;
        v1007 = (__int64)((__int64)(a0));
        v1008 = (__int64)((__int64)DAT_14382a4d8);
        v1009 = (unsigned int)((int)1);
        FUN_1414d7200((__int64)(v1008), (__int64)(v1007), (int)((int)(v1009)));
    }
    {
        __int64 v1004_in1 = v1004;
        __int64& v1024_in1 = v1024;
        __int64 v1023;
        v1023 = (__int64)(*(int*)((char*)(v1004_in1) + 8));
        auto t2 = *(__int64*)((char*)(v1004_in1));
        v1024_in1 = (__int64)(v1023 + (__int64)(t2));
        *(unsigned char*)((char*)(v1024)) = (unsigned char)((unsigned char)32);
    }
    *(int*)((char*)(v1004) + 8) += (unsigned int)1;
    auto t1 = *(int*)((char*)(v1004) + 12);
    v1025 = (unsigned int)(t1);
    v1026 = (unsigned int)(v1025 & (unsigned int)1073741823);
    if ((int)*(int*)((char*)(v1004) + 8) == (int)(v1026)) {
        __int64 v1029;
        v1027 = (__int64)((__int64)DAT_14382a4d8);
        v1028 = (unsigned int)((int)1);
        v1029 = (__int64)(v1004);
        FUN_1414d7200((__int64)(v1027), (__int64)(v1029), (int)((int)(v1028)));
    }
    __int64 v1043;
    Help_1(v1043, v1004, v1044);
    *(int*)(8 + (char*)(v1004)) += (int)1;
    return (__int64)(v1044);
}
}   // namespace f4m_141aa8f50

// @f4 0x141aa8fd0
namespace f4m_141aa8fd0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d8;
struct Alloc_141aa8fd0 {
    static hkMemoryAllocator& get() { return DAT_14382a4d8; }
};
struct Elem_141aa8fd0 {
    uint8_t unk00[1];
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

// src: PC_PDB_2019 0x141aa8fd0
template <>
void hkArray<Elem_141aa8fd0, Alloc_141aa8fd0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141aa8fd0::get(), this, newCap, static_cast<int>(sizeof(Elem_141aa8fd0)));
    }
    m_size = n;
}
}   // namespace f4m_141aa8fd0
