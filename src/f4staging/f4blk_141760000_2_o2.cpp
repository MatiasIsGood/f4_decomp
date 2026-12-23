// src/f4staging/f4blk_141760000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include "havok_base.h"
#include <intrin.h>

// @f4 0x1417620e0
namespace f4m_1417620e0 {
// winnt.h (Windows SDK)
struct _RTL_CRITICAL_SECTION_DEBUG;
typedef struct _RTL_CRITICAL_SECTION
{
	_RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
} CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

// Havok 2014.1 hkCriticalSection.h
class hkCriticalSection
{
public:
	inline void enter() { EnterCriticalSection(&m_section); }
	inline void leave() { LeaveCriticalSection(&m_section); }

	CRITICAL_SECTION m_section;
};

// Havok 2014.1 hkSemaphore.h
class hkSemaphore
{
protected:
	void* m_semaphore;
};

// Havok 2014.1 hkMinHeap.h
template <typename T>
class hkMinHeap
{
protected:
	hkArray<T> m_contents;
};

// Havok 2014.1 hkTask.h
__declspec(align(16)) class hkTask : public hkReferencedObject
{
public:
	virtual void process() = 0;
};

// Havok 2014.1 hkTaskGraph.h
struct hkTaskGraph
{
	struct TaskIdDiscriminant {};
	typedef hkHandle<hkUint16, 0xFFFF, TaskIdDiscriminant> TaskId;
};

// Havok 2014.1 hkTaskScheduler.h
class hkTaskScheduler
{
public:
	~hkTaskScheduler();

	typedef hkTaskGraph::TaskId TaskId;
	typedef hkUint8 Multiplicity;

	__forceinline hkTask* getTask(TaskId taskId) const
	{
		return m_taskInfos[taskId.value()].m_task;
	}

protected:
	struct TaskInfo
	{
		hkTask* m_task;
		int m_firstChildIndex;
		TaskId::Type m_numUnfinishedParents;
		TaskId::Type m_numChildren;
		Multiplicity m_reaminingMultiplicity;
	};

	hkArray<TaskInfo> m_taskInfos;
	hkArray<TaskId> m_children;
	hkArray<TaskId> m_availableTasks;
	int m_nextTask;
	int m_numAvailableTasks;
	hkUint32 m_numUnfinishedTasks;
};

// Havok 2014.1 hkFreeListArray.h
template <typename VALUE_TYPE>
struct hkFreeListArrayElement
{
	VALUE_TYPE m_pod;
};

template <typename VALUE_TYPE, typename INDEX_TYPE, int GROWTH, typename OPERATIONS>
struct hkFreeListArray
{
	typedef hkFreeListArray<VALUE_TYPE, INDEX_TYPE, GROWTH, OPERATIONS> ThisType;
	typedef hkFreeListArrayElement<VALUE_TYPE> ElementAsPod;

	__forceinline void release(INDEX_TYPE index);

	__forceinline VALUE_TYPE& operator[](INDEX_TYPE index)
	{
		return const_cast<VALUE_TYPE&>(const_cast<const ThisType&>(*this).operator[](index));
	}

	__forceinline const VALUE_TYPE& operator[](INDEX_TYPE index) const
	{
		return (const VALUE_TYPE&) m_elements[index.value()];
	}

protected:
	hkArray<ElementAsPod> m_elements;
	hkInt32 m_firstFree;
};

// Havok 2014.1 hkTaskQueue.h
class hkTaskQueue : public hkReferencedObject
{
public:
	struct GraphIdDiscriminant {};
	typedef hkHandle<hkUint8, 0xFF, GraphIdDiscriminant> GraphId;
	typedef hkUint8 Priority;

	enum { MAX_GRAPHS = 8 };

	enum WaitingMode
	{
		WAIT_UNTIL_ALL_TASKS_FINISHED,
		WAIT_UNTIL_NO_TASKS_REMAIN,
		WAIT_UNTIL_QUEUE_CLOSED,
		DONT_WAIT
	};

	struct PrioritizedTask
	{
		hkUint32 m_priorityAndTaskId;
		GraphId m_graphId;
		hkTaskScheduler::Multiplicity m_reaminingMultiplicity;
	};

	void removeGraph(GraphId graphId);

protected:
	struct GraphInfo
	{
		struct FreeListArrayOperations
		{
			__forceinline static void setEmpty(GraphInfo& graphInfo, hkUint32 next);
		};

