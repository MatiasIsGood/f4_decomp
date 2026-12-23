// src/f4staging/f4blk_140d50000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <cstdint>
#include <cstring>
#include <intrin.h>
#include <emmintrin.h>
#include <string.h>
#include "NiPoint3.h"
#include "Actor.h"

// @f4 0x140d5b030
namespace f4m_140d5b030 {
// src: PC_PDB_2019 0x140d5b030

extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

namespace {
struct ActorStub {
    uint8_t u0[0x28];
    volatile long refCount;
};

struct BSPackedTaskQueue {
    virtual void v0();
    virtual bool AddTask(void* task);
};

struct BGSEquipIndex {
    uint32_t index;
};

struct PackedTask {
    uint32_t type;
    uint32_t u04;
    ActorStub* actor;
    void* weapon;
    BGSEquipIndex equipIdx;
    uint8_t u1C[0x80 - 0x1C];
};
}  // namespace

extern "C" {
extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;
void FUN_140d60440(PackedTask* task);
}

class TaskQueueInterface {
public:
    void* pQueue;
    void* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;

    void QueueRemoveWeapon(ActorStub* apActor, void* apWeapon, BGSEquipIndex aEquipIndex);
};

void TaskQueueInterface::QueueRemoveWeapon(ActorStub* apActor, void* apWeapon, BGSEquipIndex aEquipIndex) {
    PackedTask task;
    std::memset(&task, 0, sizeof(task));
    task.type = 0x13;
    task.actor = apActor;
    task.weapon = apWeapon;
    task.equipIdx = aEquipIndex;
    if (apActor) {
        _InterlockedIncrement(&apActor->refCount);
    }
    if (DAT_1437905d8) {
        uint32_t tid = DAT_145ac64e8;
        if (tid != GetCurrentThreadId()) {
            DAT_145ac6528.Lock();
            bool ok = pActiveQueue->AddTask(&task);
            DAT_145ac6528.Unlock();
            if (ok) {
                return;
            }
        }
    }
    FUN_140d60440(&task);
}
}   // namespace f4m_140d5b030

// @f4 0x140d5b120
namespace f4m_140d5b120 {
// src: PC_PDB_2019 0x140d5b120

extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

namespace {
struct ActorStub {
    uint8_t u0[0x28];
    volatile long refCount;
};

struct BSPackedTaskQueue {
    virtual void v0();
    virtual bool AddTask(void* task);
};

struct BGSEquipIndex {
    uint32_t index;
};

struct PackedTask {
    uint32_t type;
    uint32_t u04;
    ActorStub* actor;
    const void* weapon;
    BGSEquipIndex equipIdx;
    uint32_t u1C;
    bool drawn;
    uint8_t u21[0x80 - 0x21];
};
}  // namespace

extern "C" {
extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;
void FUN_140d60440(PackedTask* task);
}

class TaskQueueInterface {
public:
    void* pQueue;
    void* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;

    void QueueReparentWeapon(ActorStub* apActor, const void* apWeapon, BGSEquipIndex aEquipIndex, bool abDrawn);
};

void TaskQueueInterface::QueueReparentWeapon(ActorStub* apActor, const void* apWeapon, BGSEquipIndex aEquipIndex, bool abDrawn) {
    if (!apActor || !apWeapon) {
        return;
    }
    PackedTask task;
    std::memset(&task, 0, sizeof(task));
    task.type = 0x14;
    task.drawn = abDrawn;
    task.actor = apActor;
    task.weapon = apWeapon;
    task.equipIdx = aEquipIndex;
    _InterlockedIncrement(&apActor->refCount);
    if (DAT_1437905d8) {
        uint32_t tid = DAT_145ac64e8;
        if (tid != GetCurrentThreadId()) {
            DAT_145ac6528.Lock();
            bool ok = pActiveQueue->AddTask(&task);
            DAT_145ac6528.Unlock();
            if (ok) {
                return;
            }
        }
    }
    FUN_140d60440(&task);
}
}   // namespace f4m_140d5b120

// @f4 0x140d5b220
namespace f4m_140d5b220 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// A four-byte value passed and stored by value.
struct EventValue
{
	uint32_t m_value;
};

