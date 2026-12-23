// src/f4staging/f4blk_141ca0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <cstring>
#include "BSTEventSource.h"
#include "BSSpinLock.h"

// @f4 0x141ca20d0
namespace f4m_141ca20d0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// An interlocked operand staged through memory.
struct AtomicValue {
	volatile uint32_t value;

	AtomicValue(uint32_t v) : value(v) {}
};

struct LockWord {
	uint32_t value;

	uint32_t CompareExchange(uint32_t newValue, uint32_t expected)
	{
		AtomicValue exchange(newValue);
		AtomicValue comparand(expected);
		return _InterlockedCompareExchange(reinterpret_cast<long*>(&value), exchange.value, comparand.value);
	}

	bool FUN_141ca20d0(uint32_t& spinCount);
};

// Tries to turn a single holder into the exclusive writer; on failure drops the hold and backs off,
// yielding for the first 10000 attempts and sleeping a millisecond after that.
bool LockWord::FUN_141ca20d0(uint32_t& spinCount)
{
	bool acquired = CompareExchange(0x80000000, 1) == 1;
	if (!acquired) {
		_InterlockedDecrement(reinterpret_cast<long*>(&value));
		if (spinCount < 10000) {
			++spinCount;
			Sleep(0);
		} else {
			Sleep(1);
		}
	} else {
		_mm_mfence();
	}
	return acquired;
}
}   // namespace f4m_141ca20d0

// @f4 0x141ca21a0
namespace f4m_141ca21a0 {
// Returns a null pointer.
void *FUN_141ca21a0()
{
    return 0;
}
}   // namespace f4m_141ca21a0

// @f4 0x141ca21b0
namespace f4m_141ca21b0 {
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* attributes, int manualReset, int initialState, const char* name);

extern const void* DAT_142e2e338[];

struct BSThread {
    const void* const* vtable;  // 0x00
    uint8_t unk08[0x78];

    BSThread() { FUN_141b15980(); }
    BSThread* FUN_141b15980();
};

// src: RTTI (BSTaskThread vtable, base BSThread)
struct BSTaskThread : BSThread {
    void* unk80;                // 0x80
    void* event;                // 0x88
    bool stopRequested;         // 0x90

    BSTaskThread();
};

BSTaskThread::BSTaskThread()
{
    vtable = DAT_142e2e338;
    void** pending = &unk80;
    *pending = 0;
    event = CreateEventA(0, 0, 0, 0);
    bool* stop = &stopRequested;
    *stop = false;
}
}   // namespace f4m_141ca21b0

// @f4 0x141ca2200
namespace f4m_141ca2200 {
void FUN_141b159c0(void* object);

class BSTaskThread
{
public:
    virtual void unknown000();

    ~BSTaskThread()
    {
        CloseHandle(threadHandle);
        FUN_141b159c0(this);
    }

    uint8_t unknown008[0x80];
    HANDLE threadHandle;
};

void FUN_141ca2200(BSTaskThread* object)
{
    object->~BSTaskThread();
}
}   // namespace f4m_141ca2200

// @f4 0x141ca2240
namespace f4m_141ca2240 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* event);

struct Thread_141ca2240 {
    char unk00[0x40];
    unsigned long threadId;  // 40
    char unk44[0x44];
    void* event;             // 88
};

// src: Windows imports (GetCurrentThreadId, SetEvent); wakes the thread unless called from it. Name unknown.
void FUN_141ca2240(Thread_141ca2240* thread)
{
    if (GetCurrentThreadId() != thread->threadId) {
        SetEvent(thread->event);
    }
}
}   // namespace f4m_141ca2240

// @f4 0x141ca2280
namespace f4m_141ca2280 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Back-off for a contended interlocked update: yield first, then sleep.
struct SpinWait
{
    uint32_t count;

    SpinWait() : count(0) {}

