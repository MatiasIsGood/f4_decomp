// src/f4staging/f4blk_141a70000_2_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141a72020
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141a72020 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?checkSupport@hknpCharacterRigidBody@@UEBAXAEBVhkStepInfo@@AEAUhknpCharacterSurfaceInfo@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Extensions/CharacterControl/RigidBody/hknpCharacterRigidBody.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> struct hkBitFieldStorage;
template<class T0> class hkBitFieldBase;
template<class T0> class hkBlockStream;
template<class T0> struct hkSignal1;
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0, class T1> struct hkSignal2;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0> class hknpGrid;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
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
	class LinkedRange;
}
namespace hkBlockStreamBase {
	class Range;
}
namespace hkBlockStreamBase {
	class Stream;
}
namespace hkBlockStreamBase {
	class Writer;
}
class hkBlockStreamCommandWriter;
class hkCommand;
class hkContactPoint;
class hkCriticalSection;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
class hkIntSpaceUtil;
class hkLocalFrame;
class hkPrimaryCommandDispatcher;
class hkRefCountedProperties;
class hkSecondaryCommandDispatcher;
struct hkSignal;
struct hkSignal0;
struct hkSlot;
class hkStepInfo;
class hkTask;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
namespace hkcdGsk {
	struct Cache;
}
class hkcdVertex;
struct hknpAabbQuery;
class hknpAction;
class hknpActionManager;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
class hknpBodyQuality;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhase;
class hknpBroadPhaseConfig;
struct hknpCdBody;
class hknpCharacterRigidBody;
class hknpCharacterRigidBodyListener;
struct hknpCharacterSurfaceInfo;
struct hknpClosestPointsQuery;
struct hknpCollisionCache;
class hknpCollisionCacheManager;
class hknpCollisionCacheRange;
class hknpCollisionCacheStream;
struct hknpCollisionCacheType;
class hknpCollisionDetector;
struct hknpCollisionDispatchType;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
struct hknpCollisionFlags;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
class hknpCommandGrid;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
struct hknpConstraintIdDiscriminant;
class hknpConstraintManager;
class hknpConstraintSolver;
class hknpContactConstraintSolver;
struct hknpContactSolverType;
class hknpCsAtomJacGrid;
class hknpCsAtomJacRange;
class hknpCsContactJacGrid;
struct hknpCsContactJacInjector;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
class hknpDeactivatedIsland;
class hknpDeactivationManager;
struct hknpDeactivationState;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
struct hknpEvent;
class hknpEventDispatcher;
struct hknpCharacterSurfaceInfo
{
	enum SupportedState {};
	hkBool m_isSurfaceDynamic;
	hkEnum<hknpCharacterSurfaceInfo::SupportedState,unsigned char> m_supportedState;
	float m_surfaceDistanceExcess;
	hkVector4f m_surfaceNormal;
	hkVector4f m_surfaceVelocity;
};
struct hknpEventHandlerInput;
struct hknpIdxRange;
struct hknpImmediateConstraintIdDiscriminant;
class hknpInplaceTriangleShape;
class hknpInternalCommandProcessor;
struct hknpIslandIdDiscriminant;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
class hknpModifier;
class hknpModifierManager;
class hknpMotion;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpMotionProperties;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
struct hknpPointQuery;
class hknpPostCollideTask;
class hknpPostSolveTask;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
class hknpShape;
struct hknpShapeCastQuery;
struct hknpShapeCollector;
struct hknpShapeKeyMask;
class hknpShapeManager;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
class hknpShapeTagCodec;
struct hknpShapeType;
class hknpSimulation;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSolverData;
struct hknpSolverIdDiscriminant;
struct hknpSolverInfo;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpSpaceSplitterData;
struct hknpStepInput;
class hknpSurfaceVelocity;
class hknpThreadSafetyCheck;
class hknpTriangleShape;
class hknpWeldingModifier;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
struct hknpEventHandlerInput;
struct hknpEvent;
class hknpCharacterRigidBody : public hkReferencedObject
{
public:
	struct ContactPointInfo;
	enum ContactType {};
	// virtual slots 4-7 as recorded in PC_PDB_2019 (hknpCharacterRigidBody vtable)
	virtual void onCollisionDetected(const hknpEventHandlerInput& input, const hknpEvent& event);
	virtual void checkSupport(hkStepInfo const & stepInfo, hknpCharacterSurfaceInfo & ground) const;
	virtual hknpCharacterSurfaceInfo::SupportedState findSupportingContacts(const hkStepInfo& stepInfo, hkArray<int,hkContainerHeapAllocator>& contactIndices) const;
	virtual void getGround(const hkArray<int,hkContainerHeapAllocator>& contactIndices, hknpCharacterSurfaceInfo& ground) const;
	hknpBodyId m_bodyId;
	const hknpShape* m_shape;
	hknpWorld* m_world;
	hkRefPtr<hknpCharacterRigidBodyListener> m_listener;
	hkVector4f m_up;
	float m_maxSlopeCosine;
	float m_maxSpeedForSimplexSolver;
	float m_supportDistance;
	float m_hardSupportDistance;
	hkVector4f m_acceleration;
	float m_maxForce;
	hkArray<hknpCharacterRigidBody::ContactPointInfo,hkContainerHeapAllocator> m_manifold;
};
struct hknpBodyIdBaseDiscriminant
{
};
struct hknpCollisionDispatchType
{
	enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
	struct BuildSurfaceGeometryConfig;
	struct GetShapeKeysConfig;
	struct MassConfig;
	struct SdfContactPoint;
	struct SdfQuery;
	enum FlagsEnum {};
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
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
	enum ScheduledBodyFlagsEnum {};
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
struct hkAabb16
{
	unsigned short m_min[3];
	unsigned short m_key;
	unsigned short m_max[3];
	unsigned short m_key1;
};
struct hknpBodyQualityId : public hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>
{
	hknpBodyQualityId() {}
	explicit hknpBodyQualityId(int value) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(value) {}
	hknpBodyQualityId(const hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>& handle) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(handle) {}
};
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
class hknpBody
{
public:
	enum SpuFlagsEnum {};
	hkTransformf m_transform;
	hknpCollisionFlags m_flags;
	unsigned int m_collisionFilterInfo;
	const hknpShape* m_shape;
	hkAabb16 m_aabb;
	hknpBodyId m_id;
	hknpBodyId m_nextAttachedBodyId;
	hknpMotionId m_motionId;
	unsigned int m_broadPhaseId;
	hknpMaterialId m_materialId;
	hknpBodyQualityId m_qualityId;
	unsigned char m_timAngle;
	unsigned short m_maxTimDistance;
	unsigned short m_maxContactDistance;
	unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
	hkHalf m_radiusOfComCenteredBoundingSphere;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	unsigned char m_shapeSizeDiv16;
	hkPackedUnitVector<4> m_motionToBodyRotation;
	unsigned __int64 m_userData;
};
struct hknpMotionPropertiesId : public hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>
{
	hknpMotionPropertiesId() {}
	explicit hknpMotionPropertiesId(int value) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(value) {}
	hknpMotionPropertiesId(const hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(handle) {}
};
struct hknpMotionIdBaseDiscriminant
{
};
class hkpConstraintData : public hkReferencedObject
{
public:
	enum ConstraintType {};
	unsigned __int64 m_userData;
};
class hknpConstraint
{
public:
	enum FlagsEnum {};
	hknpBodyId m_bodyIdA;
	hknpBodyId m_bodyIdB;
	hkRefPtr<hkpConstraintData> m_data;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_id;
	hkHandle<unsigned short,65535,hknpImmediateConstraintIdDiscriminant> m_immediateId;
	hkFlags<hknpConstraint::FlagsEnum,unsigned char> m_flags;
	hkEnum<hkpConstraintData::ConstraintType,unsigned char> m_type;
	const hkpConstraintAtom* m_atoms;
	unsigned short m_sizeOfAtoms;
	unsigned short m_sizeOfSchemas;
	unsigned char m_numSolverResults;
	unsigned char m_numSolverElemTemps;
	unsigned short m_runtimeSize;
	hkpConstraintRuntime* m_runtime;
	unsigned __int64 m_userData;
};
struct hknpConstraintIdDiscriminant
{
};
namespace hkBlockStreamBase {
	class Range
	{
	public:
		hkBlockStreamBase::Block* m_startBlock;
		unsigned short m_startByteLocation;
		unsigned short m_startBlockNumElements;
		int m_numElements;
	};
}
class hknpDeactivationManager
{
public:
	hknpWorld* m_world;
	hkArray<hknpDeactivationState,hkContainerHeapAllocator> m_deactivationStates;
	hkArray<hknpDeactivatedIsland *,hkContainerHeapAllocator> m_deactivatedIslands;
	hkArray<hkHandle<unsigned short,65535,hknpIslandIdDiscriminant>,hkContainerHeapAllocator> m_freeIslandIds;
	hkPointerMap<unsigned __int64,int,hkContainerHeapAllocator> m_bodyLinks;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesMarkedForDeactivation;
	hkArray<hkHandle<unsigned short,65535,hknpIslandIdDiscriminant>,hkContainerHeapAllocator> m_islandsMarkedForActivation;
	hkArray<hknpDeactivatedIsland *,hkContainerHeapAllocator> m_newlyDeactivatedIslands;
	hkArray<hkHandle<unsigned short,65535,hknpIslandIdDiscriminant>,hkContainerHeapAllocator> m_inactiveIslands;
	int m_totalGarbage;
	int m_garbageIterator;
	int m_garbageIteratorEnd;
	int m_largeIslandSize;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_newActivatedBodyIds;
	hkArray<hknpBodyIdPair,hkContainerHeapAllocator> m_activatedBodyPairsWithoutCache;
	hkArray<hknpCollisionCacheRange,hkContainerHeapAllocator> m_newActivatedCacheRanges;
};
struct hknpBodyCinfo
{
	const hknpShape* m_shape;
	hknpBodyId m_reservedBodyId;
	hknpMotionId m_motionId;
	hknpBodyQualityId m_qualityId;
	hknpMaterialId m_materialId;
	unsigned int m_collisionFilterInfo;
	hknpCollisionFlags m_flags;
	float m_collisionLookAheadDistance;
	hkStringPtr m_name;
	unsigned __int64 m_userData;
	hkVector4f m_position;
	hkQuaternionf m_orientation;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	hkRefPtr<hkLocalFrame> m_localFrame;
};
struct hknpMotionCinfo
{
	hknpMotionPropertiesId m_motionPropertiesId;
	hkBool m_enableDeactivation;
	float m_inverseMass;
	float m_massFactor;
	float m_maxLinearAccelerationDistancePerStep;
	float m_maxRotationToPreventTunneling;
	hkVector4f m_inverseInertiaLocal;
	hkVector4f m_centerOfMassWorld;
	hkQuaternionf m_orientation;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
};
class hknpConstraintCinfo
{
public:
	hkRefPtr<hkpConstraintData> m_constraintData;
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	hkFlags<hknpConstraint::FlagsEnum,unsigned char> m_flags;
};
struct hknpStepInput
{
	float m_deltaTime;
	hkBlockStreamAllocator* m_stepLocalStreamAllocator;
	int m_numCpuThreads;
	int m_numSpuThreads;
};
namespace hkBlockStreamBase {
	class Writer
	{
	public:
		hkBlockStreamBase::Stream* m_blockStream;
		hkBlockStreamBase::Block* m_currentBlock;
		int m_currentByteLocation;
		int m_currentBlockNumElems;
		hkThreadLocalBlockStreamAllocator* m_tlAllocator;
		hkBool m_finalized;
		int m_accessSize;
	};
}
template<> class hkBlockStream<unsigned char> : public hkBlockStreamBase::Stream
{
public:
	class Writer;
	class Writer : public hkBlockStreamBase::Writer
	{
	public:
	};
};
namespace hkBlockStreamBase {
	class LinkedRange : public hkBlockStreamBase::Range
	{
	public:
		hkBlockStreamBase::LinkedRange* m_next;
		unsigned char pad_0018[0x8];
	};
}
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
	unsigned char m_solverId;
	unsigned char pad_0021[0xf];
};
class hknpCsJacAndTempsRange : public hknpCsJacRange
{
public:
	hkBlockStreamBase::Range m_tempsRange;
};
class hknpCsAtomJacRange : public hknpCsJacAndTempsRange
{
public:
};
template<> class hknpGrid<hknpCsAtomJacRange>
{
public:
	hkArray<hknpCsAtomJacRange,hkContainerHeapAllocator> m_entries;
};
class hknpCsAtomJacGrid : public hknpGrid<hknpCsAtomJacRange>
{
public:
};
class hknpCsContactJacWriter : public hkBlockStream<unsigned char>::Writer
{
public:
	struct SolveStateInfo;
	struct SolveStateInfo
	{
		int totalBytes;
		int maxNumPoints;
	};
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
};
class hknpCsContactJacRange : public hknpCsJacAndTempsRange
{
public:
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
	unsigned char pad_0048[0x8];
};
template<> class hknpGrid<hknpCsContactJacRange>
{
public:
	hkArray<hknpCsContactJacRange,hkContainerHeapAllocator> m_entries;
};
class hknpCsContactJacGrid : public hknpGrid<hknpCsContactJacRange>
{
public:
};
class hknpSolverData : public hkBaseObject
{
public:
	struct ThreadData;
	unsigned char pad_0008[0x8];
	hknpCsContactJacGrid m_jacMovingGrid;
	hknpCsContactJacGrid m_jacFixedGrid;
	hknpCsAtomJacGrid m_jacConstraintsGrid;
	hkBlockStream<unsigned char> m_contactSolverTempsStream;
	hkArray<hknpSolverData::ThreadData,hkContainerHeapAllocator> m_threadData;
	hknpSimulationContext* m_simulationContext;
	unsigned char pad_0158[0x8];
};
class hkStepInfo
{
public:
	hkPadSpu<float> m_startTime;
	hkPadSpu<float> m_endTime;
	hkPadSpu<float> m_deltaTime;
	hkPadSpu<float> m_invDeltaTime;
};
// src: rebuilt from the listing and PDB layouts; timer record modelled on Havok 2014.1 hkMonitorStream.inl HK_TIMER_INTERN (hkMonitorStream.inl:162-168, hkMonitorStream.h:159-164)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];

struct hkl_TimerCommand
{
    const char* m_commandAndMonitor;
    unsigned int m_time0;
    unsigned int m_time1;
};
struct hkl_MonitorStream
{
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

class hknpDeactivatedIsland
{
public:
    unsigned char pad_0000[0x59];
    hkBool m_isMarkedForActivation;
};

extern void FUN_1414b2500(hknpThreadSafetyCheck* check);
extern void FUN_1414b2640(hknpThreadSafetyCheck* check);

struct hkl_ReadCheck
{
    hknpThreadSafetyCheck* m_check;
    hkl_ReadCheck(hknpThreadSafetyCheck* check) : m_check(check) { FUN_1414b2500(m_check); }
    ~hkl_ReadCheck() throw() { FUN_1414b2640(m_check); }
};


void hknpCharacterRigidBody::checkSupport(const hkStepInfo& stepInfo, hknpCharacterSurfaceInfo& ground) const
{
    {
        hkl_MonitorStream* stream = (hkl_MonitorStream*)TlsGetValue(DAT_145b02f18);
        if (stream->m_end < stream->m_capacityMinus16)
        {
            hkl_TimerCommand* __restrict h = (hkl_TimerCommand*)stream->m_end;
            h->m_commandAndMonitor = "TtcheckSupport";
            h->m_time0 = (unsigned int)__rdtsc();
            stream->m_end += sizeof(hkl_TimerCommand);
        }
    }
    const hknpBody* body;
    {
        hknpWorld* world = m_world;
        hknpBodyId bid = m_bodyId;
        hkl_ReadCheck rc(&world->m_threadSafetyCheck);
        body = &world->m_bodyManager.m_bodies[(int)bid.value()];
    }
    if (!(body->m_flags.get() & 8) && !m_world->m_deactivationManager->m_deactivatedIslands[(int)body->m_indexIntoActiveListOrDeactivatedIslandId]->m_isMarkedForActivation)
    {
        ground.m_supportedState = (hknpCharacterSurfaceInfo::SupportedState)2;
    }
    else
    {
        hkArray<int,hkContainerHeapAllocator> contactIndices;
        contactIndices.reserve(20);
        ground.m_supportedState = findSupportingContacts(stepInfo, contactIndices);
        if (ground.m_supportedState != 0)
        {
            getGround(contactIndices, ground);
        }
    }
    {
        hkl_MonitorStream* stream = (hkl_MonitorStream*)TlsGetValue(DAT_145b02f18);
        if (stream->m_end < stream->m_capacityMinus16)
        {
            hkl_TimerCommand* __restrict h = (hkl_TimerCommand*)stream->m_end;
            h->m_commandAndMonitor = DAT_142c630d0;
            h->m_time0 = (unsigned int)__rdtsc();
            stream->m_end += sizeof(hkl_TimerCommand);
        }
    }
}
}   // namespace f4m_141a72020
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141a725d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141a725d0 {
#define HK_DISABLE_MATH_CONSTRUCTORS


struct hknpBodyId
{
    hkUint32 m_value;
};

class hknpWorld;
class hknpShape;

class hknpMaterial
{
public:
    hknpMaterial();

    hkStringPtr m_name;                     // +0x00
    hkUint32 m_isExclusive;                 // +0x08
    hkInt32 m_flags;                        // +0x0c
    hkUint8 m_triggerType;                  // +0x10
    hkUint8 m_triggerManifoldTolerance;     // +0x11
    hkHalf m_dynamicFriction;               // +0x12
    hkHalf m_staticFriction;                // +0x14
    char m_pad16[0x50 - 0x16];
};

template <int N>
struct hknpPaddedManifold
{
    void init(const hkVector4f& normal, const hkVector4f& position, float distance);

    char m_data[0x100];
};

class hknpSolverData
{
public:
    struct ContactMaterial
    {
        ContactMaterial() : m_friction(1.0f), m_maxImpulse(3.40282e38f), m_fractionOfClippedImpulseToApply(1.0f) {}

        float m_friction;
        float m_maxImpulse;
        float m_fractionOfClippedImpulseToApply;
    };

    virtual ~hknpSolverData();
    virtual void vf08();
    virtual void vf10();
    virtual void addContact(hknpBodyId bodyIdA, hknpBodyId bodyIdB, const hknpPaddedManifold<0>* manifold,
        const hknpMaterial* materialA, const hknpMaterial* materialB, const ContactMaterial* contactMaterial,
        void* userData0, void* userData1);
};

class hknpCharacterRigidBodyListener;

class hknpCharacterRigidBody : public hkReferencedObject
{
public:
    struct ContactPointInfo
    {
        hkVector4f m_position;              // +0x00
        hkVector4f m_separatingNormal;      // +0x10
        hknpBodyId m_bodyId;                // +0x20
        hkUint32 m_shapeKey;                // +0x24
        hkUint32 m_materialId;              // +0x28
        hkUint32 m_userData;                // +0x2c
        hkUint8 m_contactType;              // +0x30
        hkUint8 m_isNew;                    // +0x31
    };

    void onPostCollideSignal(hknpWorld* world, hknpSolverData* collideOut);

    hknpBodyId m_bodyId;                                        // +0x10
    const hknpShape* m_shape;                                   // +0x18
    hknpWorld* m_world;                                         // +0x20
    hknpCharacterRigidBodyListener* m_listener;                 // +0x28
    hkVector4f m_up;                                            // +0x30
    float m_maxSlopeCosine;                                     // +0x40
    float m_maxSpeedForSimplexSolver;                           // +0x44
    float m_supportDistance;                                    // +0x48
    float m_hardSupportDistance;                                // +0x4c
    hkVector4f m_acceleration;                                  // +0x50
    float m_maxForce;                                           // +0x60
    hkArray<ContactPointInfo, hkContainerHeapAllocator> m_manifold;   // +0x68
};

class hknpCharacterRigidBodyListener
{
public:
    virtual ~hknpCharacterRigidBodyListener();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual hkBool32 contactPointAddedCallback(const hknpCharacterRigidBody* characterRB,
        const hknpCharacterRigidBody::ContactPointInfo& point);
    virtual void onPostCollide(hknpCharacterRigidBody* characterRB, hknpSolverData* collideOut,
        hkArray<hknpCharacterRigidBody::ContactPointInfo, hkContainerHeapAllocator>& newContactPoints);
};

// src: PC_PDB_2019 0x141a725d0
void hknpCharacterRigidBody::onPostCollideSignal(hknpWorld* world, hknpSolverData* collideOut)
{
    hkArray<ContactPointInfo, hkContainerHeapAllocator> newContactPoints;
    if (m_listener)
        m_listener->onPostCollide(this, collideOut, newContactPoints);

    hknpMaterial blockingMaterial;
    blockingMaterial.m_dynamicFriction.setZero();
    blockingMaterial.m_staticFriction.setZero();

    for (int i = 0; i < m_manifold.getSize(); ++i)
    {
        ContactPointInfo& point = m_manifold[i];
        if (point.m_contactType != 1)
            continue;

        hknpPaddedManifold<0> manifold;
        manifold.init(point.m_separatingNormal, point.m_position, point.m_separatingNormal(3));
        hknpSolverData::ContactMaterial material;
        material.m_friction = (point.m_contactType == 1) ? 0.0f : 1.0f;
        collideOut->addContact(m_bodyId, point.m_bodyId, &manifold, &blockingMaterial, &blockingMaterial,
            &material, nullptr, nullptr);
    }

    if (newContactPoints.getSize())
    {
        for (int i = 0; i < newContactPoints.getSize(); ++i)
        {
            const ContactPointInfo& point = newContactPoints[i];
            if (m_listener && !m_listener->contactPointAddedCallback(this, point))
                continue;
            m_manifold.pushBack(point);

            hknpPaddedManifold<0> manifold;
            manifold.init(point.m_separatingNormal, point.m_position, point.m_separatingNormal.getComponent<3>().getReal());
            hknpSolverData::ContactMaterial material;
            material.m_friction = (point.m_contactType == 1) ? 0.0f : 1.0f;
            collideOut->addContact(m_bodyId, point.m_bodyId, &manifold, nullptr, nullptr, &material, nullptr, nullptr);
        }
    }
}
}   // namespace f4m_141a725d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141a72c10
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_TIMER_BEGIN")
#pragma push_macro("HK_TIMER_END")
namespace f4m_141a72c10 {
// hknpCharacterRigidBody::findSupportingContacts: builds surface constraints from the manifold contacts whose other
// body is valid and added to the world, solves them with the simplex solver against a downward velocity, deduces
// the supported state, and writes the indices of the touching contacts that are not too steep.
// Written after the Havok 2014.1.0 SDK headers (hkArray, hkLocalArray, hkSimplexSolver, hkMonitorStream and the
// allocator headers), whose forced inline is __forceinline on this compiler; the hknp classes are private
// stand-ins from the Fallout 4 1.10.155 PDB layouts until include/ has them.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.h
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };
    struct TimerCommand : Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;
        __forceinline void setTime() { m_time0 = static_cast<hkUint32>(__rdtsc()); }
    };

    static hkMonitorStream* getInstancePtr() { return hkMonitorStream__m_instance.getData(); }
    static hkMonitorStream& getInstance() { return *getInstancePtr(); }
    __forceinline char* getEnd() { return m_end.val(); }
    __forceinline char* getCapacityMinus16() { return m_capacityMinus16.val(); }
    __forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.inl
