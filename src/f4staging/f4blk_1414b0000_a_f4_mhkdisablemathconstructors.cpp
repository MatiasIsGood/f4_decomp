// src/f4staging/f4blk_1414b0000_a_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <Windows.h>
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x1414ba770
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1414ba770 {
#define HK_DISABLE_MATH_CONSTRUCTORS






class hknpConstraintIdDiscriminant;
struct hknpBodyId
{
    unsigned int m_value;
};
struct hknpMotionId
{
    unsigned int m_value;
};
struct hknpContactSolverType
{
    enum Enum
    {
        STREAM = 0,
        MX = 1
    };
};
class hknpBody;
class hknpMotion;
class hknpConstraint;
class hkBlockStreamAllocator;
class hknpMaterialLibrary;
class hknpMotionPropertiesLibrary;
class hknpBodyQualityLibrary;
class hknpBroadPhaseConfig;
class hknpCollisionFilter;
class hknpShapeTagCodec;
struct hknpWorldCinfo
{
    enum SimulationType
    {
        SIMULATION_TYPE_SINGLE_THREADED = 0,
        SIMULATION_TYPE_MULTI_THREADED = 1
    };
    enum LeavingBroadPhaseBehavior
    {
        ON_LEAVING_BROAD_PHASE_DO_NOTHING = 0,
        ON_LEAVING_BROAD_PHASE_REMOVE_BODY = 1,
        ON_LEAVING_BROAD_PHASE_FREEZE_BODY = 2
    };
    int m_bodyBufferCapacity;
    hknpBody *m_userBodyBuffer;
    int m_motionBufferCapacity;
    hknpMotion *m_userMotionBuffer;
    int m_constraintBufferCapacity;
    hknpConstraint *m_userConstraintBuffer;
    hkBlockStreamAllocator *m_persistentStreamAllocator;
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
    hkEnum<hknpWorldCinfo::SimulationType, unsigned char> m_simulationType;
    int m_numSplitterCells;
    hkVector4f m_gravity;
    hkBool m_enableContactCaching;
    hkBool m_mergeEventsBeforeDispatch;
    hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior, unsigned char> m_leavingBroadPhaseBehavior;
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
struct hknpShapeSignals
{
    enum MutationFlagsEnum
    {
        MUTATION_AABB_CHANGED = 1
    };
};
class hknpWorld;
class hknpBodyManager;
class hknpMotionManager;
class hknpConstraintManager;
class hknpBody;
class hknpMotion;
class hknpConstraint;
class hkAabb16;
class hkStringPtr;
class hknpShape;
class hknpBodyCinfo;
class hknpMotionCinfo;
class hknpConstraintCinfo;
class hknpSolverData;
class hknpStepInput;
class hknpSimulationContext;
template <class Storage> struct hkBitFieldStorage
{
    Storage m_words;
    int m_numBits;
    __forceinline hkBitFieldStorage() : m_numBits(0)
    {
    }
};
template <class Storage> class hkBitFieldBase
{
  public:
    void setSizeAndFill(int, int, int);

    Storage m_storage;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int>>>
{
};
class hknpWorld;
class __single_inheritance hknpWorldEx;

struct hknpMaterialId
{
    unsigned short m_value;
};
struct hknpBodyQualityId
{
    unsigned char m_value;
};
struct hknpEventType
{
    enum Enum
    {
        BODY_EXITED_BROAD_PHASE = 12
    };
};
typedef void (*hkWorldCallback)();
struct hknpEventSignal;
struct hknpEventHandlerInput;
struct hknpEvent;
template <class P0, class P1> class hkSignal2
{
  public:
    struct Slot;
    template <class Object, class Method> Slot *subscribe(Object *, Method, const char *);

    hkSignal2() : m_slots(0)
    {
    }

    void *m_slots;
    hkBool FUN_1414c7830(hknpWorldEx *, void (hknpWorldEx::*)(P0, P1));
};
struct hknpEventSignal : hkSignal2<const hknpEventHandlerInput &, const hknpEvent &>
{
};
template <class P0, class P1, class P2> class hkSignal3
{
  public:
    hkSignal3() : m_slots(0)
    {
    }

    void *m_slots;
};
template <class P0> class hkSignal1
{
  public:
    struct Slot;
    template <class Object, class Method> Slot *subscribe(Object *, Method, const char *);

    hkSignal1() : m_slots(0)
    {
    }

    void *m_slots;
    template <class Object, class Method> hkBool unsubscribe(Object *, Method);
    hkBool FUN_1414c7860(hknpWorldEx *, void (hknpWorldEx::*)(P0));
    void fire(P0);
};

class hkCriticalSection
{
  public:
    CRITICAL_SECTION m_section;
    ~hkCriticalSection()
    {
        DeleteCriticalSection(&m_section);
    }
};
class hknpThreadSafetyCheck
{
  public:
    hknpThreadSafetyCheck();

    class ReadAccess
    {
        hknpThreadSafetyCheck *m_check;

      public:
        explicit ReadAccess(hknpThreadSafetyCheck &check) : m_check(&check)
        {
            m_check->acquireReadAccess();
        }
        ~ReadAccess()
        {
            m_check->releaseReadAccess();
        }

      private:
        ReadAccess(const ReadAccess &);
        ReadAccess &operator=(const ReadAccess &);
    };

    struct State
    {
        unsigned int m_numReaders : 5;
        unsigned int m_numWriters : 3;
        unsigned int m_writerThreadId : 24;
    };
    State m_state;
    hkCriticalSection m_criticalSection;
    bool m_enabled;
    void acquireReadAccess();
    void releaseReadAccess();
};
static_assert(sizeof(hknpThreadSafetyCheck) == 56, "thread safety layout");

class hkBlockStreamAllocator : public hkReferencedObject
{
};

class hkThreadLocalBlockStreamAllocator;
class hkBlockStreamBase
{
  public:
    struct Block;
    class Stream
    {
      public:
        void initBlockStream(hkThreadLocalBlockStreamAllocator *, bool);

        hkBlockStreamAllocator *m_allocator;
        int m_numTotalElements;
        Stream *m_blockStreamPPU;
        bool m_partiallyFreed, m_zeroNewBlocks, m_isLocked, m_spuWronglySentConsumedBlockStreamBack;
        hkInplaceArrayAligned16<Block *, 24> m_blocks;
        void clear(hkThreadLocalBlockStreamAllocator *);
    };
};
static_assert(sizeof(hkBlockStreamBase::Stream) == 256, "block stream layout");

class hkThreadLocalBlockStreamAllocator
{
  public:
    int m_threadId;
    hkPadSpu<hkBlockStreamAllocator *> m_allocator;
    hkPadSpu<unsigned int> m_numFreeBlocks;
    hkBlockStreamBase::Block *m_freeBlocks[8];
    hkThreadLocalBlockStreamAllocator(hkBlockStreamAllocator *bsAllocator, int threadId)
        : m_allocator(bsAllocator), m_numFreeBlocks(0)
    {
        m_threadId = threadId;
    }
    ~hkThreadLocalBlockStreamAllocator()
    {
        clear();
    }
    void clear();
};
static_assert(sizeof(hkThreadLocalBlockStreamAllocator) == 88, "thread allocator storage");

template <class T> class hkBlockStream : public hkBlockStreamBase::Stream
{
};
class hkIntSpaceUtil
{
  public:
    void set(const hkAabb &);

    // members
    hkVector4 bitOffsetLow;  // 0x00
    hkVector4 bitOffsetHigh; // 0x10
    hkVector4 bitScale;      // 0x20
    hkVector4 bitScaleInv;   // 0x30
    hkAabb aabb;             // 0x40
};
class hknpSolverInfo
{
  public:
    hknpSolverInfo();
    void setTauAndDamping(float, float);
    void setStepInfo(const hkVector4f &, float, float, int, int);

    // members
    float m_tau;                                  // 0x000
    float m_frictionTau;                          // 0x004
    hkSimdFloat32 m_damping;                      // 0x010
    hkSimdFloat32 m_deltaTime;                    // 0x020
    hkSimdFloat32 m_invDeltaTime;                 // 0x030
    hkSimdFloat32 m_subStepDeltaTime;             // 0x040
    hkSimdFloat32 m_subStepInvDeltaTime;          // 0x050
    hkSimdFloat32 m_distanceToLinearTim;          // 0x060
    hkSimdFloat32 m_linearTimToDistance;          // 0x070
    hkSimdFloat32 m_collisionTolerance;           // 0x080
    hkSimdFloat32 m_unitScale;                    // 0x090
    hkSimdFloat32 m_collisionAccuracy;            // 0x0A0
    float m_maxApproachSpeedForHighQualitySolver; // 0x0B0
    int m_numSteps;                               // 0x0B4
    float m_invNumSteps;                          // 0x0B8
    int m_numMicroSteps;                          // 0x0BC
    float m_invNumMicroSteps;                     // 0x0C0
    float m_nominalGravityLength;                 // 0x0C4
    float m_expectedDeltaTime;                    // 0x0C8
    unsigned int m_stepSolveCount;                // 0x0CC
    hkVector4 m_globalAccelerationPerSubStep;     // 0x0D0
    hkVector4 m_globalAccelerationPerStep;        // 0x0E0
    hkVector4 m_integrateVelocityFactor;          // 0x0F0
    hkVector4 m_invIntegrateVelocityFactor;       // 0x100
    hkSimdFloat32 m_rhsFactor;                    // 0x110
    hkSimdFloat32 m_frictionRhsFactor;            // 0x120
    float m_dampDivTau;                           // 0x130
    float m_tauDivDamp;                           // 0x134
    float m_dampDivFrictionTau;                   // 0x138
    float m_frictionTauDivDamp;                   // 0x13C
};
class hknpSpaceSplitter;
class hknpBodyManager
{
  public:
    hknpBodyManager(hknpWorld *, hknpBody *, unsigned int);

    ~hknpBodyManager();
    enum class ScheduledBodyFlagsEnum : unsigned short; // To-Do

    class BodyIterator
    {
      public:
        // members
        hknpBodyManager *bodyManager; // 0x00
        int bodyIndex;                // 0x08
    };

    static_assert(sizeof(BodyIterator) == 0x10, "public layout");

    class PropertyBuffer
    {
      public:
        // members
        int bufferSize;       // 0x00
        int propertySize;     // 0x04
        hkBitField occupancy; // 0x08
        void *properties;     // 0x20
    };

    static_assert(sizeof(PropertyBuffer) == 0x28, "public layout");

    class ScheduledBodyChange
    {
      public:
        // members
        hknpBodyId bodyId;                                                 // 0x00
        hkEnum<ScheduledBodyFlagsEnum, unsigned short> scheduledBodyFlags; // 0x04
        unsigned int pendingAddIndex;                                      // 0x08
    };

    static_assert(sizeof(ScheduledBodyChange) == 0x0C, "public layout");

    // members
    hknpWorld *world;                                    // 0x00
    hknpMotionManager *motionManager;                    // 0x08
    hkArray<hknpBody> bodies;                            // 0x10
    bool bodyBufferIsUserOwned;                          // 0x20
    hknpBodyId firstFreeBodyId;                          // 0x24
    hkArray<hkAabb16> previousAabbs;                     // 0x28
    hkArray<hkStringPtr> bodyNames;                      // 0x38
    hkMap<unsigned short, PropertyBuffer *> propertyMap; // 0x48
    unsigned int numAllocatedBodies;                     // 0x58
    unsigned int numMarkedBodies;                        // 0x5C
    unsigned int peakBodyIndex;                          // 0x60
    hkArray<hknpBodyId> activeBodyIds;                   // 0x68
    hkArray<unsigned char> bodyIdToCellIndexMap;         // 0x78
    hkArray<ScheduledBodyChange> scheduledBodyChanges;   // 0x88
    hkArray<unsigned int> scheduledBodyChangeIndices;    // 0x98
    hkArray<hknpBodyId> bodiesToAddAsActive;             // 0xA8
    hkArray<hknpBodyId> bodiesToAddAsInactive;           // 0xB8
};
class hknpMotionManager
{
  public:
    hknpMotionManager();
    void initialize(hknpMotion *, int, hknpBodyManager *, hknpSpaceSplitter &);

    ~hknpMotionManager();
    class CellData
    {
      public:
        // members
        hkArray<hknpMotionId> solverIdToMotionId; // 0x10
    };

    static_assert(sizeof(CellData) == 0x10, "public layout");

    // members
    hknpBodyManager *_bodyManager;       // 0x00
    hkArray<hknpMotion> _motions;        // 0x08
    bool _motionBufferIsUserOwned;       // 0x18
    hknpMotionId _firstFreeMotionId;     // 0x1C
    hknpMotionId _firstMarkedMotionId;   // 0x20
    unsigned int _numAllocatedMotions;   // 0x24
    unsigned int _numMarkedMotions;      // 0x28
    unsigned int _peakMotionIndex;       // 0x2C
    hkArray<CellData> _activeMotionGrid; // 0x30
    bool _isLocked;                      // 0x40
};
class hknpConstraintManager
{
  public:
    hknpConstraintManager(hknpWorld *, hknpConstraint *, unsigned int);

    ~hknpConstraintManager();
    // members
    hknpWorld *world;                                                                            // 0x00
    hknpConstraint *constraintBuffer;                                                            // 0x08
    unsigned int capacity;                                                                       // 0x10
    bool constraintBufferIsUserOwned;                                                            // 0x14
    hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> firstDestroyedConstraintId; // 0x18
    hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> firstFreeConstraintId;      // 0x1C
    unsigned int numAllocatedConstraints;                                                        // 0x20
    unsigned int numDestroyedConstraints;                                                        // 0x24
    hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> peakConstraintId;           // 0x28
};
class hknpCollisionCacheManager
{
  public:
    hknpCollisionCacheManager(hkThreadLocalBlockStreamAllocator *, int);
    ~hknpCollisionCacheManager();
    void clear(hkThreadLocalBlockStreamAllocator *);
    static __forceinline void *operator new(unsigned __int64 size)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }
    static void operator delete(void *, unsigned __int64);
    unsigned char m_cacheStorage[3136];
};
class hknpDeactivationState
{
  public:
    unsigned char m_stateStorage[16];
    void initDeactivationState(int, bool);
};
class hknpDeactivationManager
{
  public:
    hknpDeactivationManager(int);
    ~hknpDeactivationManager();
    static __forceinline void *operator new(unsigned __int64 size)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }
    static void operator delete(void *, unsigned __int64);
    hknpWorld *m_world;
    hkArray<hknpDeactivationState> m_deactivationStates;
    unsigned char m_managerStorage[176];
};
class hknpShapeManager
{
  public:
    hknpShapeManager();

    ~hknpShapeManager();
    class MutableShapeInfo
    {
      public:
        // members
        hknpShapeManager *m_shapeManager;                                       // 0x00
        const hknpShape *m_shape;                                               // 0x08
        hkArray<hknpBodyId> m_bodyIds;                                          // 0x10
        hkFlags<hknpShapeSignals::MutationFlagsEnum, unsigned char> m_mutations; // 0x20
    };

    static_assert(sizeof(MutableShapeInfo) == 0x28, "public layout");

    // members
    hkArray<MutableShapeInfo *> mutableShapeInfos;     // 0x00
    hkArray<MutableShapeInfo *> freeMutableShapeInfos; // 0x10
    bool isAnyShapeMutated;                            // 0x20
};
class hknpModifierManager
{
  public:
    hknpModifierManager();
    static __forceinline void *operator new(unsigned __int64 size)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }
    static void operator delete(void *, unsigned __int64);
    unsigned char m_modifierStorage[1560];

    ~hknpModifierManager();
};
struct hkCommand
{
    enum PrimaryType
    {
        TYPE_DEBUG_DISPLAY = 0,
        TYPE_PHYSICS_API = 1,
        TYPE_PHYSICS_INTERNAL = 2,
        TYPE_PHYSICS_EVENTS = 3
    };
};
class hkSecondaryCommandDispatcher;
class hkPrimaryCommandDispatcher
{
  public:
    hkPrimaryCommandDispatcher();
    static __forceinline void *operator new(unsigned __int64 size)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }
    static void operator delete(void *, unsigned __int64);
    unsigned char m_dispatcherStorage[56];
    void registerDispatcher(hkCommand::PrimaryType, hkSecondaryCommandDispatcher *);

    ~hkPrimaryCommandDispatcher();
};
class hknpCollisionQueryDispatcherBase;
class hknpCollisionDispatcher;
class hknpSimulation
{
  public:
    virtual ~hknpSimulation();
    static __forceinline void *operator new(unsigned __int64 size)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }
    static void operator delete(void *, unsigned __int64);
};
class hknpSpaceSplitter : public hkBaseObject
{
  public:
    virtual ~hknpSpaceSplitter();
    static __forceinline void *operator new(unsigned __int64 size)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }
    static void operator delete(void *, unsigned __int64);
    unsigned char m_splitterState[24];
    int m_numCells;
};
class hknpBroadPhase
{
  public:
    virtual ~hknpBroadPhase();
    static __forceinline void *operator new(unsigned __int64 size)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }
    static void operator delete(void *, unsigned __int64);
};
class hknpConstraintSolver : public hkReferencedObject
{
  public:
    virtual void unknown20();
    virtual void unknown28();
};
class hknpContactConstraintSolver : public hknpConstraintSolver
{
  public:
    virtual hknpContactSolverType::Enum getContactSolverType() const;
};
class hknpConstraintAtomSolver : public hknpConstraintSolver
{
  public:
    hknpConstraintAtomSolver()
    {
    }

};
class hkTask : public hkReferencedObject
{
  public:
    virtual void process();
};
class hknpPostCollideTask : public hkTask
{
  public:
    hknpPostCollideTask()
    {
    }
    hknpSimulationContext *m_context;
    hknpSolverData *m_solverData;

};
class hknpPostSolveTask : public hkTask
{
  public:
    hknpPostSolveTask()
    {
    }
    hknpSimulationContext *m_context;
    hknpSolverData *m_solverData;

};
class hknpActionManager : public hkReferencedObject
{
};
class hknpShapeTagCodec : public hkReferencedObject
{
};
class hknpNullShapeTagCodec : public hknpShapeTagCodec
{
  public:
    hknpNullShapeTagCodec();
    unsigned char m_codecStorage[8];
};

