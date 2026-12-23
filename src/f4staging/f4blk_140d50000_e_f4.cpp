// src/f4staging/f4blk_140d50000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <windows.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x140d5e030
namespace f4m_140d5e030 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) {
        if (lock) {
            FUN_1400244d0(lock, 0);
        }
    }
    ~BSAutoLock() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};

struct UIMessage {
    uint32_t type;
    uint32_t unk04;
    bool first;
    uint8_t unk09[7];
    bool second;
    uint8_t unk11[0x6f];
};

extern bool DAT_1437905d8;
extern DWORD DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

class MessageQueue {
public:
    virtual void Unk00();
    virtual bool Post(UIMessage* message);
};

void FUN_140d60440(UIMessage* message);

struct UIBridge {
    void FUN_140d5e030(bool first, bool second);

    uint8_t unk00[0x10];
    MessageQueue* queue;
};

// Sends message 0x5b, queued from other threads.
void UIBridge::FUN_140d5e030(bool first, bool second) {
    UIMessage message;
    memset(&message, 0, sizeof(message));
    message.type = 0x5b;
    message.first = first;
    message.second = second;
    if (DAT_1437905d8) {
        DWORD owner = DAT_145ac64e8;
        if (owner != GetCurrentThreadId()) {
        bool posted;
        {
            BSAutoLock lock(&DAT_145ac6528);
            posted = queue->Post(&message);
        }
        if (posted) {
            return;
        }
        }
    }
    FUN_140d60440(&message);
}
}   // namespace f4m_140d5e030

// @f4 0x140d5e100
namespace f4m_140d5e100 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Counted0_140d5e100 { volatile long refCount; };
struct Counted8_140d5e100 { uint64_t unk00; volatile long refCount; };

