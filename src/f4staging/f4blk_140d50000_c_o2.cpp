// src/f4staging/f4blk_140d50000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <string.h>

// @f4 0x140d5c2a0
namespace f4m_140d5c2a0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// A 32-bit handle to an object.
struct ObjectHandle {
    uint32_t value;
};

struct TaskArguments;

// A task for the main thread: what to do, on which object, with which arguments.
struct QueuedTask {
    uint32_t operation;
    uint32_t flags;
    ObjectHandle target;
    uint32_t options;
    TaskArguments* arguments;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

// Takes tasks for later.
struct TaskQueue {
    virtual ~TaskQueue();
    virtual bool Enqueue(const QueuedTask& task);
};

struct TaskDispatcher {
    void FUN_140d5c2a0(const ObjectHandle& target, TaskArguments* arguments);

    void* unk00;
    void* unk08;
    TaskQueue* queue;
};

// Whether tasks from other threads are queued.
extern bool DAT_1437905d8;
// The id of the main thread.
extern unsigned long DAT_145ac64e8;
// The lock of the task queue.
extern BSSpinLock DAT_145ac6528;

void FUN_1400244d0(BSSpinLock* lock, int32_t spinCount);
void FUN_140d60440(QueuedTask* task);

// Gives up one hold on the lock; the last hold clears the owner first.
inline void ReleaseLock(BSSpinLock* lock)
{
    long* lockCount = (long*)&lock->lockCount;
    const uint32_t count = *lockCount;
    const uint32_t remaining = count - 1;
    if (remaining == 0) {
        lock->owningThread = remaining;
        _mm_mfence();
        _InterlockedCompareExchange(lockCount, remaining, count);
    } else {
        _InterlockedDecrement(lockCount);
    }
}

// Sends task 0x56 for the target: from another thread it is queued under the queue's lock when queueing is on, and
// run directly when it could not be queued or the caller is the main thread.
void TaskDispatcher::FUN_140d5c2a0(const ObjectHandle& target, TaskArguments* arguments)
{
    QueuedTask task;
    memset(&task, 0, sizeof(task));
    task.operation = 0x56;
    task.target = target;
    task.arguments = arguments;

    if (DAT_1437905d8) {
        const unsigned long mainThread = DAT_145ac64e8;
        if (mainThread != GetCurrentThreadId()) {
            FUN_1400244d0(&DAT_145ac6528, 0);
            const bool queued = queue->Enqueue(task);
            ReleaseLock(&DAT_145ac6528);
            if (queued) {
                return;
            }
        }
    }
    FUN_140d60440(&task);
}
}   // namespace f4m_140d5c2a0

// @f4 0x140d5c590
namespace f4m_140d5c590 {
extern "C" void* memset(void* dst, int val, size_t n);
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

struct Handle {
    uint32_t id;
    Handle() {}
    Handle(const Handle& o) : id(o.id) {}
};

struct RefStub {
    char pad_00[8];
};

struct QuickParams {
    void* spell;
    RefStub* target;
    void* source;
    void (*callback)(void*, RefStub*, uint32_t);
    uint32_t payload;
    bool loadCast;
};

struct PackedTask {
    uint32_t type;
    uint32_t pad_04;
    uint32_t casterHandle;
    uint32_t pad_0c;
    void* spell;
    uint32_t targetHandle;
    uint32_t pad_1c;
    void* source;
    uint8_t loadCast;
    char pad_29[7];
    void (*callback)(void*, RefStub*, uint32_t);
    uint32_t payload;
    char rest[0x80 - 0x3C];
};

struct TaskQueue {
    virtual void v00();
    virtual bool Push(const PackedTask& task);
};

struct Interface {
    char pad_00[0x10];
    TaskQueue* queue;
    void FUN_140d5c590(RefStub* caster, const QuickParams& params);
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;
extern Handle DAT_1438cce04;
Handle* FUN_140411410(RefStub* ref, Handle* out);
void FUN_140d60440(PackedTask* task);

void Interface::FUN_140d5c590(RefStub* caster, const QuickParams& params)
{
    if (caster) {
        if (params.spell) {
            PackedTask task;
            memset(&task, 0, sizeof(task));
            task.type = 0x7e;
            Handle casterTmp;
            task.casterHandle = FUN_140411410(caster, &casterTmp)->id;
            task.spell = params.spell;
            Handle targetTmp;
            task.targetHandle = (params.target ? Handle(*FUN_140411410(params.target, &targetTmp)) : Handle(DAT_1438cce04)).id;
            task.source = params.source;
            task.loadCast = params.loadCast;
            task.callback = params.callback;
            task.payload = params.payload;
            bool queued = false;
            if (DAT_1437905d8) {
                uint32_t owner = DAT_145ac64e8;
                if (owner != GetCurrentThreadId()) {
                    DAT_145ac6528.Lock();
                    queued = queue->Push(task);
                    DAT_145ac6528.Unlock();
                }
            }
            if (!queued) {
                FUN_140d60440(&task);
            }
        }
    }
}
}   // namespace f4m_140d5c590

// @f4 0x140d5cb70
namespace f4m_140d5cb70 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <int A, int B> class BSUntypedPointerHandle {};

template <class T, class U> class BSPointerHandle
{
public:
    BSPointerHandle() throw() : handle(0) {}
    explicit BSPointerHandle(uint32_t h) throw() : handle(h) {}
    uint32_t handle;
};

class HandleManager;
class Hazard;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObject);
};

class Hazard
{
public:
    char pad00[0x28];
    uint32_t uiHandleFlags;             // 0x28
};

struct BSPackedTask
{
    uint32_t type;
    uint32_t pad04;
    uint32_t hHazard;                   // 0x08
    char rest[0x80 - 12];
};

class BSPackedTaskQueue
{
public:
    virtual void v0();
    virtual bool Process(const BSPackedTask& task);
};

class TaskQueueInterface
{
public:
    void QueueAttachHazardLight(Hazard* apHazard);
    static void TaskUnpackFunc(const BSPackedTask& task) throw();

    BSPackedTaskQueue* pQueue;          // 0x00
    BSPackedTaskQueue* pSecondaryQueue; // 0x08
    BSPackedTaskQueue* pActiveQueue;    // 0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;
extern uint32_t DAT_1438cce04;

inline BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> > GetHazardHandle(Hazard* apHazard)
{
    if (apHazard && !(apHazard->uiHandleFlags & 0x3ff))
        return BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> >(DAT_1438cce04);
    return BSPointerHandleManagerInterface<Hazard, HandleManager>::CreateHandle(apHazard);
}

// src: PC_PDB_2019 0x140d5cb70
void TaskQueueInterface::QueueAttachHazardLight(Hazard* apHazard)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x38;
    BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> > handle = GetHazardHandle(apHazard);
    task.hHazard = handle.handle;
    if (DAT_1437905d8)
    {
        uint32_t ownerThread = DAT_145ac64e8;
        if (ownerThread != GetCurrentThreadId())
        {
            DAT_145ac6528.Lock();
            bool handled = pActiveQueue->Process(task);
            DAT_145ac6528.Unlock();
            if (handled)
                return;
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5cb70
