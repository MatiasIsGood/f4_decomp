// src/f4staging/f4blk_142910000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include <stdint.h>
#include <process.h>

// @f4 0x14291c020
namespace f4m_14291c020 {
namespace Umbra
{
class OutOfMemoryException
{
};

class Allocator
{
 public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

Allocator* FUN_1428e39d0();

class Mutex
{
 public:
    Mutex(Allocator* allocator);

 private:
    Allocator* m_allocator;
    HANDLE* m_imp;
};

// src: PDB 1.10.155 0x14291c020 (Umbra::Mutex::Mutex)
Mutex::Mutex(Allocator* allocator) : m_allocator(allocator)
{
    if (!m_allocator)
        m_allocator = FUN_1428e39d0();
    HANDLE* imp = (HANDLE*)m_allocator->allocate(sizeof(HANDLE), 0);
    if (!imp)
        throw OutOfMemoryException();
    *imp = CreateMutexA(0, FALSE, 0);
    m_imp = imp;
}
}
}   // namespace f4m_14291c020

// @f4 0x14291c0a0
namespace f4m_14291c0a0 {
void* AllocateDefaultAlignedBytes(size_t size);

namespace Umbra
{
class String
{
 public:
    const char* toCharPtr() const
    {
        return m_data != m_inline ? m_data : 0;
    }

    void* m_allocator;
    char m_inline[8];
    const char* m_data;
};

class SemaphoreImp
{
 public:
    SemaphoreImp(const String& name, int initialCount, int maxCount)
    {
        m_handle = CreateSemaphoreA(0, initialCount, maxCount, name.toCharPtr());
    }

    static void* operator new(size_t size)
    {
        return AllocateDefaultAlignedBytes(size);
    }

    HANDLE m_handle;
};

class Semaphore
{
 public:
    Semaphore(const String& name, int initialCount, int maxCount);

 private:
    SemaphoreImp* m_imp;
};

// src: PDB 1.10.155 0x14291c0a0 (Umbra::Semaphore::Semaphore)
Semaphore::Semaphore(const String& name, int initialCount, int maxCount)
{
    m_imp = new SemaphoreImp(name, initialCount, maxCount);
}
}
}   // namespace f4m_14291c0a0

// @f4 0x14291c130
namespace f4m_14291c130 {
extern "C" void* FUN_1400030d0(uint64_t size);
extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreA(void* attrs, long initial, long max, const char* name);
extern "C" void* DAT_142c17268;

struct SemaphoreHolder_14291c130 {
    void* handle;
};

extern "C" SemaphoreHolder_14291c130** FUN_14291c130(SemaphoreHolder_14291c130** out, long initial, long max)
{
    SemaphoreHolder_14291c130* mem = static_cast<SemaphoreHolder_14291c130*>(FUN_1400030d0(8));
    if (mem != nullptr) {
        mem->handle = CreateSemaphoreA(nullptr, initial, max, nullptr);
        *out = mem;
    } else {
        *out = nullptr;
    }
    return out;
}
}   // namespace f4m_14291c130

// @f4 0x14291c1a0
namespace f4m_14291c1a0 {
namespace Umbra
{
class OutOfMemoryException
{
};

class Allocator
{
 public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

Allocator* FUN_1428e39d0();

class CriticalSection
{
 public:
    CriticalSection(Allocator* allocator)
    {
        FUN_14291beb0(allocator);
    }

    void FUN_14291beb0(Allocator* allocator);

 private:
    Allocator* m_allocator;
    void* m_imp;
};

class ThreadImp
{
 public:
    ThreadImp(Allocator* allocator) : m_lock(allocator)
    {
        m_id = 0;
        m_param = 0;
        m_priority = -1;
        m_func = 0;
        m_handle = 0;
        m_running = 0;
    }

    void* m_handle;
    int m_id;
    void* m_func;
    void* m_param;
    int m_priority;
    int m_running;
    CriticalSection m_lock;
};

}

namespace Umbra
{
inline void* allocateOrThrow(Allocator* allocator, size_t size)
{
    void* p = allocator->allocate(size, 0);
    if (!p)
        throw OutOfMemoryException();
    return p;
}

class Thread
{
 public:
    Thread(Allocator* allocator);

