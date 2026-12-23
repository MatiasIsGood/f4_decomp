// src/f4staging/f4blk_141510000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <type_traits>

// @f4 0x14151f340
namespace f4m_14151f340 {
extern "C" long __cdecl _InterlockedCompareExchange(long* dest, long exchange, long comparand);

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck* m_check;

    __forceinline hknpWriteAccessGuard(hknpThreadSafetyCheck* check)
        : m_check(check)
    {
        check->acquireWriteAccess();
    }

    __forceinline ~hknpWriteAccessGuard()
    {
        m_check->releaseWriteAccess();
    }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void virtualSlot1();
    virtual void virtualSlot2();
    virtual void virtualSlot3();

    __forceinline void addReference()
    {
        if (m_flags == 0)
        {
            return;
        }
        for (;;)
        {
            unsigned int oldWord = m_word;
            unsigned int newWord = (oldWord & 0xffff0000u) | ((oldWord + 1u) & 0xffffu);
            if (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_word), newWord, oldWord) == oldWord)
            {
                break;
            }
        }
    }

    __forceinline void removeReference()
    {
        if (m_flags == 0)
        {
            return;
        }
        for (;;)
        {
            unsigned int oldWord = m_word;
            unsigned int newWord = (oldWord & 0xffff0000u) | ((oldWord - 1u) & 0xffffu);
            if (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_word), newWord, oldWord) == oldWord)
            {
                if (static_cast<short>(newWord & 0xffffu) == 0)
                {
                    virtualSlot3();
                }
                break;
            }
        }
    }

private:
    union
    {
        struct
        {
            unsigned short m_refCount;
            unsigned short m_flags;
        };
        unsigned int m_word;
    };
};

template <class T>
class hkRefPtr
{
public:
    __forceinline hkRefPtr& operator=(T* p)
    {
        T* const newPtr = p;
        if (newPtr)
        {
            newPtr->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = newPtr;
        return *this;
    }

private:
    T* m_pntr;
};

class hknpShapeTagCodec : public hkReferencedObject
{
};

class hknpWorld
{
public:
    unsigned char m_padding00_638[0x638];
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    hknpShapeTagCodec* m_nullShapeTagCodec;
    unsigned char m_padding648_690[0x690 - 0x648];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void setShapeTagCodec(hknpShapeTagCodec* shapeTagCodec);
};

// src: PC_PDB_2019 0x14151f340
void hknpWorld::setShapeTagCodec(hknpShapeTagCodec* shapeTagCodec)
{
    hknpWriteAccessGuard guard(&m_threadSafetyCheck);
    if (!shapeTagCodec)
    {
        m_shapeTagCodec = m_nullShapeTagCodec;
    }
    else
    {
        m_shapeTagCodec = shapeTagCodec;
    }
}
}   // namespace f4m_14151f340

// @f4 0x14151fc50
namespace f4m_14151fc50 {
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];

class hknpWorld;
class hknpBody;
struct hknpBodyId;
struct hknpBodyIdPair;
class hknpCollisionQueryCollector;
class hknpSimulationThreadContext;
class hknpSimulationContext;
struct hkTaskGraph;
struct hkAabb16;
struct hknpRayCastQuery;
class hknpSolverVelocity;
class hknpSolverSumVelocity;

template <class T>
class hkBlockStream;

// src: PC_PDB_2019, body buffer identified by the broad phase query.
class hknpBodyManager
{
public:
    std::aligned_storage<16, 8>::type m_bodyAllocation;
    const hknpBody* m_bodies;
};

// src: PC_PDB_2019, layout extent from hknpWorld.
class hkIntSpaceUtil
{
    std::aligned_storage<96, 16>::type m_storage;
};

// src: PC_PDB_2019 0x1414b2500, 0x1414b2640
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

private:
    std::aligned_storage<64, 8>::type m_state;
};

// src: PC_PDB_2019, virtual query signatures from hknpHybridBroadPhase.
class hknpBroadPhase
{
public:
    struct AabbQuery;
    enum UpdateMode { UPDATE_MODE_DEFAULT };

    virtual ~hknpBroadPhase();
    virtual void addBodies(const hknpBodyId* bodyIds, int count, hknpBody* bodies) = 0;
    virtual void removeBodies(const hknpBodyId* bodyIds, int count, hknpBody* bodies) = 0;
    virtual void markBodiesDirty(hknpBodyId* bodyIds, int count) = 0;
    virtual void update(hknpBody* bodies, UpdateMode mode) = 0;
    virtual void optimize(hknpBody* bodies);
    virtual void buildTaskGraph(hknpWorld* world, hknpSimulationContext* context,
        hkBlockStream<hknpBodyIdPair>* pairs, hkTaskGraph* taskGraph) = 0;
    virtual void getExtents(hkAabb16& bounds) const = 0;
    virtual void findAllPairs(const hknpSimulationThreadContext& context, void* pairs) = 0;
    virtual void findNewPairs(const hknpSimulationThreadContext& context, hknpBody* bodies,
        const hkAabb16* previousAabbs, void* pairs) = 0;
    virtual void queryAabb(const AabbQuery& query, hkArray<hknpBodyId, hkContainerHeapAllocator>& hits) const = 0;
    virtual void queryAabbNmp(const AabbQuery& query, const hkAabb16& bounds, hkAabb* cacheBounds,
        hkArray<hknpBodyId, hkContainerHeapAllocator>& hits) const = 0;
    virtual void castRay(const hknpRayCastQuery& query, const hknpBody* bodies, const hknpWorld& world,
        const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector) const = 0;
};

