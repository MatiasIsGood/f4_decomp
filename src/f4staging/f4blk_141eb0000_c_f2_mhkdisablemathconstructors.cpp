// src/f4staging/f4blk_141eb0000_c_f2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <math.h>

// @f4 0x141ebce50
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace f4m_141ebce50 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants DAT_143828450

extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];

class hkMonitorStream {
  struct TimerCommand {
    const char *m_command;
    unsigned m_time0, m_time1;
  };
  char *m_start, *m_end, *m_capacity, *m_capacityMinus16;

public:
  static hkMonitorStream &getInstance() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
  }
  void timer(const char *label) {
    if (m_end < m_capacityMinus16) {
      TimerCommand *command = reinterpret_cast<TimerCommand *>(m_end);
      command->m_command = label;
      command->m_time0 = static_cast<unsigned>(__rdtsc());
      m_end = reinterpret_cast<char *>(command + 1);
    }
  }
};

class hclSimClothInstance;
enum hclActionSpuDispatchId : int;
class hclAction : public hkReferencedObject {
public:
    virtual void apply(hclSimClothInstance*, float, hkVector4f*) const;
    virtual hclActionSpuDispatchId getSpuDispatchId() const;
    virtual hkBool isActive() const;
};
typedef hkArray<const hclAction*> Actions;
class hclSimClothData : public hkReferencedObject {
public:
    struct OverridableSimulationInfo {
        hkVector4f m_gravity;
        float m_globalDampingPerSecond, m_collisionTolerance;
        unsigned m_subSteps;
        hkBool m_pinchDetectionEnabled, m_landscapeCollisionEnabled, m_transferMotionEnabled;
    };
    struct TransferMotionData {
        unsigned m_transformSetIndex, m_transformIndex;
        hkBool m_transferTranslationMotion;
        float m_minTranslationSpeed, m_maxTranslationSpeed, m_minTranslationBlend, m_maxTranslationBlend;
        hkBool m_transferRotationMotion;
        float m_minRotationSpeed, m_maxRotationSpeed, m_minRotationBlend, m_maxRotationBlend;
    };
    char constraintsAndParticles[0xe8 - 0x10];
    Actions m_actions;
    char collisionSettings[0x150 - 0xf8];
    TransferMotionData m_transferMotionData;
};
class hclSimClothInstance : public hkReferencedObject {
public:
    const hclSimClothData* m_simClothData;
    hkArray<hkVector4f> m_particlePositions, m_particlePositionsPrevious;
    char collisionState[0x108 - 0x38];
    float m_lastTimeStepUsed, m_effectiveGlobalDampingInv;
    Actions m_actions;
    hkTransformf m_previousTransferWorldFromModel;
    hkVector4f* m_forceAccumulator;
    Actions m_allActions;
    char contactState[0x1cc - 0x178];
    int m_constraintStiffnessModelType;
    float m_slowMotionFactor;
    const hclSimClothData::OverridableSimulationInfo& getSimulationInfo() const;

    __forceinline void updateDamping(float step) {
        hkMonitorStream::getInstance().timer("TtUpdate Effective Damping");
        float damping = getSimulationInfo().m_globalDampingPerSecond;
        if (damping >= 1.0f) m_effectiveGlobalDampingInv = 0.0f;
        else if (damping == 0.0f) m_effectiveGlobalDampingInv = 1.0f;
        else m_effectiveGlobalDampingInv = powf(1.0f - damping, step);
        hkMonitorStream::getInstance().timer(DAT_142c630d0);
    }
    static __forceinline void collect(const Actions& actions, Actions& active) {
        for (int i = 0; i < actions.getSize(); ++i)
            if (actions[i]->isActive()) active.pushBack(actions[i]);
    }
};
class hclClothData : public hkReferencedObject {
public:
    char definitions[0x68 - 0x10];
    Actions m_actions;
};
class hclTransformSet : public hkReferencedObject {
public:
    hkArray<hkMatrix4f> m_transforms;
};
class hclClothInstance : public hkReferencedObject {
public:
    const hclClothData* m_clothData;
    unsigned m_currentState;
    float m_stateTiming;
    hkArray<hclSimClothInstance*> m_simClothInstances;
    hkArray<void*> m_buffers;
    hkArray<hclTransformSet*> m_transformSets;
    Actions m_actions;
};
class hclWorld : public hkReferencedObject {
public:
    hkArray<hclClothInstance*> m_clothInstances;
    hkArray<void*> m_worldCollidables;
    Actions m_actions;
};
class hclOperatorExecutionData {
public:
    float m_timestep;
    hclWorld* m_world;
    hclClothInstance* m_clothInstance;
};
class hclOperator : public hkReferencedObject {
    hkStringPtr m_name;
    unsigned m_operatorID;
};
class hclSimulateOperator : public hclOperator {
public:
    unsigned m_simClothIndex, m_subSteps;
    virtual void notifyPreExecution(const hclOperatorExecutionData& data) const;
};
// src: PC_PDB_2019 0x141ebce50
void hclSimulateOperator::notifyPreExecution(const hclOperatorExecutionData& data) const {
    hclSimClothInstance* sim = data.m_clothInstance->m_simClothInstances[m_simClothIndex];
    const float slowMotion = sim->m_constraintStiffnessModelType == 1 ? 1.0f : sim->m_slowMotionFactor;
    const unsigned overrideSteps = sim->getSimulationInfo().m_subSteps;
    const float step = data.m_timestep / (slowMotion * (overrideSteps ? overrideSteps : m_subSteps));
    if (sim->m_lastTimeStepUsed == 0.0f && sim->getSimulationInfo().m_transferMotionEnabled) {
        hclSimClothData::TransferMotionData transferMotionData = sim->m_simClothData->m_transferMotionData;
        hkMatrix4f worldFromModelMat;
        worldFromModelMat.setIdentity();
        worldFromModelMat = data.m_clothInstance->m_transformSets[transferMotionData.m_transformSetIndex]->m_transforms[transferMotionData.m_transformIndex];
        sim->m_previousTransferWorldFromModel.set4x4ColumnMajor(&worldFromModelMat(0, 0));
    }
    const float previousStep = sim->m_lastTimeStepUsed;
    if (previousStep != step) {
        if (previousStep == 0.0f) {
            sim->m_lastTimeStepUsed = step;
            sim->updateDamping(step);
        } else {
            hkMonitorStream::getInstance().timer("TtUpdate Particles Time Step");
            hkSimdFloat32 weight;
            weight.m_real = _mm_set1_ps(1.0f - step / previousStep);
            for (unsigned i = 0, count = sim->m_particlePositions.getSize(); i < count; ++i) {
                const hkVector4f& current = sim->m_particlePositions[i];
                const hkVector4f previous = sim->m_particlePositionsPrevious[i];
                hkVector4f updated;
                updated.setInterpolate(previous, current, weight);
                sim->m_particlePositionsPrevious[i] = updated;
            }
            sim->m_lastTimeStepUsed = step;
            hkMonitorStream::getInstance().timer(DAT_142c630d0);
            sim->updateDamping(step);
        }
    }
    sim->m_allActions.clear();
    Actions& active = sim->m_allActions;
    hclSimClothInstance::collect(data.m_world->m_actions, active);
    hclSimClothInstance::collect(data.m_clothInstance->m_clothData->m_actions, active);
    hclSimClothInstance::collect(sim->m_simClothData->m_actions, active);
    hclSimClothInstance::collect(data.m_clothInstance->m_actions, active);
    hclSimClothInstance::collect(sim->m_actions, active);
}
}   // namespace f4m_141ebce50
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