    void Wait()
    {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

template <class T>
struct BSTAtomicValue;

template <>
struct BSTAtomicValue<unsigned __int64>
{
    volatile long long value;

    long long CompareSwap(long long desired, long long expected)
    {
        return _InterlockedCompareExchange64(&value, desired, expected);
    }
};

class BSTaskThread
{
public:
    bool Pause();

    char pad00[0x80];                                    // 00 - BSThread
    BSTAtomicValue<unsigned __int64> PauseResumeRequest; // 80
};

// Low dword counts pause requests, high dword counts resumes; both wrap.
inline uint64_t Outstanding(uint32_t pauses, uint32_t resumes)
{
    return pauses > resumes ? (uint64_t)(pauses - resumes) : (uint64_t)pauses - resumes + 0x100000000ULL;
}

// src: PC_PDB_2019 0x141ca2280
bool BSTaskThread::Pause()
{
    SpinWait spin; // Q14: declared before the first read
    long long oldValue = PauseResumeRequest.value;
    uint32_t pauses = (uint32_t)oldValue + 1;
    uint32_t resumes = (uint32_t)((uint64_t)oldValue >> 32);
    long long current = PauseResumeRequest.CompareSwap((oldValue & 0xffffffff00000000ULL) | pauses, oldValue);
    while (current != oldValue) {
        oldValue = current;
        pauses = (uint32_t)oldValue + 1;
        resumes = (uint32_t)((uint64_t)oldValue >> 32);
        spin.Wait();
        current = PauseResumeRequest.CompareSwap((oldValue & 0xffffffff00000000ULL) | pauses, oldValue);
    }
    return Outstanding(pauses, resumes) > 1;
}
}   // namespace f4m_141ca2280

// @f4 0x141ca2380
namespace f4m_141ca2380 {
// src: PC_PDB_2019 0x141ca2380
typedef struct {
    char m_pad00[0x40];
    unsigned int m_ownerThread;      // 0x40
    char m_pad44[0x3c];
    volatile long long m_request;    // 0x80  (PauseResumeRequest) - atomic counter
    HANDLE m_taskEvent;              // 0x88  (TaskEvent)
    char m_pad90[0x30];
    bool Resume();
} BSTaskThread;

typedef struct { unsigned int n; } RetryCount;

bool BSTaskThread::Resume() {
    unsigned __int64 oldValue = (unsigned __int64)m_request;
    RetryCount retries = { 0 };
    unsigned int high = (unsigned int)(oldValue >> 32);
    unsigned int low = (unsigned int)oldValue;
    unsigned int newHigh = high + 1;
    unsigned __int64 desired = ((unsigned __int64)newHigh << 32) | low;
    unsigned __int64 actual = (unsigned __int64)_InterlockedCompareExchange64(&m_request, desired, oldValue);
    if (actual != oldValue) {
        do {
            oldValue = actual;
            high = (unsigned int)(oldValue >> 32);
            low = (unsigned int)oldValue;
            newHigh = high + 1;
            if (retries.n < 10000) { ++retries.n; Sleep(0); } else { Sleep(1); }
            desired = ((unsigned __int64)newHigh << 32) | low;
            actual = (unsigned __int64)_InterlockedCompareExchange64(&m_request, desired, oldValue);
        } while (actual != oldValue);
    }
    bool result = (newHigh == low);
    if (result) {
        if (GetCurrentThreadId() != m_ownerThread)
            SetEvent(m_taskEvent);
    }
    return result;
}
}   // namespace f4m_141ca2380

// @f4 0x141ca2460
namespace f4m_141ca2460 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);

struct Thread_141ca2460 {
    char unk00[0x88];
    void* handle;  // 88
};

// src: Windows import (WaitForSingleObjectEx); waits on the thread handle, not alertable. Name unknown.
unsigned long FUN_141ca2460(const Thread_141ca2460* thread, unsigned long milliseconds)
{
    return WaitForSingleObjectEx(thread->handle, milliseconds, 0);
}
}   // namespace f4m_141ca2460

