// src/f4staging/f4blk_140d50000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <windows.h>
#include <string.h>
#include <emmintrin.h>

// @f4 0x140d5e1f0
namespace f4m_140d5e1f0 {
struct SharedTarget {
    volatile long refCount;
};

// A counted pointer; the count is at the start of the object.  src: modding community (BSTSmartPointer)
struct TargetPointer {
    SharedTarget* target;
};

// A queued engine message.
struct EngineMessage {
    uint32_t type;
    SharedTarget* target;
    uint8_t unk10[0x70];
};

class MessageHandler {
public:
    virtual void Unk00();
    virtual bool Handle(EngineMessage* message);
};

struct MessageDispatcher {
    uint8_t unk00[0x10];
    MessageHandler* handler;
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140d60440(EngineMessage* message);

inline void Unlock(BSSpinLock* lock) {
    lock->Unlock();
}

// Sends a type 0x5d message for target: off the main thread the handler may take it directly, otherwise it is queued.
void FUN_140d5e1f0(MessageDispatcher* dispatcher, TargetPointer* target) {
    EngineMessage message;
    memset(&message, 0, sizeof(message));
    message.type = 0x5d;
    if (target->target) {
        _InterlockedIncrement(&target->target->refCount);
    }
    message.target = target->target;
    if (DAT_1437905d8) {
        uint32_t mainThread = DAT_145ac64e8;
        if (mainThread != GetCurrentThreadId()) {
            FUN_1400244d0(&DAT_145ac6528, 0);
            bool handled = dispatcher->handler->Handle(&message);
            Unlock(&DAT_145ac6528);
            if (handled) {
                return;
            }
        }
    }
    FUN_140d60440(&message);
}
}   // namespace f4m_140d5e1f0

// @f4 0x140d5e2c0
namespace f4m_140d5e2c0 {
// Stand-in for the packed task: first dword is the task type, the rest is payload.
struct BSPackedTask {
    uint32_t type;
    unsigned char payload[0x7c];
};

// Stand-in for the packed task queue: slot 1 pushes one task and reports whether it was queued.
struct PackedTaskQueueStub {
    virtual void Reserved0();
    virtual bool TryPush(const BSPackedTask& task);
};

// Stand-in for the owning object: only the queue pointer used here, at its real offset.
struct TaskQueueStub {
    PackedTaskQueueStub* pQueue;
    PackedTaskQueueStub* pSecondaryQueue;
    PackedTaskQueueStub* pActiveQueue;
};

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

extern BSSpinLock DAT_145ac6528;
extern uint32_t DAT_145ac64e8;
extern bool DAT_1437905d8;

void FUN_140d60440(BSPackedTask* task);

// Queues a VATS-disable task on the active queue when the queue is in use by another thread,
// otherwise runs it directly.
void FUN_140d5e2c0(TaskQueueStub* self) {
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x5e;
    bool queued = false;
    if (DAT_1437905d8) {
        uint32_t owner = DAT_145ac64e8;
        if (owner != GetCurrentThreadId()) {
            DAT_145ac6528.Lock();
            queued = self->pActiveQueue->TryPush(task);
            DAT_145ac6528.Unlock();
        }
    }
    if (!queued) {
        FUN_140d60440(&task);
    }
}
}   // namespace f4m_140d5e2c0

// @f4 0x140d5e480
namespace f4m_140d5e480 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct TaskMessage {
    uint32_t type;
    uint32_t unk04;
    uint32_t value;
    uint32_t unk0C;
    bool flag;
    uint8_t payload[0x6f];
};

class TaskMessageQueue {
public:
    virtual ~TaskMessageQueue();
    virtual bool TryPush(TaskMessage* message);
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140d60440(TaskMessage* message);

inline bool IsMainThread()
{
    uint32_t mainThread = DAT_145ac64e8;
    return mainThread == GetCurrentThreadId();
}

inline void UnlockSpinLock(BSSpinLock& lock)
{
    lock.Unlock();
}

struct TaskDispatcher {
    void* unk00;
    void* unk08;
    TaskMessageQueue* queue;

    void FUN_140d5e480(uint32_t value, bool flag);
};

// Builds a type-100 message; off the main thread it is queued when possible, otherwise it is handled at once.
void TaskDispatcher::FUN_140d5e480(uint32_t value, bool flag)
{
    TaskMessage message;
    memset(&message, 0, sizeof(message));
    message.type = 100;
    message.value = value;
    message.flag = flag;
    if (DAT_1437905d8 && !IsMainThread()) {
        FUN_1400244d0(&DAT_145ac6528, 0);
        bool queued = queue->TryPush(&message);
        UnlockSpinLock(DAT_145ac6528);
        if (queued) {
            return;
        }
    }
    FUN_140d60440(&message);
}
}   // namespace f4m_140d5e480

// @f4 0x140d5e610
namespace f4m_140d5e610 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// A message for the handler: its type and an argument block.
struct HandlerMessage {
    uint32_t type;
    uint32_t arguments[31];
};

// Receives messages posted from other threads.
class MessageListener {
public:
    virtual ~MessageListener();
    virtual bool Post(HandlerMessage& message);
};

struct MessageOwner {
    void* unk00;
    void* unk08;
    MessageListener* listener;

