// src/f4staging/f4blk_142030000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <atomic>

// @f4 0x14203f030
namespace f4m_14203f030 {
struct Object_14203f030;

void FUN_14203f070(Object_14203f030* object);

struct Holder_14203f030 {
    Object_14203f030* object;
};

struct Manager_14203f030 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(Object_14203f030* object);
};

extern Manager_14203f030* DAT_146577eb0;

void FUN_14203f030(Holder_14203f030* holder) {
    Object_14203f030* object = holder->object;
    if (object != 0) {
        FUN_14203f070(object);
        DAT_146577eb0->unk60(object);
    }
}
}   // namespace f4m_14203f030

// @f4 0x14203f070
namespace f4m_14203f070 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

class Allocator_14203f070
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern Allocator_14203f070* DAT_146577eb0;
inline Allocator_14203f070& GetAllocator_14203f070() { return *DAT_146577eb0; }

namespace Scaleform {

class Lock
{
public:
    ~Lock() throw();

    char pad00[0x28];
};

class WaitConditionImpl
{
public:
    struct EventPoolEntry
    {
        void* hEvent;               // 0x00
        EventPoolEntry* pNext;      // 0x08
    };

    ~WaitConditionImpl() throw();

    Lock WaitQueueLoc;                  // 0x00
    EventPoolEntry* pFreeEventList;     // 0x28
    EventPoolEntry* pQueueHead;         // 0x30
    EventPoolEntry* pQueueTail;         // 0x38
};

// src: PC_PDB_2019 0x14203f070
WaitConditionImpl::~WaitConditionImpl() throw()
{
    EventPoolEntry* entry = pFreeEventList;
    while (entry)
    {
        EventPoolEntry* current = entry;
        entry = entry->pNext;
        CloseHandle(current->hEvent);
        GetAllocator_14203f070().Free(current);
    }
    pFreeEventList = 0;
    pQueueTail = 0;
    pQueueHead = 0;
}

}
}   // namespace f4m_14203f070

// @f4 0x14203f1a0
namespace f4m_14203f1a0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14203ee80(void*, int);