class hkSecondaryCommandDispatcher : public hkReferencedObject
{
};
class hknpApiCommandProcessor : public hkSecondaryCommandDispatcher
{
  public:
    hknpWorld *m_world;
    hknpApiCommandProcessor(hknpWorld *world) : m_world(world)
    {
    }
};
class hknpInternalCommandProcessor : public hkSecondaryCommandDispatcher
{
  public:
    hknpWorld *m_world;
    void *m_commandData;
    void *m_commandContext;
    hknpInternalCommandProcessor(hknpWorld *world) : m_world(world)
    {
        m_commandContext = 0;
        m_commandData = 0;
    }
};
class hkDebugCommandProcessor : public hkSecondaryCommandDispatcher
{
  public:
    hkDebugCommandProcessor()
    {
    }
};
class hknpMaterial;
class hknpMotionProperties;
template <class VALUE_TYPE, class FreeListIndexType, int GROWTH = 8> class hkFreeListArray
{
  public:
    hkArray<VALUE_TYPE> m_elements;
    int m_firstFree;
};
class hknpMotionPropertiesLibrary : public hkReferencedObject
{
  public:
    hknpMotionPropertiesLibrary(int);
    virtual ~hknpMotionPropertiesLibrary();
    void initialize(const hknpWorld *);
    hkSignal1<hknpMaterialId> m_entryAdded, m_entryModified, m_entryRemoved;
    hkFreeListArray<hknpMotionProperties, hknpMaterialId> m_entries;
};
class hknpMaterialLibrary : public hkReferencedObject
{
  public:
    hknpMaterialLibrary(int);
    virtual ~hknpMaterialLibrary();
    hkSignal1<hknpMaterialId> m_materialAdded, m_materialModified, m_materialRemoved;
    hkFreeListArray<hknpMaterial, hknpMaterialId> m_materials;
};
struct hknpBodyQualityLibraryCinfo
{
    float m_unitScale;
    hkBool m_enableWeldingForDefaultObjects;
    hkBool m_enableWeldingForCriticalObjects;
    hkBool m_enableContactCaching;
    hknpBodyQualityLibraryCinfo();
};
class hknpBodyQualityLibrary : public hkReferencedObject
{
  public:
    hknpBodyQualityLibrary();
    virtual ~hknpBodyQualityLibrary();
    void initialize(const hknpBodyQualityLibraryCinfo &);
    hkSignal1<hknpBodyQualityId> m_qualityModified;
    // align(16): the recorded size of the quality library needs it (the allocation-size check does not build without it)
    __declspec(align(16)) unsigned char m_qualityStorage[512];
};
class hknpEventDispatcher : public hkSecondaryCommandDispatcher
{
  public:
    hknpEventDispatcher(hknpWorld *);
    virtual ~hknpEventDispatcher();
    unsigned char m_eventStorage[72];

