// src/f4staging/f4blk_141760000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <type_traits>
#include "havok_base.h"
#include <windows.h>
#include <new>
#include <intrin.h>

// @f4 0x141761b30
namespace f4m_141761b30 {
class hknpWorld;
struct hknpConstraintIdDiscriminant;
typedef hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> hknpConstraintId; // src: reasoned name

// src: reasoned layout for the free slots in the constraint buffer
class hknpConstraint
{
public:
    struct FreeSlot
    {
        unsigned int m_id;
        unsigned int m_nextFreeConstraintId;
    };

    union
    {
        FreeSlot m_free;
        std::aligned_storage<56, 8>::type m_constraintStorage;
    };
};

// src: PC_PDB_2019 0x141761b30
class hknpConstraintManager
{
public:
    hknpConstraintId allocateConstraint();

private:
    hknpWorld* m_world;
    hknpConstraint* m_constraintBuffer;
    unsigned int m_capacity;
    hkBool m_constraintBufferIsUserOwned;
    hknpConstraintId m_firstDestroyedConstraintId;
    hknpConstraintId m_firstFreeConstraintId;
    unsigned int m_numAllocatedConstraints;
    unsigned int m_numDestroyedConstraints;
    hknpConstraintId m_peakConstraintId;
};

extern const char DAT_142dc4368[];
extern const char DAT_142dc4388[];

void FUN_1416550c0(void* destination, int value, int size);

// src: PC_PDB_2019 0x141761b30
hknpConstraintId hknpConstraintManager::allocateConstraint()
{
    const hknpConstraintId id = m_firstFreeConstraintId;
    if (id.isValid())
    {
        ++m_numAllocatedConstraints;
        hknpConstraint& constraint = m_constraintBuffer[id.value()];
        m_firstFreeConstraintId.m_value = constraint.m_free.m_nextFreeConstraintId;
        m_peakConstraintId = m_peakConstraintId.isValid() ? hkMath::max2(m_peakConstraintId, id) : id;
        FUN_1416550c0(&constraint, 0, sizeof(constraint));
        return id;
    }

    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << DAT_142dc4368;
        if (hkError::messageError(0x606609a5, assertBuf, DAT_142dc4388, 230))
        {
            __debugbreak();
        }
    }
    return hknpConstraintId::invalid();
}
}   // namespace f4m_141761b30

// @f4 0x141761e10
namespace f4m_141761e10 {
// hkTaskQueue::hkTaskQueue(int spinCount)
// src: PC_PDB_2019 0x141761e10

class hkSemaphore
{
public:
    hkSemaphore(int initialCount = 0, int maxCount = 1000, int spinCount = 0);
    ~hkSemaphore();
private:
    void* m_platformSemaphore;
};

class hkCriticalSection
{
public:
    hkCriticalSection(int spinCount);
    ~hkCriticalSection();
private:
    void* m_ownerThread;        // +0x00
    int   m_lockCount;          // +0x08
    int   m_recursionCount;     // +0x0c
    void* m_semaphore;          // +0x10
    void* m_event;              // +0x18
    int   m_spinCount;          // +0x20
    int   m_pad;                // +0x24
};

class hkMinHeapArray
{
public:
    hkMinHeapArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
private:
    void* m_data;               // +0x00
    int   m_size;               // +0x08
    int   m_capacityAndFlags;   // +0x0c
};

class hkMinHeap
{
public:
    hkMinHeap() : m_heap() {}
private:
    hkMinHeapArray m_heap;      // +0x00
};

class hkGraphInfoArray
{
public:
    hkGraphInfoArray()
        : m_data(0), m_size(0), m_capacityAndFlags(0x80000000), m_freeList(-1) {}
private:
    void* m_data;               // +0x00
    int   m_size;               // +0x08
    int   m_capacityAndFlags;   // +0x0c
    int   m_freeList;           // +0x10
    int   m_pad;                // +0x14
};

extern "C" void FUN_1417643c0(hkGraphInfoArray* self, int capacity);

class hkTaskQueue : public hkReferencedObject
{
public:
    class EmptyTask : public hkReferencedObject
    {
    };

