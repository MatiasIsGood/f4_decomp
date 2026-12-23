// src/f4staging/f4blk_141f90000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f9a520
#pragma push_macro("g_vectorfConstants")
namespace f4m_141f9a520 {
#define g_vectorfConstants DAT_143828450

struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {};
struct hknpMotionId : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
struct hknpBody {
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const void* m_shape;
    hkUint16 m_aabb[8];
    hknpBodyId m_id, m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned m_broadPhaseId;
    unsigned char m_collisionProperties[24];
    hkUlong m_userData;
};
struct hknpMotion {
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkUint16 m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    unsigned m_solverId;
    hkUint16 m_linearVelocityCage[3], m_integrationFactor, m_motionPropertiesId;
    hkUint16 m_maxLinearAccelerationDistancePerStep, m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex, m_spaceSplitterWeight;
    hkVector4f m_linearVelocity, m_angularVelocity, m_previousStepLinearVelocity,
        m_previousStepAngularVelocity;
};
struct hknpMotionProperties {
    char m_deactivationSettings[24];
    float m_linearDamping, m_angularDamping;
    char m_stabilizationSettings[32];
};
struct hknpMotionPropertiesLibrary {
    char m_signals[40];
    hkArray<hknpMotionProperties> m_entries;
};
class hknpThreadSafetyCheck {
  public:
    template <int Mode> struct Accessor;
    void acquireReadAccess();
    void releaseReadAccess();
};
template <int Mode> struct hknpThreadSafetyCheck::Accessor {
    hknpThreadSafetyCheck& m_owner;
    Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
    ~Accessor() { m_owner.releaseReadAccess(); }
};
struct hknpBodyManager {
    void* m_world;
    void* m_motionManager;
    hkArray<hknpBody> m_bodies;
    char m_state[168];
    const hknpBody& getBody(hknpBodyId id) const { return m_bodies[int(id.value())]; }
};
struct hknpMotionManager {
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion> m_motions;
    const hknpMotion& getMotion(hknpMotionId id) const { return m_motions[int(id.value())]; }
};
struct hknpWorld {
    char m_referenceObject[16];
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    char m_simulationState[1248];
    hknpMotionPropertiesLibrary* m_motionPropertiesLibrary;
    char m_worldSettings[184];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    __forceinline const hknpBody& getBody(hknpBodyId id) const {
        hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
        const hknpBody& body = m_bodyManager.getBody(id);
        return body;
    }
    __forceinline const hknpMotion& getMotion(hknpMotionId id) const {
        hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
        const hknpMotion& motion = m_motionManager.getMotion(id);
        return motion;
    }
    __forceinline const hknpMotion& getBodyMotion(hknpBodyId id) const {
        return getMotion(getBody(id).m_motionId);
    }
    __forceinline const hknpMotionPropertiesLibrary& getMotionPropertiesLibrary() const {
        hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
        const hknpMotionPropertiesLibrary& props = *m_motionPropertiesLibrary;
        return props;
    }
};

struct hkpVelocityAccumulator {
    char m_contextData[16];
    hkVector4f m_linearVel, m_angularVel, m_invMasses;
    hkRotationf m_coreFromWorld;
    hkVector4f m_scratch3;
};
struct hkpVehicleFrictionSolverAxleParams {
    hkVector4f m_contactPointWs, m_constraintNormalWs, m_forwardDirWs;
    hkpVelocityAccumulator* m_groundObject;
    hkpVelocityAccumulator* m_groundObjectAtLastIntegration;
    float m_frictionCoefficient, m_viscosityFrictionCoefficient, m_maxFrictionCoefficient;
    float m_wheelDownForce, m_forwardForce, m_slipVelocityFactor;
    hkBool m_wheelFixed;
};
struct hkpVehicleFrictionSolverParams {
    hkpVehicleFrictionSolverAxleParams m_axleParams[2];
};
class hknpVehicleInstance {
    char m_action[32];
    hknpWorld* m_world;

