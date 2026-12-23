// src/f4staging/f4blk_1414b0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include "hknpSolverInfo.h"
#include "havok_base.h"

// @f4 0x1414b6050
namespace f4m_1414b6050 {
class hkpSolverResults
{
public:
    float m_impulseApplied;       // 0x00
    float m_internalSolverData;   // 0x04
};

struct hknpConstraintIdDiscriminant;

typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

namespace hknpModifier
{
    struct ConstraintSolverCallbackInput
    {
        hknpConstraintId m_constraintId;   // 0x00
        uint16_t m_immediateId;    // 0x04
    };
}

struct _RTL_CRITICAL_SECTION_DEBUG;
struct _RTL_CRITICAL_SECTION
{
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
};

class hkCriticalSection
{
public:
    _RTL_CRITICAL_SECTION m_section;
};

struct hknpThreadSafetyCheck
{
    struct State
    {
        unsigned int m_numReaders : 5;
        unsigned int m_numWriters : 3;
        unsigned int m_writerThreadId : 24;
    };
    State m_state;
    hkCriticalSection m_criticalSection;
    hkBool m_enabled;

    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    template <int MODE>
    struct Accessor {
        hknpThreadSafetyCheck& m_owner;
        explicit Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { if (MODE) m_owner.acquireWriteAccess(); else m_owner.acquireReadAccess(); }
        ~Accessor() { if (MODE) m_owner.releaseWriteAccess(); else m_owner.releaseReadAccess(); }
    };
};

struct hknpConstraint
{
    unsigned int m_bodyIdA;
    unsigned int m_bodyIdB;
    void* m_data;
    hknpConstraintId m_id;
    unsigned short m_immediateId;
    unsigned char m_flags;
    unsigned char m_type;
    const void* m_atoms;
    unsigned short m_sizeOfAtoms;
    unsigned short m_sizeOfSchemas;
    unsigned char m_numSolverResults;
    unsigned char m_numSolverElemTemps;
    unsigned short m_runtimeSize;
    void* m_runtime;
    unsigned long long m_userData;
};

class hkBlockStreamAllocator;
class hkCommand;

class hkBlockStreamBase
{
public:
    class Block;
    class Range
    {
    public:
        Block* m_startBlock;
        unsigned short m_startByteLocation;
        unsigned short m_startBlockNumElements;
        int m_numElements;
    };
    class Stream
    {
    public:
        hkBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
        Stream* m_blockStreamPpu;
        hkBool m_partiallyFreed;
        hkBool m_zeroNewBlocks;
        hkBool m_isLocked;
        hkBool m_spuWronglySentConsumedBlockStreamBack;
        hkInplaceArrayAligned16<Block*, 24, hkContainerHeapAllocator> m_blocks;
    };
};

template <class T> class hkBlockStream : public hkBlockStreamBase::Stream {};


struct hkSlot;
template <class P, class I, int B> struct hkPtrAndInt { unsigned long long m_ptrAndInt; };
struct hkSignal { hkPtrAndInt<hkSlot, unsigned int, 3> m_slots; };
struct hknpWorldSignals {
    struct WorldDestroyedSignal : hkSignal {};
    WorldDestroyedSignal m_worldDestroyed;
    struct WorldShiftedSignal : hkSignal {};
    WorldShiftedSignal m_worldShifted;
    struct BodyBufferFullSignal : hkSignal {};
    BodyBufferFullSignal m_bodyBufferFull;
    struct BodyBufferChangedSignal : hkSignal {};
    BodyBufferChangedSignal m_bodyBufferChanged;
    struct BodyCreatedSignal : hkSignal {};
    BodyCreatedSignal m_bodyCreated;
    struct BodyAddedSignal : hkSignal {};
    BodyAddedSignal m_bodyAdded;
    struct BodyRemovedSignal : hkSignal {};
    BodyRemovedSignal m_bodyRemoved;
    struct BodyDestroyedSignal : hkSignal {};
    BodyDestroyedSignal m_bodyDestroyed;
    struct MotionBufferFullSignal : hkSignal {};
    MotionBufferFullSignal m_motionBufferFull;
    struct MotionBufferChangedSignal : hkSignal {};
    MotionBufferChangedSignal m_motionBufferChanged;
    struct MotionCreatedSignal : hkSignal {};
    MotionCreatedSignal m_motionCreated;
    struct MotionDestroyedSignal : hkSignal {};
    MotionDestroyedSignal m_motionDestroyed;
    struct StaticBodyMovedSignal : hkSignal {};
    StaticBodyMovedSignal m_staticBodyMoved;
    struct BodySwitchStaticDynamicSignal : hkSignal {};
    BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;
    struct BodyAttachToCompoundSignal : hkSignal {};
    BodyAttachToCompoundSignal m_bodyAttached;
    struct BodyDetachToCompoundSignal : hkSignal {};
    BodyDetachToCompoundSignal m_bodyDetached;
    struct BodyShapeSetSignal : hkSignal {};
    BodyShapeSetSignal m_bodyShapeChanged;
    struct BodyChangedSignal : hkSignal {};
    BodyChangedSignal m_bodyChanged;
    struct ConstraintBufferFullSignal : hkSignal {};
    ConstraintBufferFullSignal m_constraintBufferFull;
    struct ConstraintBufferChangedSignal : hkSignal {};
    ConstraintBufferChangedSignal m_constraintBufferChanged;
    struct ConstraintCreatedSignal : hkSignal {};
    ConstraintCreatedSignal m_constraintCreated;
    struct ConstraintDestroyedSignal : hkSignal {};
    ConstraintDestroyedSignal m_constraintDestroyed;
    struct ConstraintEnabledSignal : hkSignal {};
    ConstraintEnabledSignal m_constraintEnabled;
    struct ConstraintDisabledSignal : hkSignal {};
    ConstraintDisabledSignal m_constraintDisabled;
    struct ImmediateConstraintAddedSignal : hkSignal {};
    ImmediateConstraintAddedSignal m_immediateConstraintAdded;
    struct PreCollideSignal : hkSignal {};
    PreCollideSignal m_preCollide;
    struct PostCollideSignal : hkSignal {};
    PostCollideSignal m_postCollide;
    struct PreSolveSignal : hkSignal {};
    PreSolveSignal m_preSolve;
    struct PostSolveSignal : hkSignal {};
    PostSolveSignal m_postSolve;
};

struct hknpWorld;

struct hknpConstraintManager
{
    hknpWorld* m_world;
    hknpConstraint* m_constraintBuffer;
    unsigned int m_capacity;
    bool m_constraintBufferIsUserOwned;
    unsigned int m_firstDestroyedConstraintId;
    unsigned int m_firstFreeConstraintId;
    unsigned int m_numAllocatedConstraints;
    unsigned int m_numDestroyedConstraints;
    unsigned int m_peakConstraintId;
};

class hknpBody;
class hknpMotion;
class hknpBodyIdBaseDiscriminant;
class hknpMotionIdBaseDiscriminant;
struct hkAabb16;
class hknpBodyManager;
class hknpMotionManager;
struct hknpBodyId : hkHandle<unsigned int, 0x7fffffff, hknpBodyIdBaseDiscriminant> {};
struct hknpMotionId : hkHandle<unsigned int, 0x7fffffff, hknpMotionIdBaseDiscriminant> {};

struct hkAabb16
{
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};
class hknpShape;
struct hknpCollisionFlags : hkFlags<void, int> {};
struct hknpMaterialIdBaseDiscriminant;
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpMaterialId : hkHandle<unsigned short, 0xffff, hknpMaterialIdBaseDiscriminant> {};
struct hknpBodyQualityId : hkHandle<unsigned char, 0xff, hknpBodyQualityIdBaseDiscriminant> {};
class hknpBody
{
public:
    __forceinline hkBool32 isValid() const { return m_flags.anyIsSet(3); }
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
    unsigned char m_spuFlags;
    unsigned char m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    unsigned long long m_userData;
};

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    unsigned int m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    unsigned short m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

class hknpBodyManager
{
public:
    class PropertyBuffer;
    struct ScheduledBodyChange;
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<hkAabb16, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_bodyNames;
    hkMap<unsigned short, PropertyBuffer*, hkMapOperations<unsigned short>, hkContainerHeapAllocator> m_propertyMap;
    unsigned int m_numAllocatedBodies;
    unsigned int m_numMarkedBodies;
    unsigned int m_peakBodyIndex;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_activeBodyIds;
    hkArray<unsigned char, hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
    hkArray<ScheduledBodyChange, hkContainerHeapAllocator> m_scheduledBodyChanges;
    hkArray<unsigned int, hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsActive;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};

class hknpMotionManager
{
public:
    struct CellData;
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;
    hkBool m_motionBufferIsUserOwned;
    hknpMotionId m_firstFreeMotionId;
    hknpMotionId m_firstMarkedMotionId;
    unsigned int m_numAllocatedMotions;
    unsigned int m_numMarkedMotions;
    unsigned int m_peakMotionIndex;
    hkArray<CellData, hkContainerHeapAllocator> m_activeMotionGrid;
    hkBool m_isLocked;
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

template <class A> struct hkBitFieldStorage { A m_words; int m_numBits; };
template <class S> class hkBitFieldBase { public: S m_storage; };
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > {};

class hknpShapeManager
{
public:
    struct MutableShapeInfo;
    hkArray<MutableShapeInfo*, hkContainerHeapAllocator> m_mutableShapeInfos;
    hkArray<MutableShapeInfo*, hkContainerHeapAllocator> m_freeMutableShapeInfos;
    hkBool m_isAnyShapeMutated;
};

class hknpModifierManager;
class hknpSimulation;
class hknpSpaceSplitter;
class hknpBroadPhase;
class hknpCollisionCacheManager;
class hknpCollisionDispatcher;
class hknpCollisionQueryDispatcherBase;
class hknpContactConstraintSolver;
class hknpConstraintAtomSolver;
class hknpSolverVelocity;
class hknpSolverSumVelocity;
class hknpDeactivationManager;
class hkPrimaryCommandDispatcher;
class hkSecondaryCommandDispatcher;
class hknpMaterialLibrary;
class hknpMotionPropertiesLibrary;
class hknpBodyQualityLibrary;
class hknpShapeTagCodec;
class hknpNullShapeTagCodec;
class hknpEventDispatcher;
class hknpInternalCommandProcessor;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpSimulationContext;
class hknpActionManager;
namespace hknpContactSolverType { enum Enum { DEFAULT_SOLVER }; }

struct hknpIslandIdDiscriminant;
typedef hkHandle<unsigned short, 0xffff, hknpIslandIdDiscriminant> hknpIslandId;
class hknpCollisionCacheRange : public hkBlockStreamBase::Range {};
struct hknpBodyIdPair;

struct hknpDeactivationState
{
    unsigned int m_referencePosition;
    unsigned int m_referenceOrientation;
    short m_accumVelocityDiff;
    unsigned char m_frameCounter;
    unsigned char m_numDeactivationChecks;
    unsigned char m_velocityScaleSquared[2];
};

class hknpDeactivatedIsland
{
public:
    struct ActivationInfo;
    hknpCollisionCacheRange m_inactiveCaches;
    hknpCollisionCacheRange m_inactiveChildCaches;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodyIds;
    hkArray<ActivationInfo, hkContainerHeapAllocator> m_activationListeners;
    hkArray<hknpBodyIdPair, hkContainerHeapAllocator> m_bodyPairsWithoutCache;
    hknpIslandId m_islandId;
    hknpIslandId m_nextConnectedIslandId;
    hknpIslandId m_headConnectedIslandId;
    unsigned short m_garbageIndex;
    hkBool m_useExclusiveCacheRanges;
    hkBool m_isMarkedForActivation;
};

class hknpDeactivationManager
{
public:
    void setBodyDeactivation(hknpBodyId bodyId, bool enableDeactivation);
    hknpWorld* m_world;
    hkArray<hknpDeactivationState, hkContainerHeapAllocator> m_deactivationStates;
    hkArray<hknpDeactivatedIsland*, hkContainerHeapAllocator> m_deactivatedIslands;
    hkArray<hknpIslandId, hkContainerHeapAllocator> m_freeIslandIds;
    hkPointerMap<unsigned long long, int, hkContainerHeapAllocator> m_bodyLinks;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesMarkedForDeactivation;
    hkArray<hknpIslandId, hkContainerHeapAllocator> m_islandsMarkedForActivation;
    hkArray<hknpDeactivatedIsland*, hkContainerHeapAllocator> m_newlyDeactivatedIslands;
    hkArray<hknpIslandId, hkContainerHeapAllocator> m_inactiveIslands;
    int m_totalGarbage;
    int m_garbageIterator;
    int m_garbageIteratorEnd;
    int m_largeIslandSize;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_newActivatedBodyIds;
    hkArray<hknpBodyIdPair, hkContainerHeapAllocator> m_activatedBodyPairsWithoutCache;
    hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator> m_newActivatedCacheRanges;
};

struct hknpWorld : public hkReferencedObject
{
    void setBodyDeactivationEnabled(hknpBodyId bodyId, bool enableDeactivation);
    __forceinline hkBool32 isDeactivationEnabled() const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_deactivationEnabled;
    }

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
    hkArray<hknpSolverVelocity, hkContainerHeapAllocator> m_solverVelocities;
    hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator> m_solverSumVelocities;
    hkBool m_deactivationEnabled;
    hknpDeactivationManager* m_deactivationManager;
    hkBool m_deleteCachesOnDeactivation;
    hknpWorldSignals m_signals;
    hkPrimaryCommandDispatcher* m_commandDispatcher;
    hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
    unsigned long long m_userData;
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
    unsigned int m_simulationStage;
    hknpSimulationContext* m_simulationContext;
    hknpActionManager* m_actionManager;
    unsigned char m_simulationType;
    hkBool m_mergeEventsBeforeDispatch;
    unsigned char m_leavingBroadPhaseBehavior;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_motionManager.m_motions[static_cast<int>(motionId.m_value)];
    }
};