void* FUN_14203f1a0(void* apArg1, int apArg2)
{
    FUN_14203ee80(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14203f1a0

// @f4 0x14203f1e0
namespace f4m_14203f1e0 {
struct Manager_14203f030;

extern Manager_14203f030* DAT_146577eb0;
extern void* DAT_142c54d40;
extern void* DAT_142c17508;

struct HandleOwner_14203f1e0
{
    HANDLE handle;              
    uint64_t unk08;
    void* vtable;               
};

HandleOwner_14203f1e0* FUN_14203f1e0(HandleOwner_14203f1e0* self, int flags)
{
    CloseHandle(self->handle);
    self->vtable = &DAT_142c54d40;

    if (flags & 1)
    {
        void* manager = DAT_146577eb0;
        void** vtbl = *(void***)manager;
        ((void (*)(void*, HandleOwner_14203f1e0*))vtbl[0x60 / 8])(manager, self);
    }

    return self;
}
}   // namespace f4m_14203f1e0

// @f4 0x14203f230
namespace f4m_14203f230 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c54d40[];
void FUN_140003110(Object*, unsigned char);

void* FUN_14203f230(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142c54d40;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_14203f230

// @f4 0x14203f260
namespace f4m_14203f260 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x28];
    void* m48; // +0x48
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142c54d40[];
extern unsigned char DAT_142eae640[];
extern unsigned char DAT_142eae680[];
extern "C" __declspec(dllimport) void __stdcall CloseHandle(void*, int);
void FUN_14203b790(void*);

void* FUN_14203f260(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eae640;
    apArg1->m18 = DAT_142eae680;
    if (apArg1->m48 != 0)
    {
        CloseHandle(apArg1->m48, apArg2);
        apArg1->m48 = 0;
    }
    apArg1->m48 = 0;
    apArg1->m18 = DAT_142c54d40;
    FUN_14203b790(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14203f260

// @f4 0x14203f2e0
namespace f4m_14203f2e0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14203ef90(void*, int);

void* FUN_14203f2e0(void* apArg1, int apArg2)
{
    FUN_14203ef90(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14203f2e0

// @f4 0x14203f320
namespace f4m_14203f320 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14203f070(void*, int);

void* FUN_14203f320(void* apArg1, int apArg2)
{
    FUN_14203f070(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14203f320

// @f4 0x14203f360
namespace f4m_14203f360 {
// Empty stub: returns immediately without touching any state.
void FUN_14203f360() {
}
}   // namespace f4m_14203f360

// @f4 0x14203f460
namespace f4m_14203f460 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_14203f460()
{
    return true;
}
}   // namespace f4m_14203f460

// @f4 0x14203f470
namespace f4m_14203f470 {
typedef void (*Callback1V)(uint64_t);

void FUN_14203f470(int64_t argument1)
{
                     ((Callback1V)(*(uint64_t *)(*(int64_t *)(argument1 + -0x18) + 8)))((uint64_t)(argument1 + -0x18));
  return;
}
}   // namespace f4m_14203f470

// @f4 0x14203f480
namespace f4m_14203f480 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_1420407e0(Container* object, void* context, uint64_t size);

void FUN_14203f480(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_1420407e0(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_1420407e0(object, context, capacity * 2 + 2);
}
}   // namespace f4m_14203f480

// @f4 0x14203f4d0
namespace f4m_14203f4d0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform
{
class Thread
{
public:
    uint8_t unknown000[0x48];
    void* ThreadHandle;

    void FUN_14203f4d0();
};
}

void Scaleform::Thread::FUN_14203f4d0()
{
    void* handle = this->ThreadHandle;
    if (handle)
    {
        CloseHandle(handle);
        this->ThreadHandle = 0;
    }
}
}   // namespace f4m_14203f4d0

// @f4 0x14203f500
namespace f4m_14203f500 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[0x10];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_14203f500(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            DAT_146577eb0->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_14203f500

// @f4 0x14203f5b0
namespace f4m_14203f5b0 {
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObject(void *, uint32_t);

void FUN_14203f5b0(int64_t argument1)
{
  int *value1;
  uint64_t *value2;
  int value3;

  value2 = *(uint64_t **)(argument1 + 0x20);
  value3 = WaitForSingleObject((void *)(*value2), (uint32_t)(0xffffffff));
  if (value3 == 0) {
    value1 = (int *)((int64_t)value2 + 0xc);
    *value1 = *value1 + 1;
  }
  return;
}
}   // namespace f4m_14203f5b0

// @f4 0x14203f5e0
namespace f4m_14203f5e0 {
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObject(void *, uint32_t);

void FUN_14203f5e0(uint64_t *argument1)
{
  int value1;

  value1 = WaitForSingleObject((void *)(*argument1), (uint32_t)(0xffffffff));
  if (value1 == 0) {
    *(int *)((int64_t)argument1 + 0xc) = *(int *)((int64_t)argument1 + 0xc) + 1;
  }
  return;
}
}   // namespace f4m_14203f5e0

// @f4 0x14203f650
namespace f4m_14203f650 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(int);
};

extern void* DAT_146577490;
void FUN_14203f720(Object*);
void FUN_142040730(void*, Object*);
void FUN_142937aaa(int);

void FUN_14203f650(Object* apArg1, int apArg2)
{
    apArg1->vf4(apArg2);
    FUN_14203f720(apArg1);
    FUN_142040730(DAT_146577490, apArg1);
    FUN_142937aaa(apArg2);
}
}   // namespace f4m_14203f650

// @f4 0x14203f690
namespace f4m_14203f690 {
void FUN_14203f6a0();

void FUN_14203f690(void)
{
    FUN_14203f6a0();
    return;
}
}   // namespace f4m_14203f690

// @f4 0x14203f6a0
namespace f4m_14203f6a0 {
namespace Scaleform {

// Stand-in for the engine allocator; Free occupies vtable slot 12 (offset 0x60).
struct Allocator {
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual void slot06();
    virtual void slot07();
    virtual void slot08();
    virtual void slot09();
    virtual void slot10();
    virtual void slot11();
    virtual void Free(void* p) = 0;
};

struct ThreadList {
    void* ThreadSet;
    void* ThreadMutex;
    unsigned char padding[40];
    void* ThreadsEmpty;
    void* RootThreadId;

private:
    void finishAllThreads();

public:
    ~ThreadList();
    static void FinishAllThreads();  // src: PC_PDB_2019 0x14203f6a0
};

typedef ThreadList* volatile VolatileListPtr;

} // namespace Scaleform

extern "C" Scaleform::ThreadList* volatile DAT_146577490;
extern "C" Scaleform::Allocator* DAT_146577eb0;

void Scaleform::ThreadList::FinishAllThreads()
{
    if (DAT_146577490)
    {
        DAT_146577490->finishAllThreads();
        VolatileListPtr p = DAT_146577490;
        VolatileListPtr q = p;
        if (q)
        {
            ThreadList* r = q;
            r->~ThreadList();
            DAT_146577eb0->Free(r);
        }
        DAT_146577490 = 0;
    }
}
}   // namespace f4m_14203f6a0

// @f4 0x14203f7c0
namespace f4m_14203f7c0 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* h, unsigned long ms);

namespace Scaleform {

class Mutex;

class AcquireInterface
{
public:
    virtual void Dummy0();
};

class Mutex_AreadyLockedAcquireInterface : public AcquireInterface
{
public:
    virtual void Dummy0();
};

class MutexImpl
{
public:
    AcquireInterface* GetAcquireInterface(Mutex* pmutex);
    void Unlock(Mutex* pmutex) throw();

    void* hMutexOrSemaphore;
    bool Recursive;
    volatile unsigned int LockCount;
    Mutex_AreadyLockedAcquireInterface AreadyLockedAcquire;
};

class Waitable
{
public:
    virtual AcquireInterface* GetAcquireInterface();
    char pad[16];
};

class Mutex : public Waitable, public AcquireInterface
{
public:
    virtual AcquireInterface* GetAcquireInterface();
    MutexImpl* pImpl;
};

AcquireInterface* MutexImpl::GetAcquireInterface(Mutex* pmutex)
{
    if (LockCount != 0)
    {
        bool acquired = true;
        if (LockCount != 0)
        {
            if (WaitForSingleObject(hMutexOrSemaphore, 0) == 0)
            {
                LockCount++;
                Unlock(pmutex);
            }
            else
                acquired = false;
        }
        if (acquired)
            return &AreadyLockedAcquire;
    }
    return pmutex ? static_cast<AcquireInterface*>(pmutex) : 0;
}

// src: PC_PDB_2019 0x14203f7c0
AcquireInterface* Mutex::GetAcquireInterface()
{
    return pImpl->GetAcquireInterface(this);
}

}
}   // namespace f4m_14203f7c0

// @f4 0x14203f820
namespace f4m_14203f820 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* h, unsigned long ms);

namespace Scaleform {

class Mutex;

class AcquireInterface
{
public:
    virtual void Dummy0();
};

class Mutex_AreadyLockedAcquireInterface : public AcquireInterface
{
public:
    virtual void Dummy0();
};

class Waitable
{
public:
    virtual void WDummy0();
    char pad[16];
};

class Mutex : public Waitable, public AcquireInterface
{
public:
    virtual void Dummy0();
    void* pImpl;
};

class MutexImpl
{
public:
    AcquireInterface* GetAcquireInterface(Mutex* pmutex);
    void Unlock(Mutex* pmutex) throw();

    void* hMutexOrSemaphore;
    bool Recursive;
    volatile unsigned int LockCount;
    Mutex_AreadyLockedAcquireInterface AreadyLockedAcquire;
};

// src: PC_PDB_2019 0x14203f820
AcquireInterface* MutexImpl::GetAcquireInterface(Mutex* pmutex)
{
    if (LockCount != 0)
    {
        bool acquired = true;
        if (LockCount != 0)
        {
            if (WaitForSingleObject(hMutexOrSemaphore, 0) == 0)
            {
                LockCount++;
                Unlock(pmutex);
            }
            else
                acquired = false;
        }
        if (acquired)
            return &AreadyLockedAcquire;
    }
    return pmutex ? static_cast<AcquireInterface*>(pmutex) : 0;
}

}
}   // namespace f4m_14203f820

// @f4 0x14203f890
namespace f4m_14203f890 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};


