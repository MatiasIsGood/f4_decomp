// src/f4staging/f4blk_141f90000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>

// @f4 0x141f96020
namespace f4m_141f96020 {
// src: PC_PDB_2019 0x141f96020
// hknpVehicleDefaultAnalogDriverInput::calcSteeringInput

struct hknpVehicleInstance;

struct hknpVehicleDriverInputAnalogStatus
{
    void* m_vtable;
    void* m_referenceCount;
    float m_positionX;     // 0x10
    float m_positionY;     // 0x14
};

struct hknpVehicleDefaultAnalogDriverInput
{
    struct FilteredDriverInputOutput;

    void* m_vtable;
    void* m_referenceCount;
    float m_slopeChangePointX;  // 0x10
    float m_initialSlope;       // 0x14
    float m_deadZone;           // 0x18

    float calcSteeringInput(float deltaTime, const hknpVehicleInstance* vehicle,
                            const hknpVehicleDriverInputAnalogStatus* deviceStatus,
                            FilteredDriverInputOutput& filteredOut) const;
};

float hknpVehicleDefaultAnalogDriverInput::calcSteeringInput(float deltaTime, const hknpVehicleInstance* vehicle,
                                                             const hknpVehicleDriverInputAnalogStatus* deviceStatus,
                                                             FilteredDriverInputOutput& filteredOut) const
{
    float position = deviceStatus->m_positionX;
    float result = 0.0f;
    float absPosition = hkMath::fabs(position);

    if (absPosition >= m_deadZone)
    {
        float sign = position > 0.0f ? 1.0f : -1.0f;

        if (absPosition < m_slopeChangePointX)
        {
            return (absPosition - m_deadZone) * m_initialSlope * sign;
        }
        else
        {
            float deadToChange = m_slopeChangePointX - m_deadZone;
            float valueAtChange = deadToChange * m_initialSlope;
            float secondSlope = (1.0f - valueAtChange) / (1.0f - m_deadZone - deadToChange);
            return (secondSlope * (absPosition - m_slopeChangePointX) + valueAtChange) * sign;
        }
    }
    return result;
}
}   // namespace f4m_141f96020

// @f4 0x141f96200
namespace f4m_141f96200 {
class hknpVehicleDriverInput {
public:
  struct FilteredDriverInputOutput {
    float m_acceleratorPedalInput, m_brakePedalInput, m_steeringWheelInput;
    hkBool m_handbrakeOn, m_tryingToReverse;
  };
};
class hknpVehicleBrake : public hkReferencedObject {
public:
  struct WheelBreakingOutput {
    hkInplaceArray<float, 32> m_brakingTorque;
    hkInplaceArray<hkBool, 32> m_isFixed;
    float m_wheelsTimeSinceMaxPedalInput;
  };
};
class hknpVehicleData : public hkReferencedObject {
public:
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
};
struct hkContactPoint {
  hkVector4f m_position, m_separatingNormal;
};

class hknpAction : public hkReferencedObject {
  hkUlong m_userData;
};
class hknpUnaryAction : public hknpAction {
public:
  hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> m_bodyId;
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
  void *m_world;
  hknpVehicleData *m_data;
  void *m_driverInput;
  void *m_steering;
  void *m_engine;
  void *m_transmission;
  hknpVehicleBrake *m_brake;
  void *m_suspension;
  void *m_aerodynamics;
  void *m_wheelCollide;
  void *m_tyreMarks;
  void *m_velocityDamper;
  hkArray<WheelInfo> m_wheelsInfo;
};
class hknpVehicleDefaultBrake : public hknpVehicleBrake {
public:
  struct WheelBrakingProperties {
    float m_maxBreakingTorque, m_minPedalInputToBlock;
    hkBool m_isConnectedToHandbrake;
  };
  hkArray<WheelBrakingProperties> m_wheelBrakingProperties;
  float m_wheelsMinTimeToBlock;
  virtual void calcBreakingInfo(float, const hknpVehicleInstance *,
                                const hknpVehicleDriverInput::FilteredDriverInputOutput &,
                                WheelBreakingOutput &);
};

// src: PC_PDB_2019 0x141f96200
void hknpVehicleDefaultBrake::calcBreakingInfo(
    float deltaTime, const hknpVehicleInstance *vehicle,
    const hknpVehicleDriverInput::FilteredDriverInputOutput &filteredDriverInfo,
    WheelBreakingOutput &breakingInfo) {
  const float pedal = filteredDriverInfo.m_brakePedalInput;
  const hkBool handbrake = filteredDriverInfo.m_handbrakeOn;
  bool blocking = false;
  for (int i = 0; i < vehicle->m_data->m_numWheels; ++i) {
    breakingInfo.m_isFixed[i] = bool(m_wheelBrakingProperties[i].m_isConnectedToHandbrake) & bool(handbrake);
    const float radius = vehicle->m_data->m_wheelParams[i].m_radius;
    const float limit = pedal * m_wheelBrakingProperties[i].m_maxBreakingTorque;
    const hknpVehicleData::WheelComponentParams &wheel = vehicle->m_data->m_wheelParams[i];
    float linearSpeed = radius * vehicle->m_wheelsInfo[i].m_spinVelocity;
    float brakingForce = -(linearSpeed * (wheel.m_mass / deltaTime));
    float torque = brakingForce * radius;
    if (pedal > m_wheelBrakingProperties[i].m_minPedalInputToBlock)
      blocking = true;
    if (hkMath::fabs(torque) > limit)
      torque = torque > 0.0f ? limit : -limit;
    breakingInfo.m_brakingTorque[i] = torque;
  }
  if (blocking) {
    if (breakingInfo.m_wheelsTimeSinceMaxPedalInput >= m_wheelsMinTimeToBlock) {
      for (int i = 0; i < vehicle->m_data->m_numWheels; ++i)
        if (pedal > m_wheelBrakingProperties[i].m_minPedalInputToBlock)
          breakingInfo.m_isFixed[i] = true;
    } else {
      breakingInfo.m_wheelsTimeSinceMaxPedalInput += deltaTime;
    }
  } else {
    breakingInfo.m_wheelsTimeSinceMaxPedalInput = 0.0f;
  }
}
}   // namespace f4m_141f96200