// @f4 0x141ca2480
namespace f4m_141ca2480 {
class IOTask;
namespace BSTLocklessQueue {
template<class T,unsigned int Count,unsigned int Allocator>class PtrMultiProdCons {
public:
    T* QueueA[Count];
    __declspec(align(128)) volatile unsigned int uiQueueStart;
    __declspec(align(128)) volatile unsigned int uiQueueFetched;
    __declspec(align(128)) volatile unsigned int uiQueueEnd;
    __declspec(align(128)) volatile unsigned int uiQueueAlloced;
    PtrMultiProdCons() {
        memset(QueueA,0,sizeof(QueueA));
        uiQueueStart=0;uiQueueEnd=0;uiQueueFetched=0;uiQueueAlloced=0;
    }
};
}
class BSNonReentrantSpinLock {public:unsigned int uiLock;BSNonReentrantSpinLock():uiLock(0){}};
namespace IOManager {
class ProcessQueue {
public:
    BSTLocklessQueue::PtrMultiProdCons<IOTask,512,1> AddQueue;
    unsigned int IndexQueueA[7][2];
    void* pMemoryRoot;IOTask** TaskA;unsigned int* LinkA;BSNonReentrantSpinLock Lock;
    unsigned int uiTableSize,uiTableAlloc;volatile unsigned int uiCount;
    ProcessQueue();
};
// src: PC_PDB_2019 0x141ca2480
ProcessQueue::ProcessQueue():pMemoryRoot(0),TaskA(0),LinkA(0),uiTableSize(0),uiTableAlloc(0),uiCount(0) {
    for(unsigned int i=0;i<7;++i){IndexQueueA[i][0]=~0u;IndexQueueA[i][1]=~0u;}
}
}
}   // namespace f4m_141ca2480

// @f4 0x141ca25e0
namespace f4m_141ca25e0 {
extern "C" void FUN_141ca2820(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141ca25e0 {
    uint8_t unk00[0x1238];
    void* ptr1238;
};

extern "C" void FUN_141ca25e0(Cls_141ca25e0* self)
{
    FUN_141ca2820(self);
    void* p = self->ptr1238;
    if (p != nullptr) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, false);
    }
}
}   // namespace f4m_141ca25e0

// @f4 0x141ca2640
namespace f4m_141ca2640 {
extern "C" bool FUN_141ca79d0(void* self, void* arg);
extern "C" void FUN_141ca2a40(void* self);

struct RefCounted_141ca2640 {
    uint8_t unk00[0x30];
    volatile long refCount;
};

struct Owner_141ca2640 {
    uint8_t unk00[0x125C];
    volatile long counter;
};

extern "C" void FUN_141ca2640(Owner_141ca2640* self, RefCounted_141ca2640* arg)
{
    _InterlockedIncrement(&arg->refCount);
    _InterlockedIncrement(&self->counter);
    if (!FUN_141ca79d0(self, arg)) {
        do {
            FUN_141ca2a40(self);
        } while (!FUN_141ca79d0(self, arg));
    }
}
}   // namespace f4m_141ca2640

// @f4 0x141ca2690
namespace f4m_141ca2690 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PDB 1.10.155 0x141ca2690 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0) are ours; bytes no member names are
// gaps named by their offset)

// src: PDB 1.10.155 (the class template, from its instance BSTAtomicValue<unsigned int>, the constructor,
// parameter names, members at their offsets, the size, 0x4)
template <class T0>
class BSTAtomicValue
{
public:
    BSTAtomicValue(T0 aValue) : Value(aValue) {}

    T0 Get() const { return Value; }
    unsigned int Increment();
    unsigned int Decrement();
    T0 CAS(T0 auiExpect, T0 auiNew);

    T0 Value;
};

// src: PDB 1.10.155 (the constructor, members at their offsets, the size, 0x4)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