void* FUN_14203f890(Object* apArg1)
{
    if (apArg1 != 0)
    {
        return &apArg1->m18;
    }
    return 0;
}
}   // namespace f4m_14203f890

// @f4 0x14203f8a0
namespace f4m_14203f8a0 {
namespace Scaleform
{

class Thread
{
public:
    static int GetCPUCount();
};

// src: PC_PDB_2019 0x14203f8a0
int Thread::GetCPUCount()
{
    SYSTEM_INFO info;
    GetSystemInfo(&info);
    return static_cast<int>(info.dwNumberOfProcessors);
}

}
}   // namespace f4m_14203f8a0

// @f4 0x14203f8d0
namespace f4m_14203f8d0 {
// src: PC_PDB_2019 0x14203f8d0
// Scaleform::GetCurrentThreadId

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

namespace Scaleform {

void* GetCurrentThreadId();

} // namespace Scaleform

void* Scaleform::GetCurrentThreadId()
{
    return reinterpret_cast<void*>(static_cast<uintptr_t>(::GetCurrentThreadId()));
}
}   // namespace f4m_14203f8d0

// @f4 0x14203f900
namespace f4m_14203f900 {
struct Manager_14203f030;

struct EventNode_14203f900
{
    HANDLE event;               
    EventNode_14203f900* next;  
    uint64_t unk10;             
};

struct EventPool_14203f900
{
    uint8_t unk00[0x28];
    EventNode_14203f900* freeList; 
};

extern Manager_14203f030* DAT_146577eb0;

EventNode_14203f900* FUN_14203f900(EventPool_14203f900* pool)
{
    EventNode_14203f900* node = pool->freeList;
    if (node != 0)
    {
        pool->freeList = node->next;
        return node;
    }

    void* allocator = DAT_146577eb0;
    void** vtable = *(void***)allocator;
    typedef void* (*AllocFn_14203f900)(void*, size_t, int);
    node = (EventNode_14203f900*)((AllocFn_14203f900)vtable[10])(allocator, 0x18, 0);

    node->next = 0;
    node->unk10 = 0;
    node->event = CreateEventA(0, 1, 0, 0);

    return node;
}
}   // namespace f4m_14203f900