		hkTaskScheduler m_scheduler;
		int m_numRemainingTasks;
		Priority m_priority;
		WaitingMode m_ownerWaitingMode;
		hkBool m_isEmpty;
		hkDebugOnlyMember<int> m_ownerThreadId;
	};

	typedef hkFreeListArray<GraphInfo, GraphId, MAX_GRAPHS, GraphInfo::FreeListArrayOperations> FreeListArray;

	FreeListArray m_graphInfos;
	hkSemaphore m_graphSignals[MAX_GRAPHS];
	hkMinHeap<PrioritizedTask> m_queue;
	hkMinHeap<PrioritizedTask> m_queueSpu;
	hkCriticalSection m_queueLock;
};

// Havok 2014.1 hkFreeListArray.inl
template <typename VALUE_TYPE, typename INDEX_TYPE, int GROWTH, typename OPERATIONS>
__forceinline void hkFreeListArray<VALUE_TYPE, INDEX_TYPE, GROWTH, OPERATIONS>::release(INDEX_TYPE index)
{
	VALUE_TYPE& element = operator[](index);
	element.~VALUE_TYPE();
	OPERATIONS::setEmpty(element, m_firstFree);
	m_firstFree = index.value();
}

// Havok 2014.1 hkTaskQueue.inl (the game build also stores the next free index, read back by getNext)
__forceinline void hkTaskQueue::GraphInfo::FreeListArrayOperations::setEmpty(hkTaskQueue::GraphInfo& graphInfo, hkUint32 next)
{
	*((hkUint32*) &graphInfo) = next;
	graphInfo.m_isEmpty = true;
}

// src: PC_PDB_2019 0x1417620e0
void hkTaskQueue::removeGraph(GraphId graphId)
{
	m_queueLock.enter();
	m_graphInfos.release(graphId);
	m_queueLock.leave();
}
}   // namespace f4m_1417620e0

// @f4 0x141762160
namespace f4m_141762160 {
// src: Havok (hkTask: a unit of work run by the task queue)
class hkTask
{
public:
    virtual ~hkTask();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void process();   // slot 4
};

// src: PC_PDB_2019 (hkTaskQueue, fields this function uses)
class hkTaskQueue
{
public:
    enum WaitingMode
    {
        WAIT_UNTIL_QUEUE_CLOSED = 0,
        DONT_WAIT = 1
    };

    enum GetNextTaskResult
    {
        TASK_OBTAINED = 0,
        NO_TASK_AVAILABLE = 1,
        QUEUE_CLOSED = 2
    };

    // src: Havok (task handle: index in its graph and the graph slot)
    struct TaskId
    {
        TaskId() : m_taskIndex(0), m_graphId(0), m_flags(0) {}

        uint32_t m_taskIndex;   // 00
        uint8_t m_graphId;      // 04
        uint8_t m_flags;        // 05
    };

    // src: Havok (one entry per task of a graph)
    struct TaskInfo
    {
        hkTask* m_task;        // 00
        void* m_dependents;    // 08
        int m_numDependents;   // 10
        int m_flags;           // 14
    };

    // src: Havok (per graph data, 0x58 bytes)
    struct GraphInfo
    {
        TaskInfo* m_tasks;           // 00
        char m_graphState[0x50];     // 08 not used here
    };

    void processTasks(WaitingMode waitingMode);
    // hkTaskQueue::finishTaskAndGetNextForSpu
    GetNextTaskResult FUN_141762410(TaskId* nextTaskId, WaitingMode waitingMode, const TaskId* finishedTaskId);

    hkTask* getTask(const TaskId& taskId)
    {
        hkTask* task = m_graphInfos[taskId.m_graphId].m_tasks[(uint16_t)taskId.m_taskIndex].m_task;
        return task ? task : &m_emptyTask;
    }

    void* m_vtable;                  // 00 hkReferencedObject
    uint32_t m_memSizeAndRefCount;   // 08
    GraphInfo* m_graphInfos;         // 10 hkFreeListArray elements
    char m_queueState[0x98];         // 18 not used here
    hkTask m_emptyTask;              // b0
};

// src: PC_PDB_2019 0x141762160
void hkTaskQueue::processTasks(WaitingMode waitingMode)
{
    TaskId taskId;
    GetNextTaskResult result = FUN_141762410(&taskId, waitingMode, 0);
    while (result == TASK_OBTAINED) {
        getTask(taskId)->process();
        result = FUN_141762410(&taskId, waitingMode, &taskId);
    }
}
}   // namespace f4m_141762160

