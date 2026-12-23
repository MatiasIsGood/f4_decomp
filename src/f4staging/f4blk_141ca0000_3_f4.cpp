// src/f4staging/f4blk_141ca0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <windows.h>
#include "BSTEventSource.h"
#include <emmintrin.h>
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "BSNonReentrantSpinLock.h"
#include "Setting.h"

// @f4 0x141ca3080
namespace f4m_141ca3080 {
// src: PC_PDB_2019 0x141ca3080

struct BSCriticalSection {
    void Lock() throw() { EnterCriticalSection(&cs); }
    void Unlock() throw() { LeaveCriticalSection(&cs); }

    CRITICAL_SECTION cs;
};

class BSThread {
public:
    void Close() throw();

    uint8_t pad00[0x40];
    uint32_t uiThreadID;
};

class BSTaskThread : public BSThread {
public:
    bool Resume() throw();

    uint8_t pad44[0x44];
    HANDLE hEvent;
    bool bShutdownRequested;
    uint8_t pad91[0x37];
    volatile bool bShutdownComplete;
};

class IOManagerThread : public BSTaskThread {
};

class IOSystemTask {
public:
    virtual ~IOSystemTask() throw();

    volatile long uiRefCount;
    uint32_t pad0C;
    IOSystemTask* pPrev;
    IOSystemTask* pNext;
};

extern uint32_t DAT_145fff084;

class IOManager {
public:
    void Shutdown();

