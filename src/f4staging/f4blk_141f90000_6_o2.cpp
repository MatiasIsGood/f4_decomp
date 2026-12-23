// src/f4staging/f4blk_141f90000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141f96130
namespace f4m_141f96130 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141f96130(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141f96130

// @f4 0x141f966e0
namespace f4m_141f966e0 {
// src: PC_PDB_2019 0x141f966e0
// Real name: hknpVehicleDefaultSteering::calcSteering
// Source file: Havok/Physics/Physics/Extensions/Vehicle/Steering/Default/hknpVehicleDefaultSteering.cpp

struct hknpVehicleInstance;
struct FilteredDriverInputOutput {
    float m_acceleratorPedalInput;
    float m_brakePedalInput;
    float m_steeringWheelInput;
    char m_handbrakeOn;
    char m_tryingToReverse;
};

struct hknpVehicleSteering {
    struct SteeringAnglesOutput {
        float m_mainSteeringAngle;
        float m_mainSteeringAngleAssumingNoReduction;
        struct WheelAngles {
            float* data;
            unsigned int size;
            unsigned int capacity;
        } m_wheelsSteeringAngle;
    };
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
};

struct hknpVehicleInstance {
    char gap[128];
    struct WheelInfoArray {
        void* data;
        unsigned int size;
        unsigned int capacity;
    } m_wheelsInfo;
};

struct hknpVehicleDefaultSteering : hknpVehicleSteering {
    float m_maxSteeringAngle;
    float m_maxSpeedFullSteeringAngle;
    float m_padding[2];
    struct BoolArray {
        char* data;
        unsigned int size;
        unsigned int capacity;
    } m_doesWheelSteer;

    virtual void calcSteering(
        float deltaTime,
        hknpVehicleInstance const* vehicle,
        FilteredDriverInputOutput const& filteredInfoOutput,
        SteeringAnglesOutput& steeringOutput);
    virtual void calcMainSteeringAngle(
        float deltaTime,
        hknpVehicleInstance const* vehicle,
        FilteredDriverInputOutput const& filteredInfoOutput,
        SteeringAnglesOutput& steeringOutput);
};

void hknpVehicleDefaultSteering::calcSteering(
    float deltaTime,
    hknpVehicleInstance const* vehicle,
    FilteredDriverInputOutput const& filteredInfoOutput,
    hknpVehicleSteering::SteeringAnglesOutput& steeringOutput)
{
    calcMainSteeringAngle(deltaTime, vehicle, filteredInfoOutput, steeringOutput);
    int i = 0;
    int n = 0;
    for (; n < (int)m_doesWheelSteer.size; ++n) {
        if (m_doesWheelSteer.data[n]) {
            steeringOutput.m_wheelsSteeringAngle.data[n] = steeringOutput.m_mainSteeringAngle;
        } else {
            steeringOutput.m_wheelsSteeringAngle.data[n] = 0;
        }
        ++i;
    }
}
}   // namespace f4m_141f966e0

// @f4 0x141f96750
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f96750 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?calcMainSteeringAngle@hknpVehicleDefaultSteering@@UEAAXMPEBVhknpVehicleInstance@@AEBUFilteredDriverInputOutput@hknpVehicleDriverInput@@AEAUSteeringAnglesOutput@hknpVehicleSteering@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Extensions/Vehicle/Steering/Default/hknpVehicleDefaultSteering.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hkBlockStream;
template<class T0> struct hkSignal1;
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0, class T1> struct hkSignal2;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0> struct hkBitFieldStorage;
template<class T0> class hkBitFieldBase;
struct _LIST_ENTRY;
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
class hknpVehicleDefaultSteering;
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
class hknpVehicleSteering : public hkReferencedObject
{
public:
	struct SteeringAnglesOutput;
	struct SteeringAnglesOutput
	{
		float m_mainSteeringAngle;
		float m_mainSteeringAngleAssumingNoReduction;
		hkInplaceArray<float,32,hkContainerHeapAllocator> m_wheelsSteeringAngle;
	};
};
class hknpVehicleDefaultSteering : public hknpVehicleSteering
{
public:
	virtual void calcMainSteeringAngle(float deltaTime, hknpVehicleInstance const * vehicle, hknpVehicleDriverInput::FilteredDriverInputOutput const & filteredInfoOutput, hknpVehicleSteering::SteeringAnglesOutput & steeringOutput);
	float m_maxSteeringAngle;
	float m_maxSpeedFullSteeringAngle;
	hkArray<hkBool,hkContainerHeapAllocator> m_doesWheelSteer;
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
template<> struct hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >
{
	hkArray<unsigned int,hkContainerHeapAllocator> m_words;
	int m_numBits;
};
template<> class hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
	hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_storage;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
};
namespace hkBlockStreamBase {
	class Stream
	{
	public:
		hkBlockStreamAllocator* m_allocator;
		int m_numTotalElements;
		hkBlockStreamBase::Stream* m_blockStreamPpu;
		hkBool m_partiallyFreed;
		hkBool m_zeroNewBlocks;
		hkBool m_isLocked;
		hkBool m_spuWronglySentConsumedBlockStreamBack;
		hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;
	};
}
template<> class hkBlockStream<char> : public hkBlockStreamBase::Stream
{
public:
};
class hkIntSpaceUtil
{
public:
	hkVector4f m_bitOffsetLow;
	hkVector4f m_bitOffsetHigh;
	hkVector4f m_bitScale;
	hkVector4f m_bitScaleInv;
	hkAabb m_aabb;
};
class hknpBodyManager
{
public:
	struct PropertyBuffer;
	struct ScheduledBodyChange;
	hknpWorld* m_world;
	hknpMotionManager* m_motionManager;
	hkArray<hknpBody,hkContainerHeapAllocator> m_bodies;
	hkBool m_bodyBufferIsUserOwned;
	hknpBodyId m_firstFreeBodyId;
	hkArray<hkAabb16,hkContainerHeapAllocator> m_previousAabbs;
	hkArray<hkStringPtr,hkContainerHeapAllocator> m_bodyNames;
	hkMap<unsigned short,hknpBodyManager::PropertyBuffer *,hkMapOperations<unsigned short>,hkContainerHeapAllocator> m_propertyMap;
	unsigned int m_numAllocatedBodies;
	unsigned int m_numMarkedBodies;
	unsigned int m_peakBodyIndex;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_activeBodyIds;
	hkArray<unsigned char,hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
	hkArray<hknpBodyManager::ScheduledBodyChange,hkContainerHeapAllocator> m_scheduledBodyChanges;
	hkArray<unsigned int,hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsActive;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};
class hknpConstraintManager
{
public:
	hknpWorld* m_world;
	hknpConstraint* m_constraintBuffer;
	unsigned int m_capacity;
	hkBool m_constraintBufferIsUserOwned;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstDestroyedConstraintId;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstFreeConstraintId;
	unsigned int m_numAllocatedConstraints;
	unsigned int m_numDestroyedConstraints;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_peakConstraintId;
};
struct hknpContactSolverType
{
	enum Enum {};
};
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
	hknpMotionId() {}
	explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
	hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
};
class hknpMotionManager
{
public:
	struct CellData;
	hknpBodyManager* m_bodyManager;
	hkArray<hknpMotion,hkContainerHeapAllocator> m_motions;
	hkBool m_motionBufferIsUserOwned;
	hknpMotionId m_firstFreeMotionId;
	hknpMotionId m_firstMarkedMotionId;
	unsigned int m_numAllocatedMotions;
	unsigned int m_numMarkedMotions;
	unsigned int m_peakMotionIndex;
	hkArray<hknpMotionManager::CellData,hkContainerHeapAllocator> m_activeMotionGrid;
	hkBool m_isLocked;
};
class hknpShapeManager
{
public:
	struct MutableShapeInfo;
	hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_mutableShapeInfos;
	hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_freeMutableShapeInfos;
	hkBool m_isAnyShapeMutated;
};
struct hknpSolverInfo
{
	float m_tau;
	float m_frictionTau;
	hkSimdFloat32 m_damping;
	hkSimdFloat32 m_deltaTime;
	hkSimdFloat32 m_invDeltaTime;
	hkSimdFloat32 m_subStepDeltaTime;
	hkSimdFloat32 m_subStepInvDeltaTime;
	hkSimdFloat32 m_distanceToLinearTim;
	hkSimdFloat32 m_linearTimToDistance;
	hkSimdFloat32 m_collisionTolerance;
	hkSimdFloat32 m_unitScale;
	hkSimdFloat32 m_collisionAccuracy;
	float m_maxApproachSpeedForHighQualitySolver;
	int m_numSteps;
	float m_invNumSteps;
	int m_numMicroSteps;
	float m_invNumMicroSteps;
	float m_nominalGravityLength;
	float m_expectedDeltaTime;
	unsigned int m_stepSolveCount;
	hkVector4f m_globalAccelerationPerSubStep;
	hkVector4f m_globalAccelerationPerStep;
	hkVector4f m_integrateVelocityFactor;
	hkVector4f m_invIntegrateVelocityFactor;
	hkSimdFloat32 m_rhsFactor;
	hkSimdFloat32 m_frictionRhsFactor;
	float m_dampDivTau;
	float m_tauDivDamp;
	float m_dampDivFrictionTau;
	float m_frictionTauDivDamp;
};
struct _RTL_CRITICAL_SECTION
{
	_RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};
