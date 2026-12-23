// src/f4staging/f4blk_141d70000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x141d732b0
namespace f4m_141d732b0 {
extern unsigned long DAT_145b02f18;
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

class hkMonitorStream {
public:
  struct Command {
    const char *m_commandAndMonitor;
  };
  struct TimerCommand : Command {
    hkUint32 m_time0;
    hkUint32 m_time1;
    __forceinline void setTime() { m_time0 = static_cast<hkUint32>(__rdtsc()); }
  };
  struct TimerBeginObjectNameCommand : TimerCommand {
    const char *m_objectName;
  };
  __forceinline hkBool32 memoryAvailable() const {
    return m_end < m_capacityMinus16;
  }
  __forceinline char *getEnd() { return m_end; }
  __forceinline void setEnd(char *ptr) { m_end = ptr; }
  static __forceinline hkMonitorStream &getInstance() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
  }
  static __forceinline hkMonitorStream *getInstancePtr() {
    return static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
  }

  char *m_start;
  char *m_end;
  char *m_capacity;
  char *m_capacityMinus16;
};

__forceinline void TimerIntern(hkMonitorStream &stream, const char *name) {
  if (stream.memoryAvailable()) {
    hkMonitorStream::TimerCommand *__restrict h =
        reinterpret_cast<hkMonitorStream::TimerCommand *>(stream.getEnd());
    h->m_commandAndMonitor = name;
    h->setTime();
    stream.setEnd(reinterpret_cast<char *>(h + 1));
  }
}
__forceinline void TimerBegin(const char *name) {
  hkMonitorStream &mStream = hkMonitorStream::getInstance();
  TimerIntern(mStream, name);
}
__forceinline void TimerEnd() {
  hkMonitorStream &mStream = hkMonitorStream::getInstance();
  TimerIntern(mStream, "Et");
}

class hkTimeFunctionHelper {
public:
  __forceinline hkTimeFunctionHelper(hkMonitorStream *stream, const char *name)
      : m_stream(stream) {
    TimerIntern(*stream, name);
  }
  __forceinline ~hkTimeFunctionHelper() { TimerIntern(*m_stream, "Et"); }
  hkMonitorStream *m_stream;
};

class hclOperator;
class hclWorld {
public:
  bool _reusingBuffers() const;
  void *_getNextAvailableBuffer();
};
class hclSimClothData {
public:
  struct OverridableSimulationInfo {
    char settings[0x1e];
    hkBool m_transferMotionEnabled;
  };
  struct TransferMotionData {
    int m_transformSetIndex;
    int m_transformIndex;
  };
  char simData[0x150];
  TransferMotionData m_transferMotionData;
};
class hclSimClothInstance : public hkReferencedObject {
public:
  const hclSimClothData::OverridableSimulationInfo &getSimulationInfo() const;
  const hclSimClothData *m_simClothData;
  hkArray<hkVector4f> m_particlePositions;
  hkArray<hkVector4f> m_previousPositions;
  char simulationState[0x120 - 0x38];
  hkTransformf m_worldFromModel;
};
class hclClothState {
public:
  char stateData[0x18];
  hkArray<int> m_operators;
};
class hclClothData : public hkReferencedObject {
public:
  hkStringPtr m_name;
  char simAndBufferData[0x48 - 0x18];
  hkArray<hclOperator *> m_operators;
  hkArray<hclClothState *> m_clothStateDatas;
};
class hclTransformSet : public hkReferencedObject {
public:
  hkArray<hkMatrix4f> m_transforms;
};
class hclOperatorExecutionData;
class hclClothInstance : public hkReferencedObject {
public:
  void setCurrentState(unsigned int state);
  void _preExecuteCloth(hclOperatorExecutionData &executionData);
  void _postExecuteCloth(hclOperatorExecutionData &executionData);
  const hclClothData *m_clothData;
  int m_currentState;
  hkArray<hclSimClothInstance *> m_simClothInstances;
  hkArray<void *> m_bufferSets;
  hkArray<hclTransformSet *> m_transformSets;
};
class hclOperatorExecutionData {
public:
  void *m_userData;
  hclWorld *m_world;
  hclClothInstance *m_clothInstance;
  void *m_buffer;
};
class hclOperatorDispatcher {
public:
  static void _dispatchCpu(const hclOperator *op,
                           const hclOperatorExecutionData &executionData);
};
class hclCharacterUtils {
public:
  static void resetPreviousTransferMotionTransform(
      hclClothInstance *clothInstance, hclSimClothInstance *simClothInstance);
  static void transferMotionPrevBufferOnly(
      hclSimClothInstance *simClothInstance, hkQsTransformf &previousLocation,
      hkQsTransformf &newLocation, float blendAmountTranslation,
      float blendAmountRotation);
};
extern void FUN_141871230(hkQsTransformf *self, const hkTransformf &transform);
extern hkUint64 FUN_141a772f0();
extern hkUint64 FUN_141a77300();
extern float FUN_141a77340(hkUint64 a, hkUint64 b);

