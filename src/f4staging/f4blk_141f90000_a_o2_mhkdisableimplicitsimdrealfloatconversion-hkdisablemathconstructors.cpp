// src/f4staging/f4blk_141f90000_a_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f9ae20
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace f4m_141f9ae20 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_OLD_VECTOR4_INTERFACE

struct hknpBodyIdBaseDiscriminant {};
// src: Havok 2014.1.0 SDK, hkHandle.h (HK_DECLARE_HANDLE form)
struct hknpBodyId : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> {};
struct hknpMotionIdBaseDiscriminant {};
struct hknpMotionId : hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant> {};

class hknpShape;
class hknpBody
{
public:
	hkTransformf m_transform;
	int m_flags;
	unsigned int m_collisionFilterInfo;
	hknpShape* m_shape;
	unsigned char unknown050[0x10];
	unsigned int m_id;
	unsigned int m_nextAttachedBodyId;
	hknpMotionId m_motionId;
	unsigned char unknown06c[0x24];
};
class hknpMotion
{
public:
	unsigned char unknown000[0x2c];
	unsigned int m_solverId;
	unsigned char unknown030[0x50];
};
class hknpThreadSafetyCheck
{
public:
	struct State
	{
		unsigned int m_numReaders : 5;
		unsigned int m_numWriters : 3;
		unsigned int m_writerThreadId : 24;
	};
	void acquireReadAccess();
	void releaseReadAccess();
	template <int ACCESS>
	struct Accessor
	{
		Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
		~Accessor() { m_owner.releaseReadAccess(); }
		hknpThreadSafetyCheck& m_owner;
	};
	State m_state;
	unsigned char unknown004[4];
	unsigned char unknown008[0x28];
	hkBool m_enabled;
	unsigned char unknown031[7];
};
class hknpWorld
{
public:
	unsigned char unknown000[0x20];
	hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
	unsigned char unknown030[0xb0];
	hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;
	unsigned char unknown0f0[0x5a0];
	mutable hknpThreadSafetyCheck m_threadSafetyCheck;
	const hknpBody& getBody(hknpBodyId bodyId) const
	{
		hknpThreadSafetyCheck::Accessor<0> accessor(m_threadSafetyCheck);
		return m_bodies[(int)bodyId.valueUnchecked()];
	}
	const hknpMotion& getMotion(hknpMotionId motionId) const
	{
		hknpThreadSafetyCheck::Accessor<0> accessor(m_threadSafetyCheck);
		return m_motions[(int)motionId.valueUnchecked()];
	}
};