class hkCriticalSection
{
public:
	_RTL_CRITICAL_SECTION m_section;
};
class hknpThreadSafetyCheck
{
public:
	struct State;
	struct State
	{
		unsigned int m_numReaders : 5;
		unsigned int m_numWriters : 3;
		unsigned int m_writerThreadId : 24;
	};
	void acquireReadAccess();
	void releaseReadAccess();
	hknpThreadSafetyCheck::State m_state;
	hkCriticalSection m_criticalSection;
	hkBool m_enabled;
};
struct hknpWorldCinfo
{
	enum LeavingBroadPhaseBehavior {};
	enum SimulationType {};
	int m_bodyBufferCapacity;
	hknpBody* m_userBodyBuffer;
	int m_motionBufferCapacity;
	hknpMotion* m_userMotionBuffer;
	int m_constraintBufferCapacity;
	hknpConstraint* m_userConstraintBuffer;
	hkBlockStreamAllocator* m_persistentStreamAllocator;
	hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
	hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
	hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
	hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;
	int m_numSplitterCells;
	hkVector4f m_gravity;
	hkBool m_enableContactCaching;
	hkBool m_mergeEventsBeforeDispatch;
	hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;
	hkAabb m_broadPhaseAabb;
	hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;
	hkRefPtr<hknpCollisionFilter> m_collisionFilter;
	hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
	float m_collisionTolerance;
	float m_relativeCollisionAccuracy;
	hkBool m_enableWeldingForDefaultObjects;
	hkBool m_enableWeldingForCriticalObjects;
	float m_solverTau;
	float m_solverDamp;
	int m_solverIterations;
	int m_solverMicrosteps;
	float m_defaultSolverTimestep;
	float m_maxApproachSpeedForHighQualitySolver;
	hkBool m_enableDeactivation;
	hkBool m_deleteCachesOnDeactivation;
	int m_largeIslandSize;
	hkBool m_enableSolverDynamicScheduling;
	hknpContactSolverType::Enum m_contactSolverType;
	float m_unitScale;
	hkBool m_applyUnitScaleToStaticConstants;
};
template<> class hkPtrAndInt<hkSlot,unsigned int,3>
{
public:
	unsigned __int64 m_ptrAndInt;
};
struct hkSlot
{
	virtual ~hkSlot();
	hkPtrAndInt<hkSlot,unsigned int,3> m_next;
	void* m_object;
};
struct hkSignal
{
	hkPtrAndInt<hkSlot,unsigned int,3> m_slots;
};
template<> struct hkSignal1<hknpWorld *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hkVector4f const &> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpBodyManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpConstraint *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpConstraintManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpMotionId> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpMotionManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpSolverData *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpStepInput const &> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,bool> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId> : public hkSignal
{
};
struct hknpWorldSignals
{
	struct BodyAddedSignal;
	struct BodyAttachToCompoundSignal;
	struct BodyBufferChangedSignal;
	struct BodyBufferFullSignal;
	struct BodyChangedSignal;
	struct BodyCreatedSignal;
	struct BodyDestroyedSignal;
	struct BodyDetachToCompoundSignal;
	struct BodyRemovedSignal;
	struct BodyShapeSetSignal;
	struct BodySwitchStaticDynamicSignal;
	struct ConstraintBufferChangedSignal;
	struct ConstraintBufferFullSignal;
	struct ConstraintCreatedSignal;
	struct ConstraintDestroyedSignal;
	struct ConstraintDisabledSignal;
	struct ConstraintEnabledSignal;
	struct ImmediateConstraintAddedSignal;
	struct MotionBufferChangedSignal;
	struct MotionBufferFullSignal;
	struct MotionCreatedSignal;
	struct MotionDestroyedSignal;
	struct PostCollideSignal;
	struct PostSolveSignal;
	struct PreCollideSignal;
	struct PreSolveSignal;
	struct StaticBodyMovedSignal;
	struct WorldDestroyedSignal;
	struct WorldShiftedSignal;
	struct WorldDestroyedSignal : public hkSignal1<hknpWorld *>
	{
	};
	struct WorldShiftedSignal : public hkSignal2<hknpWorld *,hkVector4f const &>
	{
	};
	struct BodyBufferFullSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
	{
	};
	struct BodyBufferChangedSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
	{
	};
	struct BodyCreatedSignal : public hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId>
	{
	};
	struct BodyAddedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodyRemovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodyDestroyedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct MotionBufferFullSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
	{
	};
	struct MotionBufferChangedSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
	{
	};
	struct MotionCreatedSignal : public hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId>
	{
	};
	struct MotionDestroyedSignal : public hkSignal2<hknpWorld *,hknpMotionId>
	{
	};
	struct StaticBodyMovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodySwitchStaticDynamicSignal : public hkSignal3<hknpWorld *,hknpBodyId,bool>
	{
	};
	struct BodyAttachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId>
	{
	};
	struct BodyDetachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId>
	{
	};
	struct BodyShapeSetSignal : public hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &>
	{
	};
	struct BodyChangedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct ConstraintBufferFullSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
	{
	};
	struct ConstraintBufferChangedSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
	{
	};
	struct ConstraintCreatedSignal : public hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintDestroyedSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintEnabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintDisabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ImmediateConstraintAddedSignal : public hkSignal2<hknpWorld *,hknpConstraint *>
	{
	};
	struct PreCollideSignal : public hkSignal2<hknpWorld *,hknpStepInput const &>
	{
	};
	struct PostCollideSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
	{
	};
	struct PreSolveSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
	{
	};
	struct PostSolveSignal : public hkSignal1<hknpWorld *>
	{
	};
	hknpWorldSignals::WorldDestroyedSignal m_worldDestroyed;
	hknpWorldSignals::WorldShiftedSignal m_worldShifted;
	hknpWorldSignals::BodyBufferFullSignal m_bodyBufferFull;
	hknpWorldSignals::BodyBufferChangedSignal m_bodyBufferChanged;
	hknpWorldSignals::BodyCreatedSignal m_bodyCreated;
	hknpWorldSignals::BodyAddedSignal m_bodyAdded;
	hknpWorldSignals::BodyRemovedSignal m_bodyRemoved;
	hknpWorldSignals::BodyDestroyedSignal m_bodyDestroyed;
	hknpWorldSignals::MotionBufferFullSignal m_motionBufferFull;
	hknpWorldSignals::MotionBufferChangedSignal m_motionBufferChanged;
	hknpWorldSignals::MotionCreatedSignal m_motionCreated;
	hknpWorldSignals::MotionDestroyedSignal m_motionDestroyed;
	hknpWorldSignals::StaticBodyMovedSignal m_staticBodyMoved;
	hknpWorldSignals::BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;
	hknpWorldSignals::BodyAttachToCompoundSignal m_bodyAttached;
	hknpWorldSignals::BodyDetachToCompoundSignal m_bodyDetached;
	hknpWorldSignals::BodyShapeSetSignal m_bodyShapeChanged;
	hknpWorldSignals::BodyChangedSignal m_bodyChanged;
	hknpWorldSignals::ConstraintBufferFullSignal m_constraintBufferFull;
	hknpWorldSignals::ConstraintBufferChangedSignal m_constraintBufferChanged;
	hknpWorldSignals::ConstraintCreatedSignal m_constraintCreated;
	hknpWorldSignals::ConstraintDestroyedSignal m_constraintDestroyed;
	hknpWorldSignals::ConstraintEnabledSignal m_constraintEnabled;
	hknpWorldSignals::ConstraintDisabledSignal m_constraintDisabled;
	hknpWorldSignals::ImmediateConstraintAddedSignal m_immediateConstraintAdded;
	hknpWorldSignals::PreCollideSignal m_preCollide;
	hknpWorldSignals::PostCollideSignal m_postCollide;
	hknpWorldSignals::PreSolveSignal m_preSolve;
	hknpWorldSignals::PostSolveSignal m_postSolve;
};
class hknpWorld : public hkReferencedObject
{
public:
	enum SimulationStage {};
	hknpBodyManager m_bodyManager;
	hknpMotionManager m_motionManager;
	hknpConstraintManager m_constraintManager;
	hknpModifierManager* m_modifierManager;
	hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
	hkBlockStreamAllocator* m_stepLocalStreamAllocator;
	hknpSimulation* m_simulation;
	hknpSpaceSplitter* m_spaceSplitter;
	hknpBroadPhase* m_broadPhase;
	hkIntSpaceUtil m_intSpaceUtil;
	hkSimdFloat32 m_collisionTolerance;
	hknpCollisionCacheManager* m_collisionCacheManager;
	hknpCollisionDispatcher* m_collisionDispatcher;
	hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
	hkBool m_contactCachingEnabled;
	hkBlockStream<char> m_lastFrameContactData;
	hknpContactSolverType::Enum m_contactSolverType;
	hknpContactConstraintSolver* m_contactSolver;
	hknpConstraintAtomSolver* m_constraintAtomSolver;
	hknpSolverInfo m_solverInfo;
	hkBool m_enableSolverDynamicScheduling;
	hkArray<hknpSolverVelocity,hkContainerHeapAllocator> m_solverVelocities;
	hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator> m_solverSumVelocities;
	hkBool m_deactivationEnabled;
	hknpDeactivationManager* m_deactivationManager;
	hkBool m_deleteCachesOnDeactivation;
	hknpWorldSignals m_signals;
	hkPrimaryCommandDispatcher* m_commandDispatcher;
	hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
	unsigned __int64 m_userData;
	hkVector4f m_gravity;
	hkRefPtr<hkReferencedObject> m_defaultModifierSet;
	hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
	hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
	hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
	hkBitField m_dirtyMaterials;
	hkBitField m_dirtyQualities;
	hknpShapeManager m_shapeManager;
	hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
	hknpNullShapeTagCodec* m_nullShapeTagCodec;
	hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
	hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
	hkBool m_consistencyChecksEnabled;
	hknpPostCollideTask* m_postCollideTask;
	hknpPostSolveTask* m_postSolveTask;
	hkEnum<hknpWorld::SimulationStage,unsigned int> m_simulationStage;
	hknpSimulationContext* m_simulationContext;
	hknpActionManager* m_actionManager;
	hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;
	hkBool m_mergeEventsBeforeDispatch;
	hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;
	hknpThreadSafetyCheck m_threadSafetyCheck;
};
class hkpVehicleFrictionDescription : public hkReferencedObject
{
public:
	struct AxisDescription;
	struct AxisDescription
	{
		float m_frictionCircleYtab[16];
		float m_xStep;
		float m_xStart;
		float m_wheelSurfaceInertia;
		float m_wheelSurfaceInertiaInv;
		float m_wheelChassisMassRatio;
		float m_wheelRadius;
		float m_wheelRadiusInv;
		float m_wheelDownForceFactor;
		float m_wheelDownForceSumFactor;
	};
	float m_wheelDistance;
	float m_chassisMassInv;
	hkpVehicleFrictionDescription::AxisDescription m_axleDescr[2];
};
class hknpVehicleData : public hkReferencedObject
{
public:
	struct WheelComponentParams;
	hkVector4f m_gravity;
	char m_numWheels;
	hkRotationf m_chassisOrientation;
	float m_torqueRollFactor;
	float m_torquePitchFactor;
	float m_torqueYawFactor;
	float m_extraTorqueFactor;
	float m_maxVelocityForPositionalFriction;
	float m_chassisUnitInertiaYaw;
	float m_chassisUnitInertiaRoll;
	float m_chassisUnitInertiaPitch;
	float m_frictionEqualizer;
	float m_normalClippingAngleCos;
	float m_maxFrictionSolverMassRatio;
	hkArray<hknpVehicleData::WheelComponentParams,hkContainerHeapAllocator> m_wheelParams;
	hkArray<signed char,hkContainerHeapAllocator> m_numWheelsPerAxle;
	hkpVehicleFrictionDescription m_frictionDescription;
	hkVector4f m_chassisFrictionInertiaInvDiag;
	hkBool m_alreadyInitialised;
};
class hknpBody
{
public:
    hkTransformf m_transform;
    char m_pad0[0x28];
    hknpMotionId m_motionId;
    char m_pad1[0x20];
};
class hknpMotion
{
public:
    char m_pad0[0x40];
    hkVector4f m_linearVelocity;
    char m_pad1[0x30];
};
struct hkl_ReadCheck
{
    hknpThreadSafetyCheck* m_check;
    hkl_ReadCheck(const hknpWorld* world) : m_check(const_cast<hknpThreadSafetyCheck*>(&world->m_threadSafetyCheck)) { m_check->acquireReadAccess(); }
    ~hkl_ReadCheck() { m_check->releaseReadAccess(); }
};
inline const hknpBody& hkl_getBody(const hknpWorld& world, hknpBodyId id)
{
    hkl_ReadCheck check(&world);
    return world.m_bodyManager.m_bodies[(int)id.value()];
}
inline const hknpMotion& hkl_getMotion(const hknpWorld& world, hknpMotionId id)
{
    hkl_ReadCheck check(&world);
    return world.m_motionManager.m_motions[(int)id.value()];
}
void hknpVehicleDefaultSteering::calcMainSteeringAngle(float deltaTime, hknpVehicleInstance const * vehicle, hknpVehicleDriverInput::FilteredDriverInputOutput const & filteredInfoOutput, hknpVehicleSteering::SteeringAnglesOutput & steeringOutput)
{
    steeringOutput.m_mainSteeringAngle = filteredInfoOutput.m_steeringWheelInput * m_maxSteeringAngle;
    steeringOutput.m_mainSteeringAngleAssumingNoReduction = steeringOutput.m_mainSteeringAngle;
    const hknpBody& chassis = hkl_getBody(*vehicle->m_world, vehicle->m_bodyId);
    hkVector4f forward_ws;
    forward_ws.setRotatedDir(chassis.m_transform.getRotation(), vehicle->m_data->m_chassisOrientation.getColumn<1>());
    const hknpBody& body = hkl_getBody(*vehicle->m_world, vehicle->m_bodyId);
    const hknpMotion& motion = hkl_getMotion(*vehicle->m_world, body.m_motionId);
    hkSimdFloat32 speed = motion.m_linearVelocity.dot<3>(forward_ws);
    hkSimdFloat32 maxSpeed; maxSpeed.load<1>(&m_maxSpeedFullSteeringAngle);
    if (speed.isGreater(maxSpeed))
    {
        hkSimdFloat32 ratio = maxSpeed / speed;
        steeringOutput.m_mainSteeringAngle *= (ratio * ratio).getReal();
    }
}
}   // namespace f4m_141f96750
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f968d0
namespace f4m_141f968d0 {
// src: PC_PDB_2019 (hknpThreadSafetyCheck: read access is taken around every body and motion lookup)
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpBodyIdBaseDiscriminant;
struct hknpMotionIdBaseDiscriminant;

// The handles of a physics body and of a motion (0x7FFFFFFF is the invalid id).
struct hknpBodyId : public hkHandle<hkUint32, 0x7FFFFFFF, hknpBodyIdBaseDiscriminant>
{
};
struct hknpMotionId : public hkHandle<hkUint32, 0x7FFFFFFF, hknpMotionIdBaseDiscriminant>
{
};

// One physics body (0x90 bytes); only the members used here.
struct hknpBody
{

