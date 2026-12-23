// src/f4staging/f4blk_1414b0000_c_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1414bcfc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_TIMER_BEGIN2")
#pragma push_macro("HK_TIMER_END2")
#pragma push_macro("HK_TIMER_NAMED_END2")
namespace f4m_1414bcfc0 {
// flags: /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpSolverData;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpEventDispatcher;
class hkPrimaryCommandDispatcher;
class hknpWorld;
class hkTask;

extern unsigned long DAT_145b02f18; // hkMonitorStream__m_instance

// src: Havok 2014.1.0 SDK, hkMonitorStream.h
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;

        __forceinline void setTime()
        {
            m_time0 = static_cast<hkUint32>(__rdtsc());
        }
    };

    static hkMonitorStream* getInstancePtr()
    {
        return static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    }

    __forceinline char* getEnd()
    {
        return m_end.val();
    }

    __forceinline char* getCapacityMinus16()
    {
        return m_capacityMinus16.val();
    }

    __forceinline hkBool memoryAvailable()
    {
        return getEnd() < getCapacityMinus16();
    }

    __forceinline void setEnd(char* ptr)
    {
        m_end = ptr;
    }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

// src: Havok 2014.1.0 SDK, hkMonitorStream.inl
#define HK_TIMER_BEGIN2(STREAM, NAME, OBJECT) { if ((STREAM).memoryAvailable()) { hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = "T" "t" NAME; h->setTime(); (STREAM).setEnd((char*)(h + 1)); } }
#define HK_TIMER_END2(STREAM) { if ((STREAM).memoryAvailable()) { hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = "E" "t"; h->setTime(); (STREAM).setEnd((char*)(h + 1)); } }
#define HK_TIMER_NAMED_END2(STREAM, NAME) { if ((STREAM).memoryAvailable()) { hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = "E" "t" NAME; h->setTime(); (STREAM).setEnd((char*)(h + 1)); } }


class hkTask : public hkReferencedObject
{
};

struct hknpPostSolveTask : public hkTask
{
    hknpWorld* m_world;
    hknpSolverData* m_solverData;
};

// src: Havok 2014.1.0 SDK, hkTaskGraph.h
struct hkTaskGraph
{
    struct TaskIdDiscriminant {};
    typedef hkHandle<hkUint16, 0xffff, TaskIdDiscriminant> TaskId;

    struct TaskInfo
    {
        hkRefPtr<hkTask> m_task;
        int m_multiplicity;
    };

    struct Dependency
    {
        TaskId m_parentId;
        TaskId m_childId;
    };

    __forceinline TaskId addTask(hkTask* task, int multiplicity = 1)
    {
        TaskId taskId(m_tasks.getSize());
        TaskInfo& taskInfo = m_tasks.expandOne();
        taskInfo.m_task = task;
        taskInfo.m_multiplicity = multiplicity;
        return taskId;
    }

    hkArray<TaskInfo, hkContainerHeapAllocator> m_tasks;
    hkArray<Dependency, hkContainerHeapAllocator> m_dependencies;
};

class hknpSimulation
{
public:
    virtual ~hknpSimulation();
    virtual void collide(hknpSimulationContext& simulationContext, hknpSolverData*& solverData) = 0;
    virtual void solve(hknpSimulationContext& simulationContext, hknpSolverData* solverData) = 0;
    virtual void checkConsistency(hknpWorld* world, int level);
};

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    uint8_t unk000[0x38];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpWriteAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

class hknpDeactivationManager
{
public:
    void clearAndTrackIslandForDeactivatingCaches();
};

class hknpEventDispatcher : public hkReferencedObject
{
public:
    void beginDispatch(hknpSolverData* solverData, hknpSimulationThreadContext* tl)
    {
        m_solverData = solverData;
        m_simulationThreadContext = tl;
    }

    void endDispatch()
    {
        m_solverData = 0;
        m_simulationThreadContext = 0;
    }

    uint8_t unk010[0x18 - 0x10];
    hknpSolverData* m_solverData;
    uint8_t unk020[0x28 - 0x20];
    hknpSimulationThreadContext* m_simulationThreadContext;
};

class hknpInternalCommandProcessor : public hkReferencedObject
{
public:
    void beginDispatch(hknpSolverData* solverData, hknpSimulationThreadContext* tl)
    {
        m_solverData = solverData;
        m_simulationThreadContext = tl;
    }