// A queued script event, 0x80 bytes: the kind at +0, the source's handle at +8, the target at +0x10 and a value at
// +0x18; the rest is zero here.
struct QueuedEvent
{
	uint32_t m_kind;
	uint32_t m_unk04;
	uint32_t m_handle;
	uint32_t m_unk0C;
	void* m_target;
	EventValue m_value;
	uint32_t m_unk1C;
	void* m_unk20;
	void* m_unk28;
	void* m_unk30;
	void* m_unk38;
	void* m_unk40;
	void* m_unk48;
	void* m_unk50;
	void* m_unk58;
	void* m_unk60;
	void* m_unk68;
	void* m_unk70;
	void* m_unk78;
};

// The handler that may take the event at once (its second virtual).
class EventHandler
{
public:
	virtual void Unk00();
	virtual bool HandleEvent(QueuedEvent* a_event);
};

struct EventSource;

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

const uint32_t* FUN_140411410(EventSource* a_source, uint32_t* a_handle);
void FUN_1400244d0(BSSpinLock* a_lock, int a_unused);
void FUN_140d60440(QueuedEvent* a_event);

inline bool IsOtherThread()
{
	uint32_t owner = DAT_145ac64e8;
	return owner != GetCurrentThreadId();
}

struct EventDispatcher_140d5b220
{
	void* m_unk00;
	void* m_unk08;
	EventHandler* m_handler;

	void FUN_140d5b220(EventSource* a_source, void* a_target, EventValue a_value);
};

// Builds an event of kind 0x30 for a source and a target; when events are handled at once and this is not the
// thread that owns the queue, the handler is offered it under the global lock; otherwise, or when the handler
// declines it, it is queued.
void EventDispatcher_140d5b220::FUN_140d5b220(EventSource* a_source, void* a_target, EventValue a_value)
{
	if (!a_source || !a_target)
		return;

	QueuedEvent event;
	memset(&event, 0, sizeof(event));
	event.m_kind = 0x30;
	uint32_t handle;
	event.m_handle = *FUN_140411410(a_source, &handle);
	event.m_target = a_target;
	event.m_value = a_value;

	if (DAT_1437905d8 && IsOtherThread())
	{
		FUN_1400244d0(&DAT_145ac6528, 0);
		bool handled = m_handler->HandleEvent(&event);
		uint32_t count = DAT_145ac6528.lockCount;
		uint32_t next = count - 1;
		if (next == 0)
		{
			DAT_145ac6528.owningThread = 0;
			_mm_mfence();
			_InterlockedCompareExchange((long*)&DAT_145ac6528.lockCount, next, count);
		}
		else
		{
			_InterlockedDecrement((long*)&DAT_145ac6528.lockCount);
		}
		if (handled)
			return;
	}
	FUN_140d60440(&event);
}
}   // namespace f4m_140d5b220

// @f4 0x140d5b320
namespace f4m_140d5b320 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// A four-byte value passed and stored by value.
struct EventValue
{
	uint32_t m_value;
};

// A queued script event, 0x80 bytes: the kind at +0, the source's handle at +8, the target at +0x10 and a value at
// +0x18; the rest is zero here.
struct QueuedEvent
{
	uint32_t m_kind;
	uint32_t m_unk04;
	uint32_t m_handle;
	uint32_t m_unk0C;
	void* m_target;
	EventValue m_value;
	uint32_t m_unk1C;
	void* m_unk20;
	void* m_unk28;
	void* m_unk30;
	void* m_unk38;
	void* m_unk40;
	void* m_unk48;
	void* m_unk50;
	void* m_unk58;
	void* m_unk60;
	void* m_unk68;
	void* m_unk70;
	void* m_unk78;
};

// The handler that may take the event at once (its second virtual).
class EventHandler
{
public:
	virtual void Unk00();
	virtual bool HandleEvent(QueuedEvent* a_event);
};

struct EventSource;

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

const uint32_t* FUN_140411410(EventSource* a_source, uint32_t* a_handle);
void FUN_1400244d0(BSSpinLock* a_lock, int a_unused);
void FUN_140d60440(QueuedEvent* a_event);

inline bool IsOtherThread()
{
	uint32_t owner = DAT_145ac64e8;
	return owner != GetCurrentThreadId();
}

struct EventDispatcher
{
	void* m_unk00;
	void* m_unk08;
	EventHandler* m_handler;

	void FUN_140d5b320(EventSource* a_source, void* a_target, EventValue a_value);
};