    hkTransformf     m_transform;   // 0x00
    unsigned char    unk40[0x28];
    hknpMotionId     m_motionId;    // 0x68
    unsigned char    unk6c[0x24];
};

// The motion of a body (0x80 bytes); only the members used here.
class hknpMotion
{
public:
    // The inverse mass is the fourth of the packed inverse inertia values.
    const hkSimdFloat32 getInverseMass() const
    {
        hkVector4f invInertia;
        invInertia.load<4>(m_inverseInertia);
        return invInertia.getComponent<3>();
    }

    hkVector4f       m_centerOfMass;      // 0x00
    hkQuaternionf    m_orientation;       // 0x10
    hkHalf           m_inverseInertia[4]; // 0x20
    unsigned char    unk28[0x18];
    hkVector4f       m_linearVelocity;    // 0x40
    hkVector4f       m_angularVelocity;   // 0x50
    hkVector4f       m_previousStepLinearVelocity;    // 0x60
    hkVector4f       m_previousStepAngularVelocity;   // 0x70
};

// Holds read access to a physics world for its scope (the same scope class as the verified BGSWaterUpdateI::Add
// 0x1407d7f90; with acquire/release written by hand the world pointer lands in rdi instead of the game's rsi).
class hknpReadAccessScope
{
public:
    explicit hknpReadAccessScope(hknpThreadSafetyCheck& arCheck) : rCheck(arCheck) { rCheck.acquireReadAccess(); }
    ~hknpReadAccessScope() { rCheck.releaseReadAccess(); }

private:
    hknpThreadSafetyCheck& rCheck;
};

// The physics world (layout from the 2019 PC symbols; only the members used here).
class hknpWorld
{
public:
    const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpReadAccessScope readAccess(m_threadSafetyCheck);
        return m_bodies[bodyId.value()];
    }
    const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        hknpReadAccessScope readAccess(m_threadSafetyCheck);
        return m_motions[motionId.value()];
    }

    unsigned char                  unk000[0x20];
    hkArray<hknpBody>              m_bodies;              // 0x20
    unsigned char                  unk030[0xb0];
    hkArray<hknpMotion>            m_motions;             // 0xe0
    unsigned char                  unk0f0[0x5a0];
    mutable hknpThreadSafetyCheck  m_threadSafetyCheck;   // 0x690
};