    hkTaskQueue(int spinCount);

private:
    hkGraphInfoArray  m_graphInfos;                  // +0x10
    hkSemaphore       m_graphSignals[8];             // +0x28
    hkMinHeap         m_queue;                       // +0x68
    hkMinHeap         m_queueSpu;                    // +0x78
    hkCriticalSection m_queueLock;                   // +0x88
    EmptyTask         m_emptyTask;                   // +0xb0
    int               m_numThreadsWaiting;           // +0xc0
    int               m_numRemainingTasks;           // +0xc4
    hkSemaphore       m_taskAvailableSignal;         // +0xc8
    hkSemaphore       m_taskAvailableSignalSpu;      // +0xd0
    bool              m_isWaitingSpu;                // +0xd8
    bool              m_isQueueOpen;                 // +0xd9
    bool              m_signalWhenNoTasksRemaining;  // +0xda
};

hkTaskQueue::hkTaskQueue(int spinCount)
    : m_graphInfos()
    , m_queue()
    , m_queueSpu()
    , m_queueLock(spinCount)
    , m_emptyTask()
    , m_numThreadsWaiting(0)
    , m_numRemainingTasks(0)
    , m_taskAvailableSignal()
    , m_taskAvailableSignalSpu()
    , m_isQueueOpen(true)
    , m_signalWhenNoTasksRemaining(false)
{
    FUN_1417643c0(&m_graphInfos, 8);
}
}   // namespace f4m_141761e10

// @f4 0x141761f40
namespace f4m_141761f40 {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) : m_bool(char(b)) {}

    void operator=(bool b) { m_bool = b ? 1 : 0; }

    char m_bool;
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    hkHandle() {}
    explicit hkHandle(TYPE i) : m_value(i) {}

    TYPE value() const { return m_value; }

    TYPE m_value;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(int(0x80000000)) {}

    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    mutable hkUint32 m_memSizeAndRefCount;
};

class hkCriticalSection
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void enter() { EnterCriticalSection(&m_section); }
    __forceinline void leave() { LeaveCriticalSection(&m_section); }

    CRITICAL_SECTION m_section;
};

class hkSemaphore
{
public:
    void release(int count);

    HANDLE m_semaphore;
};

class hkTask : public hkReferencedObject
{
};

class hkStreamWriter;

class hkOstream : public hkReferencedObject
{
public:
    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(int i);

    hkStreamWriter* m_writer;
};

class hkErrStream : public hkOstream
{
public:
    hkErrStream(void* buf, int bufSize);
    virtual ~hkErrStream();
};

class hkError
{
public:
    static int messageError(int id, const char* description, const char* file, int line);
};

struct hkTaskGraph
{
    struct TaskIdDiscriminant;
    typedef hkHandle<hkUint16, 0xffff, TaskIdDiscriminant> TaskId;

    hkArray<hkTask*, hkContainerHeapAllocator> m_tasks;
};

class hkTaskScheduler
{
public:
    struct TaskInfo;

    enum ExecutionPolicy
    {
    };

    hkTaskScheduler() {}
    ~hkTaskScheduler();

    void init(const hkTaskGraph* taskGraph, ExecutionPolicy executionPolicy);

    hkUint32 finishTask(hkTaskGraph::TaskId taskId);

    hkArray<TaskInfo, hkContainerHeapAllocator> m_taskInfos;
    hkArray<hkTaskGraph::TaskId, hkContainerHeapAllocator> m_children;
    hkArray<hkTaskGraph::TaskId, hkContainerHeapAllocator> m_availableTasks;
    int m_nextTask;
    int m_numAvailableTasks;
    hkUint32 m_numUnfinishedTasks;
};

template<typename T>
struct hkFreeListArrayElement
{
    T m_element;
};

template<typename ELEMENT, typename INDEX, int MINIMUM_GROWTH, typename OPERATIONS>
struct hkFreeListArray
{
    ELEMENT& operator[](INDEX index) { return m_elements[index.value()].m_element; }

    void grow(int growth);

    INDEX allocate()
    {
        if (m_firstFree < 0)
            grow(MINIMUM_GROWTH);
        const int index = m_firstFree;
        ELEMENT& element = (*this)[INDEX(index)];
        m_firstFree = OPERATIONS::getNext(element);
        ::new (static_cast<void*>(&element)) ELEMENT();
        return INDEX(index);
    }

