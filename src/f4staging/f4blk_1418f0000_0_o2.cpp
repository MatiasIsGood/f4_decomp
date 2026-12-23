// src/f4staging/f4blk_1418f0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>

// @f4 0x1418f0010
namespace f4m_1418f0010 {
void FUN_1418f0190(void*, int, void*, int);

void FUN_1418f0010(void* apArg1, void* apArg2, int apArg3)
{
    FUN_1418f0190(apArg1, 0, apArg2, apArg3);
}
}   // namespace f4m_1418f0010

// @f4 0x1418f0190
namespace f4m_1418f0190 {
// src: Havok (hkMonitorStream, the fields the timer macros use)
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        void setTime() { m_time0 = (hkUint32)__rdtsc(); }

        hkUint32 m_time0;
    };

    char* m_start;              // 00
    char* m_end;                // 08
    char* m_capacity;           // 10
    char* m_capacityMinus16;    // 18
};

// hkMonitorStream::m_instance: the thread's monitor stream
extern hkThreadLocalData<hkMonitorStream*> DAT_145b02f18;

extern const char DAT_142c630d0[];   // "Et": the timer-end command

enum hkJobType
{
    HK_JOB_TYPE_MAX = 28
};

// src: Havok (hkJob)
struct hkJob
{
    hkUint8 m_jobSubType;    // 00
    hkUint8 m_jobType;       // 01
    hkUint16 m_size;         // 02
};

// src: Havok (hkQueue)
template <class T>
class hkQueue
{
public:
    void enqueue(const T& element);
    void enqueueInFront(const T& element);

    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};

// src: Windows SDK (winnt.h RTL_CRITICAL_SECTION)
typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
} CRITICAL_SECTION;

// src: Havok (hkCriticalSection, Win32 build)
class hkCriticalSection
{
public:
    CRITICAL_SECTION m_section;   // 00
};

// src: PC_PDB_2019 (hkJobQueue, the members this function needs)
class hkJobQueue
{
public:
    enum JobStatus
    {
        JOB_INVALID = -1
    };

    enum JobPriority
    {
        JOB_HIGH_PRIORITY,
        JOB_LOW_PRIORITY
    };

    enum WaitStatus
    {
        WAIT_FOR_NEXT_JOB,
        DO_NOT_WAIT_FOR_NEXT_JOB
    };

    enum JobCreationStatus
    {
        JOB_CREATED,
        NO_JOB_CREATED
    };

    struct JobQueueEntry : public hkJob
    {
        __declspec(align(16)) unsigned char m_data[240];   // 10
    };

    struct JobQueueEntryInput
    {
        JobPriority m_jobPriority;   // 00
        JobQueueEntry m_job;         // 10
    };

    struct DynamicData
    {
        short m_numActiveJobs[HK_JOB_TYPE_MAX];   // 00
        hkQueue<JobQueueEntry> m_jobQueue[20];     // 38
    };

    typedef JobCreationStatus (*FinishJobFunc)(hkJobQueue& queue, DynamicData* data, const JobQueueEntry& jobIn,
                                               JobQueueEntryInput& newJobCreated);
    typedef JobStatus (*PopJobFunc)(hkJobQueue& queue, DynamicData* data, JobQueueEntry& jobIn, JobQueueEntry& jobOut);

    DynamicData* lockQueue(char* dynamicDataStorage);
    int getQueueIndexForJob(const hkJob& job);
    JobStatus findJobInternal(int queueIndexOfNewJob, DynamicData* data, WaitStatus waitStatus, JobQueueEntry& jobOut);

    JobStatus finishJobAndGetNextJob(const JobQueueEntry* oldJob, JobQueueEntry& jobOut, WaitStatus waitStatus);

    hkCriticalSection m_criticalSection;   // 00
    DynamicData* m_data;                   // 28
    PopJobFunc m_popJobFunc;               // 30
    FinishJobFunc m_finishJobFunc;         // 38
};