// src: PC_PDB_2019 hknpVehicleData (only the wheel count is used here)
class hknpVehicleData
{
public:
    unsigned char    unk00[0x20];
    hkInt8           m_numWheels;            // 0x20
};

// src: PC_PDB_2019 hknpVehicleInstance (0x120; its action base holds the chassis body id at 0x18)
class hknpVehicleInstance : public hkReferencedObject
{
public:
    hkUlong          m_userData;             // 0x10 (hknpAction)
    hknpBodyId       m_body;                 // 0x18
    hknpWorld*       m_world;                // 0x20
    hknpVehicleData* m_data;                 // 0x28
};

struct hkContactPoint
{
    hkVector4f m_position;
    hkVector4f m_separatingNormal;
};

struct hknpVehicleWheelCollide
{
    struct CollisionDetectionWheelOutput
    {
        hkContactPoint m_contactPoint;          // 0x00
        hkReal m_contactFriction;               // 0x20
        hknpBodyId m_contactBodyId;             // 0x24
        hkUint32 m_contactShapeKey;             // 0x28
        hkReal m_currentSuspensionLength;       // 0x2c
        hkReal m_suspensionClosingSpeed;        // 0x30
        hkReal m_suspensionScalingFactor;       // 0x34
    };
};

class hknpVehicleSuspension : public hkReferencedObject
{
public:
    struct SuspensionWheelParameters
    {
        hkVector4f m_hardpointChassisSpace;
        hkVector4f m_directionChassisSpace;
        hkReal m_length;
    };