// @f4 0x14203fa80
namespace f4m_14203fa80 {
extern unsigned long (__stdcall* DAT_142c172a8)(void* hHandle, unsigned long dwMilliseconds);   // __imp_WaitForSingleObject

namespace Scaleform {
class Mutex;
class MutexImpl {
public:
    bool TryLock() {
        if (DAT_142c172a8(hMutexOrSemaphore, 0) != 0)
            return false;
        LockCount++;
        return true;
    }
    bool IsLockedByAnotherThread(Mutex* pmutex) {
        if (LockCount == 0)
            return false;
        if (!TryLock())
            return true;
        Unlock(pmutex);
        return false;
    }
    void Unlock(Mutex* pmutex);
    void* hMutexOrSemaphore;   // 00
    bool Recursive;            // 08
    volatile unsigned LockCount;   // 0c
};
class Mutex {
public:
    bool IsLockedByAnotherThread();
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    MutexImpl* pImpl;   // 20
};
}

// src: PC_PDB_2019 0x14203fa80
bool Scaleform::Mutex::IsLockedByAnotherThread() {
    return pImpl->IsLockedByAnotherThread(this);
}
}   // namespace f4m_14203fa80

// @f4 0x14203fad0
namespace f4m_14203fad0 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* a_handle, unsigned long a_timeout);

struct MutexImplFad0
{
	void* m_handle;                       // 00
	bool m_recursive;                     // 08
	volatile unsigned int m_lockCount;    // 0c
};

struct MutexFad0
{
	void* m_base00;              // 00
	void* m_base08;              // 08
	void* m_base10;              // 10
	void* m_base18;              // 18
	MutexImplFad0* m_pImpl;      // 20
};

void FUN_142040310(MutexImplFad0* a_this, MutexFad0* a_mutex);

// src: PC_PDB_2019 0x14203fad0
bool IsLockedByAnotherThread(MutexImplFad0* a_this, MutexFad0* pmutex)
{
	if (a_this->m_lockCount != 0)
	{
		if (WaitForSingleObject(a_this->m_handle, 0) == 0)
		{
			++a_this->m_lockCount;
			FUN_142040310(a_this, pmutex);
		}
		else
			return true;
	}
	return false;
}
}   // namespace f4m_14203fad0

// @f4 0x14203fb20
namespace f4m_14203fb20 {
namespace Scaleform {

// The platform mutex behind the kernel object: the handle and its lock count.
class MutexImpl
{
public:
    uint8_t Header[0x0c];       // 0x00 the handle and the owning thread
    volatile int Count;         // 0x0c how often the mutex is held
};

// Something that can be waited on.
class Waitable
{
public:
    virtual ~Waitable();

private:
    uint8_t State[0x10];        // 0x08
};

// The interface a lockable object implements.
class AcquireInterface
{
public:
    virtual ~AcquireInterface();
};

// A mutual-exclusion lock; it is signaled while nobody holds it.
class Mutex : public Waitable, public AcquireInterface
{
public:
    virtual bool IsSignaled() const;

private:
    MutexImpl* pImpl;           // 0x20
};

} // namespace Scaleform

// src: PC_PDB_2019 0x14203fb20
bool Scaleform::Mutex::IsSignaled() const
{
    return pImpl->Count == 0;
}
}   // namespace f4m_14203fb20

// @f4 0x14203fb30
namespace f4m_14203fb30 {
namespace Scaleform
{
// Word the engine updates from several threads.
template <class T>
class AtomicInt
{
public:
    T Get() const
    {
        return Value;
    }

private:
    volatile T Value;
};

// A thread of the task manager: suspended means it is not running.
class Thread
{
public:
    bool FUN_14203fb30() const;
};
}

// src: PC_PDB_2019 0x14203fb30
bool Scaleform::Thread::FUN_14203fb30() const
{
    // The suspension word is the atom at 0x0c of the thread object; its layout
    // is not part of this unit.
    return ((const Scaleform::AtomicInt<long>*)((const char*)this + 0xc))->Get() == 0;
}
}   // namespace f4m_14203fb30

// @f4 0x14203fb40
namespace f4m_14203fb40 {
struct UnkObject_14203fb40 {
    uint8_t unk00[0x30];
    uint32_t flags;   
};

uint32_t FUN_14203fb40(UnkObject_14203fb40* obj)
{
    return (obj->flags >> 1) & 1;
}
}   // namespace f4m_14203fb40

// @f4 0x14203fb50
namespace f4m_14203fb50 {
// src: PC_PDB_2019 0x14203fb50

namespace Scaleform
{
class Waitable
{
public:
    virtual ~Waitable();

private:
    void* m_handle;
    unsigned __int64 m_state;
};

class AcquireInterface
{
public:
    virtual ~AcquireInterface();
};

template <typename T>
class AtomicInt
{
public:
    operator T() const { return m_value; }

    volatile T m_value;
};

class Thread : public Waitable, public AcquireInterface
{
public:
    bool IsSuspended() const;

private:
    void* ThreadFunction;
    void* UserHandle;
    AtomicInt<unsigned long> ThreadFlags;
    AtomicInt<long> SuspendCount;
    unsigned __int64 StackSize;
    int Processor;
    int Priority;
    void* ThreadHandle;
    void* IdValue;
    int ExitCode;
};

bool Thread::IsSuspended() const
{
    return SuspendCount > 0;
}
}
}   // namespace f4m_14203fb50

