// src/f4staging/f4blk_1418f0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418f0030
#pragma push_macro("CUSTOM_JOB_TYPE_MAX")
#pragma push_macro("HK_MAX_NUM_THREADS")
#pragma push_macro("HK_MONITOR_COMMAND_BEGIN_TIMER")
#pragma push_macro("HK_MONITOR_COMMAND_END_TIMER")
#pragma push_macro("HK_MONITOR_TYPE_TIMER")
#pragma push_macro("HK_TIMER_BEGIN2")
#pragma push_macro("HK_TIMER_END2")
#pragma push_macro("HK_TIMER_INTERN")
#pragma push_macro("HK_TIME_CODE_BLOCK")
#pragma push_macro("MAX_NUM_CPU_THREADS")
#pragma push_macro("MAX_NUM_QUEUES")
#pragma push_macro("MAX_NUM_THREAD_TYPES")
namespace f4m_1418f0030 {
// Windows critical section (the kit has no windows.h)
struct _RTL_CRITICAL_SECTION
{
	void* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};

// Havok 2014.1 hkCriticalSection.h
class hkCriticalSection
{
protected:
	_RTL_CRITICAL_SECTION m_section;
};

class hkMonitorStream;

// hkMonitorStream::m_instance, the thread-local slot of the monitor stream (not named in the shared map)
extern "C" hkThreadLocalData<hkMonitorStream*> DAT_145b02f18;

// Havok 2014.1 hkMonitorStream.h, hkMonitorStream.inl, only what this function uses
class hkMonitorStream
{
	public:

		typedef hkUint32 TimerValue;

		static hkMonitorStream* getInstancePtr()
		{
			return DAT_145b02f18.getData();
		}

		__forceinline char* __cdecl getEnd() { return m_end.val(); }
		__forceinline char* __cdecl getCapacityMinus16() { return m_capacityMinus16.val(); }
		__forceinline hkBool __cdecl memoryAvailable( ) { return getEnd() < getCapacityMinus16(); }
		__forceinline void __cdecl setEnd(char* ptr) {  m_end = ptr; }

		struct Command
		{
			const char* m_commandAndMonitor;
		};

		struct TimerCommand : public hkMonitorStream::Command
		{
			TimerValue m_time0;
			TimerValue m_time1;

			__forceinline void setTime() { m_time0 = static_cast<hkUint32>( __rdtsc() ); }
		};

	protected:

		hkPadSpu<char*> m_start;
		hkPadSpu<char*> m_end;
		hkPadSpu<char*> m_capacity;
		hkPadSpu<char*> m_capacityMinus16;
		hkBool m_isBufferAllocatedOnTheHeap;
};

#define HK_MONITOR_TYPE_TIMER "t"
#define HK_MONITOR_COMMAND_BEGIN_TIMER "T"
#define HK_MONITOR_COMMAND_END_TIMER "E"
#define HK_TIMER_INTERN( STREAM, NAME, COMMAND, OBJECT ) { if ( (STREAM).memoryAvailable() ) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = COMMAND HK_MONITOR_TYPE_TIMER NAME; h->setTime(); (STREAM).setEnd( (char*)(h+1) ); } }
#define HK_TIMER_BEGIN2( STREAM, NAME, OBJECT ) HK_TIMER_INTERN( STREAM, NAME, HK_MONITOR_COMMAND_BEGIN_TIMER, OBJECT )
#define HK_TIMER_END2( STREAM ) HK_TIMER_INTERN( STREAM, "", HK_MONITOR_COMMAND_END_TIMER, 0 )

class hkTimeFunctionHelper
{
	public:
		__forceinline hkTimeFunctionHelper(hkMonitorStream* ptr): m_streamPtr(ptr)	{		}
		__forceinline ~hkTimeFunctionHelper() { HK_TIMER_END2((*m_streamPtr)); }
		hkMonitorStream* m_streamPtr;
};

#define HK_TIME_CODE_BLOCK( NAME, OBJECT ) hkMonitorStream* _timerStreamPtr = hkMonitorStream::getInstancePtr(); HK_TIMER_BEGIN2( (*_timerStreamPtr), NAME, OBJECT); hkTimeFunctionHelper _timerHelper(_timerStreamPtr)

// Havok 2014.1 hkQueue.h, only what this function uses
template <typename T>
class hkQueue
{
public:
	void enqueueInFront( const T& element );
	void enqueue( const T& element );

