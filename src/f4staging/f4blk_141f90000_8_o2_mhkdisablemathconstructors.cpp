// src/f4staging/f4blk_141f90000_8_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <type_traits>

// @f4 0x141f98090
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141f98090 {
#define HK_DISABLE_MATH_CONSTRUCTORS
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
  float m_chassisUnitInertiaPitch, m_frictionEqualizer, m_normalClippingAngleCos,
      m_maxFrictionSolverMassRatio;
  hkArray<WheelComponentParams> m_wheelParams;
  hkArray<signed char> m_numWheelsPerAxle;
};
struct hkContactPoint {
  hkVector4f m_position, m_separatingNormal;
};
class hknpWorld;
struct hknpVehicleSuspension : hkReferencedObject {
  struct SuspensionWheelParameters {
    hkVector4f m_hardpointChassisSpace, m_directionChassisSpace;
    float m_length;
  };
  hkArray<SuspensionWheelParameters> m_wheelParams;
};
class hknpAction : public hkReferencedObject {
  hkUlong m_userData;
};
class hknpUnaryAction : public hknpAction {
public:
  unsigned m_bodyId;
};
class hknpVehicleInstance : public hknpUnaryAction {
public:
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

  hknpWorld *m_world;
  hknpVehicleData *m_data;
  void *m_driverInput, *m_steering, *m_engine, *m_transmission, *m_brake;
  hknpVehicleSuspension *m_suspension;
  void *m_aerodynamics, *m_wheelCollide, *m_tyreMarks, *m_velocityDamper;
  hkArray<WheelInfo> m_wheelsInfo;
  virtual void calcCurrentPositionAndRotation(const hkTransformf &, const hknpVehicleSuspension *, int,
                                              hkVector4f &, hkQuaternionf &);
};