// @f4 0x14203fb60
namespace f4m_14203fb60 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {

namespace Thread {

bool MSleep(unsigned int milliseconds);

}

}

bool FUN_14203fb60(unsigned int milliseconds)
{
    Sleep(milliseconds);
    return true;
}
}   // namespace f4m_14203fb60

// @f4 0x14203fb80
namespace f4m_14203fb80 {
// The Windows SDK headers are not available here, so the kernel32 entry points
// used by the Scaleform thread primitives are declared by hand.
struct CRITICAL_SECTION
{
    void*   DebugBody;
    long    LockCount;
    long    RecursionCount;
    void*   OwningThread;
    void*   LockingThread;
    void*   LockEvent;
};

extern "C"
{
__declspec(dllimport) void EnterCriticalSection(CRITICAL_SECTION* cs);
__declspec(dllimport) void LeaveCriticalSection(CRITICAL_SECTION* cs);
__declspec(dllimport) int  SetEvent(void* hEvent);
}

namespace Scaleform
{

// Lock is the simplest mutual-exclusion lock; unlike Mutex it cannot be waited on.
class Lock
{
    CRITICAL_SECTION cs;

public:
    Lock(unsigned spinCount = 0);
    ~Lock();

    // Locking functions.
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }

    // Locker class, used for automatic locking
    class Locker
    {
    public:
        Lock* pLock;
        Locker(Lock* plock) { pLock = plock; pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }
    };
};

// Win32 wait condition implementation: a queue of event entries, one per waiter.
class WaitConditionImpl
{
    // Event pool entries for extra events
    struct EventPoolEntry
    {
        void*           hEvent;
        EventPoolEntry* pNext;
        EventPoolEntry* pPrev;
    };

    Lock                WaitQueueLoc;
    // Stores free events that can be used later
    EventPoolEntry*     pFreeEventList;
    // A queue of waiting objects to be signaled
    EventPoolEntry*     pQueueHead;
    EventPoolEntry*     pQueueTail;

    // Queue operations
    EventPoolEntry* QueuePop()
    {
        EventPoolEntry* pentry = pQueueHead;

        // No items, null pointer
        if (pentry)
        {
            // More items after this one? just grab the first item
            if (pQueueHead->pNext)
            {
                pQueueHead        = pentry->pNext;
                pQueueHead->pPrev = 0;
            }
            else
            {
                // Last item left
                pQueueTail    =
                pQueueHead    = 0;
            }
        }
        return pentry;
    }

public:
    WaitConditionImpl();
    ~WaitConditionImpl();

    // Notify a condition, releasing at most one object waiting
    void Notify()
    {
        Lock::Locker lock(&WaitQueueLoc);

        // Pop last entry & signal it
        EventPoolEntry* pentry = QueuePop();
        if (pentry)
            SetEvent(pentry->hEvent);
    }
};

class WaitCondition
{
    WaitConditionImpl* pImpl;

public:
    WaitCondition();
    ~WaitCondition();

    // Notification
    void Notify();
};

// src: PC_PDB_2019 0x14203fb80
void WaitCondition::Notify()
{
    pImpl->Notify();
}

}
}   // namespace f4m_14203fb80

// @f4 0x14203fbe0
namespace f4m_14203fbe0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    int8_t pad0[0x30];
    Object2* m30; // +0x30
    void* m38; // +0x38
    void FUN_14203fbe0();
};

struct Object2
{
    bool pad0[0x8u];
    Object3* m8; // +0x8
};

struct Object3
{
    char pad0[0x10];
    void* m10; // +0x10
};

struct Object4
{
    void* m0; // +0x0
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall SetEvent(void*);

void Object::FUN_14203fbe0()
{
    EnterCriticalSection(this);
    Object2* hoist0 = this->m30;
    if (0 != hoist0)
    {
        Object4* value4;
        if ((&hoist0->m8)[0] != 0) {
            Object3* __restrict hoist1 = this->m30->m8;
            this->m30 = (Object2*)hoist1;
            hoist1->m10 = 0;
        } else {
            this->m30 = 0;
            this->m38 = 0;
            value4 = (Object4*)(((&this->m30)[0]));
        }
        value4 = (Object4*)(hoist0);
        auto t1 = value4->m0;
        SetEvent(t1);
    }
    LeaveCriticalSection(this);
}
}   // namespace f4m_14203fbe0

// @f4 0x14203fc30
namespace f4m_14203fc30 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14203fc40(void*);

void FUN_14203fc30(Object* apArg1)
{
    FUN_14203fc40(apArg1->m0);
}
}   // namespace f4m_14203fc30

