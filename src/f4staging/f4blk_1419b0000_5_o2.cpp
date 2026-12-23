// src/f4staging/f4blk_1419b0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>

// @f4 0x1419b54e0
namespace f4m_1419b54e0 {
void FUN_1414b01b0(void* ptr);

void FUN_1419b54e0(void* object)
{
    if (object != 0)
        FUN_1414b01b0((uint8_t*)object + 0x10);
}
}   // namespace f4m_1419b54e0

// @f4 0x1419b5500
namespace f4m_1419b5500 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    void* m20; // +0x20
};


void FUN_1414b01c0(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_1419b5500(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        HkRemoveReference(apArg1->m20);
    }
    apArg1->m20 = 0;
    FUN_1414b01c0(&apArg1->m10);
}
}   // namespace f4m_1419b5500

// @f4 0x1419b5560
namespace f4m_1419b5560 {
// Nothing to unload for a ragdoll controller setup.
// src: PC_PDB_2019 0x1419b5560
void cleanupLoadedObjecthkbRagdollControllerSetup()
{
}
}   // namespace f4m_1419b5560

// @f4 0x1419b5570
namespace f4m_1419b5570 {
void FUN_1419b5570()
{
}
}   // namespace f4m_1419b5570

// @f4 0x1419b5580
namespace f4m_1419b5580 {
void FUN_1414b01b0(void* ptr);

void FUN_1419b5580(void* object)
{
    if (object != 0)
        FUN_1414b01b0((uint8_t*)object + 0x10);
}
}   // namespace f4m_1419b5580

// @f4 0x1419b55a0
namespace f4m_1419b55a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_1414b01c0(void*);

void FUN_1419b55a0(Object* apArg1)
{
    FUN_1414b01c0(&apArg1->m10);
}
}   // namespace f4m_1419b55a0

// @f4 0x1419b55b0
namespace f4m_1419b55b0 {
void FUN_1414b01b0(void* ptr);

void FUN_1419b55b0(void* object)
{
    if (object != 0)
        FUN_1414b01b0((uint8_t*)object + 8);
}
}   // namespace f4m_1419b55b0

// @f4 0x1419b55d0
namespace f4m_1419b55d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1414b01c0(void*);

void FUN_1419b55d0(Object* apArg1)
{
    FUN_1414b01c0(&apArg1->m8);
}
}   // namespace f4m_1419b55d0

