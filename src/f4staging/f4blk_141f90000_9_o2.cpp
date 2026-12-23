// src/f4staging/f4blk_141f90000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkAabb16.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f99020
namespace f4m_141f99020 {
// src: PC_PDB_2019 0x141f99020
extern "C" unsigned char DAT_14382a4d0[];

struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};

class hkMemoryAllocator {};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

class hkContainerHeapAllocator {};

template <typename T, typename Alloc = hkContainerHeapAllocator>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline void setSize(int n) {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < n) {
            int cap2 = cap * 2;
            int newCap = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(*(hkMemoryAllocator*)DAT_14382a4d0, this, newCap, sizeof(T));
        }
        m_size = n;
    }
};

class hknpVehicleDriverInput {
public:
    struct FilteredDriverInputOutput {};
};

class hknpVehicleInstance;

class hknpVehicleBrake {
public:
    struct WheelBreakingOutput {
        hkArray<float> m_brakingTorque;
        unsigned char m_f10[0x80];
        hkArray<unsigned char> m_isWheelLocked;
        unsigned char m_fa0[0x20];
        float m_handbrakeTime;
    };

    virtual ~hknpVehicleBrake();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void calcBreakingInfo(float dt, const hknpVehicleInstance* vehicle,
                                  const hknpVehicleDriverInput::FilteredDriverInputOutput& filteredInfo,
                                  WheelBreakingOutput& brakingOutput);
};

class hknpVehicleInstance {
public:
    unsigned char m_f00[0x50];
    hknpVehicleBrake* m_brake;
    unsigned char m_f58[0x88];
    hkArray<unsigned char> m_wheelsTimeSinceMaxPedalInput;
    float m_handbrakeTime;

protected:
    void updateBrake(float dt, const hknpVehicleDriverInput::FilteredDriverInputOutput& filteredInfo,
                     hknpVehicleBrake::WheelBreakingOutput& brakingOutput);
};

void hknpVehicleInstance::updateBrake(float dt, const hknpVehicleDriverInput::FilteredDriverInputOutput& filteredInfo,
                                      hknpVehicleBrake::WheelBreakingOutput& brakingOutput) {
    int n = m_wheelsTimeSinceMaxPedalInput.m_size;
    brakingOutput.m_isWheelLocked.setSize(n);
    brakingOutput.m_brakingTorque.setSize(n);
    for (int i = 0; i < n; ++i) {
        brakingOutput.m_isWheelLocked.m_data[i] = m_wheelsTimeSinceMaxPedalInput.m_data[i];
    }
    brakingOutput.m_handbrakeTime = m_handbrakeTime;
    m_brake->calcBreakingInfo(dt, this, filteredInfo, brakingOutput);
    for (int i = 0; i < n; ++i) {
        m_wheelsTimeSinceMaxPedalInput.m_data[i] = brakingOutput.m_isWheelLocked.m_data[i];
    }
    m_handbrakeTime = brakingOutput.m_handbrakeTime;
}
}   // namespace f4m_141f99020

// @f4 0x141f99170
namespace f4m_141f99170 {
struct Handler_141f99170 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Handle(float time, void* owner, void* context, void* value);
};

// Passes the call on to the handler at +0x58 (its fifth virtual function) with the time, the object, the context and
// the value the holder points to.
void FUN_141f99170(char* object, float time, void* context, void* const* holder)
{
    (*reinterpret_cast<Handler_141f99170**>(object + 0x58))->Handle(time, object, context, *holder);
}
}   // namespace f4m_141f99170

// @f4 0x141f991a0
namespace f4m_141f991a0 {
struct Handler_141f991a0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Handle(float time, void* owner, void* context);
};

// Passes the call on to the handler at +0x60 (its fifth virtual function) with the time, the object and the context.
void FUN_141f991a0(char* object, float time, void* context)
{
    (*reinterpret_cast<Handler_141f991a0**>(object + 0x60))->Handle(time, object, context);
}
}   // namespace f4m_141f991a0

// @f4 0x141f99360
namespace f4m_141f99360 {
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {};
struct hknpMotionId : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
struct hknpBody {
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const void* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id, m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned m_broadPhaseId;
    unsigned char m_collisionProperties[24];
    hkUlong m_userData;
};
class hknpMotion {
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    unsigned m_solverId;
    hkUint16 m_linearVelocityCage[3], m_integrationFactor, m_motionPropertiesId;
    hkUint16 m_maxLinearAccelerationDistancePerStep, m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex, m_spaceSplitterWeight;
    hkVector4f m_linearVelocity, m_angularVelocity, m_previousStepLinearVelocity,
        m_previousStepAngularVelocity;