// @f4 0x141762200
namespace f4m_141762200 {
// winnt.h (Windows SDK)
struct _RTL_CRITICAL_SECTION_DEBUG;
typedef struct _RTL_CRITICAL_SECTION
{
	_RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
} CRITICAL_SECTION;

// Havok 2014.1 hkCriticalSection.h
class hkCriticalSection
{
public:
	CRITICAL_SECTION m_section;
};

// Havok 2014.1 hkSemaphore.h
class hkSemaphore
{
protected:
	void* m_semaphore;
};

// Havok 2014.1 hkMinHeap.h
template <typename T>
class hkMinHeap
{
protected:
	hkArray<T> m_contents;
};

// Havok 2014.1 hkTask.h
__declspec(align(16)) class hkTask : public hkReferencedObject
{
public:
	virtual void process() = 0;
};

// Havok 2014.1 hkTaskGraph.h
struct hkTaskGraph
{
	struct TaskIdDiscriminant {};
	typedef hkHandle<hkUint16, 0xFFFF, TaskIdDiscriminant> TaskId;
};

// Havok 2014.1 hkTaskScheduler.h
class hkTaskScheduler
{
public:
	typedef hkTaskGraph::TaskId TaskId;
	typedef hkUint8 Multiplicity;

	__forceinline hkTask* getTask(TaskId taskId) const
	{
		return m_taskInfos[taskId.value()].m_task;
	}

protected:
	struct TaskInfo
	{
		hkTask* m_task;
		int m_firstChildIndex;
		TaskId::Type m_numUnfinishedParents;
		TaskId::Type m_numChildren;
		Multiplicity m_reaminingMultiplicity;
	};

	hkArray<TaskInfo> m_taskInfos;
	hkArray<TaskId> m_children;
	hkArray<TaskId> m_availableTasks;
	int m_nextTask;
	int m_numAvailableTasks;
	hkUint32 m_numUnfinishedTasks;
};

// Havok 2014.1 hkFreeListArray.h
template <typename VALUE_TYPE>
struct hkFreeListArrayElement
{
	VALUE_TYPE m_pod;
};

template <typename VALUE_TYPE, typename INDEX_TYPE, int GROWTH, typename OPERATIONS>
struct hkFreeListArray
{
	typedef hkFreeListArray<VALUE_TYPE, INDEX_TYPE, GROWTH, OPERATIONS> ThisType;
	typedef hkFreeListArrayElement<VALUE_TYPE> ElementAsPod;

	__forceinline const VALUE_TYPE& operator[](INDEX_TYPE index) const
	{
		return (const VALUE_TYPE&) m_elements[index.value()];
	}

protected:
	hkArray<ElementAsPod> m_elements;
	hkInt32 m_firstFree;
};

// Havok 2014.1 hkTaskQueue.h
class hkTaskQueue : public hkReferencedObject
{
public:
	struct GraphIdDiscriminant {};
	typedef hkHandle<hkUint8, 0xFF, GraphIdDiscriminant> GraphId;
	typedef hkTaskGraph::TaskId TaskId;
	typedef hkTaskScheduler::Multiplicity Multiplicity;
	typedef hkUint8 Priority;

	enum { MAX_GRAPHS = 8 };

	enum WaitingMode
	{
		WAIT_UNTIL_ALL_TASKS_FINISHED,
		WAIT_UNTIL_NO_TASKS_REMAIN,
		WAIT_UNTIL_QUEUE_CLOSED,
		DONT_WAIT
	};

	enum GetNextTaskResult
	{
		TASK_OBTAINED,
		NO_TASK_AVAILABLE,
		GRAPH_FINISHED,
		QUEUE_CLOSED
	};

	struct PrioritizedTask
	{
		PrioritizedTask() : m_priorityAndTaskId(0), m_graphId(0), m_reaminingMultiplicity(0) {}

		__forceinline TaskId getTaskId() const { return TaskId(m_priorityAndTaskId & 0xFFFF); }

		hkUint32 m_priorityAndTaskId;
		GraphId m_graphId;
		Multiplicity m_reaminingMultiplicity;
	};

	void processGraph(GraphId graphId, WaitingMode waitingMode);

	__forceinline hkTask* getTask(const PrioritizedTask& prioritizedTask) const;

	GetNextTaskResult finishTaskAndGetNextInGraph(
		PrioritizedTask* nextTask, WaitingMode waitingMode, GraphId graphId, const PrioritizedTask* finishedTask = 0);

protected:
	struct GraphInfo
	{
		struct FreeListArrayOperations
		{
		};

