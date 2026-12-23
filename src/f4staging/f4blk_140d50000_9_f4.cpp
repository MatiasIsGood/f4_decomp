// src/f4staging/f4blk_140d50000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <string.h>
#include <intrin.h>

// @f4 0x140d597d0
namespace f4m_140d597d0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Ref1_140d597d0 {
    uint8_t unk00[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Ref1_140d597d0* object;   // +0x08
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
    void FUN_140d597d0(Ref1_140d597d0* a_object, bool a_flag);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0xb with its arguments (new references held for the pointers); queues it unless on the owning thread,
// else runs it now.
void TaskQueueInterface::FUN_140d597d0(Ref1_140d597d0* a_object, bool a_flag)
{
    if (!a_object) {
        return;
    }
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0xb;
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
}   // namespace f4m_140d597d0

// @f4 0x140d599c0
namespace f4m_140d599c0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();


struct BSPackedTask
{
	BSPackedTask() { memset(this, 0, sizeof(*this)); }

	unsigned int eType;
	unsigned int pad04;
	Actor* pActor;
	bool bQueryMobilityForKnockState;
	unsigned char Data[0x80 - 0x11];
};

class BSPackedTaskQueue
{
public:
	virtual ~BSPackedTaskQueue();
	virtual bool Queue(const BSPackedTask& arTask);
};

// Task-queue globals (no symbols yet): queueing is enabled, the main thread's id, and the lock the queues share.
extern bool g_1437905d8;
extern unsigned int g_145ac64e8;

// Whether the calling thread is the main thread.
inline bool IsMainThread()
{
	const unsigned int mainThreadID = g_145ac64e8;
	return mainThreadID == GetCurrentThreadId();
}
extern BSSpinLock g_145ac6528;

class TaskQueueInterface
{
public:
	enum TASK_TYPE
	{
		TASK_ACTOR_CLEAR_KNOCK = 0x0c
	};

	static void TaskUnpackFunc(const BSPackedTask& arTask);
	void QueueActorClearKnock(Actor* apActor, bool aQueryMobilityForKnockState);

	BSPackedTaskQueue* pQueue;
	BSPackedTaskQueue* pSecondaryQueue;
	BSPackedTaskQueue* pActiveQueue;
};

// src: PC_PDB_2019 0x140d599c0
void TaskQueueInterface::QueueActorClearKnock(Actor* apActor, bool aQueryMobilityForKnockState)
{
	if (apActor)
	{
		BSPackedTask task;
		task.eType = TASK_ACTOR_CLEAR_KNOCK;
		task.pActor = apActor;
		task.bQueryMobilityForKnockState = aQueryMobilityForKnockState;
		apActor->IncRefCount();
		if (g_1437905d8 && !IsMainThread())
		{
			bool queued;
			{
				BSAutoLock<BSSpinLock> lock(g_145ac6528);
				queued = pActiveQueue->Queue(task);
			}
			if (queued)
			{
				return;
			}
		}
		TaskUnpackFunc(task);
	}
}
}   // namespace f4m_140d599c0

// @f4 0x140d59aa0
namespace f4m_140d59aa0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern bool DAT_1437905d8;              // tasks may be queued
extern uint32_t DAT_145ac64e8;          // main thread id
extern BSSpinLock DAT_145ac6528;        // task queue lock
class Actor {
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    volatile long m_uiRefCount;   // 28
};
struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(*this)); }
    uint32_t eType;          // 00
    uint32_t pad04;
    void* pData;             // 08
    uint32_t uiData;         // 10
    uint32_t unk14;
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
class BSPackedTaskQueue {
public:
    virtual ~BSPackedTaskQueue();
    virtual bool QueueTask(const BSPackedTask& arTask);   // 08
};
class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& arTask);
    void QueueActorUpdateModel(Actor& arActor, unsigned short ausUpdateFlags);
    BSPackedTaskQueue* pQueue;            // 00
    BSPackedTaskQueue* pSecondaryQueue;   // 08
    BSPackedTaskQueue* pActiveQueue;      // 10
};