 private:
    Allocator* m_allocator;
    ThreadImp* m_imp;
};

// src: PDB 1.10.155 0x14291c1a0 (Umbra::Thread::Thread)
Thread::Thread(Allocator* allocator) : m_allocator(allocator)
{
    if (!m_allocator)
        m_allocator = FUN_1428e39d0();
    m_imp = new (allocateOrThrow(m_allocator, sizeof(ThreadImp))) ThreadImp(m_allocator);
}
}
}   // namespace f4m_14291c1a0

// @f4 0x14291c240
namespace f4m_14291c240 {
class Allocator_14291c240 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Free(void* block);  // slot 2
};
struct Object_14291c240 {
    Allocator_14291c240* allocator;  // 00
    CRITICAL_SECTION* lock;          // 08
};

// Destroys the lock (when there is one) and frees it through the allocator.
void FUN_14291c240(Object_14291c240* object)
{
    if (object->lock) {
        DeleteCriticalSection(object->lock);
        object->allocator->Free(object->lock);
    }
}
}   // namespace f4m_14291c240

// @f4 0x14291c2a0
namespace f4m_14291c2a0 {
// Closes the handle and clears it.
void FUN_14291c2a0(HANDLE* handle)
{
    CloseHandle(*handle);
    *handle = 0;
}
}   // namespace f4m_14291c2a0

// @f4 0x14291c2c0
namespace f4m_14291c2c0 {
extern "C" void FUN_14291cd20(void* self, int flags);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* section);
extern "C" void* DAT_142c17318;

struct FUN_14291be10_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
    void* unk30;
};

extern "C" void FUN_14291c2c0(FUN_14291be10_Struct* self)
{
    FUN_14291cd20(self, -1);
    void* section = self->unk30;
    if (section != nullptr) {
        DeleteCriticalSection(section);
        void* allocator = self->unk28;
        void* block = self->unk30;
        void** vtable = *reinterpret_cast<void***>(allocator);
        typedef void (*FreeFunc)(void*, void*);
        FreeFunc func = reinterpret_cast<FreeFunc>(vtable[2]);
        func(allocator, block);
    }
}
}   // namespace f4m_14291c2c0

// @f4 0x14291c300
namespace f4m_14291c300 {
class Allocator_14291c300 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Free(void* block);  // slot 2
};
struct Object_14291c300 {
    Allocator_14291c300* allocator;  // 00
    HANDLE* handle;                  // 08
};

// Closes the handle (when there is one) and frees its block through the allocator.
void FUN_14291c300(Object_14291c300* object)
{
    if (object->handle) {
        CloseHandle(*object->handle);
        object->allocator->Free(object->handle);
    }
}
}   // namespace f4m_14291c300

// @f4 0x14291c350
namespace f4m_14291c350 {
void FUN_140003110(void* memory);

// Closes and frees the held handle block, then clears the holder.
void FUN_14291c350(HANDLE** holder)
{
    HANDLE* handle = *holder;
    if (handle) {
        CloseHandle(*handle);
        *handle = 0;
        FUN_140003110(handle);
    }
    *holder = 0;
}
}   // namespace f4m_14291c350

// @f4 0x14291c3b0
namespace f4m_14291c3b0 {
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* section);

class Allocator_14291c3b0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Free(void* block);
};

struct Owned_14291c3b0
{
    char pad00[0x28];
    Allocator_14291c3b0* allocator;     // 0x28
    void* section;                      // 0x30
};

void FUN_14291cd20(Owned_14291c3b0* owned, int mode);

class Holder_14291c3b0
{
public:
    void FUN_14291c3b0();

    Allocator_14291c3b0* allocator;     // 0x00
    Owned_14291c3b0* owned;             // 0x08
};

void Holder_14291c3b0::FUN_14291c3b0()
{
    Owned_14291c3b0* object = owned;
    if (object)
    {
        FUN_14291cd20(object, -1);
        if (object->section)
        {
            DeleteCriticalSection(object->section);
            object->allocator->Free(object->section);
        }
        allocator->Free(owned);
    }
}
}   // namespace f4m_14291c3b0

