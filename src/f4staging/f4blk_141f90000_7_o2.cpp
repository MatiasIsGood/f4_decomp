// src/f4staging/f4blk_141f90000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x141f97080
namespace f4m_141f97080 {
struct hknpBodyId {
    uint32_t m_value;
};

class hknpWorld;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject() {}
    uint16_t m_memSizeAndFlags;
    uint16_t m_referenceCount;

    hkReferencedObject() : m_memSizeAndFlags(1), m_referenceCount(0xffff) {}
};

class hknpAction : public hkReferencedObject {
public:
    uint64_t m_userData;

    explicit hknpAction(uint64_t userData = 0) : m_userData(userData) {}
};

class hknpUnaryAction : public hknpAction {
public:
    hknpBodyId m_bodyId;

    explicit hknpUnaryAction(hknpBodyId bodyId, uint64_t userData = 0)
        : hknpAction(userData), m_bodyId(bodyId) {}
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray() : m_data(nullptr), m_size(0), m_capacityAndFlags(static_cast<int>(0x80000000u)) {}
};

struct hkpVehicleFrictionStatus {
    uint64_t m_data[9];

    hkpVehicleFrictionStatus() {
        m_data[0] = 0;
        m_data[1] = 0;
        m_data[2] = 0;
        m_data[3] = 0;
        m_data[4] = 0;
        m_data[5] = 0;
        m_data[6] = 0;
        m_data[7] = 0;
        m_data[8] = 0;
    }
};

class hknpVehicleInstance : public hknpUnaryAction {
public:
    hknpVehicleInstance(hknpBodyId chassis, hknpWorld* world);

    hknpWorld* m_world;
    void* m_data;
    void* m_driverInput;
    void* m_steering;
    void* m_engine;
    void* m_transmission;
    void* m_brake;
    void* m_suspension;
    void* m_aerodynamics;
    void* m_wheelCollide;
    void* m_tyreMarks;
    void* m_velocityDamper;
    hkArray<uint8_t> m_wheelsInfo;
    hkpVehicleFrictionStatus m_frictionStatus;
    void* m_deviceStatus;
    hkArray<uint8_t> m_isFixed;
    float m_wheelsTimeSinceMaxPedalInput;
    uint8_t m_tryingToReverse;
    float m_torque;
    float m_rpm;
    float m_mainSteeringAngle;
    float m_mainSteeringAngleAssumingNoReduction;
    hkArray<float> m_wheelsSteeringAngle;
    uint8_t m_isReversing;
    char m_currentGear;
    uint8_t m_delayed;
    float m_clutchDelayCountdown;
};

// src: PC_PDB_2019 0x141f97080
hknpVehicleInstance::hknpVehicleInstance(hknpBodyId chassis, hknpWorld* world)
    : hknpUnaryAction(chassis), m_world(world)
{
    m_data = nullptr;
    m_driverInput = nullptr;
    m_steering = nullptr;
    m_engine = nullptr;
    m_transmission = nullptr;
    m_brake = nullptr;
    m_suspension = nullptr;
    m_aerodynamics = nullptr;
    m_wheelCollide = nullptr;
    m_tyreMarks = nullptr;
    m_velocityDamper = nullptr;
    m_deviceStatus = nullptr;
}
}   // namespace f4m_141f97080