// src: PC_PDB_2019 0x1418f0190 (Havok/Common/Base/Thread/JobQueue/hkJobQueue.cpp)
// Finishes the old job (queueing any job it creates) and fetches the next job to run.
hkJobQueue::JobStatus hkJobQueue::finishJobAndGetNextJob(const JobQueueEntry* oldJob, JobQueueEntry& jobOut,
                                                         WaitStatus waitStatus)
{
    hkMonitorStream* mStream = DAT_145b02f18.getData();
    if (mStream->m_end < mStream->m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream->m_end);
        h->m_commandAndMonitor = "TtGetNextJob";
        h->setTime();
        mStream->m_end = reinterpret_cast<char*>(h + 1);
    }

    __declspec(align(16)) char dynamicDataStorage[0x220];
    while (1)
    {
        DynamicData* data = lockQueue(dynamicDataStorage);
        int queueIndexOfNewJob = -1;
        if (oldJob)
        {
            JobQueueEntryInput createdJob;
            JobCreationStatus status = m_finishJobFunc(*this, data, *oldJob, createdJob);
            if (status == JOB_CREATED)
            {
                queueIndexOfNewJob = getQueueIndexForJob(createdJob.m_job);
                hkQueue<JobQueueEntry>& queue = data->m_jobQueue[queueIndexOfNewJob];
                if (createdJob.m_jobPriority == JOB_HIGH_PRIORITY)
                    queue.enqueueInFront(createdJob.m_job);
                else
                    queue.enqueue(createdJob.m_job);
            }
            data->m_numActiveJobs[oldJob->m_jobType]--;
            oldJob = 0;
        }
        JobStatus result = findJobInternal(queueIndexOfNewJob, data, waitStatus, jobOut);
        if (result != JOB_INVALID)
        {
            if (mStream->m_end < mStream->m_capacityMinus16)
            {
                hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream->m_end);
                h->m_commandAndMonitor = DAT_142c630d0;
                h->setTime();
                mStream->m_end = reinterpret_cast<char*>(h + 1);
            }
            return result;
        }
    }
}
}   // namespace f4m_1418f0190

// @f4 0x1418f02f0
namespace f4m_1418f02f0 {
// src: Havok (hkMonitorStream, the fields the timer macros use)
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        void setTime() { m_time0 = (hkUint32)__rdtsc(); }

        hkUint32 m_time0;
    };

    char* m_start;              // 00
    char* m_end;                // 08
    char* m_capacity;           // 10
    char* m_capacityMinus16;    // 18
};

// hkMonitorStream::m_instance: the thread's monitor stream
extern hkThreadLocalData<hkMonitorStream*> DAT_145b02f18;

extern const char DAT_142c630d0[];   // "Et": the timer-end command

enum hkJobType
{
    HK_JOB_TYPE_MAX = 28
};

// src: Havok (hkJob)
struct hkJob
{
    unsigned short m_jobSubType;
    unsigned char m_jobType;
};

// src: Havok (hkQueue)
template <class T>
class hkQueue
{
public:
    void enqueue(const T& element);
    void enqueueInFront(const T& element);

    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};

// src: PC_PDB_2019 (hkJobQueue, the members this function needs)
class hkJobQueue
{
public:
    enum JobStatus
    {
        JOB_INVALID = -1
    };

    enum JobPriority
    {
        JOB_HIGH_PRIORITY,
        JOB_LOW_PRIORITY
    };

    enum WaitStatus
    {
        WAIT_FOR_NEXT_JOB,
        DO_NOT_WAIT_FOR_NEXT_JOB
    };

    struct JobQueueEntry : public hkJob
    {
        unsigned char m_data[240];
    };

    struct DynamicData
    {
        short m_numActiveJobs[HK_JOB_TYPE_MAX];   // 00
        hkQueue<JobQueueEntry> m_jobQueue[20];             // 38
    };

    DynamicData* lockQueue(char* dynamicDataStorage);
    int getQueueIndexForJob(const hkJob& job);
    JobStatus findJobInternal(int queueIndexOfNewJob, DynamicData* data, WaitStatus waitStatus, JobQueueEntry& jobOut);

    JobStatus finishAddAndGetNextJob(hkJobType oldJobType, JobPriority priority, JobQueueEntry& jobInOut,
                                     WaitStatus waitStatus);
};