  protected:
    void applyDampingToAxleAccumulators(float, hknpBodyId*, hkpVehicleFrictionSolverParams&, hkVector4f*,
                                        hkVector4f*);
};

// src: PC_PDB_2019 0x141f9a520
void hknpVehicleInstance::applyDampingToAxleAccumulators(float dt, hknpBodyId* groundBodyIds,
                                                         hkpVehicleFrictionSolverParams& frictionParams,
                                                         hkVector4f* originalLinearVels,
                                                         hkVector4f* originalAngularVels) {
    hkSimdFloat32 zero;
    zero.setZero();
    const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    const hkSimdFloat32 time = hkSimdFloat32::fromFloat(dt);
    if (groundBodyIds[0].isValid() && m_world->getBodyMotion(groundBodyIds[0]).m_solverId) {
        const hknpMotion& motion = m_world->getBodyMotion(groundBodyIds[0]);
        const hknpMotionProperties& props =
            m_world->getMotionPropertiesLibrary().m_entries[motion.m_motionPropertiesId];
        hkSimdFloat32 linear, angular;
        linear.setMax(zero, one - time * hkSimdFloat32::fromFloat(props.m_linearDamping));
        angular.setMax(zero, one - time * hkSimdFloat32::fromFloat(props.m_angularDamping));
        hkpVelocityAccumulator* acc = frictionParams.m_axleParams[0].m_groundObject;
        acc->m_linearVel.mul(linear);
        acc->m_angularVel.mul(angular);
        originalLinearVels[0] = acc->m_linearVel;
        originalAngularVels[0] = acc->m_angularVel;
        acc->m_angularVel._setRotatedDir(acc->m_coreFromWorld, acc->m_angularVel);
    }
    if (groundBodyIds[1].isValid() && !(m_world->getBody(groundBodyIds[1]).m_flags & 1) &&
        groundBodyIds[1] != groundBodyIds[0]) {
        const hknpMotion& motion = m_world->getBodyMotion(groundBodyIds[1]);
        const hknpMotionProperties& props =
            m_world->getMotionPropertiesLibrary().m_entries[motion.m_motionPropertiesId];
        hkSimdFloat32 linear, angular;
        linear.setMax(zero, one - time * hkSimdFloat32::fromFloat(props.m_linearDamping));
        angular.setMax(zero, one - time * hkSimdFloat32::fromFloat(props.m_angularDamping));
        hkpVelocityAccumulator* acc = frictionParams.m_axleParams[1].m_groundObject;
        acc->m_linearVel.mul(linear);
        acc->m_angularVel.mul(angular);
        originalLinearVels[1] = acc->m_linearVel;
        originalAngularVels[1] = acc->m_angularVel;
        acc->m_angularVel._setRotatedDir(acc->m_coreFromWorld, acc->m_angularVel);
    }
}
}   // namespace f4m_141f9a520
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141f9a870
#pragma push_macro("g_vectorfConstants")
namespace f4m_141f9a870 {
#define g_vectorfConstants DAT_143828450

struct hknpMotionPropertiesIdBaseDiscriminant;
struct hknpMotionPropertiesId : hkHandle<hkUint16, 65535, hknpMotionPropertiesIdBaseDiscriminant> {};

class hknpMotion {
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    unsigned char m_attachmentState[0x10];
    hknpMotionPropertiesId m_motionPropertiesId;
};

class __declspec(align(16)) hknpMotionProperties {
public:
    unsigned char m_massAndSpeedLimits[0x18];
    float m_linearDamping;
    float m_angularDamping;
    unsigned char m_remainingProperties[0x20];
};

class hknpMotionPropertiesLibrary : public hkReferencedObject {
public:
    const hknpMotionProperties& getEntry(hknpMotionPropertiesId id) const { return m_entries[id.value()]; }

private:
    unsigned char m_entrySignals[0x18];
    hkArray<hknpMotionProperties> m_entries;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpWorld : public hkReferencedObject {
public:
    const hknpMotionPropertiesLibrary* getMotionPropertiesLibrary() const
    {
        const ScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_motionPropertiesLibrary;
    }

private:
    class ScopedReadAccess {
    public:
        explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ScopedReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };

    unsigned char m_stateBeforeMotionProperties[0x5c0];
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    unsigned char m_stateBeforeThreadSafety[0xb8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hkpVelocityAccumulator {
public:
    unsigned char m_header[0x10];
    hkVector4f m_linearVel;
    hkVector4f m_angularVel;
    hkVector4f m_invMasses;
    hkMatrix3f m_coreFromWorld;
};

class hknpVehicleInstance : public hkReferencedObject {
protected:
    void applyDampingToChassisAccumulator(float deltaTime, hkpVelocityAccumulator& accumulator,
                                          const hknpMotion& motion);

private:
    unsigned char m_stateBeforeWorld[0x10];
    hknpWorld* m_world;
};

// src: PC_PDB_2019 0x141f9a870
void hknpVehicleInstance::applyDampingToChassisAccumulator(float deltaTime,
                                                          hkpVelocityAccumulator& accumulator,
                                                          const hknpMotion& motion)
{
    const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    hkSimdFloat32 zero;
    zero.setZero();
    const hkSimdFloat32 dt = hkSimdFloat32::fromFloat(deltaTime);
    const hknpMotionProperties& properties = m_world->getMotionPropertiesLibrary()->getEntry(motion.m_motionPropertiesId);
    const hkSimdFloat32 linearDamping = hkSimdFloat32::fromFloat(properties.m_linearDamping);
    const hkSimdFloat32 angularDamping = hkSimdFloat32::fromFloat(properties.m_angularDamping);
    hkSimdFloat32 linearScale, angularScale;
    linearScale.setMax(zero, one - linearDamping * dt);
    angularScale.setMax(zero, one - angularDamping * dt);
    accumulator.m_linearVel.mul(linearScale);
    accumulator.m_angularVel.mul(angularScale);
    accumulator.m_angularVel._setRotatedDir(accumulator.m_coreFromWorld, accumulator.m_angularVel);
}
}   // namespace f4m_141f9a870
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141f9a9d0
namespace f4m_141f9a9d0 {
extern const float DAT_142c48d60;
struct hkpVehicleStepInfo { float m_deltaTime; float m_invDeltaTime; };
struct hkpVehicleFrictionDescription { char unk[8]; };
struct hkpVehicleFrictionSolverParams { char unk[8]; };
struct hkpVehicleFrictionStatus { char unk[8]; };
struct hknpVehicleData { char unk00[0xb0]; hkpVehicleFrictionDescription m_frictionDescription; };
void FUN_142011a40(const hkpVehicleStepInfo&, const hkpVehicleFrictionDescription&, hkpVehicleFrictionSolverParams&, hkpVehicleFrictionStatus&);
class hknpVehicleInstance
{
public:
    virtual void v0();
    char unk08[0x18];
    void* m_world;
    hknpVehicleData* m_data;
    char unk30[0x60];
    hkpVehicleFrictionStatus m_frictionStatus;
    void FUN_141f9a9d0(float deltaTime, hkpVehicleFrictionSolverParams& frictionParams);
};
// src: PC_PDB_2019 0x141f9a9d0
void hknpVehicleInstance::FUN_141f9a9d0(float deltaTime, hkpVehicleFrictionSolverParams& frictionParams)
{
    hkpVehicleStepInfo vehStepInfo;
    vehStepInfo.m_deltaTime = deltaTime;
    vehStepInfo.m_invDeltaTime = DAT_142c48d60 / deltaTime;
    FUN_142011a40(vehStepInfo, m_data->m_frictionDescription, frictionParams, m_frictionStatus);
}
}   // namespace f4m_141f9a9d0

// @f4 0x141f9aa20
#pragma push_macro("g_vectorfConstants")
namespace f4m_141f9aa20 {
#define g_vectorfConstants DAT_143828450

struct hknpBodyIdBaseDiscriminant;
struct hknpMotionIdDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> {};
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant> {};

class hknpBody {
public:
    hkTransformf m_transform;
    hkUint8 m_stateBeforeMotionId[0x28];
    hknpMotionId m_motionId;
    hkUint8 m_remainingBodyState[0x24];
};

class hknpMotion {
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkUint8 m_remainingMotionState[0x60];
};

class hknpBodyManager {
public:
    hkUint8 m_bodyOwnership[0x10];
    hkArray<hknpBody> m_bodies;
    hkUint8 m_remainingBodyManagementState[0xa8];
};

class hknpMotionManager {
public:
    hkUint8 m_motionOwnership[8];
    hkArray<hknpMotion> m_motions;
    hkUint8 m_remainingMotionManagementState[0x30];
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();

    class ScopedReadAccess {
    public:
        explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ScopedReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };

private:
    hkUint8 m_accessState[0x40];
};

class hknpWorld : public hkReferencedObject {
public:
    const hknpBody& getBody(hknpBodyId bodyId) const
    {
        const hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

    const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        const hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_motionManager.m_motions[motionId.value()];
    }

private:
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hkUint8 m_simulationState[0x570];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hkpVelocityAccumulator {
public:
    hkUint8 m_accumulatorState[0x10];
    hkVector4f m_linearVel;
    hkVector4f m_angularVel;
};

class hknpVehicleInstance : public hkReferencedObject {
public:
    struct StepResults {
        hkVector4f m_chassisLinearVel;
        hkVector4f m_chassisAngularVel;
    };

protected:
    void calcChassisVelocities(hkpVelocityAccumulator& chassisAccum, StepResults& stepResults);

private:
    hkUint8 m_actionState[8];
    hknpBodyId m_chassisBodyId;
    hknpWorld* m_world;
};

// src: PC_PDB_2019 0x141f9aa20
void hknpVehicleInstance::calcChassisVelocities(hkpVelocityAccumulator& chassisAccum, StepResults& stepResults)
{
    const hknpBody& chassisBody = m_world->getBody(m_chassisBodyId);
    const hknpMotion& chassisMotion = m_world->getMotion(chassisBody.m_motionId);
    const hkQuaternionf chassisOrientation = chassisMotion.m_orientation;
    stepResults.m_chassisLinearVel = chassisAccum.m_linearVel;
    stepResults.m_chassisAngularVel._setRotatedDir(chassisOrientation, chassisAccum.m_angularVel);
}
}   // namespace f4m_141f9aa20
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141f9ab40
namespace f4m_141f9ab40 {
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {
  hknpBodyId() { m_value = InvalidValue; }
};
struct hknpMotionId : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
struct hknpThreadSafetyCheck {
  void acquireReadAccess();
  void releaseReadAccess();
  struct ReadAccess {
    hknpThreadSafetyCheck &owner;
    explicit ReadAccess(hknpThreadSafetyCheck &check) : owner(check) { owner.acquireReadAccess(); }
    ~ReadAccess() { owner.releaseReadAccess(); }
  };
};
struct hknpBody {
  char m_physicalState[0x68];
  hknpMotionId m_motionId;
  char m_properties[0x24];
};
struct hknpMotion {
  char m_massAndInertia[0x2c];
  int m_solverId;
  char m_velocities[0x50];
};
struct hknpWorld {
  char m_state[0x20];
  hkArray<hknpBody> m_bodies;
  char m_bodyManager[0xb0];
  hkArray<hknpMotion> m_motions;
  char m_managers[0x5a0];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;

  const hknpBody &getBody(hknpBodyId id) const {
    hknpThreadSafetyCheck::ReadAccess read(m_threadSafetyCheck);
    const hknpBody &body = m_bodies[int(id.value())];
    return body;
  }
  const hknpMotion &getMotion(hknpMotionId id) const {
    hknpThreadSafetyCheck::ReadAccess read(m_threadSafetyCheck);
    const hknpMotion &motion = m_motions[int(id.value())];
    return motion;
  }
};
struct hknpVehicleData {
  char m_chassisData[0xa0];
  hkArray<int> m_numWheelsPerAxle;
};
struct hkpVelocityAccumulator {
  char m_header[16];
  hkVector4f m_linearVel, m_angularVel, m_invMasses;
  hkMatrix3f m_coreFromWorld;
};
struct hkpVehicleFrictionSolverAxleParams {
  hkVector4f m_contactPointWs, m_constraintNormalWs, m_forwardDirWs;
  const hkpVelocityAccumulator *m_groundObject;
  const hkpVelocityAccumulator *m_groundObjectAtLastIntegration;
  float m_frictionParameters[8];
};
class hknpVehicleInstance {
  char m_action[32];
  hknpWorld *m_world;
  hknpVehicleData *m_data;

protected:
  struct StepResults {
    hkVector4f m_chassisLinearVel, m_chassisAngularVel;
    hkVector4f m_groundBodyLinearVel[2], m_groundBodyAngularVel[2];
    hknpBodyId m_groundBodyPtr[2];
  };
  void calcGroundBodyVelocities(float deltaTime, const hkpVehicleFrictionSolverAxleParams axleParams[],
                                hknpBodyId groundBody[], StepResults &vehicleResults,
                                hkVector4f *originalLinearVels, hkVector4f *originalAngularVels);
};

// src: PC_PDB_2019 0x141f9ab40
void hknpVehicleInstance::calcGroundBodyVelocities(float deltaTime,
                                                   const hkpVehicleFrictionSolverAxleParams axleParams[],
                                                   hknpBodyId groundBody[], StepResults &vehicleResults,
                                                   hkVector4f *originalLinearVels,
                                                   hkVector4f *originalAngularVels) {
  for (int i = 0; i < m_data->m_numWheelsPerAxle.getSize(); ++i) {
    const hkVector4f *oldAngular = originalAngularVels;
    const hkVector4f *oldLinear = originalLinearVels;
    vehicleResults.m_groundBodyPtr[i] = hknpBodyId();
    if (groundBody[i].value() == hknpBodyId::InvalidValue)
      continue;
    hknpWorld *world = m_world;
    const hknpMotion &motion = world->getMotion(world->getBody(groundBody[i]).m_motionId);
    if (!motion.m_solverId || (i && groundBody[0] == groundBody[1]))
      continue;

    const hkpVelocityAccumulator &ground = *axleParams[i].m_groundObject;
    hkVector4f angular, linear;
    linear.load<4>(&ground.m_linearVel(0));
    angular._setRotatedInverseDir(ground.m_coreFromWorld, ground.m_angularVel);

    {
      hkVector4f maxChange, zero, upper, lower;
      maxChange.setAll(10.0f * deltaTime);
      zero.setZero();
      upper.setXYZ_W(maxChange, zero);
      lower.setNeg<4>(upper);
      angular.sub(oldAngular[i]);
      angular.m_quad = _mm_min_ps(angular.m_quad, upper.m_quad);
      angular.m_quad = _mm_max_ps(angular.m_quad, lower.m_quad);
      angular.setAdd(angular, oldAngular[i]);
    }
    {
      hkVector4f maxChange, zero, upper, lower;
      maxChange.setAll(10.0f * deltaTime);
      zero.setZero();
      upper.setXYZ_W(maxChange, zero);
      lower.setNeg<4>(upper);
      linear.sub(oldLinear[i]);
      linear.m_quad = _mm_min_ps(linear.m_quad, upper.m_quad);
      linear.m_quad = _mm_max_ps(linear.m_quad, lower.m_quad);
      linear.setAdd(linear, oldLinear[i]);
    }
    vehicleResults.m_groundBodyLinearVel[i] = linear;
    vehicleResults.m_groundBodyAngularVel[i] = angular;
    vehicleResults.m_groundBodyPtr[i] = groundBody[i];
  }
}
}   // namespace f4m_141f9ab40