    virtual void calcSuspension(const hkReal deltaTime, const hknpVehicleInstance* vehicle,
        const hknpVehicleWheelCollide::CollisionDetectionWheelOutput* cdInfo, hkReal* suspensionForceOut) = 0;

    hkArray<SuspensionWheelParameters> m_wheelParams;
};

class hknpVehicleDefaultSuspension : public hknpVehicleSuspension
{
public:
    struct WheelSpringSuspensionParameters
    {
        hkReal m_strength;
        hkReal m_dampingCompression;
        hkReal m_dampingRelaxation;
    };

    virtual void calcSuspension(const hkReal deltaTime, const hknpVehicleInstance* vehicle,
        const hknpVehicleWheelCollide::CollisionDetectionWheelOutput* cdInfo, hkReal* suspensionForceOut);

    hkArray<WheelSpringSuspensionParameters> m_wheelSpringParams;
};

// src: PC_PDB_2019 0x141f968d0
void hknpVehicleDefaultSuspension::calcSuspension(const hkReal deltaTime, const hknpVehicleInstance* vehicle,
    const hknpVehicleWheelCollide::CollisionDetectionWheelOutput* cdInfo, hkReal* suspensionForceOut)
{
    // Q14: the body of hknpVehicleInstance::getChassisMotion written out, as in the verified sibling 0x141f957f0
    const hknpBody& chassis = vehicle->m_world->getBody(vehicle->m_body);
    const hknpMotion& motion = vehicle->m_world->getMotion(chassis.m_motionId);
    hkSimdFloat32 mass;
    mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(motion.getInverseMass());
    const hkReal chassisMass = mass.getReal();

    for (int w = 0; w < vehicle->m_data->m_numWheels; w++)
    {
        if (cdInfo[w].m_contactBodyId.isValid())
        {
            const hkReal lengthDiff = m_wheelParams[w].m_length - cdInfo[w].m_currentSuspensionLength;
            const hkReal springForce =
                lengthDiff * m_wheelSpringParams[w].m_strength * cdInfo[w].m_suspensionScalingFactor;

            const hkReal closingSpeed = cdInfo[w].m_suspensionClosingSpeed;
            const hkReal dampingCoefficient = !(closingSpeed >= 0.0f) ? m_wheelSpringParams[w].m_dampingCompression
                                                                    : m_wheelSpringParams[w].m_dampingRelaxation;
            const hkReal dampingForce = dampingCoefficient * closingSpeed;

            suspensionForceOut[w] = (springForce - dampingForce) * chassisMass;
        }
        else
        {
            suspensionForceOut[w] = 0.0f;
        }
    }
}
}   // namespace f4m_141f968d0

