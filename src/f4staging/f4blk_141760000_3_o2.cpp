// src/f4staging/f4blk_141760000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include <new>
#include <intrin.h>

// @f4 0x1417633b0
namespace f4m_1417633b0 {
// src: PC_PDB_2019 0x1417633b0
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

struct Elem_1417633b0
{
	char m_pad[88];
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

// src: PC_PDB_2019 0x1417633b0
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
template hkArray<Elem_1417633b0, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_1417633b0

// @f4 0x141763410
namespace f4m_141763410 {
// src: PC_PDB_2019 0x141763410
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

class Unnamed_141763410;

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

// src: PC_PDB_2019 0x141763410
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x141763410
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<Unnamed_141763410, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141763410

// @f4 0x141763470
namespace f4m_141763470 {
// The interface of a Havok memory allocator.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

// The allocator of Havok's containers: the heap allocator.
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
    void bufFree(void* p, int numBytes) { get().bufFree(p, numBytes); }
};

template <class T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray()
    {
        this->clear();
        if ((this->m_capacityAndFlags & this->DONT_DEALLOCATE_FLAG) == 0)
            Allocator().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = this->DONT_DEALLOCATE_FLAG;
    }
};

class hkTaskQueue {
public:
    struct PrioritizedTask {
        void* task;
    };
};

// src: PC_PDB_2019 0x141763470
template hkArray<hkTaskQueue::PrioritizedTask, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141763470

// @f4 0x1417634d0
namespace f4m_1417634d0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1417634d0)

struct hkMemoryAllocator_1417634d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1417634d0 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_1417634d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1417634d0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417634d0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417634d0<Elem_1417634d0>;
}   // namespace f4m_1417634d0

// @f4 0x141763570
namespace f4m_141763570 {
// src: PC_PDB_2019 0x141763570

class MemoryAllocator {
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Free(void* p, int size);
};

extern char DAT_14382a4d0[];
extern void FUN_1417637f0(void* element);

class FreeListElement {
public:
    char m_pad[0x4c];
    unsigned char m_flag;
    char m_rest[0x0b];
};

class ElementArray {
public:
    FreeListElement* m_data;
    int m_size;
    int m_capacityAndFlags;

    void ClearAndDeallocate();
};

inline void ElementArray::ClearAndDeallocate() {
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        MemoryAllocator* allocator = reinterpret_cast<MemoryAllocator*>(DAT_14382a4d0);
        allocator->Free(m_data,
            (m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(FreeListElement)));
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}

class FreeListArray {
public:
    ElementArray m_elements;
    int m_firstFree;
};

void FUN_141763570(FreeListArray* self) {
    for (int i = 0; i < self->m_elements.m_size; ++i) {
        FreeListElement* element = &self->m_elements.m_data[i];
        if (element->m_flag == 0)
            FUN_1417637f0(element);
    }
    self->m_elements.ClearAndDeallocate();
}
}   // namespace f4m_141763570

// @f4 0x141763600
namespace f4m_141763600 {
// src: PC_PDB_2019 0x140060630 (twin 0x141763600)

struct hkMemoryAllocator_141763600 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141763600 {
    uint64_t f;
};

template <typename T>
struct hkArray_141763600 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141763600*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141763600<Elem_141763600>;
}   // namespace f4m_141763600

// @f4 0x141763680
namespace f4m_141763680 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object3
{
    void* m0;
    int m8;
    uint32_t mc;
};