// @f4 0x141f97580
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141f97580 {
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450

struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {};
struct hknpMotionId
    : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const void *m_shape;
  hkUint16 m_aabb[8];
  hknpBodyId m_id, m_nextAttachedBodyId;
  hknpMotionId m_motionId;
  unsigned m_broadPhaseId;
  hkUint16 m_materialId;
  unsigned char m_qualityAndMotionProperties[22];
  hkUlong m_userData;
};
struct hknpMotion {
  void getPointVelocity(const hkVector4f &, hkVector4f &) const;
  hkVector4f m_centerOfMassAndMassFactor;
  hkQuaternionf m_orientation;
  hkHalf m_inverseInertia[4];
  hknpBodyId m_firstAttachedBodyId;
  unsigned m_solverId;
  hkUint16 m_linearVelocityCage[3], m_integrationFactor, m_motionPropertiesId;
  hkUint16 m_maxLinearAccelerationDistancePerStep,
      m_maxRotationToPreventTunneling;
  unsigned char m_cellIndex, m_spaceSplitterWeight;
  hkVector4f m_linearVelocity, m_angularVelocity, m_previousStepLinearVelocity,
      m_previousStepAngularVelocity;
};
struct hknpMaterialLibrary;
class hknpThreadSafetyCheck {
public:
  template <int Mode> struct Accessor;
  void acquireWriteAccess();
  void releaseWriteAccess();
  void acquireReadAccess();
  void releaseReadAccess();
};
template <int Mode> struct hknpThreadSafetyCheck::Accessor {
  hknpThreadSafetyCheck &m_owner;
  Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) {
    m_owner.acquireReadAccess();
  }
  ~Accessor() { m_owner.releaseReadAccess(); }
};
template <> struct hknpThreadSafetyCheck::Accessor<1> {
  hknpThreadSafetyCheck &m_owner;
  Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) { m_owner.acquireWriteAccess(); }
  ~Accessor() { m_owner.releaseWriteAccess(); }
};
struct hknpBodyManager {
  void *m_world;
  void *m_motionManager;
  hkArray<hknpBody> m_bodies;
  char m_state[168];
  const hknpBody &getBody(hknpBodyId id) const {
    return m_bodies[int(id.value())];
  }
};
struct hknpMotionManager {
  hknpBodyManager *m_bodyManager;
  hkArray<hknpMotion> m_motions;
  const hknpMotion &getMotion(hknpMotionId id) const {
    return m_motions[int(id.value())];
  }
};
struct hknpWorld {
  char m_referenceObject[16];
  hknpBodyManager m_bodyManager;
  hknpMotionManager m_motionManager;
  char m_simulationState[1240];
  hknpMaterialLibrary *m_materialLibrary;
  char m_worldSettings[192];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;

  __forceinline const hknpBody &getBody(hknpBodyId id) const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    const hknpBody &body = m_bodyManager.getBody(id);
    return body;
  }
  hknpMotion &accessMotion(hknpMotionId id) {
    hknpThreadSafetyCheck::Accessor<1> write(m_threadSafetyCheck);
    hknpMotion &motion = m_motionManager.m_motions[int(id.value())];
    return motion;
  }

};

struct hknpVehicleSuspension;
struct hknpVehicleData : hkReferencedObject {
  struct WheelComponentParams {
    float m_radius, m_mass, m_width, m_friction, m_viscosityFriction,
        m_maxFriction;
    float m_slipAngle, m_forceFeedbackMultiplier, m_maxContactBodyAcceleration;
    char m_axle;
  };
  hkVector4f m_gravity;
  char m_numWheels;
  hkRotationf m_chassisOrientation;
  float m_torqueRollFactor, m_torquePitchFactor, m_torqueYawFactor,
      m_extraTorqueFactor;
  float m_maxVelocityForPositionalFriction, m_chassisUnitInertiaYaw,
      m_chassisUnitInertiaRoll;
  float m_chassisUnitInertiaPitch, m_frictionEqualizer,
      m_normalClippingAngleCos, m_maxFrictionSolverMassRatio;
  hkArray<WheelComponentParams> m_wheelParams;
  hkArray<signed char> m_numWheelsPerAxle;
  char m_frictionDescription[0xf0];
  bool m_alreadyInitialised;
  virtual void init(const void *suspensionWheelParams, const hknpBody &, hknpMotion &);
};
struct hkContactPoint {
  hkVector4f m_position, m_separatingNormal;
};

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
  hknpBodyId m_bodyId;
};
class hknpVehicleInstance;
class hknpVehicleWheelCollide : public hkReferencedObject {
public:
  bool m_alreadyUsed;
  virtual void init(const hknpVehicleInstance *);
};
class hknpVehicleInstance : public hknpUnaryAction {
public:
  struct WheelInfo {
    void init();
    hkContactPoint m_contactPoint;
    float m_contactFriction;
    unsigned m_contactBodyId, m_contactShapeKey;
    hkVector4f m_hardPointWs, m_rayEndPointWs;
    float m_currentSuspensionLength;
    hkVector4f m_suspensionDirectionWs, m_spinAxisChassisSpace, m_spinAxisWs;
    hkQuaternionf m_steeringOrientationChassisSpace;
    float m_spinVelocity, m_noSlipIdealSpinVelocity, m_spinAngle,
        m_skidEnergyDensity;
    float m_sideForce, m_forwardSlipVelocity, m_sideSlipVelocity;
  };