struct hkContactPoint
{
	hkVector4f m_position;
	hkVector4f m_separatingNormal;
};
class hkpVelocityAccumulator
{
public:
	enum hkpAccumulatorType { HK_RIGID_BODY, HK_KEYFRAMED_RIGID_BODY, HK_NO_GRAVITY_RIGID_BODY, HK_END };
	enum hkpAccumulatorContext { ACCUMULATOR_CONTEXT_BUILD_JACOBIANS, ACCUMULATOR_CONTEXT_SOLVER };
	hkEnum<hkpAccumulatorType, hkUint8> m_type;
	hkEnum<hkpAccumulatorContext, hkUint8> m_context;
	hkUint32 m_deactivationClass;
	hkReal m_gravityFactor;
	hkVector4f m_linearVel;
	hkVector4f m_angularVel;
	hkVector4f m_invMasses;
	hkVector4f m_scratch0;
	hkVector4f m_scratch1;
	hkVector4f m_scratch2;
	hkVector4f m_scratch3;
	const hkMatrix3f& getCoreFromWorldMatrix() const { return *reinterpret_cast<const hkMatrix3f*>(&m_scratch0); }
};
struct hkpVehicleFrictionSolverAxleParams
{
	hkVector4f m_contactPointWs;
	hkVector4f m_constraintNormalWs;
	hkVector4f m_forwardDirWs;
	hkpVelocityAccumulator* m_groundObject;
	hkpVelocityAccumulator* m_groundObjectAtLastIntegration;
	float m_frictionCoefficient;
	float m_viscosityFrictionCoefficient;
	float m_maxFrictionCoefficient;
	float m_wheelDownForce;
	float m_forwardForce;
	float m_slipVelocityFactor;
	hkUint8 m_wheelFixed;
};
struct hkpVehicleFrictionSolverParams
{
	hkpVehicleFrictionSolverAxleParams m_axleParams[2];
	float m_maxVelocityForPositionalFriction;
	hkpVelocityAccumulator m_chassis;
	hkpVelocityAccumulator m_chassisAtLastIntegration;
};
struct hkpVehicleFrictionStatus
{
	struct AxisStatus
	{
		float m_forward_slip_velocity;
		float m_side_slip_velocity;
		float m_skid_energy_density;
		float m_side_force;
		float m_delayed_forward_impulse;
		float m_sideRhs;
		float m_forwardRhs;
		float m_relativeSideForce;
		float m_relativeForwardForce;
	};
	AxisStatus m_axis[2];
};
class hknpVehicleData
{
public:
	struct WheelComponentParams
	{
		float m_radius;
		float m_mass;
		float m_width;
		float m_friction;
		float m_viscosityFriction;
		float m_maxFriction;
		float m_slipAngle;
		float m_forceFeedbackMultiplier;
		float m_maxContactBodyAcceleration;
		signed char m_axle;
		unsigned char unknown025[3];
	};
	unsigned char unknown000[0x10];
	hkVector4f m_gravity;
	signed char m_numWheels;
	unsigned char unknown021[0xf];
	hkMatrix3f m_chassisOrientation;
	unsigned char unknown060[0x30];
	hkArray<WheelComponentParams, hkContainerHeapAllocator> m_wheelParams;
	hkArray<signed char, hkContainerHeapAllocator> m_numWheelsPerAxle;
	unsigned char unknown0b0[0x100];
};
class hknpUnaryAction
{
public:
	unsigned char unknown000[0x18];
	hknpBodyId m_bodyId;
};
class hknpVehicleDriverInput;
class hknpVehicleSteering;
class hknpVehicleEngine;
class hknpVehicleTransmission;
class hknpVehicleBrake;
class hknpVehicleSuspension;
class hknpVehicleAerodynamics;
class hknpVehicleWheelCollide;
class hknpTyremarksInfo;
class hknpVehicleVelocityDamper;
class hknpVehicleDriverInputStatus;
class hknpVehicleInstance : public hknpUnaryAction
{
public:
	struct WheelInfo
	{
		hkContactPoint m_contactPoint;
		float m_contactFriction;
		hknpBodyId m_contactBodyId;
		unsigned int m_contactShapeKey;
		unsigned char unknown02c[4];
		hkVector4f m_hardPointWs;
		hkVector4f m_rayEndPointWs;
		float m_currentSuspensionLength;
		unsigned char unknown054[0xc];
		hkVector4f m_suspensionDirectionWs;
		hkVector4f m_spinAxisChassisSpace;
		hkVector4f m_spinAxisWs;
		hkQuaternionf m_steeringOrientationChassisSpace;
		float m_spinVelocity;
		float m_noSlipIdealSpinVelocity;
		float m_spinAngle;
		float m_skidEnergyDensity;
		float m_sideForce;
		float m_forwardSlipVelocity;
		float m_sideSlipVelocity;
	};
	hknpWorld* const m_world;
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
	hkArray<WheelInfo, hkContainerHeapAllocator> m_wheelsInfo;
	hkpVehicleFrictionStatus m_frictionStatus;
	hknpVehicleDriverInputStatus* m_deviceStatus;
	hkArray<hkBool, hkContainerHeapAllocator> m_isFixed;
protected:
	void applyResultsToWheelInfo(float deltaTime, hknpBodyId* const groundBodyIds, const hkpVehicleFrictionSolverParams& frictionParams);
};