// @f4 0x1419b55e0
namespace f4m_1419b55e0 {
// src: PC_PDB_2019 0x1419b55e0  static void* hkbShapeSetup::operator new(unsigned __int64, void* p)
void* FUN_1419b55e0(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_1419b55e0

// @f4 0x1419b55f0
namespace f4m_1419b55f0 {
// src: PC_PDB_2019 0x1419b55f0  static void* hkbRigidBodySetup::operator new(unsigned __int64, void* p)
void* FUN_1419b55f0(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_1419b55f0

// @f4 0x1419b5600
namespace f4m_1419b5600 {
// src: PC_PDB_2019 0x1419b5600  static void* hkbShapeSetup::operator new(unsigned __int64, void* p)
void* FUN_1419b5600(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_1419b5600

// @f4 0x1419b5610
namespace f4m_1419b5610 {
extern uint32_t DAT_145b02960;

struct ThreadData_1419b5610
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable_1419b5610
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void FUN_1419b5610(void* object)
{
    if (object != 0)
    {
        ThreadData_1419b5610* threadData = (ThreadData_1419b5610*)TlsGetValue(DAT_145b02960);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable_1419b5610*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace f4m_1419b5610

// @f4 0x1419b5650
namespace f4m_1419b5650 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1419b5650(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return;
}
}   // namespace f4m_1419b5650

// @f4 0x1419b5690
namespace f4m_1419b5690 {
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

void FUN_1419b5690(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_1419b5690

// @f4 0x1419b56d0
namespace f4m_1419b56d0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    void* m20; // +0x20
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
    virtual void vf2(Object*, int);
};


extern int DAT_145b02960;
void FUN_1414b01c0(void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

Object* FUN_1419b56d0(Object* apArg1, int apArg2)
{
    if (apArg1->m20 != 0)
    {
        HkRemoveReference(apArg1->m20);
    }
    apArg1->m20 = 0;
    FUN_1414b01c0(&apArg1->m10);
    if ((apArg2 & 1) != 0)
    {
        Object2* result2 = (Object2*)TlsGetValue(DAT_145b02960);
        result2->m58->vf2(apArg1, 0x28);
    }
    return apArg1;
}
}   // namespace f4m_1419b56d0

// @f4 0x1419b5770
namespace f4m_1419b5770 {
extern uint32_t DAT_145b02960;

void FUN_1414b01c0(void* context);

struct ArgContext_1419b5770
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct TaskObject_1419b5770
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(ArgContext_1419b5770* arg, uint32_t size);
};

struct ThreadContext_1419b5770
{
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
    TaskObject_1419b5770* task;
};

ArgContext_1419b5770* FUN_1419b5770(ArgContext_1419b5770* arg, uint32_t flags)
{
    FUN_1414b01c0(&arg->unk10);
    if ((flags & 1) != 0 && arg != 0)
    {
        ThreadContext_1419b5770* context = (ThreadContext_1419b5770*)TlsGetValue(DAT_145b02960);
        context->task->unk10(arg, 0x20);
    }
    return arg;
}
}   // namespace f4m_1419b5770

// @f4 0x1419b57c0
namespace f4m_1419b57c0 {
extern uint32_t DAT_145b02960;
extern void* DAT_142c175d0;

struct ThreadData_1419b57c0
{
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
    void* allocator;
};

struct AllocatorBase_1419b57c0
{
    void* vtable;
};

struct AllocatorVtable_1419b57c0
{
    void* unk00;
    void* unk08;
    void (*free)(void* allocator, void* pointer, uint32_t size);
};

void FUN_1414b01c0(void* object);

void* FUN_1419b57c0(void* object, uint32_t flags)
{
    FUN_1414b01c0((uint8_t*)object + 8);

    if ((flags & 1) != 0 && object != 0)
    {
        void* tls = ((void* (*)(uint32_t))DAT_142c175d0)(DAT_145b02960);
        ThreadData_1419b57c0* threadData = (ThreadData_1419b57c0*)tls;
        AllocatorBase_1419b57c0* allocator = (AllocatorBase_1419b57c0*)threadData->allocator;
        AllocatorVtable_1419b57c0* vtable = (AllocatorVtable_1419b57c0*)allocator->vtable;
        vtable->free(allocator, object, 0x18);
    }

    return object;
}
}   // namespace f4m_1419b57c0

// @f4 0x1419b5830
namespace f4m_1419b5830 {
// addr: 0x1419b5830
// src: RTTI

void FUN_1414b01b0(void* p);

void FUN_1419b5830(void* obj)
{
    if (obj != 0)
        FUN_1414b01b0((uint8_t*)obj + 0x58);
}
}   // namespace f4m_1419b5830

// @f4 0x1419b5850
namespace f4m_1419b5850 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};

void FUN_1414b01c0(void*);

void FUN_1419b5850(Object* apArg1)
{
    FUN_1414b01c0(&apArg1->m58);
}
}   // namespace f4m_1419b5850

// @f4 0x1419b5860
namespace f4m_1419b5860 {
extern uint8_t DAT_142de8548;

void FUN_1419b5860(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142de8548;
    }
}
}   // namespace f4m_1419b5860

// @f4 0x1419b5880
namespace f4m_1419b5880 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_1419b5880(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419b5880

// @f4 0x1419b5890
namespace f4m_1419b5890 {
extern unsigned char DAT_142de8548[];

void* FUN_1419b5890()
{
    return DAT_142de8548;
}
}   // namespace f4m_1419b5890

// @f4 0x1419b58a0
namespace f4m_1419b58a0 {
void FUN_1414b01c0(void* entry);

struct Object_1419b58a0 {
    char unk00[0x60];
};

struct Table_1419b58a0 {
    char unk00[0x58];
    Object_1419b58a0 entries[1];
};

void FUN_1419b58a0(Table_1419b58a0* table, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        FUN_1414b01c0(&table->entries[index]);
    }
}
}   // namespace f4m_1419b58a0

// @f4 0x1419b5910
namespace f4m_1419b5910 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};

void FUN_1414b01b0(void*);

void* FUN_1419b5910(Object* apArg1)
{
    FUN_1414b01b0(&apArg1->m58);
    return apArg1;
}
}   // namespace f4m_1419b5910

// @f4 0x1419b5940
namespace f4m_1419b5940 {
// src: PC_PDB_2019 0x1419b5940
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

namespace hkbHandIkDriverInfo
{
	struct Hand
	{
	public:
		char m_head[88];
		hkStringPtr m_member;

		~Hand() {}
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

// src: PC_PDB_2019 0x1419b5940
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
template hkArray<hkbHandIkDriverInfo::Hand, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_1419b5940

// @f4 0x1419b5ab0
namespace f4m_1419b5ab0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1419b5ab0(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x60));
  }
  return;
}
}   // namespace f4m_1419b5ab0

// @f4 0x1419b5af0
namespace f4m_1419b5af0 {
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

void FUN_1419b5af0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419b5af0

// @f4 0x1419b5b40
namespace f4m_1419b5b40 {
extern uint32_t DAT_145b02960;
void FUN_1414b01c0(void* arg);

struct TaskData_1419b5b40
{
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
    void* threadState;
};

struct Dispatcher_1419b5b40
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* data, uint32_t size);
};

struct ThreadContext_1419b5b40
{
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
    Dispatcher_1419b5b40* dispatcher;
};

TaskData_1419b5b40* FUN_1419b5b40(TaskData_1419b5b40* task, uint32_t flags)
{
    FUN_1414b01c0(&task->threadState);

    if ((flags & 1) != 0 && task != 0)
    {
        ThreadContext_1419b5b40* context = (ThreadContext_1419b5b40*)TlsGetValue(DAT_145b02960);
        Dispatcher_1419b5b40* dispatcher = context->dispatcher;
        dispatcher->unk10(task, 0x60);
    }

    return task;
}
}   // namespace f4m_1419b5b40

// @f4 0x1419b5b90
namespace f4m_1419b5b90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1419b59f0(void* self);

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

hkObj* target_1419b5b90(hkObj* self, uint32_t flags) {
    FUN_1419b59f0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419b5b90

// @f4 0x1419b5bf0
namespace f4m_1419b5bf0 {
// src: PC_PDB_2019 0x1419b5bf0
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

namespace hkbHandIkDriverInfo
{
	struct Hand
	{
		char m_pad[0x58];
		hkStringPtr m_str;

		~Hand() {}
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

// src: PC_PDB_2019 0x1419b5bf0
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
template class hkArrayBase<hkbHandIkDriverInfo::Hand>;
}   // namespace f4m_1419b5bf0

// @f4 0x1419b5c80
namespace f4m_1419b5c80 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkStringPtr
{
    uint8_t unknown000[8];
    ~hkStringPtr();
};

namespace hkbHandIkDriverInfo
{
    struct Hand
    {
        uint8_t unknown000[0x58];
        hkStringPtr unknown058;
    };
}

template <class T>
class hkArrayBase
{
public:
    T* data;
    int count;
};

void FUN_1419b5c80(hkArrayBase<hkbHandIkDriverInfo::Hand>* object)
{
    hkbHandIkDriverInfo::Hand* items = object->data;
    for (int index = object->count - 1; index >= 0; --index)
        items[index].unknown058.~hkStringPtr();
    object->count = 0;
}
}   // namespace f4m_1419b5c80

// @f4 0x1419b5ce0
namespace f4m_1419b5ce0 {
class hkMemoryAllocator
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern void* DAT_14382a4d0[];

struct hkContainerHeapAllocator
{
};

class hkStringPtr
{
public:
    ~hkStringPtr();

private:
    const char* m_string;
};

namespace hkbHandIkDriverInfo
{
    struct Hand
    {
        __m128 m_v0;
        __m128 m_v1;
        __m128 m_v2;
        __m128 m_v3;
        __m128 m_v4;
        unsigned __int64 m_handIndex;
        hkStringPtr m_boneName;
    };
}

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
    void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1419b5ce0
template <>
void hkArray<hkbHandIkDriverInfo::Hand, hkContainerHeapAllocator>::clearAndDeallocate()
{
    hkbHandIkDriverInfo::Hand* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
    {
        data[i].m_boneName.~hkStringPtr();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0)
    {
        int cap = (m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(hkbHandIkDriverInfo::Hand));
        reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0)->bufFree(m_data, cap);
    }
    m_data = 0;
    m_capacityAndFlags = static_cast<int>(0x80000000);
}
}   // namespace f4m_1419b5ce0

// @f4 0x1419b5d90
namespace f4m_1419b5d90 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142de86e8;

void FUN_1419b5d90(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142de86e8;
    }
}
}   // namespace f4m_1419b5d90