    __forceinline hkSimdFloat32 getInverseMass() const {
        hkVector4f inverse;
        inverse.load<4>(m_inverseInertia);
        return inverse.getComponent<3>();
    }
    void getAngularVelocity(hkVector4f&) const;
};
class hknpThreadSafetyCheck {
public:
    template <int Mode> struct Accessor;
    void acquireReadAccess();
    void releaseReadAccess();
};
template <int Mode> struct hknpThreadSafetyCheck::Accessor {
    hknpThreadSafetyCheck& m_owner;
    __forceinline Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
    __forceinline ~Accessor() { m_owner.releaseReadAccess(); }
};
struct hknpBodyManager {
    void* m_world;
    void* m_motionManager;
    hkArray<hknpBody> m_bodies;
    char m_state[168];
    __forceinline const hknpBody& getBody(hknpBodyId id) const { return m_bodies[int(id.value())]; }
};
struct hknpMotionManager {
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion> m_motions;
    __forceinline const hknpMotion& getMotion(hknpMotionId id) const { return m_motions[int(id.value())]; }
};
class hknpWorld : public hkReferencedObject {
public:
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    char m_simulationState[1248];
    void* m_motionPropertiesLibrary;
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
};

class hkpVelocityAccumulator {
public:
    enum Type { DYNAMIC, KEYFRAMED };
    enum Context { BUILD, SOLVE };
    hkEnum<Type, hkUint8> m_type;
    hkEnum<Context, hkUint8> m_context;
    unsigned m_deactivationClass;
    float m_gravityFactor;
    hkVector4f m_linearVel, m_angularVel, m_invMasses;
    hkVector4f m_scratch0, m_scratch1, m_scratch2, m_scratch3;

    __forceinline const hkRotationf& getCoreFromWorldMatrix() const {
        return reinterpret_cast<const hkRotationf&>(m_scratch0);
    }