// @f4 0x141f96aa0
namespace f4m_141f96aa0 {
class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) : m_bool(b ? 1 : 0) {}
    char m_bool;
};

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hknpVehicleInstance;

class hknpVehicleTransmission
{
public:
    struct TransmissionOutput
    {
        float m_transmissionRPM;                // 0x00
        float m_mainTransmittedTorque;          // 0x04
        float* m_wheelsTransmittedTorque;       // 0x08
        char m_numWheelsTramsmittedTorque;      // 0x10
        hkBool m_isReversing;                   // 0x11
        char m_currentGear;                     // 0x12
        hkBool m_delayed;                       // 0x13
        float m_clutchDelayCountdown;           // 0x14
    };

    virtual ~hknpVehicleTransmission();
    unsigned short m_memSizeAndFlags;
    short m_referenceCount;
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void calcTransmission(float deltaTime, const hknpVehicleInstance* vehicle, TransmissionOutput& transmissionOut) = 0;
    virtual float calcMainTransmittedTorque(const hknpVehicleInstance* vehicle, TransmissionOutput& transmissionOut);   // 5
    virtual float calcTransmissionRPM(const hknpVehicleInstance* vehicle, TransmissionOutput& transmissionOut);         // 6
    virtual hkBool isReversing();                                                                                       // 7
    virtual void calcFinal(float deltaTime, const hknpVehicleInstance* vehicle, TransmissionOutput& transmissionOut);   // 8
};

class hknpVehicleDefaultTransmission : public hknpVehicleTransmission
{
public:
    virtual void calcTransmission(float deltaTime, const hknpVehicleInstance* vehicle, TransmissionOutput& transmissionOut);

    float m_downshiftRPM;                       // 0x10
    float m_upshiftRPM;
    float m_primaryTransmissionRatio;
    float m_clutchDelayTime;
    float m_reverseGearRatio;                   // 0x20
    char pad24[4];
    hkArray<float> m_gearsRatio;                // 0x28
    hkArray<float> m_wheelsTorqueRatio;         // 0x38
};

// src: PC_PDB_2019 0x141f96aa0
void hknpVehicleDefaultTransmission::calcTransmission(float deltaTime, const hknpVehicleInstance* vehicle, TransmissionOutput& transmissionOut)
{
    transmissionOut.m_isReversing = isReversing();
    transmissionOut.m_mainTransmittedTorque = calcMainTransmittedTorque(vehicle, transmissionOut);
    transmissionOut.m_transmissionRPM = calcTransmissionRPM(vehicle, transmissionOut);
    for (int i = 0; i < m_wheelsTorqueRatio.m_size; ++i)
        transmissionOut.m_wheelsTransmittedTorque[i] = m_wheelsTorqueRatio.m_data[i] * transmissionOut.m_mainTransmittedTorque;
    calcFinal(deltaTime, vehicle, transmissionOut);
}
}   // namespace f4m_141f96aa0