// @f4 0x14291c410
namespace f4m_14291c410 {
void FUN_140003110(void* memory);

// Destroys the critical section, freeing it when flags bit 0 is set.
CRITICAL_SECTION* FUN_14291c410(CRITICAL_SECTION* section, uint32_t flags)
{
    DeleteCriticalSection(section);
    if (flags & 1) {
        FUN_140003110(section);
    }
    return section;
}
}   // namespace f4m_14291c410

// @f4 0x14291c440
namespace f4m_14291c440 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

void FreeDefaultAlignedAllocation(void* p);

class HandleOwner_14291c440
{
public:
    ~HandleOwner_14291c440() throw() { CloseHandle(handle); }

    static void operator delete(void* memory) { FreeDefaultAlignedAllocation(memory); }

    void* FUN_14291c440(uint32_t flags);

    void* handle;       // 0x00
};

void* HandleOwner_14291c440::FUN_14291c440(uint32_t flags)
{
    this->HandleOwner_14291c440::~HandleOwner_14291c440();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_14291c440

// @f4 0x14291c480
namespace f4m_14291c480 {
struct Object_14291c480 {
    HANDLE handle;
};
void FUN_140003110(void* memory);

// Closes the handle, freeing the object when flags bit 0 is set.
Object_14291c480* FUN_14291c480(Object_14291c480* object, uint32_t flags)
{
    CloseHandle(object->handle);
    object->handle = 0;
    if (flags & 1) {
        FUN_140003110(object);
    }
    return object;
}
}   // namespace f4m_14291c480

// @f4 0x14291c4c0
namespace f4m_14291c4c0 {
extern "C" void FUN_14291cd20(void* self, int32_t flags);
extern "C" void* DAT_142c17318;
extern "C" void FUN_140003110(void* ptr);

struct Cls_14291c4c0 {
    uint8_t unk00[0x28];
    void* allocator;
    void* criticalSection;
};

extern "C" Cls_14291c4c0* FUN_14291c4c0(Cls_14291c4c0* self, uint32_t flags)
{
    FUN_14291cd20(self, -1);
    if (self->criticalSection != nullptr) {
        typedef void(__stdcall* DeleteCriticalSectionFn)(void*);
        reinterpret_cast<DeleteCriticalSectionFn>(DAT_142c17318)(self->criticalSection);
        void** vtable = *reinterpret_cast<void***>(self->allocator);
        typedef void(__fastcall* FreeFn)(void*, void*);
        reinterpret_cast<FreeFn>(vtable[2])(self->allocator, self->criticalSection);
    }
    if (flags & 1) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_14291c4c0

// @f4 0x14291c510
namespace f4m_14291c510 {
void FUN_140003110(void *object);

extern void *DAT_1430a1610;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_14291c510(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_1430a1610;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_14291c510

// @f4 0x14291c540
namespace f4m_14291c540 {
uint64_t FUN_140003110(uint64_t);
uint64_t FUN_14291cd20(uint64_t, uint32_t);
class DispatchInterface14291c540_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface14291c540_42 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t FUN_14291c540(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value151 == 0)) {
        FUN_14291cd20(value151, (arg2 | 0xffffffffu));
        const uint64_t value401 = *reinterpret_cast<const uint64_t*>(value151 + 0x30);
        if (!(value401 == 0)) {
            DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(value401));
            const uint64_t value551 = *reinterpret_cast<const uint64_t*>(value151 + 0x28);
            const uint64_t value591 = *reinterpret_cast<const uint64_t*>(value151 + 0x30);
            const uint64_t value631 = *reinterpret_cast<const uint64_t*>(value551);
            reinterpret_cast<DispatchInterface14291c540_42*>(value551)->Invoke(value591);
        }
        const uint64_t value691 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value721 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value761 = *reinterpret_cast<const uint64_t*>(value691);
        reinterpret_cast<DispatchInterface14291c540_4f*>(value691)->Invoke(value721);
    }
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        FUN_140003110(arg1);
    }
    return arg1;
}
}   // namespace f4m_14291c540

// @f4 0x14291c620
namespace f4m_14291c620 {
extern void (*DAT_142c17528)(void);

void FUN_14291c620(void)
{
    DAT_142c17528();
    return;
}
}   // namespace f4m_14291c620

// @f4 0x14291c630
namespace f4m_14291c630 {
extern "C" {
    typedef uint32_t (__stdcall *PFN_WaitForSingleObject)(void* hHandle, uint32_t dwMilliseconds);
    extern PFN_WaitForSingleObject DAT_142c172a8;
}

bool FUN_14291c630(void* param_rcx)
{
    void* handle = *reinterpret_cast<void**>(param_rcx);
    uint32_t result = DAT_142c172a8(handle, 0);

    return (result == 0);
}
}   // namespace f4m_14291c630

// @f4 0x14291c650
namespace f4m_14291c650 {
// True when the event behind the holder is already signalled (does not wait).
bool FUN_14291c650(HANDLE** holder)
{
    return WaitForSingleObject(**holder, 0) == WAIT_OBJECT_0;
}
}   // namespace f4m_14291c650

// @f4 0x14291c6b0
namespace f4m_14291c6b0 {
extern "C" __declspec(dllimport) int __stdcall TlsFree(unsigned long index);

namespace Umbra {

// Thread: a thread and its thread-local storage slots.
class Thread {
public:
    static void freeTls(int index);  // src: modding community (Buffout 4 PDB)
};

// Frees a thread-local storage slot; -1 means none was allocated.
void Thread::freeTls(int index)
{
    if (index != -1) {
        TlsFree(index);
    }
}

}  // namespace Umbra
}   // namespace f4m_14291c6b0

// @f4 0x14291c6c0
namespace f4m_14291c6c0 {
namespace Umbra
{
    class OutOfMemoryException
    {
    };

    class Allocator
    {
    public:
        virtual ~Allocator();
        virtual void* allocate(size_t size, const char* info);
        virtual void deallocate(void* ptr);
    };
}

// The default allocator.
Umbra::Allocator* FUN_1428e39d0();

inline void* AllocateOrThrow(Umbra::Allocator* allocator, size_t size)
{
    void* memory = allocator->allocate(size, 0);
    if (!memory)
        throw Umbra::OutOfMemoryException();
    return memory;
}

struct NodeArray
{
    NodeArray(Umbra::Allocator* allocator)
    {
        FUN_14291beb0(allocator);
    }

    void FUN_14291beb0(Umbra::Allocator* allocator);

    void* data;
    uint32_t size;
    uint32_t capacity;
};

struct State
{
    State(Umbra::Allocator* allocator) : nodes(allocator)
    {
        unk08 = 0;
        unk18 = 0;
        unk20 = -1;
        unk10 = 0;
        unk00 = 0;
        unk24 = 0;
    }

    void* unk00;
    uint32_t unk08;
    void* unk10;
    void* unk18;
    int32_t unk20;
    uint32_t unk24;
    NodeArray nodes;
};

struct Context
{
    Context(Umbra::Allocator* a = 0) : allocator(a)
    {
        if (!allocator)
            allocator = FUN_1428e39d0();
        state = new (AllocateOrThrow(allocator, sizeof(State))) State(allocator);
    }

    Umbra::Allocator* allocator;
    State* state;
};

Context* FUN_14291c6c0()
{
    return new (AllocateOrThrow(FUN_1428e39d0(), sizeof(Context))) Context();
}
}   // namespace f4m_14291c6c0

// @f4 0x14291c7c0
namespace f4m_14291c7c0 {
// The number of processors the system reports.
DWORD FUN_14291c7c0()
{
    SYSTEM_INFO info;
    GetSystemInfo(&info);
    return info.dwNumberOfProcessors;
}
}   // namespace f4m_14291c7c0

// @f4 0x14291c7e0
namespace f4m_14291c7e0 {
struct Object_14291c7e0 {
    char pad00[0x20];
    uint32_t value;          // 20
    char pad24[0xc];
    CRITICAL_SECTION* lock;  // 30
};

// The value at +0x20, read under the object's lock.
uint32_t FUN_14291c7e0(Object_14291c7e0* object)
{
    EnterCriticalSection(object->lock);
    uint32_t value = object->value;
    LeaveCriticalSection(object->lock);
    return value;
}
}   // namespace f4m_14291c7e0

// @f4 0x14291c830
namespace f4m_14291c830 {
struct Object_14291c830 {
    char pad00[0x20];
    uint32_t state;          // 20
    char pad24[0xc];
    CRITICAL_SECTION* lock;  // 30
};

// True when the state at +0x20, read under the object's lock, is 2.
bool FUN_14291c830(Object_14291c830* object)
{
    EnterCriticalSection(object->lock);
    uint32_t state = object->state;
    LeaveCriticalSection(object->lock);
    return state == 2;
}
}   // namespace f4m_14291c830

// @f4 0x14291c870
namespace f4m_14291c870 {
struct Object_14291c830 {
    char pad00[0x20];
    uint32_t state;          // 20
    char pad24[0xc];
    CRITICAL_SECTION* lock;  // 30
};
struct Holder_14291c870 {
    char pad00[8];
    Object_14291c830* object;  // 08
};

// True when the held object's state, read under its lock, is 2.
bool FUN_14291c870(Holder_14291c870* holder)
{
    Object_14291c830* object = holder->object;
    EnterCriticalSection(object->lock);
    uint32_t state = object->state;
    LeaveCriticalSection(object->lock);
    return state == 2;
}
}   // namespace f4m_14291c870

// @f4 0x14291c930
namespace f4m_14291c930 {
extern "C" void FUN_14291cd20(void* self, uint32_t flags);
extern "C" void* FUN_1428e39d0();
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* cs);

struct Cls_14291c930 {
    void* unk00;
    void* unk08;
};

struct Inner_14291c930 {
    uint8_t unk00[0x28];
    void* unk28;
    void* unk30;
};

extern "C" void FUN_14291c930(Cls_14291c930* self)
{
    if (self == nullptr) {
        return;
    }
    Inner_14291c930* inner = static_cast<Inner_14291c930*>(self->unk08);
    if (inner != nullptr) {
        FUN_14291cd20(inner, 0xFFFFFFFFU);
        void* cs = inner->unk30;
        if (cs != nullptr) {
            DeleteCriticalSection(cs);
            void** vtbl = *reinterpret_cast<void***>(inner->unk28);
            reinterpret_cast<void(*)(void*, void*)>(vtbl[2])(inner->unk28, inner->unk30);
        }
        void** vtbl2 = *reinterpret_cast<void***>(self->unk00);
        reinterpret_cast<void(*)(void*, void*)>(vtbl2[2])(self->unk00, self->unk08);
    }
    void* mgr = FUN_1428e39d0();
    void** vtbl3 = *reinterpret_cast<void***>(mgr);
    reinterpret_cast<void(*)(void*, void*)>(vtbl3[2])(mgr, self);
}
}   // namespace f4m_14291c930