__forceinline void hknpDeactivationManager::setBodyDeactivation(hknpBodyId bodyId, bool enableDeactivation)
{
    const hknpBody& body = m_world->getBody(bodyId);
    if (body.m_flags.anyIsSet(2)) {
        if (enableDeactivation) {
            if (m_deactivationStates[static_cast<int>(body.m_motionId.value())].m_numDeactivationChecks == 0xff)
                m_deactivationStates[static_cast<int>(body.m_motionId.value())].m_numDeactivationChecks = 0;
        } else {
            m_deactivationStates[static_cast<int>(body.m_motionId.value())].m_numDeactivationChecks = 0xff;
            if (!body.m_flags.anyIsSet(8)) {
                hknpIslandId islandId = m_deactivatedIslands[static_cast<unsigned short>(body.m_indexIntoActiveListOrDeactivatedIslandId)]->m_headConnectedIslandId;
                do {
                    hknpDeactivatedIsland* island = m_deactivatedIslands[islandId.value()];
                    if (!island->m_isMarkedForActivation) {
                        island->m_isMarkedForActivation = true;
                        m_islandsMarkedForActivation.pushBack(islandId);
                    }
                    islandId = island->m_nextConnectedIslandId;
                } while (islandId.isValid());
            }
        }
    }
}