	T* m_data;
	int m_capacity;
	int m_head;
	int m_tail;
	int m_elementsInUse;
};

class hkSemaphore;
typedef hkSemaphore hkSemaphoreBusyWait;
class hkSpuThreadPool;
class hkExternalJobProfiler;

// Havok 2014.1 hkJobQueue.h
typedef hkUint8 hkJobSubType;

enum hkJobType
{
	HK_JOB_TYPE_DYNAMICS,
	HK_JOB_TYPE_COLLIDE,
	HK_JOB_TYPE_COLLISION_QUERY,
	HK_JOB_TYPE_RAYCAST_QUERY,
	HK_JOB_TYPE_ANIMATION_SAMPLE_AND_COMBINE,
	HK_JOB_TYPE_ANIMATION_SAMPLE_AND_BLEND,
	HK_JOB_TYPE_ANIMATION_MAPPING,
	HK_JOB_TYPE_BEHAVIOR,
	HK_JOB_TYPE_CLOTH,
	HK_JOB_TYPE_DESTRUCTION,
	HK_JOB_TYPE_UNIT_TEST,
	HK_JOB_TYPE_CHARACTER_PROXY,
	HK_JOB_TYPE_VEHICLE,
	HK_JOB_TYPE_COLLIDE_STATIC_COMPOUND,
	HK_JOB_TYPE_HAVOK_MAX,
	HK_JOB_TYPE_USER_0 = HK_JOB_TYPE_HAVOK_MAX,
	HK_JOB_TYPE_MAX
};

enum hkJobSpuType
{
	HK_JOB_SPU_TYPE_INVALID,
	HK_JOB_SPU_TYPE_ENABLED,
	HK_JOB_SPU_TYPE_DISABLED
};

struct hkJob
{
	__declspec(align(16)) hkJobSubType m_jobSubType;
	hkEnum<hkJobType, hkUint8> m_jobType;
	hkEnum<hkJobSpuType, hkUint8> m_jobSpuType;
	hkUint16 m_size;
	hkInt16 m_threadAffinity;
};

struct hkJobQueueHwSetup
{
	enum CellRules
	{
		PPU_CAN_TAKE_SPU_TASKS,
		PPU_CANNOT_TAKE_SPU_TASKS
	};
	CellRules m_cellRules;

	hkBool m_noSpu;

	enum SpuSchedulePolicy
	{
		SEMAPHORE_WAIT_OR_SWITCH_ELF,
		RULE_BASED_QUIT_OR_TIMEOUT
	};
	SpuSchedulePolicy m_spuSchedulePolicy;

	int m_numCpuThreads;
	hkArray< hkArray<int> > m_threadIdsSharingCaches;
};

// Havok 2014.1 hkConfigThread.h
#define HK_MAX_NUM_THREADS 12

// Havok 2014.1 hkJobQueue.h
#define CUSTOM_JOB_TYPE_MAX 2
#define MAX_NUM_THREAD_TYPES CUSTOM_JOB_TYPE_MAX + 2 + 1
#define MAX_NUM_CPU_THREADS HK_MAX_NUM_THREADS
#define MAX_NUM_QUEUES MAX_NUM_THREAD_TYPES + HK_JOB_TYPE_MAX

class hkJobQueue
{
public:
	typedef int QueueIndex;

	enum { JOB_QUEUE_ENTRY_SIZE = 256 };

	struct JobQueueEntry : public hkJob
	{
		hkUchar m_data[JOB_QUEUE_ENTRY_SIZE - sizeof(hkJob)];
	};

	typedef hkQueue<JobQueueEntry> Queue;

	enum WaitPolicy
	{
		WAIT_UNTIL_ALL_WORK_COMPLETE,
		WAIT_INDEFINITELY
	};

	struct DynamicData
	{
		__declspec(align(16)) hkInt16 m_numActiveJobs[HK_JOB_TYPE_MAX];
		int m_masterThreadFinishingFlags;
		WaitPolicy m_waitPolicy;
		hkBool m_outOfMemory;
		hkUint16 m_numThreadsWaiting[MAX_NUM_THREAD_TYPES];
		Queue m_jobQueue[MAX_NUM_QUEUES];
	};

	enum JobPriority
	{
		JOB_HIGH_PRIORITY,
		JOB_LOW_PRIORITY,
	};

	enum JobPopFuncResult
	{
		POP_QUEUE_ENTRY,
		DO_NOT_POP_QUEUE_ENTRY
	};
	typedef JobPopFuncResult (__cdecl *JobPopFunc)(hkJobQueue& queue, DynamicData* data, JobQueueEntry& jobIn, JobQueueEntry& jobOut);

	enum JobCreationStatus
	{
		JOB_CREATED,
		NO_JOB_CREATED
	};