#define HK_TIMER_BEGIN(NAME, OBJECT) { hkMonitorStream& timerStreamRef = hkMonitorStream::getInstance(); if (timerStreamRef.memoryAvailable()) { hkMonitorStream::TimerCommand* timerCmd = reinterpret_cast<hkMonitorStream::TimerCommand*>(timerStreamRef.getEnd()); timerCmd->m_commandAndMonitor = "Tt" NAME; timerCmd->setTime(); timerStreamRef.setEnd(reinterpret_cast<char*>(timerCmd + 1)); } }
#define HK_TIMER_END() { hkMonitorStream& timerStreamRef = hkMonitorStream::getInstance(); if (timerStreamRef.memoryAvailable()) { hkMonitorStream::TimerCommand* timerCmd = reinterpret_cast<hkMonitorStream::TimerCommand*>(timerStreamRef.getEnd()); timerCmd->m_commandAndMonitor = "Et"; timerCmd->setTime(); timerStreamRef.setEnd(reinterpret_cast<char*>(timerCmd + 1)); } }

// src: Havok 2014.1.0 SDK, Common/Base/Container/LocalArray/hkLocalArray.h
template <typename LocalElement>
class hkLocalArray : public hkArray<LocalElement>
{
public:
    hkLocalArray(int count) : m_initialCapacity(count)
    {
        this->m_data = count ? hkAllocateStack<LocalElement>(count) : 0;
        this->m_capacityAndFlags = count | hkArray<LocalElement>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    hkBool wasReallocated() const { return m_localMemory != this->m_data; }
    ~hkLocalArray()
    {
        if (wasReallocated() != true)
        {
            hkArray<LocalElement>::clear();
        }
        hkDeallocateStack<LocalElement>(m_localMemory, m_initialCapacity);
    }

    LocalElement* m_localMemory;
    int m_initialCapacity;
};

// src: Havok 2014.1.0 SDK, Common/Internal/SimplexSolver/hkSimplexSolver.h
struct hkSurfaceConstraintInfo
{
    hkVector4f m_plane;
    hkVector4f m_velocity;
    float m_staticFriction;
    float m_extraUpStaticFriction;
    float m_extraDownStaticFriction;
    float m_dynamicFriction;
    int m_priority;
};

struct hkSurfaceConstraintInteraction
{
    unsigned char m_touched;
    unsigned char m_stopped;
    float m_surfaceTime;
    float m_penaltyDistance;
    int m_status;
};

struct hkSimplexSolverInput
{
    hkSimplexSolverInput()
    {
        m_upVector.setConstant<HK_QUADREAL_0100>();
        m_maxSurfaceVelocity.setAll(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
        m_position.setZero();
    }

    hkVector4f m_position;
    hkVector4f m_velocity;
    hkVector4f m_maxSurfaceVelocity;
    hkVector4f m_upVector;
    float m_deltaTime;
    float m_minDeltaTime;
    hkSurfaceConstraintInfo* m_constraints;
    int m_numConstraints;
};

struct hkSimplexSolverOutput
{
    hkVector4f m_position;
    hkVector4f m_velocity;
    float m_deltaTime;
    hkSurfaceConstraintInteraction* m_planeInteractions;
};

extern "C" void hkSimplexSolverSolve(const hkSimplexSolverInput& input, hkSimplexSolverOutput& output);

// src: PDB 1.10.155 (member layout)
class hkStepInfo
{
public:
    hkPadSpu<float> m_startTime;
    hkPadSpu<float> m_endTime;
    hkPadSpu<float> m_deltaTime;
    hkPadSpu<float> m_invDeltaTime;
};

struct hknpBodyId
{
    int m_index;
    int getIndex() const { return m_index; }
};

struct hkContactPoint
{
    hkVector4f m_position;
    hkVector4f m_separatingNormal;
};

class hknpBody
{
public:
    enum Flags
    {
        IS_STATIC = 1,
        IS_DYNAMIC = 2,
        IS_KEYFRAMED = 4,
        IS_ACTIVE = 8
    };