  hknpWorld *m_world;
  hknpVehicleData *m_data;
  void *m_driverInput, *m_steering, *m_engine, *m_transmission, *m_brake;
  hknpVehicleSuspension *m_suspension;
  void *m_aerodynamics;
  hknpVehicleWheelCollide *m_wheelCollide;
  void *m_tyreMarks, *m_velocityDamper;
  hkArray<WheelInfo> m_wheelsInfo;
  float m_frictionStatus[18];
  void *m_deviceStatus;
  hkArray<hkBool> m_isFixed;
  float m_wheelsTimeSinceMaxPedalInput;
  hkBool m_tryingToReverse;
  float m_torque, m_rpm, m_mainSteeringAngle, m_mainSteeringAngleAssumingNoReduction;
  hkArray<float> m_wheelsSteeringAngle;
  hkBool m_isReversing;
  hkInt8 m_currentGear;
  hkBool m_delayed;
  float m_clutchDelayCountdown;
  virtual void init();
};


void hknpVehicleInstance::init() {
    const hknpBody &body = m_world->getBody(m_bodyId);
    hknpMotion &motion = m_world->accessMotion(body.m_motionId);
    if (!m_data->m_alreadyInitialised)
        m_data->init(&m_suspension->m_wheelParams, m_world->getBody(m_bodyId), motion);

    hkVector4f yaw, roll, pitch;
    yaw.setAbs(m_data->m_chassisOrientation.getColumn<0>());
    roll.setAbs(m_data->m_chassisOrientation.getColumn<1>());
    pitch.setAbs(m_data->m_chassisOrientation.getColumn<2>());
    hkSimdFloat32 y, r, p;
    y.setFromFloat(m_data->m_chassisUnitInertiaYaw);
    r.setFromFloat(m_data->m_chassisUnitInertiaRoll);
    p.setFromFloat(m_data->m_chassisUnitInertiaPitch);
    hkVector4f inverse;
    inverse.load<4, HK_IO_BYTE_ALIGNED>(motion.m_inverseInertia);
    hkSimdFloat32 mass;
    mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(inverse.getComponent<3>());
    yaw.mul(y); roll.mul(r); pitch.mul(p);
    yaw.add(roll); yaw.add(pitch); yaw.mul(mass);
    motion.m_inverseInertia[0].set<false>(1.0f / yaw(0));
    motion.m_inverseInertia[1].set<false>(1.0f / yaw(1));
    motion.m_inverseInertia[2].set<false>(1.0f / yaw(2));
    inverse.load<4, HK_IO_BYTE_ALIGNED>(motion.m_inverseInertia);
    mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(inverse.getComponent<3>());
    motion.m_inverseInertia[3].set<false>(1.0f / mass.getReal());
    m_wheelsInfo.setSize(m_data->m_numWheels);
    for (int i = 0; i < m_wheelsInfo.getSize(); ++i) m_wheelsInfo[i].init();
    m_isFixed.setSize(m_data->m_numWheels);
    for (int i = 0; i < m_isFixed.getSize(); ++i) m_isFixed[i] = false;
    m_wheelsTimeSinceMaxPedalInput = 0.f;
    m_mainSteeringAngle = m_mainSteeringAngleAssumingNoReduction = 0.f;
    m_wheelsSteeringAngle.setSize(m_data->m_numWheels);
    for (int i = 0; i < m_wheelsSteeringAngle.getSize(); ++i) m_wheelsSteeringAngle[i] = 0.f;
    m_torque = m_rpm = 0.f;
    m_isReversing = false;
    m_currentGear = 0;
    m_delayed = false;
    m_clutchDelayCountdown = 0.f;
    m_wheelCollide->init(this);
    m_wheelCollide->m_alreadyUsed = true;
}
}   // namespace f4m_141f97580
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141f97b70
namespace f4m_141f97b70 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hknpVehicleWheelCollide
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038(uint64_t value);
};