		hkTaskScheduler m_scheduler;
		int m_numRemainingTasks;
		Priority m_priority;
		WaitingMode m_ownerWaitingMode;
		hkBool m_isEmpty;
		hkDebugOnlyMember<int> m_ownerThreadId;
	};

	typedef hkFreeListArray<GraphInfo, GraphId, MAX_GRAPHS, GraphInfo::FreeListArrayOperations> FreeListArray;

	class EmptyTask : public hkTask
	{
	public:
		virtual void process() {}
	};

	FreeListArray m_graphInfos;
	hkSemaphore m_graphSignals[MAX_GRAPHS];
	hkMinHeap<PrioritizedTask> m_queue;
	hkMinHeap<PrioritizedTask> m_queueSpu;
	hkCriticalSection m_queueLock;
	EmptyTask m_emptyTask;
};

// Havok 2014.1 hkTaskQueue.inl
__forceinline hkTask* hkTaskQueue::getTask(const hkTaskQueue::PrioritizedTask& prioritizedTask) const
{
	hkTask* task = m_graphInfos[prioritizedTask.m_graphId].m_scheduler.getTask(prioritizedTask.getTaskId());
	return task ? task : (hkTask*) &m_emptyTask;
}

// src: PC_PDB_2019 0x141762200
void hkTaskQueue::processGraph(GraphId graphId, WaitingMode waitingMode)
{
	PrioritizedTask task;
	GetNextTaskResult result = finishTaskAndGetNextInGraph(&task, waitingMode, graphId);
	while (result == TASK_OBTAINED)
	{
		getTask(task)->process();
		result = finishTaskAndGetNextInGraph(&task, waitingMode, graphId, &task);
	}
}
}   // namespace f4m_141762200

// @f4 0x1417622b0
namespace f4m_1417622b0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* apSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* apSection);

class hkSemaphore
{
public:
    void release(int count);
    void* handle;
};

struct GraphInfo
{
    char pad00[0x48];
    int state;          // 0x48
    bool hasWaiter;     // 0x4c
    char pad4d[0x58 - 0x4d];
};

struct GraphList
{
    GraphInfo* m_elements;
    char pad[0x10];
    GraphInfo& operator[](unsigned char id) { return m_elements[id]; }
};

struct hkCriticalSection
{
    char data[0x28];
};

class hkTaskQueue
{
public:
    // src: PC_PDB_2019 0x1417622b0
    void close();

    virtual void v0();
    char pad08[0x10 - 0x8];
    GraphList m_graphInfos;                 // 0x10
    hkSemaphore m_graphSignals[8];          // 0x28
    char pad68[0x88 - 0x68];
    hkCriticalSection m_queueLock;          // 0x88
    char padB0[0xc0 - 0xb0];
    int m_numThreadsWaiting;                // 0xc0
    int pad_c4;
    hkSemaphore m_taskAvailableSignal;      // 0xc8
    hkSemaphore m_taskAvailableSignalSpu;   // 0xd0
    bool m_isWaitingSpu;                    // 0xd8
    bool m_isQueueOpen;                     // 0xd9
};

void hkTaskQueue::close()
{
    EnterCriticalSection(&m_queueLock);
    if (m_isQueueOpen)
    {
        m_isQueueOpen = false;
        for (int i = 0; i < 8; i++)
        {
            unsigned char id = (unsigned char)i;
            if (!m_graphInfos[id].hasWaiter && m_graphInfos[id].state != 3)
            {
                m_graphInfos[id].state = 3;
                m_graphSignals[i].release(1);
            }
        }
        int waiting = m_numThreadsWaiting;
        if (waiting)
        {
            m_numThreadsWaiting = 0;
            m_taskAvailableSignal.release(waiting);
        }
        if (m_isWaitingSpu)
        {
            m_isWaitingSpu = false;
            m_taskAvailableSignalSpu.release(1);
        }
    }
    LeaveCriticalSection(&m_queueLock);
}
}   // namespace f4m_1417622b0