// src: PC_PDB_2019 0x1418f02f0 (Havok/Common/Base/Thread/JobQueue/hkJobQueue.cpp)
// Puts the job back on its queue (it was split or continued) and fetches the next job to run.
hkJobQueue::JobStatus hkJobQueue::finishAddAndGetNextJob(hkJobType oldJobType, JobPriority priority,
                                                         JobQueueEntry& jobInOut, WaitStatus waitStatus)
{
    hkMonitorStream* mStream = DAT_145b02f18.getData();
    if (mStream->m_end < mStream->m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream->m_end);
        h->m_commandAndMonitor = "TtGetNextJob";
        h->setTime();
        mStream->m_end = reinterpret_cast<char*>(h + 1);
    }

    __declspec(align(16)) char dynamicDataStorage[0x220];
    bool jobNeedsAdding = true;
    while (1)
    {
        DynamicData* data = lockQueue(dynamicDataStorage);
        int queueIndex = -1;
        if (jobNeedsAdding)
        {
            data->m_numActiveJobs[oldJobType]--;
            queueIndex = getQueueIndexForJob(jobInOut);
            hkQueue<JobQueueEntry>& queue = data->m_jobQueue[queueIndex];
            if (priority == JOB_HIGH_PRIORITY)
                queue.enqueueInFront(jobInOut);
            else
                queue.enqueue(jobInOut);
            jobNeedsAdding = false;
        }
        JobStatus result = findJobInternal(queueIndex, data, waitStatus, jobInOut);
        if (result != JOB_INVALID)
        {
            if (mStream->m_end < mStream->m_capacityMinus16)
            {
                hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream->m_end);
                h->m_commandAndMonitor = DAT_142c630d0;
                h->setTime();
                mStream->m_end = reinterpret_cast<char*>(h + 1);
            }
            return result;
        }
    }
}
}   // namespace f4m_1418f02f0

// @f4 0x1418f0470
namespace f4m_1418f0470 {
class hkSemaphore;
void FUN_1418e7320(hkSemaphore* semaphore, int count);   // hkSemaphore::release

struct hkJobQueueEntryQueue
{
    char pad00[0x14];
    int m_numElements;                  // 0x14
    bool isEmpty() const { return m_numElements == 0; }
};

class hkJobQueue
{
public:
    struct DynamicData
    {
        char pad00[0x2a];
        unsigned short m_numThreadsWaiting[7];      // 0x2a
        hkJobQueueEntryQueue m_jobQueue[20];        // 0x38
    };

    void releaseOneWaitingThread(DynamicData* data);

    char pad00[0x50];
    int m_numJobQueues;                 // 0x50
    char pad54[0x68 - 0x54];
    int m_cpuSemaphoreBegin;            // 0x68
    int m_directMapSemaphoreEnd;        // 0x6c
    char pad70[0xa0 - 0x70];
    hkSemaphore* m_queueSemaphores[5];  // 0xa0
    int m_numQueueSemaphores;           // 0xc8
};

// src: PC_PDB_2019 0x1418f0470
void hkJobQueue::releaseOneWaitingThread(DynamicData* data)
{
    int i = m_cpuSemaphoreBegin;
    bool jobsAvailable = false;

    for (; i < m_directMapSemaphoreEnd; ++i)
    {
        if (!data->m_jobQueue[i].isEmpty())
        {
            jobsAvailable = true;
            if (data->m_numThreadsWaiting[i])
                goto release;
        }
    }
    for (; i < m_numJobQueues; ++i)
    {
        if (!data->m_jobQueue[i].isEmpty())
        {
            jobsAvailable = true;
            break;
        }
    }
    if (!jobsAvailable)
        return;

    for (i = m_cpuSemaphoreBegin; i < m_numQueueSemaphores; ++i)
    {
        if (data->m_numThreadsWaiting[i])
            goto release;
    }
    return;

release:
    data->m_numThreadsWaiting[i]--;
    FUN_1418e7320(m_queueSemaphores[i], 1);
}
}   // namespace f4m_1418f0470