// src: PDB 1.10.155 (enumeration BS_TASK_STATE)
enum BS_TASK_STATE
{
    BS_TASK_STATE_PENDING = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_MOVING = 2,
    BS_TASK_STATE_RUNNING = 3,
    BS_TASK_STATE_FINISHED = 4,
    BS_TASK_STATE_COMPLETED = 5,
    BS_TASK_STATE_CANCELED = 6,
    BS_TASK_STATE_POST_PROCESSING = 7,
    BS_TASK_STATE_FORCE_DWORD = 0x7fffffff
};

// src: PDB 1.10.155 (enumeration IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5
};

// src: PDB 1.10.155 (the destructor, the constructors, the copy assignment, virtual slots 1 to 9 (overload
// groups in descending slot order), parameter names, members at their offsets, static members, the size, 0x40)
class IOTask
{
public:
    IOTask(const IOTask&);
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);
    IOTask& operator=(const IOTask&);

    virtual ~IOTask();
    virtual bool GetDescription(char* apDescription, unsigned int aiSize) const;
    virtual void Run();
    virtual void Finish() = 0;
    virtual void Cancel(BS_TASK_STATE, void*);
    virtual bool Process();
    virtual void PostProcess();
    virtual void Requeue(IO_TASK_PRIORITY aeNewPriority);
    virtual void GenerateKey();
    virtual bool TryCompleteTask();

    void IncRefCount() { _InterlockedIncrement((long*)&iRefCount); }
    void DecRefCount()
    {
        int ires1 = _InterlockedDecrement((long*)&iRefCount);
        if (!ires1) delete this;
    }
    unsigned int GetKey() const { return (unsigned int)iKey; }

    static const int MAX_REF_COUNT;
    static volatile int iTotalIOTaskCount;
    static volatile int iStaticCounter;
    static volatile int iStaticOffset;

    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};

// src: PDB 1.10.155 (the class template, from its instance NiPointer<IOTask>, the destructor, the constructors,
// the copy assignment, members at their offsets, the size, 0x8)
template <class T0>
class NiPointer
{
public:
    NiPointer(const NiPointer<T0>& arPtr) : m_pObject(arPtr.m_pObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer(T0* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    NiPointer<T0>& operator=(T0* apObject)
    {
        T0* pOldPtr = m_pObject;
        if (pOldPtr != apObject)
        {
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldPtr) pOldPtr->DecRefCount();
        }
        return *this;
    }

    NiPointer<T0>& operator=(const NiPointer<T0>& arPtr)
    {
        T0* pOldPtr = m_pObject;
        if (pOldPtr != arPtr.m_pObject)
        {
            if (arPtr.m_pObject) arPtr.m_pObject->IncRefCount();
            m_pObject = arPtr.m_pObject;
            if (pOldPtr) pOldPtr->DecRefCount();
        }
        return *this;
    }

    T0* m_pObject;
};

// src: PDB 1.10.155 (enumeration BSTaskManagerWaitAction)
enum BSTaskManagerWaitAction
{
    BSTM_WA_CANCEL_TASK = 0,
    BSTM_WA_WAIT_TASK = 1,
    BSTM_WA_PAUSE_MANAGER = 2,
    BSTM_WA_RESUME_MANAGER = 3
};

// src: PDB 1.10.155 (struct BSTaskManagerTaskCycleComleteEvent, the size, 0x4 [sic: the PDB's spelling])
struct BSTaskManagerTaskCycleComleteEvent
{
    unsigned int NotifyThread;
};

// src: PDB 1.10.155 (struct IOManagerScheduleAccess, the size, 0x1)
struct IOManagerScheduleAccess
{
    static IOTask* QParent(const IOTask* apNode);
    static IOTask* QLeftChild(const IOTask* apNode);
    static IOTask* QRightChild(const IOTask* apNode);

