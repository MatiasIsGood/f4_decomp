// src/f4staging/f4blk_141ca0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTEventSource.h"
#include <intrin.h>

// @f4 0x141ca74a0
namespace f4m_141ca74a0 {
enum BS_TASK_STATE : long { Queued = 1, Running = 3, Canceled = 5 };
enum IO_TASK_PRIORITY : int { IO_PRIORITY_DEFAULT = 0 };
class IOTask {
  public:
    virtual ~IOTask();
    virtual bool GetDescription(char *, unsigned) const;
    virtual bool Process();
    virtual void Reserved3();
    virtual void Cancel(BS_TASK_STATE, void *);
    virtual void PostProcess();
    virtual void Reserved6();
    virtual void Requeue(IO_TASK_PRIORITY priority);
    virtual void GenerateKey();

  private:
    friend class IOManagerThread;
    virtual bool TryCompleteTask();

  public:
    unsigned __int64 iKey;
    IOTask *pLeft, *pRight, **ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile long iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
    IOTask();
    struct Transition {
        bool operator()(BS_TASK_STATE &state, BS_TASK_STATE from, BS_TASK_STATE next) const {
            return _InterlockedCompareExchange(reinterpret_cast<long *>(&state), next, from) == from;
        }
    };
    bool ChangeState(BS_TASK_STATE from, BS_TASK_STATE next) { return Transition()(eState, from, next); }
    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount() {
        const unsigned newRefCount = _InterlockedDecrement(&iRefCount);
        if (newRefCount == 0)
            delete this;
    }
};
template <class T> class NiPointer {
  public:
    T *ptr;
    NiPointer() : ptr(0) {}
    NiPointer(const NiPointer &other) {
        if (other.ptr)
            other.ptr->IncRefCount();
        ptr = other.ptr;
    }
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }
};
class BSTArrayIteratorBase {
  public:
    ~BSTArrayIteratorBase() {}
};

template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
    T *current;
    explicit BSTArrayIterator(T *p) : current(p) {}
    T &operator*() const { return *current; }
    BSTArrayIterator &operator++() {
        ++current;
        return *this;
    }
    bool operator!=(const BSTArrayIterator &other) const { return current != other.current; }
};

template <class T> static inline BSTArrayIterator<T> begin(BSTArray<T, BSTArrayHeapAllocator> &array) {
    return BSTArrayIterator<T>(!array.size ? 0 : static_cast<T *>(array.data));
}
template <class T> static inline BSTArrayIterator<T> end(BSTArray<T, BSTArrayHeapAllocator> &array) {
    return BSTArrayIterator<T>(!array.size ? 0 : static_cast<T *>(array.data) + array.size);
}
typedef NiPointer<IOTask> TaskPtr;
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
namespace BSResource {
class IEntryDB;
}
class IOManager;
class IOManagerThread;
struct BSTaskManagerTaskCycleComleteEvent;
// Notify receives the task cycle event source as its first argument.
extern void FUN_141ca6a30(BSTEventSource<BSTaskManagerTaskCycleComleteEvent> *source,
                          const BSTaskManagerTaskCycleComleteEvent &event);
class IOManager {
  public:
    struct DBEntry {
        BSResource::IEntryDB *pDB;
        char resourceState[0x10];
    };
    char managerHeader[0x60];
    BSTEventSource<BSTaskManagerTaskCycleComleteEvent> taskCycleSource;
    char queueAlignment[0x48];
    char PostProcessQueue[0x1280];
    BSTArray<DBEntry, BSTArrayHeapAllocator> ResourceDBA;
    char SystemTaskProt[0x28];
    IOManagerThread *pThread;
    volatile long *pBucketCounts;
    IOTask *pSchedRoot;
    char scheduleState[0x38];
    void (*pPauseCallback)();
    void (*pResumeCallback)();
    unsigned iIOManagerThreadID;
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    unsigned uiNumTaskBuckets;
    volatile long uiBucketCountTotal, uiQueuedCount;
    volatile long Ctrl;
    bool bTasksPaused;
    __forceinline void GetFirstGreaterEqual(TaskPtr &out, unsigned __int64 key, unsigned __int64 &result) {
        long prior = Ctrl;
        unsigned retries = 0;
        long expected;
        do {
            expected = prior & 0x7fffffff;
            prior = _InterlockedCompareExchange(&Ctrl, expected + 1, expected);
            if (prior != expected) {
                if (retries < 10000) {
                    ++retries;
                    Sleep(0);
                } else
                    Sleep(1);
            }
        } while (prior != expected);
        IOTask *best = 0;
        unsigned __int64 bestKey = 0x07ffffffffffffffULL;
        for (IOTask *node = pSchedRoot; node && bestKey != key;) {
            if (node->iKey >= key && node->iKey < bestKey) {
                best = node;
                bestKey = node->iKey;
            }
            if (key < node->iKey)
                node = node->pLeft;
            else if (key > node->iKey)
                node = node->pRight;
        }
        if (out.ptr != best) {
            IOTask *old = out.ptr;
            if (best)
                _InterlockedIncrement(&best->iRefCount);
            out.ptr = best;
            if (old)
                old->DecRefCount();
        }
        if (best)
            result = best->iKey;
        _mm_mfence();
        _InterlockedDecrement(&Ctrl);
    }