    uint8_t pad00[0x1398];
    BSCriticalSection SystemTaskProt;
    IOManagerThread* pThread;
    uint8_t pad13C8[0x18];
    IOSystemTask* pSystemTasks;
};

void IOManager::Shutdown() {
    pThread->bShutdownRequested = true;
    pThread->Resume();

    IOManagerThread* thread = pThread;
    if (GetCurrentThreadId() != thread->uiThreadID) {
        SetEvent(thread->hEvent);
    }

    IOManagerThread* waitThread = pThread;
    uint32_t spinCount = 0;
    while (!waitThread->bShutdownComplete) {
        if (spinCount < 10000) {
            ++spinCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    pThread->Close();
    DAT_145fff084 = 1;

    BSAutoLock<BSCriticalSection> outerLock(SystemTaskProt);
    while (pSystemTasks) {
        IOSystemTask* task = pSystemTasks;
        BSAutoLock<BSCriticalSection> innerLock(SystemTaskProt);
        pSystemTasks = 0;
        task->pNext = 0;
        task->pPrev = 0;
        if (_InterlockedDecrement(&task->uiRefCount) == 0) {
            delete task;
        }
    }
}
}   // namespace f4m_141ca3080

// @f4 0x141ca3420
namespace f4m_141ca3420 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

enum BS_TASK_STATE {};
enum BSTaskManagerWaitAction : int {};
class IOManager;
class IOTask {
public:
  virtual ~IOTask();
  virtual bool GetDescription(char *apDescription, unsigned int aiSize) const;
  virtual bool Process();
  virtual void Reserved3();
  virtual void Cancel(BS_TASK_STATE aeState, void *apTaskOwner);
  unsigned __int64 iKey;
  IOTask *pLeft, *pRight, **ppRoot;
  unsigned __int64 uiParentAndBlack;
  volatile long iRefCount;
  BS_TASK_STATE eState;
  void DecRef() {
    unsigned count = _InterlockedDecrement(&iRefCount);
    if (count == 0)
      delete this;
  }
};
struct TaskPtr {
  IOTask *ptr;
  TaskPtr(IOTask *task) : ptr(task) {
    if (task)
      _InterlockedIncrement(&task->iRefCount);
  }
  ~TaskPtr() {
    if (ptr)
      ptr->DecRef();
  }
};

struct SpinWait {
  unsigned count;
  SpinWait() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};

extern bool DAT_145fff080;
extern void FUN_141ca6d30(void *self, const void *arEvent);
extern bool FUN_141ca4880(IOManager *self, IOTask *apTask);

class IOManager {
public:
  char managerHeader[8];
  char eventSource[0x13c0];
  volatile long *pBucketCounts;
  char scheduleState[0x5c];
  volatile long uiBucketCountTotal;
  volatile long uiQueuedCount;
  void CancelTask(IOTask *apTask, void *apTaskOwner);
  bool UnscheduleTask(IOTask *apTask) { return FUN_141ca4880(this, apTask); }
};

// src: PC_PDB_2019 0x141ca3420
void IOManager::CancelTask(IOTask *apTask, void *apTaskOwner) {
  TaskPtr spTask(apTask);
  SpinWait spin;
  DAT_145fff080 = false;
  for (;;) {
    BS_TASK_STATE state = apTask->eState;
    switch (state) {
    case 0:
      if (_InterlockedCompareExchange(reinterpret_cast<long *>(&apTask->eState), 6, state) != state)
        continue;
      apTask->Cancel(state, apTaskOwner);
      break;
    case 1:
      if (_InterlockedCompareExchange(reinterpret_cast<long *>(&apTask->eState), 6, state) != state)
        continue;
      if (UnscheduleTask(apTask)) {
        unsigned bucket = (unsigned)(apTask->iKey >> 56) * 5 + (unsigned char)(apTask->iKey >> 48);
        _InterlockedDecrement(&pBucketCounts[bucket]);
        _InterlockedDecrement(&uiBucketCountTotal);
        _InterlockedDecrement(&uiQueuedCount);
      }
      apTask->Cancel(state, apTaskOwner);
      break;
    case 2:
    case 3:
    case 4: {
      BSTaskManagerWaitAction action = static_cast<BSTaskManagerWaitAction>(0);
      FUN_141ca6d30(eventSource, &action);
      spin.wait();
      continue;
    }
    case 5:
      if (_InterlockedCompareExchange(reinterpret_cast<long *>(&apTask->eState), 6, state) != state)
        continue;
      apTask->Cancel(state, apTaskOwner);
      break;
    case 6:
    case 7:
      return;
    }
    break;
  }
}
}   // namespace f4m_141ca3420

// @f4 0x141ca35a0
namespace f4m_141ca35a0 {
// src: reasoned name (what a waiting task manager asks its listeners to do; 0 = keep waiting)
enum BSTaskManagerWaitAction
{
    BS_TASK_MANAGER_WAIT_ACTION_NONE = 0
};

struct BSTaskManagerTaskCycleComleteEvent;

// src: reasoned name (the task states the cancel switch tells apart)
enum BS_TASK_STATE
{
    BS_TASK_STATE_PENDING = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_ACTIVE = 2,
    BS_TASK_STATE_POSTPROCESSING = 3,
    BS_TASK_STATE_COMPLETED = 4,
    BS_TASK_STATE_MOVED = 5,
    BS_TASK_STATE_CANCELED = 6,
    BS_TASK_STATE_FAILED = 7
};

// src: PC_PDB_2019 (BSTEventSource<enum BSTaskManagerWaitAction>; the shared BSTEventSource.h layout, plus the
// Notify member the shared header does not declare)
template<>
class BSTEventSource<BSTaskManagerWaitAction>
{
public:
    void Notify(const BSTaskManagerWaitAction& arEvent);

    BSSpinLock mLock;   // 0x0
    BSTArray<BSTEventSink<BSTaskManagerWaitAction> *,BSTArrayHeapAllocator> pSinksA;   // 0x8
    BSTArray<BSTEventSink<BSTaskManagerWaitAction> *,BSTArrayHeapAllocator> pPendingRegistersA;   // 0x20
    BSTArray<BSTEventSink<BSTaskManagerWaitAction> *,BSTArrayHeapAllocator> pPendingUnregistersA;   // 0x38
    unsigned char cNotifying;   // 0x50
};

// src: PC_PDB_2019 (IOTask, 0x40)
class IOTask
{
public:
    virtual ~IOTask();                                                    // 0x00
    virtual void FUN_141ca4c50();                                         // 0x08
    virtual void FUN_141ca4c80();                                         // 0x10
    virtual void DoTask() = 0;                                            // 0x18 (pure in IOTask)
    virtual void Cancel(BS_TASK_STATE aeState, void* apOwner);            // 0x20 src: reasoned name (0x141ca4c90)