    void FUN_140d5e610();
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

void FUN_1400244d0(BSSpinLock* lock, const char* id);
void FUN_140d60440(HandlerMessage& message);

// Whether the caller runs on the thread that handles messages.
inline bool IsOwningThread()
{
    uint32_t owningThread = DAT_145ac64e8;
    return owningThread == GetCurrentThreadId();
}

// Sends message 0x66: posted to the listener when called off the owning thread, otherwise handled at once.
void MessageOwner::FUN_140d5e610()
{
    HandlerMessage message;
    memset(&message, 0, sizeof(message));
    message.type = 0x66;
    if (DAT_1437905d8 && !IsOwningThread()) {
        FUN_1400244d0(&DAT_145ac6528, 0);
        bool posted = listener->Post(message);
        DAT_145ac6528.Unlock();
        if (posted) {
            return;
        }
    }
    FUN_140d60440(message);
}
}   // namespace f4m_140d5e610

// @f4 0x140d5e6d0
namespace f4m_140d5e6d0 {
struct Message_140d5e6d0 {
	uint32_t type;      
	uint8_t unk04[0x7C];
};

struct MessageHandler_140d5e6d0 {
	virtual void unk00();
	virtual bool unk08(Message_140d5e6d0* message);
};

struct MessageOwner_140d5e6d0 {
	uint64_t unk00;
	uint64_t unk08;
	MessageHandler_140d5e6d0* handler;  
};

extern uint8_t DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

void FUN_142936d38(void* dest, int value, size_t size);
void FUN_140d60440(Message_140d5e6d0* message);

void FUN_140d5e6d0(MessageOwner_140d5e6d0* owner)
{
	Message_140d5e6d0 message;
	FUN_142936d38(&message, 0, 0x80);
	message.type = 0x67;

	if (DAT_1437905d8 != 0) {
		uint32_t threadId = DAT_145ac64e8;
		if (threadId != GetCurrentThreadId()) {
			DAT_145ac6528.Lock(0);
			bool handled = owner->handler->unk08(&message);
			DAT_145ac6528.Unlock();
			if (handled)
				return;
		}
	}

	FUN_140d60440(&message);
}
}   // namespace f4m_140d5e6d0

// @f4 0x140d5e870
namespace f4m_140d5e870 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// 0x80-byte message block, zero-filled before use.
struct QueuedMessage {
    uint32_t type;   // 0x00
    uint32_t unk04;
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

class MessageSink {
public:
    virtual ~MessageSink();
    virtual bool Post(QueuedMessage* message);
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

void FUN_140d60440(QueuedMessage* message);

inline bool IsOwningThread()
{
    uint32_t owningThread = DAT_145ac64e8;
    return owningThread == GetCurrentThreadId();
}

struct MessageSource {
    void* unk00;
    void* unk08;
    MessageSink* sink;   // 0x10

    void FUN_140d5e870();
};

// Sends message 0x69: queued through the sink when called off the owning thread, else handled directly.
void MessageSource::FUN_140d5e870()
{
    QueuedMessage message;
    memset(&message, 0, sizeof(message));
    message.type = 0x69;
    if (DAT_1437905d8 && !IsOwningThread()) {
        DAT_145ac6528.Lock();
        bool posted = sink->Post(&message);
        DAT_145ac6528.Unlock();
        if (posted)
            return;
    }
    FUN_140d60440(&message);
}
}   // namespace f4m_140d5e870

// @f4 0x140d5eb10
namespace f4m_140d5eb10 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

extern char DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;
extern uint32_t DAT_145ac652c;       // its lock count

void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct Target_140d5eb10
{
    char pad[0x30];
    volatile long refCount;     // 0x30
};

struct Request_140d5dc20
{
    uint32_t type;
    uint32_t pad04;
    Target_140d5eb10* target;   // 0x08
    char rest[0x80 - 0x10];
};

void FUN_140d60440(Request_140d5dc20* request) throw();

struct Handler_140d5dc20
{
    virtual void Unk00();
    virtual bool Handle(Request_140d5dc20* request);
};

struct Owner_140d5dc20
{
    char pad00[0x10];
    Handler_140d5dc20* handler;

