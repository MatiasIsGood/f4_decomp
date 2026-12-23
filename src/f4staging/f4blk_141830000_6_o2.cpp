// src/f4staging/f4blk_141830000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <new>

// @f4 0x141836070
namespace f4m_141836070 {
class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

extern hkMemoryAllocator DAT_14382a4d0;  // hkContainerHeapAllocator::s_alloc

inline hkMemoryAllocator& getAllocator_141836070()
{
    return DAT_14382a4d0;
}

struct Element_141836070 {
    char bytes[0x20];
};

struct Array_141836070 {
    Element_141836070* m_data;   // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: PC_PDB_2019 0x141836070 (hkArray<weldVerticesVirtualNs::VertexRef,hkContainerHeapAllocator>::hkArray<weldVerticesVirtualNs::VertexRef,hkContainerHeapAllocator>)
// An array of n elements: a buffer from the container allocator (its capacity is what the allocator gave), or empty for 0.
Array_141836070* FUN_141836070(Array_141836070* array, int n)
{
    array->m_data = 0;
    array->m_size = 0;
    array->m_capacityAndFlags = 0x80000000;
    int size = n;
    Element_141836070* data = 0;
    if (n) {
        int numBytes = n * (int)sizeof(Element_141836070);
        data = (Element_141836070*)getAllocator_141836070().bufAlloc(numBytes);
        n = numBytes / (int)sizeof(Element_141836070);
    }
    array->m_size = size;
    array->m_data = data;
    array->m_capacityAndFlags = n ? n : 0x80000000;
    return array;
}
}   // namespace f4m_141836070

// @f4 0x1418360f0
namespace f4m_1418360f0 {
class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

extern hkMemoryAllocator DAT_14382a4c8;  // hkContainerTempAllocator::s_alloc

inline hkMemoryAllocator& getAllocator_1418360f0()
{
    return DAT_14382a4c8;
}

struct Element_1418360f0 {
    char bytes[0x10];
};

struct Array_1418360f0 {
    Element_1418360f0* m_data;   // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: PC_PDB_2019 0x1418360f0 (hkArray<triInfo,hkContainerTempAllocator>::hkArray<triInfo,hkContainerTempAllocator>)
// An array of n elements: a buffer from the container allocator (its capacity is what the allocator gave), or empty for 0.
Array_1418360f0* FUN_1418360f0(Array_1418360f0* array, int n)
{
    array->m_data = 0;
    array->m_size = 0;
    array->m_capacityAndFlags = 0x80000000;
    int size = n;
    Element_1418360f0* data = 0;
    if (n) {
        int numBytes = n * (int)sizeof(Element_1418360f0);
        data = (Element_1418360f0*)getAllocator_1418360f0().bufAlloc(numBytes);
        n = numBytes / (int)sizeof(Element_1418360f0);
    }
    array->m_size = size;
    array->m_data = data;
    array->m_capacityAndFlags = n ? n : 0x80000000;
    return array;
}
}   // namespace f4m_1418360f0

// @f4 0x141836230
namespace f4m_141836230 {
// src: PC_PDB_2019 0x140060630 (twin 0x141836230)

struct hkMemoryAllocator_141836230 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141836230 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141836230 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141836230*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141836230<Elem_141836230>;
}   // namespace f4m_141836230

// @f4 0x141836290
namespace f4m_141836290 {
// src: PC_PDB_2019 0x141836290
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

struct Inner24_1418359a0
{
	char m_pad[24];
};

class ArrInner_1418359a0
{
public:
	Inner24_1418359a0* m_data;
	int m_size;
	int m_capacityAndFlags;

	~ArrInner_1418359a0() throw()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = DAT_14382a4d0;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(Inner24_1418359a0));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

class ArrInt_1418359a0
{
public:
	int* m_data;
	int m_size;
	int m_capacityAndFlags;