// @f4 0x1417623a0
namespace f4m_1417623a0 {
struct _RTL_CRITICAL_SECTION { void* DebugInfo; long LockCount; long RecursionCount; void* OwningThread; void* LockSemaphore; uint64_t SpinCount; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* cs);
class hkCriticalSection {
public:
    void enter() { EnterCriticalSection(&m_section); }
    void leave() { LeaveCriticalSection(&m_section); }
    _RTL_CRITICAL_SECTION m_section;
};
template <class TYPE, TYPE INVALID_VALUE, class DISCRIMINANT>
struct hkHandle {
    TYPE value() const { return m_value; }
    TYPE m_value;
};
class hkTask;
class hkTaskGraph { public: struct TaskIdDiscriminant {}; typedef hkHandle<unsigned short, 0xffff, TaskIdDiscriminant> TaskId; };
class hkTaskScheduler {
public:
    void activateTask(hkTaskGraph::TaskId taskId, hkTask* task);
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
};
class hkTaskQueue {
public:
    struct GraphIdDiscriminant {};
    typedef hkHandle<unsigned char, 255, GraphIdDiscriminant> GraphId;
    void activateTask(GraphId graphId, hkTaskGraph::TaskId taskId, hkTask* task);
    uint64_t unk00;
    uint64_t unk08;
    hkTaskScheduler* m_graphs;   // 10 (hkArray data)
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
    uint64_t unk80;
    hkCriticalSection m_lock;    // 88
};

// src: PC_PDB_2019 0x1417623a0
void hkTaskQueue::activateTask(GraphId graphId, hkTaskGraph::TaskId taskId, hkTask* task) {
    m_lock.enter();
    m_graphs[graphId.value()].activateTask(taskId, task);
    m_lock.leave();
}
}   // namespace f4m_1417623a0

// @f4 0x141762410
namespace f4m_141762410 {
struct hkHandle
{
    unsigned char value;
};

int FUN_141762e20(void* pThis, void* nextTask, int waitingMode, hkHandle handle, const void* finishedTask);

int FUN_141762410(void* pThis, void* nextTask, int waitingMode, const void* finishedTask)
{
    hkHandle handle;
    handle.value = 0xFF;
    return FUN_141762e20(pThis, nextTask, waitingMode, handle, finishedTask);
}
}   // namespace f4m_141762410

// @f4 0x141762430
namespace f4m_141762430 {
// src: PC_PDB_2019 0x141762430

// A handle to one graph node: the value and the discriminant tag type.
template <class T, unsigned char N, class D>
struct hkHandle
{
    T m_value;
};

class hkTaskQueue
{
public:
    enum GetNextTaskResult
    {
        RESULT_NONE = 0,
        RESULT_MORE = 1
    };

    enum WaitingMode
    {
        WAIT_NONE = 0,
        WAIT_SOME = 1
    };

    struct GraphIdDiscriminant
    {
    };

    struct PrioritizedTask
    {
        uint8_t m_reserved[8];
    };

    GetNextTaskResult finishTaskAndGetNextInGraph(PrioritizedTask* nextTask, WaitingMode waitingMode,
                                                 hkHandle<unsigned char, 255, GraphIdDiscriminant> graphId,
                                                 PrioritizedTask const* finishedTask);
};

// The queue's implementation layer, which holds the templated graph walk.
class hkTaskQueueEx : public hkTaskQueue
{
public:
    template <int N>
    hkTaskQueue::GetNextTaskResult finishTaskAndGetNextImpl(
        hkTaskQueue::PrioritizedTask* nextTask, hkTaskQueue::WaitingMode waitingMode,
        hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant> graphId,
        hkTaskQueue::PrioritizedTask const* finishedTask);
};

// src: PC_PDB_2019 0x141762430
hkTaskQueue::GetNextTaskResult hkTaskQueue::finishTaskAndGetNextInGraph(
    PrioritizedTask* nextTask, WaitingMode waitingMode,
    hkHandle<unsigned char, 255, GraphIdDiscriminant> graphId, PrioritizedTask const* finishedTask)
{
    return static_cast<hkTaskQueueEx*>(this)->finishTaskAndGetNextImpl<1>(nextTask, waitingMode, graphId,
                                                                         finishedTask);
}
}   // namespace f4m_141762430

// @f4 0x141762450
namespace f4m_141762450 {
class hkTaskQueue
{
public:
    enum GetNextTaskResult : int;
    enum WaitingMode : int;

    struct PrioritizedTask;

    GetNextTaskResult finishTaskAndGetNextForSpu(PrioritizedTask* nextTask, WaitingMode waitingMode,
                                                 const PrioritizedTask* finishedTask);
};

// The queue's finish entry (no name in the shared symbol map).
hkTaskQueue::GetNextTaskResult FUN_141762ae0(hkTaskQueue* pQueue, hkTaskQueue::PrioritizedTask* nextTask,
                                             hkTaskQueue::WaitingMode waitingMode, unsigned char graphId,
                                             const hkTaskQueue::PrioritizedTask* finishedTask);

// src: PC_PDB_2019 0x141762450
hkTaskQueue::GetNextTaskResult hkTaskQueue::finishTaskAndGetNextForSpu(
    hkTaskQueue::PrioritizedTask* nextTask, hkTaskQueue::WaitingMode waitingMode,
    const hkTaskQueue::PrioritizedTask* finishedTask)
{
    return FUN_141762ae0(this, nextTask, waitingMode, 0xff, finishedTask);
}
}   // namespace f4m_141762450