// @f4 0x1418f0580
namespace f4m_1418f0580 {
extern void FUN_1418e7320(uint64_t, uint64_t);
extern void FUN_1418f0470(uint64_t, uint64_t);

void FUN_1418f0580(int64_t argument1,int argument2,int64_t argument3)
{
  int64_t value1;
  short value2;

  if (argument2 < *(int *)(argument1 + 200)) {
    value1 = argument3 + (int64_t)argument2 * 2;
    value2 = *(short *)(value1 + 0x2a);
    if (value2 != 0) {
      *(short *)(value1 + 0x2a) = value2 + -1;
      FUN_1418e7320((uint64_t)(*(uint64_t *)(argument1 + 0xa0 + (int64_t)argument2 * 8)), (uint64_t)(1));
      return;
    }
  }
  FUN_1418f0470((uint64_t)(argument1), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_1418f0580

// @f4 0x1418f05c0
namespace f4m_1418f05c0 {
extern "C" void FUN_1418e7320(void*, int);

class hkJobQueue
{
public:
    struct DynamicData
    {
        char pad00[42];
        uint16_t m_numThreadsWaiting[10];
    };

    void releaseWaitingThreads(DynamicData* data);

private:
    char pad00[160];
    void* m_queueSemaphores[40];
    int m_numQueueSemaphores;
    char pad0cc[276];
};

// src: PC_PDB_2019 0x1418f05c0
void hkJobQueue::releaseWaitingThreads(DynamicData* data)
{
    int index = 0;
    if (*(int*)((uint8_t*)this + 0xc8) <= 0)
        return;

    uint16_t* counts = data->m_numThreadsWaiting;
    void** semaphores = m_queueSemaphores;
    do
    {
        int count = *counts;
        *counts = 0;
        if (count > 0)
        {
            do
            {
                FUN_1418e7320(*semaphores, 1);
                --count;
            } while (count > 0);
        }
        ++index;
        ++counts;
        ++semaphores;
    } while (index < *(int*)((uint8_t*)this + 0xc8));
}
}   // namespace f4m_1418f05c0

// @f4 0x1418f0660
namespace f4m_1418f0660 {
struct LookupTable_1418f0660 {
    uint8_t unk00[0x4c];
    int32_t base;          
    uint8_t unk50[0x08];
    uint8_t entries[0x0c]; 
    int32_t count;         
};

int32_t FUN_1418f0660(LookupTable_1418f0660* table, const uint8_t* key)
{
    int64_t count = table->count;
    int32_t index = 0;
    int64_t i = 0;
    if (count > 0) {
        uint8_t* entry = table->entries;
        uint8_t key1 = key[1];
        do {
            if (key1 == entry[-4] && key[0] == entry[0])
                return table->entries[index * 8 + 1];
            ++i;
            ++index;
            entry += 8;
        } while (i < count);
    }
    return key[1] + table->base;
}
}   // namespace f4m_1418f0660

// @f4 0x1418f06c0
namespace f4m_1418f06c0 {
// src: PC_PDB_2019 0x1418f06c0
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
void* FUN_1418f06c0(void* self) {
    EnterCriticalSection(self);
    return *(void**)((char*)self + 0x28);
}
}   // namespace f4m_1418f06c0

// @f4 0x1418f06e0
namespace f4m_1418f06e0 {
extern void (*DAT_142c17530)(void);

void FUN_1418f06e0(void)
{
    DAT_142c17530();
    return;
}
}   // namespace f4m_1418f06e0

// @f4 0x1418f06f0
namespace f4m_1418f06f0 {
// addr: 0x1418f06f0
// src: reasoned from table dispatch on the job type byte; handler entries are 32 bytes

enum JobPopFuncResult_1418f06f0 { POP_OK_1418f06f0 = 0 };
enum JobType_1418f06f0 { JOB_TYPE_MAX_1418f06f0 = 256 };

class JobQueue_1418f06f0;
struct DynamicData_1418f06f0;

struct JobQueueEntry_1418f06f0
{
    unsigned char m_jobSubType;
    unsigned char m_jobType;
};

typedef JobPopFuncResult_1418f06f0 (*PopJobFunc_1418f06f0)(JobQueue_1418f06f0&, DynamicData_1418f06f0*,
                                                          JobQueueEntry_1418f06f0&, JobQueueEntry_1418f06f0&);

struct JobTypeFuncs_1418f06f0
{
    PopJobFunc_1418f06f0 m_popJobFunc;
    void* m_other[3];
};

class JobQueue_1418f06f0
{
public:
    unsigned char m_prefix[0x158];
    JobTypeFuncs_1418f06f0 m_jobFuncs[JOB_TYPE_MAX_1418f06f0];
};

JobPopFuncResult_1418f06f0 FUN_1418f06f0(JobQueue_1418f06f0& queue, DynamicData_1418f06f0* data,
                                         JobQueueEntry_1418f06f0& jobIn, JobQueueEntry_1418f06f0& jobOut)
{
    JobType_1418f06f0 type = (JobType_1418f06f0)jobIn.m_jobType;
    return queue.m_jobFuncs[type].m_popJobFunc(queue, data, jobIn, jobOut);
}
}   // namespace f4m_1418f06f0

// @f4 0x1418f0710
namespace f4m_1418f0710 {
// addr: 0x1418f0710
// src: REASONED (no name in the shared symbol map; table dispatch on the entry's sub type)

struct JobQueue_1418f0710;
struct DynamicData_1418f0710;
struct JobQueueEntryInput_1418f0710;

struct JobQueueEntry_1418f0710
{
    unsigned char m_jobType;      // 0x00
    unsigned char m_jobSubType;   // 0x01
};

typedef int (*FinishJobFunc_1418f0710)(JobQueue_1418f0710& queue, DynamicData_1418f0710* data,
                                       const JobQueueEntry_1418f0710& jobIn,
                                       JobQueueEntryInput_1418f0710* newJobCreatedOut,
                                       void* userData);

// One 32-byte handler record per job sub type.
struct JobHandlerSlot_1418f0710
{
    FinishJobFunc_1418f0710 m_finishJobFunc;   // 0x00
    void* m_reserved[3];                       // 0x08
};

struct JobQueue_1418f0710
{
    JobHandlerSlot_1418f0710 m_slots[32];   // 0x00
};

// Forwards the finished job to the handler registered for its sub type.
int FUN_1418f0710(JobQueue_1418f0710& queue, DynamicData_1418f0710* data,
                  const JobQueueEntry_1418f0710& jobIn,
                  JobQueueEntryInput_1418f0710* newJobCreatedOut, void* userData)
{
    unsigned __int64 slot = jobIn.m_jobSubType;
    return queue.m_slots[slot + 11].m_finishJobFunc(queue, data, jobIn, newJobCreatedOut, userData);
}
}   // namespace f4m_1418f0710

// @f4 0x1418f0730
namespace f4m_1418f0730 {
int FUN_1418f0730()
{
    return 0;
}
}   // namespace f4m_1418f0730

// @f4 0x1418f0740
namespace f4m_1418f0740 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int FUN_1418f0740()
{
    return 1;
}
}   // namespace f4m_1418f0740

// @f4 0x1418f0750
namespace f4m_1418f0750 {
namespace hkJobQueue {
// src: PC_PDB_2019 (hkJobQueue::CustomJobTypeSetup), 12 bytes
struct CustomJobTypeSetup {
    uint8_t m_data[12];
};
}

namespace hkTrait {
// src: PC_PDB_2019 (hkTrait::TraitBool<b>)
template <bool b>
struct TraitBool {
};
}

template <class T>
struct TraitValue {
    enum { value = 0 };
};

// src: PC_PDB_2019 (hkArrayUtil), static members
struct hkArrayUtil {
    template <class T>
    static void construct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>);
};

template <class T>
void hkArrayUtil::construct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>)
{
}

// src: PC_PDB_2019 0x1418f0750
template void hkArrayUtil::construct<hkJobQueue::CustomJobTypeSetup>(hkJobQueue::CustomJobTypeSetup* t, int n, hkTrait::TraitBool<false>);
}   // namespace f4m_1418f0750