template <class T>
struct Ptr_140d5e100 {
    Ptr_140d5e100(const Ptr_140d5e100& a_other) : ptr(a_other.ptr) {}
    T* ptr;
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Counted0_140d5e100* first;    // +0x08
    Counted8_140d5e100* second;   // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void FUN_140d5e100(Counted0_140d5e100* const& a_first, Counted8_140d5e100* const& a_second);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x5c with new references to both objects; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::FUN_140d5e100(Counted0_140d5e100* const& a_first, Counted8_140d5e100* const& a_second)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x5c;
    if (a_first) {
        _InterlockedIncrement(&a_first->refCount);
    }
    task.first = a_first;
    if (a_second) {
        _InterlockedIncrement(&a_second->refCount);
    }
    task.second = a_second;
    if (DAT_1437905d8) {
        const uint32_t owner = DAT_145ac64e8;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5e100

// @f4 0x140d5e380
namespace f4m_140d5e380 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct RefObject_140d5e380 {
    uint64_t unk00;
    volatile long refCount;   // +0x08
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    RefObject_140d5e380* arg1;   // +0x08
    float f0;        // +0x10
    uint32_t pad14;
    float f1;        // +0x18
    uint32_t pad1c;
    float f2;        // +0x20
    uint32_t pad24;
    float f3;        // +0x28
    uint8_t rest[0x54];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void FUN_140d5e380(RefObject_140d5e380* a_object, const float* a_values);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x5f with the object and four values; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::FUN_140d5e380(RefObject_140d5e380* a_object, const float* a_values)
{
    if (!a_object) {
        return;
    }
    _InterlockedIncrement(&a_object->refCount);
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x5f;
    task.arg1 = a_object;
    task.f0 = a_values[0];
    task.f1 = a_values[1];
    task.f2 = a_values[2];
    task.f3 = a_values[3];
    if (DAT_1437905d8) {
        const uint32_t owner = DAT_145ac64e8;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5e380

// @f4 0x140d5e550
namespace f4m_140d5e550 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t arg1;   // +0x08
    uint8_t rest[0x74];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void FUN_140d5e550(uint32_t a_arg1);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x65 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::FUN_140d5e550(uint32_t a_arg1)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x65;
    task.arg1 = a_arg1;
    if (DAT_1437905d8) {
        const uint32_t owner = DAT_145ac64e8;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5e550

// @f4 0x140d5e790
namespace f4m_140d5e790 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    float first;     // +0x08
    uint32_t pad0c;
    float second;    // +0x10
    uint8_t rest[0x6c];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void FUN_140d5e790(float a_first, float a_second);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x68 with two values; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::FUN_140d5e790(float a_first, float a_second)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x68;
    task.first = a_first;
    task.second = a_second;
    if (DAT_1437905d8) {
        const uint32_t owner = DAT_145ac64e8;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5e790

// @f4 0x140d5e930
namespace f4m_140d5e930 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <class T> class BSUntypedPointerHandle_ {};
template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };
template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

struct Ref_140d5e930 {
    uint8_t unk00[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Ref_140d5e930* object;   // +0x08
    bool first;          // +0x10
    uint8_t pad11[7];
    void* other;         // +0x18
    bool second;         // +0x20
    uint8_t pad21[7];
    bool third;          // +0x28
    uint8_t rest[0x57];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void FUN_140d5e930(Ref_140d5e930* a_object, bool a_first, void* a_other, bool a_second, bool a_third);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x6a with its arguments (a new reference to the object); queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::FUN_140d5e930(Ref_140d5e930* a_object, bool a_first, void* a_other, bool a_second, bool a_third)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x6a;
    task.object = a_object;
    task.first = a_first;
    task.other = a_other;
    task.second = a_second;
    task.third = a_third;
    if (a_object) {
        _InterlockedIncrement(&a_object->refCount);
    }
    if (DAT_1437905d8) {
        const uint32_t owner = DAT_145ac64e8;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5e930

// @f4 0x140d5ea30
namespace f4m_140d5ea30 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t arg1;   // +0x08
    uint32_t pad0c;
    uint32_t arg2;   // +0x10
    uint32_t pad14;
    float arg3;      // +0x18
    uint8_t rest[0x64];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void FUN_140d5ea30(const uint32_t& a_first, const uint32_t& a_second, float a_value);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x6b with two ids and a value; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::FUN_140d5ea30(const uint32_t& a_first, const uint32_t& a_second, float a_value)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x6b;
    task.arg1 = a_first;
    task.arg2 = a_second;
    task.arg3 = a_value;
    if (DAT_1437905d8) {
        const uint32_t owner = DAT_145ac64e8;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5ea30

// @f4 0x140d5ebd0
namespace f4m_140d5ebd0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <class T> class BSUntypedPointerHandle_ {};
template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };
template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t handle;   // +0x08
    uint32_t pad0c;
    void* arg2;        // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void FUN_140d5ebd0(TESObjectREFR* a_ref, void* a_arg);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x6d with its arguments; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::FUN_140d5ebd0(TESObjectREFR* a_ref, void* a_arg)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x6d;
    task.handle = a_ref->GetHandle().handle.handle;
    task.arg2 = a_arg;
    if (DAT_1437905d8) {
        const uint32_t owner = DAT_145ac64e8;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5ebd0

// @f4 0x140d5ecb0
namespace f4m_140d5ecb0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Ref2_140d5ecb0 {
    uint8_t unk00[0x8];
    volatile long refCount;   // +0x8
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t id;          // +0x08
    uint32_t pad0c;
    Ref2_140d5ecb0* other;    // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void FUN_140d5ecb0(const uint32_t& a_id, Ref2_140d5ecb0* a_other);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x6e with its arguments (new references held for the pointers); queues it unless on the owning thread,
// else runs it now.
void TaskQueueInterface::FUN_140d5ecb0(const uint32_t& a_id, Ref2_140d5ecb0* a_other)
{
    _InterlockedIncrement(&a_other->refCount);
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x6e;
    task.id = a_id;
    task.other = a_other;
    if (DAT_1437905d8) {
        const uint32_t owner = DAT_145ac64e8;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5ecb0

// @f4 0x140d5ed80
namespace f4m_140d5ed80 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Ref_140d5ed80 {
    bool TestFlag(uint32_t a_bit) const { return ((flags >> a_bit) & 1) != 0; }

    uint64_t unk00;
    volatile long refCount;   // +0x08
    uint8_t unk0c[0x84 - 0x0c];
    uint32_t flags;           // +0x84
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t id;         // +0x08
    uint32_t pad0c;
    Ref_140d5ed80* object;   // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void FUN_140d5ed80(const uint32_t& a_id, Ref_140d5ed80* a_object);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Marks the object queued (flag bit 30) and packs task 0x6f once; queues it unless on the owning thread, else runs it.
void TaskQueueInterface::FUN_140d5ed80(const uint32_t& a_id, Ref_140d5ed80* a_object)
{
    if (a_object->TestFlag(30)) {
        return;
    }
    a_object->flags |= 0x40000000;
    _InterlockedIncrement(&a_object->refCount);
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x6f;
    task.id = a_id;
    task.object = a_object;
    if (DAT_1437905d8) {
        const uint32_t owner = DAT_145ac64e8;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5ed80
