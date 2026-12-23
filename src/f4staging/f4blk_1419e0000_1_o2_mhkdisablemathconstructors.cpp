// src/f4staging/f4blk_1419e0000_1_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x1419e19c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419e19c0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpSolverStepInfo;

// src: Havok 2014.1.0 SDK, Common/Base/Thread/Task/hkTask.h (class, the constructor, virtual functions)
class hkTask : public hkReferencedObject
{
public:
    hkTask() {}

    virtual void process() = 0;
    virtual void* getSpuElf();
    virtual void getName(hkStringBuf& nameOut, hkStringBuf* nodeAttributesOut = 0) const;
};

// src: Havok 2014.1.0 SDK, Common/Base/Thread/Task/hkTaskGraph.h (nested handle discriminant and Dependency)
struct hkTaskGraph
{
    struct TaskIdDiscriminant {};
    typedef hkHandle<unsigned short, 65535, TaskIdDiscriminant> TaskId;

    struct Dependency
    {
        TaskId m_parentId;
        TaskId m_childId;
    };
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/LocalArray/hkLocalArray.h (class, members)
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    hkLocalArray(int capacity);
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

// src: PDB 1.10.155 (class, the enumeration and its enumerators, members, the constructors)
struct hknpSolverSchedulerTaskData
{
    enum ProcessType
    {
        PROCESS_STEP_JACOBIAN_CONSTRAINT = 0,
        PROCESS_STEP_SUBINTEGRATE = 1,
        PROCESS_GC_INACTIVE_CACHES = 2,
        PROCESS_ADD_ACTIVE_BODY_PAIRS = 3
    };

    hknpSolverSchedulerTaskData();
    hknpSolverSchedulerTaskData(ProcessType processType, unsigned char grid, unsigned char gridEntryIndex, unsigned char cellA, unsigned char cellB);

    hkEnum<ProcessType, unsigned char> m_processType;
    unsigned char m_grid;
    unsigned char m_gridEntryIndex;
    unsigned char m_cellA;
    unsigned char m_cellB;
    unsigned char m_launchAB;
    unsigned short m_pad;
};

// src: PDB 1.10.155 0x1419e2280
inline hknpSolverSchedulerTaskData::hknpSolverSchedulerTaskData() {}

// src: PDB 1.10.155 0x1419e2250
inline hknpSolverSchedulerTaskData::hknpSolverSchedulerTaskData(ProcessType processType, unsigned char grid, unsigned char gridEntryIndex, unsigned char cellA, unsigned char cellB)
    : m_processType(processType), m_grid(grid), m_gridEntryIndex(gridEntryIndex), m_cellA(cellA), m_cellB(cellB), m_launchAB(0)
{
}

// src: PDB 1.10.155 (class, base, members, the constructors, virtual functions)
struct hknpSolverSchedulerTask : public hkTask
{
    hknpSolverSchedulerTask() {}
    hknpSolverSchedulerTask(hknpSolverStepInfo* solverStepInfo, hknpSolverSchedulerTaskData::ProcessType processType, unsigned char grid, unsigned char gridEntryIndex, unsigned char cellA, unsigned char cellB);

    virtual void process();
    virtual void getName(hkStringBuf& nameOut, hkStringBuf* nodeAttributesOut = 0) const;

    hknpSolverStepInfo* m_solverStepInfo;
    hknpSolverSchedulerTaskData m_data;
    unsigned char m_subStep;
    unsigned char m_microStep;
    unsigned char unknown022[0xe];
};

// src: PDB 1.10.155 0x1419e21e0
inline hknpSolverSchedulerTask::hknpSolverSchedulerTask(hknpSolverStepInfo* solverStepInfo, hknpSolverSchedulerTaskData::ProcessType processType, unsigned char grid, unsigned char gridEntryIndex, unsigned char cellA, unsigned char cellB)
    : m_solverStepInfo(solverStepInfo), m_subStep(0), m_microStep(0)
{
    new (&m_data) hknpSolverSchedulerTaskData(processType, grid, gridEntryIndex, cellA, cellB);
}

// src: PDB 1.10.155 0x1419e19c0
void createTask(hkArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>, hkContainerHeapAllocator>& lastTaskInCell, hkArray<hknpSolverSchedulerTask, hkContainerHeapAllocator>& tasks, hkLocalArray<hkTaskGraph::Dependency>& dependencies, hknpSolverStepInfo* solverStepInfo, hknpSolverSchedulerTaskData::ProcessType processType, unsigned char gridIndex, unsigned char linkIndex, unsigned char cellA, unsigned char cellB)
{
    hkTaskGraph::TaskId taskId(tasks.getSize());
    hkTask* task = ::new (&tasks.expandOne()) hknpSolverSchedulerTask(solverStepInfo, processType, gridIndex, linkIndex, cellA, cellB);

    if (lastTaskInCell[cellA].isValid())
    {
        hkTaskGraph::Dependency& dependency = dependencies.expandOne();
        dependency.m_parentId = lastTaskInCell[cellA];
        dependency.m_childId = taskId;
    }
    lastTaskInCell[cellA] = taskId;

    if (cellA != cellB)
    {
        if (lastTaskInCell[cellB].isValid())
        {
            hkTaskGraph::Dependency& dependency = dependencies.expandOne();
            dependency.m_parentId = lastTaskInCell[cellB];
            dependency.m_childId = taskId;
        }
    }
    lastTaskInCell[cellB] = taskId;
}
}   // namespace f4m_1419e19c0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