// Builds an event of kind 0x2f for a source and a target; when events are handled at once and this is not the
// thread that owns the queue, the handler is offered it under the global lock; otherwise, or when the handler
// declines it, it is queued.
void EventDispatcher::FUN_140d5b320(EventSource* a_source, void* a_target, EventValue a_value)
{
	if (!a_source || !a_target)
		return;

	QueuedEvent event;
	memset(&event, 0, sizeof(event));
	event.m_kind = 0x2f;
	uint32_t handle;
	event.m_handle = *FUN_140411410(a_source, &handle);
	event.m_target = a_target;
	event.m_value = a_value;

	if (DAT_1437905d8 && IsOtherThread())
	{
		FUN_1400244d0(&DAT_145ac6528, 0);
		bool handled = m_handler->HandleEvent(&event);
		uint32_t count = DAT_145ac6528.lockCount;
		uint32_t next = count - 1;
		if (next == 0)
		{
			DAT_145ac6528.owningThread = 0;
			_mm_mfence();
			_InterlockedCompareExchange((long*)&DAT_145ac6528.lockCount, next, count);
		}
		else
		{
			_InterlockedDecrement((long*)&DAT_145ac6528.lockCount);
		}
		if (handled)
			return;
	}
	FUN_140d60440(&event);
}
}   // namespace f4m_140d5b320

// @f4 0x140d5b500
namespace f4m_140d5b500 {
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

// The dispatch-enabled flag and the cached main-thread id.  src: reasoned name
extern "C" uint8_t DAT_1437905d8;
extern "C" uint32_t DAT_145ac64e8;

// The event dispatch lock.  src: reasoned name
struct EventLock
{
    uint32_t m_uOwningThread;   // 0x00
    volatile long m_uLockCount; // 0x04
};
extern "C" EventLock DAT_145ac6528;

extern "C" void FUN_1400244d0(EventLock* lock, uint32_t spin);
extern "C" void FUN_140d60440(void* event);
extern "C" void FUN_142936d38(void* destination, int32_t value, size_t size);

// The object that raises the event.  src: reasoned name
struct EventObjectVtbl
{
    void* m_apSlots[0x8c];          // 0x000
    void* (*m_pfnResolve)(void* self);  // 0x460
};

struct EventObject
{
    EventObjectVtbl* m_pVtable;  // 0x00
    uint8_t m_auGap08[0x20];
    volatile long m_uRefCount;   // 0x28
};

// The event record passed to the handlers.  src: reasoned name
struct DispatchEvent
{
    uint32_t m_uType;      // 0x00
    uint32_t m_uField04;   // 0x04
    void* m_pObject;       // 0x08
    uint32_t m_uArgument;  // 0x10
    uint32_t m_uField14;   // 0x14
    uint8_t m_auRest[0x68];  // 0x18
};

// The object that receives the event.  src: reasoned name
struct DispatchVtbl
{
    void* m_pSlot0;
    bool (*m_pfnDispatch)(void* self, DispatchEvent* event);
};

struct DispatchTarget
{
    DispatchVtbl* m_pVtable;
};

struct DispatchOwner
{
    uint8_t m_auGap00[0x10];
    DispatchTarget* m_pTarget;  // 0x10
};

// src: reasoned name — raises the object's event, dispatching it under the lock.
void FUN_140d5b500(DispatchOwner* self, EventObject* object, uint32_t argument)
{
    if (!object)
        return;
    if (!object->m_pVtable->m_pfnResolve(object))
        return;

    DispatchEvent event;
    FUN_142936d38(&event, 0, sizeof(event));
    event.m_uType = 0x16;
    event.m_pObject = object;
    event.m_uArgument = argument;
    _InterlockedIncrement(&object->m_uRefCount);

    if (DAT_1437905d8 != 0)
    {
        uint32_t mainThread = DAT_145ac64e8;
        if (mainThread == GetCurrentThreadId())
            goto dispatch_done;

        FUN_1400244d0(&DAT_145ac6528, 0);

        bool handled = self->m_pTarget->m_pVtable->m_pfnDispatch(self->m_pTarget, &event);

        uint32_t count = DAT_145ac6528.m_uLockCount;
        uint32_t next = count - 1;
        if (next == 0)
        {
            DAT_145ac6528.m_uOwningThread = next;
            _mm_mfence();
            _InterlockedCompareExchange(&DAT_145ac6528.m_uLockCount, next, count);
        }
        else
        {
            _InterlockedDecrement(&DAT_145ac6528.m_uLockCount);
        }

        if (handled)
            return;
    }

dispatch_done:
    FUN_140d60440(&event);
}
}   // namespace f4m_140d5b500