    hknpEventSignal &getSignal(hknpEventType::Enum);
};
class hknpEventMergeAndDispatcher : public hknpEventDispatcher
{
  public:
    hknpEventMergeAndDispatcher(hknpWorld *);
    unsigned char m_mergeStorage[16];
};
class hknpSingleCellSpaceSplitter : public hknpSpaceSplitter
{
  public:
    hknpSingleCellSpaceSplitter();
};
class hknpDynamicSpaceSplitter : public hknpSpaceSplitter
{
  public:
    hknpDynamicSpaceSplitter(int);
    unsigned char m_dynamicStorage[328];
};
class hknpBroadPhaseConfig : public hkReferencedObject
{
};
class hknpDefaultBroadPhaseConfig : public hknpBroadPhaseConfig
{
  public:
    hknpDefaultBroadPhaseConfig();
    unsigned char m_configStorage[32];
};
class hknpHybridBroadPhase : public hknpBroadPhase
{
  public:
    hknpHybridBroadPhase(int, const hknpBroadPhaseConfig *);
    unsigned char m_broadPhaseStorage[152];
};
class hknpCollisionDispatcher
{
  public:
    hknpCollisionDispatcher();
    static __forceinline void *operator new(unsigned __int64 size)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }
    static void operator delete(void *, unsigned __int64);
    unsigned char m_dispatchStorage[208];
};
class hknpMxContactSolver : public hknpContactConstraintSolver
{
  public:
    hknpMxContactSolver()
    {
    }
};
struct hknpStreamContactSolverTypes
{
};
class hknpStreamContactSolverBase : public hknpContactConstraintSolver, public hknpStreamContactSolverTypes
{
};
class hknpStreamContactSolver : public hknpStreamContactSolverBase
{
  public:
    hknpStreamContactSolver()
    {
    }
};
class hknpDefaultModifierSet : public hkReferencedObject
{
  public:
    hknpDefaultModifierSet();
    unsigned char m_modifierSetStorage[216];
};
class hknpCollisionFilter : public hkReferencedObject
{
  public:
    enum Type
    {
        TYPE_UNKNOWN = 0,
        TYPE_CONSTRAINT = 1
    };
    hkEnum<Type, unsigned char> m_type;
};
class hknpConstraintCollisionFilter : public hknpCollisionFilter
{
  public:
    void subscribeToWorld(hknpWorld *);
};
class hknpSingleThreadedSimulation : public hknpSimulation
{
  public:
    hknpSingleThreadedSimulation()
    {
    }
};
class hknpMultithreadedSimulation : public hknpSimulation
{
  public:
    hknpMultithreadedSimulation();
    unsigned char m_simulationStorage[408];
};
extern const hkSimdFloat32 DAT_145b06dc0;
extern hkSimdFloat32 DAT_145b06dd0;
// setupModifierManager
void FUN_1414c54b0(const hknpWorldCinfo *, hkReferencedObject *, hknpContactConstraintSolver *,
                   hknpConstraintAtomSolver *, hknpModifierManager *);

void FUN_1414c2590();
void FUN_1414c25a0();
void FUN_1414c25b0();
void FUN_1414c25c0();
void FUN_1414c25d0();
void FUN_1414c2f30();
void FUN_1414c2f50();
void FUN_1414c2f90();
void FUN_1414c2fb0();
void FUN_1414c2f70();
void FUN_1414c5f60();
void FUN_1414c2fd0();
void FUN_1414c66e0();
void FUN_1414c5de0();
void FUN_1414c6860();
void FUN_1414c6260();
void FUN_1414c3030();
void FUN_1414c6560();
void FUN_1414c3270();
void FUN_1414c35b0();
void FUN_1414c60e0();
void FUN_1414c63e0();
void FUN_1414c2ff0();
void FUN_1414c3010();
void FUN_1414c9010();
void FUN_1414c8af0();
void FUN_1414c7ec0();
void FUN_1414c78c0();
void FUN_1414ca0b0();
void FUN_1414c9ad0();
void FUN_1414c8d80();
void FUN_1414c7b90();
void FUN_1414c9d90();
void FUN_1414c3620();
void FUN_1414c5b20();
void FUN_1414c5a30();
void FUN_1414c5ad0();
void FUN_1414c5b70();
void FUN_1414c5a80();
void FUN_1414c9810();
void FUN_1414c9290();
void FUN_1414c87e0();
void FUN_1414c8190();
void FUN_1414ca9b0();
void FUN_1414ca370();
void FUN_1414c9540();
void FUN_1414c8480();
void FUN_1414ca660();

