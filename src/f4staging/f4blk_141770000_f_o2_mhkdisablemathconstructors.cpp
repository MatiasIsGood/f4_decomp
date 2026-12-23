// src/f4staging/f4blk_141770000_f_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14177f5d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14177f5d0 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout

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
template<class T0> class hkRelArray;
template<class T0> class hknpGrid;
template<int V0> struct hknpPaddedManifold;
template<class T0> class hkFixedArray;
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
class hkCriticalSection;
class hkIntSpaceUtil;
struct hkPackedUnitVector8;
class hkPrimaryCommandDispatcher;
class hkRefCountedProperties;
class hkSecondaryCommandDispatcher;
struct hkSignal;
struct hkSlot;
class hkThreadLocalBlockStreamAllocator;
class hkUnionFind;
namespace hkcdGsk {
    struct Cache;
}
struct hkcdManifold4;
class hkcdVertex;
class hknpActionManager;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
class hknpBodyManager;
class hknpBodyQuality;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhase;
class hknpBroadPhaseConfig;
struct hknpCdBody;
struct hknpCdBodyBase;
struct hknpCollisionCache;
class hknpCollisionCacheManager;
struct hknpCollisionCacheType;
class hknpCollisionDetector;
struct hknpCollisionDispatchType;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
struct hknpCollisionFlags;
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
class hknpConvexPolytopeShape;
class hknpConvexShape;
class hknpCsAbstractJacGrid;
struct hknpCsContactJacInjector;
class hknpDeactivationManager;
struct hknpDeactivationState;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
class hknpEventDispatcher;
struct hknpGskCollisionCache;
struct hknpIdxRange;
class hknpInplaceTriangleShape;
class hknpInternalCommandProcessor;
struct hknpManifold;
struct hknpManifoldBase;
struct hknpManifoldCollisionCache;
struct hknpManifoldSolverInfo;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
class hknpModifier;
class hknpModifierManager;
class hknpModifierSharedData;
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
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpShape;
class hknpShapeManager;
class hknpShapeTagCodec;
class hknpSimulation;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSoftContactModifier;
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
class hknpModifier
{
public:
    virtual ~hknpModifier();   // the vptr at 0 (declared only)
};
class hknpSoftContactModifier : public hknpModifier
{
public:
    virtual void manifoldProcessCallback(hknpSimulationThreadContext const & tl, hknpModifierSharedData const & sharedData, hknpCdBody const & cdBodyA, hknpCdBody const & cdBodyB, hknpManifold * __restrict manifold);   // the target
};
namespace hkBlockStreamBase {
    // havok/source/common/base/container/blockstream/hkblockstreambasestream.h:28  (size 0x100)
    class Stream
    {
    public:
        hkBlockStreamAllocator* m_allocator;   // 0x0
        int m_numTotalElements;   // 0x8
        hkBlockStreamBase::Stream* m_blockStreamPpu;   // 0x10
        hkBool m_partiallyFreed;   // 0x18
        hkBool m_zeroNewBlocks;   // 0x19
        hkBool m_isLocked;   // 0x1a
        hkBool m_spuWronglySentConsumedBlockStreamBack;   // 0x1b
        hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;   // 0x20
    };
}
namespace hkBlockStreamBase {
    // havok/source/common/base/container/blockstream/hkblockstreambaseiterators.h:128  (size 0x28)
    class Writer
    {
    public:
        hkBlockStreamBase::Stream* m_blockStream;   // 0x0
        hkBlockStreamBase::Block* m_currentBlock;   // 0x8
        int m_currentByteLocation;   // 0x10
        int m_currentBlockNumElems;   // 0x14
        hkThreadLocalBlockStreamAllocator* m_tlAllocator;   // 0x18
        hkBool m_finalized;   // 0x20
        int m_accessSize;   // 0x24
    };
}
template<> class hkBlockStream<hkCommand> : public hkBlockStreamBase::Stream
{
public:
    class Writer;
    // havok/source/common/base/container/blockstream/hkblockstream.h:52  (size 0x28)
    class Writer : public hkBlockStreamBase::Writer
    {
    public:
    };
};
namespace hkBlockStreamBase {
    // havok/source/common/base/container/blockstream/hkblockstreambaserange.h:23  (size 0x10)
    class Range
    {
    public:
        hkBlockStreamBase::Block* m_startBlock;   // 0x0
        unsigned short m_startByteLocation;   // 0x8
        unsigned short m_startBlockNumElements;   // 0xa
        int m_numElements;   // 0xc
    };
}
namespace hkBlockStreamBase {
    // havok/source/common/base/container/blockstream/hkblockstreambaserange.h:80  (size 0x20)
    class LinkedRange : public hkBlockStreamBase::Range
    {
    public:
        hkBlockStreamBase::LinkedRange* m_next;   // 0x10
        unsigned char pad_0018[0x8];
    };
}
class hkCommand
{
public:
    enum PrimaryType {};   // enumerators are not in the PDB facts
    unsigned short m_sizePaddedTo16;   // 0x0
    unsigned char m_filterBits;   // 0x2
    hkEnum<hkCommand::PrimaryType,unsigned char> m_primaryType;   // 0x3
    unsigned short m_secondaryType;   // 0x4
};
struct hknpContactSolverType
{
    enum Enum {};   // enumerators are not in the PDB facts
};
class hknpInplaceTriangleShape
{
public:
    unsigned char m_buffer[240];   // 0x0
};
class hknpSimulationThreadContext
{
public:
    hkPadSpu<hknpWorld *> m_world;   // 0x0
    hkPadSpu<hknpBodyQuality const *> m_qualities;   // 0x8
    hkPadSpu<unsigned int> m_numQualities;   // 0x10
    hkPadSpu<hknpMaterial const *> m_materials;   // 0x18
    hkPadSpu<unsigned int> m_numMaterials;   // 0x20
    hkPadSpu<hknpMotionProperties const *> m_motionProperties;   // 0x28
    hkPadSpu<hknpModifierManager *> m_modifierManager;   // 0x30
    hkPadSpu<hknpShapeTagCodec const *> m_shapeTagCodec;   // 0x38
    hknpContactSolverType::Enum m_contactSolverType;   // 0x40
    unsigned char pad_0044[0xc];
    hknpInplaceTriangleShape m_triangleShapePrototype0;   // 0x50
    hknpInplaceTriangleShape m_triangleShapePrototype1;   // 0x140
    hkPadSpu<hknpTriangleShape *> m_triangleShapePrototypes[2];   // 0x230
    hkPadSpu<hknpDeactivationThreadData *> m_deactivationData;   // 0x240
    hkPadSpu<hknpSolverStepInfo *> m_solverStepInfo;   // 0x248
    hkPadSpu<hknpDeactivationStepInfo *> m_deactivationStepInfo;   // 0x250
    hkPadSpu<hknpGrid<hknpIdxRange> *> m_cellIdxToGlobalSolverId;   // 0x258
    hkPadSpu<hknpSpaceSplitterData *> m_spaceSplitterData;   // 0x260
    hkPadSpu<bool> m_useHeapMemoryForJacobians;   // 0x268
    hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_tempAllocator;   // 0x270
    hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_heapAllocator;   // 0x278
    hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_jacobianAllocator;   // 0x280
    hknpCsContactJacInjector* m_jacInjectors[3];   // 0x288
    hkBlockStream<hkCommand> m_commandBlockStream;   // 0x2a0
    hkPadSpu<hkBlockStreamCommandWriter *> m_commandWriter;   // 0x3a0
    hkPadSpu<hknpCommandGrid *> m_commandGrid;   // 0x3a8
    hkBlockStreamBase::LinkedRange m_currentGridEntryRange;   // 0x3b0
    int m_currentGridEntryDebug;   // 0x3d0
    unsigned char pad_03d4[0xc];
};
template<class T0> struct hkBitFieldStorage
{
    T0 m_words;   // 0x0
    int m_numBits;   // 0x10
};
template<class T0> class hkBitFieldBase
{
public:
    T0 m_storage;   // 0x0
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
};
template<> class hkBlockStream<char> : public hkBlockStreamBase::Stream
{
public:
};
class hkIntSpaceUtil
{
public:
    hkVector4f m_bitOffsetLow;   // 0x0
    hkVector4f m_bitOffsetHigh;   // 0x10
    hkVector4f m_bitScale;   // 0x20
    hkVector4f m_bitScaleInv;   // 0x30
    hkAabb m_aabb;   // 0x40
};
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
    explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
    hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