// @f4 0x14203fc40
namespace f4m_14203fc40 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    template <class T, int SID>
    struct AllocatorGH
    {
    };

    template <class C, class HashF>
    class HashsetCachedEntry
    {
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        UPInt GetSize() const { return pTable ? pTable->EntryCount : 0; }

        template <class K>
        __declspec(noalias) void RemoveAlt(const K& key);

        TableType* pTable;
    };

    class Mutex;
    class Thread;

    class MutexImpl
    {
    public:
        void DoLock()
        {
            if (::WaitForSingleObject(hMutexOrSemaphore, INFINITE) != WAIT_OBJECT_0)
                return;
            LockCount++;
        }
        void Unlock(Mutex* pmutex);

        HANDLE hMutexOrSemaphore;
        bool Recursive;
        unsigned LockCount;
    };

    // stand-in: only the implementation pointer is reached here
    class Mutex
    {
    public:
        class Locker
        {
        public:
            Locker(Mutex* pmutex) : pMutex(pmutex) { pMutex->DoLock(); }
            ~Locker() { pMutex->Unlock(); }

            Mutex* pMutex;
        };

        void DoLock() { pImpl->DoLock(); }
        void Unlock() { pImpl->Unlock(this); }

        void* unk00[4];
        MutexImpl* pImpl;
    };

    class WaitConditionImpl
    {
    public:
        struct EventPoolEntry
        {
            HANDLE hEvent;
            EventPoolEntry* pNext;
            EventPoolEntry* pPrev;
        };

        EventPoolEntry* PopHead()
        {
            EventPoolEntry* pentry = pQueueHead;
            if (pentry)
            {
                if (pQueueHead->pNext)
                {
                    pQueueHead = pentry->pNext;
                    pQueueHead->pPrev = 0;
                }
                else
                {
                    pQueueHead = 0;
                    pQueueTail = 0;
                }
            }
            return pentry;
        }
        void NotifyAll();
        void Notify()
        {
            ::EnterCriticalSection(&WaitQueueLoc);
            EventPoolEntry* pentry = pQueueHead;
            if (pentry)
            {
                if (pQueueHead->pNext)
                {
                    pQueueHead = pentry->pNext;
                    pQueueHead->pPrev = 0;
                }
                else
                {
                    pQueueHead = 0;
                    pQueueTail = 0;
                }
                ::SetEvent(pentry->hEvent);
            }
            ::LeaveCriticalSection(&WaitQueueLoc);
        }

        CRITICAL_SECTION WaitQueueLoc;
        char unk28[8];
        EventPoolEntry* pQueueHead;
        EventPoolEntry* pQueueTail;
    };

    class WaitCondition
    {
    public:
        void Notify() { pImpl->Notify(); }

        WaitConditionImpl* pImpl;
    };

    class ThreadList
    {
    public:
        struct ThreadHashOp
        {
            UPInt operator()(const Thread* ptr) const { return (UPInt)ptr; }
        };

    private:
        void removeThread(Thread* pthread);

        HashSetBase<Thread*, ThreadHashOp, ThreadHashOp, AllocatorGH<Thread*, 2>, HashsetCachedEntry<Thread*, ThreadHashOp> > ThreadSet;
        Mutex ThreadMutex;
        WaitCondition ThreadsEmpty;
    };

    // src: PC_PDB_2019 0x14203fc40
    void WaitConditionImpl::NotifyAll()
    {
        ::EnterCriticalSection(&WaitQueueLoc);
        EventPoolEntry* pentry = PopHead();
        while (pentry)
        {
            ::SetEvent(pentry->hEvent);
            pentry = PopHead();
        }
        ::LeaveCriticalSection(&WaitQueueLoc);
    }
}
}   // namespace f4m_14203fc40

// @f4 0x14203fcd0
namespace f4m_14203fcd0 {
// Empty stub: returns immediately without touching any state.
void FUN_14203fcd0() {
}
}   // namespace f4m_14203fcd0

// @f4 0x14203fce0
namespace f4m_14203fce0 {
extern "C" __declspec(dllimport) unsigned long __stdcall SuspendThread(void* hThread);

namespace Scaleform {

template <class T>
struct AtomicInt
{
    volatile T Value;

    T ExchangeAdd_Sync(T val) { return (T)_InterlockedExchangeAdd((long*)&Value, (long)val); }
    void And_Sync(T val)
    {
        T oldValue;
        do { oldValue = Value; } while (_InterlockedCompareExchange((long*)&Value, (long)(oldValue & val), (long)oldValue) != (long)oldValue);
    }
    operator T() const { return Value; }
};

class Waitable
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual int Run();
    char pad08[0x30 - 0x8];
};

class Thread : public Waitable
{
public:
    AtomicInt<unsigned long> ThreadFlags;   // 0x30
    AtomicInt<long> SuspendCount;           // 0x34
    unsigned __int64 StackSize;             // 0x38
    int Processor;                          // 0x40
    int Priority;                           // 0x44
    void* ThreadHandle;                     // 0x48
    void* IdValue;                          // 0x50
    int ExitCode;                           // 0x58

    int PRun();
};

// src: PC_PDB_2019 0x14203fce0
int Thread::PRun()
{
    if (ThreadFlags & 8)
    {
        if (ThreadFlags & 1)
        {
            if (SuspendThread(ThreadHandle) != (unsigned long)-1)
                SuspendCount.ExchangeAdd_Sync(1);
        }
        ThreadFlags.And_Sync(~8u);
    }
    ExitCode = Run();
    return ExitCode;
}

}
}   // namespace f4m_14203fce0