struct Object
{
    void* m0;
    uint8_t pad8[0x8];
    void* m10;
    int m18;
    int m1c;
    uint8_t pad20[0x48];
    unsigned char m68;
    uint8_t pad69[0x7];
    void* m70;
    void* m78;
    int m80;
    int m84;
    bool m88;
    uint8_t pad89[0x27];
    void* mb0;
    uint8_t padb8[0x10];
    unsigned char mc8;
    void FUN_141763680();
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

struct Object4
{
    uint8_t pad0[0x4c];
    unsigned char m4c;
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_14382a4d0[];
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);
void FUN_1417637f0(void* apArg1);
void FUN_1418e72c0(void* apArg1);

static inline void deallocate(Object3* arr, int elemSize)
{
    int cap = arr->mc;
    if (cap >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(arr->m0, (cap & 0x3fffffff) * elemSize);
    }
    arr->m0 = 0;
    arr->mc = 0x80000000;
}

static inline void clearAndDeallocate(Object3* arr, int elemSize)
{
    int cap = arr->mc;
    arr->m8 = 0;
    if (cap >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(arr->m0, (cap & 0x3fffffff) * elemSize);
    }
    arr->m0 = 0;
    arr->mc = 0x80000000;
}

void Object::FUN_141763680()
{
    Object* apArg1 = this;
    FUN_1418e72c0((uint8_t*)apArg1 + 0xd0);
    FUN_1418e72c0(&apArg1->mc8);
    void* vtbl = DAT_142c4a7c0;
    (&apArg1->mb0)[0] = vtbl;
    DeleteCriticalSection(&apArg1->m88);
    clearAndDeallocate((Object3*)&apArg1->m78, 8);
    Object3* rdi = (Object3*)((char*)apArg1 + 0x68);
    clearAndDeallocate(rdi, 8);
    int esi = 7;
    do
    {
        rdi = (Object3*)(((uint8_t*)rdi) - 8);
        FUN_1418e72c0(rdi);
        --esi;
    } while (esi >= 0);
    for (int i = 0; i < apArg1->m18; ++i)
    {
        Object4* sub2 = (Object4*)((uint8_t*)apArg1->m10 + (__int64)i * 0x58);
        if (!sub2->m4c)
        {
            FUN_1417637f0(sub2);
        }
    }
    apArg1->m18 = 0;
    deallocate((Object3*)&apArg1->m10, 0x58);
    (&apArg1->m0)[0] = vtbl;
}
}   // namespace f4m_141763680

// @f4 0x1417637f0
namespace f4m_1417637f0 {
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

struct hkTaskSchedulerTaskInfo
{
    uint8_t data[24];
};

template <typename T>
struct hkTaskSchedulerArray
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

struct hkTaskSchedulerHandle
{
    uint16_t value;
};

class hkTaskScheduler
{
public:
    hkTaskSchedulerArray<hkTaskSchedulerTaskInfo> m_taskInfos;
    hkTaskSchedulerArray<hkTaskSchedulerHandle> m_children;
    hkTaskSchedulerArray<hkTaskSchedulerHandle> m_availableTasks;
    int m_nextTask;
    int m_numAvailableTasks;
    unsigned int m_numUnfinishedTasks;

    ~hkTaskScheduler();
};

// src: PC_PDB_2019 0x1417637f0
hkTaskScheduler::~hkTaskScheduler()
{
    m_availableTasks.clearAndDeallocate();
    m_children.clearAndDeallocate();
    m_taskInfos.clearAndDeallocate();
}
}   // namespace f4m_1417637f0

// @f4 0x1417638b0
namespace f4m_1417638b0 {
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

void FUN_1417638b0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1417638b0

// @f4 0x141763900
namespace f4m_141763900 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141763900(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x58));
  }
  return;
}
}   // namespace f4m_141763900