// @f4 0x140d5b7b0
namespace f4m_140d5b7b0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

class Actor
{
public:
    char pad000[0x28];
    volatile long refCount;             // 0x28
};

struct BSPackedTask
{
    uint32_t type;
    uint32_t pad04;
    Actor* actor;                       // 0x08
    uint8_t reloadAll;                  // 0x10
    uint8_t pad11[7];
    uint32_t additionalFlags;           // 0x18
    uint32_t pad1c;
    uint32_t excludeFlags;              // 0x20
    char rest[0x80 - 0x24];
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
    void QueueCharacterReset3D(Actor* apActor, bool abReloadAll, unsigned int auiAdditionalFlags, unsigned int auiExcludeFlags);
    static void TaskUnpackFunc(const BSPackedTask& task) throw();

    BSPackedTaskQueue* pQueue;          // 0x00
    BSPackedTaskQueue* pSecondaryQueue; // 0x08
    BSPackedTaskQueue* pActiveQueue;    // 0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// src: PC_PDB_2019 0x140d5b7b0
void TaskQueueInterface::QueueCharacterReset3D(Actor* apActor, bool abReloadAll, unsigned int auiAdditionalFlags, unsigned int auiExcludeFlags)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x19;
    task.actor = apActor;
    task.reloadAll = abReloadAll;
    task.additionalFlags = auiAdditionalFlags;
    task.excludeFlags = auiExcludeFlags;
    if (apActor)
        _InterlockedIncrement(&apActor->refCount);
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
}   // namespace f4m_140d5b7b0

// @f4 0x140d5b990
namespace f4m_140d5b990 {
extern "C" void* __cdecl memset(void* dst, int val, unsigned long long size);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool DAT_1437905d8;
extern unsigned long DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

struct Actor {
    unsigned char unk0[0x28];
    long refCount28;
};

struct BSPackedTask {
    int type;
    unsigned int unk04;
    Actor* actor;
    float x;
    unsigned int unk14;
    float y;
    unsigned int unk1C;
    float z;
    unsigned int unk24;
    float f48;
    unsigned int unk2C;
    bool b50;
    unsigned char unk31[7];
    bool b58;
    unsigned char unk39[7];
    void* p60;
    unsigned char unk48[0x38];
};

struct TaskQueue {
    virtual void vf0();
    virtual bool Enqueue(const BSPackedTask& task);
};

struct TaskQueueInterface {
    unsigned char unk0[0x10];
    TaskQueue* queue;