// src: PC_PDB_2019 0x1414b6050
void hknpWorld::setBodyDeactivationEnabled(hknpBodyId bodyId, bool enableDeactivation)
{
    hknpThreadSafetyCheck::Accessor<1> access(m_threadSafetyCheck);
    if (isDeactivationEnabled())
        m_deactivationManager->setBodyDeactivation(bodyId, enableDeactivation);
}
}   // namespace f4m_1414b6050

// @f4 0x1414b61b0
namespace f4m_1414b61b0 {
// Havok 2014.1 physics types needed by hknpWorld::rebuildBodyCollisionCaches (layouts from PC_PDB_2019 and kept copies).

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

struct hknpMotionIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant> hknpMotionId;

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
};

class hknpWriteAccessScope
{
public:
    explicit hknpWriteAccessScope(hknpThreadSafetyCheck& arCheck) : rCheck(arCheck) { rCheck.acquireWriteAccess(); }
    ~hknpWriteAccessScope() { rCheck.releaseWriteAccess(); }

private:
    hknpThreadSafetyCheck& rCheck;
};

class hknpBody
{
public:
    enum FlagsEnum
    {
        IS_STATIC = 1 << 0,
        IS_DYNAMIC = 1 << 1,
        IS_ACTIVE = 1 << 3,
        TEMP_UPDATE_AABB = 1 << 10,              // src: reasoned name
        TEMP_REBUILD_COLLISION_CACHES = 1 << 12  // src: reasoned name
    };

