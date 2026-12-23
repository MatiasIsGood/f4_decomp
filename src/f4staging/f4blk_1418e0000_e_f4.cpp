// src/f4staging/f4blk_1418e0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418eef60
#pragma push_macro("CUSTOM_JOB_TYPE_MAX")
#pragma push_macro("HK_MAX_NUM_THREADS")
#pragma push_macro("MAX_NUM_CPU_THREADS")
#pragma push_macro("MAX_NUM_QUEUES")
#pragma push_macro("MAX_NUM_THREAD_TYPES")
namespace f4m_1418eef60 {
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
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION* section);

// Havok 2014.1 hkCriticalSection.h, hkWin32CriticalSection.inl
class hkCriticalSection
{
	public:

		hkCriticalSection( int spinCount = 0);
		inline ~hkCriticalSection();

	protected:

		_RTL_CRITICAL_SECTION m_section;
};

inline hkCriticalSection::~hkCriticalSection()
{
	DeleteCriticalSection(&m_section );
}

class hkSemaphoreBusyWait;
class hkSpuThreadPool;

// hkThreadNumber (HK_THREAD_LOCAL(int) in hkJobQueue.h); the symbol map has no name for it
extern hkThreadLocalData<int> DAT_145b07bd4;

// Havok 2014.1 hkConfigThread.h
#define HK_MAX_NUM_THREADS 12

// Havok 2014.1 hkJobQueue.h, hkQueue.h, only what this function uses.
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
	hkJob() {}

	__declspec(align(16)) hkJobSubType m_jobSubType;
	hkEnum<hkJobType, hkUint8> m_jobType;
	hkEnum<hkJobSpuType, hkUint8> m_jobSpuType;
	hkUint16 m_size;
	hkInt16 m_threadAffinity;
};

class hkExternalJobProfiler;

template <typename T>
class hkQueue
{
	public:

		hkQueue();
		~hkQueue();

		T* m_data;
		int m_capacity;
		int m_head;
		int m_tail;
		int m_elementsInUse;
};

struct hkJobQueueHwSetup
{
	hkJobQueueHwSetup();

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

struct hkJobQueueCinfo
{
	hkJobQueueHwSetup m_jobQueueHwSetup;
	int m_maxNumJobTypes;
};

class hkJobQueue
{
	public:

		#define	CUSTOM_JOB_TYPE_MAX 2
		#define MAX_NUM_THREAD_TYPES CUSTOM_JOB_TYPE_MAX + 2 + 1
		#define MAX_NUM_CPU_THREADS HK_MAX_NUM_THREADS
		#define MAX_NUM_QUEUES MAX_NUM_THREAD_TYPES + HK_JOB_TYPE_MAX

		typedef int QueueIndex;

		enum { JOB_QUEUE_ENTRY_SIZE = 256 };

		struct JobQueueEntry : public hkJob
		{
			JobQueueEntry() {}

			hkUchar m_data[ JOB_QUEUE_ENTRY_SIZE - sizeof(hkJob) ];
		};

		typedef hkQueue<JobQueueEntry> Queue;

		enum WaitPolicy
		{
			WAIT_UNTIL_ALL_WORK_COMPLETE,
			WAIT_INDEFINITELY
		};

		struct DynamicData
		{
			__forceinline void* __cdecl operator new(hk_size_t nbytes) { void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(DynamicData)); return obj; }

			__declspec(align(16)) hkInt16 m_numActiveJobs[HK_JOB_TYPE_MAX];
			int m_masterThreadFinishingFlags;
			WaitPolicy m_waitPolicy;
			hkBool m_outOfMemory;
			hkUint16 m_numThreadsWaiting[MAX_NUM_THREAD_TYPES];
			Queue m_jobQueue[MAX_NUM_QUEUES];
		};

		enum JobPopFuncResult
		{
			POP_QUEUE_ENTRY,
			DO_NOT_POP_QUEUE_ENTRY
		};

		typedef JobPopFuncResult (__cdecl *JobPopFunc)( hkJobQueue& queue, hkJobQueue::DynamicData* data, JobQueueEntry& jobIn, JobQueueEntry& jobOut );

		enum JobCreationStatus
		{
			JOB_CREATED,
			NO_JOB_CREATED
		};

		struct JobQueueEntryInput
		{
			hkPadSpu<hkUint32>	m_jobPriority;
			JobQueueEntry		m_job;
		};

		typedef JobCreationStatus (__cdecl *FinishJobFunc)( hkJobQueue& queue, DynamicData* data, const JobQueueEntry& jobIn, JobQueueEntryInput& newJobCreatedOut );

		enum JobStatus
		{
			JOB_INVALID = -1,
			GOT_NEXT_JOB,
			NO_JOBS_AVAILABLE,
			ALL_JOBS_FINISHED,
			JOBS_AVAILABLE_BUT_NOT_FOR_CURRENT_ELF,
			SPU_QUIT_ELF
		};

		typedef JobStatus (__cdecl *ProcessJobFunc)( hkJobQueue& jobQueue, JobQueueEntry& jobInOut );

		struct hkJobHandlerFuncs
		{
			ProcessJobFunc* m_processJobFuncs;
			int	m_numProcessJobFuncs;
			JobPopFunc m_popJobFunc;
			FinishJobFunc m_finishJobFunc;