struct hknpVehicleInstance
{
    uint8_t unknown000[0x68];
    hknpVehicleWheelCollide* m_wheelCollide;
};

struct hknpActionManager
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_141f97b70(hknpVehicleInstance* object, hknpActionManager* manager)
{
    hknpVehicleWheelCollide* collide = object->m_wheelCollide;
    uint64_t value = manager->unknown010;
    collide->unknown038(value);
}
}   // namespace f4m_141f97b70

// @f4 0x141f97b90
namespace f4m_141f97b90 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x68];
    Object2* m68; // +0x68
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
};


void FUN_141f97b90(Object* apArg1)
{
    apArg1->m68->vf8();
}
}   // namespace f4m_141f97b90

// @f4 0x141f97bb0
namespace f4m_141f97bb0 {
// src: Havok 2014.1.0 SDK, hkMonitorStream.h (timer command and stream accessors)

class hkMonitorStream
{
public:
	struct TimerCommand
	{
		const char* m_commandAndMonitor;
		unsigned int m_time0;
		unsigned int m_time1;
		__forceinline void setTime();
	};

	static hkMonitorStream& getInstance()
	{
		extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;
		return *hkMonitorStream__m_instance.getData();
	}

	__forceinline char* getEnd() { return m_end; }
	__forceinline char* getCapacityMinus16() { return m_capacityMinus16; }
	__forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
	__forceinline void setEnd(char* ptr) { m_end = ptr; }

	char* m_start;
	char* m_end;
	char* m_capacity;
	char* m_capacityMinus16;
	unsigned char m_isBufferAllocatedOnTheHeap;
};

// src: Havok 2014.1.0 SDK (the timer command's setTime)
__forceinline void hkMonitorStream::TimerCommand::setTime()
{
	m_time0 = (unsigned int)__rdtsc();
}

// src: PDB 1.10.155 (the discriminant type name of the body id handle)
struct hknpBodyIdBaseDiscriminant {};

// src: PDB 1.10.155 (the handle base)
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

// src: PDB 1.10.155 (the state, the enabled flag, the two access methods and the size, 0x38)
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
	// src: Havok 2014.1.0 SDK (the scoped accessor and its reference member; access 0 is the read access)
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

// src: PDB 1.10.155 (the transform member and the size, 0x90)
class hknpBody
{
public:
	hkTransformf m_transform;
	unsigned char unknown040[0x50];
};

// src: PDB 1.10.155 (the body array and the getter, the size, 0xc8)
class hknpBodyManager
{
public:
	unsigned char unknown000[0x10];
	hkArrayBase<hknpBody> m_bodies;
	unsigned char unknown020[0xc8 - 0x20];

	const hknpBody& getBody(hknpBodyId bodyId) const
	{
		return m_bodies[(int)bodyId.valueUnchecked()];
	}
};

// src: PDB 1.10.155 (the body manager at 0x10, the thread-safety check at 0x690, getBody)
class hknpWorld
{
public:
	unsigned char unknown000[0x10];
	hknpBodyManager m_bodyManager;
	unsigned char unknown0d8[0x690 - 0xd8];
	mutable hknpThreadSafetyCheck m_threadSafetyCheck;