// @f4 0x14291c9a0
namespace f4m_14291c9a0 {
extern "C" __declspec(dllimport) uintptr_t __cdecl _beginthreadex(void* security, uint32_t stackSize, uint32_t(__stdcall* startAddress)(void*), void* argList, uint32_t initFlag, uint32_t* thrdAddr);
extern "C" __declspec(dllimport) int __stdcall SetThreadPriority(void* handle, int priority);
extern "C" uint32_t __stdcall FUN_14291cb80(void* arg);

struct Cls_14291c9a0 {
    void* thread;
    uint8_t unk08[0x10];
    void* unk18;
    uint32_t unk20;
    int unk24;
};

extern "C" bool FUN_14291c9a0(Cls_14291c9a0* self, void* arg)
{
    self->unk18 = arg;
    self->unk20 = 0;
    uintptr_t handle = _beginthreadex(nullptr, 0, FUN_14291cb80, self, 0, nullptr);
    self->thread = reinterpret_cast<void*>(handle);
    if (handle == 0) {
        self->unk20 = 2;
        return false;
    }
    if (self->unk24 != 0) {
        SetThreadPriority(self->thread, self->unk24);
    }
    return true;
}
}   // namespace f4m_14291c9a0

// @f4 0x14291ca00
namespace f4m_14291ca00 {
struct ThreadInfo
{
    uintptr_t handle;
    uint8_t unknown008[0x10];
    void* unknown018;
    uint32_t status;
    int priority;
};

struct ThreadManager
{
    uint8_t unknown000[8];
    ThreadInfo* thread;
};

unsigned __stdcall FUN_14291cb80(void* context);

bool FUN_14291ca00(ThreadManager* manager, void* context)
{
    ThreadInfo* thread = manager->thread;
    thread->unknown018 = context;
    thread->status = 0;
    uintptr_t handle = _beginthreadex(NULL, 0, FUN_14291cb80, thread, 0, NULL);
    thread->handle = handle;
    if (handle == 0)
    {
        thread->status = 2;
        return false;
    }
    if (thread->priority != 0)
        SetThreadPriority((HANDLE)handle, thread->priority);
    return true;
}
}   // namespace f4m_14291ca00

