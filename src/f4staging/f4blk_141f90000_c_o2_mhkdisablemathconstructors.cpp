// src/f4staging/f4blk_141f90000_c_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f9c2f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f9c2f0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x141f9c2f0

struct hknpBodyId {
    hkInt32 m_serialAndIndex;

    hkInt32 getIndex() const { return m_serialAndIndex; }
};

struct hknpMotionId {
    hkInt32 m_value;

    hkInt32 getIndex() const { return m_value; }
};

class hknpShape;
class hknpVehicleDriverInput;
class hknpVehicleSteering;
class hknpVehicleEngine;
class hknpVehicleTransmission;
class hknpVehicleBrake;
class hknpVehicleAerodynamics;
class hknpTyremarksInfo;
class hknpVehicleVelocityDamper;
class hknpVehicleDriverInputStatus;
class hknpVehicleWheelCollide;

struct hknpThreadSafetyCheck {
    hkUint64 m_state;
    hkUint32 m_enabled;
    hkUint32 m_flags;

    void acquireReadAccess();
    void releaseReadAccess();

    struct ReadAccess {
        hknpThreadSafetyCheck* m_check;
        ReadAccess(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
        ~ReadAccess() { m_check->releaseReadAccess(); }
    };
};

struct __declspec(align(16)) hknpBody {
    hkTransformf m_transform;
    hkUint16 m_aabbMinX;
    hkUint16 m_aabbMinY;
    hkUint16 m_aabbMinZ;
    hkUint16 m_aabbKey;
    hkUint16 m_aabbMaxX;
    hkUint16 m_aabbMaxY;
    hkUint16 m_aabbMaxZ;
    hkUint16 m_aabbPad;
    const hknpShape* m_shape;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    hkUint16 m_materialId;
    hkUint16 m_qualityId;
    hkUint64 m_userData;
    hkUint16 m_spuFlags;
    hkUint8 m_maxTimDistance;
    hkUint8 m_timAngle;
    hkUint32 m_activationPriority;
    hkVector4f m_reserved;

    hknpMotionId getMotionId() const { return m_motionId; }
};

struct __declspec(align(16)) hknpMotion {
    hkVector4f m_centerOfMass;
    hkQuaternionf m_orientation;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousLinearVelocity;
    hkVector4f m_previousAngularVelocity;
    hkVector4f m_inertiaAndMassInv;
    hkVector4f m_motionProperties;
};

struct hknpBodyManager {
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    hkTransformf m_storage0;
    hkTransformf m_storage1;
    hkVector4f m_storage2;
    hkVector4f m_storage3;
    hkVector4f m_storage4;
};

struct hknpMotionManager {
    hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;
};

struct hknpWorldSubsystemBlock {
    hkTransformf m_block0;
    hkTransformf m_block1;
    hkTransformf m_block2;
    hkTransformf m_block3;
};

class hknpWorld : public hkReferencedObject {
public:
    hkUint64 m_userData;
    hkUint64 m_worldFlags;
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hknpWorldSubsystemBlock m_broadPhaseStorage;
    hknpWorldSubsystemBlock m_narrowPhaseStorage;
    hknpWorldSubsystemBlock m_solverStorage;
    hknpWorldSubsystemBlock m_simulationStorage;
    hknpWorldSubsystemBlock m_eventStorage;
    hkTransformf m_collisionDispatcherStorage;
    hkTransformf m_materialLibraryStorage;
    hkVector4f m_qualityLibraryStorage0;
    hkVector4f m_qualityLibraryStorage1;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    const hknpBody& getBody(hknpBodyId bodyId) const {
        hknpThreadSafetyCheck::ReadAccess guard(&m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.getIndex()];
    }

    const hknpMotion& getMotion(hknpMotionId motionId) const {
        hknpThreadSafetyCheck::ReadAccess guard(&m_threadSafetyCheck);
        return m_motionManager.m_motions[motionId.getIndex()];
    }
};

class hknpUnaryAction : public hkReferencedObject {
public:
    hkUlong m_userData;
    hknpBodyId m_bodyId;

    hknpBodyId getBodyId() const { return m_bodyId; }
};

class hknpVehicleData : public hkReferencedObject {
public:
    hkVector4f m_gravity;
    hkInt8 m_numWheels;
    hkBool m_alreadyInitialised;
    hkRotationf m_chassisOrientation;
};

class hknpVehicleSuspension : public hkReferencedObject {
public:
    struct SuspensionWheelParameters {
        hkVector4f m_hardpointChassisSpace;
        hkVector4f m_directionChassisSpace;
        hkReal m_length;
    };

    hkArray<SuspensionWheelParameters, hkContainerHeapAllocator> m_wheelParams;
};

class hknpVehicleInstance : public hknpUnaryAction {
public:
    struct __declspec(align(16)) WheelInfo {
        hkVector4f m_contactPosition;
        hkVector4f m_contactNormal;
        hkReal m_contactFriction;
        hknpBodyId m_contactBodyId;
        hkUint32 m_contactShapeKey;
        hkReal m_contactWeight;
        hkVector4f m_hardPointWs;
        hkVector4f m_rayEndPointWs;
        hkReal m_currentSuspensionLength;
        hkBool m_isInContact;
        hkReal m_spinVelocity;
        hkReal m_spinAngle;
        hkVector4f m_suspensionDirectionWs;
        hkVector4f m_spinAxisChassisSpace;
        hkVector4f m_spinAxisWs;
        hkQuaternionf m_steeringOrientationChassisSpace;
        hkReal m_skidEnergyDensity;
        hkReal m_sideForce;
        hkReal m_forwardSlipVelocity;
        hkReal m_sideSlipVelocity;
        hkVector4f m_extraInfo;
    };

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
    hkArray<WheelInfo, hkContainerHeapAllocator> m_wheelsInfo;