    __forceinline void setFixed() {
        m_context = BUILD;
        m_type = KEYFRAMED;
        m_gravityFactor = 0;
        m_invMasses.setZero();
        m_linearVel.setZero();
        m_angularVel.setZero();
        m_scratch3.setZero();
        m_scratch0.setConstant<HK_QUADREAL_1000>();
        m_scratch1.setConstant<HK_QUADREAL_0100>();
        m_scratch2.setConstant<HK_QUADREAL_0010>();
    }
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
    float m_maxVelocityForPositionalFriction;
};
struct hknpVehicleData : hkReferencedObject {
    struct WheelComponentParams {
        float m_radius, m_mass, m_width, m_friction, m_viscosityFriction, m_maxFriction;
        float m_slipAngle, m_forceFeedbackMultiplier, m_maxContactBodyAcceleration;
        char m_axle;
    };
    hkVector4f m_gravity;
    char m_numWheels;
    hkRotationf m_chassisOrientation;
    float m_torqueRollFactor, m_torquePitchFactor, m_torqueYawFactor, m_extraTorqueFactor;
    float m_maxVelocityForPositionalFriction, m_chassisUnitInertiaYaw, m_chassisUnitInertiaRoll;
    float m_chassisUnitInertiaPitch, m_frictionEqualizer, m_normalClippingAngleCos, m_maxFrictionSolverMassRatio;
    hkArray<WheelComponentParams> m_wheelParams;
    hkArray<signed char> m_numWheelsPerAxle;
};
struct hkContactPoint {
    hkVector4f m_position, m_separatingNormal;
};
class hknpActionManager;
class hknpVehicleSuspension;
class hknpAction : public hkReferencedObject {
    hkUlong m_userData;
public:
    enum Result : int;
    virtual void getBodies(const hknpBodyId*&, int&) const;
    virtual void removeBody(hknpBodyId);
    virtual Result applyAction(hknpWorld*, float);
    virtual void onActionAdded(hknpActionManager*);
    virtual void onActionRemoved(hknpActionManager*);
    virtual void onWorldShifted(const hkVector4f&);
};
class hknpUnaryAction : public hknpAction {
protected:
    hknpBodyId m_bodyId;
};
class hknpVehicleInstance : public hknpUnaryAction {
    struct WheelInfo {
        hkContactPoint m_contactPoint;
        float m_contactFriction;
        hknpBodyId m_contactBodyId;
        unsigned m_contactShapeKey;
        hkVector4f m_hardPointWs, m_rayEndPointWs;
        float m_currentSuspensionLength;
        hkVector4f m_suspensionDirectionWs, m_spinAxisChassisSpace, m_spinAxisWs;
        hkQuaternionf m_steeringOrientationChassisSpace;
        float m_spinVelocity, m_noSlipIdealSpinVelocity, m_spinAngle, m_skidEnergyDensity;
        float m_sideForce, m_forwardSlipVelocity, m_sideSlipVelocity;
    };
    hknpWorld *m_world;
    hknpVehicleData *m_data;
    void *m_driverInput, *m_steering, *m_engine, *m_transmission, *m_brake;
    void *m_suspension, *m_aerodynamics, *m_wheelCollide, *m_tyreMarks, *m_velocityDamper;
    hkArray<WheelInfo> m_wheelsInfo;
public:
    virtual void init();
    virtual void calcCurrentPositionAndRotation(const hkTransformf&, const hknpVehicleSuspension*,
                                                int, hkVector4f&, hkQuaternionf&);
    virtual float calcRPM() const;
    virtual float calcKMPH() const;
    virtual float calcMPH() const;
    virtual void handleFixedGroundAccum(hknpBodyId, hkpVelocityAccumulator&);

protected:
    __forceinline const hknpMotion& getChassisMotion() const {
        const hknpBody& body = m_world->getBody(m_bodyId);
        return m_world->getMotion(body.m_motionId);
    }
    void buildAccumulator(const hknpMotion&, const hkTransformf&, hkpVelocityAccumulator&);
    void getAxleParamsFromWheel(int, float, float, float, hkpVehicleFrictionSolverAxleParams&);
    void prepareAxleParams(float, const hkArray<float>&, const hkArray<float>&,
                           hknpBodyId* const, hkpVehicleFrictionSolverParams&,
                           hkpVelocityAccumulator* const, hkpVelocityAccumulator* const);
};

// src: PC_PDB_2019 0x141f99360
void hknpVehicleInstance::prepareAxleParams(
    float deltaTime, const hkArray<float>& suspensionForceAtWheel,
    const hkArray<float>& totalLinearForceAtWheel, hknpBodyId* const groundBody,
    hkpVehicleFrictionSolverParams& frictionParams, hkpVelocityAccumulator* const groundAccum,
    hkpVelocityAccumulator* const groundAccumAtIntegration) {
    float estimatedCarSpeed = getChassisMotion().m_linearVelocity.length<3>().getReal();
    for (int w_it = 0; w_it < m_data->m_numWheels; ++w_it) {
        int axle = m_data->m_wheelParams[w_it].m_axle;
        hknpBodyId ground = m_wheelsInfo[w_it].m_contactBodyId;
        if (ground.isValid()) {
            hknpBodyId& current = groundBody[axle];
            if (!current.isValid() ||
                m_world->getBodyMotion(ground).getInverseMass().isLess(
                    m_world->getBodyMotion(current).getInverseMass())) {
                current = ground;
            }
        }
        getAxleParamsFromWheel(w_it, totalLinearForceAtWheel[w_it], suspensionForceAtWheel[w_it],
                               estimatedCarSpeed, frictionParams.m_axleParams[axle]);
    }

    frictionParams.m_maxVelocityForPositionalFriction = m_data->m_maxVelocityForPositionalFriction;
    for (int i = 0; i < m_data->m_numWheelsPerAxle.getSize(); ++i) {
        hkpVehicleFrictionSolverAxleParams& axle = frictionParams.m_axleParams[i];
        axle.m_constraintNormalWs.normalize<3>();
        axle.m_forwardDirWs.normalize<3>();
        hknpBodyId ground = groundBody[i];
        axle.m_groundObject = &groundAccum[i];
        axle.m_groundObjectAtLastIntegration = &groundAccum[i];
        if (!ground.isValid()) {
            groundAccum[i].setFixed();
        } else if (m_world->getBodyMotion(ground).m_solverId == 0) {
            handleFixedGroundAccum(ground, groundAccum[i]);
        } else if (i > 0 && ground == groundBody[0]) {
            axle.m_groundObject = frictionParams.m_axleParams[0].m_groundObject;
            axle.m_groundObjectAtLastIntegration = frictionParams.m_axleParams[0].m_groundObjectAtLastIntegration;
        } else {
            const hknpMotion& motion = m_world->getBodyMotion(ground);
            buildAccumulator(motion, hkTransformf::getIdentity(), groundAccum[i]);
            hkSimdFloat32 chassisInv = getChassisMotion().getInverseMass();
            hkSimdFloat32 groundInv = motion.getInverseMass();
            hkSimdFloat32 ratio = hkSimdFloat32::fromFloat(m_data->m_maxFrictionSolverMassRatio);
            if ((ratio * chassisInv).isLess(groundInv)) {
                groundAccum[i].m_invMasses.mul((chassisInv / groundInv) * ratio);
            }
            hkVector4f linear = motion.m_linearVelocity;
            hkVector4f angular;
            motion.getAngularVelocity(angular);
            groundAccumAtIntegration[i] = groundAccum[i];
            axle.m_groundObjectAtLastIntegration = &groundAccumAtIntegration[i];
            groundAccumAtIntegration[i].m_angularVel._setRotatedDir(groundAccum[i].getCoreFromWorldMatrix(), angular);
            groundAccumAtIntegration[i].m_linearVel = linear;
        }
    }
}
}   // namespace f4m_141f99360