    void endDispatch()
    {
        m_solverData = 0;
        m_simulationThreadContext = 0;
    }

    uint8_t unk010[0x18 - 0x10];
    hknpSolverData* m_solverData;
    hknpSimulationThreadContext* m_simulationThreadContext;
};

class hknpSimulationContext
{
public:
    hknpSimulationThreadContext* getThreadContext();
    void dispatchPostCollideCommands(hkPrimaryCommandDispatcher* dispatcher, hknpEventDispatcher* eventDispatcher);

    hkTaskGraph* m_taskGraph;
};

class hknpSimulationThreadContext
{
public:
    hknpWorld* m_world;
};

class hknpSolverData
{
public:
    uint8_t unk000[0x150];
    hknpSimulationContext* m_simulationContext;
};

class hknpWorld
{
public:
    enum SimulationStage
    {
        SimulationStage_1 = 1,
        SimulationStage_8 = 8,
        SimulationStage_16 = 16,
        SimulationStage_32 = 32,
        SimulationStage_64 = 64
    };

    void generateSolveTasks(hknpSolverData*& solverData, hkTaskGraph* taskGraph);

    uint8_t unk000[0x168];
    hknpSimulation* m_simulation;
    uint8_t unk170[0x4a0 - 0x170];
    hknpDeactivationManager* m_deactivationManager;
    uint8_t unk4a8[0x598 - 0x4a8];
    hkPrimaryCommandDispatcher* m_commandDispatcher;
    uint8_t unk5a0[0x648 - 0x5a0];
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
    uint8_t unk658[0x668 - 0x658];
    hknpPostSolveTask* m_postSolveTask;
    hkEnum<SimulationStage, unsigned int> m_simulationStage;
    hknpSimulationContext* m_simulationContext;
    uint8_t unk680[0x690 - 0x680];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpWorldEx : public hknpWorld
{
public:
    void preSolve(hknpSolverData* solverData);
};

// src: PC_PDB_2019 0x1414bcfc0
void hknpWorld::generateSolveTasks(hknpSolverData*& solverData, hkTaskGraph* taskGraph)
{
    hknpWriteAccessGuard guard(m_threadSafetyCheck);

    hkMonitorStream* stream = hkMonitorStream::getInstancePtr();
    HK_TIMER_BEGIN2(*stream, "Solve", 0);

    switch (m_simulationStage)
    {
    case SimulationStage_8:
    {
        static_cast<hknpWorldEx*>(this)->preSolve(solverData);
        m_simulationStage = SimulationStage_16;
    }
    case SimulationStage_16:
    case SimulationStage_32:
    {
        m_deactivationManager->clearAndTrackIslandForDeactivatingCaches();

        hknpSimulationContext* simulationContext = solverData->m_simulationContext; // read again after calls; without it 741 bytes, with it 742
        hknpSimulationThreadContext* threadContext = simulationContext->getThreadContext();

        HK_TIMER_BEGIN2(*stream, "DispatchCommands", 0);

        m_eventDispatcher->beginDispatch(solverData, threadContext);
        m_internalPhysicsCommandDispatcher->beginDispatch(solverData, threadContext);

        m_simulationContext->dispatchPostCollideCommands(threadContext->m_world->m_commandDispatcher, m_eventDispatcher);

        m_internalPhysicsCommandDispatcher->endDispatch();
        m_eventDispatcher->endDispatch();

        HK_TIMER_END2(*stream);

        simulationContext->m_taskGraph = taskGraph;

        m_simulation->solve(*simulationContext, solverData);

        if (taskGraph->m_tasks.getSize() == 0)
        {
            m_postSolveTask->m_world = this;
            m_postSolveTask->m_solverData = solverData;
            taskGraph->addTask(m_postSolveTask);
            m_simulationStage = SimulationStage_64;
        }
        break;
    }
    case SimulationStage_64:
    {
        solverData = 0;
        m_simulationStage = SimulationStage_1;
        break;
    }
    default:
        break;
    }

    HK_TIMER_NAMED_END2(*stream, "Solve");
}
}   // namespace f4m_1414bcfc0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_TIMER_BEGIN2")
#pragma pop_macro("HK_TIMER_END2")
#pragma pop_macro("HK_TIMER_NAMED_END2")
