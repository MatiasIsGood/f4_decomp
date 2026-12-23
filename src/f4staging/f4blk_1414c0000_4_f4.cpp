// src/f4staging/f4blk_1414c0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkAabb16.h"
#include "hknpSolverInfo.h"

// @f4 0x1414c44a0
namespace f4m_1414c44a0 {
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
class hknpThreadSafetyCheck {
    char m_accessState[64];

  public:
    void acquireReadAccess();
    void releaseReadAccess();
    struct ReadAccess {
        hknpThreadSafetyCheck &check;
        explicit ReadAccess(hknpThreadSafetyCheck &owner) : check(owner) { check.acquireReadAccess(); }
        ~ReadAccess() { check.releaseReadAccess(); }
    };
};
struct hknpMotionId : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
class hknpBody {
  public:
    hkTransformf m_transform;
    enum Flags { VALID_BODY_TYPES = 3 };
    hkFlags<Flags, unsigned> m_flags;
    unsigned m_collisionFilterInfo;
    const class hknpShape *m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id, m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned m_broadPhaseId;
    unsigned short m_materialId;
    unsigned char m_qualityId, m_timAngle;
    unsigned short m_maxTimDistance, m_maxContactDistance;
    unsigned m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    unsigned char m_spuFlags, m_shapeSizeDiv16;
    hkHalf m_motionToBodyRotation[4];
    hkUlong m_userData;
};

class hknpBodyManager {
  public:
    struct PropertyBuffer;
    struct ScheduledBodyChange {
        unsigned m_bodyId;
        unsigned short m_flags, m_padding;
        unsigned m_changeIndex;
    };
    class hknpWorld *m_world;
    class hknpMotionManager *m_motionManager;
    hkArray<hknpBody> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<hkAabb16> m_previousAabbs;
    hkArray<hkStringPtr> m_bodyNames;
    hkMap<unsigned short, PropertyBuffer *> m_propertyMap;
    unsigned m_numAllocatedBodies, m_numMarkedBodies, m_peakBodyIndex;
    hkArray<hknpBodyId> m_activeBodyIds;
    hkArray<unsigned char> m_bodyIdToCellIndexMap;
    hkArray<ScheduledBodyChange> m_scheduledBodyChanges;
    hkArray<unsigned> m_scheduledBodyChangeIndices;
    hkArray<hknpBodyId> m_bodiesToAddAsActive, m_bodiesToAddAsInactive;
    struct BodyIterator {
        const hknpBodyManager &manager;
        int index;
        explicit BodyIterator(const hknpBodyManager &owner) : manager(owner), index(0) { next(); }
        void next() {
            while (++index <= int(manager.m_peakBodyIndex))
                if (manager.m_bodies[index].m_flags.anyIsSet(hknpBody::VALID_BODY_TYPES))
                    return;
            index = -1;
        }
    };
    int freeDestroyedBodyIds();
};

extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[], DAT_142dba830[];
class hkMonitorStream {
  public:
    struct TimerCommand {
        const char *command;
        unsigned ticks;
    };
    struct TimerListCommand : TimerCommand {
        const char *first;
    };
    hkPadSpu<char *> m_start, m_end, m_capacity, m_capacityMinus16;
    __forceinline char *getEnd() { return m_end.val(); }
    void timer(char *limit, const char *name) {
        if (getEnd() < limit) {
            TimerCommand *command = reinterpret_cast<TimerCommand *>(getEnd());
            command->command = name;
            command->ticks = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char *>(command + 1);
        }
    }
    void beginList(char *limit, const char *name, const char *first) {
        if (getEnd() < limit) {
            TimerListCommand *command = reinterpret_cast<TimerListCommand *>(getEnd());
            command->command = name;
            command->first = first;
            command->ticks = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char *>(command + 1);
        }
    }
};
class hkBitField {
    hkArray<unsigned> m_words;
    int m_numBits;