    // Q14: byte extraction through a union keeps `and eax, 9; test al, al` instead of folding to `test al, 9`
    __forceinline hkUint8 isStaticOrActive() const
    {
        union
        {
            hkUint32 u;
            hkUint8 b[4];
        } v;
        v.u = m_flags.get() & (IS_STATIC | IS_ACTIVE);
        return v.b[0];
    }

    // Q14: nonzero unless the id is the invalid 0xFFFFFFFF (`inc eax; je`)
    hkBool32 isAddedToWorld() const { return m_indexIntoActiveListOrDeactivatedIslandId + 1; }

    hkTransformf m_transform;                              // 0x00
    hkFlags<FlagsEnum, hkUint32> m_flags;                  // 0x40
    hkUint32 m_collisionFilterInfo;                        // 0x44
    const void* m_shape;                                   // 0x48
    hkAabb16 m_aabb;                                       // 0x50
    hknpBodyId m_id;                                       // 0x60
    hknpBodyId m_nextAttachedBodyId;                       // 0x64
    hknpMotionId m_motionId;                               // 0x68
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;   // 0x6c
    hkUint16 m_materialId;                                 // 0x70
    hkUint8 m_qualityId;                                   // 0x72
    hkUint8 m_timAngle;                                    // 0x73 src: reasoned name
    hkUint16 m_maxTimDistance;                             // 0x74 src: reasoned name
    hkUint8 m_pad76[0x90 - 0x76];
};