	~ArrInt_1418359a0() throw()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = DAT_14382a4d0;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(int));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct Elem_1418359a0
{
	char m_pad0[8];
	ArrInner_1418359a0 m_inner;
	ArrInt_1418359a0 m_ints;
	char m_pad1[0x10];
};


template <typename T, typename A>
class hkArray_141836290
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray_141836290();
};

// src: PC_PDB_2019 0x141836290
template <typename T, typename A>
hkArray_141836290<T, A>::~hkArray_141836290()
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
template hkArray_141836290<Elem_1418359a0, hkContainerHeapAllocator>::~hkArray_141836290();
}   // namespace f4m_141836290

// @f4 0x141836390
namespace f4m_141836390 {
// hkArray<hkGeometryUtils::Node, hkContainerTempAllocator>::~hkArray
// src: PDB 1.10.155


namespace hkGeometryUtils
{
    struct Node
    {
        float m_position[4];
        uint32_t m_flags;
        uint32_t m_index;

        ~Node();
    };
}

class hkTempAllocator
{
public:
    virtual ~hkTempAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkTempAllocator DAT_14382a4c8;

class hkArray
{
public:
    hkGeometryUtils::Node* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_141836390(hkArray* array)
{
    hkGeometryUtils::Node* data = array->m_data;

    for (int i = array->m_size - 1; i >= 0; --i)
    {
        data[i].~Node();
    }

    array->m_size = 0;

    if (array->m_capacityAndFlags >= 0)
    {
        hkTempAllocator& allocator = DAT_14382a4c8;
        allocator.bufFree(array->m_data, (array->m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkGeometryUtils::Node));
    }

    array->m_data = 0;
    array->m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_141836390

// @f4 0x141836410
namespace f4m_141836410 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141836410)

struct hkMemoryAllocator_141836410 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141836410 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_141836410 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141836410() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141836410*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141836410<Elem_141836410>;
}   // namespace f4m_141836410

// @f4 0x141836470
namespace f4m_141836470 {
// src: PC_PDB_2019 0x140060630 (twin 0x141836470)

struct hkMemoryAllocator_141836470 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141836470 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141836470 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141836470*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141836470<Elem_141836470>;
}   // namespace f4m_141836470

// @f4 0x1418364d0
namespace f4m_1418364d0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418364d0)

struct hkMemoryAllocator_1418364d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_1418364d0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1418364d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418364d0*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418364d0<Elem_1418364d0>;
}   // namespace f4m_1418364d0

// @f4 0x141836590
namespace f4m_141836590 {
extern unsigned char DAT_14382a4d0[];

class hkMemoryAllocator
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void bufFree(void* p, int numBytes);
};

template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate()
    {
        int capacityAndFlags = m_capacityAndFlags;
        m_size = 0;
        if (capacityAndFlags >= 0)
        {
            reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0)->bufFree(m_data, (capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

namespace hkGeometryUtils
{

namespace Node
{

struct Triangle
{
    uint8_t data[24];
};

struct Edge
{
    unsigned int m_endpointIndex;
    uint8_t pad04[4];
    hkArray<Triangle> m_triangles;
    hkArray<unsigned int> m_triangleIndices;
    int m_numIncoming;
    int m_numOutgoing;
    bool m_nonManifold;
    bool m_inconsistentWinding;
    bool m_processed;

    ~Edge();
};

// src: PC_PDB_2019 0x141836590
Edge::~Edge()
{
    m_triangleIndices.clearAndDeallocate();
    m_triangles.clearAndDeallocate();
}

}

}
}   // namespace f4m_141836590

// @f4 0x141836620
namespace f4m_141836620 {
// src: PC_PDB_2019 0x141836620
//
// Destroys a geometry node: every edge's two arrays are released in reverse
// element order through the global heap allocator, then the edge block itself.

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int);
    virtual void blockFree(void*,int);
    virtual void* bufAlloc(int&);
    virtual void bufFree(void*,int);
};
extern hkMemoryAllocator DAT_14382a4d0;
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };

template <class T>
class hkArray {
public:
    T* m_data;              // +0x00
    int m_size;             // +0x08
    int m_capacityAndFlags; // +0x0C