// @f4 0x14203fe10
namespace f4m_14203fe10 {
// Empty stub: returns immediately without touching any state.
void FUN_14203fe10() {
}
}   // namespace f4m_14203fe10

// @f4 0x14203fe20
namespace f4m_14203fe20 {
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void *);

void FUN_14203fe20(int64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  ResetEvent((void *)(*argument2));
  value1 = *(uint64_t *)(argument1 + 0x28);
  argument2[2] = 0;
  argument2[1] = value1;
  *(uint64_t **)(argument1 + 0x28) = argument2;
  return;
}
}   // namespace f4m_14203fe20

// @f4 0x14203fe70
namespace f4m_14203fe70 {
extern "C" __declspec(dllimport) unsigned long __stdcall ResumeThread(void* hThread);

namespace Scaleform {

typedef int32_t SInt32;
typedef uint32_t UInt32;

template <class T>
class AtomicInt {
public:
    operator T() const { return Value; }
    T ExchangeAdd_Sync(T delta) { return _InterlockedExchangeAdd(&Value, delta); }

    volatile T Value;
};

class Waitable {
public:
    virtual ~Waitable();

    void* pHandlers;
    void* pHandlersLock;
};

class AcquireInterface {
public:
    virtual ~AcquireInterface();
};

class Thread : public Waitable, public AcquireInterface {
public:
    enum {
        SF_THREAD_STARTED = 0x01
    };

    bool Resume();

    void* ThreadFunction;
    void* UserHandle;
    AtomicInt<unsigned long> ThreadFlags;
    AtomicInt<long> SuspendCount;
    size_t StackSize;
    int Processor;
    int Priority;
    void* ThreadHandle;
    void* IdValue;
    int ExitCode;
};

// src: PC_PDB_2019 0x14203fe70
bool Thread::Resume() {
    if ((ThreadFlags & SF_THREAD_STARTED) == 0) {
        return 0;
    }
    SInt32 oldCount = SuspendCount.ExchangeAdd_Sync(-1);
    if (oldCount >= 1) {
        if (oldCount == 1) {
            if (::ResumeThread(ThreadHandle) != 0xFFFFFFFF) {
                return 1;
            }
        } else {
            return 1;
        }
    }
    return 0;
}

} // namespace Scaleform
}   // namespace f4m_14203fe70

// @f4 0x14203feb0
namespace f4m_14203feb0 {
struct CallbackHolder_14203feb0
{
    uint8_t unk00[0x20];
    void (*callback)(void* self, void* context);
    void* context;
};

void FUN_14203feb0(CallbackHolder_14203feb0* holder)
{
    void (*callback)(void*, void*) = holder->callback;
    if (callback == 0)
        return;
    callback(holder, holder->context);
}
}   // namespace f4m_14203feb0

// @f4 0x14203fed0
namespace f4m_14203fed0 {
// src: PC_PDB_2019 0x14203fed0

namespace Scaleform
{
class Thread;

namespace ThreadList
{
struct ThreadHashOp;
}

template <class Entry, class HashOp>
class HashsetCachedEntry
{
    void* m_pEntry;                 // entry storage
    unsigned __int64 m_CachedHash;  // cached hash of the entry

public:
    void SetCachedHash(unsigned __int64 hashValue)
    {
        m_CachedHash = hashValue;
    }
};
} // namespace Scaleform

template class Scaleform::HashsetCachedEntry<Scaleform::Thread*, Scaleform::ThreadList::ThreadHashOp>;
}   // namespace f4m_14203fed0

// @f4 0x14203fee0
namespace f4m_14203fee0 {
namespace Scaleform {

struct AtomicOpsRaw_4ByteImpl
{
    typedef long T;

    struct FullSync { };

    static bool CompareAndSet_NoSync(volatile T* p, T c, T val)
    {
        return _InterlockedCompareExchange((long*)p, val, c) == c;
    }
};

template <class O>
struct AtomicOpsRaw_DefImpl : public O
{
    typedef typename O::T O_T;
    typedef typename O::FullSync O_FullSync;

    static bool CompareAndSet_Sync(volatile O_T* p, O_T c, O_T val)
    {
        O_FullSync sync;
        (void)sync;
        return O::CompareAndSet_NoSync(p, c, val);
    }
};

template <int size> struct AtomicOpsRaw;
template <> struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl> { };

template <class C>
struct AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)> Ops;
    typedef typename Ops::T T;

    union C2T_union { C c; T t; };

    static bool CompareAndSet_Sync(volatile C* p, C c, C val)
    {
        C2T_union u, cu;
        u.c = val;
        cu.c = c;
        return Ops::CompareAndSet_Sync((T*)p, cu.t, u.t);
    }
};

template <class C>
class AtomicValueBase
{
protected:
    typedef AtomicOps<C> Ops;

public:
    volatile C Value;

    bool CompareAndSet_Sync(C c, C val) { return Ops::CompareAndSet_Sync(&Value, c, val); }
};