struct hknpCollisionQueryContext;
struct hknpShapeCastQuery;
struct hknpShapeQueryInfo;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;
namespace hknpCastShapeFuncs_1414c71c0
{
void shapeCastFlipped(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &,
                      const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &,
                      bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *);
}
namespace hknpCastShapeFuncs_1414c6b30
{
void shapeCastFlipped(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &,
                      const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &,
                      bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *);
}
namespace hknpCastShapeFuncs_1414c6f90
{
void shapeCastFlipped(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &,
                      const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &,
                      bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *);
}
namespace hknpCastShapeFuncs_1414c73f0
{
void shapeCastFlipped(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &,
                      const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &,
                      bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *);
}
namespace hknpCastShapeFuncs_1414c6d60
{
void shapeCastFlipped(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &,
                      const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &,
                      bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *);
}
typedef void (*hknpQueryDispatchFunction)();
struct hknpQueryDispatchTable
{
    hknpQueryDispatchFunction m_functions[11][11];
    void Reset(hknpQueryDispatchFunction defaultFunction, hknpQueryDispatchFunction compositeFunction,
                             unsigned int enabledTypes = ~0u)
    {
        hknpQueryDispatchFunction *compositeEntries = m_functions[0];
        hknpQueryDispatchFunction(*entries)[11] = m_functions;
        for (int row = 0; row < 11; ++row, ++entries, ++compositeEntries)
        {

            for (int column = 0; column < 11; ++column)
            {
                const unsigned int columnBit = 1u << column;
                if ((enabledTypes & columnBit) == columnBit)
                    (*entries)[column] = defaultFunction;
            }
            (*entries)[0] = compositeFunction;
            *compositeEntries = compositeFunction;
        }
    }
    void registerSpecialTypes(unsigned int enabledTypes, hknpQueryDispatchFunction collection,
                                            hknpQueryDispatchFunction collectionFlipped,
                                            hknpQueryDispatchFunction compound,
                                            hknpQueryDispatchFunction compoundFlipped, hknpQueryDispatchFunction scaled,
                                            hknpQueryDispatchFunction scaledFlipped)
    {

        for (int i = 0; i < 11; ++i)
        {
            const unsigned int typeBit = 1u << i;
            if ((enabledTypes & typeBit) == typeBit)
            {
                m_functions[8][i] = collection;
                m_functions[i][8] = collectionFlipped;
                m_functions[7][i] = compound;
                m_functions[i][7] = compoundFlipped;
                m_functions[9][i] = scaled;
                m_functions[i][9] = scaledFlipped;
            }
        }
    }
    void registerPrimitiveCast(int type, unsigned int enabledTypes,
                                             hknpQueryDispatchFunction castFunction,
                                             hknpQueryDispatchFunction flippedFunction)
    {

        for (int i = 0; i < 10; ++i)
        {
            if (i == 1)
                m_functions[type][1] = flippedFunction;
            const unsigned int typeBit = 1u << i;
            if ((enabledTypes & typeBit) == typeBit)
                m_functions[i][type] = castFunction;
        }
    }
    // Forced inline: the plain-inline form differs by a measured extent; the hknp header is not in the shipped SDK.
    __forceinline void initializeShapeCast()
    {
        Reset(FUN_1414c25b0, FUN_1414c25c0);
        m_functions[1][1] = FUN_1414c3620;
        registerPrimitiveCast(
            6, ~0u, FUN_1414c5b20,
            reinterpret_cast<hknpQueryDispatchFunction>(&hknpCastShapeFuncs_1414c71c0::shapeCastFlipped));
        registerPrimitiveCast(
            2, ~0u, FUN_1414c5a30,
            reinterpret_cast<hknpQueryDispatchFunction>(&hknpCastShapeFuncs_1414c6b30::shapeCastFlipped));
        registerPrimitiveCast(
            3, ~0u, FUN_1414c5ad0,
            reinterpret_cast<hknpQueryDispatchFunction>(&hknpCastShapeFuncs_1414c6f90::shapeCastFlipped));
        registerPrimitiveCast(
            4, ~0u, FUN_1414c5b70,
            reinterpret_cast<hknpQueryDispatchFunction>(&hknpCastShapeFuncs_1414c73f0::shapeCastFlipped));
        registerPrimitiveCast(
            5, ~0u, FUN_1414c5a80,
            reinterpret_cast<hknpQueryDispatchFunction>(&hknpCastShapeFuncs_1414c6d60::shapeCastFlipped));
        registerSpecialTypes(~0u, FUN_1414c9810, FUN_1414c9290, FUN_1414c87e0, FUN_1414c8190, FUN_1414ca9b0,
                             FUN_1414ca370);
        m_functions[8][8] = FUN_1414c9540;
        m_functions[7][7] = FUN_1414c8480;
        m_functions[9][9] = FUN_1414ca660;
    }
    // Forced inline: the plain-inline form differs by a measured extent; the hknp header is not in the shipped SDK.
    __forceinline void initializeClosestPoints()
    {
        Reset(FUN_1414c2590, FUN_1414c25a0);
        m_functions[4][2] = FUN_1414c3270;
        m_functions[1][1] = FUN_1414c25d0;
        m_functions[3][3] = FUN_1414c3030;
        m_functions[1][2] = FUN_1414c2f30;
        m_functions[3][2] = FUN_1414c3030;
        m_functions[2][1] = FUN_1414c5f60;
        m_functions[3][6] = FUN_1414c3030;
        m_functions[1][3] = FUN_1414c2f50;
        m_functions[3][1] = FUN_1414c6260;
        m_functions[1][4] = FUN_1414c2f90;
        m_functions[2][4] = FUN_1414c5de0;
        m_functions[4][1] = FUN_1414c6560;
        m_functions[4][3] = FUN_1414c3270;
        m_functions[1][5] = FUN_1414c2fb0;
        m_functions[3][4] = FUN_1414c5de0;
        m_functions[5][1] = FUN_1414c60e0;
        m_functions[4][6] = FUN_1414c3270;
        m_functions[1][6] = FUN_1414c2f70;
        m_functions[6][4] = FUN_1414c5de0;
        m_functions[6][1] = FUN_1414c63e0;
        m_functions[5][2] = FUN_1414c3270;
        m_functions[2][2] = FUN_1414c2fd0;
        m_functions[2][5] = FUN_1414c5de0;
        m_functions[6][2] = FUN_1414c2ff0;
        m_functions[5][3] = FUN_1414c3270;
        m_functions[2][6] = FUN_1414c6860;
        m_functions[3][5] = FUN_1414c5de0;
        m_functions[6][6] = FUN_1414c3010;
        m_functions[5][6] = FUN_1414c3270;
        m_functions[2][3] = FUN_1414c66e0;
        m_functions[6][3] = FUN_1414c66e0;
        m_functions[6][5] = FUN_1414c5de0;
        m_functions[4][4] = FUN_1414c35b0;
        m_functions[4][5] = FUN_1414c35b0;
        m_functions[5][4] = FUN_1414c35b0;
        m_functions[5][5] = FUN_1414c35b0;
        registerSpecialTypes(~0u, FUN_1414c9010, FUN_1414c8af0, FUN_1414c7ec0, FUN_1414c78c0, FUN_1414ca0b0,
                             FUN_1414c9ad0);
        m_functions[8][8] = FUN_1414c8d80;
        m_functions[7][7] = FUN_1414c7b90;
        m_functions[9][9] = FUN_1414c9d90;
    }
};
class hknpCollisionQueryDispatcherBase
{
  public:
    int m_shapeTypeToDispatchType[20];
    hknpQueryDispatchTable m_closestPoints, m_shapeCast;
    static __forceinline void *operator new(unsigned __int64 size)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }
    static void operator delete(void *, unsigned __int64);
    // Forced inline: the plain-inline form differs by a measured extent; the hknp header is not in the shipped SDK.
    __forceinline hknpCollisionQueryDispatcherBase()
    {
        for (int i = 0; i < 20; i++)
        {
            int type;
            switch (i)
            {
            case 15:
                type = 0;
                break;
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
                type = 1;
                break;
            case 5:
                type = 2;
                break;
            case 6:
                type = 3;
                break;
            case 7:
                type = 4;
                break;
            case 8:
                type = 5;
                break;
            case 9:
            case 10:
                type = 6;
                break;
            case 16:
            case 17:
            case 18:
            case 19:
                type = 10;
                break;
            case 14:
                type = 7;
                break;
            case 12:
            case 13:
                type = 8;
                break;
            case 11:
                type = 9;
                break;
            default:
                type = 11;
                break;
            }
            m_shapeTypeToDispatchType[i] = type;
        }

        m_closestPoints.initializeClosestPoints();
        m_shapeCast.initializeShapeCast();
    }
};

class hknpWorldSignals
{
  public:
    ~hknpWorldSignals();
    class WorldDestroyedSignal : public hkSignal1<hknpWorld *>
    {
      public:
    };

    static_assert(sizeof(WorldDestroyedSignal) == 0x08, "public layout");

    class WorldShiftedSignal : public hkSignal2<hknpWorld *, const hkVector4 &>
    {
      public:
    };

    static_assert(sizeof(WorldShiftedSignal) == 0x08, "public layout");

    class BodyBufferFullSignal : public hkSignal2<hknpWorld *, hknpBodyManager *>
    {
      public:
    };

    static_assert(sizeof(BodyBufferFullSignal) == 0x08, "public layout");

    class BodyBufferChangedSignal : public hkSignal2<hknpWorld *, hknpBodyManager *>
    {
      public:
    };

    static_assert(sizeof(BodyBufferChangedSignal) == 0x08, "public layout");

    class BodyCreatedSignal : public hkSignal3<hknpWorld *, const hknpBodyCinfo *, hknpBodyId>
    {
      public:
    };

    static_assert(sizeof(BodyCreatedSignal) == 0x08, "public layout");