    void clearAndDeallocate(hkMemoryAllocator& allocator) {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            allocator.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * (int)sizeof(T));
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

namespace hkGeometryUtils {
    struct EdgeRef {
        unsigned __int64 m_value0;   // +0x00
        unsigned __int64 m_value1;   // +0x08
        unsigned __int64 m_value2;   // +0x10
    };

    struct Edge {
        unsigned __int64 m_unknown00;        // +0x00  not touched by the destructor
        hkArray<EdgeRef> m_references;       // +0x08  destroyed second
        hkArray<unsigned int> m_indices;     // +0x18  destroyed first
        unsigned __int64 m_unknown28;        // +0x28  not touched by the destructor
        unsigned __int64 m_unknown30;        // +0x30  not touched by the destructor

        void clear() {
            m_indices.clearAndDeallocate(hkContainerHeapAllocator::get());
            m_references.clearAndDeallocate(hkContainerHeapAllocator::get());
        }
    };

    struct Node {
        unsigned int m_vertexIndex;   // +0x00
        unsigned int m_pad04;         // +0x04
        hkArray<Edge> m_edges;        // +0x08

        ~Node();
    };
}

hkGeometryUtils::Node::~Node()
{
    Edge* edges = m_edges.m_data;
    for (int i = m_edges.m_size - 1; i >= 0; --i)
        edges[i].clear();
    m_edges.clearAndDeallocate(hkContainerHeapAllocator::get());
}
}   // namespace f4m_141836620

// @f4 0x141836730
namespace f4m_141836730 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141836730(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x38));
  }
  return;
}
}   // namespace f4m_141836730