	const hknpBody& getBody(hknpBodyId bodyId) const
	{
		hknpThreadSafetyCheck::Accessor<0> accessor(m_threadSafetyCheck);
		return m_bodyManager.getBody(bodyId);
	}
};

// src: PDB 1.10.155 (the wheel count, the wheel parameter array and the wheel parameter struct)
class hknpVehicleData
{
public:
	struct WheelComponentParams
	{
		float m_radius;
		unsigned char unknown004[0x24];
	};
	unsigned char unknown000[0x20];
	signed char m_numWheels;
	unsigned char unknown021[0x90 - 0x21];
	hkArrayBase<WheelComponentParams> m_wheelParams;
	unsigned char unknown0a0[0x1b0 - 0xa0];
};

// src: PDB 1.10.155 (the wheel parameter array and the wheel parameter struct)
class hknpVehicleSuspension
{
public:
	struct SuspensionWheelParameters
	{
		hkVector4f m_hardpointChassisSpace;
		hkVector4f m_directionChassisSpace;
		float m_length;
		unsigned char unknown024[12];
	};
	unsigned char unknown000[0x10];
	hkArrayBase<SuspensionWheelParameters> m_wheelParams;
};

// src: PDB 1.10.155 (the base, the members, the virtual slots up to updateBeforeCollisionDetection)
class hknpVehicleWheelCollide : public hkReferencedObject
{
public:
	struct CollisionDetectionWheelOutput;
	virtual void init(const class hknpVehicleInstance*);
	virtual void collideWheels(float, const class hknpVehicleInstance*, CollisionDetectionWheelOutput*, hknpWorld*);
	virtual void updateBeforeCollisionDetection(const class hknpVehicleInstance*) = 0;
	unsigned char m_alreadyUsed;
	unsigned char m_type;
	unsigned char unknown012[2];
	unsigned int m_wheelCollisionFilterInfo;
};

class hknpVehicleDriverInput;
class hknpVehicleSteering;
class hknpVehicleEngine;
class hknpVehicleTransmission;
class hknpVehicleBrake;
class hknpVehicleAerodynamics;
class hknpTyremarksInfo;
class hknpVehicleVelocityDamper;

// src: PDB 1.10.155 (the body id at 0x18 and the size, 0x20)
class hknpUnaryAction
{
	unsigned char unknown000[0x18];
public:
	hknpBodyId m_bodyId;
	unsigned char unknown01c[4];
};

// src: PDB 1.10.155 (the base, the members up to the wheel info array, the nested wheel info and the size, 0x120)
class hknpVehicleInstance : public hknpUnaryAction
{
public:
	struct WheelInfo
	{
		unsigned char unknown000[0x30];
		hkVector4f m_hardPointWs;
		hkVector4f m_rayEndPointWs;
		unsigned char unknown050[16];
		hkVector4f m_suspensionDirectionWs;
		unsigned char unknown070[0xc0 - 0x70];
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
	unsigned char unknown090[0x120 - 0x90];