// @f4 0x141f964f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f964f0 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?calcEngineInfo@hknpVehicleDefaultEngine@@UEAAXMPEBVhknpVehicleInstance@@AEBUFilteredDriverInputOutput@hknpVehicleDriverInput@@AEBUTransmissionOutput@hknpVehicleTransmission@@AEAUEngineOutput@hknpVehicleEngine@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Extensions/Vehicle/Engine/Default/hknpVehicleDefaultEngine.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hkBitFieldBase;
template<class T0> struct hkBitFieldStorage;
template<class T0> class hkBlockStream;
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0> struct hkSignal1;
template<class T0, class T1> struct hkSignal2;
template<class T0, class T1, class T2> struct hkSignal3;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
struct hkAabb16;
class hkBitField;
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class Stream;
}
class hkContactPoint;
class hkCriticalSection;
class hkIntSpaceUtil;
class hkPrimaryCommandDispatcher;
class hkSecondaryCommandDispatcher;
struct hkSignal;
struct hkSlot;
class hknpAction;
class hknpActionManager;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
class hknpBodyManager;
class hknpBodyQualityLibrary;
class hknpBroadPhase;
class hknpBroadPhaseConfig;
class hknpCollisionCacheManager;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
struct hknpConstraintIdDiscriminant;
class hknpConstraintManager;
class hknpContactConstraintSolver;
struct hknpContactSolverType;
class hknpDeactivationManager;
class hknpEventDispatcher;
class hknpInternalCommandProcessor;
class hknpMaterialLibrary;
class hknpModifierManager;
class hknpMotion;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpShape;
class hknpShapeManager;
class hknpShapeTagCodec;
class hknpSimulation;
class hknpSimulationContext;
class hknpSolverData;
struct hknpSolverInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpStepInput;
class hknpThreadSafetyCheck;
class hknpTyremarksInfo;
class hknpTyremarksWheel;
class hknpUnaryAction;
class hknpVehicleAerodynamics;
class hknpVehicleBrake;
class hknpVehicleData;
class hknpVehicleDefaultEngine;
class hknpVehicleDriverInput;
class hknpVehicleDriverInputStatus;
class hknpVehicleEngine;
class hknpVehicleInstance;
class hknpVehicleSteering;
class hknpVehicleSuspension;
class hknpVehicleTransmission;
class hknpVehicleVelocityDamper;
class hknpVehicleWheelCollide;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
class hkpVehicleFrictionDescription;
struct hkpVehicleFrictionStatus;
class hknpVehicleDriverInput : public hkReferencedObject
{
public:
	struct FilteredDriverInputOutput;
	struct FilteredDriverInputOutput
	{
		float m_acceleratorPedalInput;
		float m_brakePedalInput;
		float m_steeringWheelInput;
		hkBool m_handbrakeOn;
		hkBool m_tryingToReverse;
	};
};
class hknpVehicleEngine : public hkReferencedObject
{
public:
	struct EngineOutput;
	struct EngineOutput
	{
		float m_torque;
		float m_rpm;
	};
};
class hknpVehicleTransmission : public hkReferencedObject
{
public:
	struct TransmissionOutput;
	struct TransmissionOutput
	{
		float m_transmissionRPM;
		float m_mainTransmittedTorque;
		float* m_wheelsTransmittedTorque;
		char m_numWheelsTramsmittedTorque;
		hkBool m_isReversing;
		char m_currentGear;
		hkBool m_delayed;
		float m_clutchDelayCountdown;
	};
};
class hknpVehicleDefaultEngine : public hknpVehicleEngine
{
public:
	virtual void calcEngineInfo(float deltaTime, hknpVehicleInstance const * vehicle, hknpVehicleDriverInput::FilteredDriverInputOutput const & filteredDriverInputInfo, hknpVehicleTransmission::TransmissionOutput const & transmissionInfo, hknpVehicleEngine::EngineOutput & engineOutput);
	float m_minRPM;
	float m_optRPM;
	float m_maxRPM;
	float m_maxTorque;
	float m_torqueFactorAtMinRPM;
	float m_torqueFactorAtMaxRPM;
	float m_resistanceFactorAtMinRPM;
	float m_resistanceFactorAtOptRPM;
	float m_resistanceFactorAtMaxRPM;
	float m_clutchSlipRPM;
};
class hknpAction : public hkReferencedObject
{
public:
	unsigned __int64 m_userData;
};
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
class hknpUnaryAction : public hknpAction
{
public:
	hknpBodyId m_bodyId;
};
struct hkpVehicleFrictionStatus
{
	struct AxisStatus;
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
	hkpVehicleFrictionStatus::AxisStatus m_axis[2];
};
class hknpVehicleInstance : public hknpUnaryAction
{
public:
	struct WheelInfo;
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
	hkArray<hknpVehicleInstance::WheelInfo,hkContainerHeapAllocator> m_wheelsInfo;
	hkpVehicleFrictionStatus m_frictionStatus;
	hknpVehicleDriverInputStatus* m_deviceStatus;
	hkArray<hkBool,hkContainerHeapAllocator> m_isFixed;
	float m_wheelsTimeSinceMaxPedalInput;
	hkBool m_tryingToReverse;
	float m_torque;
	float m_rpm;
	float m_mainSteeringAngle;
	float m_mainSteeringAngleAssumingNoReduction;
	hkArray<float,hkContainerHeapAllocator> m_wheelsSteeringAngle;
	hkBool m_isReversing;
	char m_currentGear;
	hkBool m_delayed;
	float m_clutchDelayCountdown;
};
struct hknpBodyIdBaseDiscriminant
{
};
// ref: Havok vehicle default engine, the game's flow (hkpVehicleDefaultEngine::calcEngineInfo)
extern const float DAT_142c4b1a0;
extern const float DAT_142c48d60;