class hknpBodyManager
{
public:
    struct PropertyBuffer;
    struct ScheduledBodyChange;
    hknpWorld* m_world;   // 0x0
    hknpMotionManager* m_motionManager;   // 0x8
    hkArray<hknpBody,hkContainerHeapAllocator> m_bodies;   // 0x10
    hkBool m_bodyBufferIsUserOwned;   // 0x20
    hknpBodyId m_firstFreeBodyId;   // 0x24
    hkArray<hkAabb16,hkContainerHeapAllocator> m_previousAabbs;   // 0x28
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_bodyNames;   // 0x38
    hkMap<unsigned short,hknpBodyManager::PropertyBuffer *,hkMapOperations<unsigned short>,hkContainerHeapAllocator> m_propertyMap;   // 0x48
    unsigned int m_numAllocatedBodies;   // 0x58
    unsigned int m_numMarkedBodies;   // 0x5c
    unsigned int m_peakBodyIndex;   // 0x60
    hkArray<hknpBodyId,hkContainerHeapAllocator> m_activeBodyIds;   // 0x68
    hkArray<unsigned char,hkContainerHeapAllocator> m_bodyIdToCellIndexMap;   // 0x78
    hkArray<hknpBodyManager::ScheduledBodyChange,hkContainerHeapAllocator> m_scheduledBodyChanges;   // 0x88
    hkArray<unsigned int,hkContainerHeapAllocator> m_scheduledBodyChangeIndices;   // 0x98
    hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsActive;   // 0xa8
    hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsInactive;   // 0xb8
};
class hknpConstraintManager
{
public:
    hknpWorld* m_world;   // 0x0
    hknpConstraint* m_constraintBuffer;   // 0x8
    unsigned int m_capacity;   // 0x10
    hkBool m_constraintBufferIsUserOwned;   // 0x14
    hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstDestroyedConstraintId;   // 0x18
    hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstFreeConstraintId;   // 0x1c
    unsigned int m_numAllocatedConstraints;   // 0x20
    unsigned int m_numDestroyedConstraints;   // 0x24
    hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_peakConstraintId;   // 0x28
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
    hknpBodyManager* m_bodyManager;   // 0x0
    hkArray<hknpMotion,hkContainerHeapAllocator> m_motions;   // 0x8
    hkBool m_motionBufferIsUserOwned;   // 0x18
    hknpMotionId m_firstFreeMotionId;   // 0x1c
    hknpMotionId m_firstMarkedMotionId;   // 0x20
    unsigned int m_numAllocatedMotions;   // 0x24
    unsigned int m_numMarkedMotions;   // 0x28
    unsigned int m_peakMotionIndex;   // 0x2c
    hkArray<hknpMotionManager::CellData,hkContainerHeapAllocator> m_activeMotionGrid;   // 0x30
    hkBool m_isLocked;   // 0x40
};
class hknpShapeManager
{
public:
    struct MutableShapeInfo;
    hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_mutableShapeInfos;   // 0x0
    hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_freeMutableShapeInfos;   // 0x10
    hkBool m_isAnyShapeMutated;   // 0x20
};
struct hknpSolverInfo
{
    float m_tau;   // 0x0
    float m_frictionTau;   // 0x4
    hkSimdFloat32 m_damping;   // 0x10
    hkSimdFloat32 m_deltaTime;   // 0x20
    hkSimdFloat32 m_invDeltaTime;   // 0x30
    hkSimdFloat32 m_subStepDeltaTime;   // 0x40
    hkSimdFloat32 m_subStepInvDeltaTime;   // 0x50
    hkSimdFloat32 m_distanceToLinearTim;   // 0x60
    hkSimdFloat32 m_linearTimToDistance;   // 0x70
    hkSimdFloat32 m_collisionTolerance;   // 0x80
    hkSimdFloat32 m_unitScale;   // 0x90
    hkSimdFloat32 m_collisionAccuracy;   // 0xa0
    float m_maxApproachSpeedForHighQualitySolver;   // 0xb0
    int m_numSteps;   // 0xb4
    float m_invNumSteps;   // 0xb8
    int m_numMicroSteps;   // 0xbc
    float m_invNumMicroSteps;   // 0xc0
    float m_nominalGravityLength;   // 0xc4
    float m_expectedDeltaTime;   // 0xc8
    unsigned int m_stepSolveCount;   // 0xcc
    hkVector4f m_globalAccelerationPerSubStep;   // 0xd0
    hkVector4f m_globalAccelerationPerStep;   // 0xe0
    hkVector4f m_integrateVelocityFactor;   // 0xf0
    hkVector4f m_invIntegrateVelocityFactor;   // 0x100
    hkSimdFloat32 m_rhsFactor;   // 0x110
    hkSimdFloat32 m_frictionRhsFactor;   // 0x120
    float m_dampDivTau;   // 0x130
    float m_tauDivDamp;   // 0x134
    float m_dampDivFrictionTau;   // 0x138
    float m_frictionTauDivDamp;   // 0x13c
};
struct _RTL_CRITICAL_SECTION
{
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;   // 0x0
    long LockCount;   // 0x8
    long RecursionCount;   // 0xc
    void* OwningThread;   // 0x10
    void* LockSemaphore;   // 0x18
    unsigned __int64 SpinCount;   // 0x20
};
class hkCriticalSection
{
public:
    _RTL_CRITICAL_SECTION m_section;   // 0x0
};
class hknpThreadSafetyCheck
{
public:
    struct State;
    // havok/source/physics/physics/base/threadsafetycheck/hknpthreadsafetycheck.h:89  (size 0x4)
    struct State
    {
        unsigned int m_numReaders : 5;   // 0x0
        unsigned int m_numWriters : 3;
        unsigned int m_writerThreadId : 24;
    };
    hknpThreadSafetyCheck::State m_state;   // 0x0
    hkCriticalSection m_criticalSection;   // 0x8
    hkBool m_enabled;   // 0x30
};
struct hknpWorldCinfo
{
    enum LeavingBroadPhaseBehavior {};   // enumerators are not in the PDB facts
    enum SimulationType {};   // enumerators are not in the PDB facts
    int m_bodyBufferCapacity;   // 0x0
    hknpBody* m_userBodyBuffer;   // 0x8
    int m_motionBufferCapacity;   // 0x10
    hknpMotion* m_userMotionBuffer;   // 0x18
    int m_constraintBufferCapacity;   // 0x20
    hknpConstraint* m_userConstraintBuffer;   // 0x28
    hkBlockStreamAllocator* m_persistentStreamAllocator;   // 0x30
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;   // 0x38
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;   // 0x40
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;   // 0x48
    hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;   // 0x50
    int m_numSplitterCells;   // 0x54
    hkVector4f m_gravity;   // 0x60
    hkBool m_enableContactCaching;   // 0x70
    hkBool m_mergeEventsBeforeDispatch;   // 0x71
    hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;   // 0x72
    hkAabb m_broadPhaseAabb;   // 0x80
    hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;   // 0xa0
    hkRefPtr<hknpCollisionFilter> m_collisionFilter;   // 0xa8
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;   // 0xb0
    float m_collisionTolerance;   // 0xb8
    float m_relativeCollisionAccuracy;   // 0xbc
    hkBool m_enableWeldingForDefaultObjects;   // 0xc0
    hkBool m_enableWeldingForCriticalObjects;   // 0xc1
    float m_solverTau;   // 0xc4
    float m_solverDamp;   // 0xc8
    int m_solverIterations;   // 0xcc
    int m_solverMicrosteps;   // 0xd0
    float m_defaultSolverTimestep;   // 0xd4
    float m_maxApproachSpeedForHighQualitySolver;   // 0xd8
    hkBool m_enableDeactivation;   // 0xdc
    hkBool m_deleteCachesOnDeactivation;   // 0xdd
    int m_largeIslandSize;   // 0xe0
    hkBool m_enableSolverDynamicScheduling;   // 0xe4
    hknpContactSolverType::Enum m_contactSolverType;   // 0xe8
    float m_unitScale;   // 0xec
    hkBool m_applyUnitScaleToStaticConstants;   // 0xf0
};
template<class T0, class T1, int V2> class hkPtrAndInt
{
public:
    unsigned __int64 m_ptrAndInt;   // 0x0
};
struct hkSlot
{
    virtual ~hkSlot();   // the vptr at 0 (declared only)
    hkPtrAndInt<hkSlot,unsigned int,3> m_next;   // 0x8
    void* m_object;   // 0x10
};
struct hkSignal
{
    hkPtrAndInt<hkSlot,unsigned int,3> m_slots;   // 0x0
};
template<class T0> struct hkSignal1 : public hkSignal
{
};
template<class T0, class T1> struct hkSignal2 : public hkSignal
{
};
template<class T0, class T1, class T2> struct hkSignal3 : public hkSignal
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
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:29  (size 0x8)
    struct WorldDestroyedSignal : public hkSignal1<hknpWorld *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:33  (size 0x8)
    struct WorldShiftedSignal : public hkSignal2<hknpWorld *,hkVector4f const &>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:41  (size 0x8)
    struct BodyBufferFullSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:45  (size 0x8)
    struct BodyBufferChangedSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:49  (size 0x8)
    struct BodyCreatedSignal : public hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:53  (size 0x8)
    struct BodyAddedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:57  (size 0x8)
    struct BodyRemovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:61  (size 0x8)
    struct BodyDestroyedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:65  (size 0x8)
    struct MotionBufferFullSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:69  (size 0x8)
    struct MotionBufferChangedSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:73  (size 0x8)
    struct MotionCreatedSignal : public hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:77  (size 0x8)
    struct MotionDestroyedSignal : public hkSignal2<hknpWorld *,hknpMotionId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:81  (size 0x8)
    struct StaticBodyMovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:85  (size 0x8)
    struct BodySwitchStaticDynamicSignal : public hkSignal3<hknpWorld *,hknpBodyId,bool>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:89  (size 0x8)
    struct BodyAttachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:93  (size 0x8)
    struct BodyDetachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:97  (size 0x8)
    struct BodyShapeSetSignal : public hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:101  (size 0x8)
    struct BodyChangedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:109  (size 0x8)
    struct ConstraintBufferFullSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:113  (size 0x8)
    struct ConstraintBufferChangedSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:117  (size 0x8)
    struct ConstraintCreatedSignal : public hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:121  (size 0x8)
    struct ConstraintDestroyedSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:125  (size 0x8)
    struct ConstraintEnabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:129  (size 0x8)
    struct ConstraintDisabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:133  (size 0x8)
    struct ImmediateConstraintAddedSignal : public hkSignal2<hknpWorld *,hknpConstraint *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:141  (size 0x8)
    struct PreCollideSignal : public hkSignal2<hknpWorld *,hknpStepInput const &>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:145  (size 0x8)
    struct PostCollideSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:149  (size 0x8)
    struct PreSolveSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:153  (size 0x8)
    struct PostSolveSignal : public hkSignal1<hknpWorld *>
    {
    };
    hknpWorldSignals::WorldDestroyedSignal m_worldDestroyed;   // 0x0
    hknpWorldSignals::WorldShiftedSignal m_worldShifted;   // 0x8
    hknpWorldSignals::BodyBufferFullSignal m_bodyBufferFull;   // 0x10
    hknpWorldSignals::BodyBufferChangedSignal m_bodyBufferChanged;   // 0x18
    hknpWorldSignals::BodyCreatedSignal m_bodyCreated;   // 0x20
    hknpWorldSignals::BodyAddedSignal m_bodyAdded;   // 0x28
    hknpWorldSignals::BodyRemovedSignal m_bodyRemoved;   // 0x30
    hknpWorldSignals::BodyDestroyedSignal m_bodyDestroyed;   // 0x38
    hknpWorldSignals::MotionBufferFullSignal m_motionBufferFull;   // 0x40
    hknpWorldSignals::MotionBufferChangedSignal m_motionBufferChanged;   // 0x48
    hknpWorldSignals::MotionCreatedSignal m_motionCreated;   // 0x50
    hknpWorldSignals::MotionDestroyedSignal m_motionDestroyed;   // 0x58
    hknpWorldSignals::StaticBodyMovedSignal m_staticBodyMoved;   // 0x60
    hknpWorldSignals::BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;   // 0x68
    hknpWorldSignals::BodyAttachToCompoundSignal m_bodyAttached;   // 0x70
    hknpWorldSignals::BodyDetachToCompoundSignal m_bodyDetached;   // 0x78
    hknpWorldSignals::BodyShapeSetSignal m_bodyShapeChanged;   // 0x80
    hknpWorldSignals::BodyChangedSignal m_bodyChanged;   // 0x88
    hknpWorldSignals::ConstraintBufferFullSignal m_constraintBufferFull;   // 0x90
    hknpWorldSignals::ConstraintBufferChangedSignal m_constraintBufferChanged;   // 0x98
    hknpWorldSignals::ConstraintCreatedSignal m_constraintCreated;   // 0xa0
    hknpWorldSignals::ConstraintDestroyedSignal m_constraintDestroyed;   // 0xa8
    hknpWorldSignals::ConstraintEnabledSignal m_constraintEnabled;   // 0xb0
    hknpWorldSignals::ConstraintDisabledSignal m_constraintDisabled;   // 0xb8
    hknpWorldSignals::ImmediateConstraintAddedSignal m_immediateConstraintAdded;   // 0xc0
    hknpWorldSignals::PreCollideSignal m_preCollide;   // 0xc8
    hknpWorldSignals::PostCollideSignal m_postCollide;   // 0xd0
    hknpWorldSignals::PreSolveSignal m_preSolve;   // 0xd8
    hknpWorldSignals::PostSolveSignal m_postSolve;   // 0xe0
};
class hknpWorld : public hkReferencedObject
{
public:
    enum SimulationStage {};   // enumerators are not in the PDB facts
    hknpBodyManager m_bodyManager;   // 0x10
    hknpMotionManager m_motionManager;   // 0xd8
    hknpConstraintManager m_constraintManager;   // 0x120
    hknpModifierManager* m_modifierManager;   // 0x150
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;   // 0x158
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;   // 0x160
    hknpSimulation* m_simulation;   // 0x168
    hknpSpaceSplitter* m_spaceSplitter;   // 0x170
    hknpBroadPhase* m_broadPhase;   // 0x178
    hkIntSpaceUtil m_intSpaceUtil;   // 0x180
    hkSimdFloat32 m_collisionTolerance;   // 0x1e0
    hknpCollisionCacheManager* m_collisionCacheManager;   // 0x1f0
    hknpCollisionDispatcher* m_collisionDispatcher;   // 0x1f8
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;   // 0x200
    hkBool m_contactCachingEnabled;   // 0x208
    hkBlockStream<char> m_lastFrameContactData;   // 0x210
    hknpContactSolverType::Enum m_contactSolverType;   // 0x310
    hknpContactConstraintSolver* m_contactSolver;   // 0x318
    hknpConstraintAtomSolver* m_constraintAtomSolver;   // 0x320
    hknpSolverInfo m_solverInfo;   // 0x330
    hkBool m_enableSolverDynamicScheduling;   // 0x470
    hkArray<hknpSolverVelocity,hkContainerHeapAllocator> m_solverVelocities;   // 0x478
    hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator> m_solverSumVelocities;   // 0x488
    hkBool m_deactivationEnabled;   // 0x498
    hknpDeactivationManager* m_deactivationManager;   // 0x4a0
    hkBool m_deleteCachesOnDeactivation;   // 0x4a8
    hknpWorldSignals m_signals;   // 0x4b0
    hkPrimaryCommandDispatcher* m_commandDispatcher;   // 0x598
    hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;   // 0x5a0
    unsigned __int64 m_userData;   // 0x5a8
    hkVector4f m_gravity;   // 0x5b0
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;   // 0x5c0
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;   // 0x5c8
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;   // 0x5d0
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;   // 0x5d8
    hkBitField m_dirtyMaterials;   // 0x5e0
    hkBitField m_dirtyQualities;   // 0x5f8
    hknpShapeManager m_shapeManager;   // 0x610
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;   // 0x638
    hknpNullShapeTagCodec* m_nullShapeTagCodec;   // 0x640
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;   // 0x648
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;   // 0x650
    hkBool m_consistencyChecksEnabled;   // 0x658
    hknpPostCollideTask* m_postCollideTask;   // 0x660
    hknpPostSolveTask* m_postSolveTask;   // 0x668
    hkEnum<hknpWorld::SimulationStage,unsigned int> m_simulationStage;   // 0x670
    hknpSimulationContext* m_simulationContext;   // 0x678
    hknpActionManager* m_actionManager;   // 0x680
    hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;   // 0x688
    hkBool m_mergeEventsBeforeDispatch;   // 0x689
    hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;   // 0x68a
    hknpThreadSafetyCheck m_threadSafetyCheck;   // 0x690
};
class hknpBodyQuality
{
public:
    enum FlagsEnum {};   // enumerators are not in the PDB facts
    int m_priority;   // 0x0
    hkFlags<hknpBodyQuality::FlagsEnum,unsigned int> m_supportedFlags;   // 0x4
    hkFlags<hknpBodyQuality::FlagsEnum,unsigned int> m_requestedFlags;   // 0x8
    float m_contactCachingRelativeMovementThreshold;   // 0xc
};
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
class hknpMaterial
{
public:
    enum CombinePolicy {};   // enumerators are not in the PDB facts
    enum MassChangerCategory {};   // enumerators are not in the PDB facts
    enum TriggerType {};   // enumerators are not in the PDB facts
    hkStringPtr m_name;   // 0x0
    unsigned int m_isExclusive;   // 0x8
    hknpCollisionFlags m_flags;   // 0xc
    hkEnum<hknpMaterial::TriggerType,unsigned char> m_triggerType;   // 0x10
    hkUFloat8 m_triggerManifoldTolerance;   // 0x11
    hkHalf m_dynamicFriction;   // 0x12
    hkHalf m_staticFriction;   // 0x14
    hkHalf m_restitution;   // 0x16
    hkEnum<hknpMaterial::CombinePolicy,unsigned char> m_frictionCombinePolicy;   // 0x18
    hkEnum<hknpMaterial::CombinePolicy,unsigned char> m_restitutionCombinePolicy;   // 0x19
    hkHalf m_weldingTolerance;   // 0x1a
    float m_maxContactImpulse;   // 0x1c
    float m_fractionOfClippedImpulseToApply;   // 0x20
    hkEnum<hknpMaterial::MassChangerCategory,unsigned char> m_massChangerCategory;   // 0x24
    hkHalf m_massChangerHeavyObjectFactor;   // 0x26
    hkHalf m_softContactForceFactor;   // 0x28
    hkHalf m_softContactDampFactor;   // 0x2a
    hkUFloat8 m_softContactSeperationVelocity;   // 0x2c
    hknpSurfaceVelocity* m_surfaceVelocity;   // 0x30
    hkHalf m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance;   // 0x38
    unsigned __int64 m_userData;   // 0x40
    hkBool m_isShared;   // 0x48
};
class hknpMotionProperties
{
public:
    enum FlagsEnum {};   // enumerators are not in the PDB facts
    unsigned int m_isExclusive;   // 0x0
    hkFlags<hknpMotionProperties::FlagsEnum,unsigned int> m_flags;   // 0x4
    float m_gravityFactor;   // 0x8
    float m_timeFactor;   // 0xc
    float m_maxLinearSpeed;   // 0x10
    float m_maxAngularSpeed;   // 0x14
    float m_linearDamping;   // 0x18
    float m_angularDamping;   // 0x1c
    float m_solverStabilizationSpeedThreshold;   // 0x20
    float m_solverStabilizationSpeedReduction;   // 0x24
    float m_maxDistSqrd;   // 0x28
    float m_maxRotSqrd;   // 0x2c
    float m_invBlockSize;   // 0x30
    short m_pathingUpperThreshold;   // 0x34
    short m_pathingLowerThreshold;   // 0x36
    unsigned char m_numDeactivationFrequencyPasses;   // 0x38
    unsigned char m_deactivationVelocityScaleSquare;   // 0x39
    unsigned char m_minimumPathingVelocityScaleSquare;   // 0x3a
    unsigned char m_spikingVelocityScaleThresholdSquared;   // 0x3b
    unsigned char m_minimumSpikingVelocityScaleSquared;   // 0x3c
};
class hknpModifierManager
{
public:
    struct ModifierEntries;
    struct ModifierEntry;
    // havok/source/physics/physics/dynamics/world/modifiermanager/hknpmodifiermanager.h:44  (size 0x10)
    struct ModifierEntry
    {
        hknpCollisionFlags m_enablingFlags;   // 0x0
        hknpModifier* m_modifier;   // 0x8
    };
    // havok/source/physics/physics/dynamics/world/modifiermanager/hknpmodifiermanager.h:53  (size 0x88)
    struct ModifierEntries
    {
        int m_allEnablingFlags;   // 0x0
        int m_numModifiers;   // 0x4
        hknpModifierManager::ModifierEntry m_entries[8];   // 0x8
    };
    hknpModifierManager::ModifierEntries m_modifiersPerFunction[10];   // 0x0
    hknpWeldingModifier* m_neighborWeldingModifier;   // 0x550
    hknpWeldingModifier* m_motionWeldingModifier;   // 0x558
    hknpWeldingModifier* m_triangleWeldingModifier;   // 0x560
    hknpConstraintSolver* m_constraintSolvers[8];   // 0x568
    hknpCollisionDetector* m_collisionDetectors[8];   // 0x5a8
    hkRefPtr<hknpCollisionFilter> m_collisionFilter;   // 0x5e8
    hknpCollisionFlags m_globalBodyFlags;   // 0x5f0
    unsigned char m_globalBodyFlagCounts[32];   // 0x5f4
};
class hknpShapeTagCodec : public hkReferencedObject
{
public:
    enum Type {};   // enumerators are not in the PDB facts
    hkEnum<hknpShapeTagCodec::Type,unsigned char> m_type;   // 0x10
};
template<class T0> class hkRelArray
{
public:
    unsigned short m_size;   // 0x0
    unsigned short m_offset;   // 0x2
};
class hkcdVertex : public hkVector4f
{
public:
};
struct hknpCollisionDispatchType
{
    enum Enum {};   // enumerators are not in the PDB facts
};
class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum {};   // enumerators are not in the PDB facts
    hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;   // 0x10
    unsigned char m_numShapeKeyBits;   // 0x12
    hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;   // 0x13
    float m_convexRadius;   // 0x14
    unsigned __int64 m_userData;   // 0x18
    hkRefCountedProperties* m_properties;   // 0x20
    unsigned char pad_0028[0x8];
};
class hknpConvexShape : public hknpShape
{
public:
    hkRelArray<hkcdVertex> m_vertices;   // 0x30
    unsigned char pad_0034[0xc];
};
class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face;
    // havok/source/physics/physics/collide/shape/convex/polytope/hknpconvexpolytopeshape.h:33  (size 0x4)
    struct Face
    {
        unsigned short m_firstIndex;   // 0x0
        unsigned char m_numIndices;   // 0x2
        unsigned char m_minHalfAngle;   // 0x3
    };
    hkRelArray<hkVector4f> m_planes;   // 0x40
    hkRelArray<hknpConvexPolytopeShape::Face> m_faces;   // 0x44
    hkRelArray<unsigned char> m_indices;   // 0x48
};
class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
};
struct hknpDeactivationThreadData
{
    hkBitField m_solverVelOkToDeactivate;   // 0x0
    unsigned char pad_0018[0x8];
};
class hknpSolverStepInfo
{
public:
    hkPadSpu<hkBlockStreamAllocator *> m_tempAllocator;   // 0x0
    hkPadSpu<hkBlockStreamAllocator *> m_heapAllocator;   // 0x8
    hknpSimulationContext* m_simulationContext;   // 0x10
    hknpSolverData* m_solverData;   // 0x18
    hkPadSpu<hkBool> m_updateBodiesOnLastSubIntegrationStep;   // 0x20
    hkPadSpu<hknpSolverInfo const *> m_solverInfo;   // 0x28
    hkPadSpu<hknpSpaceSplitter const *> m_spaceSplitter;   // 0x30
    hkPadSpu<hkIntSpaceUtil const *> m_intSpaceUtil;   // 0x38
    hkPadSpu<hknpIdxRange *> m_motionGridEntriesStart;   // 0x40
    hkPadSpu<hknpBody *> m_bodies;   // 0x48
    hkPadSpu<hknpMotion *> m_motions;   // 0x50
    hkPadSpu<hknpBodyQuality const *> m_qualities;   // 0x58
    hkPadSpu<hknpSolverVelocity *> m_solverVelocities;   // 0x60
    hkPadSpu<hknpConstraint const *> m_constraints;   // 0x68
    hkPadSpu<hknpCsAbstractJacGrid *> m_jacGrids[3];   // 0x70
    hkPadSpu<hknpSolverSumVelocity *> m_solverSumVelocities;   // 0x88
    hkPadSpu<hknpDeactivationState *> m_deactivationStates;   // 0x90
    hkPadSpu<hknpMotionProperties const *> m_motionProperties;   // 0x98
    hkPadSpu<unsigned int> m_numMotionProperties;   // 0xa0
    hkPadSpu<hknpBodyId const *> m_dynamicBodyIds;   // 0xa8
    hkPadSpu<unsigned int> m_numDynamicBodyIds;   // 0xb0
    hkPadSpu<unsigned int *> m_numBodyChunksUpdated;   // 0xb8
    unsigned int m_numBodyChunksUpdatedVar;   // 0xc0
    unsigned char pad_00c4[0xc];
};
class hknpDeactivationStepInfo
{
public:
    hkUnionFind* m_unionFind;   // 0x0
    hkFixedArray<int>* m_buffer;   // 0x8
    hknpDeactivationThreadData m_data[12];   // 0x10
    int m_numBodies;   // 0x190
    int m_numThreads;   // 0x194
    bool m_canAddEdges;   // 0x198
};
struct hknpIdxRange
{
    int m_start;   // 0x0
    int m_numElements;   // 0x4
};
struct hknpSpaceSplitterData
{
    class Int64Vector4;
    // Havok/physics/physics/dynamics/simulation/spacesplitter/hknpspacesplitter.h:139  (size 0x20)
    class Int64Vector4
    {
    public:
        __int64 m_values[4];   // 0x0
    };
    hknpSpaceSplitterData::Int64Vector4 m_cellCenter[16];   // 0x0
};
class hkThreadLocalBlockStreamAllocator
{
public:
    int m_threadId;   // 0x0
    hkPadSpu<hkBlockStreamAllocator *> m_blockStreamAllocator;   // 0x8
    hkPadSpu<int> m_numFreeBlocks;   // 0x10
    hkBlockStreamBase::Block* m_freeBlocks[8];   // 0x18
};
class hkBlockStreamAllocator : public hkReferencedObject
{
public:
};
namespace hkBlockStreamBase {
    // havok/source/common/base/container/blockstream/hkblockstreambaseblock.h:21  (size 0x1000)
    struct Block
    {
        unsigned int m_numElementsAndBytesUsed;   // 0x0
        int m_blockIndexInStream;   // 0x4
        hkBlockStreamBase::Block* m_next;   // 0x8
        hkBlockStreamAllocator* m_allocator;   // 0x10
        hkBlockStreamBase::Stream* m_blockStream;   // 0x18
        unsigned char m_data[4064];   // 0x20
    };
}
class hkSecondaryCommandDispatcher : public hkReferencedObject
{
public:
};
class hkBlockStreamCommandWriter : public hkSecondaryCommandDispatcher
{
public:
    hkBlockStream<hkCommand>::Writer m_writer;   // 0x10
};
template<class T0> class hknpGrid
{
public:
    hkArray<T0,hkContainerHeapAllocator> m_entries;   // 0x0
};
class hknpCommandGrid : public hknpGrid<hkBlockStreamBase::LinkedRange>
{
public:
};
class hknpModifierSharedData
{
public:
    hkPadSpu<hkBlockStream<char> *> m_lastFrameContactData;   // 0x0
    hkPadSpu<hknpSpaceSplitter *> m_spaceSplitter;   // 0x8
    hkPadSpu<unsigned int> m_spaceSplitterSize;   // 0x10
    hkPadSpu<hknpSolverInfo const *> m_solverInfo;   // 0x18
    hkSimdFloat32 m_collisionTolerance;   // 0x20
};
class hknpSpaceSplitter : public hkBaseObject
{
public:
    struct Link;
    hkArray<hknpSpaceSplitter::Link,hkContainerHeapAllocator> m_linksSortedForMultithreadedSolving;   // 0x8
    hkPadSpu<unsigned int> m_type;   // 0x18
    hkPadSpu<int> m_numGridCells;   // 0x1c
    hkPadSpu<int> m_numLinks;   // 0x20
};
struct hknpCdBodyBase
{
    const hknpBody* m_body;   // 0x0
    const hknpBodyQuality* m_quality;   // 0x8
    const hknpMotion* m_motion;   // 0x10
    const hknpShape* m_rootShape;   // 0x18
    const hknpMaterial* m_material;   // 0x20
    unsigned int m_shapeKey;   // 0x28
};
struct hknpCdBody : public hknpCdBodyBase
{
    const hknpShape* m_leafShape;   // 0x30
    const hkTransformf* m_transform;   // 0x38
};
struct hkAabb16
{
    unsigned short m_min[3];   // 0x0
    unsigned short m_key;   // 0x6
    unsigned short m_max[3];   // 0x8
    unsigned short m_key1;   // 0xe
};
struct hknpBodyQualityId : public hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>
{
    hknpBodyQualityId() {}
    explicit hknpBodyQualityId(int value) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(value) {}
    hknpBodyQualityId(const hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>& handle) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(handle) {}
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
    enum SpuFlagsEnum {};   // enumerators are not in the PDB facts
    hkTransformf m_transform;   // 0x0
    hknpCollisionFlags m_flags;   // 0x40
    unsigned int m_collisionFilterInfo;   // 0x44
    const hknpShape* m_shape;   // 0x48
    hkAabb16 m_aabb;   // 0x50
    hknpBodyId m_id;   // 0x60
    hknpBodyId m_nextAttachedBodyId;   // 0x64
    hknpMotionId m_motionId;   // 0x68
    unsigned int m_broadPhaseId;   // 0x6c
    hknpMaterialId m_materialId;   // 0x70
    hknpBodyQualityId m_qualityId;   // 0x72
    unsigned char m_timAngle;   // 0x73
    unsigned short m_maxTimDistance;   // 0x74
    unsigned short m_maxContactDistance;   // 0x76
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;   // 0x78
    hkHalf m_radiusOfComCenteredBoundingSphere;   // 0x7c
    hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;   // 0x7e
    unsigned char m_shapeSizeDiv16;   // 0x7f
    hkPackedUnitVector<4> m_motionToBodyRotation;   // 0x80
    unsigned __int64 m_userData;   // 0x88
};
struct hknpMotionPropertiesId : public hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>
{
    hknpMotionPropertiesId() {}
    explicit hknpMotionPropertiesId(int value) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(value) {}
    hknpMotionPropertiesId(const hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(handle) {}
};
class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;   // 0x0
    hkQuaternionf m_orientation;   // 0x10
    hkHalf m_inverseInertia[4];   // 0x20
    hknpBodyId m_firstAttachedBodyId;   // 0x28
    hkHandle<unsigned int,2147483647,hknpSolverIdDiscriminant> m_solverId;   // 0x2c
    hkHalf m_linearVelocityCage[3];   // 0x30
    hkHalf m_integrationFactor;   // 0x36
    hknpMotionPropertiesId m_motionPropertiesId;   // 0x38
    hkHalf m_maxLinearAccelerationDistancePerStep;   // 0x3a
    hkHalf m_maxRotationToPreventTunneling;   // 0x3c
    unsigned char m_cellIndex;   // 0x3e
    unsigned char m_spaceSplitterWeight;   // 0x3f
    hkVector4f m_linearVelocity;   // 0x40
    hkVector4f m_angularVelocity;   // 0x50
    hkVector4f m_previousStepLinearVelocity;   // 0x60
    hkVector4f m_previousStepAngularVelocity;   // 0x70
};
struct hkcdManifold4
{
    int m_numPoints;   // 0x0
    float m_minimumDistance;   // 0x4
    hkVector4f m_normal;   // 0x10
    hkVector4f m_weldNormal;   // 0x20
    float m_distances[4];   // 0x30
    hkVector4f m_positions[4];   // 0x40
};
struct hknpManifoldBase : public hkcdManifold4
{
    enum ManifoldType {};   // enumerators are not in the PDB facts
};
template<int V0> struct hknpPaddedManifold : public hknpManifoldBase
{
    hkVector4f m_gskPosition;   // 0x80
    hkEnum<hknpManifoldBase::ManifoldType,unsigned char> m_manifoldType;   // 0x90
    unsigned char m_useIncreasedIterations;   // 0x91
    unsigned char m_isNewSurface;   // 0x92
    unsigned char m_isNewManifold;   // 0x93
    int m_numVerticesOfQuad;   // 0x94
    const hknpMaterial* m_materialB;   // 0x98
    unsigned int m_shapeKeyA;   // 0xa0
    unsigned int m_shapeKeyB;   // 0xa4
    hknpManifoldCollisionCache* m_collisionCache;   // 0xa8
    hknpManifoldCollisionCache* m_collisionCacheInMainMemory;   // 0xb0
    hkVector4f m_comAOffset;   // 0xc0
    hkVector4f m_comBOffset;   // 0xd0
    hkVector4f m_invInertiaAndMassFactorA;   // 0xe0
    hkVector4f m_invInertiaAndMassFactorB;   // 0xf0
};
struct hknpManifold : public hknpPaddedManifold<0>
{
};
struct hkPackedUnitVector8
{
    unsigned int m_packed;   // 0x0
};
namespace hkcdGsk {
    // havok/source/geometry/internal/algorithms/gsk/hkcdgskdata.h:21  (size 0x5)
    struct Cache
    {
        unsigned char m_vertexIds[4];   // 0x0
        unsigned char m_dimAb;   // 0x4
    };
}
struct hknpCollisionCacheType
{
    enum Enum {};   // enumerators are not in the PDB facts
};
struct hknpCollisionCache
{
    hknpBodyId m_bodyA;   // 0x0
    hknpBodyId m_bodyB;   // 0x4
    hkEnum<hknpCollisionCacheType::Enum,unsigned char> m_type;   // 0x8
    unsigned char m_sizeDiv16;   // 0x9
    __declspec(align(2)) unsigned char m_scratch[0x2];   // 0xa: unnamed type in the PDB (no record); its bytes up to the next field
    unsigned short m_linearTim;   // 0xc
    hkFlags<hknpBodyQuality::FlagsEnum,unsigned short> m_qualityFlagsOrTriggerFlags;   // 0xe
};
struct hknpGskCollisionCache : public hknpCollisionCache
{
    hkcdGsk::Cache m_gskCache;   // 0x10
    unsigned char m_propertyKeysUsed;   // 0x15
    hknpMaterialId m_shapeBmaterialId;   // 0x16
    unsigned int m_propertyOffsets;   // 0x18
    hkPackedUnitVector8 m_separatingNormal;   // 0x1c
};
struct hknpManifoldSolverInfo
{
    enum FlagsEnum {};   // enumerators are not in the PDB facts
    hkHalf m_frictionRhsMultiplier;   // 0x0
    unsigned char m_manifoldIndex;   // 0x2
    hkFlags<hknpManifoldSolverInfo::FlagsEnum,unsigned char> m_flags;   // 0x3
};
struct hknpManifoldCollisionCache : public hknpGskCollisionCache
{
    hknpManifoldSolverInfo m_manifoldSolverInfo;   // 0x20
    hknpCollisionFlags m_collisionFlags;   // 0x24
    hkBlockStreamBase::Block* m_contactJacobianBlock;   // 0x28
    unsigned short m_contactJacobianOffset;   // 0x30
    hkHalf m_friction;   // 0x32
    hkHalf m_staticFrictionExtra;   // 0x34
    hkHalf m_restitution;   // 0x36
    hkHalf m_maxImpulse;   // 0x38
    unsigned char m_fractionOfClippedImpulseToApply;   // 0x3a
    unsigned char m_numContactPoints;   // 0x3b
    __declspec(align(4)) unsigned char m_scratch2[0x4];   // 0x3c: unnamed type in the PDB (no record); its bytes up to the next field
    hkVector4f m_integratedFrictionRhs;   // 0x40
};