// src: PC_PDB_2019 0x14151fc50, opaque members retain their enclosing layout.
class hknpWorld : public hkReferencedObject
{
public:
    void castRay(const hknpRayCastQuery& query, hknpCollisionQueryCollector* collector) const;

private:
    union
    {
        hknpBodyManager m_bodyManager;
        std::aligned_storage<200, 8>::type m_bodyManagerStorage;
    };
    std::aligned_storage<72, 8>::type m_motionManager;
    std::aligned_storage<48, 8>::type m_constraintManager;
    class hknpModifierManager* m_modifierManager;
    hkRefPtr<class hkBlockStreamAllocator> m_persistentStreamAllocator;
    class hkBlockStreamAllocator* m_stepLocalStreamAllocator;
    class hknpSimulation* m_simulation;
    class hknpSpaceSplitter* m_spaceSplitter;
    hknpBroadPhase* m_broadPhase;
    hkIntSpaceUtil m_intSpaceUtil;
    hkSimdFloat32 m_collisionTolerance;
    class hknpCollisionCacheManager* m_collisionCacheManager;
    class hknpCollisionDispatcher* m_collisionDispatcher;
    class hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
    hkBool m_contactCachingEnabled;
    std::aligned_storage<256, 16>::type m_lastFrameContactData;
    unsigned int m_contactSolverType;
    class hknpContactConstraintSolver* m_contactSolver;
    class hknpConstraintAtomSolver* m_constraintAtomSolver;
    std::aligned_storage<320, 16>::type m_solverInfo;
    hkBool m_enableSolverDynamicScheduling;
    hkArray<hknpSolverVelocity, hkContainerHeapAllocator> m_solverVelocities;
    hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator> m_solverSumVelocities;
    hkBool m_deactivationEnabled;
    class hknpDeactivationManager* m_deactivationManager;
    hkBool m_deleteCachesOnDeactivation;
    std::aligned_storage<232, 8>::type m_signals;
    class hkPrimaryCommandDispatcher* m_commandDispatcher;
    hkRefPtr<class hkSecondaryCommandDispatcher> m_traceDispatcher;
    hkUint64 m_userData;
    hkVector4f m_gravity;
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;
    hkRefPtr<class hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<class hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<class hknpBodyQualityLibrary> m_qualityLibrary;
    std::aligned_storage<24, 8>::type m_dirtyMaterials;
    std::aligned_storage<24, 8>::type m_dirtyQualities;
    std::aligned_storage<40, 8>::type m_shapeManager;
    hkRefPtr<class hknpShapeTagCodec> m_shapeTagCodec;
    class hknpNullShapeTagCodec* m_nullShapeTagCodec;
    hkRefPtr<class hknpEventDispatcher> m_eventDispatcher;
    hkRefPtr<class hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
    hkBool m_consistencyChecksEnabled;
    class hknpPostCollideTask* m_postCollideTask;
    class hknpPostSolveTask* m_postSolveTask;
    unsigned int m_simulationStage;
    hknpSimulationContext* m_simulationContext;
    class hknpActionManager* m_actionManager;
    unsigned char m_simulationType;
    hkBool m_mergeEventsBeforeDispatch;
    unsigned char m_leavingBroadPhaseBehavior;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 hkMonitorStream and TimerCommand, with stream bounds inferred from timer writes.
class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

// src: reasoned name for the world query's read access scope.
class hknpScopedReadAccess
{
public:
    explicit hknpScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check)
    {
        m_check.acquireReadAccess();
    }

    ~hknpScopedReadAccess()
    {
        m_check.releaseReadAccess();
    }

private:
    hknpThreadSafetyCheck& m_check;
};

// src: PC_PDB_2019 0x14151fc50
void hknpWorld::castRay(const hknpRayCastQuery& query, hknpCollisionQueryCollector* collector) const
{
    hknpScopedReadAccess readAccess(m_threadSafetyCheck);

    hkMonitorStream* monitor = static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    if (monitor->m_end < monitor->m_capacityMinus16) {
        hkMonitorStream::TimerCommand* command = reinterpret_cast<hkMonitorStream::TimerCommand*>(monitor->m_end);
        command->m_commandAndMonitor = "TtWorldCastRay";
        command->m_time0 = static_cast<hkUint32>(__rdtsc());
        monitor->m_end = reinterpret_cast<char*>(command + 1);
    }

    m_broadPhase->castRay(query, m_bodyManager.m_bodies, *this, m_intSpaceUtil, collector);

    if (monitor->m_end < monitor->m_capacityMinus16) {
        hkMonitorStream::TimerCommand* command = reinterpret_cast<hkMonitorStream::TimerCommand*>(monitor->m_end);
        command->m_commandAndMonitor = DAT_142c630d0;
        command->m_time0 = static_cast<hkUint32>(__rdtsc());
        monitor->m_end = reinterpret_cast<char*>(command + 1);
    }

}
}   // namespace f4m_14151fc50