// @f4 0x1419b5db0
namespace f4m_1419b5db0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_1419b5db0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419b5db0

// @f4 0x1419b5dc0
namespace f4m_1419b5dc0 {
extern unsigned char DAT_142de86e8[];

void* FUN_1419b5dc0()
{
    return DAT_142de86e8;
}
}   // namespace f4m_1419b5dc0

// @f4 0x1419b5dd0
namespace f4m_1419b5dd0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142de86e8[];

Object* FUN_1419b5dd0(Object* apArg1)
{
    apArg1->m0 = DAT_142de86e8;
    return apArg1;
}
}   // namespace f4m_1419b5dd0

// @f4 0x1419b5de0
namespace f4m_1419b5de0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
    void* m30; // +0x30
    int m38; // +0x38
    int m3c; // +0x3c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_14382a4d0[];

void* FUN_1419b5de0(Object* apArg1)
{
    int value = apArg1->m3c;
    apArg1->m38 = 0;
    if (value >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m30, (value & 0x3fffffff) + (value & 0x3fffffff));
    }
    apArg1->m30 = 0;
    apArg1->m3c = 0x80000000;
    int value2 = (&apArg1->m2c)[0];
    apArg1->m28 = 0;
    if (value2 >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m20, (value2 & 0x3fffffff) + (value2 & 0x3fffffff));
    }
    apArg1->m20 = 0;
    (&apArg1->m2c)[0] = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1419b5de0