// src: reconstructed from the PDB line map of hknpSoftContactModifier.cpp (no SDK body for hknp in the 2014 tree)
void hknpSoftContactModifier::manifoldProcessCallback(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB, hknpManifold* __restrict manifold)
{
    hknpManifoldCollisionCache* cache = manifold->m_collisionCache;
    const unsigned char* base = (const unsigned char*)cache;

    const float* factorPtr = 0;
    if (cache->m_propertyKeysUsed & 4)
    {
        const int po = (cache->m_propertyOffsets >> 8) & 0xf;
        const int idx = po + base[0xb] * 4;
        factorPtr = (const float*)(base + idx * 4);
    }
    hkVector4f zero; zero.setZero();
    hkVector4f factor; factor.setAll(*factorPtr);

    const int flag = ((const hknpGskCollisionCache*)(const void*)manifold->m_collisionCache)->m_propertyKeysUsed & 1;
    const int off = ((((cache->m_propertyOffsets & 0xf) * 4 + 15) & ~15) * (1 - flag)) + ((base[0xb] + flag * 4) << 4);
    const int off2 = ((cache->m_numContactPoints + 3) & ~3) * 4;
    float* out = (float*)(base + off + off2);

    const int numPoints = manifold->m_numPoints;
    for (int i = 0; i < numPoints; i += 4)
    {
        hkVector4f d; d.load<4>(&manifold->m_distances[i]);
        d.addMul(sharedData.m_solverInfo->m_deltaTime, factor);
        hkVector4f c; c.load<4>(&out[i]);
        c.setMin(c, zero);
        c.setMin(c, d);
        c.store<4>(&out[i]);
    }
}
}   // namespace f4m_14177f5d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14177f6b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14177f6b0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpSimulationThreadContext;
struct hknpCdBodyBase;