    uint8_t unknown000[0x40];
    int m_flags;
    uint8_t unknown044[0x28];
    unsigned int m_broadPhaseId;
    uint8_t unknown070[0x20];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    // src: PDB 1.10.155 (the scoped accessor and its reference member; access 0 is the read access)
    template <int ACCESS>
    struct Accessor
    {
        Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
        ~Accessor() { m_owner.releaseReadAccess(); }

        hknpThreadSafetyCheck& m_owner;
    };

private:
    uint64_t unknown000;
    uint8_t unknown008[0x28];
    hkBool m_enabled;
    uint8_t unknown031[7];
};

class hknpShape;
class hknpCharacterRigidBodyListener;
class hknpWorld
{
public:
    unsigned int isBodyValid(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> accessor(m_threadSafetyCheck);
        unsigned int validFlag;
        if (bodyId.getIndex() != 0x7fffffff && static_cast<unsigned int>(bodyId.getIndex()) < static_cast<unsigned int>(m_bodies.getCapacity()) &&
            (m_bodies[bodyId.getIndex()].m_flags & (hknpBody::IS_STATIC | hknpBody::IS_DYNAMIC)) != 0)
        {
            validFlag = 1;
        }
        else
        {
            validFlag = 0;
        }
        return validFlag;
    }

    // Q14: forced inline, inferred from the game's bytes (the check is inlined in this function); as a plain inline it
    // stays a call here and the function comes out 2076 bytes with 110 differing instructions.
    __forceinline unsigned int isBodyAdded(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> accessor(m_threadSafetyCheck);
        unsigned int addedFlag = isBodyValid(bodyId) && m_bodies[bodyId.getIndex()].m_broadPhaseId + 1 != 0;
        return addedFlag;
    }