// @f4 0x1418f0860
namespace f4m_1418f0860 {
// src: PC_PDB_2019 0x1418f0860

// The per-thread allocator index and the allocator interface it hands out.
extern unsigned long DAT_145b02960;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkChunkAllocator
{
public:
    virtual void* Alloc(int numBytes, int alignment);
    virtual void* AllocateChunk(int numBytes);
};

struct hkThreadLocalAllocator
{
    unsigned char m_unk000[0x58];   // 0x00
    hkChunkAllocator* m_allocator;  // 0x58
};

namespace hkJobQueue
{

struct JobQueueEntry
{
    unsigned char m_unk000[0x10];  // 0x000
    unsigned char m_data[240];     // 0x010
};

}  // namespace hkJobQueue

template <typename T>
T* hkAllocateChunk(int numberOfObjects, int chunkLimit)
{
    hkThreadLocalAllocator* tls = (hkThreadLocalAllocator*)TlsGetValue(DAT_145b02960);
    return (T*)tls->m_allocator->AllocateChunk(numberOfObjects * (int)sizeof(T));
}

template hkJobQueue::JobQueueEntry* hkAllocateChunk<hkJobQueue::JobQueueEntry>(int numberOfObjects,
                                                                               int chunkLimit);
}   // namespace f4m_1418f0860