	void updateBeforeCollisionDetection();
};

// src: PC_PDB_2019 0x141f97bb0
void hknpVehicleInstance::updateBeforeCollisionDetection()
{
	{
		hkMonitorStream& monitorStream = hkMonitorStream::getInstance();
		if (monitorStream.memoryAvailable())
		{
			hkMonitorStream::TimerCommand* timerCommand = reinterpret_cast<hkMonitorStream::TimerCommand*>(monitorStream.getEnd());
			timerCommand->m_commandAndMonitor = "T" "t" "UpdateBeforeCD";
			timerCommand->setTime();
			monitorStream.setEnd((char*)(timerCommand + 1));
		}
	}

	const hkTransformf& car_transform = m_world->getBody(m_bodyId).m_transform;

	hkArray<WheelInfo, hkContainerHeapAllocator>& wheelInfos = m_wheelsInfo;  // Q14: kept for the bytes (the PDB lists no such local); 486 B with it (exact), 487 B with the member array named in the loop instead

	for (int w_it = 0; w_it < m_data->m_numWheels; ++w_it)
	{
		WheelInfo& wheel_info = wheelInfos[w_it];

		wheel_info.m_suspensionDirectionWs.setRotatedDir(car_transform.getRotation(), m_suspension->m_wheelParams[w_it].m_directionChassisSpace);
		wheel_info.m_hardPointWs.setTransformedPos(car_transform, m_suspension->m_wheelParams[w_it].m_hardpointChassisSpace);

		wheel_info.m_rayEndPointWs.setAddMul(wheel_info.m_hardPointWs, wheel_info.m_suspensionDirectionWs, hkSimdFloat32::fromFloat(m_suspension->m_wheelParams[w_it].m_length + m_data->m_wheelParams[w_it].m_radius));
	}

	m_wheelCollide->updateBeforeCollisionDetection(this);

	{
		hkMonitorStream& monitorStream = hkMonitorStream::getInstance();
		if (monitorStream.memoryAvailable())
		{
			hkMonitorStream::TimerCommand* timerCommand = reinterpret_cast<hkMonitorStream::TimerCommand*>(monitorStream.getEnd());
			timerCommand->m_commandAndMonitor = "E" "t";
			timerCommand->setTime();
			monitorStream.setEnd((char*)(timerCommand + 1));
		}
	}
}
}   // namespace f4m_141f97bb0

// @f4 0x141f97f70
namespace f4m_141f97f70 {
extern unsigned long DAT_145b02f18;
extern const char DAT_142ea9a40[]; // Timer start: ApplyVehicleForces.
extern const char DAT_142c630d0[]; // Timer end.

class hkMonitorStream {
public:
    static hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18)); }

    void addTimerCommand(const char* command)
    {
        TimerCommand* timer = reinterpret_cast<TimerCommand*>(m_end);
        if (m_end < m_capacityEnd) {
            timer->m_command = command;
            timer->m_time0 = static_cast<hkUint32>(__rdtsc());
            m_end = reinterpret_cast<char*>(timer + 1);
        }
    }

private:
    struct TimerCommand {
        const char* m_command;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityEnd;
};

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
    void setAngularVelocity(const hkVector4f& angularVelocity);

    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkUint8 m_inertiaAndMotionState[0x20];
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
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
    void acquireWriteAccess();
    void releaseWriteAccess();

    class ScopedReadAccess {
    public:
        explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ScopedReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };

    class ScopedWriteAccess {
    public:
        explicit ScopedWriteAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireWriteAccess(); }
        ~ScopedWriteAccess() { m_check.releaseWriteAccess(); }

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

    hknpMotion& accessMotion(hknpMotionId motionId)
    {
        const hknpThreadSafetyCheck::ScopedWriteAccess writeAccess(m_threadSafetyCheck);
        return m_motionManager.m_motions[motionId.value()];
    }

private:
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hkUint8 m_simulationState[0x570];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpVehicleInstance : public hkReferencedObject {
public:
    struct StepResults {
        hkVector4f m_chassisLinearVel;
        hkVector4f m_chassisAngularVel;
    };

    void applyForcesFromStep(StepResults& stepResults);

private:
    hkUint8 m_actionState[8];
    hknpBodyId m_chassisBodyId;
    hknpWorld* m_world;
};

// src: PC_PDB_2019 0x141f97f70
void hknpVehicleInstance::applyForcesFromStep(StepResults& stepResults)
{
    hkMonitorStream::getInstance().addTimerCommand(DAT_142ea9a40);
    const hknpBody& chassisBody = m_world->getBody(m_chassisBodyId);
    hknpMotion& chassisMotion = m_world->accessMotion(chassisBody.m_motionId);
    chassisMotion.setAngularVelocity(stepResults.m_chassisAngularVel);
    chassisMotion.m_linearVelocity = stepResults.m_chassisLinearVel;
    hkMonitorStream::getInstance().addTimerCommand(DAT_142c630d0);
}
}   // namespace f4m_141f97f70