    void IncRefCount() { _InterlockedIncrement((long*)&iRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement((long*)&iRefCount) == 0)
            delete this;
    }

    // src: reasoned name (state change only from the expected state)
    bool TrySetState(BS_TASK_STATE aeFrom, BS_TASK_STATE aeTo)
    {
        return _InterlockedCompareExchange((long*)&eState, aeTo, aeFrom) == aeFrom;
    }

    // src: reasoned name (the key's top byte is the priority, the next byte the bucket within it)
    unsigned int GetPriority() const { return static_cast<unsigned int>(iKey >> 56); }
    unsigned char GetSubPriority() const { return static_cast<unsigned char>(iKey >> 48); }

    unsigned __int64 iKey;            // 0x08
    IOTask* pLeft;                    // 0x10
    IOTask* pRight;                   // 0x18
    IOTask** ppRoot;                  // 0x20
    unsigned __int64 uiParentAndBlack;  // 0x28
    volatile int iRefCount;           // 0x30
    BS_TASK_STATE eState;             // 0x34
    const bool bPausable;             // 0x38
};

// src: reasoned name (NiPointer<IOTask>, as the map's IOManager::ProcessQueue::Pop names it)
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }

protected:
    T* m_pObject;
};

// src: PC_PDB_2019 (IOManager, 0x1480; only the fields read here are spelled out)
class IOManager : public BSTEventSource<BSTaskManagerWaitAction>
{
public:
    virtual ~IOManager();

    bool TryCancelTask(IOTask* apTask, void* apTaskOwner);

private:
    bool UnscheduleTask(IOTask* apTask);

    char cUnk060[0x13c8 - 0x60];      // 0x60 the second event source, the queues, the resource archives
    volatile int* pBucketCounts;      // 0x13c8
    char cUnk13d0[0x142c - 0x13d0];   // 0x13d0
    volatile unsigned int uiBucketCountTotal;   // 0x142c
    volatile unsigned int uiQueuedCount;        // 0x1430
};

// src: PC_PDB_2019 0x141ca35a0
bool IOManager::TryCancelTask(IOTask* apTask, void* apTaskOwner)
{
    bool bResult = false;
    bool bDone = false;
    while (!bDone)
    {
        switch (apTask->eState)
        {
        case BS_TASK_STATE_PENDING:
            if (apTask->TrySetState(BS_TASK_STATE_PENDING, BS_TASK_STATE_CANCELED))
            {
                apTask->Cancel(BS_TASK_STATE_PENDING, apTaskOwner);
                bResult = true;
                bDone = true;
            }
            break;
        case BS_TASK_STATE_QUEUED:
            if (apTask->TrySetState(BS_TASK_STATE_QUEUED, BS_TASK_STATE_CANCELED))
            {
                {   // Q14: the reference is held in its own scope; the result is set after it is released
                    NiPointer<IOTask> spTask(apTask);
                    if (UnscheduleTask(apTask))
                    {
                        _InterlockedDecrement((long*)&pBucketCounts[apTask->GetPriority() * 5 + apTask->GetSubPriority()]);
                        _InterlockedDecrement((long*)&uiBucketCountTotal);
                        _InterlockedDecrement((long*)&uiQueuedCount);
                    }
                    apTask->Cancel(BS_TASK_STATE_QUEUED, apTaskOwner);
                }
                bResult = true;
                bDone = true;
            }
            break;
        case BS_TASK_STATE_ACTIVE:
            {
                BSTaskManagerWaitAction eAction = BS_TASK_MANAGER_WAIT_ACTION_NONE;
                BSTEventSource<BSTaskManagerWaitAction>::Notify(eAction);
                Sleep(0);
            }
            break;
        case BS_TASK_STATE_MOVED:
            if (apTask->TrySetState(BS_TASK_STATE_MOVED, BS_TASK_STATE_CANCELED))
            {
                apTask->Cancel(BS_TASK_STATE_MOVED, apTaskOwner);
                bResult = true;
                bDone = true;
            }
            break;
        case BS_TASK_STATE_POSTPROCESSING:
        case BS_TASK_STATE_COMPLETED:
        case BS_TASK_STATE_FAILED:
            bResult = false;
            bDone = true;
            break;
        case BS_TASK_STATE_CANCELED:   // Q14: listed after the finished states (this case order gives the game's block layout)
            bResult = true;
            bDone = true;
            break;
        default:
            bDone = true;
            break;
        }
    }
    return bResult;
}
}   // namespace f4m_141ca35a0