void hknpVehicleDefaultEngine::calcEngineInfo(float deltaTime, hknpVehicleInstance const * vehicle, hknpVehicleDriverInput::FilteredDriverInputOutput const & filteredDriverInputInfo, hknpVehicleTransmission::TransmissionOutput const & transmissionInfo, hknpVehicleEngine::EngineOutput & engineOutput)
{
    float rpm0 = transmissionInfo.m_transmissionRPM;
    engineOutput.m_rpm = rpm0;
    float throttle = filteredDriverInputInfo.m_acceleratorPedalInput;
    if (rpm0 < m_minRPM)
    {
        float slipStart = m_minRPM * DAT_142c4b1a0;
        float slip = throttle * m_clutchSlipRPM;
        if (rpm0 < slipStart)
            engineOutput.m_rpm = m_minRPM + slip;
        else
            engineOutput.m_rpm = (rpm0 - slipStart) * slip / (m_minRPM - slipStart) + m_minRPM;
    }
    float rpm = engineOutput.m_rpm;
    float diff = rpm - m_optRPM;
    float torque;
    float resistance;
    if (diff < 0.0f)
    {
        float inv = DAT_142c48d60 / (m_minRPM - m_optRPM);
        resistance = (((m_resistanceFactorAtMinRPM - m_resistanceFactorAtOptRPM) * inv * diff) + m_resistanceFactorAtOptRPM) * m_maxTorque;
        torque = ((m_torqueFactorAtMinRPM - DAT_142c48d60) * inv * inv * (diff * diff) + DAT_142c48d60) * m_maxTorque;
        if (transmissionInfo.m_transmissionRPM < m_minRPM)
            resistance *= transmissionInfo.m_transmissionRPM / m_minRPM;
    }
    else if (rpm < m_maxRPM)
    {
        float inv = DAT_142c48d60 / (m_maxRPM - m_optRPM);
        resistance = (((m_resistanceFactorAtMaxRPM - m_resistanceFactorAtOptRPM) * inv * diff) + m_resistanceFactorAtOptRPM) * m_maxTorque;
        torque = ((m_torqueFactorAtMaxRPM - DAT_142c48d60) * inv * inv * (diff * diff) + DAT_142c48d60) * m_maxTorque;
    }
    else
    {
        engineOutput.m_rpm = m_maxRPM;
        resistance = m_resistanceFactorAtMaxRPM * m_maxTorque;
        torque = 0.0f;
    }
    engineOutput.m_torque = torque * throttle - resistance;
}
}   // namespace f4m_141f964f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f96c10
namespace f4m_141f96c10 {
// src: Havok Content Tools 2012.1.0

struct hknpVehicleData
{
	char m_reserved0[32];
	signed char m_numWheels;
	char m_reserved1[43];
};

struct hkArrayFloat
{
	float* m_data;
	int m_size;
	int m_capacity;
};

struct hknpVehicleTransmission
{
	struct TransmissionOutput
	{
		float m_transmissionRPM;
		float m_mainTransmittedTorque;
		float* m_wheelsTransmittedTorque;
		char m_numWheelsTramsmittedTorque;
		signed char m_isReversing;
		char m_currentGear;
		signed char m_delayed;
		float m_clutchDelayCountdown;
	};

