// src/f4staging/f4blk_141800000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <new>
#include <xmmintrin.h>

// @f4 0x14180d030
namespace f4m_14180d030 {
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

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void FUN_14180d030(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_14180d030

// @f4 0x14180d070
namespace f4m_14180d070 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_14180d070(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14180d070

// @f4 0x14180d0c0
namespace f4m_14180d0c0 {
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

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void FUN_14180d0c0(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_14180d0c0

// @f4 0x14180d1c0
namespace f4m_14180d1c0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void FUN_14180ff80(Object*, Object2*);

void* FUN_14180d1c0(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m0;
    apArg2->m8 = apArg1->m8;
    FUN_14180ff80(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14180d1c0

// @f4 0x14180d1f0
namespace f4m_14180d1f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14180ff80(Object*);

Object* FUN_14180d1f0(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        FUN_14180ff80(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14180d1f0

// @f4 0x14180d240
namespace f4m_14180d240 {
void FUN_140003110(void *object);

extern void *DAT_142dcb008;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_14180d240(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142dcb008;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_14180d240

// @f4 0x14180d270
namespace f4m_14180d270 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dcb008[];
void FUN_140003110(Object*, unsigned char);

void* FUN_14180d270(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142dcb008;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_14180d270

// @f4 0x14180d2a0
namespace f4m_14180d2a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* DAT_14382a4d0[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_14180d2a0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(DAT_14382a4d0)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(16)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace f4m_14180d2a0

// @f4 0x14180d320
namespace f4m_14180d320 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(Object*, int);
};

extern int DAT_145b02960;
extern unsigned char DAT_14382a4d0[];
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

Object* FUN_14180d320(Object* apArg1, int apArg2)
{
    int value = apArg1->mc;
    apArg1->m8 = 0;
    if (value >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m0, ((value & 0x3fffffff) + (value & 0x3fffffff) * 2) * 4);
    }
    apArg1->m0 = 0;
    apArg1->mc = 0x80000000;
    if ((apArg2 & 1) != 0)
    {
        Object3* result2 = TlsGetValue(DAT_145b02960);
        result2->m58->vf2(apArg1, 0x10);
    }
    return apArg1;
}
}   // namespace f4m_14180d320

// @f4 0x14180d3a0
namespace f4m_14180d3a0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x17];
    unsigned char m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int DAT_145b02960;
extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142dcafd8[];
void FUN_14180c740(void*);
void FUN_14180c7b0(void*);
void FUN_141810da0(void*, int);
void FUN_141810e30(void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* FUN_14180d3a0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142dcafd8;
    FUN_141810da0(&apArg1->m28, apArg2);
    FUN_14180c740(&apArg1->m28);
    FUN_141810e30(&apArg1->m10);
    FUN_14180c7b0(&apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    if ((apArg2 & 1) != 0)
    {
        int value5 = 0x40;
        if (apArg1->ma != 0xffff)
        {
            value5 = apArg1->ma;
        }
        Object2* result5 = (Object2*)TlsGetValue(DAT_145b02960);
        result5->m58->vf2(apArg1, value5);
    }
    return apArg1;
}
}   // namespace f4m_14180d3a0

// @f4 0x14180d440
namespace f4m_14180d440 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* DAT_14382a4d0[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_14180d440(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(DAT_14382a4d0)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace f4m_14180d440

// @f4 0x14180d4c0
namespace f4m_14180d4c0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x14180d4c0)

struct hkMemoryAllocator_14180d4c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_14180d4c0 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_14180d4c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_14180d4c0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_14180d4c0<Elem_14180d4c0>;
}   // namespace f4m_14180d4c0

// @f4 0x14180d520
namespace f4m_14180d520 {
// src: PC_PDB_2019 0x14180d520

struct hkMemoryAllocator_14180d520 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_14180d520 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_14180d520(hkArrayBase_14180d520* self, hkMemoryAllocator_14180d520* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 12u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_14180d520

// @f4 0x14180d570
namespace f4m_14180d570 {
// src: PC_PDB_2019 0x14180d570

struct hkMemoryAllocator_14180d570 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_14180d570 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_14180d570(hkArrayBase_14180d570* self, hkMemoryAllocator_14180d570* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 20u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_14180d570

// @f4 0x14180d5c0
namespace f4m_14180d5c0 {
// src: PC_PDB_2019 0x141571400 (twin 0x14180d5c0)

extern "C" void* DAT_14382a4d0;

struct hkMemoryAllocator_14180d5c0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_14180d5c0 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~Elem_14180d5c0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14180d5c0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArrayBase_14180d5c0 {
    Elem_14180d5c0* m_data;
    int m_size;
    int m_capacityAndFlags;

    void FUN_14180d5c0(hkMemoryAllocator_14180d5c0& alloc) {
        Elem_14180d5c0* p = m_data;
        for (int i = m_size - 1; i >= 0; --i) {
            p[i].~Elem_14180d5c0();
        }
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(Elem_14180d5c0)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

void call_14180d5c0(hkArrayBase_14180d5c0* a, hkMemoryAllocator_14180d5c0& alloc) {
    a->FUN_14180d5c0(alloc);
}
}   // namespace f4m_14180d5c0

// @f4 0x14180d690
namespace f4m_14180d690 {
class Allocator_14180d690 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

struct Item_14180d690 {
    uint64_t unk00;
    uint64_t unk08;
};

struct ItemList_14180d690 {
    Item_14180d690* data;   // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_14180d690 {
    ItemList_14180d690* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t DAT_14382a4d0[];

static inline Allocator_14180d690* GlobalAllocator_14180d690()
{
    return reinterpret_cast<Allocator_14180d690*>(DAT_14382a4d0);
}

void FUN_14180d690(ListArray_14180d690* array, Allocator_14180d690* allocator)
{
    ItemList_14180d690* lists = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_14180d690& list = lists[index];
        uint32_t capacity = list.capacity;
        list.size = 0;
        if ((int)capacity >= 0)
            GlobalAllocator_14180d690()->Free(list.data, (capacity & 0x3fffffff) * 16);
        list.data = 0;
        list.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        allocator->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_14180d690

// @f4 0x14180d760
namespace f4m_14180d760 {
// src: PC_PDB_2019 0x14180d760
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator DAT_14382a4d0;

struct HashedEdgeValue
{
	char m_pad[12];
};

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

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x14180d760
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

template class hkArrayBase<hkArray<HashedEdgeValue, hkContainerHeapAllocator> >;
}   // namespace f4m_14180d760

// @f4 0x14180d830
namespace f4m_14180d830 {
// Base of the Havok memory allocator hierarchy.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();

    // Allocates (or grows, when oldMem is not null) a block of memory.
    virtual void* blockAlloc(void* oldMem, int oldNumBytes, int* newNumBytes);
};

// Result of a Havok operation: HK_SUCCESS or HK_FAILURE.
struct hkResult
{
    hkResult() : m_result(0) {}
    hkResult(int result) : m_result(result) {}
    hkResult(const hkResult& other) : m_result(other.m_result) {}

    int m_result;
};

namespace hkSortedTreeBase
{
    // Orders tree keys by value.
    struct CompareValues
    {
        bool operator()(const int& a, const int& b) const { return a < b; }
    };
}

namespace hkGeometryProcessingInternals
{
    // Queue entry for one cluster: the cluster's index and the number of clusters merged into it.
    struct ClusterQueueNode
    {
        int m_index;   // +0
        int m_count;   // +4
    };
}

// Binary tree over a fixed node capacity, stored in an array of nodes.
template <typename KEY, typename COMPARE, typename VALUE_TYPE, int SIZE>
class hkSortedTree
{
public:
    struct Node
    {
        KEY m_value;            // +0
        int m_children[2];      // +8
        int m_parent;           // +16
    };
};

// Memory services shared by the array types.
struct hkArrayUtil
{
    // Grows the storage of an array to at least newCapacity elements of sizeElem bytes.
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int newCapacity, int sizeElem);
};

// Growable array: storage pointer, element count and capacity (low 30 bits) plus flags.
template <typename T>
class hkArrayBase
{
public:
    // Adds room for n elements at the end and returns them, zeroed.
    T* _expandBy(hkMemoryAllocator& alloc, int n);

    T*  m_data;             // +0
    int m_size;             // +8
    int m_capacityAndFlags; // +12
};

typedef hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode,
                     hkSortedTreeBase::CompareValues, int, 16>::Node QueueNode;

// src: PC_PDB_2019 0x14180d830
template <typename T>
T* hkArrayBase<T>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    const int oldSize = m_size;
    int newSize = oldSize + n;

    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < newSize)
    {
        capacity *= 2;
        if (newSize < capacity)
            newSize = capacity;
        hkArrayUtil::_reserve(alloc, this, newSize, (int)sizeof(T));
    }

    T* p = m_data + m_size;
    for (long long i = 0; i < n; ++i)
    {
        if (p)
        {
            p->m_value.m_index = 0;
            p->m_value.m_count = 0;
        }
        ++p;
    }

    m_size += n;
    return m_data + oldSize;
}

template class hkArrayBase<QueueNode>;
}   // namespace f4m_14180d830

// @f4 0x14180d8c0
namespace f4m_14180d8c0 {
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
    // src: PC_PDB_2019 0x14180d8c0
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

namespace hkGeometry { 
struct Triangle
{
    uint64_t unk00;
    uint64_t unk08;
};
} 

template hkGeometry::Triangle* hkArrayBase<hkGeometry::Triangle>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_14180d8c0

// @f4 0x14180d930
namespace f4m_14180d930 {
class hkMemoryAllocator;

struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int reqElemSizeInBytes);
};

namespace hkGeometryProcessing {
struct SurfaceSampler {
    struct Element {
        uint64_t m_data;
    };
};
} // namespace hkGeometryProcessing

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getCapacity() const {
        return m_capacityAndFlags & CAPACITY_MASK;
    }

    T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x14180d930
template <>
hkGeometryProcessing::SurfaceSampler::Element&
hkArrayBase<hkGeometryProcessing::SurfaceSampler::Element>::_expandOne(hkMemoryAllocator& alloc)
{
    if (m_size == getCapacity()) {
        hkArrayUtil::_reserveMore(alloc, this, static_cast<int>(sizeof(hkGeometryProcessing::SurfaceSampler::Element)));
    }
    return m_data[m_size++];
}
}   // namespace f4m_14180d930

// @f4 0x14180d980
namespace f4m_14180d980 {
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
    // src: PC_PDB_2019 0x14180d980
    T& _expandOne(hkMemoryAllocator& alloc)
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

namespace hkGeometryProcessingInternals
{
    // An edge hash entry; all fields start invalid (-1).
    struct HashedEdgeValue
    {
        HashedEdgeValue() : m_a(-1), m_b(-1), m_value(-1) {}

        int m_a;
        int m_b;
        int m_value;
    };
}

template hkGeometryProcessingInternals::HashedEdgeValue& hkArrayBase<hkGeometryProcessingInternals::HashedEdgeValue>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace f4m_14180d980

// @f4 0x14180d9f0
namespace f4m_14180d9f0 {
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
    // src: PC_PDB_2019 0x14180d9f0
    T& _expandOne(hkMemoryAllocator& alloc)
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

namespace hkGeometryProcessingInternals
{
    // A cluster-merge candidate (8 bytes, zeroed on construction).
    struct ClusterQueueNode
    {
        ClusterQueueNode() : m_cost(0), m_index(0) {}

        int m_cost;
        int m_index;
    };
}

struct hkSortedTreeBase
{
    struct CompareValues;
};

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

typedef hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::Node ClusterTreeNode;
template ClusterTreeNode& hkArrayBase<ClusterTreeNode>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace f4m_14180d9f0

// @f4 0x14180da50
namespace f4m_14180da50 {
struct HashSlot_14180da50
{
    uint32_t value;
};

struct HashTable_14180da50
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot_14180da50* slot, void* key, HashTable_14180da50* table, int capacity, int mode);

HashSlot_14180da50* FUN_14180da50(HashTable_14180da50* table, HashSlot_14180da50* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, key, table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14180da50

// @f4 0x14180daa0
namespace f4m_14180daa0 {
struct HashSlot_14180da50;
struct HashTable_14180da50;

struct HashSlot_14180daa0
{
    uint32_t value;
};

struct HashTable_14180daa0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_14180da50*, void*, HashTable_14180da50*, int, int);

HashSlot_14180daa0* FUN_14180daa0(HashTable_14180daa0* table, HashSlot_14180daa0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(reinterpret_cast<HashSlot_14180da50*>(slot), key, reinterpret_cast<HashTable_14180da50*>(table), capacity, 0x14);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14180daa0

// @f4 0x14180daf0
namespace f4m_14180daf0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_14180daf0 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x14180daf0
template <>
hkResult hkArrayBase<Elem_14180daf0>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_14180daf0)));
    }
    return hkResult(0);
}
}   // namespace f4m_14180daf0

// @f4 0x14180db40
namespace f4m_14180db40 {
struct HashSlot_14180da50;
struct HashTable_14180da50;

struct HashSlot_14180db40
{
    uint32_t value;
};

struct HashTable_14180db40
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_14180da50*,void*,HashTable_14180da50*,int,int);

HashSlot_14180db40* FUN_14180db40(HashTable_14180db40* table, HashSlot_14180db40* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
        FUN_1414d7140((HashSlot_14180da50*)slot, key, (HashTable_14180da50*)table, capacity, 0x10);
    else
        slot->value = 0;
    return slot;
}
}   // namespace f4m_14180db40

// @f4 0x14180db90
namespace f4m_14180db90 {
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
    // src: PC_PDB_2019 0x14180db90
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

namespace hkGeometryProcessingInternals
{
    struct HashedEdgeValue
    {
        int m_a;
        int m_b;
        int m_value;
    };
}

template void hkArrayBase<hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator> >::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_14180db90

// @f4 0x14180dc90
namespace f4m_14180dc90 {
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
    // src: PC_PDB_2019 0x14180dc90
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

template void hkArrayBase<hkVector4f>::_setSize(hkMemoryAllocator& alloc, int n, hkVector4f const& fill);
}   // namespace f4m_14180dc90