// @f4 0x141f96b70
namespace f4m_141f96b70 {
class hknpVehicleDefaultTransmission
{
public:
    static float calculatePrimaryTransmissionRatio(float, float, float, float);
};

// src: PC_PDB_2019 0x141f96b70 (function name)
// src: PDB 1.10.155 (parameter names)
float hknpVehicleDefaultTransmission::calculatePrimaryTransmissionRatio(float vehicleTopSpeedMPH, float wheelRadius, float maxEngineRpm, float topGearRatio)
{
    return maxEngineRpm / (vehicleTopSpeedMPH * 1.609f * 0.2777778f / wheelRadius * 60.0f * 0.15915494f) / topGearRatio;
}
}   // namespace f4m_141f96b70

// @f4 0x141f96bb0
namespace f4m_141f96bb0 {
// src: PC_PDB_2019 0x141f96bb0

class hknpVehicleDefaultTransmission
{
public:
    static float calculatePrimaryTransmissionRatio(
        float vehicleTopSpeed, float wheelRadius, float maxEngineRpm, float topGearRatio);

    // Vehicle top speed arrives in km/h; the ratio itself is computed from mph.
    static float calculatePrimaryTransmissionRatioKPH(
        float vehicleTopSpeedKPH, float wheelRadius, float maxEngineRpm, float topGearRatio);
};

float hknpVehicleDefaultTransmission::calculatePrimaryTransmissionRatioKPH(
    float vehicleTopSpeedKPH, float wheelRadius, float maxEngineRpm, float topGearRatio)
{
    return calculatePrimaryTransmissionRatio(
        vehicleTopSpeedKPH * 0.621f, wheelRadius, maxEngineRpm, topGearRatio);
}
}   // namespace f4m_141f96bb0

// @f4 0x141f96bd0
namespace f4m_141f96bd0 {
struct FlagHolder_141f96bd0
{
    uint8_t unk00[0x13];     
    uint8_t flag;            
};

struct ScaleSource_141f96bd0
{
    uint8_t unk00[0xf8];     
    float scale;             
};

struct ScaledObject_141f96bd0
{
    void** vtable;           
};

float FUN_141f96bd0(ScaledObject_141f96bd0* object, ScaleSource_141f96bd0* source, FlagHolder_141f96bd0* holder)
{
    if (holder->flag)
        return 0.0f;

    float scale = source->scale;
    typedef float (*GetBaseScaleFn_141f96bd0)(ScaledObject_141f96bd0*);
    float baseScale = ((GetBaseScaleFn_141f96bd0)object->vtable[0x48 / sizeof(void*)])(object);
    return baseScale * scale;
}
}   // namespace f4m_141f96bd0

// @f4 0x141f96e20
namespace f4m_141f96e20 {
struct FlagHolder_141f96e20 {
    uint8_t unk00[0xf4];
    uint8_t flag;              
};

struct SignedHolder_141f96e20 {
    uint8_t unk00[0x12];
    int8_t value;              
};

uint8_t* FUN_141f96e20(uint8_t* unused, uint8_t* out, FlagHolder_141f96e20* holder, SignedHolder_141f96e20* signedHolder)
{
    if (holder->flag == 0) {
        *out = 0;
        return out;
    }

    if (signedHolder->value > 0) {
        *out = 0;
        return out;
    }

    *out = 1;
    return out;
}
}   // namespace f4m_141f96e20

// @f4 0x141f96e50
namespace f4m_141f96e50 {
// src: PC_PDB_2019 0x141f96e50

struct hkArrayFloat
{
	void* m_data;
	int m_size;
	int m_capacity;
};

class hknpVehicleTransmission
{
	char m_reserved[16];
public:
	struct TransmissionOutput
	{
		float m_transmissionRPM;
		float m_mainTransmittedTorque;
		float* m_wheelsTransmittedTorque;
		char m_numWheelsTramsmittedTorque;
		char m_isReversing;
		char m_currentGear;
		char m_delayed;
		float m_clutchDelayCountdown;
	};
};

class hknpVehicleInstance;

class hknpVehicleDefaultTransmission : public hknpVehicleTransmission
{
public:
	float m_downshiftRPM;
	float m_upshiftRPM;
	float m_primaryTransmissionRatio;
	float m_clutchDelayTime;
	float m_reverseGearRatio;
	char m_pad0[4];
	hkArrayFloat m_gearsRatio;
	hkArrayFloat m_wheelsTorqueRatio;

	void updateCurrentGear(float deltaTime, hknpVehicleInstance const* vehicle,
	                       hknpVehicleTransmission::TransmissionOutput& transmissionOut);
};

void hknpVehicleDefaultTransmission::updateCurrentGear(float deltaTime, hknpVehicleInstance const* vehicle,
                                                       hknpVehicleTransmission::TransmissionOutput& transmissionOut)
{
	transmissionOut.m_clutchDelayCountdown -= deltaTime;
	if (transmissionOut.m_delayed && !(transmissionOut.m_clutchDelayCountdown > 0.0f))
		transmissionOut.m_delayed = false;

	if (transmissionOut.m_isReversing)
		return;

	float rpm = transmissionOut.m_transmissionRPM;
	if (!(rpm >= m_downshiftRPM) && transmissionOut.m_currentGear > 0)
	{
		--transmissionOut.m_currentGear;
		transmissionOut.m_clutchDelayCountdown = m_clutchDelayTime;
		transmissionOut.m_delayed = true;
	}

	if (rpm > m_upshiftRPM && transmissionOut.m_currentGear + 1 < m_gearsRatio.m_size)
	{
		++transmissionOut.m_currentGear;
		transmissionOut.m_clutchDelayCountdown = m_clutchDelayTime;
		transmissionOut.m_delayed = true;
	}
}
}   // namespace f4m_141f96e50