// @f4 0x1418f0890
namespace f4m_1418f0890 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkJobQueue
{
public:
    struct JobQueueEntry;
};

class Allocator
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(void* memory, uint32_t size);
};

struct ThreadStorage
{
    uint8_t unknown000[0x58];
    Allocator* allocator;
};

extern uint32_t DAT_145b02960;

void FUN_1418f0890(hkJobQueue::JobQueueEntry* ptr, int numberOfObjects, int cl)
{
    ThreadStorage* storage = (ThreadStorage*)TlsGetValue(DAT_145b02960);
    storage->allocator->unknown010(ptr, numberOfObjects << 8);
}
}   // namespace f4m_1418f0890

// @f4 0x1418f08d0
namespace f4m_1418f08d0 {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;

class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

namespace hkTrait
{
    template<bool B>
    struct TraitBool
    {
    };
}

class hkBool
{
public:
    char m_bool;
};

template<typename BITS, typename STORAGE>
class hkFlags
{
public:
    STORAGE m_storage;
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkQuaternionf
{
public:
    void operator=(const hkQuaternionf& q) { m_vec = q.m_vec; }

    hkVector4f m_vec;
};

class hkStringPtr
{
public:
    hkStringPtr();
    hkStringPtr(const hkStringPtr& strRef);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& string);

    const char* m_stringAndFlag;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        m_pntr = rp.m_pntr;
    }

    __forceinline void operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template<typename T>
    T* _bufAlloc(int& reqNumInOut)
    {
        const int SIZE_ELEM = sizeof(T);
        int n = reqNumInOut * SIZE_ELEM;
        void* p = bufAlloc(n);
        reqNumInOut = n / SIZE_ELEM;
        return static_cast<T*>(p);
    }
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator DAT_14382a4d0;
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getSize() const { return m_size; }

    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
protected:
    // Copies a: allocates exactly a's size (nothing for an empty array) and copies the elements.
    // src: PC_PDB_2019 0x1418f08d0
    hkArray(const hkArray& a) : hkArrayBase<T>()
    {
        int n = a.getSize();
        const int size = n;
        T* p = n ? Allocator::get(this).template _bufAlloc<T>(n) : 0;
        this->m_data = p;
        this->m_size = size;
        this->m_capacityAndFlags = n ? n : int(hkArrayBase<T>::DONT_DEALLOCATE_FLAG);
        hkArrayBase<T>::copy(p, a.m_data, size);
    }
};


template hkArray<int, hkContainerHeapAllocator>::hkArray(const hkArray<int, hkContainerHeapAllocator>& a);
}   // namespace f4m_1418f08d0

// @f4 0x1418f09f0
namespace f4m_1418f09f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* FUN_1418f09f0(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_1418f09f0

// @f4 0x1418f0a10
namespace f4m_1418f0a10 {
// src: PC_PDB_2019 0x1418f0a10
extern "C" __declspec(dllimport) unsigned long TlsAlloc();
void* FUN_1418f0a10(void* self) {
    unsigned long slot = TlsAlloc();
    *(unsigned long*)self = slot;
    return self;
}
}   // namespace f4m_1418f0a10

// @f4 0x1418f0a30
namespace f4m_1418f0a30 {
struct Element_1418f0a30
{
    uint8_t unk00[0x18];                 
};

void FUN_1418f09f0(Element_1418f0a30* element);

struct Object_1418f0a30
{
    uint8_t unk00[0x38];                 
    Element_1418f0a30 elements[0x14];    
};

Object_1418f0a30* FUN_1418f0a30(Object_1418f0a30* self)
{
    Element_1418f0a30* cursor = self->elements;

    for (int i = 0x13; i >= 0; --i)
    {
        FUN_1418f09f0(cursor);
        ++cursor;
    }

    return self;
}
}   // namespace f4m_1418f0a30

// @f4 0x1418f0ab0
namespace f4m_1418f0ab0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418f0ab0)