    const hknpWorld* getWorld() const { return m_world; }
};

class hknpVehicleWheelCollide : public hkReferencedObject {
public:
    hkBool m_alreadyUsed;
    hkUint8 m_type;
};

class hknpVehicleLinearCastWheelCollide : public hknpVehicleWheelCollide {
public:
    struct __declspec(align(16)) WheelState {
        hkVector4f m_aabbMin;
        hkVector4f m_aabbMax;
        const hknpShape* m_shape;
        hkTransformf m_transform;
        hkVector4f m_to;
    };

    hkArray<WheelState, hkContainerHeapAllocator> m_wheelStates;
    hkReal m_maxExtraPenetration;
    hkReal m_startPointTolerance;
    hknpBodyId m_chassisBody;

    void updateWheelState(const hknpVehicleInstance* vehicle, hkUint8 wheelNum);
};

void hknpVehicleLinearCastWheelCollide::updateWheelState(const hknpVehicleInstance* vehicle, hkUint8 wheelNum) {
    const hknpVehicleInstance::WheelInfo& wheelInfo = vehicle->m_wheelsInfo[wheelNum];
    WheelState& wheelState = m_wheelStates[wheelNum];

    const hknpBody& chassisBody = vehicle->getWorld()->getBody(vehicle->getBodyId());
    const hknpMotion& chassisMotion = vehicle->getWorld()->getMotion(chassisBody.getMotionId());

    hkQuaternionf rot;
    rot.setMul(chassisMotion.m_orientation, wheelInfo.m_steeringOrientationChassisSpace);

    hkRotationf rotation;
    rotation.setColumn<0>(vehicle->m_data->m_chassisOrientation.getColumn<1>());
    rotation.setColumn<1>(vehicle->m_data->m_chassisOrientation.getColumn<0>());
    rotation.setColumn<2>(vehicle->m_data->m_chassisOrientation.getColumn<2>());

    hkQuaternionf orient;
    orient.set(rotation);
    rot.setMul(rot, orient);

    wheelState.m_transform.set(rot, wheelInfo.m_hardPointWs);

    hkSimdFloat32 suspensionLength =
        hkSimdFloat32::fromFloat(vehicle->m_suspension->m_wheelParams[wheelNum].m_length);
    wheelState.m_to.setAddMul(wheelInfo.m_hardPointWs, wheelInfo.m_suspensionDirectionWs, suspensionLength);
}
}   // namespace f4m_141f9c2f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f9c520
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f9c520 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpVehicleData
{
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
		hkInt8 m_axle;
	};

	hkUint8 m_pad0[0x90];
	WheelComponentParams* m_wheelParams;
};

class hknpVehicleInstance
{
public:
	hkUint8 m_pad0[0x28];
	hknpVehicleData* m_data;
};

struct hkTransformLayout
{
	hkVector4f m_col0;
	hkVector4f m_col1;
	hkVector4f m_col2;
	hkVector4f m_translation;
};

class hknpVehicleLinearCastWheelCollide
{
public:
	struct WheelState
	{
		hkUint8 m_pad0[0x30];
		hkTransformLayout m_transform;
		hkVector4f m_to;
	};

	hkUint8 m_pad0[0x18];
	hkArray<WheelState> m_wheelStates;

	void calcAabbOfWheel(const hknpVehicleInstance* vehicle, hkUint8 wheelNum, hkAabb& aabbOut) const;
};

// src: PC_PDB_2019 0x141f9c520
void hknpVehicleLinearCastWheelCollide::calcAabbOfWheel(const hknpVehicleInstance* vehicle, hkUint8 wheelNum, hkAabb& aabbOut) const
{
	const hknpVehicleData::WheelComponentParams& wheelParams = vehicle->m_data->m_wheelParams[wheelNum];
	const hkReal radius = wheelParams.m_radius;
	const hkReal halfWidth = wheelParams.m_width * 0.5f;
	hkVector4f halfExtents;
	halfExtents.set(radius, radius, halfWidth, 0.0f);

	hkTransformLayout transform = m_wheelStates[wheelNum].m_transform;
	transform.m_translation = m_wheelStates[wheelNum].m_to;
	const hkVector4f center = transform.m_translation;

	hkVector4f he0; he0.setBroadcast<0>(halfExtents);
	hkVector4f he1; he1.setBroadcast<1>(halfExtents);
	hkVector4f he2; he2.setBroadcast<2>(halfExtents);
	he0.mul(transform.m_col0);
	he1.mul(transform.m_col1);
	he2.mul(transform.m_col2);
	he0.setAbs(he0);
	he1.setAbs(he1);
	he2.setAbs(he2);
	he2.add(hkVector4f::getConstant<HK_QUADREAL_0>());

	hkVector4f he; he.setAdd(he1, he0);
	he.add(he2);

	aabbOut.m_max.setAdd(center, he);
	hkVector4f negHe; negHe.setNeg<4>(he);
	aabbOut.m_min.setAdd(negHe, center);
}
}   // namespace f4m_141f9c520
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