  public:
    bool anyIsSet() const {
        int last = m_numBits - 1;
        int mask = static_cast<int>((~(~0u << (last & 31)) << 1) | 1u);
        for (int i = m_words.getSize() - 1; i >= 0; --i, mask = -1) {
            if (m_words[i] & mask)
                return true;
        }
        return false;
    }
    bool get(hkLong index) const { return (m_words.begin()[index >> 5] >> (int(index) & 31)) & 1; }
    void clearAll() { hkString::memSet4(m_words.begin(), 0, m_words.getSize()); }
};
class hknpMotionManager {
    char m_storage[0x48];

  public:
    int deleteMarkedMotions();
};
class hknpConstraintManager {
    char m_storage[0x30];

  public:
    int freeDestroyedConstraintIds();
};
class hknpShapeManager {
    char m_storage[32];

  public:
    hkBool m_anyShapeMutated;
    void processMutatedShapes(hknpWorld *);
};
class hkBlockStreamAllocator;
struct hknpStepInput {
    float m_deltaTime;
    hkBlockStreamAllocator *m_scratchBlockStreamAllocator;
};
class hknpSimulationThreadContext {
    char m_storage[0x3e0];

  public:
    hknpSimulationThreadContext();
};
class hknpSimulationContext {
  public:
    void *m_taskGraph;
    int m_numCpuThreads, m_numSpuThreads;
    hknpSimulationThreadContext m_threadContexts[12];
    hkArray<void *> m_commandGrid;
    struct CommandStream {
        char state[32];
        hkInplaceArrayAligned16<void *, 24> m_blocks;
    } m_deferredCommandStream;
    char m_deferredCommandStreamAllocator[16];
    static void *operator new(size_t size) throw() {
        return hkMemoryRouter::getInstance().heap().blockAlloc(int(size));
    }
    static void operator delete(void *) throw();
    void init(hknpWorld *, const hknpStepInput &, hkBlockStreamAllocator *);
};
class hknpDeactivationManager {
  public:
    void activateMarkedIslands(bool);
};
// The signal takes the address of its subscription list as its first argument.
extern void FUN_1414d3620(void *, hknpWorld *, const hknpStepInput &);
// The call passes the embedded solver settings as its first argument.
extern void FUN_141764970(hknpSolverInfo *, const hkVector4f &, float, float, int, int);
class hknpWorld : public hkReferencedObject {
  public:
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hknpConstraintManager m_constraintManager;
    char m_dispatchers[16];
    hkBlockStreamAllocator *m_stepLocalStreamAllocator;
    char m_broadPhaseState[0x78];
    hkSimdFloat32 m_collisionTolerance;
    char m_solverState[0x140];
    hknpSolverInfo m_solverInfo;
    char m_solverBuffers[0x30];
    hknpDeactivationManager *m_deactivationManager;
    char m_signalsBeforePreCollide[0xd0];
    hkUlong m_preCollideSignal;
    char m_signalsAfterPreCollide[0x30];
    hkVector4f m_gravity;
    char m_libraries[0x20];
    hkBitField m_dirtyMaterials, m_dirtyQualities;
    hknpShapeManager m_shapeManager;
    char m_shapeAndEventState[0x670 - 0x610 - sizeof(hknpShapeManager)];
    enum SimulationStage { IDLE = 1, PRE_COLLIDE = 2, COLLIDE = 4, POST_SOLVE = 64 };
    hkEnum<SimulationStage, unsigned> m_simulationStage;
    hknpSimulationContext *m_simulationContext;
    char m_actionState[0x10];
    hknpThreadSafetyCheck m_threadSafetyCheck;
    enum RebuildMassPropertiesMode { REBUILD_NOW };
    void rebuildBodyCollisionCaches(hknpBodyId);
    void rebuildMotionMassProperties(hknpMotionId, RebuildMassPropertiesMode);
    __forceinline const hknpBody &getBody(int index) {
        hknpThreadSafetyCheck::ReadAccess read(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[index];
    }
    void commitAddBodies();
};
static_assert(sizeof(hknpWorld) == 1744, "world layout");
class hknpWorldEx : public hknpWorld {
  public:
    void preCollide(const hknpStepInput &stepInput);
};
// src: PC_PDB_2019 0x1414c44a0
void hknpWorldEx::preCollide(const hknpStepInput &stepInput) {
    if (m_simulationStage != IDLE && m_simulationStage != POST_SOLVE)
        return;
    hkMonitorStream &monitor = *static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
    char *limit = monitor.m_capacityMinus16.val();
    monitor.beginList(limit, "LtPreCollide", "StMaintenance");
    const auto &changes = m_bodyManager.m_scheduledBodyChanges;
    if (m_dirtyMaterials.anyIsSet() || m_dirtyQualities.anyIsSet()) {
        monitor.timer(limit, "TtRebuildCachesOfDirtyMaterialsOrQualities");
        for (hknpBodyManager::BodyIterator it(m_bodyManager); it.index != -1; it.next()) {
            const hknpBody &body = it.manager.m_bodies[it.index];
            if (body.m_broadPhaseId + 1 &&
                (m_dirtyMaterials.get(body.m_materialId) || m_dirtyQualities.get(body.m_qualityId)))
                rebuildBodyCollisionCaches(body.m_id);
        }
        m_dirtyMaterials.clearAll();
        m_dirtyQualities.clearAll();
        limit = monitor.m_capacityMinus16.val();
        monitor.timer(limit, DAT_142c630d0);
    }
    if (m_shapeManager.m_anyShapeMutated) {
        monitor.timer(limit, "TtUpdateCachesOfMutatedShapes");
        m_shapeManager.processMutatedShapes(this);
        limit = monitor.m_capacityMinus16.val();
        monitor.timer(limit, DAT_142c630d0);
    }
    if (changes.getSize()) {
        monitor.timer(limit, "TtRebuildMotionMassProperties");
        int count = changes.getSize();
        for (int i = 0; i < count; ++i) {
            unsigned short flags = changes[i].m_flags;
            if (flags & 16)
                continue;
            int index = changes[i].m_bodyId;
            if (flags & 8) {
                rebuildMotionMassProperties(getBody(index).m_motionId, REBUILD_NOW);
            }
        }
        limit = monitor.m_capacityMinus16.val();
        monitor.timer(limit, DAT_142c630d0);
    }
    m_bodyManager.freeDestroyedBodyIds();
    m_motionManager.deleteMarkedMotions();
    m_constraintManager.freeDestroyedConstraintIds();
    monitor.timer(monitor.m_capacityMinus16.val(), "StAddBodies");
    commitAddBodies();
    if (m_preCollideSignal & ~hkUlong(3)) {
        monitor.timer(monitor.m_capacityMinus16.val(), "StPreCollideSignal");
        FUN_1414d3620(&m_preCollideSignal, this, stepInput);
    }
    m_threadSafetyCheck.acquireReadAccess();
    m_threadSafetyCheck.releaseReadAccess();
    m_simulationStage = PRE_COLLIDE;
    m_stepLocalStreamAllocator = stepInput.m_scratchBlockStreamAllocator;
    FUN_141764970(&m_solverInfo, m_gravity, m_collisionTolerance.getReal(), stepInput.m_deltaTime,
                  m_solverInfo.m_numSteps, m_solverInfo.m_numMicroSteps);
    monitor.timer(monitor.m_capacityMinus16.val(), "StCreateSimulationContext");
    m_simulationContext = new hknpSimulationContext;
    m_simulationContext->init(this, stepInput, m_stepLocalStreamAllocator);
    m_deactivationManager->activateMarkedIslands(true);
    m_simulationStage = COLLIDE;
    monitor.timer(monitor.m_capacityMinus16.val(), DAT_142dba830);
}
}   // namespace f4m_1414c44a0