    void release(INDEX index)
    {
        ELEMENT& element = m_elements[index.value()].m_element;
        element.~ELEMENT();
        OPERATIONS::setEmpty(element, m_firstFree);
        m_firstFree = index.value();
    }

    hkArray<hkFreeListArrayElement<ELEMENT>, hkContainerHeapAllocator> m_elements;
    int m_firstFree;
};

template<typename T>
struct hkMinHeapDefaultOperations;

template<typename T, typename Operations = hkMinHeapDefaultOperations<T> >
class hkMinHeap
{
public:
    hkArray<T, hkContainerHeapAllocator> m_contents;
};

class hkTaskQueue : public hkReferencedObject
{
public:
    struct GraphIdDiscriminant;
    typedef hkHandle<hkUint8, 255, GraphIdDiscriminant> GraphId;

    enum LockMode
    {
        DO_NOT_LOCK,
        LOCK
    };

    struct PrioritizedTask
    {
        hkUint32 m_priorityAndTaskId;
        GraphId m_graphId;
        hkUint8 m_reaminingMultiplicity;
    };

    struct GraphInfo
    {
        // Free slots keep the next free index in their first word and are flagged in unk4c.
        struct FreeListArrayOperations
        {
            static int getNext(const GraphInfo& info) { return *reinterpret_cast<const int*>(&info); }

            static void setEmpty(GraphInfo& info, int next)
            {
                *reinterpret_cast<int*>(&info) = next;
                info.unk4c = true;
            }
        };

        GraphInfo() : m_numTasks(0), unk48(3), unk4c(false), unk50(0) {}

        hkTaskScheduler m_scheduler;
        int m_numTasks;
        hkUint8 m_priority;
        int unk48;  // 3 while the graph is not running
        hkBool unk4c;
        int unk50;
    };

    class EmptyTask : public hkTask
    {
    };

    GraphId addGraph(const hkTaskGraph* taskGraph, hkUint8 priority, hkTaskScheduler::ExecutionPolicy executionPolicy);
    void removeGraph(GraphId graphId);
    void finishTask(const PrioritizedTask& finishedTask);

    hkFreeListArray<GraphInfo, GraphId, 8, GraphInfo::FreeListArrayOperations> m_graphInfos;
    hkSemaphore m_graphSignals[8];
    hkMinHeap<PrioritizedTask> m_queue;
    hkMinHeap<PrioritizedTask> m_queueSpu;
    hkCriticalSection m_queueLock;
    EmptyTask m_emptyTask;
    int m_numThreadsWaiting;
    int m_numRemainingTasks;
};

class hkTaskQueueEx : public hkTaskQueue
{
public:
    void addAvailableTasksInGraph(GraphId graphId, LockMode lockMode);
};

// Takes a free graph slot, initialises its scheduler from the graph and queues the graph's first tasks.
// src: PC_PDB_2019 0x141761f40
hkTaskQueue::GraphId hkTaskQueue::addGraph(const hkTaskGraph* taskGraph, hkUint8 priority, hkTaskScheduler::ExecutionPolicy executionPolicy)
{
    m_queueLock.enter();
    const GraphId graphId = m_graphInfos.allocate();
    m_graphInfos[graphId].m_numTasks = taskGraph->m_tasks.getSize();
    m_numRemainingTasks += m_graphInfos[graphId].m_numTasks;
    m_queueLock.leave();

    if (graphId.value() >= 8)
    {
        // HK_ERROR(0x4f36a4b8, "You cannot have more than " << 8 << " task graphs in a task queue at any given time")
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "You cannot have more than " << 8 << " task graphs in a task queue at any given time";
            if (hkError::messageError(0x4f36a4b8, assertBuf, "Thread\x5cTask\x5chkTaskQueue.cpp", 510))
                __debugbreak();
        }
        return GraphId(0xff);
    }

    GraphInfo& graphInfo = m_graphInfos[graphId];
    graphInfo.m_scheduler.init(taskGraph, executionPolicy);
    graphInfo.m_priority = priority;
    static_cast<hkTaskQueueEx*>(this)->addAvailableTasksInGraph(graphId, LOCK);
    return graphId;
}
}   // namespace f4m_141761f40