struct hknpSolverInfo
{
    float m_tau;
    float m_frictionTau;
    char pad08[8];
    hkSimdFloat32 m_damping;
    hkSimdFloat32 m_deltaTime;
};

struct hknpStreamContactJacobian
{
    hkUint8 m_type;
    hkUint8 m_flags;
    hkUint8 m_numPoints;
};

struct hknpManifoldCollisionCache
{
    char pad00[0xb];
    hkUint8 m_sizeInQuads;
    char pad0c[9];
    hkUint8 m_propertyFlags;
    char pad16[2];
    hkUint32 m_propertyLayout;
    char pad1c[0x1f];
    hkUint8 m_numContactPoints;

    float* getSoftContactProperty()
    {
        float* result = 0;
        if (m_propertyFlags & 4)
        {
            const int offset = (m_sizeInQuads * 4 + ((m_propertyLayout >> 8) & 0xf)) * int(sizeof(float));
            result = (float*)((char*)this + offset);
        }
        return result;
    }

    char* getPropertyBufferEnd()
    {
        const int hasExtra = m_propertyFlags & 1;
        const int propertySize = ((m_propertyLayout & 0xf) * int(sizeof(float)) + 15) & ~15;
        const int offset = (m_sizeInQuads + hasExtra * 4) * 16 + propertySize * (1 - hasExtra);
        return (char*)this + offset;
    }

    float* getPreviousDistances()
    {
        const int numPointsAligned = (m_numContactPoints + 3) & ~3;
        return (float*)(getPropertyBufferEnd() + numPointsAligned * int(sizeof(float)));
    }
};

void FUN_1416550c0(void* dst, int value, int numBytes);

struct hknpStreamContactJacobianUtil
{
    static void calcDistances(const hknpStreamContactJacobian* jac, const hknpSolverInfo& solverInfo,
        float* __restrict distancesOut);
    static void setDistances(const hknpSolverInfo& solverInfo, const float* distances,
        hknpStreamContactJacobian* __restrict jac);
};

class hknpModifier
{
public:
    virtual ~hknpModifier() {}
};

class hknpSoftContactModifier : public hknpModifier
{
public:
    virtual void postContactJacobianReused(const hknpSimulationThreadContext& tl, const hknpSolverInfo& solverInfo,
        const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB, hknpManifoldCollisionCache* mcc,
        hknpStreamContactJacobian* jac);
};

// src: PC_PDB_2019 0x14177f6b0
void hknpSoftContactModifier::postContactJacobianReused(const hknpSimulationThreadContext& tl,
    const hknpSolverInfo& solverInfo, const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB,
    hknpManifoldCollisionCache* mcc, hknpStreamContactJacobian* jac)
{
    hkSimdFloat32 softness;
    softness.setFromFloat(*mcc->getSoftContactProperty());
    hkVector4f zero;
    zero.setZero();
    float* __restrict previousDistances = mcc->getPreviousDistances();

    __declspec(align(16)) float distanceBuffer[4];
    FUN_1416550c0(distanceBuffer, 0, sizeof(distanceBuffer));
    hknpStreamContactJacobianUtil::calcDistances(jac, solverInfo, distanceBuffer);


    const int numPoints = jac->m_numPoints;
    for (int i = 0; i < numPoints; i += 4)
    {
        hkVector4f dist;
        dist.load<4>(&distanceBuffer[i]);
        hkVector4f prev;
        prev.load<4>(&previousDistances[i]);
        hkVector4f limit;
        limit.setAll(solverInfo.m_deltaTime * softness);
        limit.add(dist);
        limit.add(prev);
        hkVector4f newPrev;
        newPrev.setMin(prev, zero);
        newPrev.setMin(newPrev, limit);
        newPrev.store<4>(&previousDistances[i]);
        hkVector4f delta;
        delta.setSub(newPrev, prev);
        dist.sub(delta);
        dist.store<4>(&distanceBuffer[i]);
    }

    hknpStreamContactJacobianUtil::setDistances(solverInfo, distanceBuffer, jac);
}
}   // namespace f4m_14177f6b0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14177fa30
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14177fa30 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpSimulationThreadContext;
struct hknpSolverInfo;
class hknpMotion;

class hknpSurfaceVelocity : public hkReferencedObject
{
public:
    virtual void calcSurfaceVelocity(const hkVector4f&, const hkVector4f&,
        const hkTransformf&, hkVector4f*, hkVector4f*) const = 0;
};