// Q14: Multiply the velocity by the direction first, then sum the three lanes.
static __forceinline float dot3(const __m128& direction, const hkVector4f& velocity)
{
    __m128 v = _mm_mul_ps(velocity.m_quad, direction);
    __m128 x = _mm_shuffle_ps(v, v, 0);
    __m128 y = _mm_shuffle_ps(v, v, 85);
    __m128 z = _mm_shuffle_ps(v, v, 170);
    return _mm_cvtss_f32(_mm_add_ps(_mm_add_ps(x, y), z));
}

// src: PC_PDB_2019 0x141f9ae20
void hknpVehicleInstance::applyResultsToWheelInfo(float deltaTime, hknpBodyId* const groundBodyIds, const hkpVehicleFrictionSolverParams& frictionParams)
{
    hkVector4f rotated;
    for (int w_it = 0; w_it < m_data->m_numWheels; ++w_it)
    {
        WheelInfo& wheelInfo = m_wheelsInfo[w_it];
        // Q14: Extend the signed axle once and narrow it for both array lookups.
        const hkLong axle = m_data->m_wheelParams[w_it].m_axle;
        const hkpVehicleFrictionStatus::AxisStatus& axisStatus = m_frictionStatus.m_axis[axle];
        // L0475: bind the axle entry before the world queries, but read it only for a free wheel.
        const hknpBodyId& groundId = groundBodyIds[static_cast<int>(axle)];
        const hknpBodyId groundBody = wheelInfo.m_contactBodyId;
        bool groundIsStatic = false;
        if (groundBody.isValid())
        {
            const hknpWorld* world = m_world;
            if (world->getMotion(world->getBody(groundBody).m_motionId).m_solverId == 0)
            {
                groundIsStatic = true;
            }
        }

        wheelInfo.m_skidEnergyDensity = groundIsStatic ? axisStatus.m_skid_energy_density : 0.0f;
        wheelInfo.m_sideForce = axisStatus.m_side_force;
        wheelInfo.m_sideSlipVelocity = axisStatus.m_side_slip_velocity;
        wheelInfo.m_forwardSlipVelocity = axisStatus.m_forward_slip_velocity;

        rotated.setRotatedDir(m_world->getBody(m_bodyId).m_transform.getRotation(),
                              m_data->m_chassisOrientation.getColumn<1>());
        // L0434: use the aligned load for the rotated direction shared by both projections.
        __m128 direction = _mm_load_ps(reinterpret_cast<const float*>(&rotated));
        hkReal chassisVel = dot3(direction, frictionParams.m_chassis.m_linearVel);

        if (!m_isFixed[w_it])
        {
            if (groundId.isValid())
            {
                const hkpVelocityAccumulator* ground = frictionParams.m_axleParams[static_cast<int>(axle)].m_groundObject;
                direction = _mm_mul_ps(direction, ground->m_linearVel.m_quad);
                const __m128 x = _mm_shuffle_ps(direction, direction, 0);
                const __m128 y = _mm_shuffle_ps(direction, direction, 85);
                const __m128 z = _mm_shuffle_ps(direction, direction, 170);
                chassisVel -= _mm_cvtss_f32(_mm_add_ps(_mm_add_ps(x, y), z));
            }
            wheelInfo.m_noSlipIdealSpinVelocity = chassisVel / m_data->m_wheelParams[w_it].m_radius;
            wheelInfo.m_spinVelocity = (chassisVel + wheelInfo.m_forwardSlipVelocity) / m_data->m_wheelParams[w_it].m_radius;
            wheelInfo.m_spinAngle += wheelInfo.m_spinVelocity * deltaTime;
        }
        else
        {
            wheelInfo.m_spinVelocity = 0.0f;
            wheelInfo.m_noSlipIdealSpinVelocity = 0.0f;
        }
    }
}
}   // namespace f4m_141f9ae20
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
