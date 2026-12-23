// src/f4staging/f4blk_140d50000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <string.h>
#include <intrin.h>
#include <emmintrin.h>
#include "NiPoint3.h"

// @f4 0x140d5a090
namespace f4m_140d5a090 {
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

struct RefCounted {
    uint64_t unk00;
    volatile long refCount;
};

struct GameEvent {
    uint32_t type;
    uint32_t unk04;
    RefCounted* source;
    RefCounted* target;
    uint32_t value;
    uint32_t unk1c;
    uint32_t extra;
    uint8_t unk24[0x5c];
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
    void FUN_140d5a090(RefCounted* source, RefCounted* target, uint32_t value, uint32_t extra);

    uint8_t unk00[0x10];
    EventSink* sink;
};

// Sends event 0x10 for source and target, queueing it unless the sink handles it immediately.
void EventDispatcher::FUN_140d5a090(RefCounted* source, RefCounted* target, uint32_t value, uint32_t extra) {
    if (!source) {
        return;
    }
    _InterlockedIncrement(&source->refCount);
    if (target) {
        _InterlockedIncrement(&target->refCount);
    }
    GameEvent event;
    memset(&event, 0, sizeof(event));
    event.type = 0x10;
    event.source = source;
    event.target = target;
    event.value = value;
    event.extra = extra;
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
}   // namespace f4m_140d5a090

// @f4 0x140d5a260
namespace f4m_140d5a260 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Ref1_140d5a260 {
    uint8_t unk00[0x8];
    volatile long refCount;   // +0x8
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Ref1_140d5a260* object;   // +0x08
    uint32_t value;       // +0x10
    uint32_t pad14;
    bool flag;            // +0x18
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
    void FUN_140d5a260(Ref1_140d5a260* a_object, uint32_t a_value, bool a_flag);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x1f with its arguments (new references held for the pointers); queues it unless on the owning thread,
// else runs it now.
void TaskQueueInterface::FUN_140d5a260(Ref1_140d5a260* a_object, uint32_t a_value, bool a_flag)
{
    if (!a_object) {
        return;
    }
    _InterlockedIncrement(&a_object->refCount);
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x1f;
    task.object = a_object;
    task.value = a_value;
    task.flag = a_flag;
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
}   // namespace f4m_140d5a260

// @f4 0x140d5a8c0
namespace f4m_140d5a8c0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Ref1_140d5a8c0 {
    uint8_t unk00[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Ref1_140d5a8c0* object;   // +0x08
    bool flag;            // +0x10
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
    void FUN_140d5a8c0(Ref1_140d5a8c0* a_object, bool a_flag);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x46 with its arguments (new references held for the pointers); queues it unless on the owning thread,
// else runs it now.
void TaskQueueInterface::FUN_140d5a8c0(Ref1_140d5a8c0* a_object, bool a_flag)
{
    if (!a_object) {
        return;
    }
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x46;
    task.object = a_object;
    task.flag = a_flag;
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
}   // namespace f4m_140d5a8c0

// @f4 0x140d5ab40
namespace f4m_140d5ab40 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct RefObject_140d5ab40_1 {
    uint8_t unk00[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    RefObject_140d5ab40_1* arg1;   // +0x08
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
    void FUN_140d5ab40(RefObject_140d5ab40_1* a_arg1, bool a_arg2);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x44 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::FUN_140d5ab40(RefObject_140d5ab40_1* a_arg1, bool a_arg2)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x44;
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
}   // namespace f4m_140d5ab40

// @f4 0x140d5acd0
namespace f4m_140d5acd0 {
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

struct RefObject_140d5acd0 {
    uint64_t unk00;
    volatile long refCount;   // +0x08
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    RefObject_140d5acd0* arg1;   // +0x08
    uint32_t handle;   // +0x10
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
    void FUN_140d5acd0(RefObject_140d5acd0* a_object, TESObjectREFR* a_ref);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x59 with its arguments; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::FUN_140d5acd0(RefObject_140d5acd0* a_object, TESObjectREFR* a_ref)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x59;
    task.arg1 = a_object;
    task.handle = a_ref->GetHandle().handle.handle;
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
}   // namespace f4m_140d5acd0

// @f4 0x140d5ae70
namespace f4m_140d5ae70 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct RefObject_140d5ae70_1 {
    uint8_t unk00[0x30];
    volatile long refCount;   // +0x30
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    RefObject_140d5ae70_1* arg1;   // +0x08
    uint8_t rest[0x70];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void FUN_140d5ae70(RefObject_140d5ae70_1* a_arg1);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x72 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::FUN_140d5ae70(RefObject_140d5ae70_1* a_arg1)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x72;
    task.arg1 = a_arg1;
    if (a_arg1) {
        _InterlockedIncrement(&a_arg1->refCount);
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
}   // namespace f4m_140d5ae70