namespace BSClothUtils {
class BSTransformSet : public hclTransformSet {
public:
  void BeginFrame(float afPreviousFrameRemainder, float afCurrentFrameReminder,
                  float afFrameDelta, float afStepLength,
                  unsigned int auiNumSteps);
  bool QClothSupportsLOD() const;
  void ResetPrediction();
  char boneAndPoseState[0x194 - 0x20];
  int eTargetLodLevel;
  int AnimateStateIndex;
  int SimulateStateIndex;
  int TransitionToSimulateStage;
  float fFrameDelta;
  float fStepLength;
  float fPreviousFrameRemainder;
  float fCurrentFrameRemainder;
  bool bFirstFrame;
  bool bFirstStep;
  bool bFirstStepInSimulate;
  bool bSettleOnTransitionToSim;
};
} // namespace BSClothUtils

struct ClothJobData {
  char jobState[0x10];
  hclOperatorExecutionData executionData;
  unsigned outputCount;
  float fElapsedTime;
  char rest[8];
};
extern ClothJobData *DAT_143851fa0;
extern unsigned DAT_143851fb8;
extern float DAT_146542c1c;

namespace BSClothJobs {
// src: PC_PDB_2019 0x141d732b0
void SolveClothJob(void *apData) {
  hkTimeFunctionHelper jobTimer(hkMonitorStream::getInstancePtr(),
                                "TtSolveClothJob");
  MemoryContext context(0x3a);
  ClothJobData &data = DAT_143851fa0[static_cast<int>(reinterpret_cast<hkLong>(apData))];
  unsigned uiNumSteps = 1;
  const hclClothData *clothData = data.executionData.m_clothInstance->m_clothData;
  int state = data.executionData.m_clothInstance->m_currentState;
  const hclClothState *clothState = clothData->m_clothStateDatas[state];
  BSClothUtils::BSTransformSet *transformSet =
      static_cast<BSClothUtils::BSTransformSet *>(
          data.executionData.m_clothInstance->m_transformSets[0]);
  if (transformSet->bSettleOnTransitionToSim &&
      transformSet->eTargetLodLevel == 1 &&
      transformSet->TransitionToSimulateStage != 0 &&
      transformSet->bFirstFrame && transformSet->bFirstStep) {
    uiNumSteps = DAT_143851fb8;
    transformSet->BeginFrame(0.0f, 0.0f, uiNumSteps * DAT_146542c1c,
                             DAT_146542c1c, uiNumSteps);
  }
  for (unsigned step = 0; step < uiNumSteps; ++step) {
    {
      hkTimeFunctionHelper switchTimer(hkMonitorStream::getInstancePtr(),
                                       "TtSwitchClothState");
      int targetLod = transformSet->eTargetLodLevel;
      if (transformSet->QClothSupportsLOD()) {
        if (targetLod == 0) {
          if (state == transformSet->SimulateStateIndex) {
            state = transformSet->AnimateStateIndex;
            data.executionData.m_clothInstance->setCurrentState(state);
            clothState = clothData->m_clothStateDatas[state];
            transformSet->ResetPrediction();
          }
          transformSet->TransitionToSimulateStage = 0;
        } else if (state == transformSet->AnimateStateIndex) {
          if (transformSet->TransitionToSimulateStage == -1) {
            transformSet->TransitionToSimulateStage = 0;
          } else if (transformSet->TransitionToSimulateStage == 0) {
            hclClothInstance *clothInstance = data.executionData.m_clothInstance;
            for (hclSimClothInstance **it = clothInstance->m_simClothInstances.begin(),
                                     **itEnd = clothInstance->m_simClothInstances.end();
                 it != itEnd; ++it) {
              hclSimClothInstance *simCloth = *it;
              simCloth->m_previousPositions = simCloth->m_particlePositions;
              hclCharacterUtils::resetPreviousTransferMotionTransform(
                  clothInstance, simCloth);
            }
            transformSet->TransitionToSimulateStage = 1;
          } else {
            transformSet->bFirstStepInSimulate = true;
            hclClothInstance *clothInstance = data.executionData.m_clothInstance;
            for (hclSimClothInstance **it = clothInstance->m_simClothInstances.begin(),
                                     **itEnd = clothInstance->m_simClothInstances.end();
                 it != itEnd; ++it) {
              hclSimClothInstance *simCloth = *it;
              if (simCloth->getSimulationInfo().m_transferMotionEnabled) {
                const hclSimClothData *simClothData = simCloth->m_simClothData;
                hclTransformSet *set = clothInstance->m_transformSets
                    [simClothData->m_transferMotionData.m_transformSetIndex];
                hkQsTransformf currentWorldFromModel;
                currentWorldFromModel.set4x4ColumnMajor(
                    &set->m_transforms[simClothData->m_transferMotionData
                                           .m_transformIndex](0, 0));
                hkQsTransformf previousWorldFromModel;
                FUN_141871230(&previousWorldFromModel,
                              simCloth->m_worldFromModel);
                hclCharacterUtils::transferMotionPrevBufferOnly(
                    simCloth, previousWorldFromModel, currentWorldFromModel,
                    1.0f, 1.0f);
              }
            }
            state = transformSet->SimulateStateIndex;
            data.executionData.m_clothInstance->setCurrentState(state);
            clothState = clothData->m_clothStateDatas[state];
            transformSet->TransitionToSimulateStage = 0;
          }
        }
      }
    }
    if (data.executionData.m_world->_reusingBuffers()) {
      data.executionData.m_buffer =
          data.executionData.m_world->_getNextAvailableBuffer();
      if (!data.executionData.m_buffer)
        continue;
    }
    hkUint64 startTicks = FUN_141a772f0();
    if (hkMonitorStream::getInstance().memoryAvailable()) {
      hkMonitorStream::TimerBeginObjectNameCommand *__restrict h =
          reinterpret_cast<hkMonitorStream::TimerBeginObjectNameCommand *>(
              hkMonitorStream::getInstance().getEnd());
      h->m_commandAndMonitor = "Ot";
      h->m_objectName =
          data.executionData.m_clothInstance->m_clothData->m_name.cString();
      h->setTime();
      hkMonitorStream::getInstance().setEnd(reinterpret_cast<char *>(h + 1));
    }
    data.executionData.m_clothInstance->_preExecuteCloth(data.executionData);
    TimerBegin("TtExecute Operators");
    for (const int *it = clothState->m_operators.begin(),
                   *itEnd = clothState->m_operators.end();
         it != itEnd; ++it)
      hclOperatorDispatcher::_dispatchCpu(clothData->m_operators[*it],
                                          data.executionData);
    TimerEnd();
    hkUint64 elapsedTicks = FUN_141a772f0() - startTicks;
    data.fElapsedTime = FUN_141a77340(elapsedTicks, FUN_141a77300());
    data.executionData.m_clothInstance->_postExecuteCloth(data.executionData);
    TimerEnd();
  }
}
} // namespace BSClothJobs
}   // namespace f4m_141d732b0
