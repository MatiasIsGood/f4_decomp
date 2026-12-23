// src/f4staging/f4blk_140d50000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <string.h>
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x140d5f040
namespace f4m_140d5f040 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t id;       // +0x08
    uint32_t pad0c;
    void* first;       // +0x10
    void* second;      // +0x18
    uint8_t rest[0x60];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void FUN_140d5f040(const uint32_t& a_id, void* a_first, void* a_second);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x75 with the id and two pointers; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::FUN_140d5f040(const uint32_t& a_id, void* a_first, void* a_second)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x75;
    task.id = a_id;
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
}   // namespace f4m_140d5f040

// @f4 0x140d5f820
namespace f4m_140d5f820 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct RefObject_140d5f820_1 {
    uint8_t unk00[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    RefObject_140d5f820_1* arg1;   // +0x08
    bool arg2;   // +0x10
    uint8_t rest[0x6f];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void FUN_140d5f820(RefObject_140d5f820_1* a_arg1, bool a_arg2);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x79 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::FUN_140d5f820(RefObject_140d5f820_1* a_arg1, bool a_arg2)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x79;
    task.arg1 = a_arg1;
    task.arg2 = a_arg2;
    _InterlockedIncrement(&a_arg1->refCount);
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
}   // namespace f4m_140d5f820

// @f4 0x140d5f8f0
namespace f4m_140d5f8f0 {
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
    bool arg2;         // +0x10
    uint8_t pad11[7];
    bool arg3;         // +0x18
    uint8_t rest[0x67];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void FUN_140d5f8f0(TESObjectREFR* a_ref, bool a_first, bool a_second);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x7a with its arguments; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::FUN_140d5f8f0(TESObjectREFR* a_ref, bool a_first, bool a_second)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x7a;
    task.handle = a_ref->GetHandle().handle.handle;
    task.arg2 = a_first;
    task.arg3 = a_second;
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
}   // namespace f4m_140d5f8f0

// @f4 0x140d5f9e0
namespace f4m_140d5f9e0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

void FUN_1400244d0(BSSpinLock* lock, const char* name);

// Locks a spin lock for the scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock() {
        lock->Unlock();
    }

    BSSpinLock* lock;
};

struct HandleObject {
    uint8_t unk00[0x28];
    volatile long refCount;
};

struct GameEvent {
    uint32_t type;
    uint32_t unk04;
    HandleObject* source;
    HandleObject* target;
    uint8_t unk18[0x68];
};

class EventSink {
public:
    virtual void Unk00();
    virtual bool Handle(GameEvent* event);
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;
void FUN_140d60440(GameEvent* event);

struct EventDispatcher {
    void FUN_140d5f9e0(HandleObject* source, HandleObject* target);

    uint8_t unk00[0x10];
    EventSink* sink;
};

// Sends event 0x7b for source and target, queueing it unless the sink handles it immediately.
void EventDispatcher::FUN_140d5f9e0(HandleObject* source, HandleObject* target) {
    GameEvent event;
    memset(&event, 0, sizeof(event));
    event.type = 0x7b;
    event.source = source;
    event.target = target;
    _InterlockedIncrement(&source->refCount);
    if (target) {
        _InterlockedIncrement(&target->refCount);
    }
    if (DAT_1437905d8) {
        uint32_t owner = DAT_145ac64e8;
        if (owner != GetCurrentThreadId()) {
            bool handled;
            {
                BSAutoLock guard(&DAT_145ac6528);
                handled = sink->Handle(&event);
            }
            if (handled) {
                return;
            }
        }
    }
    FUN_140d60440(&event);
}
}   // namespace f4m_140d5f9e0

// @f4 0x140d5fac0
namespace f4m_140d5fac0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Ref_140d5fac0 {
    uint64_t unk00;
    volatile long refCount;   // +0x08
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Ref_140d5fac0* object;   // +0x08
    void* other;         // +0x10
    float value;         // +0x18
    uint32_t pad1c;
    bool first;          // +0x20
    uint8_t pad21[7];
    bool second;         // +0x28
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
    void FUN_140d5fac0(Ref_140d5fac0* a_object, void* a_other, float a_value, bool a_first, bool a_second);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x7c with its arguments (a new reference to the object); queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::FUN_140d5fac0(Ref_140d5fac0* a_object, void* a_other, float a_value, bool a_first, bool a_second)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x7c;
    task.object = a_object;
    task.other = a_other;
    task.value = a_value;
    task.first = a_first;
    task.second = a_second;
    _InterlockedIncrement(&a_object->refCount);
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
}   // namespace f4m_140d5fac0
