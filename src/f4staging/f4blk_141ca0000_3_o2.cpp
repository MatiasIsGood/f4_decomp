// src/f4staging/f4blk_141ca0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141ca31c0
namespace f4m_141ca31c0 {
struct Item_141ca31c0
{
    uint64_t pad00;
    uint64_t key;               // 0x08
};

struct Pool_141ca31c0
{
    bool FUN_141ca31c0(Item_141ca31c0* item);

    char pad00[0x13c8];
    long* counts;               // 0x13c8
    char pad13d0[0x142c - 0x13d0];
    long total;                 // 0x142c
    long total2;                // 0x1430
};

bool FUN_141ca4880(Pool_141ca31c0* pool, Item_141ca31c0* item);

bool Pool_141ca31c0::FUN_141ca31c0(Item_141ca31c0* item)
{
    bool removed = FUN_141ca4880(this, item);
    if (removed)
    {
        uint64_t key = item->key;
        uint32_t high = (uint32_t)(key >> 0x38);
        uint32_t low = (uint8_t)(key >> 0x30);
        uint32_t index = high * 5 + low;
        _InterlockedDecrement(&counts[index]);
        _InterlockedDecrement(&total);
        _InterlockedDecrement(&total2);
    }
    return removed;
}
}   // namespace f4m_141ca31c0

// @f4 0x141ca3220
namespace f4m_141ca3220 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* event);

typedef volatile long InterlockedWord;
extern InterlockedWord DAT_145fff094;

enum IO_TASK_PRIORITY {
    kImmediatePriority = 0,
    kNoLoadingPriority = 6
};

enum BS_TASK_STATE {
    kTaskQueued = 1,
    kTaskScheduling = 2,
    kTaskCancelled = 6
};

class IOTask {
    friend class IOManager;

public:
    virtual ~IOTask();
    virtual bool GetName(char* name, unsigned int length);
    virtual void OnTaskFinished();
    virtual void Run() = 0;
    virtual void OnTaskCancelled();
    virtual bool HasPostProcess();
    virtual void PostProcess();
    virtual bool SetPriority(IO_TASK_PRIORITY priority);
    virtual void GenerateKey();

private:
    union {
        uint64_t iKey;
        struct {
            uint16_t sequence;
            uint8_t order[4];
            uint8_t category;
            uint8_t priority;
        } keyParts;
    };
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;

    const bool bPausable;

    BS_TASK_STATE ReadStateForUpdate() const volatile { return eState; }
};

class IOManagerThread {
public:
    unsigned char threadState[0x40];
    unsigned long iThreadID;
    unsigned char threadHandles[0x44];
    void* hWakeEvent;
};

class IOManager {
public:
    bool AddTask(IOTask* apTask);

private:
    bool ScheduleTask(IOTask* apTask);

    unsigned char managerState[0x13c0];
    IOManagerThread* pThread;
    volatile int* pBucketCounts;
    unsigned char schedulingState[0x54];
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    const unsigned int uiNumTaskBuckets;
    volatile unsigned int uiBucketCountTotal;
    volatile unsigned int uiQueuedCount;
};