class hknpMaterial
{
public:
    hkStringPtr name;
    hkUint32 isExclusive;
    hkUint32 flags;
    hkUint8 triggerType;
    hkUFloat8 triggerManifoldTolerance;
    hkHalf dynamicFriction;
    hkHalf staticFriction;
    hkHalf restitution;
    hkUint8 frictionCombinePolicy;
    hkUint8 restitutionCombinePolicy;
    hkHalf weldingTolerance;
    float maxContactImpulse;
    float fractionOfClippedImpulseToApply;
    hkUint8 massChangerCategory;
    hkHalf massChangerHeavyObjectFactor;
    hkHalf softContactForceFactor;
    hkHalf softContactDampFactor;
    hkUFloat8 softContactSeperationVelocity;
    hkRefPtr<hknpSurfaceVelocity> surfaceVelocity;
};

class hknpBody
{
public:
    hkTransformf transform;
};

struct hknpCdBodyBase
{
    const hknpBody* body;
    const void* uiUnknown08; // meaning unknown
    const hknpMotion* motion;
    const void* uiUnknown18; // meaning unknown
    const hknpMaterial* material;
};

struct hkcdManifold4
{
    int numPoints;
    hkVector4f normal;
    hkVector4f uiUnknown20; // meaning unknown
    hkVector4f distances;
    hkVector4f positions[4];
};

// src: PC_PDB_2019 0x14177fa30
void computeSurfaceVelocity(const hknpSimulationThreadContext& tl, const hknpSolverInfo& solverInfo,
    const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB, const hkcdManifold4& manifold,
    hkVector4f& linVel4, hkVector4f& angVel4)
{
    hkVector4f pivot = manifold.positions[0];
    for (int i = 1; !(manifold.numPoints <= i); ++ i)
    {
        pivot.add(manifold.positions[i]);
    }
    pivot.mul(hkVector4f::getConstant(hkVectorConstant(HK_QUADREAL_INV_0 + manifold.numPoints)));
    linVel4.setZero();
    angVel4.setZero();
    if (nullptr !=(cdBodyB.material->surfaceVelocity))
    {
        cdBodyB.material->surfaceVelocity->calcSurfaceVelocity(pivot, manifold.normal, cdBodyB.body->transform, & linVel4, & angVel4);
        linVel4.setNeg < 4 >(linVel4);
        angVel4.setNeg < 4 >(angVel4);
    }
    if (cdBodyA.material->surfaceVelocity)
    {
        hkVector4f l, a;
        cdBodyA.material->surfaceVelocity->calcSurfaceVelocity(pivot, manifold.normal, cdBodyA.body->transform, & l, & a);
        linVel4.add(l);
        hkVector4f tv = angVel4;
        angVel4 = a;
        angVel4.add(tv);
    }
}
}   // namespace f4m_14177fa30
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14177ff80
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14177ff80 {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x14177ff80); timer idiom from work/1414c4cb0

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
template<class T0> class hkRelArray;
template<class T0> class hknpGrid;
template<int V0> struct hknpPaddedManifold;
template<class T0> class hkFixedArray;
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
class hkCriticalSection;
class hkIntSpaceUtil;
struct hkPackedUnitVector8;
class hkPrimaryCommandDispatcher;
class hkRefCountedProperties;
class hkSecondaryCommandDispatcher;
struct hkSignal;
struct hkSlot;
class hkThreadLocalBlockStreamAllocator;
class hkUnionFind;
namespace hkcdGsk {
    struct Cache;
}
struct hkcdManifold4;
class hkcdVertex;
class hknpActionManager;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
class hknpBodyManager;
class hknpBodyQuality;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhase;
class hknpBroadPhaseConfig;
struct hknpCdBody;
struct hknpCdBodyBase;
struct hknpCollisionCache;
class hknpCollisionCacheManager;
struct hknpCollisionCacheType;
class hknpCollisionDetector;
struct hknpCollisionDispatchType;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
struct hknpCollisionFlags;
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
class hknpConvexPolytopeShape;
class hknpConvexShape;
class hknpCsAbstractJacGrid;
struct hknpCsContactJacInjector;
class hknpDeactivationManager;
struct hknpDeactivationState;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
class hknpEventDispatcher;
struct hknpGskCollisionCache;
struct hknpIdxRange;
class hknpInplaceTriangleShape;
class hknpInternalCommandProcessor;
struct hknpManifold;
struct hknpManifoldBase;
struct hknpManifoldCollisionCache;
struct hknpManifoldSolverInfo;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
class hknpModifier;
class hknpModifierManager;
class hknpModifierSharedData;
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
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpShape;
class hknpShapeManager;
class hknpShapeTagCodec;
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
class hknpTriangleWeldingModifier;
class hknpWeldingModifier;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
class hknpBodyQuality
{
public:
    enum FlagsEnum {};   // enumerators are not in the PDB facts
    int m_priority;   // 0x0
    hkFlags<hknpBodyQuality::FlagsEnum,unsigned int> m_supportedFlags;   // 0x4
    hkFlags<hknpBodyQuality::FlagsEnum,unsigned int> m_requestedFlags;   // 0x8
    float m_contactCachingRelativeMovementThreshold;   // 0xc
};
class hknpWeldingModifier
{
public:
    struct WeldingInfo;
    // havok/source/physics/physics/dynamics/modifier/hknpmodifier.h:259  (size 0x4)
    struct WeldingInfo
    {
        hkFlags<hknpBodyQuality::FlagsEnum,unsigned int> m_qualityFlags;   // 0x0
    };
    virtual ~hknpWeldingModifier();   // the vptr at 0 (declared only)
};
class hknpTriangleWeldingModifier : public hknpWeldingModifier
{
public:
    virtual void postMeshCollideCallback(hknpSimulationThreadContext const & tl, hknpModifierSharedData const & sharedData, hknpWeldingModifier::WeldingInfo const & wInfo, hknpCdBody const & cdBodyA, hknpCdBodyBase const & cdBodyB, hknpManifold * __restrict manifolds, int numManifolds);   // the target
};
namespace hkBlockStreamBase {
    // havok/source/common/base/container/blockstream/hkblockstreambasestream.h:28  (size 0x100)
    class Stream
    {
    public:
        hkBlockStreamAllocator* m_allocator;   // 0x0
        int m_numTotalElements;   // 0x8
        hkBlockStreamBase::Stream* m_blockStreamPpu;   // 0x10
        hkBool m_partiallyFreed;   // 0x18
        hkBool m_zeroNewBlocks;   // 0x19
        hkBool m_isLocked;   // 0x1a
        hkBool m_spuWronglySentConsumedBlockStreamBack;   // 0x1b
        hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;   // 0x20
    };
}
namespace hkBlockStreamBase {
    // havok/source/common/base/container/blockstream/hkblockstreambaseiterators.h:128  (size 0x28)
    class Writer
    {
    public:
        hkBlockStreamBase::Stream* m_blockStream;   // 0x0
        hkBlockStreamBase::Block* m_currentBlock;   // 0x8
        int m_currentByteLocation;   // 0x10
        int m_currentBlockNumElems;   // 0x14
        hkThreadLocalBlockStreamAllocator* m_tlAllocator;   // 0x18
        hkBool m_finalized;   // 0x20
        int m_accessSize;   // 0x24
    };
}
template<> class hkBlockStream<hkCommand> : public hkBlockStreamBase::Stream
{
public:
    class Writer;
    // havok/source/common/base/container/blockstream/hkblockstream.h:52  (size 0x28)
    class Writer : public hkBlockStreamBase::Writer
    {
    public:
    };
};
namespace hkBlockStreamBase {
    // havok/source/common/base/container/blockstream/hkblockstreambaserange.h:23  (size 0x10)
    class Range
    {
    public:
        hkBlockStreamBase::Block* m_startBlock;   // 0x0
        unsigned short m_startByteLocation;   // 0x8
        unsigned short m_startBlockNumElements;   // 0xa
        int m_numElements;   // 0xc
    };
}
namespace hkBlockStreamBase {
    // havok/source/common/base/container/blockstream/hkblockstreambaserange.h:80  (size 0x20)
    class LinkedRange : public hkBlockStreamBase::Range
    {
    public:
        hkBlockStreamBase::LinkedRange* m_next;   // 0x10
        unsigned char pad_0018[0x8];
    };
}
class hkCommand
{
public:
    enum PrimaryType {};   // enumerators are not in the PDB facts
    unsigned short m_sizePaddedTo16;   // 0x0
    unsigned char m_filterBits;   // 0x2
    hkEnum<hkCommand::PrimaryType,unsigned char> m_primaryType;   // 0x3
    unsigned short m_secondaryType;   // 0x4
};
struct hknpContactSolverType
{
    enum Enum {};   // enumerators are not in the PDB facts
};
class hknpInplaceTriangleShape
{
public:
    unsigned char m_buffer[240];   // 0x0
};
class hknpSimulationThreadContext
{
public:
    hkPadSpu<hknpWorld *> m_world;   // 0x0
    hkPadSpu<hknpBodyQuality const *> m_qualities;   // 0x8
    hkPadSpu<unsigned int> m_numQualities;   // 0x10
    hkPadSpu<hknpMaterial const *> m_materials;   // 0x18
    hkPadSpu<unsigned int> m_numMaterials;   // 0x20
    hkPadSpu<hknpMotionProperties const *> m_motionProperties;   // 0x28
    hkPadSpu<hknpModifierManager *> m_modifierManager;   // 0x30
    hkPadSpu<hknpShapeTagCodec const *> m_shapeTagCodec;   // 0x38
    hknpContactSolverType::Enum m_contactSolverType;   // 0x40
    unsigned char pad_0044[0xc];
    hknpInplaceTriangleShape m_triangleShapePrototype0;   // 0x50
    hknpInplaceTriangleShape m_triangleShapePrototype1;   // 0x140
    hkPadSpu<hknpTriangleShape *> m_triangleShapePrototypes[2];   // 0x230
    hkPadSpu<hknpDeactivationThreadData *> m_deactivationData;   // 0x240
    hkPadSpu<hknpSolverStepInfo *> m_solverStepInfo;   // 0x248
    hkPadSpu<hknpDeactivationStepInfo *> m_deactivationStepInfo;   // 0x250
    hkPadSpu<hknpGrid<hknpIdxRange> *> m_cellIdxToGlobalSolverId;   // 0x258
    hkPadSpu<hknpSpaceSplitterData *> m_spaceSplitterData;   // 0x260
    hkPadSpu<bool> m_useHeapMemoryForJacobians;   // 0x268
    hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_tempAllocator;   // 0x270
    hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_heapAllocator;   // 0x278
    hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_jacobianAllocator;   // 0x280
    hknpCsContactJacInjector* m_jacInjectors[3];   // 0x288
    hkBlockStream<hkCommand> m_commandBlockStream;   // 0x2a0
    hkPadSpu<hkBlockStreamCommandWriter *> m_commandWriter;   // 0x3a0
    hkPadSpu<hknpCommandGrid *> m_commandGrid;   // 0x3a8
    hkBlockStreamBase::LinkedRange m_currentGridEntryRange;   // 0x3b0
    int m_currentGridEntryDebug;   // 0x3d0
    unsigned char pad_03d4[0xc];
};
template<class T0> struct hkBitFieldStorage
{
    T0 m_words;   // 0x0
    int m_numBits;   // 0x10
};
template<class T0> class hkBitFieldBase
{
public:
    T0 m_storage;   // 0x0
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
};
template<> class hkBlockStream<char> : public hkBlockStreamBase::Stream
{
public:
};
class hkIntSpaceUtil
{
public:
    hkVector4f m_bitOffsetLow;   // 0x0
    hkVector4f m_bitOffsetHigh;   // 0x10
    hkVector4f m_bitScale;   // 0x20
    hkVector4f m_bitScaleInv;   // 0x30
    hkAabb m_aabb;   // 0x40
};
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
    explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
    hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