// @f4 0x141f96ed0
namespace f4m_141f96ed0 {
struct Param_141f96ed0
{
    uint8_t unk00[0x11];
    uint8_t flag;                
    int8_t index;                
};

struct Data_141f96ed0
{
    uint8_t unk00[0x18];
    float scale;                 
    uint8_t unk1c[0x20 - 0x1c];
    float value;                 
    uint8_t unk24[0x28 - 0x24];
    float* table;                
};

extern uint32_t DAT_142c49190;

float FUN_141f96ed0(Data_141f96ed0* data, void* unused, Param_141f96ed0* param)
{
    if (param->flag != 0)
    {
        float v = data->value;
        v = -v;
        return v * data->scale;
    }

    int index = param->index;
    return data->table[index] * data->scale;
}
}   // namespace f4m_141f96ed0

// @f4 0x141f96f00
namespace f4m_141f96f00 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142e948e0[];

Object* FUN_141f96f00(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e948e0;
    return apArg1;
}
}   // namespace f4m_141f96f00

// @f4 0x141f96f20
namespace f4m_141f96f20 {
// src: PC_PDB_2019 0x141f96f20 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hknpVehicleVelocityDamper
{
public:
    hknpVehicleVelocityDamper() : unk08((uint32_t)0xffff0001) {}
    virtual ~hknpVehicleVelocityDamper();

    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

class hknpVehicleDefaultVelocityDamper : public hknpVehicleVelocityDamper
{
public:
    hknpVehicleDefaultVelocityDamper();

    float m_normalSpinDamping;   // 10
    float m_collisionSpinDamping;   // 14
    float m_collisionThreshold;   // 18
};

hknpVehicleDefaultVelocityDamper::hknpVehicleDefaultVelocityDamper()
    : m_normalSpinDamping(0.0f), m_collisionSpinDamping(0.0f), m_collisionThreshold(1.0f)
{
}
}   // namespace f4m_141f96f20

// @f4 0x141f96f50
namespace f4m_141f96f50 {
// Empty stub: returns immediately without touching any state.
void FUN_141f96f50() {
}
}   // namespace f4m_141f96f50

// @f4 0x141f96f60
namespace f4m_141f96f60 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142e94a78[];

Object* FUN_141f96f60(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e94a78;
    return apArg1;
}
}   // namespace f4m_141f96f60

// @f4 0x141f96f80
namespace f4m_141f96f80 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 FUN_141f96f80(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_141f96f80

// @f4 0x141f96fa0
namespace f4m_141f96fa0 {
extern __m128 DAT_142db9ea0;
extern __m128 DAT_142db9eb0;

__m128 FUN_141f96fa0(const __m128& r)
{
    __m128 e = _mm_rsqrt_ps(r);
    __m128 he = _mm_mul_ps(r, e);
    he = _mm_mul_ps(he, e);
    __m128 ree = _mm_sub_ps(DAT_142db9ea0, he);
    __m128 scaledE = _mm_mul_ps(DAT_142db9eb0, e);
    return _mm_mul_ps(ree, scaledE);
}
}   // namespace f4m_141f96fa0

// @f4 0x141f96fd0
namespace f4m_141f96fd0 {
// src: REASONED: clears the sign bit of each of the four 32-bit lanes of a vector.

__m128 FUN_141f96fd0(const __m128& v)
{
    const __m128i shifted = _mm_slli_epi32(_mm_castps_si128(v), 1);
    return _mm_castsi128_ps(_mm_srli_epi32(shifted, 1));
}
}   // namespace f4m_141f96fd0

// @f4 0x141f96ff0
namespace f4m_141f96ff0 {
// src: PC_PDB_2019 0x141f96ff0 (declaration types; members are read and written at byte offsets)

extern __m128 DAT_142c68f30;
extern __m128 DAT_143828470;
extern __m128 DAT_143828630;
extern __m128 DAT_143828650;

void FUN_141f96ff0(uint8_t* self)
{
    __m128 t0;
    __m128 t1;
    t0 = DAT_143828630;
    *(__m128*)(self) = DAT_143828470;
    *(__m128*)(self + 0x10) = t0;
    ((uint64_t*)(self + 0x1c))[0] = (uint64_t)0x3f800000;
    ((uint32_t*)(self + 0x24))[0] = 0x7fffffff;
    *(uint32_t*)(self + 0x28) = 0xffffffffu;
    *(uint32_t*)(self + 0x50) = 0;
    *(__m128*)(self + 0x30) = _mm_setzero_ps();
    *(__m128*)(self + 0x40) = _mm_setzero_ps();
    *(__m128*)(self + 0x60) = _mm_setzero_ps();
    *(__m128*)(self + 0x80) = _mm_setzero_ps();
    *(__m128*)(self + 0x70) = DAT_142c68f30;
    t1 = DAT_143828650;
    *(uint64_t*)(self + 0xa0) = (uint64_t)0;
    *(uint64_t*)(self + 0xa8) = (uint64_t)0;
    *(uint64_t*)(self + 0xb0) = (uint64_t)0;
    *(uint32_t*)(self + 0xb8) = 0;
    *(__m128*)(self + 0x90) = t1;
}
}   // namespace f4m_141f96ff0