// src: PC_PDB_2019 0x141f98090
void hknpVehicleInstance::calcCurrentPositionAndRotation(const hkTransformf &chassisTransform,
                                                         const hknpVehicleSuspension *suspension,
                                                         int wheelNo, hkVector4f &posOut,
                                                         hkQuaternionf &rotOut) {
  const WheelInfo &wheel = m_wheelsInfo[wheelNo];
  hkRotationf forward_rotation_cs;
  forward_rotation_cs.setCols(m_data->m_chassisOrientation.getColumn<1>(),
                              m_data->m_chassisOrientation.getColumn<0>(),
                              m_data->m_chassisOrientation.getColumn<2>());
  hkQuaternionf forward_orientation_cs;
  forward_orientation_cs.set(forward_rotation_cs);
  float angle = wheel.m_spinAngle;
  hkVector4f adjusted_spin_axis_chassis_space;
  adjusted_spin_axis_chassis_space.setRotatedInverseDir(forward_orientation_cs,
                                                        wheel.m_spinAxisChassisSpace);
  hkQuaternionf spin_rotation;
  spin_rotation.setAxisAngle(adjusted_spin_axis_chassis_space, -angle);
  hkQuaternionf chassis_orientation;
  chassis_orientation.set(chassisTransform.getRotation());
  hkQuaternionf steered;
  steered.setMul(chassis_orientation, wheel.m_steeringOrientationChassisSpace);
  steered.mul(forward_orientation_cs);
  rotOut.setMul(steered, spin_rotation);
  const float suspLen = hkMath::max2(0.0f, wheel.m_currentSuspensionLength);
  posOut._setTransformedPos(chassisTransform,
                            suspension->m_wheelParams[wheelNo].m_hardpointChassisSpace);
  posOut.addMul(hkSimdFloat32::fromFloat(suspLen), wheel.m_suspensionDirectionWs);
}
}   // namespace f4m_141f98090
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141f98b30
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141f98b30 {
#define HK_DISABLE_MATH_CONSTRUCTORS
// src: constants used when refining the quaternion normalization estimate
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#undef hkSse_floatHalf
#undef hkSse_floatThree

// src: reasoned layout from the body stride and rotation access
struct hknpBodyId
{
    hkInt32 m_value;
};

class hknpBody
{
public:
    hkTransformf m_transform;
    std::aligned_storage<0x50, 16>::type m_bodyState;
};

// src: PC_PDB_2019 member names and reasoned world layout
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpWorld;
class hknpMotionManager;

// src: body manager lookup and array offsets
class hknpBodyManager
{
public:
    const hknpBody& getBody(hknpBodyId id) const
    {
        return m_bodies[id.m_value];
    }

    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hknpBody* m_bodies;
    int m_bodyCount;
    int m_bodyCapacity;
};

class hknpWorld : public hkReferencedObject
{
public:
    const hknpBody& getBodyUnchecked(hknpBodyId id) const
    {
        return m_bodyManager.getBody(id);
    }

    // src: reasoned scope for the body lookup's read access
    class ScopedReadAccess
    {
    public:
        explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check)
        {
            m_check.acquireReadAccess();
        }

        ~ScopedReadAccess()
        {
            m_check.releaseReadAccess();
        }

    private:
        hknpThreadSafetyCheck& m_check;
    };

    const hknpBody& getBody(hknpBodyId id) const
    {
        ScopedReadAccess access(m_threadSafetyCheck);
        return getBodyUnchecked(id);
    }

    const hkTransformf& getBodyTransform(hknpBodyId id) const
    {
        return getBody(id).m_transform;
    }

    hknpBodyManager m_bodyManager;
    std::aligned_storage<0x660, 8>::type m_simulationState;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: reasoned action inheritance and body identifier layout
class hknpAction : public hkReferencedObject
{
protected:
    hkUlong m_userData;
};

class hknpUnaryAction : public hknpAction
{
protected:
    hknpBodyId m_bodyId;
};

// src: reasoned layouts from the wheel and chassis accesses
class hknpVehicleData : public hkReferencedObject
{
public:
    hkVector4f m_gravity;
    signed char m_numWheels;
    hkMatrix3f m_chassisOrientation;
};

class hknpVehicleSuspension : public hkReferencedObject
{
public:
    struct SuspensionWheelParameters
    {
        hkReal m_length;
        hkVector4f m_directionCs;
        hkVector4f m_hardpointCs;
    };

    hkArray<SuspensionWheelParameters> m_wheelParams;
};

class hkContactPoint
{
public:
    hkVector4f m_position;
    hkVector4f m_separatingNormal;
};

// src: PC_PDB_2019
class hknpVehicleWheelCollide
{
public:
    struct CollisionDetectionWheelOutput
    {
        hkContactPoint m_contactPoint;
        hkReal m_contactFriction;
        hknpBodyId m_contactBodyId;
        hkUint32 m_contactShapeKey;
        hkReal m_currentSuspensionLength;
        hkReal m_suspensionClosingSpeed;
        hkReal m_suspensionScalingFactor;
    };
};

class hknpVehicleDriverInput;
class hknpVehicleSteering;
class hknpVehicleEngine;
class hknpVehicleTransmission;
class hknpVehicleBrake;
class hknpVehicleAerodynamics;
class hknpTyremarksInfo;
class hknpVehicleVelocityDamper;
class hknpVehicleDriverInputStatus;

class hknpVehicleInstance : public hknpUnaryAction
{
public:
    // src: reasoned layout from contact and rotation accesses
    struct WheelInfo
    {
        hkContactPoint m_contactPoint;
        hkReal m_contactFriction;
        hknpBodyId m_contactBodyId;
        hkUint32 m_contactShapeKey;
        hkVector4f m_hardPointWs;
        hkVector4f m_rayEndPointWs;
        hkReal m_currentSuspensionLength;
        hkVector4f m_suspensionDirectionWs;
        hkVector4f m_spinAxisCs;
        hkVector4f m_spinAxisWs;
        hkQuaternionf m_steeringOrientationCs;
        hkReal m_spinVelocity;
        hkReal m_noSlipIdealSpinVelocity;
        hkReal m_spinAngle;
        hkReal m_skidEnergyDensity;
        hkReal m_sideForce;
        hkReal m_forwardSlipVelocity;
        hkReal m_sideSlipVelocity;
    };

    // src: PC_PDB_2019 0x141f95060
    const hkTransformf& getChassisTransform() const
    {
        return m_world->getBodyTransform(m_bodyId);
    }

protected:
    void updateWheels(float deltaTime, const hknpVehicleWheelCollide::CollisionDetectionWheelOutput* cdInfo);

    // src: PC_PDB_2019
    hknpWorld* m_world;
    hknpVehicleData* m_data;
    hknpVehicleDriverInput* m_driverInput;
    hknpVehicleSteering* m_steering;
    hknpVehicleEngine* m_engine;
    hknpVehicleTransmission* m_transmission;
    hknpVehicleBrake* m_brake;
    hknpVehicleSuspension* m_suspension;
    hknpVehicleAerodynamics* m_aerodynamics;
    hknpVehicleWheelCollide* m_wheelCollide;
    hknpTyremarksInfo* m_tyreMarks;
    hknpVehicleVelocityDamper* m_velocityDamper;
    hkArray<WheelInfo> m_wheelsInfo;
    std::aligned_storage<72, 8>::type m_frictionStatus;
    hknpVehicleDriverInputStatus* m_deviceStatus;
    hkArray<hkBool> m_isFixed;
    hkReal m_wheelsTimeSinceMaxPedalInput;
    hkBool m_tryingToReverse;
    hkReal m_torque;
    hkReal m_rpm;
    hkReal m_mainSteeringAngle;
    hkReal m_mainSteeringAngleAssumingNoReduction;
    hkArray<hkReal> m_wheelsSteeringAngle;
    hkBool m_isReversing;
    char m_currentGear;
    hkBool m_delayed;
    hkReal m_clutchDelayCountdown;
};

static_assert(sizeof(hknpVehicleInstance) == 0x120, "Vehicle instance size");
static_assert(sizeof(hknpBody) == 0x90, "Body stride");
static_assert(sizeof(hknpVehicleInstance::WheelInfo) == 0xc0, "Wheel stride");
static_assert(sizeof(hknpVehicleWheelCollide::CollisionDetectionWheelOutput) == 0x40, "Collision output stride");

// src: PC_PDB_2019 0x141f98b30
void hknpVehicleInstance::updateWheels(float deltaTime, const hknpVehicleWheelCollide::CollisionDetectionWheelOutput* cdInfo)
{
    const hkRotationf& chassisRotation = getChassisTransform().getRotation();
    int wheelIndex = 0;
    int numWheels = m_data->m_numWheels;
    while (wheelIndex < numWheels)
    {
        WheelInfo& wheel = m_wheelsInfo[wheelIndex];
        m_wheelsInfo[wheelIndex].m_currentSuspensionLength = cdInfo[wheelIndex].m_currentSuspensionLength;
        m_wheelsInfo[wheelIndex].m_contactPoint = cdInfo[wheelIndex].m_contactPoint;
        m_wheelsInfo[wheelIndex].m_contactFriction = cdInfo[wheelIndex].m_contactFriction;
        m_wheelsInfo[wheelIndex].m_contactBodyId = cdInfo[wheelIndex].m_contactBodyId;
        m_wheelsInfo[wheelIndex].m_contactShapeKey = cdInfo[wheelIndex].m_contactShapeKey;

        hkVector4f spin_axis_cs;
        hkQuaternionf steering_rotation;
        const hkReal halfAngle = m_wheelsSteeringAngle[wheelIndex] * 0.5f;
        steering_rotation.m_vec.setMul(hkSimdFloat32::fromFloat(halfAngle), m_suspension->m_wheelParams[wheelIndex].m_directionCs);
        steering_rotation.setReal(1.0f);
        steering_rotation.normalize<HK_ACC_MID, HK_SQRT_SET_ZERO>();
        wheel.m_steeringOrientationCs = steering_rotation;
        wheel.m_spinAxisCs = m_data->m_chassisOrientation.getColumn<2>();
        spin_axis_cs.setRotatedDir(wheel.m_steeringOrientationCs, wheel.m_spinAxisCs);
        wheel.m_spinAxisWs.setRotatedDir(chassisRotation, spin_axis_cs);
        numWheels = m_data->m_numWheels;
        ++wheelIndex;
    }
}
}   // namespace f4m_141f98b30
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