// @f4 0x141ca37d0
namespace f4m_141ca37d0 {
// src: PC_PDB_2019 0x141ca37d0

enum MEM_CONTEXT
{
    MC_FILE_DBOVERHEAD = 14
};

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(DAT_146a8c9c0);
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

class BSPrecisionTimer
{
public:
    static __int64 GetTimer();
};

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

enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7
};

class IOTask
{
public:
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

    unsigned int IncRefCount() { return _InterlockedIncrement(&iRefCount); }
    unsigned int DecRefCount()
    {
        unsigned int uiCount = _InterlockedDecrement(&iRefCount);
        if (!uiCount)
            delete this;
        return uiCount;
    }
    BS_TASK_STATE GetState() const { return eState; }
    bool GetTaskCanceled() const { return eState == BS_TASK_STATE_CANCELED; }
    bool SwitchState(BS_TASK_STATE aCurrentState, BS_TASK_STATE aNewState)
    {
        return _InterlockedCompareExchange((long*)&eState, (long)aNewState, (long)aCurrentState) == (long)aCurrentState;
    }

    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile long iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            T* pOld = m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

enum BSTaskManagerWaitAction
{
    BSTM_WA_CANCEL_TASK = 0,
    BSTM_WA_WAIT_TASK = 1,
    BSTM_WA_PAUSE_MANAGER = 2,
    BSTM_WA_RESUME_MANAGER = 3
};

struct BSTaskManagerTaskCycleComleteEvent
{
    unsigned int NotifyThread;
};

class IOManagerThread;
class IOSystemTask;
typedef CRITICAL_SECTION BSCriticalSection;

class IOManager
    : public BSTEventSource<enum BSTaskManagerWaitAction>
    , public BSTEventSource<BSTaskManagerTaskCycleComleteEvent>
{
public:
    struct DBEntry;

    class __declspec(align(128)) ProcessQueue
    {
    public:
        void Pop(NiPointer<IOTask>& aspTask);
    private:
        void ConsumeAdds();
    public:
        IOTask* pRingBuffer[512];
        __declspec(align(128)) unsigned int uiStart;
        __declspec(align(128)) unsigned int uiEnd;
        __declspec(align(128)) unsigned int uiAlloc;
        __declspec(align(128)) unsigned int uiCommit;
        __declspec(align(128)) unsigned int IndexQueueA[7][2];
        void* pMemoryRoot;
        IOTask** TaskA;
        unsigned int* LinkA;
        BSNonReentrantSpinLock Lock;
        unsigned int uiTableSize;
        unsigned int uiTableAlloc;
        unsigned int uiCount;
    };

    virtual ~IOManager();
    bool UpdateQueue();

    ProcessQueue PostProcessQueue;
    BSTArray<DBEntry, BSTArrayHeapAllocator> ResourceDBA;
    BSCriticalSection SystemTaskProt;
    IOManagerThread* pThread;
    volatile int* pBucketCounts;
    IOTask* pSchedRoot;
    IOTask* pSchedLowest;
    IOSystemTask* pSystemTasks;
    unsigned int (*pGetExternalCountCallback)(void);
    void (*pUpdateQueueCallback)(void);
    bool (*pUpdateSecondaryQueueCallback)(void);
    void (*pLoadQueuedPriorityCallback)(float);
    void (*pLoadQueuedPriorityStartedCallback)(void);
    void (*pPauseCallback)(void);
    void (*pResumeCallback)(void);
    unsigned int iIOManagerThreadID;
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    const unsigned int uiNumTaskBuckets;
    volatile unsigned int uiBucketCountTotal;
    volatile unsigned int uiQueuedCount;
    volatile long Ctrl;
    bool bTasksPaused;
};

// @f4-second-body 0x141ca2690
void IOManager::ProcessQueue::Pop(NiPointer<IOTask>& aspTask)
{
    IOTask* pTask = 0;
    ConsumeAdds();
    for (unsigned int uiQueue = 0; uiQueue < 6 && !pTask; ++uiQueue)
    {
        BSNonReentrantSpinLock* pLock = &Lock;
        unsigned int uiSpin = 0;
        while (_InterlockedCompareExchange((long*)&pLock->uiLock, 1, 0) != 0)
        {
            if (uiSpin < 10000)
            {
                ++uiSpin;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();

        unsigned int uiIndex = IndexQueueA[uiQueue][0];
        if (uiIndex != 0xffffffff)
        {
            unsigned int uiNext = LinkA[uiIndex];
            if (uiNext == 0xffffffff)
                IndexQueueA[uiQueue][1] = uiNext;
            IndexQueueA[uiQueue][0] = uiNext;

            unsigned int uiTail = IndexQueueA[6][1];
            if (uiTail == 0xffffffff)
                IndexQueueA[6][0] = uiIndex;
            else
                LinkA[uiTail] = uiIndex;
            IndexQueueA[6][1] = uiIndex;
            LinkA[uiIndex] = 0xffffffff;

            pTask = TaskA[uiIndex];
            TaskA[uiIndex] = 0;
        }

        if (pLock)
        {
            _mm_mfence();
            _InterlockedExchange((long*)&pLock->uiLock, 0);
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

extern SettingT<INISettingCollection> iPostProcessMilliseconds;
extern SettingT<INISettingCollection> iPostProcessMillisecondsLoadingQueuedPriority;
extern volatile long DAT_145fff09c;
extern float DAT_143845850;

// src: PC_PDB_2019 0x141ca37d0
bool IOManager::UpdateQueue()
{
    AutoMemContext memContext(MC_FILE_DBOVERHEAD, false, __FILE__, __LINE__);
    bool bResult = true;
    if (_InterlockedCompareExchange(&DAT_145fff09c, 1, 0) == 0)
    {
        unsigned int uiTime = (eLoadingQueuedPriority == IO_TASK_PRIORITY_COUNT)
            ? iPostProcessMilliseconds.uValue.u
            : iPostProcessMillisecondsLoadingQueuedPriority.uValue.u;
        __int64 iStartTime = BSPrecisionTimer::GetTimer();
        __int64 iTimeout = (__int64)(uiTime * DAT_143845850);
        if (pUpdateSecondaryQueueCallback)
        {
            bResult = pUpdateSecondaryQueueCallback();
        }

        NiPointer<IOTask> sptask;
        PostProcessQueue.Pop(sptask);
        while (sptask)
        {
            BS_TASK_STATE eState = sptask->GetState();
            if (eState != BS_TASK_STATE_CANCELED && sptask->SwitchState(eState, BS_TASK_STATE_POST_PROCESSING))
            {
                sptask->PostProcess();
                sptask->SwitchState(BS_TASK_STATE_POST_PROCESSING, BS_TASK_STATE_COMPLETED);
            }
            else
            {
                sptask = 0;
            }
            if (pUpdateQueueCallback)
            {
                pUpdateQueueCallback();
            }
            if (BSPrecisionTimer::GetTimer() - iStartTime > iTimeout)
            {
                sptask = 0;
            }
            else
            {
                PostProcessQueue.Pop(sptask);
            }
        }

        DAT_145fff09c = 0;
    }
    return bResult;
}
}   // namespace f4m_141ca37d0

// @f4 0x141ca3d20
namespace f4m_141ca3d20 {
enum IO_TASK_PRIORITY : int { IO_PRIORITY_DEFAULT = 0 };
class IOTask {
public:
    virtual ~IOTask();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void Reserved5();
    virtual void Reserved6();
    virtual void SetPriority(IO_TASK_PRIORITY priority);
    unsigned __int64 iKey;
    IOTask *pLeft, *pRight, **ppRoot;
    unsigned __int64 uiParentAndBlack;
    long iRefCount;
    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount() {
        const unsigned newRefCount = _InterlockedDecrement(&iRefCount);
        if (newRefCount == 0)
            delete this;
    }
};
template<class T> class NiPointer {
public:
    T *ptr;
    NiPointer() : ptr(0) {}
    NiPointer(const NiPointer &other) {
        if (other.ptr) other.ptr->IncRefCount();
        ptr = other.ptr;
    }
    ~NiPointer() {
        if (ptr) ptr->DecRefCount();
    }
};
class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() {}
};

template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
    T* current;
    explicit BSTArrayIterator(T* p) : current(p) {}
    T& operator*() const { return *current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
};

template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    typedef BSTArrayIterator<T> Iterator;
    Iterator begin() {
        T* first = 0;
        if (size) first = static_cast<T*>(data);
        return Iterator(first);
    }
    Iterator end() { return Iterator(!size ? 0 : static_cast<T*>(data) + size); }
};


typedef NiPointer<IOTask> TaskPtr;
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
class IOManager;
class BSTaskThread;
extern bool DAT_145fff080;
extern void FUN_141ca6d30(void *self, void * arEvent);
extern bool FUN_141ca2280(BSTaskThread *self);
extern void FUN_141b6d340(void *self, unsigned int auiFrom, unsigned int auiTo);
extern bool FUN_141ca2380(BSTaskThread *self);
class IOManager {
public:
    struct DBEntry { void *pDB; char resourceState[0x10]; };
    char managerHeader[8];
    char eventSource[0x1378];
    BSTArray<DBEntry> ResourceDBA;
    char SystemTaskProt[0x28];
    BSTaskThread *pThread;
    char bucketState[8];
    IOTask *pSchedRoot;
    char scheduleState[0x38];
    void (*pPauseCallback)();
    void (*pResumeCallback)();
    char queueState[0x14];
    volatile long Ctrl;
    bool bTasksPaused;
    void GetFirstGreaterEqual(TaskPtr &out, unsigned __int64 key) {
        long prior = Ctrl;
        unsigned retries = 0;
        for (;;) {
            long expected = prior & 0x7fffffff;
            prior = _InterlockedCompareExchange(&Ctrl, expected + 1, expected);
            if (prior == expected) break;
            if (retries < 10000) { ++retries; Sleep(0); } else Sleep(1);
        }
        IOTask *best = 0;
        unsigned __int64 bestKey = 0x07ffffffffffffffULL;
        for (IOTask *node = pSchedRoot; node && bestKey != key;) {
            if (node->iKey >= key && node->iKey < bestKey) {
                bestKey = node->iKey;
                best = node;
            }
            if (key < node->iKey)
                node = node->pLeft;
            else if (key > node->iKey)
                node = node->pRight;
        }
        IOTask *old = out.ptr;
        if (old != best) {
            if (best) _InterlockedIncrement(&best->iRefCount);
            out.ptr = best;
            if (old) old->DecRefCount();
        }
        _InterlockedDecrement(&Ctrl);
    }
    void RequeuePrioritiesToNewPriority(IO_TASK_PRIORITY aeOldPriority, IO_TASK_PRIORITY aeNewPriority);
};

// src: PC_PDB_2019 0x141ca3d20
void IOManager::RequeuePrioritiesToNewPriority(IO_TASK_PRIORITY aeOldPriority, IO_TASK_PRIORITY aeNewPriority) {
    if (aeOldPriority <= aeNewPriority)
        return;
    int pause = 2;
    FUN_141ca6d30(eventSource, &pause);
    DAT_145fff080 = false;
    if (!FUN_141ca2280(pThread)) {
        if (pPauseCallback)
            pPauseCallback();
        bTasksPaused = true;
    }
    unsigned __int64 key = static_cast<unsigned __int64>(aeNewPriority + 1) << 56;
    TaskPtr sptask;
    GetFirstGreaterEqual(sptask, key);
    while (sptask.ptr && static_cast<int>(sptask.ptr->iKey >> 56) <= aeOldPriority) {
        sptask.ptr->SetPriority(aeNewPriority);
        TaskPtr previous = sptask;
        GetFirstGreaterEqual(sptask, key);
        if (sptask.ptr == previous.ptr) {
            key = sptask.ptr->iKey + 1;
            GetFirstGreaterEqual(sptask, key);
        }
    }
    for (DBEntry &entry : ResourceDBA)
        FUN_141b6d340(entry.pDB, aeOldPriority, aeNewPriority);
    if (FUN_141ca2380(pThread)) {
        if (pResumeCallback)
            pResumeCallback();
        bTasksPaused = false;
    }
    int resume = 3;
    FUN_141ca6d30(eventSource, &resume);
}
}   // namespace f4m_141ca3d20

// @f4 0x141ca3f10
namespace f4m_141ca3f10 {
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_0,
    IO_TASK_PRIORITY_1,
    IO_TASK_PRIORITY_2,
    IO_TASK_PRIORITY_3,
    IO_TASK_PRIORITY_4,
    IO_TASK_PRIORITY_5,
    IO_TASK_PRIORITY_6
};

enum BSTaskManagerWaitAction
{
    kWaitAction_0,
    kWaitAction_1,
    kWaitAction_2,
    kWaitAction_3,
    kWaitAction_4,
    kWaitAction_5
};

struct BSTaskManagerTaskCycleComleteEvent;
class IOManager;
class IOManagerThread;
class IOSystemTask;

// A task of the IO manager: an intrusive RB-tree node of the schedule tree (key at 0x08, left at 0x10, right at 0x18,
// root back-pointer at 0x20, tagged parent link at 0x28 where bit 0 is color) and intrusive reference count at 0x30.
class IOTask
{
public:
    virtual ~IOTask();   // slot 0: scalar deleting destructor

    unsigned int IncRefCount() { return _InterlockedIncrement(&iRefCount); }
    unsigned int DecRefCount()
    {
        unsigned int uiCount = _InterlockedDecrement(&iRefCount);
        if (!uiCount)
            delete this;
        return uiCount;
    }

    unsigned __int64 iKey;             // 0x08
    IOTask* pLeft;                     // 0x10
    IOTask* pRight;                    // 0x18
    IOTask** ppRoot;                   // 0x20
    unsigned __int64 uiParentAndBlack; // 0x28
    volatile long iRefCount;           // 0x30
    int eState;                        // 0x34
    const bool bPausable;              // 0x38
};

// The engine's intrusive smart pointer over types providing IncRefCount / DecRefCount.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            T* pOld = m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;   // 0x0
};

typedef CRITICAL_SECTION BSCriticalSection;

// src: PC_PDB_2019 (class IOManager, size 5248)
class IOManager
    : public BSTEventSource<BSTaskManagerWaitAction>
    , public BSTEventSource<BSTaskManagerTaskCycleComleteEvent>
{
public:
    struct DBEntry;

    // 128-byte aligned post-process queue (0x1280 bytes at IOManager+0x100): lockless queue + priority buckets.
    class __declspec(align(128)) ProcessQueue
    {
    public:
        void RemoveAll();   // 0x141ca2820

        IOTask* pRingBuffer[512];                        // 0x0000
        __declspec(align(128)) unsigned int uiStart;     // 0x1000
        __declspec(align(128)) unsigned int uiEnd;       // 0x1080
        __declspec(align(128)) unsigned int uiAlloc;     // 0x1100
        __declspec(align(128)) unsigned int uiCommit;    // 0x1180
        __declspec(align(128)) unsigned __int64 priorityHeads[6]; // 0x1200
        unsigned __int64 freeHead;                       // 0x1230
        void* unk1238;                                   // 0x1238
        NiPointer<IOTask>* pTaskStorage;                 // 0x1240
        int* pNextIndex;                                 // 0x1248
        BSNonReentrantSpinLock queueLock;                // 0x1250
        unsigned int unk1254;                            // 0x1254
        unsigned int unk1258;                            // 0x1258
        unsigned int uiCount;                            // 0x125C
    };

    virtual ~IOManager();   // slot 0
    void CancelTask(IOTask* task, void* arg);   // 0x141ca3420
    void CancelAllTasks();                      // 0x141ca3f10

    ProcessQueue PostProcessQueue;                                  // 0x0100 (256)
    BSTArray<DBEntry, BSTArrayHeapAllocator> ResourceDBA;           // 0x1380 (4992)
    BSCriticalSection SystemTaskProt;                               // 0x1398 (5016)
    IOManagerThread* pThread;                                       // 0x13C0 (5056)
    volatile int* pBucketCounts;                                    // 0x13C8 (5064)
    IOTask* pSchedRoot;                                             // 0x13D0 (5072)
    IOTask* pSchedLowest;                                           // 0x13D8 (5080)
    IOSystemTask* pSystemTasks;                                     // 0x13E0 (5088)
    void* pGetExternalCountCallback;                                // 0x13E8 (5096)
    void* pUpdateQueueCallback;                                     // 0x13F0 (5104)
    void* pUpdateSecondaryQueueCallback;                            // 0x13F8 (5112)
    void* pLoadQueuedPriorityCallback;                              // 0x1400 (5120)
    void* pLoadQueuedPriorityStartedCallback;                       // 0x1408 (5128)
    void* pPauseCallback;                                           // 0x1410 (5136)
    void* pResumeCallback;                                          // 0x1418 (5144)
    unsigned int iIOManagerThreadID;                                // 0x1420 (5152)
    IO_TASK_PRIORITY eLoadingQueuedPriority;                        // 0x1424 (5156)
    const unsigned int uiNumTaskBuckets;                            // 0x1428 (5160)
    volatile unsigned int uiBucketCountTotal;                       // 0x142C (5164)
    volatile unsigned int uiQueuedCount;                            // 0x1430 (5168)
    volatile long Ctrl;                                             // 0x1434 (5172; BSTAtomicValue<unsigned int>)
    bool bTasksPaused;                                              // 0x1438 (5176)
};

// @f4-second-body 0x141ca4f30
// The get-next-task lambda of CancelAllTasks: captures this, locks Ctrl for read, advances to the next scheduled task.
class lambda_15ebfcc2adbc6197d977024eab38e4a6
{
public:
    void operator()(NiPointer<IOTask>& spcurr) const   // 0x141ca4f30
    {
        long value = m_pManager->Ctrl;
        unsigned int spin = 0;
        long actual;
        long expected;
        do
        {
            expected = value & 0x7fffffff;
            actual = _InterlockedCompareExchange(&m_pManager->Ctrl, expected + 1, expected);
            value = actual;
            if (actual != expected)
            {
                if (spin < 10000)
                {
                    ++spin;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
            }
        } while (actual != expected);

        IOTask* pLowest = m_pManager->pSchedLowest;
        IOTask* pOld = spcurr;
        if (pOld == pLowest)
        {
            IOTask* nextTask = nullptr;
            IOTask* node = pOld;
            if (node)
            {
                if (node->pRight)
                {
                    nextTask = node->pRight;
                    while (nextTask->pLeft)
                        nextTask = nextTask->pLeft;
                }
                else
                {
                    IOTask* parent = reinterpret_cast<IOTask*>(node->uiParentAndBlack & ~1ull);
                    while (parent && !nextTask)
                    {
                        if (parent->pLeft == node)
                        {
                            nextTask = parent;
                        }
                        else
                        {
                            node = parent;
                            parent = reinterpret_cast<IOTask*>(parent->uiParentAndBlack & ~1ull);
                        }
                    }
                }
            }
            spcurr = nextTask;
        }
        else
        {
            spcurr = pLowest;
        }

        _mm_mfence();
        _InterlockedDecrement(&m_pManager->Ctrl);
    }

    IOManager* m_pManager;   // 0x0
};

// src: PC_PDB_2019 0x141ca3f10
void IOManager::CancelAllTasks()
{
    lambda_15ebfcc2adbc6197d977024eab38e4a6 getNext = { this };
    NiPointer<IOTask> spcurr;
    getNext(spcurr);
    while (spcurr)
    {
        CancelTask(spcurr, nullptr);
        getNext(spcurr);
    }
    PostProcessQueue.RemoveAll();
}
}   // namespace f4m_141ca3f10