    const hknpBody& getBodyUnchecked(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> accessor(m_threadSafetyCheck);
        return m_bodies[bodyId.getIndex()];
    }

    uint8_t unknown000[0x20];
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    uint8_t unknown030[0x660];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PDB 1.10.155 (member layout)
struct hknpCharacterSurfaceInfo
{
    enum SupportedState
    {
        UNSUPPORTED = 0,
        SLIDING = 1,
        SUPPORTED = 2
    };

    hkBool m_isSurfaceDynamic;
    hkEnum<SupportedState, unsigned char> m_supportedState;
    float m_surfaceDistanceExcess;
    hkVector4f m_surfaceNormal;
    hkVector4f m_surfaceVelocity;
};

// src: PDB 1.10.155 (member layout)
class hknpCharacterRigidBody : public hkReferencedObject
{
public:
    struct ContactPointInfo
    {
        enum ContactType
        {
            CONTACT_DISABLED = 1
        };

        hkContactPoint m_contactPoint;
        hknpBodyId m_otherBodyId;
        float m_stickyFactor;
        unsigned int m_characterShapeKey;
        unsigned int m_otherBodyShapeKey;
        hkEnum<ContactType, unsigned char> m_contactType;
        hkDebugOnlyMember<hkBool> m_debugWasOtherBodyRemoved;
    };

protected:
    // src: PC_PDB_2019 0x141a72c10
    hknpCharacterSurfaceInfo::SupportedState findSupportingContacts(const hkStepInfo& stepInfo, hkArray<int, hkContainerHeapAllocator>& contactIndicesOut, const hkArray<ContactPointInfo, hkContainerHeapAllocator>& manifold) const;