// @f4 0x141f99aa0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141f99aa0 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450

struct hknpVehicleData : hkReferencedObject {
    struct WheelComponentParams {
        float m_radius, m_mass, m_width, m_friction, m_viscosityFriction, m_maxFriction;
        float m_slipAngle, m_forceFeedbackMultiplier, m_maxContactBodyAcceleration;
        char m_axle;
    };
    hkVector4f m_gravity;
    char m_numWheels;
    hkRotationf m_chassisOrientation;
    float m_torqueRollFactor, m_torquePitchFactor, m_torqueYawFactor, m_extraTorqueFactor;
    float m_maxVelocityForPositionalFriction, m_chassisUnitInertiaYaw, m_chassisUnitInertiaRoll;
    float m_chassisUnitInertiaPitch, m_frictionEqualizer, m_normalClippingAngleCos, m_maxFrictionSolverMassRatio;
    hkArray<WheelComponentParams> m_wheelParams;
    hkArray<signed char> m_numWheelsPerAxle;
};
struct hkContactPoint {
    hkVector4f m_position, m_separatingNormal;
};
struct hkpVehicleFrictionSolverAxleParams {
    hkVector4f m_contactPointWs, m_constraintNormalWs, m_forwardDirWs;
    void *m_groundObject, *m_groundObjectAtLastIntegration;
    float m_frictionCoefficient, m_viscosityFrictionCoefficient, m_maxFrictionCoefficient;
    float m_wheelDownForce, m_forwardForce, m_slipVelocityFactor;
    unsigned char m_wheelFixed;
};
class hknpAction : public hkReferencedObject {
    hkUlong m_userData;
};
class hknpUnaryAction : public hknpAction {
    unsigned m_bodyId;
};
class hknpVehicleInstance : public hknpUnaryAction {
    struct WheelInfo {
        hkContactPoint m_contactPoint;
        float m_contactFriction;
        unsigned m_contactBodyId, m_contactShapeKey;
        hkVector4f m_hardPointWs, m_rayEndPointWs;
        float m_currentSuspensionLength;
        hkVector4f m_suspensionDirectionWs, m_spinAxisChassisSpace, m_spinAxisWs;
        hkQuaternionf m_steeringOrientationChassisSpace;
        float m_spinVelocity, m_noSlipIdealSpinVelocity, m_spinAngle, m_skidEnergyDensity;
        float m_sideForce, m_forwardSlipVelocity, m_sideSlipVelocity;
    };
    struct FrictionStatus { float m_axis[2][9]; };
    void *m_world;
    hknpVehicleData *m_data;
    void *m_driverInput, *m_steering, *m_engine, *m_transmission, *m_brake;
    void *m_suspension, *m_aerodynamics, *m_wheelCollide, *m_tyreMarks, *m_velocityDamper;
    hkArray<WheelInfo> m_wheelsInfo;
    FrictionStatus m_frictionStatus;
    void *m_deviceStatus;
    hkArray<hkBool> m_isFixed;
protected:
    void getAxleParamsFromWheel(int, float, float, float, hkpVehicleFrictionSolverAxleParams&);
};