// @f4 0x141762470
namespace f4m_141762470 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    unsigned short m0;
    uint8_t pad2[0x2];
    unsigned char m4;
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10;
    uint8_t pad18[0x10];
    unsigned char m28;
    uint8_t pad29[0x5f];
    unsigned char m88;
};

struct Object3
{
    uint8_t pad0[0x48];
    int m48;
};

extern void* DAT_142c17538;
extern void* DAT_142c17530;
void FUN_141762520(void*, unsigned char, int);
uint32_t FUN_1418e5970(void*, uint16_t);
void FUN_1418e72f0(void*, int);

void FUN_141762470(Object2* __restrict apArg1, Object* apArg2)
{
    unsigned char graphId = apArg2->m4;
    uint16_t taskId = apArg2->m0;
    Object3* task = (Object3*)((uint8_t*)apArg1->m10 + ((uint64_t)graphId * 0x58));
    ((void (__stdcall*)(void*))DAT_142c17538)(&apArg1->m88);
    if (FUN_1418e5970(task, taskId) != 0)
    {
        if (task->m48 == 3)
        {
            ((void (__stdcall*)(void*))DAT_142c17530)(&apArg1->m88);
            return;
        }
        task->m48 = 3;
        FUN_1418e72f0((uint8_t*)&apArg1->m28 + ((uint64_t)apArg2->m4) * 8, 1);
    }
    else
    {
        FUN_141762520(apArg1, apArg2->m4, 0);
    }
    ((void (__stdcall*)(void*))DAT_142c17530)(&apArg1->m88);
}
}   // namespace f4m_141762470

// @f4 0x141762520
namespace f4m_141762520 {
namespace hkTaskQueue
{
enum LockMode
{
    LOCKMODE_NONE = 0,
    LOCKMODE_LOCK = 1
};

struct GraphIdDiscriminant
{
};

struct PrioritizedTask
{
    uint32_t task;
    uint8_t graphId;
    uint8_t priority;
};
}

class hkSemaphore
{
public:
    void release(int count);
};

class hkTaskGraph_141762520
{
public:
    uint64_t pad00[6];
    uint32_t pad30;
    int32_t taskCount;
    uint32_t pad38;
    uint32_t pad3c;
    uint32_t pad40;
    uint8_t graphByte;
    uint8_t pad45;
    uint16_t pad46;
    uint32_t state;
    uint64_t pad50;
};

class hkMinHeap_141762520
{
public:
    uint64_t pad00[13];
};

class hkTaskQueueBase
{
public:
    uint64_t pad00[2];
    hkTaskGraph_141762520* graphs;
    uint64_t pad18[10];
    hkMinHeap_141762520 heap;
    CRITICAL_SECTION criticalSection;
    uint64_t padB0[2];
    int32_t availableCount;
    uint32_t padC4;
    hkSemaphore completionSemaphore;
    hkSemaphore graphSemaphores[13];
};

class hkTaskQueueEx : public hkTaskQueueBase
{
public:
    void addAvailableTasksInGraph(hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant> graphId, hkTaskQueue::LockMode lockMode);
};

uint32_t FUN_1418e5900(hkTaskGraph_141762520* graph);
void FUN_141763e70(hkMinHeap_141762520* heap, const hkTaskQueue::PrioritizedTask& task);

// src: PC_PDB_2019 0x141762520
void hkTaskQueueEx::addAvailableTasksInGraph(hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant> graphId, hkTaskQueue::LockMode lockMode)
{
    hkTaskGraph_141762520* graph = graphs + graphId.m_value;
    int32_t taskCount = graph->taskCount;
    if (taskCount == 0)
        return;

    if (lockMode == hkTaskQueue::LOCKMODE_LOCK)
        EnterCriticalSection((CRITICAL_SECTION*)((uint8_t*)this + 0x88));

    int32_t released = 0;
    int32_t prioritySum = 0;

    hkTaskQueue::PrioritizedTask prioritizedTask;
    prioritizedTask.graphId = graphId.m_value;
    prioritizedTask.task = 0;
    prioritizedTask.priority = 0;
    for (int32_t i = 0; i < taskCount; i++)
    {
        uint32_t nextTask = FUN_1418e5900(graph);
        uint32_t packed = ((uint32_t)graph->graphByte << 16) | (uint16_t)nextTask;
        uint8_t priority = (uint8_t)(nextTask >> 16);
        prioritizedTask.priority = priority;
        prioritizedTask.task = packed;
        prioritySum += priority;
        FUN_141763e70((hkMinHeap_141762520*)((uint8_t*)this + 0x68), prioritizedTask);
    }

    bool graphReleased = false;
    if (prioritySum != 0)
    {
        if (graph->state != 3)
        {
            graph->state = 3;
            graphReleased = true;
            prioritySum--;
        }
        if (prioritySum != 0)
        {
            int32_t available = *(int32_t*)((uint8_t*)this + 0xc0);
            if (available != 0)
            {
                released = prioritySum;
                if (available < released)
                    released = available;
                *(int32_t*)((uint8_t*)this + 0xc0) = available - released;
            }
        }
    }

    if (lockMode == hkTaskQueue::LOCKMODE_LOCK)
        LeaveCriticalSection((CRITICAL_SECTION*)((uint8_t*)this + 0x88));

    if (graphReleased)
        ((hkSemaphore*)((uint8_t*)this + 8 * ((uint64_t)graphId.m_value + 5)))->release(1);

    if (released != 0)
        ((hkSemaphore*)((uint8_t*)this + 0xc8))->release(released);
}
}   // namespace f4m_141762520