    hknpBodyId m_bodyId;
    const hknpShape* m_shape;
    hknpWorld* m_world;
    hkRefPtr<hknpCharacterRigidBodyListener> m_listener;
    hkVector4f m_up;
    float m_maxSlopeCosine;
    float m_maxSpeedForSimplexSolver;
    float m_supportDistance;
    float m_hardSupportDistance;
    hkVector4f m_acceleration;
    float m_maxForce;
    hkArray<ContactPointInfo, hkContainerHeapAllocator> m_manifold;
};

hknpCharacterSurfaceInfo::SupportedState hknpCharacterRigidBody::findSupportingContacts(const hkStepInfo& stepInfo, hkArray<int, hkContainerHeapAllocator>& contactIndicesOut, const hkArray<ContactPointInfo, hkContainerHeapAllocator>& manifold) const
{
    HK_TIMER_BEGIN("findSupportingContacts", 0);

    const int localPlaneCapacity = 20;
    hkLocalArray<hkSurfaceConstraintInfo> constraints(localPlaneCapacity);
    hkLocalArray<int> contacts(localPlaneCapacity);

    hknpCharacterSurfaceInfo::SupportedState resultState = hknpCharacterSurfaceInfo::SUPPORTED;

    for (int contactIndex = 0; contactIndex < manifold.getSize(); ++contactIndex)
    {
        const ContactPointInfo& contactInfo = manifold[contactIndex];
        if (contactInfo.m_contactType.val() == ContactPointInfo::CONTACT_DISABLED)
        {
            continue;
        }
        if (!m_world->isBodyValid(contactInfo.m_otherBodyId))
        {
            continue;
        }
        if (!m_world->isBodyAdded(contactInfo.m_otherBodyId))
        {
            continue;
        }

        contacts.pushBack(contactIndex);

        hkSurfaceConstraintInfo& planeConstraint = constraints.expandOne();
        planeConstraint.m_plane = contactInfo.m_contactPoint.m_separatingNormal;
        planeConstraint.m_velocity.setZero();
        planeConstraint.m_staticFriction = 0.0f;
        planeConstraint.m_dynamicFriction = 0.0f;
        planeConstraint.m_extraUpStaticFriction = 0.0f;
        planeConstraint.m_extraDownStaticFriction = 0.0f;

        const hknpBody& otherBody = m_world->getBodyUnchecked(contactInfo.m_otherBodyId);
        const int otherFlags = otherBody.m_flags;   // Q14: the other body flags, kept for the bytes (the PDB lists no such local)
        if (otherFlags & hknpBody::IS_STATIC)
        {
            planeConstraint.m_priority = 2;
        }
        else
        {
            planeConstraint.m_priority = (static_cast<unsigned char>(otherFlags) >> 2) & 1;
        }
    }

    hkLocalArray<hkSurfaceConstraintInteraction> interactions(constraints.getSize());

    hkVector4f downwardVelocity;
    downwardVelocity.setMul(hkSimdFloat32::fromFloat(-m_supportDistance * stepInfo.m_invDeltaTime), m_up);

    hkSimplexSolverOutput output;
    {
        hkSimplexSolverInput input;
        input.m_position.setZero();
        input.m_constraints = constraints.begin();
        input.m_numConstraints = constraints.getSize();
        input.m_velocity = downwardVelocity;
        input.m_deltaTime = stepInfo.m_deltaTime;
        input.m_minDeltaTime = stepInfo.m_deltaTime;
        input.m_upVector = m_up;
        input.m_maxSurfaceVelocity.setAll(m_maxSpeedForSimplexSolver);
        output.m_planeInteractions = interactions.begin();

        interactions.setSize(input.m_numConstraints);
        constraints.setSize(input.m_numConstraints);

        hkSimplexSolverSolve(input, output);
    }

    if (output.m_velocity.equals3(downwardVelocity, 1.1920929e-07f))
    {
        resultState = hknpCharacterSurfaceInfo::UNSUPPORTED;
    }
    else
    {
        const hkSimdFloat32 squaredOutputSpeed = output.m_velocity.lengthSquared<3>();
        if (squaredOutputSpeed < hkSimdFloat32::fromFloat(0.001f))
        {
            resultState = hknpCharacterSurfaceInfo::SUPPORTED;
        }
        else
        {
            const hkSimdFloat32 velocityUpDot = output.m_velocity.dot<3>(m_up);
            const hkSimdFloat32 slopeCosine = hkSimdFloat32::fromFloat(m_maxSlopeCosine);   // Q14: the slope cosine factor, kept for the bytes (the PDB lists no such local)
            if (squaredOutputSpeed - velocityUpDot * velocityUpDot < squaredOutputSpeed * slopeCosine * slopeCosine)
            {
                resultState = hknpCharacterSurfaceInfo::SLIDING;
            }
            else
            {
                resultState = hknpCharacterSurfaceInfo::SUPPORTED;
            }
        }
    }

    if (resultState != hknpCharacterSurfaceInfo::UNSUPPORTED)
    {
        int touchingCount = 0;
        const int constraintCount = constraints.getSize();
        const hkSimdFloat32 nonVerticalThreshold = hkSimdFloat32::fromFloat(0.08f);   // Q14: the non-vertical dot threshold, kept for the bytes (the PDB lists no such local)
        for (int constraintIndex = 0; constraintIndex < constraintCount; ++constraintIndex)
        {
            if (interactions[constraintIndex].m_touched && constraints[constraintIndex].m_plane.dot<3>(m_up) > nonVerticalThreshold)
            {
                contactIndicesOut.pushBack(contacts[constraintIndex]);
                ++touchingCount;
            }
        }
        if (touchingCount == 0)
        {
            resultState = hknpCharacterSurfaceInfo::UNSUPPORTED;
        }
    }

    HK_TIMER_END();

    return resultState;
}
}   // namespace f4m_141a72c10
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_TIMER_BEGIN")
#pragma pop_macro("HK_TIMER_END")