class hknpBodyManager
{
public:
    enum ScheduledBodyFlagsEnum
    {
        REBUILD_COLLISION_CACHES = 1 << 5   // src: reasoned name
    };
    typedef hkFlags<ScheduledBodyFlagsEnum, hkUint16> ScheduledBodyFlags;

    struct ScheduledBodyChange
    {
        void clear();   // src: PC_PDB_2019 0x1416e4dc0

        hknpBodyId m_bodyId;                        // 0x00
        ScheduledBodyFlags m_scheduledBodyFlags;    // 0x04
        hkUint8 m_pad06[6];
    };

protected:
    friend class hknpWorld;

    // src: PC_PDB_2019 0x1414b98c0 (body of the kept copy)
    __forceinline void setScheduledBodyFlags(hknpBodyId bodyId, ScheduledBodyFlags flags)
    {
        int& changeIndex = m_bodyIdToScheduledBodyChange[bodyId.value()];
        ScheduledBodyChange* change;
        if (changeIndex != 0x7fffffff)
        {
            change = &m_scheduledBodyChanges[changeIndex];
        }
        else
        {
            changeIndex = m_scheduledBodyChanges.getSize();
            change = &m_scheduledBodyChanges.expandOne();
            change->clear();
            change->m_bodyId = bodyId;
        }
        change->m_scheduledBodyFlags.orWith(flags.get());
    }

public:
    void* m_world;                                        // 0x00
    void* m_unk08;                                        // 0x08
    hkArray<hknpBody> m_bodies;                           // 0x10
    hkUint8 m_pad20[0x28 - 0x20];
    hkArray<hkAabb16> m_aabbs;                            // 0x28
    hkUint8 m_pad38[0x88 - 0x38];
    hkArray<ScheduledBodyChange> m_scheduledBodyChanges;  // 0x88
    hkArray<int> m_bodyIdToScheduledBodyChange;           // 0x98
};

struct hknpDeactivationState
{
    hkUint8 m_pad00[0xb];
    hkUint8 m_frameCounter;   // 0x0b src: reasoned name
    hkUint8 m_pad0c[4];
};

class hknpDeactivationManager
{
public:
    void* m_world;                                       // 0x00
    hkArray<hknpDeactivationState> m_deactivationStates; // 0x08
};

class hknpWorld
{
public:
    void rebuildBodyCollisionCaches(hknpBodyId bodyId);
    void activateBody(hknpBodyId bodyId);                // src: PC_PDB_2019 0x1414c08d0
    void activateBodiesInAabb(const hkAabb16& aabb);     // src: PC_PDB_2019 0x1414c0a30

