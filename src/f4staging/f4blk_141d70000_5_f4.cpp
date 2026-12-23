// src/f4staging/f4blk_141d70000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141d758f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141d758f0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long dwMilliseconds);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* hSemaphore, long lReleaseCount, long* lpPreviousCount);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);

struct hknpStepInput;
class hknpSolverData;

class hknpWorld
{
public:
    void generateCollideTasks(const hknpStepInput& stepInput, struct hkTaskGraph* taskGraph, hknpSolverData*& solverData);
};

class hkTask : public hkReferencedObject
{
public:
    virtual void process() = 0;
};

struct hkTaskGraph
{
    struct TaskInfo
    {
        hkRefPtr<hkTask> m_task;
        int m_numSubTasks;
        int m_flags;
    };

    struct Dependency
    {
        int m_parent;
        int m_child;
    };

    hkArray<TaskInfo, hkContainerHeapAllocator> m_tasks;
    hkArray<Dependency, hkContainerHeapAllocator> m_dependencies;
};

namespace BSJobs
{
    class JobList
    {
    public:
        void AddJob(void(__cdecl* apFunc)(void*), void* apData, const char* apName);
        void Submit(JobList* apNext, bool abWait);
        void Reset();
    };
}

struct bhkTaskSchedule_141d758f0;
void FUN_141d77490(bhkTaskSchedule_141d758f0* apThis, hkTaskGraph* apGraph);
void FUN_141b0ed40(bhkTaskSchedule_141d758f0* apThis);
void FUN_141b50520(BSJobs::JobList* apJobList);

struct bhkTaskSchedule_141d758f0
{
    uint64_t m_scrap[4];
    uint32_t m_maxThreads;
    uint32_t m_jobCount;
    uint32_t m_semaphoreCount;

    bhkTaskSchedule_141d758f0(hkTaskGraph& arGraph)
    {
        FUN_141d77490(this, &arGraph);
    }

    ~bhkTaskSchedule_141d758f0()
    {
        FUN_141b0ed40(this);
    }
};

struct bhkMultithreadedSystem_141d758f0
{
    uint64_t m_unk[7];
    void* m_eventHandle;
};

extern void* DAT_146542cb0;
extern bhkMultithreadedSystem_141d758f0* DAT_1459db6b0;
extern void DAT_141d73240(void*);

struct StepFunctor_141d758f0
{
    hknpWorld* m_world;
    const hknpStepInput* m_stepInput;
    hknpSolverData** m_solverData;

    void operator()(hkTaskGraph& arGraph) const
    {
        m_world->generateCollideTasks(*m_stepInput, &arGraph, *m_solverData);
    }
};

// src: PC_PDB_2019 0x141d758f0
void FUN_141d758f0(hkTaskGraph& arGraph, BSJobs::JobList* apJobList, unsigned int aTotalThreads, bool abThread, const StepFunctor_141d758f0& aFunctor)
{
    bool bDone;
    do
    {
        aFunctor(arGraph);
        int taskCount = arGraph.m_tasks.getSize();
        bDone = (taskCount == 0);
        if (!bDone)
        {
            if (taskCount == 1 && arGraph.m_tasks[0].m_numSubTasks == 1)
            {
                arGraph.m_tasks[0].m_task->process();
            }
            else
            {
                bhkTaskSchedule_141d758f0 schedule(arGraph);
                FUN_141b50520(apJobList);
                uint32_t numThreads = schedule.m_maxThreads;
                if (aTotalThreads < numThreads)
                {
                    numThreads = aTotalThreads;
                }
                uint32_t numJobs = abThread ? numThreads : 0;
                schedule.m_jobCount = numJobs;
                if (numJobs != 0)
                {
                    while (WaitForSingleObject(DAT_146542cb0, 0) != 0x102u)
                    {
                    }
                    ReleaseSemaphore(DAT_146542cb0, static_cast<long>(schedule.m_semaphoreCount), 0);
                }
                for (uint32_t i = 0; i < numThreads; ++i)
                {
                    apJobList->AddJob(DAT_141d73240, &schedule, 0);
                }
                apJobList->Submit(0, !abThread);
                WaitForSingleObjectEx(DAT_1459db6b0->m_eventHandle, 0xFFFFFFFFu, 0);
            }
        }
        arGraph.m_tasks.clear();
        arGraph.m_dependencies.clear();
    } while (!bDone);
}
}   // namespace f4m_141d758f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