    class BodyAddedSignal : public hkSignal2<hknpWorld *, hknpBodyId>
    {
      public:
    };

    static_assert(sizeof(BodyAddedSignal) == 0x08, "public layout");

    class BodyRemovedSignal : public hkSignal2<hknpWorld *, hknpBodyId>
    {
      public:
    };

    static_assert(sizeof(BodyRemovedSignal) == 0x08, "public layout");

    class BodyDestroyedSignal : public hkSignal2<hknpWorld *, hknpBodyId>
    {
      public:
    };

    static_assert(sizeof(BodyDestroyedSignal) == 0x08, "public layout");

    class MotionBufferFullSignal : public hkSignal2<hknpWorld *, hknpMotionManager *>
    {
      public:
    };

    static_assert(sizeof(MotionBufferFullSignal) == 0x08, "public layout");

    class MotionBufferChangedSignal : public hkSignal2<hknpWorld *, hknpMotionManager *>
    {
      public:
    };

    static_assert(sizeof(MotionBufferChangedSignal) == 0x08, "public layout");

    class MotionCreatedSignal : public hkSignal3<hknpWorld *, const hknpMotionCinfo *, hknpMotionId>
    {
      public:
    };

    static_assert(sizeof(MotionCreatedSignal) == 0x08, "public layout");

    class MotionDestroyedSignal : public hkSignal2<hknpWorld *, hknpMotionId>
    {
      public:
    };

    static_assert(sizeof(MotionDestroyedSignal) == 0x08, "public layout");

    class StaticBodyMovedSignal : public hkSignal2<hknpWorld *, hknpBodyId>
    {
      public:
    };

    static_assert(sizeof(StaticBodyMovedSignal) == 0x08, "public layout");

    class BodySwitchStaticDynamicSignal : public hkSignal3<hknpWorld *, hknpBodyId, bool>
    {
      public:
    };

    static_assert(sizeof(BodySwitchStaticDynamicSignal) == 0x08, "public layout");

    class BodyAttachToCompoundSignal : public hkSignal3<hknpWorld *, hknpBodyId, hknpBodyId>
    {
      public:
    };

    static_assert(sizeof(BodyAttachToCompoundSignal) == 0x08, "public layout");

    class BodyDetachToCompoundSignal : public hkSignal3<hknpWorld *, hknpBodyId, hknpMotionId>
    {
      public:
    };

    static_assert(sizeof(BodyDetachToCompoundSignal) == 0x08, "public layout");

    class BodyShapeSetSignal : public hkSignal3<hknpWorld *, hknpBodyId, hkRefPtr<const hknpShape> &>
    {
      public:
    };

    static_assert(sizeof(BodyShapeSetSignal) == 0x08, "public layout");

    class BodyChangedSignal : public hkSignal2<hknpWorld *, hknpBodyId>
    {
      public:
    };

    static_assert(sizeof(BodyChangedSignal) == 0x08, "public layout");

    class ConstraintBufferFullSignal : public hkSignal2<hknpWorld *, hknpConstraintManager *>
    {
      public:
    };

    static_assert(sizeof(ConstraintBufferFullSignal) == 0x08, "public layout");

    class ConstraintBufferChangedSignal : public hkSignal2<hknpWorld *, hknpConstraintManager *>
    {
      public:
    };

    static_assert(sizeof(ConstraintBufferChangedSignal) == 0x08, "public layout");

    class ConstraintCreatedSignal : public hkSignal3<hknpWorld *, const hknpConstraintCinfo *,
                                                     hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant>>
    {
      public:
    };

    static_assert(sizeof(ConstraintCreatedSignal) == 0x08, "public layout");

    class ConstraintDestroyedSignal
        : public hkSignal2<hknpWorld *, hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant>>
    {
      public:
    };

    static_assert(sizeof(ConstraintDestroyedSignal) == 0x08, "public layout");

    class ConstraintEnabledSignal
        : public hkSignal2<hknpWorld *, hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant>>
    {
      public:
    };

    static_assert(sizeof(ConstraintEnabledSignal) == 0x08, "public layout");

    class ConstraintDisabledSignal
        : public hkSignal2<hknpWorld *, hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant>>
    {
      public:
    };

    static_assert(sizeof(ConstraintDisabledSignal) == 0x08, "public layout");

    class ImmediateConstraintAddedSignal : public hkSignal2<hknpWorld *, hknpConstraint *>
    {
      public:
    };

    static_assert(sizeof(ImmediateConstraintAddedSignal) == 0x08, "public layout");

    class PreCollideSignal : public hkSignal2<hknpWorld *, const hknpStepInput &>
    {
      public:
    };

    static_assert(sizeof(PreCollideSignal) == 0x08, "public layout");

    class PostCollideSignal : public hkSignal2<hknpWorld *, hknpSolverData *>
    {
      public:
    };

    static_assert(sizeof(PostCollideSignal) == 0x08, "public layout");

    class PreSolveSignal : public hkSignal2<hknpWorld *, hknpSolverData *>
    {
      public:
    };

    static_assert(sizeof(PreSolveSignal) == 0x08, "public layout");

    class PostSolveSignal : public hkSignal1<hknpWorld *>
    {
      public:
    };

    static_assert(sizeof(PostSolveSignal) == 0x08, "public layout");

    // members
    WorldDestroyedSignal worldDestroyed;                     // 0x00
    WorldShiftedSignal worldShifted;                         // 0x08
    BodyBufferFullSignal bodyBufferFull;                     // 0x10
    BodyBufferChangedSignal bodyBufferChanged;               // 0x18
    BodyCreatedSignal bodyCreated;                           // 0x20
    BodyAddedSignal bodyAdded;                               // 0x28
    BodyRemovedSignal bodyRemoved;                           // 0x30
    BodyDestroyedSignal bodyDestroyed;                       // 0x38
    MotionBufferFullSignal motionBufferFull;                 // 0x40
    MotionBufferChangedSignal motionBufferChanged;           // 0x48
    MotionCreatedSignal motionCreated;                       // 0x50
    MotionDestroyedSignal motionDestroyed;                   // 0x58
    StaticBodyMovedSignal staticBodyMoved;                   // 0x60
    BodySwitchStaticDynamicSignal bodySwitchStaticDynamic;   // 0x68
    BodyAttachToCompoundSignal bodyAttached;                 // 0x70
    BodyDetachToCompoundSignal bodyDetached;                 // 0x78
    BodyShapeSetSignal bodyShapeChanged;                     // 0x80
    BodyChangedSignal bodyChanged;                           // 0x88
    ConstraintBufferFullSignal constraintBufferFull;         // 0x90
    ConstraintBufferChangedSignal constraintBufferChanged;   // 0x98
    ConstraintCreatedSignal constraintCreated;               // 0xA0
    ConstraintDestroyedSignal constraintDestroyed;           // 0xA8
    ConstraintEnabledSignal constraintEnabled;               // 0xB0
    ConstraintDisabledSignal constraintDisabled;             // 0xB8
    ImmediateConstraintAddedSignal immediateConstraintAdded; // 0xC0
    PreCollideSignal preCollide;                             // 0xC8
    PostCollideSignal postCollide;                           // 0xD0
    PreSolveSignal preSolve;                                 // 0xD8
    PostSolveSignal postSolve;                               // 0xE0
};

struct hknpSolverVelocity
{
    float m_linearVelocity[4];
    float m_angularVelocity[4];
};
struct hknpSolverSumVelocity
{
    float m_linearVelocity[4];
    float m_angularVelocity[4];
};
static_assert(sizeof(hknpSolverVelocity) == 32, "solver velocity storage");

class hknpWorld : public hkReferencedObject
{
  public:
    hknpWorld(const hknpWorldCinfo &);
    void setShapeTagCodec(hknpShapeTagCodec *);
    hknpEventSignal &getEventSignal(hknpEventType::Enum);