// @f4 0x1419b5e80
namespace f4m_1419b5e80 {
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

void FUN_1419b5e80(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419b5e80

// @f4 0x1419b5ed0
namespace f4m_1419b5ed0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1419b5de0(void* self);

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

hkObj* target_1419b5ed0(hkObj* self, uint32_t flags) {
    FUN_1419b5de0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419b5ed0

// @f4 0x1419b5f30
namespace f4m_1419b5f30 {
extern unsigned char DAT_145b096d0[];

void* FUN_1419b5f30()
{
    return DAT_145b096d0;
}
}   // namespace f4m_1419b5f30

// @f4 0x1419b5f40
namespace f4m_1419b5f40 {
void FUN_1414db6a0(void* object);

void FUN_1419b5f40(void* object)
{
    if (object != 0)
        FUN_1414db6a0(object);
}
}   // namespace f4m_1419b5f40

// @f4 0x1419b5f60
namespace f4m_1419b5f60 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_1419b5f60(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419b5f60

// @f4 0x1419b5f70
namespace f4m_1419b5f70 {
// src: REASONED 0x1419b5f70
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hknpPhysicsSystemData
{
public:
	hknpPhysicsSystemData(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x78];
};

void* getVtablehknpPhysicsSystemData()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hknpPhysicsSystemData obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_1419b5f70