	struct JobQueueEntryInput
	{
		hkPadSpu<hkUint32> m_jobPriority;
		JobQueueEntry m_job;
	};
	typedef JobCreationStatus (__cdecl *FinishJobFunc)(hkJobQueue& queue, DynamicData* data, const JobQueueEntry& jobIn, JobQueueEntryInput& newJobCreatedOut);

	enum FinishJobFlag
	{
		FINISH_FLAG_NORMAL,
		FINISH_FLAG_JUST_CALL_FINISH_CALLBACK
	};

	void finishJob( const JobQueueEntry* oldJob, FinishJobFlag flag = FINISH_FLAG_NORMAL );

	void checkQueueAndReleaseOneWaitingThread( QueueIndex queueIndex, DynamicData* data );
	QueueIndex getQueueIndexForJob( const hkJob& job );
	DynamicData* lockQueue( char* dynamicDataStorage );
	void unlockQueue( DynamicData* dynamicDataStorage );

	__declspec(align(16)) hkCriticalSection m_criticalSection;
	DynamicData* m_data;
	JobPopFunc m_popJobFunc;
	FinishJobFunc m_finishJobFunc;
};

// src: PC_PDB_2019 0x1418f0030
void hkJobQueue::finishJob( const JobQueueEntry* oldJob, FinishJobFlag flag )
{
	HK_TIME_CODE_BLOCK("finishJob", 0);

	__declspec(align(16)) char dynamicDataStorage[sizeof(DynamicData)];
	DynamicData* data = lockQueue( dynamicDataStorage );
	{
		JobQueueEntryInput createdJob;
		if ( m_finishJobFunc( *this, data, *oldJob, createdJob ) == JOB_CREATED )
		{
			QueueIndex queueIndex = getQueueIndexForJob( createdJob.m_job );
			if ( createdJob.m_jobPriority == JOB_HIGH_PRIORITY )
			{
				data->m_jobQueue[queueIndex].enqueueInFront( createdJob.m_job );
			}
			else
			{
				data->m_jobQueue[queueIndex].enqueue( createdJob.m_job );
			}
			checkQueueAndReleaseOneWaitingThread( queueIndex, data );
		}
	}

	if ( flag == FINISH_FLAG_NORMAL )
	{
		data->m_numActiveJobs[ oldJob->m_jobType ]--;
	}

	unlockQueue( data );
}
}   // namespace f4m_1418f0030
#pragma pop_macro("CUSTOM_JOB_TYPE_MAX")
#pragma pop_macro("HK_MAX_NUM_THREADS")
#pragma pop_macro("HK_MONITOR_COMMAND_BEGIN_TIMER")
#pragma pop_macro("HK_MONITOR_COMMAND_END_TIMER")
#pragma pop_macro("HK_MONITOR_TYPE_TIMER")
#pragma pop_macro("HK_TIMER_BEGIN2")
#pragma pop_macro("HK_TIMER_END2")
#pragma pop_macro("HK_TIMER_INTERN")
#pragma pop_macro("HK_TIME_CODE_BLOCK")
#pragma pop_macro("MAX_NUM_CPU_THREADS")
#pragma pop_macro("MAX_NUM_QUEUES")
#pragma pop_macro("MAX_NUM_THREAD_TYPES")

// @f4 0x1418f0fe0
namespace f4m_1418f0fe0 {
// Hardware setup for the job queue: cell rules, the SPU switches, the CPU thread count and which threads share
// caches. Copying it copies each member; the nested arrays copy element by element.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

struct hkJobQueueHwSetup
{
    enum CellRules
    {
        PPU_CAN_TAKE_SPU_TASKS,
        PPU_CANNOT_TAKE_SPU_TASKS
    };

    enum SpuSchedulePolicy
    {
        SEMAPHORE_WAIT_OR_SWITCH_ELF,
        SPIN_WAIT,
        SPIN_WAIT_AND_SWITCH_ELF
    };

    hkJobQueueHwSetup& operator=(const hkJobQueueHwSetup& other);

    CellRules m_cellRules;
    hkBool m_noSpu;
    SpuSchedulePolicy m_spuSchedulePolicy;
    int m_numCpuThreads;
    hkArray<hkArray<int, ContainerHeap>, ContainerHeap> m_threadIdsSharingCaches;
};

// src: PC_PDB_2019 0x1418f0fe0
hkJobQueueHwSetup& hkJobQueueHwSetup::operator=(const hkJobQueueHwSetup& other)
{
    m_cellRules = other.m_cellRules;
    m_noSpu = other.m_noSpu;
    m_spuSchedulePolicy = other.m_spuSchedulePolicy;
    m_numCpuThreads = other.m_numCpuThreads;
    m_threadIdsSharingCaches = other.m_threadIdsSharingCaches;
    return *this;
}
}   // namespace f4m_1418f0fe0