// src: PC_PDB_2019 0x141ca3220
bool IOManager::AddTask(IOTask* apTask)
{
    if (eLoadingQueuedPriority != kNoLoadingPriority &&
        apTask->keyParts.priority <= eLoadingQueuedPriority) {
        apTask->keyParts.priority = kImmediatePriority;
    }
    apTask->GenerateKey();

    while (apTask->eState != kTaskCancelled) {
        const BS_TASK_STATE previousState = apTask->ReadStateForUpdate();
        if (previousState != kTaskCancelled &&
            _InterlockedCompareExchange(reinterpret_cast<InterlockedWord*>(&apTask->eState),
                                        kTaskScheduling, previousState) == previousState) {
            if (ScheduleTask(apTask)) {
                const uint64_t key = apTask->iKey;
                const unsigned int bucket = 5 * static_cast<unsigned int>(key >> 56) +
                                            static_cast<uint8_t>(key >> 48);
                _InterlockedIncrement(reinterpret_cast<InterlockedWord*>(&pBucketCounts[bucket]));
                _InterlockedIncrement(reinterpret_cast<InterlockedWord*>(&uiBucketCountTotal));
                _InterlockedIncrement(reinterpret_cast<InterlockedWord*>(&uiQueuedCount));
                apTask->eState = kTaskQueued;

                IOManagerThread* thread = pThread;
                if (GetCurrentThreadId() != thread->iThreadID) {
                    SetEvent(thread->hWakeEvent);
                }
                break;
            }
            apTask->eState = previousState;
        }

        const uint16_t sequence = static_cast<uint16_t>(_InterlockedIncrement(&DAT_145fff094));
        apTask->iKey = (apTask->iKey & ~uint64_t(0xffff)) + sequence;
    }
    return true;
}
}   // namespace f4m_141ca3220

// @f4 0x141ca3340
namespace f4m_141ca3340 {
enum IO_TASK_PRIORITY
{
    kPriorityLow = 0,
    kPriorityNormal = 1,
    kPriorityHigh = 2,
};

class IOTask
{
public:
    void* vtbl;                       // 0x00
    unsigned __int64 iKey;            // 0x08
    char pad10[0x34 - 0x10];
    volatile long eState;             // 0x34
};

class IOManager
{
public:
    bool RequeueTask(IOTask* apTask, IO_TASK_PRIORITY aeNewPriority);
    bool RemoveTask(IOTask* apTask);
    bool AddTask(IOTask* apTask);
};

// src: PC_PDB_2019 0x141ca3340
bool IOManager::RequeueTask(IOTask* apTask, IO_TASK_PRIORITY aeNewPriority)
{
    long eState = apTask->eState;
    bool result = false;

    if (eState == 0)
    {
        apTask->iKey = (apTask->iKey & 0x00ffffffffffffffULL) + ((unsigned __int64)(unsigned __int8)aeNewPriority << 56);
        result = true;
    }
    else if (eState <= 1 && _InterlockedCompareExchange(&apTask->eState, 2, eState) == eState)
    {
        RemoveTask(apTask);
        apTask->iKey = (apTask->iKey & 0x00ffffffffffffffULL) + ((unsigned __int64)(unsigned __int8)aeNewPriority << 56);
        if (_InterlockedCompareExchange(&apTask->eState, 0, 2) == 2)
            AddTask(apTask);
        result = true;
    }
    return result;
}
}   // namespace f4m_141ca3340

// @f4 0x141ca3710
namespace f4m_141ca3710 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

enum BSTaskManagerWaitAction
{
    BSTASKMANAGER_WAIT_ACTION_WAITING = 1
};

enum BS_TASK_STATE
{
    BS_TASK_STATE_NONE = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_MOVED = 2,
    BS_TASK_STATE_RUNNING = 3,
    BS_TASK_STATE_FINISHING = 4,
    BS_TASK_STATE_COMPLETED = 5
};

template <class T>
class BSTEventSource
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50;
    void Notify(const T& arEvent);
};

class IOTask
{
public:
    virtual ~IOTask();
    uint64_t iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
};

class IOManager : public BSTEventSource<BSTaskManagerWaitAction>
{
public:
    virtual ~IOManager();
    void WaitForTask(IOTask* apTask);
};

// src: PC_PDB_2019 0x141ca3710
void IOManager::WaitForTask(IOTask* apTask)
{
    unsigned int uiSpins = 0;
    while (apTask->eState == BS_TASK_STATE_RUNNING || apTask->eState == BS_TASK_STATE_FINISHING) {
        BSTaskManagerWaitAction eAction = BSTASKMANAGER_WAIT_ACTION_WAITING;
        Notify(eAction);
        if (uiSpins < 10000) {
            ++uiSpins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
}
}   // namespace f4m_141ca3710

// @f4 0x141ca3790
namespace f4m_141ca3790 {
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);

struct FUN_141ca3790_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    void* unk88;
};