// src: PC_PDB_2019 0x141f99aa0
void hknpVehicleInstance::getAxleParamsFromWheel(int w_it, float linearForceAtWheel,
    float suspensionForceAtWheel, float estimatedCarSpeed, hkpVehicleFrictionSolverAxleParams& axleParamsOut)
{
    const int axle = m_data->m_wheelParams[w_it].m_axle;
    const WheelInfo *wheels = m_wheelsInfo.begin();
    const hkVector4f& spinAxis = wheels[w_it].m_spinAxisWs;
    const hkVector4f contactNormal = wheels[w_it].m_contactPoint.m_separatingNormal;
    hkVector4f forward, normal;
    forward.setCross(contactNormal, spinAxis);
    if (forward.lengthSquared<3>().isLess(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
    {
        const hkVector4f suspension = wheels[w_it].m_suspensionDirectionWs;
        forward.setCross(spinAxis, suspension);
    }
    forward.normalize<3>();
    normal.setCross(forward, contactNormal);
    const float wheel_importance = 1.0f / m_data->m_numWheelsPerAxle[axle];
    const float friction = wheel_importance * wheels[w_it].m_contactFriction;
    hkSimdFloat32 weight;
    weight.setFromFloat(wheel_importance);
    axleParamsOut.m_contactPointWs.addMul(weight, wheels[w_it].m_contactPoint.m_position);
    axleParamsOut.m_constraintNormalWs.add(normal);
    axleParamsOut.m_forwardDirWs.add(forward);
    axleParamsOut.m_frictionCoefficient += friction * m_data->m_wheelParams[w_it].m_friction;
    axleParamsOut.m_viscosityFrictionCoefficient += friction * m_data->m_wheelParams[w_it].m_viscosityFriction;
    axleParamsOut.m_maxFrictionCoefficient += friction * m_data->m_wheelParams[w_it].m_maxFriction;
    axleParamsOut.m_wheelDownForce += suspensionForceAtWheel;
    axleParamsOut.m_forwardForce += linearForceAtWheel;
    axleParamsOut.m_wheelFixed = axleParamsOut.m_wheelFixed || m_isFixed[w_it];
    axleParamsOut.m_slipVelocityFactor += wheel_importance * m_data->m_wheelParams[w_it].m_slipAngle * estimatedCarSpeed;
}
}   // namespace f4m_141f99aa0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141f99ee0
namespace f4m_141f99ee0 {
class hknpVehicleVelocityDamper : public hkReferencedObject
{};

class hknpVehicleDefaultVelocityDamper : public hknpVehicleVelocityDamper
{
public:
    hkReal m_normalSpinDamping;
    hkReal m_collisionSpinDamping;
    hkReal m_collisionThreshold;
};

class hkpVelocityAccumulator
{
public:
    hkUint8 m_accumulatorState[0x10];
    hkVector4f m_linearVel;
    hkVector4f m_angularVel;
};

struct hkpVehicleFrictionSolverParams
{
    hkUint8 m_axlesAndState[0xd0];
    hkpVelocityAccumulator m_chassis;
};

class hknpVehicleInstance : public hkReferencedObject
{
protected:
    void applyVelocityDamping(hkReal deltaTime, hkpVehicleFrictionSolverParams& params,
                              const hknpVehicleVelocityDamper* velocityDamper);
};

// src: PC_PDB_2019 0x141f99ee0
void hknpVehicleInstance::applyVelocityDamping(hkReal deltaTime, hkpVehicleFrictionSolverParams& params,
                                               const hknpVehicleVelocityDamper* velocityDamper)
{
    const hknpVehicleDefaultVelocityDamper* damper = static_cast<const hknpVehicleDefaultVelocityDamper*>(velocityDamper);
    hkVector4f& angularVelocity = params.m_chassis.m_angularVel;
    const hkReal spinSquared = angularVelocity.lengthSquared<3>().getReal();
    const hkReal threshold = damper->m_collisionThreshold;
    hkReal damping;
    if (spinSquared > threshold * threshold)
        damping = hkMath::max2(0.0f, 1.0f - deltaTime * damper->m_collisionSpinDamping);
    else
        damping = hkMath::max2(0.0f, 1.0f - deltaTime * damper->m_normalSpinDamping);

    hkSimdFloat32 dampingFactor;
    dampingFactor.setFromFloat(damping);
    angularVelocity.mul(dampingFactor);
}
}   // namespace f4m_141f99ee0