template <class T>
class AtomicInt : public AtomicValueBase<T>
{
public:
    T operator&=(T arg)
    {
        T comp, newVal;
        do {
            comp = this->Value;
            newVal = comp & arg;
        } while (!this->CompareAndSet_Sync(comp, newVal));
        return newVal;
    }
    T operator|=(T arg)
    {
        T comp, newVal;
        do {
            comp = this->Value;
            newVal = comp | arg;
        } while (!this->CompareAndSet_Sync(comp, newVal));
        return newVal;
    }
};

class Waitable
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    char pad08[0x30 - 0x8];
};

class Thread : public Waitable
{
public:
    AtomicInt<unsigned long> ThreadFlags;   // 0x30
    void SetExitFlag(bool exitFlag);
};

// src: PC_PDB_2019 0x14203fee0
void Thread::SetExitFlag(bool exitFlag)
{
    if (exitFlag)
        ThreadFlags |= 0x10;
    else
        ThreadFlags &= (unsigned long)~0x10;
}

}
}   // namespace f4m_14203fee0

// @f4 0x14203ff20
namespace f4m_14203ff20 {
// Empty stub: returns immediately without touching any state.
void FUN_14203ff20() {
}
}   // namespace f4m_14203ff20

// @f4 0x14203ff30
namespace f4m_14203ff30 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t);

uint8_t FUN_14203ff30(int argument1)
{
  Sleep((uint32_t)(argument1 * 1000));
  return 1;
}
}   // namespace f4m_14203ff30

// @f4 0x14203ff50
namespace f4m_14203ff50 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);
extern "C" uintptr_t __cdecl _beginthreadex(void* security, unsigned stackSize, unsigned (__stdcall* start)(void*), void* arg, unsigned flags, unsigned* threadId);
extern "C" bool FUN_14203e3c0(void* self, unsigned delay);
extern "C" void FUN_14210ebf0(void* self);
extern "C" void FUN_14210ec90(void* self);
extern "C" void FUN_14203f370(void* thread);
extern "C" void FUN_142040730(void* list, void* thread);
extern unsigned __int64 DAT_146577490;

namespace Scaleform {

unsigned int Thread_Win32StartFn(void* thread);

class __declspec(novtable) Thread {
public:
    enum ThreadState {
        NotRunning = 0,
        Running = 1,
        Suspended = 8
    };

    // src: PC_PDB_2019 0x14203ff50
    virtual bool Start(ThreadState initialState);
};

typedef volatile int32_t AtomicS32;
typedef volatile uint32_t AtomicU32;

static inline void* FieldPtr(void* base, uintptr_t offset)
{
    return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(base) + offset);
}

static inline uint32_t Load32(void* base, uintptr_t offset)
{
    return *reinterpret_cast<AtomicU32*>(FieldPtr(base, offset));
}

static inline int32_t LoadS32(void* base, uintptr_t offset)
{
    return *reinterpret_cast<AtomicS32*>(FieldPtr(base, offset));
}

static inline void* LoadPtr(void* base, uintptr_t offset)
{
    return *reinterpret_cast<void**>(FieldPtr(base, offset));
}

static inline void Store32(void* base, uintptr_t offset, uint32_t value)
{
    *reinterpret_cast<uint32_t*>(FieldPtr(base, offset)) = value;
}

static inline void StoreAtomic(void* base, uintptr_t offset, uint32_t value)
{
    *reinterpret_cast<AtomicU32*>(FieldPtr(base, offset)) = value;
}

static inline void StorePtr(void* base, uintptr_t offset, void* value)
{
    *reinterpret_cast<void**>(FieldPtr(base, offset)) = value;
}

// src: PC_PDB_2019 0x14203ff50
bool Thread::Start(ThreadState initialState)
{
    void* self = this;

    if (initialState == NotRunning)
        return false;

    if (LoadS32(self, 0x34) > 0 || (Load32(self, 0x30) & 1) != 0) {
        if (!FUN_14203e3c0(self, 0xFFFFFFFFu))
            return false;
    }

    void* handle = LoadPtr(self, 0x48);
    if (handle) {
        CloseHandle(handle);
        StorePtr(self, 0x48, nullptr);
    }

    FUN_14210ebf0(self);
    FUN_14203f370(self);

    Store32(self, 0x58, 0);
    StoreAtomic(self, 0x34, 0);
    StoreAtomic(self, 0x30, initialState == Running ? 1u : 8u);

    void* newHandle = reinterpret_cast<void*>(_beginthreadex(
        0, Load32(self, 0x38), Thread_Win32StartFn,
        self, 0, reinterpret_cast<unsigned*>(FieldPtr(self, 0x50))));
    StorePtr(self, 0x48, newHandle);

    if (!newHandle) {
        StoreAtomic(self, 0x30, 0);
        std::atomic_signal_fence(std::memory_order_seq_cst);
        FUN_14210ec90(self);
        FUN_142040730(reinterpret_cast<void*>(DAT_146577490), self);
        return false;
    }

    return true;
}

} // namespace Scaleform
}   // namespace f4m_14203ff50