// @f4 0x141836770
namespace f4m_141836770 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void FUN_141836770(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141836770

// @f4 0x141836940
namespace f4m_141836940 {
class hkMemoryAllocator;

struct hkResult
{
    hkResult() {}

    int m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

namespace hkGeometryUtils
{
struct Node
{
    struct Triangle
    {
        int m_indices[3];
        int m_edgeIds[3];
    };
};
}

template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            const int cap2 = 2 * capacity;
            const int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

namespace hkArrayUtilHelpers
{
template <typename T>
inline void copy(T* dst, const T* src, int n)
{
    for (int i = 0; i < n; ++i)
    {
        dst[i] = src[i];
    }
}

template <typename T>
inline void constructWithArray(T* t, int n, const T* tcopy)
{
    for (int i = 0; i < n; ++i)
    {
        new (t + i) T(tcopy[i]);
    }
}
}

typedef hkArray<hkGeometryUtils::Node::Triangle, hkContainerHeapAllocator> TriangleArray;

// src: PC_PDB_2019 0x141836940
template <>
TriangleArray& TriangleArray::operator=(const TriangleArray& a)
{
    const int newSize = a.getSize();
    const int copiedSize = (newSize > m_size) ? m_size : newSize;

    _reserve(hkContainerHeapAllocator::get(), newSize);

    hkArrayUtilHelpers::copy(m_data, a.m_data, copiedSize);
    hkArrayUtilHelpers::constructWithArray(m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize);

    m_size = newSize;
    return *this;
}
}   // namespace f4m_141836940

// @f4 0x141836b40
namespace f4m_141836b40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141836590(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141836b40(void* self, uint32_t flags) {
    FUN_141836590(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x38);
    }
    return self;
}
}   // namespace f4m_141836b40

// @f4 0x141836b90
namespace f4m_141836b90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141836620(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141836b90(void* self, uint32_t flags) {
    FUN_141836620(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141836b90

// @f4 0x141836be0
namespace f4m_141836be0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141836be0)

struct hkMemoryAllocator_141836be0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141836be0 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_141836be0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141836be0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141836be0<Elem_141836be0>;
}   // namespace f4m_141836be0

// @f4 0x141836d40
namespace f4m_141836d40 {
// src: PC_PDB_2019 0x141836d40
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkSignal
{
public:
	void destroy();
};

namespace hkGeometryUtils
{
	class Node
	{
	public:
		~Node();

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

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141836d40
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkGeometryUtils::Node>;
}   // namespace f4m_141836d40

// @f4 0x141836dd0
namespace f4m_141836dd0 {
// src: PC_PDB_2019 0x141836dd0

struct hkMemoryAllocator_141836dd0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141836dd0 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_141836dd0(hkArrayBase_141836dd0* self, hkMemoryAllocator_141836dd0* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_141836dd0

// @f4 0x141836e20
namespace f4m_141836e20 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141836e20)

struct hkMemoryAllocator_141836e20 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141836e20 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_141836e20 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141836e20& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141836e20<Elem_141836e20>;
}   // namespace f4m_141836e20

// @f4 0x141836e80
namespace f4m_141836e80 {
// src: PC_PDB_2019 0x141836e80

// One triangle of a Havok geometry: three vertex indices and a flag word.
struct triInfo
{
    int m_vertexIndex[3];
    int m_flags;
};

class hkMemoryAllocator
{
public:
    virtual void vtable00() = 0;
    virtual void vtable08() = 0;
    virtual void vtable10() = 0;
    virtual void vtable18() = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    m_size = 0;

    if (m_capacityAndFlags >= 0)
    {
        alloc.blockFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    }

    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template class hkArrayBase<triInfo>;
}   // namespace f4m_141836e80

// @f4 0x141836ee0
namespace f4m_141836ee0 {
struct ItemArray_141837cd0;

struct Item_141836ee0
{
    uint64_t unk00;             
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
    uint64_t unk20;             
    uint64_t unk28;             
    uint64_t unk30;             
};

struct ItemArray_141836ee0
{
    Item_141836ee0* data;       
    int32_t size;               
    uint32_t capacityBits;      
};
void FUN_1414d7200(void*,ItemArray_141837cd0*,int);
void FUN_141834c30(void*,void*);

void FUN_141836ee0(ItemArray_141836ee0* array, void* owner, const Item_141836ee0* source)
{
    uint32_t capacity = array->capacityBits & 0x3fffffff;
    if (array->size == (int32_t)capacity)
        FUN_1414d7200(owner, (ItemArray_141837cd0*)array, 0x38);

    Item_141836ee0* slot = array->data + array->size;
    if (slot != 0)
        FUN_141834c30((void*)slot, (void*)source);

    array->size++;
}
}   // namespace f4m_141836ee0

// @f4 0x141836f40
namespace f4m_141836f40 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

void* FUN_1414d7200(void*, Object*, int);
void* FUN_141834580(void*, void*);

void FUN_141836f40(Object* apArg1, void* apArg2, void* apArg3)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        FUN_1414d7200(apArg2, apArg1, 0x18);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24) != 0)
    {
        FUN_141834580((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24, apArg3);
    }
    ++apArg1->m8;
}
}   // namespace f4m_141836f40

// @f4 0x141836fa0
namespace f4m_141836fa0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
};

struct Object3
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
};

void FUN_1414d7200(void*, Object*, int);

void FUN_141836fa0(Object* apArg1, void* apArg2, Object2* apArg3)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        FUN_1414d7200(apArg2, apArg1, 0x18);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24);
        sub->m0 = apArg3->m0;
        sub->m4 = apArg3->m4;
        sub->m8 = apArg3->m8;
        sub->mc = apArg3->mc;
        sub->m10 = apArg3->m10;
        sub->m14 = apArg3->m14;
    }
    ++apArg1->m8;
}
}   // namespace f4m_141836fa0