    // src: PC_PDB_2019 0x14063ab90 (body of the kept copy)
    hknpBody& accessBody(hknpBodyId bodyId)
    {
        hknpWriteAccessScope writeAccess(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

    hkUint8 m_pad000[0x10];
    hknpBodyManager m_bodyManager;                       // 0x10
    hkUint8 m_padB8[0x4a0 - 0xb8];
    hknpDeactivationManager* m_deactivationManager;      // 0x4a0
    hkUint8 m_pad4a8[0x690 - 0x4a8];
    hknpThreadSafetyCheck m_threadSafetyCheck;           // 0x690
};

// Q14: 0 on the left of == keeps `xor r9d, r9d; cmp r9w, cx` and matches the kept hkAabb16::isEmpty copy at 0x1414b9180
static __forceinline bool hkAabb16_isEmpty(const hkAabb16& aabb)
{
    hkUint16 t = static_cast<hkUint16>(
        ~aabb.m_min[0] | ~aabb.m_min[1] | ~aabb.m_min[2] | aabb.m_max[0] | aabb.m_max[1] | aabb.m_max[2]);
    return 0 == t;
}

// Q14: chained assignment coalesces m_min[1..2] into a dword store and __restrict lets the compiler hoist the static-flag test
static __forceinline void hkAabb16_setEmpty(hkAabb16* __restrict aabb)
{
    aabb->m_min[0] = aabb->m_min[1] = aabb->m_min[2] = 0xffff;
    aabb->m_key = 0;
    aabb->m_max[0] = aabb->m_max[1] = aabb->m_max[2] = 0;
    aabb->m_key1 = 0;
}

// src: PC_PDB_2019 0x1414b61b0
// Wakes the body (or neighboring bodies in its AABB for a static body), clears its cached AABB and schedules cache rebuild.
void hknpWorld::rebuildBodyCollisionCaches(hknpBodyId bodyId)
{
    hknpWriteAccessScope writeAccess(m_threadSafetyCheck);
    m_threadSafetyCheck.acquireReadAccess();
    m_threadSafetyCheck.releaseReadAccess();

    hknpBody& body = accessBody(bodyId);
    if (body.m_flags.anyIsSet(hknpBody::IS_DYNAMIC))
    {
        if (!body.isStaticOrActive() && body.isAddedToWorld())
        {
            m_threadSafetyCheck.acquireReadAccess();
            m_threadSafetyCheck.releaseReadAccess();
            activateBody(bodyId);
        }
        else
        {
            hknpDeactivationState& state = m_deactivationManager->m_deactivationStates[body.m_motionId.value()];
            if (state.m_frameCounter != 0xff)
                state.m_frameCounter = 0;
        }
    }
    else
    {
        activateBodiesInAabb(body.m_aabb);
    }

    // Q14: __restrict on the AABB pointer tells the optimizer the stores cannot alias bodyId or body.m_flags
    hkAabb16* __restrict aabb = &m_bodyManager.m_aabbs[bodyId.value()];
    if (!hkAabb16_isEmpty(*aabb))
    {
        hkAabb16_setEmpty(aabb);
        if (body.m_flags.anyIsSet(hknpBody::IS_STATIC) && body.isAddedToWorld())
            m_bodyManager.setScheduledBodyFlags(bodyId, hknpBodyManager::REBUILD_COLLISION_CACHES);
    }

    body.m_flags.orWith(hknpBody::TEMP_UPDATE_AABB);
}
}   // namespace f4m_1414b61b0

// @f4 0x1414b6380
namespace f4m_1414b6380 {
// Havok 2014.1 physics types, as far as this function needs them.  src: reasoned layouts (offsets from the game's code
// and the kept copies named below)

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

struct hknpMotionIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant> hknpMotionId;

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
};

// Holds write access to a physics world for its scope (as in the verified hknpWorld::createConstraint 0x1414c0390).
class hknpWriteAccessScope
{
public:
    explicit hknpWriteAccessScope(hknpThreadSafetyCheck& arCheck) : rCheck(arCheck) { rCheck.acquireWriteAccess(); }
    ~hknpWriteAccessScope() { rCheck.releaseWriteAccess(); }

private:
    hknpThreadSafetyCheck& rCheck;
};

// One physics body (0x90 bytes).
class hknpBody
{
public:
    enum FlagsEnum
    {
        IS_STATIC = 1 << 0,
        IS_DYNAMIC = 1 << 1,
        IS_ACTIVE = 1 << 3,
        TEMP_REBUILD_COLLISION_CACHES = 1 << 12   // src: reasoned name
    };

    // Q14: nonzero unless the id is the invalid 0xFFFFFFFF (as in the verified 0x141a6bd10)
    hkBool32 isAddedToWorld() const { return m_indexIntoActiveListOrDeactivatedIslandId + 1; }
    hkUint8 isStaticOrActive() const { return static_cast<hkUint8>(m_flags.get() & (IS_STATIC | IS_ACTIVE)); }