// @f4 0x14291cac0
namespace f4m_14291cac0 {
struct Object_14291cac0 {
    char pad00[0x20];
    uint32_t value;               // 20
    char pad24[0xc];
    CRITICAL_SECTION* lock;       // 30
};

// Sets the value at +0x20 under the object's lock.
void FUN_14291cac0(Object_14291cac0* object, uint32_t value)
{
    EnterCriticalSection(object->lock);
    object->value = value;
    LeaveCriticalSection(object->lock);
}
}   // namespace f4m_14291cac0

// @f4 0x14291cb80
namespace f4m_14291cb80 {
class Task_14291cbe0 {
public:
    virtual void Unk00();
    virtual int Run(void* argument);  // slot 1
};
struct Job_14291cbe0 {
    char pad00[8];
    int32_t result;          // 08
    char pad0c[4];
    Task_14291cbe0* task;    // 10
    void* argument;          // 18
    int32_t state;           // 20
    char pad24[0xc];
    CRITICAL_SECTION* lock;  // 30
};

// Runs the job's task (slot 1) with its argument, marking it running (1) and then done (2) under its lock.
int FUN_14291cb80(Job_14291cbe0* job)
{
    EnterCriticalSection(job->lock);
    job->state = 1;
    LeaveCriticalSection(job->lock);
    job->result = job->task->Run(job->argument);
    EnterCriticalSection(job->lock);
    job->state = 2;
    LeaveCriticalSection(job->lock);
    return 0;
}
}   // namespace f4m_14291cb80