struct FUN_141ca3790_Outer {
    uint8_t unk00[0x13c0];
    FUN_141ca3790_Struct* unk13c0;
};

extern "C" void FUN_141ca3790(FUN_141ca3790_Outer* self)
{
    FUN_141ca3790_Struct* p = self->unk13c0;
    if (GetCurrentThreadId() != p->unk40) {
        SetEvent(p->unk88);
    }
}
}   // namespace f4m_141ca3790

// @f4 0x141ca39b0
namespace f4m_141ca39b0 {
// A job: counted by reference (the count at +0x30).
struct Job
{
	void* vtable;           // 00
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	volatile long refCount; // 30
};

// A bounded queue of 512 job slots; its counters each sit on their own cache line.
struct JobQueue
{
	Job* slots[512];                                   // 0000
	__declspec(align(128)) volatile long unk1000;      // 1000
	__declspec(align(128)) volatile long tail;         // 1080
	__declspec(align(128)) volatile long head;         // 1100
	__declspec(align(128)) volatile long reserved;     // 1180
	__declspec(align(128)) void* unk1200;              // 1200
	void* unk1208;
	void* unk1210;
	void* unk1218;
	void* unk1220;
	void* unk1228;
	uint32_t unk1230;                                  // 1230
	uint32_t unk1234;
	void* unk1238;
	void* unk1240;
	uint32_t* unk1248;                                 // 1248
	volatile long lock;                                // 1250
	uint32_t unk1254;
	uint32_t unk1258;
	volatile long pending;                             // 125C

	bool FUN_141ca79d0(Job* a_job);
	void FUN_141ca2a40();
};

// The owner of the queue (at +0x100).
struct JobManager
{
	void* vtable;                                      // 00
	__declspec(align(128)) uint32_t unk80;             // 80
	JobQueue queue;                                    // 100

	void FUN_141ca39b0(Job* a_job);
};

// Queues a job: takes a reference on it, counts it as pending, then offers it to the queue until it is taken,
// letting the queue do work between attempts.
void JobManager::FUN_141ca39b0(Job* a_job)
{
	JobQueue& jobs = queue;
	_InterlockedIncrement(&a_job->refCount);
	_InterlockedIncrement(&jobs.pending);
	while (!jobs.FUN_141ca79d0(a_job))
		jobs.FUN_141ca2a40();
}
}   // namespace f4m_141ca39b0

// @f4 0x141ca3a10
namespace f4m_141ca3a10 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) int __stdcall SetEvent(void *);
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern bool DAT_14384dccc;
extern void FUN_141b0f450(char *, unsigned *);
class MemoryManager {
public:
    static MemoryManager *GetSingleton() {
        if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
    }
};
extern void FUN_141b0e360(MemoryManager *self, bool abAlwaysCompact);
extern void FUN_141b0e340(MemoryManager *self);
class BSSystemUtility {
public:
    char state[0xbd];
    bool bQuitRequested;
};
extern BSSystemUtility &FUN_1414813f0();
struct IOManagerThread {
    char threadState[64];
    unsigned threadID;
    char eventState[0x44];
    void *workEvent;
};
enum IO_TASK_PRIORITY { IO_PRIORITY_HIGH, IO_PRIORITY_NONE = 6, IO_PRIORITY_DISABLED };
enum BSTaskManagerWaitAction { WAIT_BEGIN, WAIT_UPDATE };
extern void FUN_141ca6d30(void *self, const BSTaskManagerWaitAction &arEvent);
class IOManager;
extern void FUN_141ca3d20(IOManager *self, IO_TASK_PRIORITY aeOldPriority, IO_TASK_PRIORITY aeNewPriority);
extern bool FUN_141ca37d0(IOManager *self);
struct IOProcessQueue {
    char queueState[0x125c];
    volatile unsigned count;
    char tail[0x20];
};
class IOManager {
    char managerBase[8];
    char waitEventSource[88];
    char taskCycleSource[160];
    IOProcessQueue PostProcessQueue;
    char resourcesAndLock[64];
    IOManagerThread *pThread;
    volatile int *pBucketCounts;
    void *pSchedRoot, *pSchedLowest, *pSystemTasks;
    unsigned (*pGetExternalCountCallback)();
    void (*pUpdateQueueCallback)(), (*pUpdateSecondaryQueueCallback)();
    void (*pLoadQueuedPriorityCallback)(float);
    void (*pLoadQueuedPriorityStartedCallback)(), (*pPauseCallback)(), (*pResumeCallback)();
    unsigned iIOManagerThreadID;
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    unsigned uiNumTaskBuckets;
    volatile unsigned uiBucketCountTotal, uiQueuedCount;
    unsigned GetBucketCount(IO_TASK_PRIORITY priority) const {
        unsigned count = 0;
        for (unsigned i = 0; i <= static_cast<unsigned>(priority) * 5 + 4; ++i)
            count += pBucketCounts[i];
        return count;
    }
public:
    void LoadQueuedPriority(IO_TASK_PRIORITY aePriority);
};