struct hkMemoryAllocator_1418f0ab0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1418f0ab0 {
    uint32_t f[3];
};

template <typename T>
struct hkArray_1418f0ab0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1418f0ab0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418f0ab0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418f0ab0<Elem_1418f0ab0>;
}   // namespace f4m_1418f0ab0

// @f4 0x1418f0b20
namespace f4m_1418f0b20 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern uint32_t DAT_145b02960;

struct JobQueueEntry
{
    uint8_t unknown000[0x10];
};

struct Queue
{
    JobQueueEntry* entries;
    uint32_t count;
};

struct Allocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(void* memory, uint32_t bytes);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    Allocator* allocator;
};

void FUN_1418f0b20(Queue* queue)
{
    uint32_t count = queue->count;
    if (count != 0)
    {
        JobQueueEntry* entries = queue->entries;
        ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
        uint32_t bytes = count << 8;
        Allocator* allocator = data->allocator;
        allocator->unknown010(entries, bytes);
    }
}
}   // namespace f4m_1418f0b20

// @f4 0x1418f0b70
namespace f4m_1418f0b70 {
struct Handle_1418f0b70 {
    uint8_t unk00[0x18];
};

void FUN_1418f0b20(Handle_1418f0b70* handle);

struct Owner_1418f0b70 {
    uint8_t unk00[0x218];
};

void FUN_1418f0b70(Owner_1418f0b70* owner)
{
    Handle_1418f0b70* cursor = (Handle_1418f0b70*)((char*)owner + 0x218);
    int index = 0x13;
    do {
        cursor -= 1;
        FUN_1418f0b20(cursor);
        --index;
    } while (index >= 0);
}
}   // namespace f4m_1418f0b70

// @f4 0x1418f0bb0
namespace f4m_1418f0bb0 {
class MemoryAllocator_1418f0bb0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct ItemList_1418f0bb0 {
    void* data;             
    uint32_t size;          
    uint32_t capacity;      
};

struct ListArray_1418f0bb0 {
    uint64_t unk00;             
    uint64_t unk08;             
    ItemList_1418f0bb0* data;   
    uint32_t size;              
    uint32_t capacity;          
};

extern uint64_t DAT_14382a4d0;

static inline MemoryAllocator_1418f0bb0* Allocator_1418f0bb0()
{
    return reinterpret_cast<MemoryAllocator_1418f0bb0*>(reinterpret_cast<uint8_t*>(&DAT_14382a4d0));
}

void FUN_1418f0bb0(ListArray_1418f0bb0* array)
{
    ItemList_1418f0bb0* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_1418f0bb0& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator_1418f0bb0()->unk20(entry.data, (capacity & 0x3fffffff) * 4);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_1418f0bb0()->unk20(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_1418f0bb0

// @f4 0x1418f0c70
namespace f4m_1418f0c70 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1418f0c70(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x220));
  return;
}
}   // namespace f4m_1418f0c70

// @f4 0x1418f0ca0
namespace f4m_1418f0ca0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1418f0ca0(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(8));
  return;
}
}   // namespace f4m_1418f0ca0

// @f4 0x1418f0cd0
namespace f4m_1418f0cd0 {
extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long dwTlsIndex);

extern unsigned DAT_145b02960;

struct hkSemaphore  // src: PDB 1.10.155
{
    void* m_semaphore;
    static void operator delete(void* p, unsigned __int64 size);
};

struct Alloc_1418f0cd0
{
    virtual ~Alloc_1418f0cd0();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, unsigned __int64 size);
};

void hkSemaphore::operator delete(void* p, unsigned __int64 size)  // src: PC_PDB_2019 0x1418f0cd0
{
    if (p != nullptr)
    {
        void** router = (void**)TlsGetValue(DAT_145b02960);
        Alloc_1418f0cd0* allocator = (Alloc_1418f0cd0*)router[11];
        allocator->blockFree(p, 0x220);
    }
}
}   // namespace f4m_1418f0cd0

// @f4 0x1418f0d10
namespace f4m_1418f0d10 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1418f0d10(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace f4m_1418f0d10