// @f4 0x14291cbe0
namespace f4m_14291cbe0 {
class Task_14291cbe0 {
public:
    virtual void Unk00();
    virtual int Run(void* argument);  // slot 1
};
struct Job_14291cbe0 {
    char pad00[8];
    int32_t result;          // 08
    char pad0c[4];
    Task_14291cbe0* task;    // 10
    void* argument;          // 18
    int32_t state;           // 20
    char pad24[0xc];
    CRITICAL_SECTION* lock;  // 30
};

// Runs the job's task (slot 1) with its argument, marking it running (1) and then done (2) under its lock.
void FUN_14291cbe0(Job_14291cbe0* job)
{
    EnterCriticalSection(job->lock);
    job->state = 1;
    LeaveCriticalSection(job->lock);
    job->result = job->task->Run(job->argument);
    EnterCriticalSection(job->lock);
    job->state = 2;
    LeaveCriticalSection(job->lock);
}
}   // namespace f4m_14291cbe0

// @f4 0x14291cc60
namespace f4m_14291cc60 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);

struct Event_14291cc60
{
    void* handle;

    bool FUN_14291cc60(unsigned long milliseconds);
};

bool Event_14291cc60::FUN_14291cc60(unsigned long milliseconds)
{
    return WaitForSingleObject(handle, milliseconds) == 0;
}
}   // namespace f4m_14291cc60

// @f4 0x14291cc80
namespace f4m_14291cc80 {
// True when the event behind the holder is signalled (waits for it).
bool FUN_14291cc80(HANDLE** holder, DWORD timeout)
{
    return WaitForSingleObject(**holder, timeout) == WAIT_OBJECT_0;
}
}   // namespace f4m_14291cc80

// @f4 0x14291cca0
namespace f4m_14291cca0 {
// True when the event the holder points to is signalled (waits for it).
bool FUN_14291cca0(HANDLE* handle, DWORD timeout)
{
    return WaitForSingleObject(*handle, timeout) == WAIT_OBJECT_0;
}
}   // namespace f4m_14291cca0