// src: PC_PDB_2019 0x141ca3a10
void IOManager::LoadQueuedPriority(IO_TASK_PRIORITY aePriority) {
    if (eLoadingQueuedPriority == IO_PRIORITY_DISABLED) return;
    FUN_141b0e360(MemoryManager::GetSingleton(), false);
    FUN_141b0e340(MemoryManager::GetSingleton());
    DAT_14384dccc = false;
    if (!uiQueuedCount && !PostProcessQueue.count && (!pGetExternalCountCallback || !pGetExternalCountCallback())) {
        eLoadingQueuedPriority = IO_PRIORITY_NONE;
        DAT_14384dccc = true;
        return;
    }
    if (pLoadQueuedPriorityStartedCallback) pLoadQueuedPriorityStartedCallback();
    eLoadingQueuedPriority = aePriority;
    FUN_141ca3d20(this, aePriority, IO_PRIORITY_HIGH);
    unsigned iloadCount;
    {
        unsigned buckets = GetBucketCount(aePriority);
        unsigned post = PostProcessQueue.count;
        iloadCount = buckets + (pGetExternalCountCallback ? pGetExternalCountCallback() : 0) + post;
    }
    unsigned icurrentCount = iloadCount;
    bool bqueueResult = false;
    size_t waitTime = 0;
    while ((icurrentCount || !bqueueResult) && !FUN_1414813f0().bQuitRequested) {
        FUN_141ca6d30(waitEventSource, WAIT_UPDATE);
        if (pLoadQueuedPriorityCallback)
            pLoadQueuedPriorityCallback(static_cast<float>(iloadCount - icurrentCount) / static_cast<float>(iloadCount) * 100.0f);
        size_t delay = uiQueuedCount > PostProcessQueue.count ? 50 : 1;
        waitTime += delay;
        Sleep(static_cast<unsigned long>(delay));
        if (waitTime > 500) {
            IOManagerThread *thread = pThread;
            if (GetCurrentThreadId() != thread->threadID) SetEvent(thread->workEvent);
        }
        bqueueResult = FUN_141ca37d0(this);
        {
            unsigned buckets = GetBucketCount(aePriority);
            unsigned post = PostProcessQueue.count;
            icurrentCount = buckets + (pGetExternalCountCallback ? pGetExternalCountCallback() : 0) + post;
        }
    }
    eLoadingQueuedPriority = IO_PRIORITY_NONE;
    if (pLoadQueuedPriorityCallback) pLoadQueuedPriorityCallback(100.0f);
    FUN_141b0e360(MemoryManager::GetSingleton(), false);
    FUN_141b0e340(MemoryManager::GetSingleton());
    DAT_14384dccc = true;
}
}   // namespace f4m_141ca3a10
