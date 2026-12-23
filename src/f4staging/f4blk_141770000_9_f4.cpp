// src/f4staging/f4blk_141770000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x1417790d0
namespace f4m_1417790d0 {
extern unsigned long DAT_145b02f18;   // hkMonitorStream thread-local slot
extern const char DAT_142c630d0[];    // timer end command

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;

        __forceinline void setTime() { m_time0 = hkUint32(__rdtsc()); }
    };

    static __forceinline hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18)); }
    __forceinline bool memoryAvailable() const { return m_end < m_capacityMinus16; }
    __forceinline char* getEnd() { return m_end; }
    __forceinline void setEnd(char* e) { m_end = e; }

    __forceinline void timerCommand(const char* name)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(getEnd());
            h->m_commandAndMonitor = name;
            h->setTime();
            setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

class hkThreadLocalBlockStreamAllocator;

class hkBlockStreamBase
{
public:
    class Stream
    {
    public:
        void initBlockStream(hkThreadLocalBlockStreamAllocator* tlAllocator, bool zeroNewBlocks);

        hkUint8 m_data[0x100];
    };
};

struct hknpBodyIdPair
{
    hkUint32 m_bodyA;
    hkUint32 m_bodyB;
};

template <typename T>
class hkBlockStream : public hkBlockStreamBase::Stream
{
};

class hkTask : public hkReferencedObject
{
public:
    virtual void process() = 0;
};

class hkTaskGraph
{
public:
    struct NodeIdTag;
    typedef hkHandle<hkUint16, 0xffff, NodeIdTag> NodeId;

    enum
    {
        INVALID_NODE_ID = 0xffff
    };

    struct Node
    {
        hkRefPtr<hkTask> m_task;
        int m_multiplicity;
    };

    struct Dependency
    {
        NodeId m_parent;
        NodeId m_child;
    };

    __forceinline NodeId addNode(hkTask* task, int multiplicity = 1)
    {
        const NodeId id = NodeId(m_nodes.getSize());
        Node& node = m_nodes.expandOne();
        node.m_task = task;
        node.m_multiplicity = multiplicity;
        return id;
    }

    __forceinline void addDependency(NodeId parent, NodeId child)
    {
        Dependency& dependency = m_dependencies.expandOne();
        dependency.m_parent = parent;
        dependency.m_child = child;
    }

    hkArray<Node> m_nodes;
    hkArray<Dependency> m_dependencies;
};

class hknpSimulationContext;
class hknpMultithreadedSimulation;
class hknpSolverData;
class hknpWorld;

class hknpConstraintAtomSolverSetup
{
public:
    struct ConstraintStates
    {
        hkUint8 m_data[0x18];
    };

    struct ConstraintGroups
    {
        hkUint8 m_data[0x10];
    };
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    hkUint64 m_data;
};

