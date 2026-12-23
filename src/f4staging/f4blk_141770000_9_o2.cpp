// src/f4staging/f4blk_141770000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141779030
namespace f4m_141779030 {
class hknpSimulationThreadContext;
class hknpSolverData;

class hknpSimulationContext
{
public:
	hknpSimulationThreadContext* getThreadContext();
	struct Shared { uint64_t unk00; int m_numThreads; }* m_shared;  // 00
};

class hknpMultithreadedSimulation
{
public:
	virtual void solve(hknpSimulationContext& simulationContext, hknpSolverData* solverData);
protected:
	void solveStage1(hknpSimulationThreadContext* tl, hknpSimulationContext& simulationContext, hknpSolverData* solverData);
	void solveStage2(hknpSimulationThreadContext* tl, hknpSimulationContext& simulationContext, hknpSolverData* solverData);
	int m_stage;  // 08
};

// src: PC_PDB_2019 0x141779030
void hknpMultithreadedSimulation::solve(hknpSimulationContext& simulationContext, hknpSolverData* solverData)
{
	hknpSimulationThreadContext* tl = simulationContext.getThreadContext();
	switch (m_stage) {
	case 3:
		solveStage1(tl, simulationContext, solverData);
		if (simulationContext.m_shared->m_numThreads != 0)
			break;
	case 4:
		solveStage2(tl, simulationContext, solverData);
		break;
	}
}
}   // namespace f4m_141779030

// @f4 0x1417790b0
namespace f4m_1417790b0 {
void FUN_14177bab0(void*, int, int);

void FUN_1417790b0(void* apArg1, void* apArg2, int apArg3)
{
    FUN_14177bab0(apArg2, apArg3, 0);
}
}   // namespace f4m_1417790b0

// @f4 0x141779f70
namespace f4m_141779f70 {
class hknpCollisionCacheManager;
class hknpSolverData;
class hknpThreadSafetyCheck {
public:
  void acquireReadAccess();
  void releaseReadAccess();
  struct Accessor {
    hknpThreadSafetyCheck &owner;
    Accessor(hknpThreadSafetyCheck &check) : owner(check) {
      owner.acquireReadAccess();
    }
    ~Accessor() { owner.releaseReadAccess(); }
  };
};
struct hknpWorld {
  char managers[288];
  struct ConstraintManager {
    char constraints[32];
    unsigned m_numAllocatedConstraints;
  } m_constraintManager;
  char collisionSetup[172];
  hknpCollisionCacheManager *m_collisionCacheManager;
  char dynamics[1176];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;
  unsigned getNumConstraints() const {
    hknpThreadSafetyCheck::Accessor read(m_threadSafetyCheck);
    unsigned count = m_constraintManager.m_numAllocatedConstraints;

    return count;
  }
};
class hknpSimulationThreadContext {
public:
  hkPadSpu<hknpWorld *> m_world;
};
class hkTask : public hkReferencedObject {
public:
  virtual void process() = 0;
};
struct hkTaskGraph {
  struct TaskInfo {
    hkRefPtr<hkTask> m_task;
    int m_multiplicity;
  };
  hkArray<TaskInfo> m_tasks;
  __forceinline unsigned short addTask(hkTask *task, int multiplicity) {
    unsigned short id = (unsigned short)m_tasks.getSize();
    TaskInfo &info = m_tasks.expandOne();
    info.m_task = task;
    info.m_multiplicity = multiplicity;
    return id;
  }
};
class hknpSimulationContext {
public:
  hkTaskGraph *m_taskGraph;
  int m_numCpuThreads;
};
class hknpNarrowPhaseTask : public hkTask {
public:
  char taskState[274];
  hkBool m_waitForCacheDeactivation;
};
class hknpPrepare2ndRoundNarrowPhaseTask : public hkTask {
public:
  char taskState[72];
  hkBool m_runningInParallelWithFirstRound;
};
class hknpMultithreadedSimulation {
  void *dispatch;
  int m_nextStage;
  char collisionStreams[324];
  hknpSolverData *m_solverData;
  hkRefPtr<hkTask> m_prepareNarrowPhaseTask, m_narrowPhaseTask;
  hkRefPtr<hknpPrepare2ndRoundNarrowPhaseTask> m_prepare2ndRoundNarrowPhaseTask;
  hkRefPtr<hknpNarrowPhaseTask> m_2ndRoundNarrowPhaseTask;
  hkRefPtr<hkTask> m_prepareConstraintsTask, m_buildConstraintsTask,
      m_2ndRoundBuildConstraintsTask;

protected:
  hknpSolverData *collideStage2(const hknpSimulationThreadContext &,
                                hknpSimulationContext &);
  hknpSolverData *collideStage3(const hknpSimulationThreadContext &,
                                hknpSimulationContext &);
  void processNarrowPhaseResults(hknpSimulationContext &,
                                 hknpCollisionCacheManager &, hknpSolverData &);
};

// src: PC_PDB_2019 0x141779f70
hknpSolverData *hknpMultithreadedSimulation::collideStage2(
    const hknpSimulationThreadContext &threadContext,
    hknpSimulationContext &simulationContext) {
  if (!m_2ndRoundNarrowPhaseTask->m_waitForCacheDeactivation) {
    m_nextStage = 2;
    return collideStage3(threadContext, simulationContext);
  }
  processNarrowPhaseResults(simulationContext,
                            *threadContext.m_world->m_collisionCacheManager,
                            *m_solverData);
  m_prepare2ndRoundNarrowPhaseTask->m_runningInParallelWithFirstRound = false;
  m_prepare2ndRoundNarrowPhaseTask->process();
  int numThreads = simulationContext.m_numCpuThreads;
  simulationContext.m_taskGraph->addTask(m_2ndRoundNarrowPhaseTask.val(),
                                         numThreads);
  if (m_prepareConstraintsTask) {
    int count = hkMath::min2(numThreads,
                             int(threadContext.m_world->getNumConstraints()));
    if (count)
      simulationContext.m_taskGraph->addTask(
          m_2ndRoundBuildConstraintsTask.val(), count);
  }
  m_nextStage = 2;
  return m_solverData;
}
}   // namespace f4m_141779f70