    hkTransformf m_transform;                              // 0x00
    hkFlags<FlagsEnum, hkUint32> m_flags;                  // 0x40
    hkUint32 m_collisionFilterInfo;                        // 0x44
    const void* m_shape;                                   // 0x48
    hkAabb16 m_aabb;                                       // 0x50
    hknpBodyId m_id;                                       // 0x60
    hknpBodyId m_nextAttachedBodyId;                       // 0x64
    hknpMotionId m_motionId;                               // 0x68
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;   // 0x6c
    hkUint16 m_materialId;                                 // 0x70
    hkUint8 m_qualityId;                                   // 0x72
    hkUint8 m_timAngle;                                    // 0x73 src: reasoned name
    hkUint16 m_maxTimDistance;                             // 0x74 src: reasoned name
    hkUint8 m_pad76[0x90 - 0x76];
};

// src: PC_PDB_2019 (hknpBodyManager, at hknpWorld+0x10); layout from setScheduledBodyFlags (kept copy 0x1414b98c0)
class hknpBodyManager
{
public:
    enum ScheduledBodyFlagsEnum
    {
        REBUILD_COLLISION_CACHES = 1 << 5   // src: reasoned name
    };
    typedef hkFlags<ScheduledBodyFlagsEnum, hkUint16> ScheduledBodyFlags;

    struct ScheduledBodyChange
    {
        void clear();   // src: PC_PDB_2019 0x1416e4dc0

        hknpBodyId m_bodyId;                        // 0x00
        ScheduledBodyFlags m_scheduledBodyFlags;    // 0x04
        hkUint8 m_pad06[6];
    };

protected:
    friend class hknpWorld;

    // src: PC_PDB_2019 0x1414b98c0 (the body of the kept copy)
    __forceinline void setScheduledBodyFlags(hknpBodyId bodyId, ScheduledBodyFlags flags)
    {
        int& changeIndex = m_bodyIdToScheduledBodyChange[bodyId.value()];
        ScheduledBodyChange* change;
        if (changeIndex != 0x7fffffff)
        {
            change = &m_scheduledBodyChanges[changeIndex];
        }
        else
        {
            changeIndex = m_scheduledBodyChanges.getSize();
            change = &m_scheduledBodyChanges.expandOne();
            change->clear();
            change->m_bodyId = bodyId;
        }
        change->m_scheduledBodyFlags.orWith(flags.get());
    }

public:
    void* m_world;                                        // 0x00
    void* m_unk08;                                        // 0x08
    hkArray<hknpBody> m_bodies;                           // 0x10
    hkUint8 m_pad20[0x88 - 0x20];
    hkArray<ScheduledBodyChange> m_scheduledBodyChanges;  // 0x88
    hkArray<int> m_bodyIdToScheduledBodyChange;           // 0x98
};

// src: reasoned (one 16-byte entry per motion in the deactivation manager)
struct hknpDeactivationState
{
    hkUint8 m_pad00[0xb];
    hkUint8 m_frameCounter;   // 0x0b src: reasoned name
    hkUint8 m_pad0c[4];
};

class hknpDeactivationManager
{
public:
    void* m_world;                                       // 0x00
    hkArray<hknpDeactivationState> m_deactivationStates; // 0x08
};

class hknpWorld
{
public:
    void updateBodyCollisionCaches(hknpBodyId bodyId);
    void activateBody(hknpBodyId bodyId);                // src: PC_PDB_2019 0x1414c08d0
    void activateBodiesInAabb(const hkAabb16& aabb);     // src: PC_PDB_2019 0x1414c0a30