// @f4 0x141762ae0
namespace f4m_141762ae0 {
extern "C" {
__declspec(dllimport) void __stdcall EnterCriticalSection(void *);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
}
extern unsigned long DAT_145b02f18;
struct TaskTimerCommand {
  const char *command;
  unsigned time0, time1;
};
struct hkMonitorStream {
  char *m_start, *m_end, *m_capacity, *m_capacityMinus16;
  void record(const char *text) {
    TaskTimerCommand *command = reinterpret_cast<TaskTimerCommand *>(m_end);
    if (m_end < m_capacityMinus16) {
      command->command = text;
      command->time0 = (unsigned)__rdtsc();
      m_end = reinterpret_cast<char *>(command + 1);
    }
  }
};
class hkSemaphore {
public:
  void *handle;
  void release(int);
};
extern void FUN_1418e72d0(hkSemaphore *);
class hkTaskGraph {
public:
  struct TaskIdDiscriminant;
  typedef hkHandle<unsigned short, 65535, TaskIdDiscriminant> TaskId;
};
class hkTaskScheduler {
public:
  struct SchedulerArray {
    void *m_data;
    int m_size, m_capacityAndFlags;
  };
  SchedulerArray m_taskInfos, m_children, m_availableTasks;
  int m_nextTask, m_numAvailableTasks, m_numUnfinishedTasks;
  unsigned finishTask(hkTaskGraph::TaskId);
  unsigned getNextTask();
};
class hkTaskQueue : public hkReferencedObject {
public:
  enum WaitingMode { Wait, WaitForAll, WaitForGraph, NoWait };
  enum GetNextTaskResult { TaskAvailable, NoTask, GraphFinished, QueueClosed };
  struct GraphIdDiscriminant;
  typedef hkHandle<unsigned char, 255, GraphIdDiscriminant> GraphId;
  struct PrioritizedTask {
    unsigned m_priorityAndTaskId;
    GraphId m_graphId;
    unsigned char m_reaminingMultiplicity;
  };
  struct GraphInfo {
    hkTaskScheduler m_scheduler;
    int m_numRemainingTasks;
    unsigned char m_priority;
    WaitingMode m_ownerWaitingMode;
    bool m_isEmpty;
    unsigned __int64 m_ownerThreadId;
  };
  struct TaskHeap {
    PrioritizedTask *data;
    int size, capacity;
  };
  GraphInfo *m_graphInfos;
  char graphFreeList[16];
  hkSemaphore m_graphSignals[8];
  TaskHeap m_queue, m_queueSpu;
  char m_queueLock[40], m_emptyTask[16];
  int m_numThreadsWaiting, m_numRemainingTasks;
  hkSemaphore m_taskAvailableSignal, m_taskAvailableSignalSpu;
  bool m_isWaitingSpu, m_isQueueOpen, m_signalWhenNoTasksRemaining;
};
extern void FUN_141763e70(void *, const hkTaskQueue::PrioritizedTask &);
extern void FUN_1417645a0(void *, int);
class hkTaskQueueEx : public hkTaskQueue {
public:
  template <int mode>
  GetNextTaskResult finishTaskAndGetNextImpl(PrioritizedTask *, WaitingMode,
                                             GraphId, const PrioritizedTask *);
};
// src: PC_PDB_2019 0x141762ae0
template <>
hkTaskQueue::GetNextTaskResult hkTaskQueueEx::finishTaskAndGetNextImpl<2>(
    PrioritizedTask *nextTask, WaitingMode waitingMode, GraphId groupId,
    const PrioritizedTask *finishedTask) {
  hkMonitorStream *monitor =
      static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
  monitor->record("TtFinishTaskAndGetNext");
  int releaseCount = 0;
  bool wakeSpu = false;
  GetNextTaskResult result = TaskAvailable;
  if (finishedTask) {
    GraphId graphId = finishedTask->m_graphId;
    hkTaskGraph::TaskId taskId(finishedTask->m_priorityAndTaskId & 0xffff);
    GraphInfo &graph = m_graphInfos[graphId.value()];
    EnterCriticalSection(m_queueLock);
    if (!graph.m_scheduler.finishTask(taskId)) {
      int num = graph.m_scheduler.m_numAvailableTasks;
      if (num) {
        int total = 0;
        PrioritizedTask prioritizedTask;
        prioritizedTask.m_priorityAndTaskId = 0;
        prioritizedTask.m_graphId = graphId;
        prioritizedTask.m_reaminingMultiplicity = 0;
        for (int i = 0; i < num; ++i) {
          unsigned packed = graph.m_scheduler.getNextTask();
          prioritizedTask.m_priorityAndTaskId =
              (unsigned(graph.m_priority) << 16) | (packed & 65535);
          prioritizedTask.m_reaminingMultiplicity =
              static_cast<unsigned char>(packed >> 16);
          total += prioritizedTask.m_reaminingMultiplicity;
          FUN_141763e70(&m_queue, prioritizedTask);
        }
        if (graph.m_ownerWaitingMode != NoWait &&
            total >= 1) {
          graph.m_ownerWaitingMode = NoWait;
          m_graphSignals[graphId.value()].release(1);
          --total;
        }
        if (m_numThreadsWaiting) {
          releaseCount = total;
          if (m_numThreadsWaiting < releaseCount)
            releaseCount = m_numThreadsWaiting;
          m_numThreadsWaiting -= releaseCount;
        }
      }
    } else {
      if (graph.m_ownerWaitingMode != NoWait) {
        graph.m_ownerWaitingMode = NoWait;
        m_graphSignals[graphId.value()].release(1);
      }
    }
  } else
    EnterCriticalSection(m_queueLock);
  for (;;) {
    if (waitingMode == WaitForAll && !m_numRemainingTasks) {
      result = NoTask;
      break;
    }
    if (m_queueSpu.size) {
      PrioritizedTask &top = m_queueSpu.data[0];
      *nextTask = top;
      {
        --m_numRemainingTasks;
        --m_graphInfos[top.m_graphId.value()].m_numRemainingTasks;
        FUN_1417645a0(&m_queueSpu, 0);
      }
      GraphId id = nextTask->m_graphId;
      GraphInfo &graph = m_graphInfos[id.value()];
      if (!graph.m_numRemainingTasks &&
          graph.m_ownerWaitingMode == WaitForAll) {
        graph.m_ownerWaitingMode = NoWait;
        m_graphSignals[id.value()].release(1);
      }
      if (!m_numRemainingTasks && m_signalWhenNoTasksRemaining) {
        releaseCount += m_numThreadsWaiting;
        m_numThreadsWaiting = 0;
        m_signalWhenNoTasksRemaining = false;
        if (m_isWaitingSpu) {
          m_isWaitingSpu = false;
          wakeSpu = true;
        }
      }
      break;
    }
    if (!m_isQueueOpen) {
      result = QueueClosed;
      break;
    }
    if (waitingMode == NoWait) {
      result = NoTask;
      break;
    }
    if (waitingMode == WaitForAll)
      m_signalWhenNoTasksRemaining = true;
    m_isWaitingSpu = true;
    LeaveCriticalSection(m_queueLock);
    FUN_1418e72d0(&m_taskAvailableSignalSpu);
    EnterCriticalSection(m_queueLock);
  }
  LeaveCriticalSection(m_queueLock);
  if (releaseCount)
    m_taskAvailableSignal.release(releaseCount);
  if (wakeSpu)
    m_taskAvailableSignalSpu.release(1);
  monitor->record("Et");
  return result;
}
}   // namespace f4m_141762ae0