// src: PC_PDB_2019 0x140d59aa0
void TaskQueueInterface::QueueActorUpdateModel(Actor& arActor, unsigned short ausUpdateFlags) {
    BSPackedTask task;
    task.eType = 0x4d;
    task.pData = &arActor;
    task.uiData = ausUpdateFlags;
    arActor.IncRefCount();
    if (DAT_1437905d8) {
        const uint32_t uiMainThread = DAT_145ac64e8;
        if (uiMainThread != GetCurrentThreadId()) {
        bool bQueued;
        {
            BSAutoLock<BSSpinLock> kLock(DAT_145ac6528);
            bQueued = pActiveQueue->QueueTask(task);
        }
        if (bQueued)
            return;
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d59aa0

// @f4 0x140d59b70
namespace f4m_140d59b70 {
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

struct Form_140d59b70 {
    uint8_t unk00[0x14];
    uint32_t formID;   // +0x14
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t formID;     // +0x08
    uint32_t pad0c;
    uint32_t handle;     // +0x10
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
    void FUN_140d59b70(TESObjectREFR* a_ref, Form_140d59b70* a_form);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x60 with the form's id (0 without one) and the reference's handle; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::FUN_140d59b70(TESObjectREFR* a_ref, Form_140d59b70* a_form)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x60;
    const uint32_t formID = a_form ? a_form->formID : 0;
    task.formID = formID;
    task.handle = a_ref->GetHandle().handle.handle;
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
}   // namespace f4m_140d59b70

// @f4 0x140d59d60
namespace f4m_140d59d60 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	unsigned int iHandle;
};

template <class T, class HANDLE = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle() {}

	HANDLE Handle;
};

class TESObjectREFR
{
public:
	virtual ~TESObjectREFR();

	BSPointerHandle<TESObjectREFR> GetHandle();
};

class Actor : public TESObjectREFR
{
};

struct BSPackedTask
{
	BSPackedTask() { memset(this, 0, sizeof(*this)); }

	unsigned int eType;
	unsigned int pad04;
	BSPointerHandle<TESObjectREFR> hRef;
	unsigned char Data[0x80 - 0x0c];
};

class BSPackedTaskQueue
{
public:
	virtual ~BSPackedTaskQueue();
	virtual bool Queue(const BSPackedTask& arTask);
};

// Task-queue globals (no symbols yet): queueing is enabled, the main thread's id, and the lock the queues share.
extern bool g_1437905d8;
extern unsigned int g_145ac64e8;

// Whether the calling thread is the main thread.
inline bool IsMainThread()
{
	const unsigned int mainThreadID = g_145ac64e8;
	return mainThreadID == GetCurrentThreadId();
}
extern BSSpinLock g_145ac6528;

class TaskQueueInterface
{
public:
	enum TASK_TYPE
	{
		TASK_ACTOR_STOP_COMBAT = 0x62
	};

	static void TaskUnpackFunc(const BSPackedTask& arTask);
	void QueueActorStopCombat(Actor& arActor);

	BSPackedTaskQueue* pQueue;
	BSPackedTaskQueue* pSecondaryQueue;
	BSPackedTaskQueue* pActiveQueue;
};

// src: PC_PDB_2019 0x140d59d60
void TaskQueueInterface::QueueActorStopCombat(Actor& arActor)
{
	BSPackedTask task;
	task.eType = TASK_ACTOR_STOP_COMBAT;
	task.hRef = arActor.GetHandle();
	if (g_1437905d8 && !IsMainThread())
	{
		bool queued;
		{
			BSAutoLock<BSSpinLock> lock(g_145ac6528);
			queued = pActiveQueue->Queue(task);
		}
		if (queued)
		{
			return;
		}
	}
	TaskUnpackFunc(task);
}
}   // namespace f4m_140d59d60

// @f4 0x140d59e30
namespace f4m_140d59e30 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t arg1;   // +0x08
    uint8_t pad0c[0x4];
    uint64_t arg2;   // +0x10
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
    void FUN_140d59e30(const uint32_t& a_arg1, uint64_t a_arg2);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x63 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::FUN_140d59e30(const uint32_t& a_arg1, uint64_t a_arg2)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x63;
    task.arg1 = a_arg1;
    task.arg2 = a_arg2;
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
}   // namespace f4m_140d59e30