class hknpThreadSafetyReadScope
{
public:
    __forceinline hknpThreadSafetyReadScope(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    __forceinline ~hknpThreadSafetyReadScope() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

class hknpBroadPhase
{
public:
    struct BuildResult
    {
        hkTaskGraph::NodeId m_pairsNodeId;
    };

    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual BuildResult buildTaskGraph(hknpWorld* world, hknpSimulationContext& simulationContext,
        hkBlockStream<hknpBodyIdPair>* newPairs, hkTaskGraph* taskGraph);
};

class hknpWorld
{
public:
    __forceinline int getNumConstraints()
    {
        hknpThreadSafetyReadScope scope(m_threadSafetyCheck);
        return m_numConstraints;
    }

    hkUint8 m_data0[0x140];
    int m_numConstraints;
    hkUint8 m_data1[0x178 - 0x144];
    hknpBroadPhase* m_broadPhase;
    hkUint8 m_data2[0x690 - 0x180];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpSimulationThreadContext
{
public:
    hknpWorld* m_world;
    hkUint8 m_data0[0x270 - 0x8];
    hkThreadLocalBlockStreamAllocator* m_tempAllocator;
};

class hknpSimulationContext
{
public:
    hkTaskGraph* m_taskGraph;
    int m_numCpuThreads;
    int m_numSpuThreads;
};

class hknpPrepareNarrowPhaseTask : public hkTask
{
public:
    hknpPrepareNarrowPhaseTask(hknpSimulationContext& simulationContext, hknpMultithreadedSimulation* simulation);
    virtual void process();

    hkUint8 m_data[0x20 - 0x10];
};

class hknpNarrowPhaseTask : public hkTask
{
public:
    enum InputType
    {
        INPUT_NEW_PAIRS,
        INPUT_EXISTING_PAIRS,
    };

    struct SubTask
    {
        hkUint8 m_data[0x10];
    };

    struct GridEntries
    {
        __forceinline GridEntries() : m_entries(0) {}

        void* m_entries;
    };

    __forceinline hknpNarrowPhaseTask(InputType inputType) : m_inputType(inputType), m_runOnPpu(true) {}
    virtual void process();

    hkUint8 m_sharedData[0xc0 - 0x10];
    InputType m_inputType;
    hkArray<SubTask> m_existingPairsSubTasks;
    hkArray<SubTask> m_newPairSubTasks;
    hkUint8 m_data0[0xf8 - 0xe8];
    hkArray<SubTask> m_threadOutputs;
    hkUint8 m_data1[0x121 - 0x108];
    hkBool m_runOnPpu;
    hkUint8 m_data2[0x128 - 0x122];
    GridEntries m_cacheGridIn;
    GridEntries m_cacheGridIn2;
    hkUint8 m_data3[0x148 - 0x138];
    GridEntries m_cacheGridOut;
    GridEntries m_inactiveCacheGridOut;
    hkUint8 m_data4[0x160 - 0x158];
};

class hknpPrepareConstraintsTask : public hkTask
{
public:
    hknpPrepareConstraintsTask(hknpSimulationContext& simulationContext, hknpConstraintAtomSolverSetup::ConstraintStates* states,
        hknpConstraintAtomSolverSetup::ConstraintGroups* groups);
    virtual void process();

    hkUint8 m_data[0x30 - 0x10];
};

class hknpPrepare2ndRoundNarrowPhaseTask : public hkTask
{
public:
    hknpPrepare2ndRoundNarrowPhaseTask(hknpSimulationContext& simulationContext, hkBlockStream<hknpBodyIdPair>& newPairs,
        hknpConstraintAtomSolverSetup::ConstraintStates* states, hknpConstraintAtomSolverSetup::ConstraintGroups* groups);
    void setOutputTasks(hknpNarrowPhaseTask* narrowPhaseTask, hknpNarrowPhaseTask* secondRoundNarrowPhaseTask);
    virtual void process();

    hkUint8 m_data[0x60 - 0x10];
};

class hknpBuildConstraintJacobiansTask : public hkTask
{
public:
    enum InputType
    {
        INPUT_ACTIVE,
        INPUT_REACTIVATED,
    };

    hknpBuildConstraintJacobiansTask(InputType inputType, hknpSimulationContext& simulationContext,
        const hknpConstraintAtomSolverSetup::ConstraintStates* states, const hknpConstraintAtomSolverSetup::ConstraintGroups* groups,
        hknpSolverData** solverData);
    virtual void process();

    hkUint8 m_data[0x40 - 0x10];
};

class hknpMultithreadedSimulation
{
public:
    enum Stage
    {
        STAGE_COLLIDE_1,
        STAGE_COLLIDE_2,
    };

protected:
    hknpSolverData* collideStage1(const hknpSimulationThreadContext& threadContext, hknpSimulationContext& simulationContext);

public:
    hkUint8 m_data0[8];
    Stage m_nextStage;
    hkUint32 m_padding;
    hkBlockStream<hknpBodyIdPair> m_newBroadPhasePairs;
    hknpConstraintAtomSolverSetup::ConstraintStates m_constraintStates;
    hknpConstraintAtomSolverSetup::ConstraintGroups m_activeConstraintGroups;
    hknpConstraintAtomSolverSetup::ConstraintGroups m_reactivatedConstraintGroups;
    hkUint8 m_data1[0x150 - 0x148];
    hknpSolverData* m_solverData;
    hkRefPtr<hknpPrepareNarrowPhaseTask> m_prepareNarrowPhaseTask;
    hkRefPtr<hknpNarrowPhaseTask> m_narrowPhaseTask;
    hkRefPtr<hknpPrepare2ndRoundNarrowPhaseTask> m_prepare2ndRoundNarrowPhaseTask;
    hkRefPtr<hknpNarrowPhaseTask> m_2ndRoundNarrowPhaseTask;
    hkRefPtr<hknpPrepareConstraintsTask> m_prepareConstraintsTask;
    hkRefPtr<hknpBuildConstraintJacobiansTask> m_buildConstraintsTask;
    hkRefPtr<hknpBuildConstraintJacobiansTask> m_2ndRoundBuildConstraintsTask;
};

// src: PC_PDB_2019 0x1417790d0
hknpSolverData* hknpMultithreadedSimulation::collideStage1(const hknpSimulationThreadContext& threadContext, hknpSimulationContext& simulationContext)
{
    hkMonitorStream& timerStream = hkMonitorStream::getInstance();
    hknpWorld* world = threadContext.m_world;
    timerStream.timerCommand("TtBuildTaskGraph");

    m_prepareNarrowPhaseTask.setAndDontIncrementRefCount(new hknpPrepareNarrowPhaseTask(simulationContext, this));
    const hkTaskGraph::NodeId prepareNarrowPhaseId = simulationContext.m_taskGraph->addNode(m_prepareNarrowPhaseTask);

    m_newBroadPhasePairs.initBlockStream(threadContext.m_tempAllocator, false);

    const hkTaskGraph::NodeId broadPhaseId = world->m_broadPhase->buildTaskGraph(world, simulationContext,
        &m_newBroadPhasePairs, simulationContext.m_taskGraph).m_pairsNodeId;

    hkTaskGraph::NodeId prepareConstraintsId = hkTaskGraph::NodeId::invalid();
    if (world->getNumConstraints())
    {
        m_prepareConstraintsTask.setAndDontIncrementRefCount(
            new hknpPrepareConstraintsTask(simulationContext, &m_constraintStates, &m_activeConstraintGroups));
        prepareConstraintsId = simulationContext.m_taskGraph->addNode(m_prepareConstraintsTask);
    }

    m_prepare2ndRoundNarrowPhaseTask.setAndDontIncrementRefCount(new hknpPrepare2ndRoundNarrowPhaseTask(simulationContext,
        m_newBroadPhasePairs, &m_constraintStates, &m_reactivatedConstraintGroups));
    const hkTaskGraph::NodeId prepare2ndRoundId = simulationContext.m_taskGraph->addNode(m_prepare2ndRoundNarrowPhaseTask);

    simulationContext.m_taskGraph->addDependency(broadPhaseId, prepare2ndRoundId);
    simulationContext.m_taskGraph->addDependency(prepareNarrowPhaseId, prepare2ndRoundId);
    if (prepareConstraintsId.isValid())
    {
        simulationContext.m_taskGraph->addDependency(prepareConstraintsId, prepare2ndRoundId);
    }

    const int numThreads = simulationContext.m_numCpuThreads;

    m_narrowPhaseTask.setAndDontIncrementRefCount(new hknpNarrowPhaseTask(hknpNarrowPhaseTask::INPUT_EXISTING_PAIRS));
    const hkTaskGraph::NodeId narrowPhaseId = simulationContext.m_taskGraph->addNode(m_narrowPhaseTask, numThreads);
    simulationContext.m_taskGraph->addDependency(prepareNarrowPhaseId, narrowPhaseId);

    m_2ndRoundNarrowPhaseTask.setAndDontIncrementRefCount(new hknpNarrowPhaseTask(hknpNarrowPhaseTask::INPUT_NEW_PAIRS));
    const hkTaskGraph::NodeId narrowPhase2Id = simulationContext.m_taskGraph->addNode(m_2ndRoundNarrowPhaseTask, numThreads);
    simulationContext.m_taskGraph->addDependency(prepare2ndRoundId, narrowPhase2Id);

    m_prepare2ndRoundNarrowPhaseTask->setOutputTasks(m_2ndRoundNarrowPhaseTask, 0);

    if (world->getNumConstraints())
    {
        const int numBuildThreads = hkMath::min2(simulationContext.m_numCpuThreads, world->getNumConstraints());

        m_buildConstraintsTask.setAndDontIncrementRefCount(new hknpBuildConstraintJacobiansTask(
            hknpBuildConstraintJacobiansTask::INPUT_ACTIVE, simulationContext, &m_constraintStates, &m_activeConstraintGroups, &m_solverData));
        const hkTaskGraph::NodeId buildId = simulationContext.m_taskGraph->addNode(m_buildConstraintsTask, numBuildThreads);
        simulationContext.m_taskGraph->addDependency(prepareConstraintsId, buildId);
        simulationContext.m_taskGraph->addDependency(prepareNarrowPhaseId, buildId);

        m_2ndRoundBuildConstraintsTask.setAndDontIncrementRefCount(new hknpBuildConstraintJacobiansTask(
            hknpBuildConstraintJacobiansTask::INPUT_REACTIVATED, simulationContext, &m_constraintStates, &m_reactivatedConstraintGroups, &m_solverData));
        const hkTaskGraph::NodeId build2Id = simulationContext.m_taskGraph->addNode(m_2ndRoundBuildConstraintsTask, numBuildThreads);
        simulationContext.m_taskGraph->addDependency(prepare2ndRoundId, build2Id);
    }

    timerStream.timerCommand(DAT_142c630d0);
    m_nextStage = STAGE_COLLIDE_2;
    return 0;
}
}   // namespace f4m_1417790d0