  private:
    friend class IOManagerThread;
    void OnProcessSystemTasks();
    bool OnProcessResources(unsigned __int64);
    bool UnscheduleTask(IOTask *);
    void FinishTask(IOTask *);
    void CancelTask(IOTask *task) {
        if (UnscheduleTask(task)) {
            unsigned bucket = unsigned(task->iKey >> 56) * 5 + static_cast<unsigned char>(task->iKey >> 48);
            _InterlockedDecrement(&pBucketCounts[bucket]);
            _InterlockedDecrement(&uiBucketCountTotal);
            _InterlockedDecrement(&uiQueuedCount);
        }
    }
};
class BSEventFlag {
  public:
    void *handle;
};
namespace BSSystemFileStreamer {
BSEventFlag *SetThreadEventFlag(BSEventFlag *);
}
extern bool DAT_1461e0943;
namespace BSGraphics {
class Context;
class Renderer {
  public:
    void SetContext(Context *);
};
} // namespace BSGraphics
extern BSGraphics::Renderer DAT_1461e0900;
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void *, unsigned long, int);
namespace BSSystemFileStreamer {
void WaitInactive(unsigned);
}
namespace BSResource {
class IEntryDB {
  public:
    void FlushPostFlushNotify(unsigned);
};
} // namespace BSResource
struct BSTaskManagerTaskCycleComleteEvent {
    unsigned threadID;
};
class IOManagerThread {
  public:
    virtual unsigned ThreadProc();
    char threadState[0x78];
    unsigned __int64 PauseResumeRequest;
    BSEventFlag TaskEvent;
    bool bExit;
    char taskThreadData[0x2f];
    IOManager *pOwner;
    volatile bool bExited;
    __forceinline unsigned __int64 NextTask(TaskPtr &task, unsigned __int64 lower) {
        for (;;) {
            pOwner->OnProcessSystemTasks();
            unsigned __int64 key = 0x07ffffffffffffffULL;
            pOwner->GetFirstGreaterEqual(task, lower, key);
            if (task.ptr || !pOwner->OnProcessResources(key))
                return key;
        }
    }
};
// src: PC_PDB_2019 0x141ca74a0
unsigned IOManagerThread::ThreadProc() {
    BSSystemFileStreamer::SetThreadEventFlag(&TaskEvent);
    if (DAT_1461e0943)
        DAT_1461e0900.SetContext(0);
    BSTaskManagerTaskCycleComleteEvent tccEvent = {GetCurrentThreadId()};
    const unsigned __int64 maxKey = 0x07ffffffffffffffULL;
    unsigned timeout = ~0u;
    while (!bExit) {
        WaitForSingleObjectEx(TaskEvent.handle, timeout == ~0u ? 2000 : timeout, 0);
        TaskPtr task;
        unsigned __int64 lower = 0;
        timeout = ~0u;
        unsigned __int64 key = NextTask(task, 0);
        unsigned __int64 previous = maxKey;
        while (task.ptr && timeout == ~0u) {
            if (task.ptr->eState == Canceled) {
                pOwner->CancelTask(task.ptr);
            } else {
                unsigned __int64 limit = key;
                bool processResources = true;
                if (static_cast<unsigned char>(key >> 48) == 0) {
                    processResources = (key >> 56) > 0;
                    limit -= static_cast<unsigned __int64>(processResources) << 56;
                }
                if (previous == key)
                    limit |= 0xff000000000000ULL;
                if (!(processResources && pOwner->OnProcessResources(limit))) {
                    if (task.ptr->eState == Canceled) {
                        pOwner->CancelTask(task.ptr);
                    } else {
                        unsigned __int64 pause = PauseResumeRequest;
                        if (task.ptr->bPausable && unsigned(pause) != unsigned(pause >> 32)) {
                            lower = key + 1;
                        } else if (task.ptr->ChangeState(Queued, Running)) {
                            if (task.ptr->TryCompleteTask())
                                pOwner->FinishTask(task.ptr);
                            else {
                                task.ptr->ChangeState(Running, Queued);
                                if (!pOwner->OnProcessResources(maxKey))
                                    timeout = 8;
                                previous = key;
                            }
                        } else if (task.ptr->eState == Canceled) {
                            pOwner->CancelTask(task.ptr);
                        }
                    }
                }
            }
            key = NextTask(task, lower);
        }
        for (IOManager::DBEntry &entry : pOwner->ResourceDBA) {
            BSResource::IEntryDB *db = entry.pDB;
            for (unsigned priority = 0; priority < 8; ++priority)
                db->FlushPostFlushNotify(priority);
        }
        FUN_141ca6a30(&pOwner->taskCycleSource, tccEvent);
    }
    BSSystemFileStreamer::WaitInactive(~0u);
    bExited = true;
    return 0;
}
}   // namespace f4m_141ca74a0