    void QueueActorSetPosition(Actor* actor, void* p60, const NiPoint3& pos, float f48, bool b50, bool b58);
    static void TaskUnpackFunc(const BSPackedTask& task);
};

// src: PC_PDB_2019 0x140d5b990
void TaskQueueInterface::QueueActorSetPosition(Actor* actor, void* p60, const NiPoint3& pos, float f48, bool b50, bool b58) {
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x1D;
    task.actor = actor;
    task.x = pos.x;
    task.y = pos.y;
    task.z = pos.z;
    task.f48 = f48;
    task.b50 = b50;
    task.b58 = b58;
    task.p60 = p60;
    if (actor) {
        _InterlockedIncrement(&actor->refCount28);
    }
    if (DAT_1437905d8) {
        unsigned long tid = DAT_145ac64e8;
        if (tid != GetCurrentThreadId()) {
            DAT_145ac6528.Lock();
            bool ok = queue->Enqueue(task);
            DAT_145ac6528.Unlock();
            if (ok) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5b990

// @f4 0x140d5bac0
namespace f4m_140d5bac0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

extern char DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

struct Counted_140d5bac0
{
    char pad00[0x28];
    volatile long refCount;
};

struct Vec3_140d5bac0 { float x, y, z; };

struct Request_140d5bac0
{
    uint32_t type;
    uint32_t pad04;
    Counted_140d5bac0* target;      // 0x08
    float x;                        // 0x10
    float pad14;
    float y;                        // 0x18
    float pad1c;
    float z;                        // 0x20
    char rest[0x80 - 0x24];
};

void FUN_140d60440(Request_140d5bac0* request) throw();

struct Handler_140d5bac0
{
    virtual void Unk00();
    virtual bool Handle(Request_140d5bac0* request);
};

struct Owner_140d5bac0
{
    char pad00[0x10];
    Handler_140d5bac0* handler;

    void FUN_140d5bac0(Counted_140d5bac0* target, const Vec3_140d5bac0* position);
};

void Owner_140d5bac0::FUN_140d5bac0(Counted_140d5bac0* target, const Vec3_140d5bac0* position)
{
    Request_140d5bac0 request;
    memset(&request, 0, sizeof(request));
    request.type = 0x1e;
    request.target = target;
    request.x = position->x;
    request.y = position->y;
    request.z = position->z;
    _InterlockedIncrement(&target->refCount);
    if (DAT_1437905d8)
    {
        uint32_t owner = DAT_145ac64e8;
        if (owner != GetCurrentThreadId())
        {
            DAT_145ac6528.Lock();
            bool handled = handler->Handle(&request);
            DAT_145ac6528.Unlock();
            if (handled)
                return;
        }
    }
    FUN_140d60440(&request);
}
}   // namespace f4m_140d5bac0

// @f4 0x140d5bd90
namespace f4m_140d5bd90 {
// FUN_140d5bd90: stage a state-change message and hand it to the sink on the
// owning thread; otherwise take the global lock and let the sink decide whether
// the slow path is still required.  // src: reasoned name

struct CountedTarget {
    uint8_t pad[0x28];
    volatile long refCount;             // 0x28
};

struct MsgSink {
    virtual void unusedVirtual() = 0;
    virtual bool submit(void* msg) = 0; // second vtable entry
};

struct Dispatcher {
    uint8_t pad[0x10];
    MsgSink* sink;                      // 0x10
};

struct Msg {
    uint32_t code;                      // 0x00
    uint8_t pad0[4];                    // 0x04
    CountedTarget* target;              // 0x08
    uint8_t valueA;                     // 0x10
    uint8_t pad1[7];                    // 0x11
    uint8_t valueB;                     // 0x18
    uint8_t pad2[0x67];                 // 0x19
};

extern "C" {
    __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
    void FUN_1400244d0(BSSpinLock* lock, uint32_t arg);
    void FUN_140d60440(Msg* msg);
}

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

void FUN_140d5bd90(Dispatcher* self, CountedTarget* target, uint8_t valueA, uint8_t valueB)
{
    Msg msg;
    memset(&msg, 0, sizeof(msg));
    msg.code = 0x26;
    msg.target = target;
    msg.valueA = valueA;
    msg.valueB = valueB;

    if (target)
        _InterlockedIncrement(&target->refCount);

    if (DAT_1437905d8) {
        uint32_t mainThreadId = DAT_145ac64e8;
        uint32_t currentThreadId = GetCurrentThreadId();
        if (mainThreadId != currentThreadId) {
            BSSpinLock* lock = &DAT_145ac6528;
            FUN_1400244d0(lock, 0);
            bool handled = self->sink->submit(&msg);
            uint32_t count = lock->lockCount;
            if (count - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, 0, (long)count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
            if (handled)
                return;
        }
    }
    FUN_140d60440(&msg);
}
}   // namespace f4m_140d5bd90

// @f4 0x140d5be80
namespace f4m_140d5be80 {
struct BSPackedTask {
    uint32_t taskKind;
    uint32_t field_4;
    Actor* actor;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
    uint64_t field_68;
    uint64_t field_70;
    uint64_t field_78;
};

struct BSPackedTaskQueue {
    virtual void Reserved0() = 0;
    virtual bool Push(const BSPackedTask& task) = 0;
};

struct TaskQueueInterface {
    BSPackedTaskQueue* field_0;
    BSPackedTaskQueue* field_8;
    BSPackedTaskQueue* activeQueue;
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

void FUN_140d60440(BSPackedTask* task);

// Queues a critical-stage task for the actor when the queue lock can be taken, otherwise runs it here.
void FUN_140d5be80(TaskQueueInterface* taskQueue, Actor* actor) {
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.taskKind = 0x27;
    task.actor = actor;
    if (actor) {
        _InterlockedIncrement(reinterpret_cast<long*>(&actor->m_uiRefCount));
    }
    if (DAT_1437905d8) {
        const uint32_t owningThread = DAT_145ac64e8;
        if (owningThread != GetCurrentThreadId()) {
            DAT_145ac6528.Lock();
            const bool queued = taskQueue->activeQueue->Push(task);
            DAT_145ac6528.Unlock();
            if (queued) {
                return;
            }
        }
    }
    FUN_140d60440(&task);
}
}   // namespace f4m_140d5be80