    enum SimulationStage
    {
        SIMULATION_DONE = 1
    };
    virtual ~hknpWorld();
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hknpConstraintManager m_constraintManager;
    hknpModifierManager *m_modifierManager;
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
    hkBlockStreamAllocator *m_stepLocalStreamAllocator;
    hknpSimulation *m_simulation;
    hknpSpaceSplitter *m_spaceSplitter;
    hknpBroadPhase *m_broadPhase;
    hkIntSpaceUtil m_intSpaceUtil;
    hkSimdFloat32 m_collisionTolerance;
    hknpCollisionCacheManager *m_collisionCacheManager;
    hknpCollisionDispatcher *m_collisionDispatcher;
    hknpCollisionQueryDispatcherBase *m_collisionQueryDispatcher;
    hkBool m_contactCachingEnabled;
    hkBlockStream<char> m_lastFrameContactData;
    hknpContactSolverType::Enum m_contactSolverType;
    hknpContactConstraintSolver *m_contactSolver;
    hknpConstraintAtomSolver *m_constraintAtomSolver;
    hknpSolverInfo m_solverInfo;
    hkBool m_enableSolverDynamicScheduling;
    hkArray<hknpSolverVelocity, hkContainerHeapAllocator> m_solverVelocities;
    hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator> m_solverSumVelocities;
    hkBool m_deactivationEnabled;
    hknpDeactivationManager *m_deactivationManager;
    hkBool m_deleteCachesOnDeactivation;
    hknpWorldSignals m_signals;
    hkPrimaryCommandDispatcher *m_commandDispatcher;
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
    hknpNullShapeTagCodec *m_nullShapeTagCodec;
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
    hkBool m_consistencyChecksEnabled;
    hknpPostCollideTask *m_postCollideTask;
    hknpPostSolveTask *m_postSolveTask;
    hkEnum<SimulationStage, unsigned int> m_simulationStage;
    hknpSimulationContext *m_simulationContext;
    hknpActionManager *m_actionManager;
    hkEnum<hknpWorldCinfo::SimulationType, unsigned char> m_simulationType;
    hkBool m_mergeEventsBeforeDispatch;
    hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior, unsigned char> m_leavingBroadPhaseBehavior;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
    hknpEventDispatcher *getEventDispatcher() const
    {
        hknpThreadSafetyCheck::ReadAccess access(m_threadSafetyCheck);
        return m_eventDispatcher.val();
    }
};
class __single_inheritance hknpWorldEx : public hknpWorld
{
  public:
    // freezeBodiesWhichLeftTheBroadPhase
    void FUN_1414c5340(const hknpEventHandlerInput &, const hknpEvent &);
    // removeBodiesWhichLeftTheBroadPhase
    void FUN_1414c5320(const hknpEventHandlerInput &, const hknpEvent &);
    void onMaterialModifiedSignal(hknpMaterialId);
    void onMaterialAddedSignal(hknpMaterialId);
    void onQualityModifiedSignal(hknpBodyQualityId);
};

// src: PC_PDB_2019 0x1414ba770
hknpWorld::hknpWorld(const hknpWorldCinfo &cinfo)
    : m_bodyManager(0, cinfo.m_userBodyBuffer, cinfo.m_bodyBufferCapacity),
      m_constraintManager(0, cinfo.m_userConstraintBuffer, cinfo.m_constraintBufferCapacity), m_contactSolver(0),
      m_userData(0), m_actionManager(0)
{
    m_bodyManager.world = this;
    m_constraintManager.world = this;
    m_simulationStage = SIMULATION_DONE;
    m_gravity = cinfo.m_gravity;
    m_collisionTolerance.setFromFloat(cinfo.m_collisionTolerance);
    if (cinfo.m_applyUnitScaleToStaticConstants)
    {
        hkSimdFloat32 unitScale;
        unitScale.setFromFloat(cinfo.m_unitScale);
        DAT_145b06dd0.m_real = _mm_mul_ps(unitScale.m_real, DAT_145b06dc0.m_real);
    }
    m_persistentStreamAllocator = cinfo.m_persistentStreamAllocator;
    m_solverInfo.m_unitScale.setFromFloat(cinfo.m_unitScale);
    m_solverInfo.m_collisionAccuracy.setFromFloat(cinfo.m_relativeCollisionAccuracy * cinfo.m_unitScale);
    m_solverInfo.setTauAndDamping(cinfo.m_solverTau, cinfo.m_solverDamp);
    m_solverInfo.setStepInfo(m_gravity, cinfo.m_collisionTolerance, cinfo.m_defaultSolverTimestep,
                             cinfo.m_solverIterations, cinfo.m_solverMicrosteps);
    m_solverInfo.m_maxApproachSpeedForHighQualitySolver = cinfo.m_maxApproachSpeedForHighQualitySolver;

    if (cinfo.m_materialLibrary.val() == 0)
        m_materialLibrary.setAndDontIncrementRefCount(new hknpMaterialLibrary(16));
    else
        m_materialLibrary = cinfo.m_materialLibrary;
    m_materialLibrary->m_materialAdded.subscribe(static_cast<hknpWorldEx *>(this),
                                                 &hknpWorldEx::onMaterialAddedSignal, "hknpWorldEx");
    m_materialLibrary->m_materialModified.subscribe(static_cast<hknpWorldEx *>(this),
                                                    &hknpWorldEx::onMaterialModifiedSignal, "hknpWorldEx");
    m_dirtyMaterials.setSizeAndFill(0, m_materialLibrary->m_materials.m_elements.getSize(), 0);

    if (cinfo.m_motionPropertiesLibrary.val() == 0)
    {
        hknpMotionPropertiesLibrary *library = new hknpMotionPropertiesLibrary(16);
        m_motionPropertiesLibrary.setAndDontIncrementRefCount(library);
        library->initialize(this);
    }
    else
        m_motionPropertiesLibrary = cinfo.m_motionPropertiesLibrary;

    if (cinfo.m_qualityLibrary.val() == 0)
    {
        m_qualityLibrary.setAndDontIncrementRefCount(new hknpBodyQualityLibrary());
        hknpBodyQualityLibraryCinfo bqtCinfo;
        bqtCinfo.m_unitScale = cinfo.m_unitScale;
        bqtCinfo.m_enableWeldingForDefaultObjects = cinfo.m_enableWeldingForDefaultObjects;
        bqtCinfo.m_enableWeldingForCriticalObjects = cinfo.m_enableWeldingForCriticalObjects;
        hkBool enableContactCaching = cinfo.m_enableContactCaching;
        if (cinfo.m_contactSolverType != hknpContactSolverType::STREAM)
            enableContactCaching = false;
        bqtCinfo.m_enableContactCaching = enableContactCaching;
        m_qualityLibrary->initialize(bqtCinfo);
    }
    else
        m_qualityLibrary = cinfo.m_qualityLibrary;
    m_qualityLibrary->m_qualityModified.subscribe(static_cast<hknpWorldEx *>(this),
                                                  &hknpWorldEx::onQualityModifiedSignal, "hknpWorldEx");
    m_dirtyQualities.setSizeAndFill(0, 32, 0);

    m_commandDispatcher = new hkPrimaryCommandDispatcher();
    m_mergeEventsBeforeDispatch = cinfo.m_mergeEventsBeforeDispatch;
    if (cinfo.m_mergeEventsBeforeDispatch)
        m_eventDispatcher = new hknpEventMergeAndDispatcher(this);
    else
        m_eventDispatcher = new hknpEventDispatcher(this);
    hknpApiCommandProcessor *api = new hknpApiCommandProcessor(this);
    hknpInternalCommandProcessor *internal = new hknpInternalCommandProcessor(this);
    hkDebugCommandProcessor *debug = new hkDebugCommandProcessor();
    m_internalPhysicsCommandDispatcher = internal;
    m_commandDispatcher->registerDispatcher(hkCommand::TYPE_DEBUG_DISPLAY, debug);
    m_commandDispatcher->registerDispatcher(hkCommand::TYPE_PHYSICS_API, api);
    m_commandDispatcher->registerDispatcher(hkCommand::TYPE_PHYSICS_EVENTS, m_eventDispatcher.val());
    m_commandDispatcher->registerDispatcher(hkCommand::TYPE_PHYSICS_INTERNAL, internal);
    api->removeReference();
    internal->removeReference();
    debug->removeReference();
    m_eventDispatcher->removeReference();

    m_simulationType = cinfo.m_simulationType;
    if (cinfo.m_simulationType == hknpWorldCinfo::SIMULATION_TYPE_SINGLE_THREADED)
        m_spaceSplitter = new hknpSingleCellSpaceSplitter();
    else
        m_spaceSplitter = new hknpDynamicSpaceSplitter(cinfo.m_numSplitterCells);
    m_contactCachingEnabled = cinfo.m_enableContactCaching;
    m_intSpaceUtil.set(cinfo.m_broadPhaseAabb);
    if (cinfo.m_broadPhaseConfig.val())
        m_broadPhase = new hknpHybridBroadPhase(cinfo.m_bodyBufferCapacity, cinfo.m_broadPhaseConfig.val());
    else
    {
        hknpDefaultBroadPhaseConfig *config = new hknpDefaultBroadPhaseConfig();
        m_broadPhase = new hknpHybridBroadPhase(cinfo.m_bodyBufferCapacity, config);
        config->removeReference();
    }
    m_nullShapeTagCodec = new hknpNullShapeTagCodec();
    m_collisionDispatcher = new hknpCollisionDispatcher();
    m_deactivationManager = new hknpDeactivationManager(cinfo.m_largeIslandSize);
    m_deactivationManager->m_world = this;
    m_deactivationEnabled = cinfo.m_enableDeactivation;
    m_deleteCachesOnDeactivation = cinfo.m_deleteCachesOnDeactivation;
    m_motionManager.initialize(cinfo.m_userMotionBuffer, cinfo.m_motionBufferCapacity, &m_bodyManager,
                               *m_spaceSplitter);
    m_bodyManager.motionManager = &m_motionManager;
    int extra = 0;
    if (cinfo.m_simulationType != hknpWorldCinfo::SIMULATION_TYPE_SINGLE_THREADED)
        extra = 0x210;
    m_solverVelocities.reserve(cinfo.m_motionBufferCapacity + extra);
    m_solverSumVelocities.reserve(cinfo.m_motionBufferCapacity + extra);
    if (cinfo.m_motionBufferCapacity > m_deactivationManager->m_deactivationStates.getSize())
        m_deactivationManager->m_deactivationStates.setSize(cinfo.m_motionBufferCapacity);
    m_deactivationManager->m_deactivationStates[0].initDeactivationState(0, true);
    m_constraintAtomSolver = new hknpConstraintAtomSolver();
    if (cinfo.m_contactSolverType == hknpContactSolverType::MX)
        m_contactSolver = new hknpMxContactSolver();
    else
        m_contactSolver = new hknpStreamContactSolver();
    m_contactSolverType = m_contactSolver->getContactSolverType();
    {
        hkThreadLocalBlockStreamAllocator alloc(m_persistentStreamAllocator.val(), -1);
        m_collisionCacheManager = new hknpCollisionCacheManager(&alloc, m_spaceSplitter->m_numCells);
        alloc.clear();
        m_lastFrameContactData.initBlockStream(&alloc, false);
    }
    m_modifierManager = new hknpModifierManager();
    m_defaultModifierSet = new hknpDefaultModifierSet();
    FUN_1414c54b0(&cinfo, m_defaultModifierSet.val(), m_contactSolver, m_constraintAtomSolver, m_modifierManager);
    setShapeTagCodec(cinfo.m_shapeTagCodec.val());
    m_leavingBroadPhaseBehavior = cinfo.m_leavingBroadPhaseBehavior;
    if (cinfo.m_leavingBroadPhaseBehavior == hknpWorldCinfo::ON_LEAVING_BROAD_PHASE_FREEZE_BODY)
        getEventSignal(hknpEventType::BODY_EXITED_BROAD_PHASE)
            .subscribe(static_cast<hknpWorldEx *>(this), &hknpWorldEx::FUN_1414c5340,
                       "hknpWorld::freezeBodiesWhichLeftTheBroadPhase");
    else if (cinfo.m_leavingBroadPhaseBehavior == hknpWorldCinfo::ON_LEAVING_BROAD_PHASE_REMOVE_BODY)
        getEventSignal(hknpEventType::BODY_EXITED_BROAD_PHASE)
            .subscribe(static_cast<hknpWorldEx *>(this), &hknpWorldEx::FUN_1414c5320,
                       "hknpWorld::removeBodiesWhichLeftTheBroadPhase");
    m_enableSolverDynamicScheduling = cinfo.m_enableSolverDynamicScheduling;
    if (cinfo.m_simulationType == hknpWorldCinfo::SIMULATION_TYPE_SINGLE_THREADED)
        m_simulation = new hknpSingleThreadedSimulation();
    else
        m_simulation = new hknpMultithreadedSimulation();
    m_postCollideTask = new hknpPostCollideTask();
    m_postSolveTask = new hknpPostSolveTask();
    m_collisionQueryDispatcher = new hknpCollisionQueryDispatcherBase();
    if (cinfo.m_collisionFilter.val() && cinfo.m_collisionFilter->m_type == hknpCollisionFilter::TYPE_CONSTRAINT)
        static_cast<hknpConstraintCollisionFilter *>(cinfo.m_collisionFilter.val())->subscribeToWorld(this);
    m_consistencyChecksEnabled = false;
}