// @f4 0x141ca7bd0
namespace f4m_141ca7bd0 {
// src: PDB 1.10.155
enum IO_TASK_PRIORITY : __int32
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
};

// src: PDB 1.10.155
enum BS_TASK_STATE : __int32
{
    BS_TASK_STATE_PENDING = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_MOVING = 2,
    BS_TASK_STATE_RUNNING = 3,
    BS_TASK_STATE_FINISHED = 4,
    BS_TASK_STATE_COMPLETED = 5,
    BS_TASK_STATE_CANCELED = 6,
    BS_TASK_STATE_POST_PROCESSING = 7,
};

// src: PDB 1.10.155
enum MEM_CONTEXT : __int32
{
    MC_CORE_SYSTEM = 0,
    MC_CORE_STATICVARS = 1,
    MC_CORE_UNKNOWN = 2,
    MC_CORE_POOL = 3,
    MC_CORE_TASK = 4,
    MC_CORE_SMALL_BLOCK = 5,
    MC_CORE_STRING = 6,
    MC_FILE_SYSTEM = 9,
    MC_FILE_STREAM = 0xA,
    MEM_CONTEXT_COUNT = 0x7F,
};

// The current memory context lives in the thread-local storage block.
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

// src: PDB 1.10.155
class QueuedFile;

// src: PDB 1.10.155
class IOTask
{
public:
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);
    virtual ~IOTask();

    void IncRefCount() { _InterlockedIncrement((long*)&iRefCount); }

    void DecRefCount()
    {
        unsigned int uiRefCountLeft = _InterlockedDecrement((long*)&iRefCount);
        if (uiRefCountLeft == 0)
            delete this;
    }

    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};

// src: PDB 1.10.155
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}

    NiPointer& operator=(T* pObject)
    {
        T* pOld = m_pObject;
        if (pOld != pObject)
        {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

// src: PDB 1.10.155
class QueuedFile : public IOTask
{
public:
    QueuedFile(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abPausable);
    virtual ~QueuedFile();

protected:
    void AddChild(QueuedFile* apChild);

public:
    MEM_CONTEXT eContext;
    NiPointer<QueuedFile> spParent;
    void* pChildren;
    volatile unsigned int uiState;
};

// src: PC_PDB_2019 0x141ca7bd0
QueuedFile::QueuedFile(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abPausable)
    : IOTask(aePriority, abPausable)
    , pChildren(nullptr)
    , uiState(0)
{
    spParent = apParent;

    if (spParent.m_pObject)
        spParent.m_pObject->AddChild(this);

    eContext = DAT_146a8c9c0;
}
}   // namespace f4m_141ca7bd0

// @f4 0x141ca7c70
namespace f4m_141ca7c70 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

class Counted_141ca7c70
{
public:
    virtual void DeleteThis(uint32_t flags);
    char pad[0x28];
    volatile long refCount;   // 0x30
};

class Inner_141ca7c70
{
public:
    void FUN_141ca8360() throw();
};

class Heap_141ca7c70
{
public:
    char pad[8];
    Inner_141ca7c70 inner;    // 0x08

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }
};

class QueuedFileBase_FUN_141ca4c30
{
public:
    virtual ~QueuedFileBase_FUN_141ca4c30() throw();
    char pad[0x40];
};

class QueuedFile : public QueuedFileBase_FUN_141ca4c30
{
public:
    virtual ~QueuedFile();

    Counted_141ca7c70* counted;   // 0x48
    Heap_141ca7c70* heap;         // 0x50
};

QueuedFile::~QueuedFile()
{
    Heap_141ca7c70* h = heap;
    if (h)
    {
        h->inner.FUN_141ca8360();
        delete h;
    }
    Counted_141ca7c70* c = counted;
    if (c && AtomicDecrement(&c->refCount) == 0)
        c->DeleteThis(1);
}
}   // namespace f4m_141ca7c70