    static const unsigned __int64 uiBlackBitMaskC;
    static const unsigned __int64 uiMaxKeyValueC;
};

// src: PDB 1.10.155 (class template BSTIntrusiveRBTree<IOTask,unsigned __int64,IOManagerScheduleAccess>, the size, 0x1)
template <class T0, class TA, class TB>
class BSTIntrusiveRBTree : protected TB
{
public:
    struct LeftRight;
    friend class IOManager;

    static void Insert(IOTask*& arpTreeRoot, IOTask* apInsertNode, IOTask*& arpCurrent);
    static void Remove(IOTask* apNode);

private:
    template <class TDirection>
    static IOTask* Iterate(IOTask* apNode);
};

// src: PDB 1.10.155 (class, member, Lock and Unlock with their bodies equal to the game's copies)
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        BSSafeSleep sleeper;
        while (_InterlockedCompareExchange((long*)&uiLock, 1, 0) != 0)
        {
            sleeper.Sleep();
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange((long*)&uiLock, 0);
    }

    unsigned int uiLock;
};

class IOManagerThread;
class IOSystemTask;

// src: PDB 1.10.155 (bases, the destructor, the constructor, the members used, at their offsets, the size, 0x1480,
// gaps named by their offset)
class IOManager : public BSTEventSource<enum BSTaskManagerWaitAction>, public BSTEventSource<BSTaskManagerTaskCycleComleteEvent>
{
public:
    struct DBEntry;

    // src: PDB 1.10.155 (the destructor, the constructor, static members, the members used, at their offsets,
    // the size, 0x1280, gaps named by their offset)
    class ProcessQueue
    {
    public:
        ProcessQueue();
        ~ProcessQueue();

        void Pop(NiPointer<IOTask>& aspTask);

private:
        void ConsumeAdds();

        unsigned int PopIndexQueue(unsigned int auiQueueIndex)
        {
            unsigned int uiIndex = IndexQueueA[auiQueueIndex][0];
            if (uiIndex != 0xffffffff)
            {
                unsigned int uiNext = LinkA[uiIndex];
                if (uiNext == 0xffffffff)
                {
                    IndexQueueA[auiQueueIndex][1] = uiNext;
                }
                IndexQueueA[auiQueueIndex][0] = uiNext;
            }
            return uiIndex;
        }

        void PushIndexQueue(unsigned int auiQueueIndex, unsigned int auiIndex)
        {
            unsigned int uiTail = IndexQueueA[auiQueueIndex][1];
            if (uiTail == 0xffffffff)
            {
                IndexQueueA[auiQueueIndex][0] = auiIndex;
            }
            else
            {
                LinkA[uiTail] = auiIndex;
            }
            IndexQueueA[auiQueueIndex][1] = auiIndex;
            LinkA[auiIndex] = 0xffffffff;
        }

public:

        static const unsigned int uiQueueCapacityC;
        static const unsigned int uiInvalidLinkC;
        static const unsigned int uiIndexQueueCountC;
        static const unsigned int uiAvailQueueIndexC = 6;

        unsigned char unknown000[0x1200];
        unsigned int IndexQueueA[7][2];
        void* pMemoryRoot;
        IOTask** TaskA;
        unsigned int* LinkA;
        BSNonReentrantSpinLock Lock;
        unsigned int uiTableSize;
        unsigned int uiTableAlloc;
        volatile unsigned int uiCount;
        unsigned char unknown1260[0x20];
    };

    IOManager();

    virtual ~IOManager();

    void GetFirstGreaterEqual(NiPointer<IOTask>& arspTask, unsigned __int64 aiKey);
    unsigned __int64 GetBestTask(NiPointer<IOTask>& arspTask, unsigned __int64 aMinKey);
    unsigned __int64 GetMaxKeyValue() const;
    bool ScheduleTask(IOTask* apTask);

private:
    bool UnscheduleTask(IOTask* apTask);

public:

    unsigned char unknown0b8[0x48];
    IOManager::ProcessQueue PostProcessQueue;
    unsigned char unknown1380[0x40];
    IOManagerThread* pThread;
    volatile int* pBucketCounts;
    IOTask* pSchedRoot;
    IOTask* pSchedLowest;
    IOSystemTask* pSystemTasks;
    unsigned char unknown13e8[0x38];
    unsigned int iIOManagerThreadID;
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    const unsigned int uiNumTaskBuckets;
    volatile unsigned int uiBucketCountTotal;
    volatile unsigned int uiQueuedCount;
    BSTAtomicValue<unsigned int> Ctrl;
    bool bTasksPaused;
    unsigned char unknown1439[0x47];
};




// src: PDB 1.10.155 0x141ca2690
void IOManager::ProcessQueue::Pop(NiPointer<IOTask>& aspTask)
{
    IOTask* pTask = 0;
    ConsumeAdds();
    for (unsigned int uiQueue = 0; uiQueue < 6 && !pTask; ++uiQueue)
    {
        BSAutoLock<BSNonReentrantSpinLock> autoLock(Lock);
        unsigned int uiIndex = PopIndexQueue(uiQueue);
        if (uiIndex != 0xffffffff)
        {
            PushIndexQueue(uiAvailQueueIndexC, uiIndex);
            pTask = TaskA[uiIndex];
            TaskA[uiIndex] = 0;
        }
    }
    if (pTask)
    {
        aspTask = pTask;
        pTask->DecRefCount();
        _InterlockedDecrement((long*)&uiCount);
    }
    else
    {
        aspTask = 0;
    }
}
}   // namespace f4m_141ca2690

// @f4 0x141ca2f60
namespace f4m_141ca2f60 {
class IOManager;
class MemoryManager;
void FUN_141ca2f60(uint8_t *self);
class IOManager {
public:
    class ProcessQueue;
    class ProcessQueue {
    public:
        void RemoveAll();
    };
public:
    void Shutdown();
};
class MemoryManager {
    friend void FUN_141ca2f60(uint8_t *self);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_142e2e350;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern int DAT_145fff084;

void FUN_141b10fc0(uint8_t *);
void FUN_141b111f0(uint8_t *);
void FUN_141b11250(uint8_t *);

void FUN_141ca5fc0(uint8_t *);
void FUN_141ca6060(uint8_t *);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(uint8_t *);

void FUN_141ca2f60(uint8_t *self)
{
    uint64_t *v1;
    struct { uint8_t *v; } w_v2;

    *(uint8_t ***)self = (uint8_t **)(&DAT_142e2e350);
    if (DAT_145fff084 == 0) {
        ((IOManager *)(self))->Shutdown();
    }
    v1 = *(uint64_t **)(self + 0x13c0);
    if (v1 != (uint64_t *)0x0) {
        (*(void (**)(uint64_t *, uint64_t))*v1)(v1,1);
    }
    w_v2.v = *(uint8_t **)(self + 0x13c8);
    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(w_v2.v), false);
    DeleteCriticalSection((uint8_t *)(self + 0x1398));
    if (*(int64_t *)(self + 0x1380) != 0) {
        FUN_141b111f0((uint8_t *)(self + 0x1380));
        *(uint32_t *)(self + 0x1390) = 0;
    }
    FUN_141b10fc0((uint8_t *)(self + 0x1390));
    FUN_141b11250((uint8_t *)(self + 0x1380));
    ((IOManager::ProcessQueue *)((uint8_t *)(self + 0x100)))->RemoveAll();
    w_v2.v = *(uint8_t **)(self + 0x1338);
    if (w_v2.v != (uint8_t *)0x0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(w_v2.v), false);
    }
    FUN_141ca5fc0 ((uint8_t *)(self + 0x60));
    FUN_141ca6060((uint8_t *)(self + 8));
    return;
}
}   // namespace f4m_141ca2f60