static_assert(sizeof(hknpWorld) == 1744, "world layout");
static_assert(offsetof(hknpWorld, m_bodyManager) == 16, "world field m_bodyManager");
static_assert(offsetof(hknpWorld, m_motionManager) == 216, "world field m_motionManager");
static_assert(offsetof(hknpWorld, m_constraintManager) == 288, "world field m_constraintManager");
static_assert(offsetof(hknpWorld, m_modifierManager) == 336, "world field m_modifierManager");
static_assert(offsetof(hknpWorld, m_persistentStreamAllocator) == 344, "world field m_persistentStreamAllocator");
static_assert(offsetof(hknpWorld, m_stepLocalStreamAllocator) == 352, "world field m_stepLocalStreamAllocator");
static_assert(offsetof(hknpWorld, m_simulation) == 360, "world field m_simulation");
static_assert(offsetof(hknpWorld, m_spaceSplitter) == 368, "world field m_spaceSplitter");
static_assert(offsetof(hknpWorld, m_broadPhase) == 376, "world field m_broadPhase");
static_assert(offsetof(hknpWorld, m_intSpaceUtil) == 384, "world field m_intSpaceUtil");
static_assert(offsetof(hknpWorld, m_collisionTolerance) == 480, "world field m_collisionTolerance");
static_assert(offsetof(hknpWorld, m_collisionCacheManager) == 496, "world field m_collisionCacheManager");
static_assert(offsetof(hknpWorld, m_collisionDispatcher) == 504, "world field m_collisionDispatcher");
static_assert(offsetof(hknpWorld, m_collisionQueryDispatcher) == 512, "world field m_collisionQueryDispatcher");
static_assert(offsetof(hknpWorld, m_contactCachingEnabled) == 520, "world field m_contactCachingEnabled");
static_assert(offsetof(hknpWorld, m_lastFrameContactData) == 528, "world field m_lastFrameContactData");
static_assert(offsetof(hknpWorld, m_contactSolverType) == 784, "world field m_contactSolverType");
static_assert(offsetof(hknpWorld, m_contactSolver) == 792, "world field m_contactSolver");
static_assert(offsetof(hknpWorld, m_constraintAtomSolver) == 800, "world field m_constraintAtomSolver");
static_assert(offsetof(hknpWorld, m_solverInfo) == 816, "world field m_solverInfo");
static_assert(offsetof(hknpWorld, m_enableSolverDynamicScheduling) == 1136,
              "world field m_enableSolverDynamicScheduling");
static_assert(offsetof(hknpWorld, m_solverVelocities) == 1144, "world field m_solverVelocities");
static_assert(offsetof(hknpWorld, m_solverSumVelocities) == 1160, "world field m_solverSumVelocities");
static_assert(offsetof(hknpWorld, m_deactivationEnabled) == 1176, "world field m_deactivationEnabled");
static_assert(offsetof(hknpWorld, m_deactivationManager) == 1184, "world field m_deactivationManager");
static_assert(offsetof(hknpWorld, m_deleteCachesOnDeactivation) == 1192, "world field m_deleteCachesOnDeactivation");
static_assert(offsetof(hknpWorld, m_signals) == 1200, "world field m_signals");
static_assert(offsetof(hknpWorld, m_commandDispatcher) == 1432, "world field m_commandDispatcher");
static_assert(offsetof(hknpWorld, m_traceDispatcher) == 1440, "world field m_traceDispatcher");
static_assert(offsetof(hknpWorld, m_userData) == 1448, "world field m_userData");
static_assert(offsetof(hknpWorld, m_gravity) == 1456, "world field m_gravity");
static_assert(offsetof(hknpWorld, m_defaultModifierSet) == 1472, "world field m_defaultModifierSet");
static_assert(offsetof(hknpWorld, m_materialLibrary) == 1480, "world field m_materialLibrary");
static_assert(offsetof(hknpWorld, m_motionPropertiesLibrary) == 1488, "world field m_motionPropertiesLibrary");
static_assert(offsetof(hknpWorld, m_qualityLibrary) == 1496, "world field m_qualityLibrary");
static_assert(offsetof(hknpWorld, m_dirtyMaterials) == 1504, "world field m_dirtyMaterials");
static_assert(offsetof(hknpWorld, m_dirtyQualities) == 1528, "world field m_dirtyQualities");
static_assert(offsetof(hknpWorld, m_shapeManager) == 1552, "world field m_shapeManager");
static_assert(offsetof(hknpWorld, m_shapeTagCodec) == 1592, "world field m_shapeTagCodec");
static_assert(offsetof(hknpWorld, m_nullShapeTagCodec) == 1600, "world field m_nullShapeTagCodec");
static_assert(offsetof(hknpWorld, m_eventDispatcher) == 1608, "world field m_eventDispatcher");
static_assert(offsetof(hknpWorld, m_internalPhysicsCommandDispatcher) == 1616,
              "world field m_internalPhysicsCommandDispatcher");