// @f4 0x14291ccc0
namespace f4m_14291ccc0 {
struct Object_14291ccc0 {
    char pad00[8];
    HANDLE* event;  // 08
};

// True when the object's event is signalled (waits for it).
bool FUN_14291ccc0(Object_14291ccc0* object, DWORD timeout)
{
    return WaitForSingleObject(*object->event, timeout) == WAIT_OBJECT_0;
}
}   // namespace f4m_14291ccc0

// @f4 0x14291cd20
namespace f4m_14291cd20 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	char pad08[0x18];
	unsigned int u20;
	char pad24[0xc];
	unsigned __int64 u30;
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void*, unsigned long);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);

unsigned char FUN_14291cd20(Object* apThis, unsigned int auiArg1)
{
	EnterCriticalSection((void*)apThis->u30);
	unsigned int v0 = apThis->u20;
	LeaveCriticalSection((void*)apThis->u30);
	if (v0 != 0xffffffff)
	{
	unsigned int r2 = (unsigned int)WaitForSingleObject((void*)apThis->u0, (unsigned int)auiArg1);
	if ((unsigned int)r2 == 0x102)
	{
	return 0;
	}
	CloseHandle((void*)apThis->u0);
	apThis->u0 = 0;
	}
	return 1;
}
}   // namespace f4m_14291cd20

// @f4 0x14291ce00
namespace f4m_14291ce00 {
extern const uint32_t DAT_1430a1620[256];

// CRC-32 of the buffer.
uint32_t FUN_14291ce00(const void* buffer, size_t length) {
    const uint8_t* data = static_cast<const uint8_t*>(buffer);
    uint32_t crc = 0xffffffff;
    while (length--) {
        crc = DAT_1430a1620[(static_cast<uint64_t>(*data++) ^ crc) & 0xff] ^ (crc >> 8);
    }
    return ~crc;
}
}   // namespace f4m_14291ce00

// @f4 0x14291ce50
namespace f4m_14291ce50 {
extern const unsigned int DAT_1430a1620[256];

namespace Umbra
{
// src: PDB 1.10.155 0x14291ce50 (Umbra::crc32Hash)
unsigned int crc32Hash(const unsigned int* data, size_t size)
{
    unsigned int crc = 0xffffffff;
    for (; size; size -= 4)
    {
        unsigned int word = *data++;
        for (int i = 0; i < 4; i++)
        {
            crc = DAT_1430a1620[(crc ^ word) & 0xff] ^ (crc >> 8);
            word >>= 8;
        }
    }
    return ~crc;
}
}
}   // namespace f4m_14291ce50

// @f4 0x14291cfa0
namespace f4m_14291cfa0 {
// Builds the final padded block(s) of a 64-byte-block hash: the trailing bytes, a 0x80 marker, zero fill and the
// message length in bits as a big-endian 64-bit value. Returns the number of 64-byte blocks written.
size_t FUN_14291cfa0(const uint8_t* data, size_t length, uint8_t* out)
{
    size_t remaining = length & 0x3f;
    size_t extraBlock = remaining + 9 > 0x40;
    size_t blocks = extraBlock + 1;
    size_t padding = blocks * 0x40 - remaining - 9;
    const uint8_t* tail = data + (length & ~static_cast<size_t>(0x3f));
    while (remaining)
    {
        *out++ = *tail++;
        --remaining;
    }
    *out++ = 0x80;
    for (size_t i = 0; i < padding; ++i)
        *out++ = 0;
    uint64_t bits = length * 8;
    *out++ = static_cast<uint8_t>(bits >> 56);
    *out++ = static_cast<uint8_t>(bits >> 48);
    *out++ = static_cast<uint8_t>(bits >> 40);
    *out++ = static_cast<uint8_t>(bits >> 32);
    *out++ = static_cast<uint8_t>(bits >> 24);
    *out++ = static_cast<uint8_t>(bits >> 16);
    *out++ = static_cast<uint8_t>(bits >> 8);
    *out = static_cast<uint8_t>(bits);
    return blocks;
}
}   // namespace f4m_14291cfa0