    void FUN_140d5eb10(Target_140d5eb10* target);
};

void Owner_140d5dc20::FUN_140d5eb10(Target_140d5eb10* target)
{
    Request_140d5dc20 request;
    memset(&request, 0, sizeof(request));
    request.type = 0x6c;
    request.target = target;
    _InterlockedIncrement(&target->refCount);
    if (DAT_1437905d8)
    {
    uint32_t owner = DAT_145ac64e8;
    if (owner != GetCurrentThreadId())
    {
        FUN_1400244d0(&DAT_145ac6528, 0);
        bool handled = handler->Handle(&request);
        uint32_t expected = DAT_145ac652c;
        uint32_t count = expected - 1;
        if (0 == count)
        {
            DAT_145ac6528.owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&DAT_145ac652c, count, expected);
        }
        else
        {
            _InterlockedDecrement((long*)&DAT_145ac652c);
        }
        if (handled)
            return;
    }
    }
    FUN_140d60440(&request);
}
}   // namespace f4m_140d5eb10

// @f4 0x140d5ee70
namespace f4m_140d5ee70 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

class TESObjectREFR;

template <uint32_t BITS, uint32_t FLAGS>
class BSUntypedPointerHandle
{
public:
    uint32_t m_Index;
};

template <class T, class Base>
class BSPointerHandle : public Base
{
public:
    BSPointerHandle(const BSPointerHandle& other) { this->m_Index = other.m_Index; }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle_140d5ee70;

class ActiveEffect
{
public:
    bool IsQueued() const { return (uiFlags >> 30) & 1; }

    void* vtbl;                 // 0x00
    volatile long refCount;     // 0x08
    char pad0C[0x84 - 0x0C];
    uint32_t uiFlags;           // 0x84
};

struct BSPackedTask
{
    uint32_t type;
    uint32_t pad04;
    uint32_t from;              // 0x08
    uint32_t pad0C;
    uint32_t to;                // 0x10
    uint32_t pad14;
    ActiveEffect* effect;       // 0x18
    char rest[0x80 - 0x20];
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
    void QueueTransferActiveEffect(RefHandle_140d5ee70 ahFromTarget, RefHandle_140d5ee70 ahToTarget, ActiveEffect& arEffect);
    static void TaskUnpackFunc(const BSPackedTask& task) throw();

    BSPackedTaskQueue* pQueue;          // 0x00
    BSPackedTaskQueue* pSecondaryQueue; // 0x08
    BSPackedTaskQueue* pActiveQueue;    // 0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// src: PC_PDB_2019 0x140d5ee70
void TaskQueueInterface::QueueTransferActiveEffect(RefHandle_140d5ee70 ahFromTarget, RefHandle_140d5ee70 ahToTarget, ActiveEffect& arEffect)
{
    if (arEffect.IsQueued())
        return;
    arEffect.uiFlags |= 0x40000000;
    BSPackedTask task;
    _InterlockedIncrement(&arEffect.refCount);
    memset(&task, 0, sizeof(task));
    task.type = 0x70;
    task.from = ahFromTarget.m_Index;
    task.to = ahToTarget.m_Index;
    task.effect = &arEffect;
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
}   // namespace f4m_140d5ee70

// @f4 0x140d5ef70
namespace f4m_140d5ef70 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct RefCounted_140d5ef70 {
    void* vtable;
    volatile long refCount;
};

struct Message_140d5ef70 {
    uint32_t type;
    uint32_t pad04;
    uint32_t value;
    uint32_t pad0c;
    RefCounted_140d5ef70* object;
    uint8_t rest[0x68];
};

struct Queue_140d5ef70 {
    virtual void Unknown0();
    virtual bool Post(Message_140d5ef70* message);
};

struct Owner_140d5ef70 {
    uint8_t pad00[0x10];
    Queue_140d5ef70* queue;
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

void FUN_140d60440(Message_140d5ef70* message);

// src: reasoned
void FUN_140d5ef70(Owner_140d5ef70* self, uint32_t value, RefCounted_140d5ef70* object) {
    Message_140d5ef70 message;
    memset(&message, 0, sizeof(message));
    message.type = 0x74;
    message.value = value;
    _InterlockedIncrement(&object->refCount);
    message.object = object;
    if (DAT_1437905d8) {
        uint32_t mainThread = DAT_145ac64e8;
        if (mainThread == GetCurrentThreadId()) {
            FUN_140d60440(&message);
            return;
        }
        DAT_145ac6528.Lock();
        bool posted = self->queue->Post(&message);
        DAT_145ac6528.Unlock();
        if (posted) return;
    }
    FUN_140d60440(&message);
}
}   // namespace f4m_140d5ef70