class hknpBodyManager
{
public:
    struct PropertyBuffer;
    struct ScheduledBodyChange;
    hknpWorld* m_world;   // 0x0
    hknpMotionManager* m_motionManager;   // 0x8
    hkArray<hknpBody,hkContainerHeapAllocator> m_bodies;   // 0x10
    hkBool m_bodyBufferIsUserOwned;   // 0x20
    hknpBodyId m_firstFreeBodyId;   // 0x24
    hkArray<hkAabb16,hkContainerHeapAllocator> m_previousAabbs;   // 0x28
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_bodyNames;   // 0x38
    hkMap<unsigned short,hknpBodyManager::PropertyBuffer *,hkMapOperations<unsigned short>,hkContainerHeapAllocator> m_propertyMap;   // 0x48
    unsigned int m_numAllocatedBodies;   // 0x58
    unsigned int m_numMarkedBodies;   // 0x5c
    unsigned int m_peakBodyIndex;   // 0x60
    hkArray<hknpBodyId,hkContainerHeapAllocator> m_activeBodyIds;   // 0x68
    hkArray<unsigned char,hkContainerHeapAllocator> m_bodyIdToCellIndexMap;   // 0x78
    hkArray<hknpBodyManager::ScheduledBodyChange,hkContainerHeapAllocator> m_scheduledBodyChanges;   // 0x88
    hkArray<unsigned int,hkContainerHeapAllocator> m_scheduledBodyChangeIndices;   // 0x98
    hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsActive;   // 0xa8
    hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsInactive;   // 0xb8
};
class hknpConstraintManager
{
public:
    hknpWorld* m_world;   // 0x0
    hknpConstraint* m_constraintBuffer;   // 0x8
    unsigned int m_capacity;   // 0x10
    hkBool m_constraintBufferIsUserOwned;   // 0x14
    hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstDestroyedConstraintId;   // 0x18
    hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstFreeConstraintId;   // 0x1c
    unsigned int m_numAllocatedConstraints;   // 0x20
    unsigned int m_numDestroyedConstraints;   // 0x24
    hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_peakConstraintId;   // 0x28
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
    hknpBodyManager* m_bodyManager;   // 0x0
    hkArray<hknpMotion,hkContainerHeapAllocator> m_motions;   // 0x8
    hkBool m_motionBufferIsUserOwned;   // 0x18
    hknpMotionId m_firstFreeMotionId;   // 0x1c
    hknpMotionId m_firstMarkedMotionId;   // 0x20
    unsigned int m_numAllocatedMotions;   // 0x24
    unsigned int m_numMarkedMotions;   // 0x28
    unsigned int m_peakMotionIndex;   // 0x2c
    hkArray<hknpMotionManager::CellData,hkContainerHeapAllocator> m_activeMotionGrid;   // 0x30
    hkBool m_isLocked;   // 0x40
};
class hknpShapeManager
{
public:
    struct MutableShapeInfo;
    hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_mutableShapeInfos;   // 0x0
    hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_freeMutableShapeInfos;   // 0x10
    hkBool m_isAnyShapeMutated;   // 0x20
};
struct hknpSolverInfo
{
    float m_tau;   // 0x0
    float m_frictionTau;   // 0x4
    hkSimdFloat32 m_damping;   // 0x10
    hkSimdFloat32 m_deltaTime;   // 0x20
    hkSimdFloat32 m_invDeltaTime;   // 0x30
    hkSimdFloat32 m_subStepDeltaTime;   // 0x40
    hkSimdFloat32 m_subStepInvDeltaTime;   // 0x50
    hkSimdFloat32 m_distanceToLinearTim;   // 0x60
    hkSimdFloat32 m_linearTimToDistance;   // 0x70
    hkSimdFloat32 m_collisionTolerance;   // 0x80
    hkSimdFloat32 m_unitScale;   // 0x90
    hkSimdFloat32 m_collisionAccuracy;   // 0xa0
    float m_maxApproachSpeedForHighQualitySolver;   // 0xb0
    int m_numSteps;   // 0xb4
    float m_invNumSteps;   // 0xb8
    int m_numMicroSteps;   // 0xbc
    float m_invNumMicroSteps;   // 0xc0
    float m_nominalGravityLength;   // 0xc4
    float m_expectedDeltaTime;   // 0xc8
    unsigned int m_stepSolveCount;   // 0xcc
    hkVector4f m_globalAccelerationPerSubStep;   // 0xd0
    hkVector4f m_globalAccelerationPerStep;   // 0xe0
    hkVector4f m_integrateVelocityFactor;   // 0xf0
    hkVector4f m_invIntegrateVelocityFactor;   // 0x100
    hkSimdFloat32 m_rhsFactor;   // 0x110
    hkSimdFloat32 m_frictionRhsFactor;   // 0x120
    float m_dampDivTau;   // 0x130
    float m_tauDivDamp;   // 0x134
    float m_dampDivFrictionTau;   // 0x138
    float m_frictionTauDivDamp;   // 0x13c
};
struct _RTL_CRITICAL_SECTION
{
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;   // 0x0
    long LockCount;   // 0x8
    long RecursionCount;   // 0xc
    void* OwningThread;   // 0x10
    void* LockSemaphore;   // 0x18
    unsigned __int64 SpinCount;   // 0x20
};
class hkCriticalSection
{
public:
    _RTL_CRITICAL_SECTION m_section;   // 0x0
};
class hknpThreadSafetyCheck
{
public:
    struct State;
    // havok/source/physics/physics/base/threadsafetycheck/hknpthreadsafetycheck.h:89  (size 0x4)
    struct State
    {
        unsigned int m_numReaders : 5;   // 0x0
        unsigned int m_numWriters : 3;
        unsigned int m_writerThreadId : 24;
    };
    hknpThreadSafetyCheck::State m_state;   // 0x0
    hkCriticalSection m_criticalSection;   // 0x8
    hkBool m_enabled;   // 0x30
};
struct hknpWorldCinfo
{
    enum LeavingBroadPhaseBehavior {};   // enumerators are not in the PDB facts
    enum SimulationType {};   // enumerators are not in the PDB facts
    int m_bodyBufferCapacity;   // 0x0
    hknpBody* m_userBodyBuffer;   // 0x8
    int m_motionBufferCapacity;   // 0x10
    hknpMotion* m_userMotionBuffer;   // 0x18
    int m_constraintBufferCapacity;   // 0x20
    hknpConstraint* m_userConstraintBuffer;   // 0x28
    hkBlockStreamAllocator* m_persistentStreamAllocator;   // 0x30
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;   // 0x38
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;   // 0x40
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;   // 0x48
    hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;   // 0x50
    int m_numSplitterCells;   // 0x54
    hkVector4f m_gravity;   // 0x60
    hkBool m_enableContactCaching;   // 0x70
    hkBool m_mergeEventsBeforeDispatch;   // 0x71
    hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;   // 0x72
    hkAabb m_broadPhaseAabb;   // 0x80
    hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;   // 0xa0
    hkRefPtr<hknpCollisionFilter> m_collisionFilter;   // 0xa8
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;   // 0xb0
    float m_collisionTolerance;   // 0xb8
    float m_relativeCollisionAccuracy;   // 0xbc
    hkBool m_enableWeldingForDefaultObjects;   // 0xc0
    hkBool m_enableWeldingForCriticalObjects;   // 0xc1
    float m_solverTau;   // 0xc4
    float m_solverDamp;   // 0xc8
    int m_solverIterations;   // 0xcc
    int m_solverMicrosteps;   // 0xd0
    float m_defaultSolverTimestep;   // 0xd4
    float m_maxApproachSpeedForHighQualitySolver;   // 0xd8
    hkBool m_enableDeactivation;   // 0xdc
    hkBool m_deleteCachesOnDeactivation;   // 0xdd
    int m_largeIslandSize;   // 0xe0
    hkBool m_enableSolverDynamicScheduling;   // 0xe4
    hknpContactSolverType::Enum m_contactSolverType;   // 0xe8
    float m_unitScale;   // 0xec
    hkBool m_applyUnitScaleToStaticConstants;   // 0xf0
};
template<class T0, class T1, int V2> class hkPtrAndInt
{
public:
    unsigned __int64 m_ptrAndInt;   // 0x0
};
struct hkSlot
{
    virtual ~hkSlot();   // the vptr at 0 (declared only)
    hkPtrAndInt<hkSlot,unsigned int,3> m_next;   // 0x8
    void* m_object;   // 0x10
};
struct hkSignal
{
    hkPtrAndInt<hkSlot,unsigned int,3> m_slots;   // 0x0
};
template<class T0> struct hkSignal1 : public hkSignal
{
};
template<class T0, class T1> struct hkSignal2 : public hkSignal
{
};
template<class T0, class T1, class T2> struct hkSignal3 : public hkSignal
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
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:29  (size 0x8)
    struct WorldDestroyedSignal : public hkSignal1<hknpWorld *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:33  (size 0x8)
    struct WorldShiftedSignal : public hkSignal2<hknpWorld *,hkVector4f const &>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:41  (size 0x8)
    struct BodyBufferFullSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:45  (size 0x8)
    struct BodyBufferChangedSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:49  (size 0x8)
    struct BodyCreatedSignal : public hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:53  (size 0x8)
    struct BodyAddedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:57  (size 0x8)
    struct BodyRemovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:61  (size 0x8)
    struct BodyDestroyedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:65  (size 0x8)
    struct MotionBufferFullSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:69  (size 0x8)
    struct MotionBufferChangedSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:73  (size 0x8)
    struct MotionCreatedSignal : public hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:77  (size 0x8)
    struct MotionDestroyedSignal : public hkSignal2<hknpWorld *,hknpMotionId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:81  (size 0x8)
    struct StaticBodyMovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:85  (size 0x8)
    struct BodySwitchStaticDynamicSignal : public hkSignal3<hknpWorld *,hknpBodyId,bool>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:89  (size 0x8)
    struct BodyAttachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:93  (size 0x8)
    struct BodyDetachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:97  (size 0x8)
    struct BodyShapeSetSignal : public hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:101  (size 0x8)
    struct BodyChangedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:109  (size 0x8)
    struct ConstraintBufferFullSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:113  (size 0x8)
    struct ConstraintBufferChangedSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:117  (size 0x8)
    struct ConstraintCreatedSignal : public hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:121  (size 0x8)
    struct ConstraintDestroyedSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:125  (size 0x8)
    struct ConstraintEnabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:129  (size 0x8)
    struct ConstraintDisabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:133  (size 0x8)
    struct ImmediateConstraintAddedSignal : public hkSignal2<hknpWorld *,hknpConstraint *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:141  (size 0x8)
    struct PreCollideSignal : public hkSignal2<hknpWorld *,hknpStepInput const &>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:145  (size 0x8)
    struct PostCollideSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:149  (size 0x8)
    struct PreSolveSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:153  (size 0x8)
    struct PostSolveSignal : public hkSignal1<hknpWorld *>
    {
    };
    hknpWorldSignals::WorldDestroyedSignal m_worldDestroyed;   // 0x0
    hknpWorldSignals::WorldShiftedSignal m_worldShifted;   // 0x8
    hknpWorldSignals::BodyBufferFullSignal m_bodyBufferFull;   // 0x10
    hknpWorldSignals::BodyBufferChangedSignal m_bodyBufferChanged;   // 0x18
    hknpWorldSignals::BodyCreatedSignal m_bodyCreated;   // 0x20
    hknpWorldSignals::BodyAddedSignal m_bodyAdded;   // 0x28
    hknpWorldSignals::BodyRemovedSignal m_bodyRemoved;   // 0x30
    hknpWorldSignals::BodyDestroyedSignal m_bodyDestroyed;   // 0x38
    hknpWorldSignals::MotionBufferFullSignal m_motionBufferFull;   // 0x40
    hknpWorldSignals::MotionBufferChangedSignal m_motionBufferChanged;   // 0x48
    hknpWorldSignals::MotionCreatedSignal m_motionCreated;   // 0x50
    hknpWorldSignals::MotionDestroyedSignal m_motionDestroyed;   // 0x58
    hknpWorldSignals::StaticBodyMovedSignal m_staticBodyMoved;   // 0x60
    hknpWorldSignals::BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;   // 0x68
    hknpWorldSignals::BodyAttachToCompoundSignal m_bodyAttached;   // 0x70
    hknpWorldSignals::BodyDetachToCompoundSignal m_bodyDetached;   // 0x78
    hknpWorldSignals::BodyShapeSetSignal m_bodyShapeChanged;   // 0x80
    hknpWorldSignals::BodyChangedSignal m_bodyChanged;   // 0x88
    hknpWorldSignals::ConstraintBufferFullSignal m_constraintBufferFull;   // 0x90
    hknpWorldSignals::ConstraintBufferChangedSignal m_constraintBufferChanged;   // 0x98
    hknpWorldSignals::ConstraintCreatedSignal m_constraintCreated;   // 0xa0
    hknpWorldSignals::ConstraintDestroyedSignal m_constraintDestroyed;   // 0xa8
    hknpWorldSignals::ConstraintEnabledSignal m_constraintEnabled;   // 0xb0
    hknpWorldSignals::ConstraintDisabledSignal m_constraintDisabled;   // 0xb8
    hknpWorldSignals::ImmediateConstraintAddedSignal m_immediateConstraintAdded;   // 0xc0
    hknpWorldSignals::PreCollideSignal m_preCollide;   // 0xc8
    hknpWorldSignals::PostCollideSignal m_postCollide;   // 0xd0
    hknpWorldSignals::PreSolveSignal m_preSolve;   // 0xd8
    hknpWorldSignals::PostSolveSignal m_postSolve;   // 0xe0
};
class hknpWorld : public hkReferencedObject
{
public:
    enum SimulationStage {};   // enumerators are not in the PDB facts
    hknpBodyManager m_bodyManager;   // 0x10
    hknpMotionManager m_motionManager;   // 0xd8
    hknpConstraintManager m_constraintManager;   // 0x120
    hknpModifierManager* m_modifierManager;   // 0x150
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;   // 0x158
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;   // 0x160
    hknpSimulation* m_simulation;   // 0x168
    hknpSpaceSplitter* m_spaceSplitter;   // 0x170
    hknpBroadPhase* m_broadPhase;   // 0x178
    hkIntSpaceUtil m_intSpaceUtil;   // 0x180
    hkSimdFloat32 m_collisionTolerance;   // 0x1e0
    hknpCollisionCacheManager* m_collisionCacheManager;   // 0x1f0
    hknpCollisionDispatcher* m_collisionDispatcher;   // 0x1f8
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;   // 0x200
    hkBool m_contactCachingEnabled;   // 0x208
    hkBlockStream<char> m_lastFrameContactData;   // 0x210
    hknpContactSolverType::Enum m_contactSolverType;   // 0x310
    hknpContactConstraintSolver* m_contactSolver;   // 0x318
    hknpConstraintAtomSolver* m_constraintAtomSolver;   // 0x320
    hknpSolverInfo m_solverInfo;   // 0x330
    hkBool m_enableSolverDynamicScheduling;   // 0x470
    hkArray<hknpSolverVelocity,hkContainerHeapAllocator> m_solverVelocities;   // 0x478
    hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator> m_solverSumVelocities;   // 0x488
    hkBool m_deactivationEnabled;   // 0x498
    hknpDeactivationManager* m_deactivationManager;   // 0x4a0
    hkBool m_deleteCachesOnDeactivation;   // 0x4a8
    hknpWorldSignals m_signals;   // 0x4b0
    hkPrimaryCommandDispatcher* m_commandDispatcher;   // 0x598
    hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;   // 0x5a0
    unsigned __int64 m_userData;   // 0x5a8
    hkVector4f m_gravity;   // 0x5b0
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;   // 0x5c0
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;   // 0x5c8
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;   // 0x5d0
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;   // 0x5d8
    hkBitField m_dirtyMaterials;   // 0x5e0
    hkBitField m_dirtyQualities;   // 0x5f8
    hknpShapeManager m_shapeManager;   // 0x610
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;   // 0x638
    hknpNullShapeTagCodec* m_nullShapeTagCodec;   // 0x640
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;   // 0x648
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;   // 0x650
    hkBool m_consistencyChecksEnabled;   // 0x658
    hknpPostCollideTask* m_postCollideTask;   // 0x660
    hknpPostSolveTask* m_postSolveTask;   // 0x668
    hkEnum<hknpWorld::SimulationStage,unsigned int> m_simulationStage;   // 0x670
    hknpSimulationContext* m_simulationContext;   // 0x678
    hknpActionManager* m_actionManager;   // 0x680
    hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;   // 0x688
    hkBool m_mergeEventsBeforeDispatch;   // 0x689
    hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;   // 0x68a
    hknpThreadSafetyCheck m_threadSafetyCheck;   // 0x690
};
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
class hknpMaterial
{
public:
    enum CombinePolicy {};   // enumerators are not in the PDB facts
    enum MassChangerCategory {};   // enumerators are not in the PDB facts
    enum TriggerType {};   // enumerators are not in the PDB facts
    hkStringPtr m_name;   // 0x0
    unsigned int m_isExclusive;   // 0x8
    hknpCollisionFlags m_flags;   // 0xc
    hkEnum<hknpMaterial::TriggerType,unsigned char> m_triggerType;   // 0x10
    hkUFloat8 m_triggerManifoldTolerance;   // 0x11
    hkHalf m_dynamicFriction;   // 0x12
    hkHalf m_staticFriction;   // 0x14
    hkHalf m_restitution;   // 0x16
    hkEnum<hknpMaterial::CombinePolicy,unsigned char> m_frictionCombinePolicy;   // 0x18
    hkEnum<hknpMaterial::CombinePolicy,unsigned char> m_restitutionCombinePolicy;   // 0x19
    hkHalf m_weldingTolerance;   // 0x1a
    float m_maxContactImpulse;   // 0x1c
    float m_fractionOfClippedImpulseToApply;   // 0x20
    hkEnum<hknpMaterial::MassChangerCategory,unsigned char> m_massChangerCategory;   // 0x24
    hkHalf m_massChangerHeavyObjectFactor;   // 0x26
    hkHalf m_softContactForceFactor;   // 0x28
    hkHalf m_softContactDampFactor;   // 0x2a
    hkUFloat8 m_softContactSeperationVelocity;   // 0x2c
    hknpSurfaceVelocity* m_surfaceVelocity;   // 0x30
    hkHalf m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance;   // 0x38
    unsigned __int64 m_userData;   // 0x40
    hkBool m_isShared;   // 0x48
};
class hknpMotionProperties
{
public:
    enum FlagsEnum {};   // enumerators are not in the PDB facts
    unsigned int m_isExclusive;   // 0x0
    hkFlags<hknpMotionProperties::FlagsEnum,unsigned int> m_flags;   // 0x4
    float m_gravityFactor;   // 0x8
    float m_timeFactor;   // 0xc
    float m_maxLinearSpeed;   // 0x10
    float m_maxAngularSpeed;   // 0x14
    float m_linearDamping;   // 0x18
    float m_angularDamping;   // 0x1c
    float m_solverStabilizationSpeedThreshold;   // 0x20
    float m_solverStabilizationSpeedReduction;   // 0x24
    float m_maxDistSqrd;   // 0x28
    float m_maxRotSqrd;   // 0x2c
    float m_invBlockSize;   // 0x30
    short m_pathingUpperThreshold;   // 0x34
    short m_pathingLowerThreshold;   // 0x36
    unsigned char m_numDeactivationFrequencyPasses;   // 0x38
    unsigned char m_deactivationVelocityScaleSquare;   // 0x39
    unsigned char m_minimumPathingVelocityScaleSquare;   // 0x3a
    unsigned char m_spikingVelocityScaleThresholdSquared;   // 0x3b
    unsigned char m_minimumSpikingVelocityScaleSquared;   // 0x3c
};
class hknpModifierManager
{
public:
    struct ModifierEntries;
    struct ModifierEntry;
    // havok/source/physics/physics/dynamics/world/modifiermanager/hknpmodifiermanager.h:44  (size 0x10)
    struct ModifierEntry
    {
        hknpCollisionFlags m_enablingFlags;   // 0x0
        hknpModifier* m_modifier;   // 0x8
    };
    // havok/source/physics/physics/dynamics/world/modifiermanager/hknpmodifiermanager.h:53  (size 0x88)
    struct ModifierEntries
    {
        int m_allEnablingFlags;   // 0x0
        int m_numModifiers;   // 0x4
        hknpModifierManager::ModifierEntry m_entries[8];   // 0x8
    };
    hknpModifierManager::ModifierEntries m_modifiersPerFunction[10];   // 0x0
    hknpWeldingModifier* m_neighborWeldingModifier;   // 0x550
    hknpWeldingModifier* m_motionWeldingModifier;   // 0x558
    hknpWeldingModifier* m_triangleWeldingModifier;   // 0x560
    hknpConstraintSolver* m_constraintSolvers[8];   // 0x568
    hknpCollisionDetector* m_collisionDetectors[8];   // 0x5a8
    hkRefPtr<hknpCollisionFilter> m_collisionFilter;   // 0x5e8
    hknpCollisionFlags m_globalBodyFlags;   // 0x5f0
    unsigned char m_globalBodyFlagCounts[32];   // 0x5f4
};
class hknpShapeTagCodec : public hkReferencedObject
{
public:
    enum Type {};   // enumerators are not in the PDB facts
    hkEnum<hknpShapeTagCodec::Type,unsigned char> m_type;   // 0x10
};
template<class T0> class hkRelArray
{
public:
    unsigned short m_size;   // 0x0
    unsigned short m_offset;   // 0x2
};
class hkcdVertex : public hkVector4f
{
public:
};
struct hknpCollisionDispatchType
{
    enum Enum {};   // enumerators are not in the PDB facts
};
class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum {};   // enumerators are not in the PDB facts
    hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;   // 0x10
    unsigned char m_numShapeKeyBits;   // 0x12
    hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;   // 0x13
    float m_convexRadius;   // 0x14
    unsigned __int64 m_userData;   // 0x18
    hkRefCountedProperties* m_properties;   // 0x20
    unsigned char pad_0028[0x8];
};
class hknpConvexShape : public hknpShape
{
public:
    hkRelArray<hkcdVertex> m_vertices;   // 0x30
    unsigned char pad_0034[0xc];
};
class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face;
    // havok/source/physics/physics/collide/shape/convex/polytope/hknpconvexpolytopeshape.h:33  (size 0x4)
    struct Face
    {
        unsigned short m_firstIndex;   // 0x0
        unsigned char m_numIndices;   // 0x2
        unsigned char m_minHalfAngle;   // 0x3
    };
    hkRelArray<hkVector4f> m_planes;   // 0x40
    hkRelArray<hknpConvexPolytopeShape::Face> m_faces;   // 0x44
    hkRelArray<unsigned char> m_indices;   // 0x48
};
class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
};
struct hknpDeactivationThreadData
{
    hkBitField m_solverVelOkToDeactivate;   // 0x0
    unsigned char pad_0018[0x8];
};
class hknpSolverStepInfo
{
public:
    hkPadSpu<hkBlockStreamAllocator *> m_tempAllocator;   // 0x0
    hkPadSpu<hkBlockStreamAllocator *> m_heapAllocator;   // 0x8
    hknpSimulationContext* m_simulationContext;   // 0x10
    hknpSolverData* m_solverData;   // 0x18
    hkPadSpu<hkBool> m_updateBodiesOnLastSubIntegrationStep;   // 0x20
    hkPadSpu<hknpSolverInfo const *> m_solverInfo;   // 0x28
    hkPadSpu<hknpSpaceSplitter const *> m_spaceSplitter;   // 0x30
    hkPadSpu<hkIntSpaceUtil const *> m_intSpaceUtil;   // 0x38
    hkPadSpu<hknpIdxRange *> m_motionGridEntriesStart;   // 0x40
    hkPadSpu<hknpBody *> m_bodies;   // 0x48
    hkPadSpu<hknpMotion *> m_motions;   // 0x50
    hkPadSpu<hknpBodyQuality const *> m_qualities;   // 0x58
    hkPadSpu<hknpSolverVelocity *> m_solverVelocities;   // 0x60
    hkPadSpu<hknpConstraint const *> m_constraints;   // 0x68
    hkPadSpu<hknpCsAbstractJacGrid *> m_jacGrids[3];   // 0x70
    hkPadSpu<hknpSolverSumVelocity *> m_solverSumVelocities;   // 0x88
    hkPadSpu<hknpDeactivationState *> m_deactivationStates;   // 0x90
    hkPadSpu<hknpMotionProperties const *> m_motionProperties;   // 0x98
    hkPadSpu<unsigned int> m_numMotionProperties;   // 0xa0
    hkPadSpu<hknpBodyId const *> m_dynamicBodyIds;   // 0xa8
    hkPadSpu<unsigned int> m_numDynamicBodyIds;   // 0xb0
    hkPadSpu<unsigned int *> m_numBodyChunksUpdated;   // 0xb8
    unsigned int m_numBodyChunksUpdatedVar;   // 0xc0
    unsigned char pad_00c4[0xc];
};
class hknpDeactivationStepInfo
{
public:
    hkUnionFind* m_unionFind;   // 0x0
    hkFixedArray<int>* m_buffer;   // 0x8
    hknpDeactivationThreadData m_data[12];   // 0x10
    int m_numBodies;   // 0x190
    int m_numThreads;   // 0x194
    bool m_canAddEdges;   // 0x198
};
struct hknpIdxRange
{
    int m_start;   // 0x0
    int m_numElements;   // 0x4
};
struct hknpSpaceSplitterData
{
    class Int64Vector4;
    // Havok/physics/physics/dynamics/simulation/spacesplitter/hknpspacesplitter.h:139  (size 0x20)
    class Int64Vector4
    {
    public:
        __int64 m_values[4];   // 0x0
    };
    hknpSpaceSplitterData::Int64Vector4 m_cellCenter[16];   // 0x0
};
class hkThreadLocalBlockStreamAllocator
{
public:
    int m_threadId;   // 0x0
    hkPadSpu<hkBlockStreamAllocator *> m_blockStreamAllocator;   // 0x8
    hkPadSpu<int> m_numFreeBlocks;   // 0x10
    hkBlockStreamBase::Block* m_freeBlocks[8];   // 0x18
};
class hkBlockStreamAllocator : public hkReferencedObject
{
public:
};
namespace hkBlockStreamBase {
    // havok/source/common/base/container/blockstream/hkblockstreambaseblock.h:21  (size 0x1000)
    struct Block
    {
        unsigned int m_numElementsAndBytesUsed;   // 0x0
        int m_blockIndexInStream;   // 0x4
        hkBlockStreamBase::Block* m_next;   // 0x8
        hkBlockStreamAllocator* m_allocator;   // 0x10
        hkBlockStreamBase::Stream* m_blockStream;   // 0x18
        unsigned char m_data[4064];   // 0x20
    };
}
class hkSecondaryCommandDispatcher : public hkReferencedObject
{
public:
};
class hkBlockStreamCommandWriter : public hkSecondaryCommandDispatcher
{
public:
    hkBlockStream<hkCommand>::Writer m_writer;   // 0x10
};
template<class T0> class hknpGrid
{
public:
    hkArray<T0,hkContainerHeapAllocator> m_entries;   // 0x0
};
class hknpCommandGrid : public hknpGrid<hkBlockStreamBase::LinkedRange>
{
public:
};
class hknpModifierSharedData
{
public:
    hkPadSpu<hkBlockStream<char> *> m_lastFrameContactData;   // 0x0
    hkPadSpu<hknpSpaceSplitter *> m_spaceSplitter;   // 0x8
    hkPadSpu<unsigned int> m_spaceSplitterSize;   // 0x10
    hkPadSpu<hknpSolverInfo const *> m_solverInfo;   // 0x18
    hkSimdFloat32 m_collisionTolerance;   // 0x20
};
class hknpSpaceSplitter : public hkBaseObject
{
public:
    struct Link;
    hkArray<hknpSpaceSplitter::Link,hkContainerHeapAllocator> m_linksSortedForMultithreadedSolving;   // 0x8
    hkPadSpu<unsigned int> m_type;   // 0x18
    hkPadSpu<int> m_numGridCells;   // 0x1c
    hkPadSpu<int> m_numLinks;   // 0x20
};
struct hknpCdBodyBase
{
    const hknpBody* m_body;   // 0x0
    const hknpBodyQuality* m_quality;   // 0x8
    const hknpMotion* m_motion;   // 0x10
    const hknpShape* m_rootShape;   // 0x18
    const hknpMaterial* m_material;   // 0x20
    unsigned int m_shapeKey;   // 0x28
};
struct hknpCdBody : public hknpCdBodyBase
{
    const hknpShape* m_leafShape;   // 0x30
    const hkTransformf* m_transform;   // 0x38
};
struct hkAabb16
{
    unsigned short m_min[3];   // 0x0
    unsigned short m_key;   // 0x6
    unsigned short m_max[3];   // 0x8
    unsigned short m_key1;   // 0xe
};
struct hknpBodyQualityId : public hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>
{
    hknpBodyQualityId() {}
    explicit hknpBodyQualityId(int value) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(value) {}
    hknpBodyQualityId(const hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>& handle) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(handle) {}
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
    enum SpuFlagsEnum {};   // enumerators are not in the PDB facts
    hkTransformf m_transform;   // 0x0
    hknpCollisionFlags m_flags;   // 0x40
    unsigned int m_collisionFilterInfo;   // 0x44
    const hknpShape* m_shape;   // 0x48
    hkAabb16 m_aabb;   // 0x50
    hknpBodyId m_id;   // 0x60
    hknpBodyId m_nextAttachedBodyId;   // 0x64
    hknpMotionId m_motionId;   // 0x68
    unsigned int m_broadPhaseId;   // 0x6c
    hknpMaterialId m_materialId;   // 0x70
    hknpBodyQualityId m_qualityId;   // 0x72
    unsigned char m_timAngle;   // 0x73
    unsigned short m_maxTimDistance;   // 0x74
    unsigned short m_maxContactDistance;   // 0x76
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;   // 0x78
    hkHalf m_radiusOfComCenteredBoundingSphere;   // 0x7c
    hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;   // 0x7e
    unsigned char m_shapeSizeDiv16;   // 0x7f
    hkPackedUnitVector<4> m_motionToBodyRotation;   // 0x80
    unsigned __int64 m_userData;   // 0x88
};
struct hknpMotionPropertiesId : public hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>
{
    hknpMotionPropertiesId() {}
    explicit hknpMotionPropertiesId(int value) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(value) {}
    hknpMotionPropertiesId(const hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(handle) {}
};
class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;   // 0x0
    hkQuaternionf m_orientation;   // 0x10
    hkHalf m_inverseInertia[4];   // 0x20
    hknpBodyId m_firstAttachedBodyId;   // 0x28
    hkHandle<unsigned int,2147483647,hknpSolverIdDiscriminant> m_solverId;   // 0x2c
    hkHalf m_linearVelocityCage[3];   // 0x30
    hkHalf m_integrationFactor;   // 0x36
    hknpMotionPropertiesId m_motionPropertiesId;   // 0x38
    hkHalf m_maxLinearAccelerationDistancePerStep;   // 0x3a
    hkHalf m_maxRotationToPreventTunneling;   // 0x3c
    unsigned char m_cellIndex;   // 0x3e
    unsigned char m_spaceSplitterWeight;   // 0x3f
    hkVector4f m_linearVelocity;   // 0x40
    hkVector4f m_angularVelocity;   // 0x50
    hkVector4f m_previousStepLinearVelocity;   // 0x60
    hkVector4f m_previousStepAngularVelocity;   // 0x70
};
struct hkcdManifold4
{
    int m_numPoints;   // 0x0
    float m_minimumDistance;   // 0x4
    hkVector4f m_normal;   // 0x10
    hkVector4f m_weldNormal;   // 0x20
    float m_distances[4];   // 0x30
    hkVector4f m_positions[4];   // 0x40
};
struct hknpManifoldBase : public hkcdManifold4
{
    enum ManifoldType {};   // enumerators are not in the PDB facts
};
template<int V0> struct hknpPaddedManifold : public hknpManifoldBase
{
    hkVector4f m_gskPosition;   // 0x80
    hkEnum<hknpManifoldBase::ManifoldType,unsigned char> m_manifoldType;   // 0x90
    unsigned char m_useIncreasedIterations;   // 0x91
    unsigned char m_isNewSurface;   // 0x92
    unsigned char m_isNewManifold;   // 0x93
    int m_numVerticesOfQuad;   // 0x94
    const hknpMaterial* m_materialB;   // 0x98
    unsigned int m_shapeKeyA;   // 0xa0
    unsigned int m_shapeKeyB;   // 0xa4
    hknpManifoldCollisionCache* m_collisionCache;   // 0xa8
    hknpManifoldCollisionCache* m_collisionCacheInMainMemory;   // 0xb0
    hkVector4f m_comAOffset;   // 0xc0
    hkVector4f m_comBOffset;   // 0xd0
    hkVector4f m_invInertiaAndMassFactorA;   // 0xe0
    hkVector4f m_invInertiaAndMassFactorB;   // 0xf0
};
struct hknpManifold : public hknpPaddedManifold<0>
{
};
struct hkPackedUnitVector8
{
    unsigned int m_packed;   // 0x0
};
namespace hkcdGsk {
    // havok/source/geometry/internal/algorithms/gsk/hkcdgskdata.h:21  (size 0x5)
    struct Cache
    {
        unsigned char m_vertexIds[4];   // 0x0
        unsigned char m_dimAb;   // 0x4
    };
}
struct hknpCollisionCacheType
{
    enum Enum {};   // enumerators are not in the PDB facts
};
struct hknpCollisionCache
{
    hknpBodyId m_bodyA;   // 0x0
    hknpBodyId m_bodyB;   // 0x4
    hkEnum<hknpCollisionCacheType::Enum,unsigned char> m_type;   // 0x8
    unsigned char m_sizeDiv16;   // 0x9
    __declspec(align(2)) unsigned char m_scratch[0x2];   // 0xa: unnamed type in the PDB (no record); its bytes up to the next field
    unsigned short m_linearTim;   // 0xc
    hkFlags<hknpBodyQuality::FlagsEnum,unsigned short> m_qualityFlagsOrTriggerFlags;   // 0xe
};
struct hknpGskCollisionCache : public hknpCollisionCache
{
    hkcdGsk::Cache m_gskCache;   // 0x10
    unsigned char m_propertyKeysUsed;   // 0x15
    hknpMaterialId m_shapeBmaterialId;   // 0x16
    unsigned int m_propertyOffsets;   // 0x18
    hkPackedUnitVector8 m_separatingNormal;   // 0x1c
};
struct hknpManifoldSolverInfo
{
    enum FlagsEnum {};   // enumerators are not in the PDB facts
    hkHalf m_frictionRhsMultiplier;   // 0x0
    unsigned char m_manifoldIndex;   // 0x2
    hkFlags<hknpManifoldSolverInfo::FlagsEnum,unsigned char> m_flags;   // 0x3
};
struct hknpManifoldCollisionCache : public hknpGskCollisionCache
{
    hknpManifoldSolverInfo m_manifoldSolverInfo;   // 0x20
    hknpCollisionFlags m_collisionFlags;   // 0x24
    hkBlockStreamBase::Block* m_contactJacobianBlock;   // 0x28
    unsigned short m_contactJacobianOffset;   // 0x30
    hkHalf m_friction;   // 0x32
    hkHalf m_staticFrictionExtra;   // 0x34
    hkHalf m_restitution;   // 0x36
    hkHalf m_maxImpulse;   // 0x38
    unsigned char m_fractionOfClippedImpulseToApply;   // 0x3a
    unsigned char m_numContactPoints;   // 0x3b
    __declspec(align(4)) unsigned char m_scratch2[0x4];   // 0x3c: unnamed type in the PDB (no record); its bytes up to the next field
    hkVector4f m_integratedFrictionRhs;   // 0x40
};

