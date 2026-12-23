// src/f4staging/f4blk_141970000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14197e100
namespace f4m_14197e100 {
// src: PC_PDB_2019 0x0x14197e100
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

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkSignal
{
public:
	void* m_pThis;

	void destroy();
};

struct hkStringMapOperations
{
};

template <typename OPS, typename ALLOC>
class hkCachedHashMap
{
public:
	~hkCachedHashMap();

	char m_pad[24];
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x0x14197e100
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}
namespace hkgpCgoInternal
{
	class VertexInfo
	{
	public:
		~VertexInfo();

		char m_pad[64];
	};
}

struct Elem_14197e100
{
	hkgpCgoInternal::VertexInfo m_data;
};

template void hkArrayUtil::destruct<Elem_14197e100>(Elem_14197e100* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_14197e100

// @f4 0x14197e2c0
namespace f4m_14197e2c0 {
namespace hkgpCgoInternal {
struct EdgeInfo;
}

struct Array_14197e2c0 {
    void* m_data;            // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c

    Array_14197e2c0() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
};

template <typename T, typename NODE, typename INDEX, int N>
class hkSortedTree {
public:
    hkSortedTree(int numNodes);
    void clear(int numNodes);

    Array_14197e2c0 m_nodes;       // 00
    char unk10[0xc];
    unsigned int m_seedX;          // 1c (the pseudo-random generator)
    unsigned int m_seedY;          // 20
    unsigned int m_seedZ;          // 24
    unsigned long long m_seedW;    // 28
};

// src: PC_PDB_2019 0x14197e2c0
// An empty node array (0x80000000: the buffer is not owned), the pseudo-random seeds, then clear(numNodes).
template <>
hkSortedTree<hkgpCgoInternal::EdgeInfo*, hkgpCgoInternal::EdgeInfo, int, 16>::hkSortedTree(int numNodes)
{
    m_seedX = 123456789;
    m_seedY = 234567891;
    m_seedZ = 345678912;
    m_seedW = 456789123;
    clear(numNodes);
}
}   // namespace f4m_14197e2c0

// @f4 0x14197e320
namespace f4m_14197e320 {
struct Config
{
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint32_t f20;
    uint32_t f24;
    uint32_t f28;
    uint32_t f2c;
    uint16_t f30;
    uint8_t f32;
    uint8_t pad33;
    uint8_t pad34[0x4];
    uint64_t f38;
    uint32_t f40;
    uint32_t f44;
    uint32_t f48;
    uint32_t f4c;
};

struct HkArrayS
{
    void* data;
    uint32_t size;
    uint32_t cap;
};

struct TreeS
{
    void* f0;
    uint32_t f8;
    uint32_t fc;
    uint8_t pad10[0xc];
    uint32_t f1c;
    uint32_t f20;
    uint32_t f24;
    uint64_t f28;
};

struct Obj
{
    Config config;
    void* cstMetric;
    void* geometry;
    uint8_t topology[0x90];
    HkArrayS vertices;
    HkArrayS triangles;
    HkArrayS edgesStorage;
    TreeS edgesTree;
    HkArrayS invalidEdges;
    HkArrayS sets;
    uint8_t jobQueue[0xa8];
    uint8_t lock[0x28];
};

void FUN_14174e170(void*, int);
void FUN_141978040(void*);
void FUN_14197f000(void*, int);
void FUN_1419edfb0(void*, int);

void* FUN_14197e320(void* p)
{
    Config* c = (Config*)p;

    int clearArg = 0;
    c->f08 = 0x7f7fffee;
    c->f10 = 0x7f7fffee;
    c->f18 = 0x40490fdb;
    ((uint64_t*)&c->f24)[0] = 0x33d6bf95;
    Obj* o = (Obj*)p;
    (&c->f00)[0] = 0;
    c->f20 = 0;
    c->f2c = 0x1000000;
    c->f30 = 0;
    c->f32 = 0;
    c->f38 = 0;
    c->f40 = 8;
    (&c->f44)[0] = 0xb8d1b717;
    (&c->f48)[0] = 0x3727c5ac;
    c->f4c = 0x101;
    (&o->cstMetric)[0] = 0;
    FUN_141978040(o->topology);
    o->vertices.data = 0;
    o->vertices.size = 0;
    o->vertices.cap = 0x80000000;
    TreeS* t = &o->edgesTree;
    o->triangles.data = 0;
    o->triangles.size = 0;
    (&o->triangles.cap)[0] = 0x80000000;
    o->edgesStorage.data = 0;
    o->edgesStorage.size = 0;
    o->edgesStorage.cap = 0x80000000;
    t->f0 = 0;
    (&t->f8)[0] = 0;
    (&t->fc)[0] = 0x80000000;

    t->f1c = 0x75bcd15;
    t->f20 = 0xdfb38d3;
    t->f24 = 0x149aa440;

    t->f28 = 0x1b3a0c83;
    FUN_14197f000(t, clearArg);
    o->invalidEdges.data = 0;
    o->invalidEdges.size = 0;
    (&o->invalidEdges.cap)[0] = 0x80000000;
    o->sets.data = 0;
    o->sets.size = 0;
    o->sets.cap = 0x80000000;
    FUN_1419edfb0(o->jobQueue, -1);
    FUN_14174e170(o->lock, 0);
    return o;
}
}   // namespace f4m_14197e320

// @f4 0x14197e470
namespace f4m_14197e470 {
// The heap every array's block comes from: an object with a virtual free entry.
class Object_14197e470 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t DAT_14382a4d0;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray_14197e470 {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void FUN_14197e470(PointerArray_14197e470* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object_14197e470* allocator = reinterpret_cast<Object_14197e470*>(&DAT_14382a4d0);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_14197e470

// @f4 0x14197e4d0
namespace f4m_14197e4d0 {
// src: PC_PDB_2019 0x14197e4d0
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

namespace hkgpCgoInternal
{
	struct EdgeInfo
	{
	public:
		char m_pad[48];
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x14197e4d0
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
template hkArray<hkgpCgoInternal::EdgeInfo, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_14197e4d0

// @f4 0x14197e530
namespace f4m_14197e530 {
// The heap every array's block comes from: an object with a virtual free entry.
class Object_14197e530 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t DAT_14382a4d0;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray_14197e530 {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void FUN_14197e530(PointerArray_14197e530* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object_14197e530* allocator = reinterpret_cast<Object_14197e530*>(&DAT_14382a4d0);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_14197e530

// @f4 0x14197e590
namespace f4m_14197e590 {
// src: PC_PDB_2019 0x14197e590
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

struct Elem_14197e590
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

// src: PC_PDB_2019 0x14197e590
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
template hkArray<Elem_14197e590, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_14197e590

// @f4 0x14197e5f0
namespace f4m_14197e5f0 {
// The heap every array's block comes from: an object with a virtual free entry.
class Object_14197e5f0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t DAT_14382a4d0;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray_14197e5f0 {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void FUN_14197e5f0(PointerArray_14197e5f0* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object_14197e5f0* allocator = reinterpret_cast<Object_14197e5f0*>(&DAT_14382a4d0);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_14197e5f0

// @f4 0x14197e650
namespace f4m_14197e650 {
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
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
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
namespace hkgpCgoInternal { struct TriangleInfo { uint64_t m_a, m_b, m_c, m_d, m_e, m_f, m_g, m_h; }; }

// src: PC_PDB_2019 0x14197e650
template hkArray<hkgpCgoInternal::TriangleInfo, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_14197e650

// @f4 0x14197e6b0
namespace f4m_14197e6b0 {
// src: PC_PDB_2019 0x14197e6b0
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

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

namespace hkgpCgoInternal
{
	class VertexInfo
	{
	public:
		~VertexInfo();

		char m_pad[64];
	};
}

template <typename T, typename A>
class hkArray_14197e6b0
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray_14197e6b0();
};

template <typename T, typename A>
hkArray_14197e6b0<T, A>::~hkArray_14197e6b0()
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
template hkArray_14197e6b0<hkgpCgoInternal::VertexInfo, hkContainerHeapAllocator>::~hkArray_14197e6b0();
}   // namespace f4m_14197e6b0

// @f4 0x14197e7a0
namespace f4m_14197e7a0 {
class hkContainerAllocator
{
public:
    virtual void* blockAlloc(int bytes);
    virtual void blockFree(void* block, int bytes);
    virtual void* bufAlloc(int& bytes);
    virtual void* bufRealloc(void* block, int oldBytes, int& newBytes);
    virtual void bufFree(void* block, int bytes);
};

extern hkContainerAllocator DAT_14382a4d0;
static hkContainerAllocator& getAllocator() { return DAT_14382a4d0; }

struct EdgeInfo { char bytes[24]; };

struct hkSortedTree_EdgeInfo
{
    EdgeInfo* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkSortedTree_EdgeInfo();
};

// src: PC_PDB_2019 0x14197e7a0
hkSortedTree_EdgeInfo::~hkSortedTree_EdgeInfo()
{
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        getAllocator().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(EdgeInfo));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14197e7a0

// @f4 0x14197e800
namespace f4m_14197e800 {
struct Allocator {
    virtual void f0() {}
    virtual void f1() {}
    virtual void f2() {}
    virtual void f3() {}
    virtual void Free(void* ptr, int size) {}
};

extern "C" void* DAT_14382a4d0;

template <typename T>
struct hkArray {
    T* data;
    int32_t size;
    int32_t capacityAndFlags;

    ~hkArray() throw() {
        size = 0;
        if (capacityAndFlags >= 0) {
            ((Allocator*)&DAT_14382a4d0)->Free(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        }
        data = 0;
        capacityAndFlags = (int32_t)0x80000000;
    }
};

struct Object {
    hkArray<int32_t> arr0;
    hkArray<int64_t> arr1;
    hkArray<int32_t> arr2;

    void FUN_14197e800();
};

void Object::FUN_14197e800()
{
    arr2.~hkArray();
    arr1.~hkArray();
    arr0.~hkArray();
}
}   // namespace f4m_14197e800

// @f4 0x14197eaf0
namespace f4m_14197eaf0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_14197eaf0(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x40));
  }
  return;
}
}   // namespace f4m_14197eaf0

// @f4 0x14197eb40
namespace f4m_14197eb40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;   // hkMemoryRouter TLS slot
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap;   // 58
};
namespace hkgpCgoInternal {
struct VertexInfo {
    ~VertexInfo();
    void operator delete(void* p, size_t nbytes) {
        if (p)
            hkMemoryRouter::getInstance().heap().blockFree(p, static_cast<int>(nbytes));
    }
    void* FUN_14197eb40(unsigned flags);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};
}

using namespace hkgpCgoInternal;

// src: PC_PDB_2019 0x14197eb40
void* VertexInfo::FUN_14197eb40(unsigned flags) {
    this->~VertexInfo();
    if (flags & 1)
        VertexInfo::operator delete(this, sizeof(VertexInfo));
    return this;
}
}   // namespace f4m_14197eb40

// @f4 0x14197eb90
namespace f4m_14197eb90 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_14197eb90(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_14197eb90

// @f4 0x14197ebf0
namespace f4m_14197ebf0 {
// src: PC_PDB_2019 0x0x14197ebf0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;
extern hkContainerTempAllocator DAT_14382a4c8;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

struct Elem_14197ebf0
{
	char m_pad[48];
};

template <typename T>
class hkArrayBase_14197ebf0
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

template <typename T>
void hkArrayBase_14197ebf0<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template class hkArrayBase_14197ebf0<Elem_14197ebf0>;
}   // namespace f4m_14197ebf0

// @f4 0x14197ec40
namespace f4m_14197ec40 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_14197ec40(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_14197ec40

// @f4 0x14197eca0
namespace f4m_14197eca0 {
// src: PC_PDB_2019 0x0x14197eca0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;
extern hkContainerTempAllocator DAT_14382a4c8;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

struct Elem_14197eca0
{
	char m_pad[24];
};

template <typename T>
class hkArrayBase_14197eca0
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

template <typename T>
void hkArrayBase_14197eca0<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template class hkArrayBase_14197eca0<Elem_14197eca0>;
}   // namespace f4m_14197eca0

// @f4 0x14197ecf0
namespace f4m_14197ecf0 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_14197ecf0(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_14197ecf0

// @f4 0x14197ed50
namespace f4m_14197ed50 {
// src: PC_PDB_2019 0x0x14197ed50
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;
extern hkContainerTempAllocator DAT_14382a4c8;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

struct Elem_14197ed50
{
	char m_pad[64];
};

template <typename T>
class hkArrayBase_14197ed50
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

template <typename T>
void hkArrayBase_14197ed50<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template class hkArrayBase_14197ed50<Elem_14197ed50>;
}   // namespace f4m_14197ed50

// @f4 0x14197edb0
namespace f4m_14197edb0 {
// src: PC_PDB_2019 0x14197edb0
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

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

namespace hkgpCgoInternal
{
	class VertexInfo
	{
	public:
		~VertexInfo();

		char m_pad[64];
	};
}

template <typename T>
class hkArrayBase_14197edb0
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

template <typename T>
void hkArrayBase_14197edb0<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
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
template class hkArrayBase_14197edb0<hkgpCgoInternal::VertexInfo>;
}   // namespace f4m_14197edb0

// @f4 0x14197ee40
namespace f4m_14197ee40 {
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
    // src: PC_PDB_2019 0x14197ee40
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

template EdgeTreeNode* hkArrayBase<EdgeTreeNode>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_14197ee40

// @f4 0x14197eeb0
namespace f4m_14197eeb0 {
// src: PC_PDB_2019 0x14197eeb0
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

struct Unnamed_14197eeb0
{
	char m_pad[24];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x14197eeb0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<Unnamed_14197eeb0>;
}   // namespace f4m_14197eeb0

// @f4 0x14197ef00
namespace f4m_14197ef00 {
struct HashSlot_14197bf10;
struct HashTable_14197bf10;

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
void FUN_1414d7140(HashSlot_14197bf10*,void*,HashTable_14197bf10*,int,int);

HashSlot* FUN_14197ef00(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_14197bf10*)slot, key, (HashTable_14197bf10*)table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14197ef00

// @f4 0x14197efb0
namespace f4m_14197efb0 {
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
    void clear();
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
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
namespace hkgpCgoInternal { struct VertexInfo { ~VertexInfo(); uint64_t data[8]; }; }

// src: PC_PDB_2019 0x14197efb0
template <>
void hkArrayBase<hkgpCgoInternal::VertexInfo>::clear() {
    hkgpCgoInternal::VertexInfo* p = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        p[i].~VertexInfo();
    m_size = 0;
}
}   // namespace f4m_14197efb0