// @f4 0x141763940
namespace f4m_141763940 {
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

void FUN_141763940(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141763940

// @f4 0x141763a70
namespace f4m_141763a70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141763a70(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141763a70

// @f4 0x141763ad0
namespace f4m_141763ad0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1417637f0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141763ad0(void* self, uint32_t flags) {
    FUN_1417637f0(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x58);
    }
    return self;
}
}   // namespace f4m_141763ad0

// @f4 0x141763b20
namespace f4m_141763b20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141763680(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141763b20(hkObj* self, uint32_t flags) {
    FUN_141763680(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xe0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141763b20

// @f4 0x141763b80
namespace f4m_141763b80 {
struct Item_141763b80 {
    uint8_t unk00[0x4c];
    uint8_t flag;              
    uint8_t unk4d[0x0b];
};

struct Container_141763b80 {
    Item_141763b80* items;
    int count;
};

void FUN_1417637f0(Item_141763b80* item);

void FUN_141763b80(Container_141763b80* container)
{
    int i = 0;
    if (container->count > 0) {
        do {
            Item_141763b80* item = &container->items[i];
            if (item->flag == 0)
                FUN_1417637f0(item);
            ++i;
        } while (i < container->count);
    }
    container->count = 0;
}
}   // namespace f4m_141763b80

// @f4 0x141763bf0
namespace f4m_141763bf0 {
class Object_141763bf0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

struct Object2_141763bf0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_141763bf0(Object2_141763bf0* buffer, Object_141763bf0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 0x58;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141763bf0

// @f4 0x141763c50
namespace f4m_141763c50 {
// src: PC_PDB_2019 0x141763c50
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

struct StandIn_141763c50
{
	unsigned short m_value;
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

// src: PC_PDB_2019 0x141763c50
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

template class hkArrayBase<StandIn_141763c50>;
}   // namespace f4m_141763c50

// @f4 0x141763cb0
namespace f4m_141763cb0 {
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

void FUN_141763cb0(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_141763cb0

// @f4 0x141763d10
namespace f4m_141763d10 {
// src: PC_PDB_2019 0x141763d10

struct hkMemoryAllocator_141763d10 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141763d10 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_141763d10(hkArrayBase_141763d10* self, hkMemoryAllocator_141763d10* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_141763d10

// @f4 0x141763d60
namespace f4m_141763d60 {
struct PrioritizedTask_141763d60 {
    unsigned int priority;
    int unk04;
};

// src: PC_PDB_2019 0x141763d60 (hkMinHeap::_getSmallerChild; template name bound by address)
class MinHeap_141763d60 {
public:
    int FUN_141763d60(int i) const;
private:
    PrioritizedTask_141763d60* m_contents;
    int m_size;
    int unk0c;
};

int MinHeap_141763d60::FUN_141763d60(int i) const
{
    i += i;
    int right = i + 2;
    int left = i + 1;
    if (right >= m_size) return left;
    return m_contents[left].priority < m_contents[right].priority ? left : right;
}
}   // namespace f4m_141763d60

// @f4 0x141763d90
namespace f4m_141763d90 {
bool FUN_141763d90(int64_t *argument1,uint8_t argument2)
{
  return *(char *)((uint64_t)argument2 * 0x58 + 0x4c + *argument1) == '\0';
}
}   // namespace f4m_141763d90

// @f4 0x141763db0
namespace f4m_141763db0 {
struct EntryArray_141764500;

struct PtrArray_141763db0 {
    void** items;              
    int32_t size;              
    uint32_t sizeAndFlags;     
};
void FUN_1414d7200(void*,EntryArray_141764500*,int32_t);

void FUN_141763db0(PtrArray_141763db0* array, void* lock, void** value)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        FUN_1414d7200(lock, (EntryArray_141764500*)array, 8);

    void** slot = &array->items[array->size];
    if (slot != 0)
        *slot = *value;
    ++array->size;
}
}   // namespace f4m_141763db0

// @f4 0x141763e10
namespace f4m_141763e10 {
struct HashSlot_141763e10
{
    uint32_t value;
};

struct HashTable_141763e10
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot_141763e10* slot, void* key, HashTable_141763e10* table, int capacity, int mode);

HashSlot_141763e10* FUN_141763e10(HashTable_141763e10* table, HashSlot_141763e10* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        FUN_1414d7140(slot, key, table, capacity, 0x58);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141763e10

// @f4 0x141763e70
namespace f4m_141763e70 {
typedef uint8_t hkUint8;
typedef uint32_t hkUint32;

class hkMemoryAllocator;

struct hkContainerHeapAllocator
{
    // hkContainerHeapAllocator::s_alloc
    static hkMemoryAllocator DAT_14382a4d0;
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elementSize);
};

class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    void pushBack(const T& e)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::DAT_14382a4d0, this, sizeof(T));
        ::new (reinterpret_cast<hkPlacementNewArg*>(&m_data[m_size])) T(e);
        m_size++;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkAlgorithm
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }
}

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

class hkTaskQueue
{
public:
    struct GraphIdDiscriminant;
    typedef hkHandle<hkUint8, 255, GraphIdDiscriminant> GraphId;

    struct PrioritizedTask
    {
        bool operator<(const PrioritizedTask& other) const { return m_priorityAndTaskId < other.m_priorityAndTaskId; }

        hkUint32 m_priorityAndTaskId;
        GraphId m_graphId;
        hkUint8 m_reaminingMultiplicity;
    };
};

template<typename T>
struct hkMinHeapDefaultOperations
{
    static bool lessThan(const T& a, const T& b) { return a < b; }
};

template<typename T, typename Operations = hkMinHeapDefaultOperations<T> >
class hkMinHeap
{
public:
    void addEntry(const T& entry);
    int upHeap(int i);
    int downHeap(int i);

protected:
    int _getSmallerChild(int i) const;

public:
    hkArray<T, hkContainerHeapAllocator> m_contents;
};

// Appends the entry and sifts it up into place.
// src: PC_PDB_2019 0x141763e70
template<typename T, typename Operations>
void hkMinHeap<T, Operations>::addEntry(const T& entry)
{
    const int i = m_contents.getSize();
    m_contents.pushBack(entry);
    upHeap(i);
}

template void hkMinHeap<hkTaskQueue::PrioritizedTask>::addEntry(const hkTaskQueue::PrioritizedTask& entry);
}   // namespace f4m_141763e70

// @f4 0x141763ee0
namespace f4m_141763ee0 {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) : m_bool(char(b)) {}

    void operator=(bool b) { m_bool = b ? 1 : 0; }

    char m_bool;
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    hkHandle() {}
    explicit hkHandle(TYPE i) : m_value(i) {}

    TYPE value() const { return m_value; }

    TYPE m_value;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(int(0x80000000)) {}

    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    mutable hkUint32 m_memSizeAndRefCount;
};

class hkCriticalSection
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void enter() { EnterCriticalSection(&m_section); }
    __forceinline void leave() { LeaveCriticalSection(&m_section); }

    CRITICAL_SECTION m_section;
};

class hkSemaphore
{
public:
    void release(int count);

    HANDLE m_semaphore;
};

class hkTask : public hkReferencedObject
{
};

class hkStreamWriter;

class hkOstream : public hkReferencedObject
{
public:
    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(int i);

    hkStreamWriter* m_writer;
};

class hkErrStream : public hkOstream
{
public:
    hkErrStream(void* buf, int bufSize);
    virtual ~hkErrStream();
};

class hkError
{
public:
    static int messageError(int id, const char* description, const char* file, int line);
};

struct hkTaskGraph
{
    struct TaskIdDiscriminant;
    typedef hkHandle<hkUint16, 0xffff, TaskIdDiscriminant> TaskId;

    hkArray<hkTask*, hkContainerHeapAllocator> m_tasks;
};

class hkTaskScheduler
{
public:
    struct TaskInfo;

    enum ExecutionPolicy
    {
    };

    hkTaskScheduler() {}
    ~hkTaskScheduler();

    void init(const hkTaskGraph* taskGraph, ExecutionPolicy executionPolicy);

    hkUint32 finishTask(hkTaskGraph::TaskId taskId);

    hkArray<TaskInfo, hkContainerHeapAllocator> m_taskInfos;
    hkArray<hkTaskGraph::TaskId, hkContainerHeapAllocator> m_children;
    hkArray<hkTaskGraph::TaskId, hkContainerHeapAllocator> m_availableTasks;
    int m_nextTask;
    int m_numAvailableTasks;
    hkUint32 m_numUnfinishedTasks;
};

template<typename T>
struct hkFreeListArrayElement
{
    T m_element;
};

template<typename ELEMENT, typename INDEX, int MINIMUM_GROWTH, typename OPERATIONS>
struct hkFreeListArray
{
    ELEMENT& operator[](INDEX index) { return m_elements[index.value()].m_element; }

    void grow(int growth);

    // src: PC_PDB_2019 0x141763ee0
    INDEX allocate()
    {
        if (m_firstFree < 0)
            grow(MINIMUM_GROWTH);
        const int index = m_firstFree;
        ELEMENT& element = (*this)[INDEX(index)];
        m_firstFree = OPERATIONS::getNext(element);
        ::new (static_cast<void*>(&element)) ELEMENT();
        return INDEX(index);
    }

    void release(INDEX index)
    {
        ELEMENT& element = m_elements[index.value()].m_element;
        element.~ELEMENT();
        OPERATIONS::setEmpty(element, m_firstFree);
        m_firstFree = index.value();
    }

    hkArray<hkFreeListArrayElement<ELEMENT>, hkContainerHeapAllocator> m_elements;
    int m_firstFree;
};

template<typename T>
struct hkMinHeapDefaultOperations;

template<typename T, typename Operations = hkMinHeapDefaultOperations<T> >
class hkMinHeap
{
public:
    hkArray<T, hkContainerHeapAllocator> m_contents;
};

class hkTaskQueue : public hkReferencedObject
{
public:
    struct GraphIdDiscriminant;
    typedef hkHandle<hkUint8, 255, GraphIdDiscriminant> GraphId;

    enum LockMode
    {
        DO_NOT_LOCK,
        LOCK
    };

    struct PrioritizedTask
    {
        hkUint32 m_priorityAndTaskId;
        GraphId m_graphId;
        hkUint8 m_reaminingMultiplicity;
    };

    struct GraphInfo
    {
        // Free slots keep the next free index in their first word and are flagged in unk4c.
        struct FreeListArrayOperations
        {
            static int getNext(const GraphInfo& info) { return *reinterpret_cast<const int*>(&info); }

            static void setEmpty(GraphInfo& info, int next)
            {
                *reinterpret_cast<int*>(&info) = next;
                info.unk4c = true;
            }
        };

        GraphInfo() : m_numTasks(0), unk48(3), unk4c(false), unk50(0) {}

        hkTaskScheduler m_scheduler;
        int m_numTasks;
        hkUint8 m_priority;
        int unk48;  // 3 while the graph is not running
        hkBool unk4c;
        int unk50;
    };

    class EmptyTask : public hkTask
    {
    };

    GraphId addGraph(const hkTaskGraph* taskGraph, hkUint8 priority, hkTaskScheduler::ExecutionPolicy executionPolicy);
    void removeGraph(GraphId graphId);
    void finishTask(const PrioritizedTask& finishedTask);

    hkFreeListArray<GraphInfo, GraphId, 8, GraphInfo::FreeListArrayOperations> m_graphInfos;
    hkSemaphore m_graphSignals[8];
    hkMinHeap<PrioritizedTask> m_queue;
    hkMinHeap<PrioritizedTask> m_queueSpu;
    hkCriticalSection m_queueLock;
    EmptyTask m_emptyTask;
    int m_numThreadsWaiting;
    int m_numRemainingTasks;
};

class hkTaskQueueEx : public hkTaskQueue
{
public:
    void addAvailableTasksInGraph(GraphId graphId, LockMode lockMode);
};

template hkTaskQueue::GraphId hkFreeListArray<hkTaskQueue::GraphInfo, hkTaskQueue::GraphId, 8, hkTaskQueue::GraphInfo::FreeListArrayOperations>::allocate();
}   // namespace f4m_141763ee0

// @f4 0x141763fd0
namespace f4m_141763fd0 {
struct Item_141763b80;

struct Item_141763fd0 {
    uint8_t unk00[0x4c];
    uint8_t flag;              
    uint8_t unk4d[0x0b];
};

struct Container_141763fd0 {
    Item_141763fd0* items;
    int count;
};
void FUN_1417637f0(Item_141763b80*);

void FUN_141763fd0(Container_141763fd0* container)
{
    int i = 0;
    if (container->count > 0) {
        do {
            Item_141763fd0* item = &container->items[i];
            if (item->flag == 0)
                FUN_1417637f0((Item_141763b80*)item);
            ++i;
        } while (i < container->count);
    }
    container->count = 0;
}
}   // namespace f4m_141763fd0