struct hkTimerEntry
{
	const char* m_label;
	unsigned int m_ticks;
};
struct hkMonitorStreamHolder
{
	unsigned __int64 m_start;
	hkTimerEntry* m_cursor;
	unsigned __int64 m_pad;
	hkTimerEntry* m_end;
};
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];
inline void hkTimerRecord(hkMonitorStreamHolder* stream, const char* label)
{
	if (stream->m_cursor < stream->m_end)
	{
		hkTimerEntry* entry = stream->m_cursor;
		entry->m_label = label;
		entry->m_ticks = (unsigned int)__rdtsc();
		stream->m_cursor = entry + 1;
	}
}
void hknpTriangleWeldingModifier::postMeshCollideCallback(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, const hknpWeldingModifier::WeldingInfo& wInfo, const hknpCdBody& cdBodyA, const hknpCdBodyBase& cdBodyB, hknpManifold* __restrict manifolds, int numManifolds) {
	hkMonitorStreamHolder* ms = (hkMonitorStreamHolder*)TlsGetValue(DAT_145b02f18);
	hkTimerRecord(ms, "TtTriangleWelding");
	const __int64 n = numManifolds;
	hkVector4f relVel;
	relVel.setSub(cdBodyA.m_motion->m_linearVelocity, cdBodyB.m_motion->m_linearVelocity);
	for (__int64 i = 0; i < n; i++) {
		hknpManifold& m = manifolds[i];
		hkVector4f* pos = m.m_positions;
		if (m.m_numVerticesOfQuad == 0) continue;
		hkVector4f wn0 = m.m_weldNormal;
		const hkVector4f n = m.m_normal;
		if (n.dot<3>(wn0).isGreaterEqual(hkSimdFloat32::fromFloat(0.99f))) continue;
		if (n.dot<3>(relVel).isGreaterEqual(-hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>())) continue;
		const hkVector4f wn = m.m_weldNormal;
		const hkSimdFloat32 wnDotRel = wn.dot<3>(relVel);
		if ((wnDotRel * wnDotRel).isGreater(relVel.dot<3>(relVel) * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>())) continue;
		const hkSimdFloat32 radius = hkSimdFloat32::fromFloat(cdBodyA.m_leafShape->m_convexRadius);
		hkVector4f radiusV;
		radiusV.setAll(radius);
		const hkSimdFloat32 d = n.dot<3>(wn);
		hkVector4f corr;
		corr.setMul(wn, -d);
		corr.add(n);
		hkSimdFloat32 absD;
		absD.setAbs(d);
		hkVector4f minDist;
		minDist.setAll(hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());
		const int numPoints = m.m_numPoints;
		for (int j = 0; j < numPoints; j += 4) {
			hkVector4f dist;
			dist.load<4>(m.m_distances + j);
			dist.add(radiusV);
			hkVector4f p0 = pos[0];
			hkVector4f p1 = pos[1];
			hkVector4f p2 = pos[2];
			hkVector4f p3 = pos[3];
			p0.addMul(dist.getComponent<0>(), corr);
			p1.addMul(dist.getComponent<1>(), corr);
			p2.addMul(dist.getComponent<2>(), corr);
			p3.addMul(dist.getComponent<3>(), corr);
			pos[0] = p0;
			pos[1] = p1;
			pos[2] = p2;
			pos[3] = p3;
			dist.mul(absD);
			dist.sub(radiusV);
			minDist.setMin(minDist, dist);
			dist.store<4>(m.m_distances + j);
		}
		const hkSimdFloat32 mn = minDist.horizontalMin<4>();
		mn.store<1>(&m.m_minimumDistance);
		m.m_normal = wn;
	}
	hkTimerRecord(ms, DAT_142c630d0);
}
}   // namespace f4m_14177ff80
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