    // src: PC_PDB_2019 0x14063ab90 (the body of the kept copy)
    hknpBody& accessBody(const hknpBodyId& bodyId)
    {
        hknpWriteAccessScope writeAccess(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

    hkUint8 m_pad000[0x10];
    hknpBodyManager m_bodyManager;                       // 0x10
    hkUint8 m_padB8[0x4a0 - 0xb8];
    hknpDeactivationManager* m_deactivationManager;      // 0x4a0
    hkUint8 m_pad4a8[0x690 - 0x4a8];
    hknpThreadSafetyCheck m_threadSafetyCheck;           // 0x690
};

// src: PC_PDB_2019 0x1414b6380
// Makes the body's collision caches be rebuilt: wakes it (or its neighbours, for a static body) and schedules the rebuild.
void hknpWorld::updateBodyCollisionCaches(hknpBodyId bodyId)
{
    hknpWriteAccessScope writeAccess(m_threadSafetyCheck);
    m_threadSafetyCheck.acquireReadAccess();
    m_threadSafetyCheck.releaseReadAccess();

    hknpBody& body = accessBody(bodyId);
    const hkUint32 f0 = body.m_flags.get();
    if (f0 & hknpBody::IS_DYNAMIC)
    {
        union { hkUint32 m_all; hkUint8 m_bytes[4]; } sel;
        sel.m_all = f0 & 9;
        const hkUint8 masked = sel.m_bytes[0];
        if (!masked && body.isAddedToWorld())
        {
            m_threadSafetyCheck.acquireReadAccess();
            m_threadSafetyCheck.releaseReadAccess();
            activateBody(bodyId);
        }
        else
        {
            hknpDeactivationState& state = m_deactivationManager->m_deactivationStates[body.m_motionId.value()];
            if (state.m_frameCounter != 0xff)
                state.m_frameCounter = 0;
        }
    }
    else
    {
        activateBodiesInAabb(body.m_aabb);
    }

    if (body.m_flags.anyIsSet(hknpBody::IS_STATIC))
        m_bodyManager.setScheduledBodyFlags(bodyId, hknpBodyManager::REBUILD_COLLISION_CACHES);

    body.m_timAngle = 0xff;
    body.m_maxTimDistance = 0xffff;
    body.m_flags.orWith(hknpBody::TEMP_REBUILD_COLLISION_CACHES);
}
}   // namespace f4m_1414b6380

// @f4 0x1414b6720
namespace f4m_1414b6720 {
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
class hknpThreadSafetyCheck {
public:
  void acquireWriteAccess();
  void releaseWriteAccess();
  void acquireReadAccess();
  void releaseReadAccess();
};
struct hknpMotionId
    : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const class hknpShape *m_shape;
  hkAabb16 m_aabb;
  hknpBodyId m_id, m_nextAttachedBodyId;
  hknpMotionId m_motionId;
  int m_broadPhaseId;
  unsigned short m_materialId;
  unsigned char m_qualityId, m_timAngle;
  unsigned short m_maxTimDistance, m_maxContactDistance;
  unsigned m_indexIntoActiveListOrDeactivatedIslandId;
  unsigned short m_radiusOfComCenteredBoundingSphere;
  unsigned char m_spuFlags, m_shapeSizeDiv16;
  hkHalf m_motionToBodyRotation[4];
  hkUlong m_userData;
};

class WorldWriteAccess {
  hknpThreadSafetyCheck &m_check;

public:
  explicit WorldWriteAccess(hknpThreadSafetyCheck &check) : m_check(check) {
    check.acquireWriteAccess();
  }
  ~WorldWriteAccess() { m_check.releaseWriteAccess(); }
};

struct hknpBodyManager {
  class hknpWorld *m_world;
  class hknpMotionManager *m_motionManager;
  hkArray<hknpBody> m_bodies;
  char bodyBookkeeping[0xa8];
};

class hknpWorld : public hkReferencedObject {
  hknpBodyManager m_bodyManager;
  char simulationManagers[0x258];
  hknpSolverInfo m_solverInfo;
  char worldSystems[0x220];
  hknpThreadSafetyCheck m_threadSafetyCheck;

  const hknpSolverInfo &getSolverInfo() {
    m_threadSafetyCheck.acquireReadAccess();
    m_threadSafetyCheck.releaseReadAccess();
    return m_solverInfo;
  }

protected:
  void synchronizeBodiesFromMotion(hknpBodyId bodyId,
                                   const hkSimdFloat32 &distance,
                                   const hkSimdFloat32 &angle);
};

class hknpMotionUtil {
public:
  static void updateBodyAfterMotionIntegration(hknpWorld *world,
                                               hknpBodyId bodyId);
};

void hknpWorld::synchronizeBodiesFromMotion(hknpBodyId bodyId,
                                            const hkSimdFloat32 &distance,
                                            const hkSimdFloat32 &angle) {
  WorldWriteAccess access(m_threadSafetyCheck);
  const hknpSolverInfo &info = getSolverInfo();
  hkUint16 linearTim, angularTim;
  (info.m_distanceToLinearTim * distance).storeSaturateUint16(&linearTim);
  (hkSimdFloat32::fromFloat(510.0f / 3.14159265f) * angle +
   hkSimdFloat32::fromFloat(0.999f))
      .storeSaturateUint16(&angularTim);
  hknpBodyId current = bodyId;
  do {
    hknpMotionUtil::updateBodyAfterMotionIntegration(this, current);
    hknpBody &body = m_bodyManager.m_bodies[int(current.value())];
    current = body.m_nextAttachedBodyId;
    body.m_maxTimDistance = hkMath::min2<hkUint16>(
        hkUint16(body.m_maxTimDistance + linearTim), 0xffffu);
    body.m_timAngle =
        hkUint8(hkMath::min2<unsigned>(body.m_timAngle + angularTim, 255u));
  } while (current != bodyId);
}
}   // namespace f4m_1414b6720