	virtual void hkVirtual0() {}
	virtual void hkVirtual1() {}
	virtual void hkVirtual2() {}
	virtual void hkVirtual3() {}

	char m_reservedBase[8];
};

class hknpVehicleInstance
{
public:
	struct WheelInfo
	{
		char m_reserved0[0xa4];
		float m_angularVelocity;
		char m_reserved1[0xc0 - 0xa8];
	};

	char m_reserved0[32];
	void* m_world;
	hknpVehicleData* m_data;
	char m_reserved1[128 - 48];
	WheelInfo* m_wheelsInfoData;
	int m_wheelsInfoSize;
	int m_wheelsInfoCapacity;
	char m_reserved2[288 - 144];
};

struct hknpVehicleDefaultTransmission : hknpVehicleTransmission
{
	float m_downshiftRPM;
	float m_upshiftRPM;
	float m_primaryTransmissionRatio;
	float m_clutchDelayTime;
	float m_reverseGearRatio;
	char m_reserved0[4];
	hkArrayFloat m_gearsRatio;
	hkArrayFloat m_wheelsTorqueRatio;

	virtual void calcTransmission(hknpVehicleInstance const* vehicle, TransmissionOutput& transmissionOut) {}
	virtual void calcMainTransmittedTorque(hknpVehicleInstance const* vehicle, TransmissionOutput& transmissionOut) {}

	// src: PC_PDB_2019 0x141f96c10
	virtual float calcTransmissionRPM(hknpVehicleInstance const* vehicle, TransmissionOutput& transmissionOut) const;
	virtual signed char calcIsReversing(hknpVehicleInstance const* vehicle, TransmissionOutput& transmissionOut) const { return 0; }
	virtual void updateCurrentGear(hknpVehicleInstance const* vehicle, TransmissionOutput& transmissionOut) {}
	virtual float calcGearRatio(hknpVehicleInstance const* vehicle, TransmissionOutput& transmissionOut) const { return 1.0f; }
};

// src: PC_PDB_2019 0x141f96c10
float hknpVehicleDefaultTransmission::calcTransmissionRPM(hknpVehicleInstance const* vehicle, TransmissionOutput& transmissionOut) const
{
	const float sec_min = 60.0f;
	const float rev_rad = 0.15915493667125702f;

	int numWheels = vehicle->m_data->m_numWheels;
	float rpm = 0.0f;
	for (int i = 0; i < numWheels; ++i)
	{
		rpm += vehicle->m_wheelsInfoData[i].m_angularVelocity * sec_min * rev_rad * m_wheelsTorqueRatio.m_data[i];
	}

	float gearRatio = calcGearRatio(vehicle, transmissionOut);
	float result = gearRatio * rpm;
	float val = result;
	float zero = 0.0f;
	return _mm_cvtss_f32(_mm_max_ss(_mm_load_ss(&zero), _mm_load_ss(&val)));
}
}   // namespace f4m_141f96c10