static_assert(offsetof(hknpWorld, m_consistencyChecksEnabled) == 1624, "world field m_consistencyChecksEnabled");
static_assert(offsetof(hknpWorld, m_postCollideTask) == 1632, "world field m_postCollideTask");
static_assert(offsetof(hknpWorld, m_postSolveTask) == 1640, "world field m_postSolveTask");
static_assert(offsetof(hknpWorld, m_simulationStage) == 1648, "world field m_simulationStage");
static_assert(offsetof(hknpWorld, m_simulationContext) == 1656, "world field m_simulationContext");
static_assert(offsetof(hknpWorld, m_actionManager) == 1664, "world field m_actionManager");
static_assert(offsetof(hknpWorld, m_simulationType) == 1672, "world field m_simulationType");
static_assert(offsetof(hknpWorld, m_mergeEventsBeforeDispatch) == 1673, "world field m_mergeEventsBeforeDispatch");
static_assert(offsetof(hknpWorld, m_leavingBroadPhaseBehavior) == 1674, "world field m_leavingBroadPhaseBehavior");
static_assert(offsetof(hknpWorld, m_threadSafetyCheck) == 1680, "world field m_threadSafetyCheck");

static_assert(sizeof(hknpWorldCinfo) == 256, "construction info layout");
static_assert(offsetof(hknpWorldCinfo, m_bodyBufferCapacity) == 0, "construction field m_bodyBufferCapacity");
static_assert(offsetof(hknpWorldCinfo, m_userBodyBuffer) == 8, "construction field m_userBodyBuffer");
static_assert(offsetof(hknpWorldCinfo, m_motionBufferCapacity) == 16, "construction field m_motionBufferCapacity");
static_assert(offsetof(hknpWorldCinfo, m_userMotionBuffer) == 24, "construction field m_userMotionBuffer");
static_assert(offsetof(hknpWorldCinfo, m_constraintBufferCapacity) == 32,
              "construction field m_constraintBufferCapacity");
static_assert(offsetof(hknpWorldCinfo, m_userConstraintBuffer) == 40, "construction field m_userConstraintBuffer");
static_assert(offsetof(hknpWorldCinfo, m_persistentStreamAllocator) == 48,
              "construction field m_persistentStreamAllocator");
static_assert(offsetof(hknpWorldCinfo, m_materialLibrary) == 56, "construction field m_materialLibrary");
static_assert(offsetof(hknpWorldCinfo, m_motionPropertiesLibrary) == 64,
              "construction field m_motionPropertiesLibrary");
static_assert(offsetof(hknpWorldCinfo, m_qualityLibrary) == 72, "construction field m_qualityLibrary");
static_assert(offsetof(hknpWorldCinfo, m_simulationType) == 80, "construction field m_simulationType");
static_assert(offsetof(hknpWorldCinfo, m_numSplitterCells) == 84, "construction field m_numSplitterCells");
static_assert(offsetof(hknpWorldCinfo, m_gravity) == 96, "construction field m_gravity");
static_assert(offsetof(hknpWorldCinfo, m_enableContactCaching) == 112, "construction field m_enableContactCaching");
static_assert(offsetof(hknpWorldCinfo, m_mergeEventsBeforeDispatch) == 113,
              "construction field m_mergeEventsBeforeDispatch");
static_assert(offsetof(hknpWorldCinfo, m_leavingBroadPhaseBehavior) == 114,
              "construction field m_leavingBroadPhaseBehavior");
static_assert(offsetof(hknpWorldCinfo, m_broadPhaseAabb) == 128, "construction field m_broadPhaseAabb");
static_assert(offsetof(hknpWorldCinfo, m_broadPhaseConfig) == 160, "construction field m_broadPhaseConfig");
static_assert(offsetof(hknpWorldCinfo, m_collisionFilter) == 168, "construction field m_collisionFilter");
static_assert(offsetof(hknpWorldCinfo, m_shapeTagCodec) == 176, "construction field m_shapeTagCodec");
static_assert(offsetof(hknpWorldCinfo, m_collisionTolerance) == 184, "construction field m_collisionTolerance");
static_assert(offsetof(hknpWorldCinfo, m_relativeCollisionAccuracy) == 188,
              "construction field m_relativeCollisionAccuracy");
static_assert(offsetof(hknpWorldCinfo, m_enableWeldingForDefaultObjects) == 192,
              "construction field m_enableWeldingForDefaultObjects");
static_assert(offsetof(hknpWorldCinfo, m_enableWeldingForCriticalObjects) == 193,
              "construction field m_enableWeldingForCriticalObjects");
static_assert(offsetof(hknpWorldCinfo, m_solverTau) == 196, "construction field m_solverTau");
static_assert(offsetof(hknpWorldCinfo, m_solverDamp) == 200, "construction field m_solverDamp");
static_assert(offsetof(hknpWorldCinfo, m_solverIterations) == 204, "construction field m_solverIterations");
static_assert(offsetof(hknpWorldCinfo, m_solverMicrosteps) == 208, "construction field m_solverMicrosteps");
static_assert(offsetof(hknpWorldCinfo, m_defaultSolverTimestep) == 212, "construction field m_defaultSolverTimestep");
static_assert(offsetof(hknpWorldCinfo, m_maxApproachSpeedForHighQualitySolver) == 216,
              "construction field m_maxApproachSpeedForHighQualitySolver");
static_assert(offsetof(hknpWorldCinfo, m_enableDeactivation) == 220, "construction field m_enableDeactivation");
static_assert(offsetof(hknpWorldCinfo, m_deleteCachesOnDeactivation) == 221,
              "construction field m_deleteCachesOnDeactivation");
static_assert(offsetof(hknpWorldCinfo, m_largeIslandSize) == 224, "construction field m_largeIslandSize");
static_assert(offsetof(hknpWorldCinfo, m_enableSolverDynamicScheduling) == 228,
              "construction field m_enableSolverDynamicScheduling");
static_assert(offsetof(hknpWorldCinfo, m_contactSolverType) == 232, "construction field m_contactSolverType");
static_assert(offsetof(hknpWorldCinfo, m_unitScale) == 236, "construction field m_unitScale");
static_assert(offsetof(hknpWorldCinfo, m_applyUnitScaleToStaticConstants) == 240,
              "construction field m_applyUnitScaleToStaticConstants");
static_assert(sizeof(hknpMaterialLibrary) == 64, "hknpMaterialLibrary allocation size");
static_assert(sizeof(hknpMotionPropertiesLibrary) == 64, "hknpMotionPropertiesLibrary allocation size");
static_assert(sizeof(hknpBodyQualityLibrary) == 544, "hknpBodyQualityLibrary allocation size");
static_assert(sizeof(hknpEventDispatcher) == 88, "hknpEventDispatcher allocation size");
static_assert(sizeof(hknpEventMergeAndDispatcher) == 104, "hknpEventMergeAndDispatcher allocation size");
static_assert(sizeof(hknpApiCommandProcessor) == 24, "hknpApiCommandProcessor allocation size");
static_assert(sizeof(hknpInternalCommandProcessor) == 40, "hknpInternalCommandProcessor allocation size");
static_assert(sizeof(hkDebugCommandProcessor) == 16, "hkDebugCommandProcessor allocation size");
static_assert(sizeof(hknpSingleCellSpaceSplitter) == 40, "hknpSingleCellSpaceSplitter allocation size");
static_assert(sizeof(hknpDynamicSpaceSplitter) == 368, "hknpDynamicSpaceSplitter allocation size");
static_assert(sizeof(hknpHybridBroadPhase) == 160, "hknpHybridBroadPhase allocation size");
static_assert(sizeof(hknpDefaultBroadPhaseConfig) == 48, "hknpDefaultBroadPhaseConfig allocation size");
static_assert(sizeof(hknpNullShapeTagCodec) == 24, "hknpNullShapeTagCodec allocation size");
static_assert(sizeof(hknpCollisionDispatcher) == 208, "hknpCollisionDispatcher allocation size");
static_assert(sizeof(hknpDeactivationManager) == 200, "hknpDeactivationManager allocation size");
static_assert(sizeof(hknpConstraintAtomSolver) == 16, "hknpConstraintAtomSolver allocation size");
static_assert(sizeof(hknpMxContactSolver) == 16, "hknpMxContactSolver allocation size");
static_assert(sizeof(hknpStreamContactSolver) == 16, "hknpStreamContactSolver allocation size");
static_assert(sizeof(hknpModifierManager) == 1560, "hknpModifierManager allocation size");
static_assert(sizeof(hknpCollisionCacheManager) == 3136, "hknpCollisionCacheManager allocation size");
static_assert(sizeof(hknpDefaultModifierSet) == 232, "hknpDefaultModifierSet allocation size");
static_assert(sizeof(hknpSingleThreadedSimulation) == 8, "hknpSingleThreadedSimulation allocation size");
static_assert(sizeof(hknpMultithreadedSimulation) == 416, "hknpMultithreadedSimulation allocation size");
static_assert(sizeof(hknpPostCollideTask) == 32, "hknpPostCollideTask allocation size");
static_assert(sizeof(hknpPostSolveTask) == 32, "hknpPostSolveTask allocation size");
static_assert(sizeof(hknpCollisionQueryDispatcherBase) == 2016, "hknpCollisionQueryDispatcherBase allocation size");
}   // namespace f4m_1414ba770
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