			__forceinline void initProcessJobFuncs( ProcessJobFunc* processJobFuncs, int numProcessJobFuncs)
			{
				m_processJobFuncs = processJobFuncs;
				m_numProcessJobFuncs = numProcessJobFuncs;
			}
		};

	public:

		hkJobQueue( const hkJobQueueCinfo& cinfo );
		~hkJobQueue();

		void updateJobQueryRules();

	public:

		__declspec(align(16)) hkCriticalSection m_criticalSection;

		DynamicData* m_data;

		JobPopFunc m_popJobFunc;
		FinishJobFunc m_finishJobFunc;

	public:

		const int m_numJobTypes;

		int m_cpuCacheQueuesBegin;
		int m_cpuCustomQueuesBegin;
		int m_cpuTypesQueuesBegin;
		int m_numJobQueues;

		struct CustomJobType
		{
			hkJobType m_jobType;
			hkUint8 m_jobSubType;
			hkUint8 m_queueId;
		};

		CustomJobType m_customJobs[CUSTOM_JOB_TYPE_MAX];

		int m_numCustomJobs;
		int m_cpuSemaphoreBegin;
		int m_directMapSemaphoreEnd;
		int m_masterThreadQueue;

		hkJobQueueHwSetup m_hwSetup;

		hkBool m_queryRulesAreUpdated;

		hkSemaphoreBusyWait* m_queueSemaphores[ MAX_NUM_THREAD_TYPES ];
		int m_numQueueSemaphores;

		hkInt8 m_nextQueueToGet  [MAX_NUM_THREAD_TYPES][MAX_NUM_QUEUES + 2];

		hkInt8 m_cpuThreadIndexToSemaphoreIndex[ MAX_NUM_CPU_THREADS ];

		hkJobHandlerFuncs m_jobFuncs[HK_JOB_TYPE_MAX];

		hkSpuThreadPool* m_threadPool;

		struct CustomJobTypeSetup
		{
			hkJobType m_jobType;
			hkUint8 m_jobSubType;
			int m_threadId;
		};

		hkArray<CustomJobTypeSetup> m_customJobSetup;
		hkExternalJobProfiler* m_externalJobProfiler;
};

// File-static callbacks of hkJobQueue.cpp (no names in the symbol map)
hkJobQueue::JobPopFuncResult __cdecl FUN_1418f06f0( hkJobQueue& queue, hkJobQueue::DynamicData* data, hkJobQueue::JobQueueEntry& jobIn, hkJobQueue::JobQueueEntry& jobOut );
hkJobQueue::JobCreationStatus __cdecl FUN_1418f0710( hkJobQueue& queue, hkJobQueue::DynamicData* data, const hkJobQueue::JobQueueEntry& jobIn, hkJobQueue::JobQueueEntryInput& newJobCreatedOut );
hkJobQueue::JobPopFuncResult __cdecl FUN_1418f0730( hkJobQueue& queue, hkJobQueue::DynamicData* data, hkJobQueue::JobQueueEntry& jobIn, hkJobQueue::JobQueueEntry& jobOut );
hkJobQueue::JobCreationStatus __cdecl FUN_1418f0740( hkJobQueue& queue, hkJobQueue::DynamicData* data, const hkJobQueue::JobQueueEntry& jobIn, hkJobQueue::JobQueueEntryInput& newJobCreatedOut );

// Sets up the queue: shared data, per job type handlers and the default callbacks.
// src: PC_PDB_2019 0x1418eef60
hkJobQueue::hkJobQueue( const hkJobQueueCinfo& cinfo )
:	m_criticalSection(0)
,	m_numJobTypes(cinfo.m_maxNumJobTypes)
,	m_externalJobProfiler(0)
{
	DAT_145b07bd4.setData(0);

	m_data = new DynamicData;
	m_queryRulesAreUpdated = false;
	m_data->m_outOfMemory = false;
	m_data->m_waitPolicy = WAIT_UNTIL_ALL_WORK_COMPLETE;
	m_hwSetup = cinfo.m_jobQueueHwSetup;

	m_data->m_masterThreadFinishingFlags = 0;
	for (int i = 0; i < m_numJobTypes; i++)
	{
		m_jobFuncs[i].m_numProcessJobFuncs = 0;
		m_jobFuncs[i].m_processJobFuncs = 0;
		m_jobFuncs[i].m_popJobFunc = FUN_1418f0730;
		m_jobFuncs[i].m_finishJobFunc = FUN_1418f0740;
		m_data->m_numActiveJobs[i] = 0;
		m_data->m_masterThreadFinishingFlags |= (1 << i);
	}

	m_numQueueSemaphores = 0;
	m_threadPool = 0;
	m_popJobFunc = FUN_1418f06f0;
	m_finishJobFunc = FUN_1418f0710;

	for (int i = 0; i < MAX_NUM_THREAD_TYPES; i++)
	{
		m_queueSemaphores[i] = 0;
	}

	updateJobQueryRules();
}
}   // namespace f4m_1418eef60
#pragma pop_macro("CUSTOM_JOB_TYPE_MAX")
#pragma pop_macro("HK_MAX_NUM_THREADS")
#pragma pop_macro("MAX_NUM_CPU_THREADS")
#pragma pop_macro("MAX_NUM_QUEUES")
#pragma pop_macro("MAX_NUM_THREAD_TYPES")
