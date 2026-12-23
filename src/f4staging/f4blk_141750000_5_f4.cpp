// src/f4staging/f4blk_141750000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141755420
namespace f4m_141755420 {
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
class hknpThreadSafetyCheck {
public:
  void acquireWriteAccess();
  void releaseWriteAccess();
  void acquireReadAccess();
  void releaseReadAccess();
};
struct hknpEventDispatcher {
  struct Entry {
    unsigned short m_nextEntry, m_eventType;
    size_t m_signal;
  };
  char dispatchState[56];
  hkArray<Entry> m_entryPool;
  hkArray<unsigned short> m_bodyToEntryMap;
  bool hasActivationSignal(hknpBodyId id) const {
    if ((unsigned)id.m_value < (unsigned)m_bodyToEntryMap.getSize()) {
      unsigned short index = m_bodyToEntryMap[id.value()];
      while (index != 0xffff) {
        const Entry &entry = m_entryPool[index];
        if (entry.m_eventType == 11)
          return (entry.m_signal & ~size_t(3)) != 0;
        index = entry.m_nextEntry;
      }
    }
    return false;
  }
};
struct WorldWriteAccess {
  hknpThreadSafetyCheck &owner;
  WorldWriteAccess(hknpThreadSafetyCheck &check) : owner(check) {
    owner.acquireWriteAccess();
  }
  ~WorldWriteAccess() { owner.releaseWriteAccess(); }
};
struct WorldReadAccess {
  hknpThreadSafetyCheck &owner;
  WorldReadAccess(hknpThreadSafetyCheck &check) : owner(check) {
    owner.acquireReadAccess();
  }
  ~WorldReadAccess() { owner.releaseReadAccess(); }
};
struct hknpBodyActivationEvent {
  unsigned short m_sizePaddedTo16;
  unsigned char m_filterBits, m_primaryType;
  unsigned short m_secondaryType;
  hknpBodyId m_bodyId;
  bool m_activated;
  hknpBodyActivationEvent(hknpBodyId id)
      : m_sizePaddedTo16(16), m_filterBits(0), m_primaryType(3),
        m_secondaryType(11), m_bodyId(id), m_activated(false) {}
};
class hkBlockStreamCommandWriter : public hkReferencedObject {
public:
  virtual void exec(const hknpBodyActivationEvent &);
};
class hknpSimulationThreadContext {
public:
  char collisionState[624];
  class hkThreadLocalBlockStreamAllocator *m_tempAllocator, *m_heapAllocator;
  char commandState[928 - 640];
  hkBlockStreamCommandWriter *m_commandWriter;
};
struct __declspec(align(16)) hkAabb16 {
  union {
    struct {
      unsigned short m_min[3], m_key, m_max[3], m_key1;
    };
    hkIntVector m_packed;
  };
  void operator=(const hkAabb16 &other) { m_packed = other.m_packed; }
};
struct hknpMotionId
    : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  void *m_shape;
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
class hknpBodyManager {
public:
  void *m_world, *m_motionManager;
  hkArray<hknpBody> m_bodies;
  hkBool m_bodyBufferIsUserOwned;
  hknpBodyId m_firstFreeBodyId;
  hkArray<hkAabb16> m_previousAabbs;
  char allocationAndActiveLists[144];
  friend class hknpDeactivationManager;

protected:
  void removeActiveBodyGroup(hknpBodyId);
};
class hknpMotion {
public:
  hkVector4f centerAndOrientation[2];
  char inertiaAndIntegration[32];
  hkVector4f m_linearVelocity, m_angularVelocity;
  hkVector4f m_previousStepLinearVelocity, m_previousStepAngularVelocity;
};
class hknpBroadPhase {
public:
  virtual ~hknpBroadPhase();
  virtual void addBodies(const hknpBodyId *, int, hknpBody *);
  virtual void removeBodies(const hknpBodyId *, int, hknpBody *);
  virtual void markBodiesDirty(hknpBodyId *, int);
};
class hknpWorld {
public:
  char referenceState[16];
  hknpBodyManager m_bodyManager;
  void *motionManagerBodyManager;
  hkArray<hknpMotion> m_motions;
  char simulationState[376 - 240];
  hknpBroadPhase *m_broadPhase;
  char collisionAndEvents[1608 - 384];
  hknpEventDispatcher *m_eventDispatcher;
  char eventState[1680 - 1616];
  hknpThreadSafetyCheck m_threadSafetyCheck;
  hknpEventDispatcher *getEventDispatcher() {
    WorldReadAccess access(m_threadSafetyCheck);
    return m_eventDispatcher;
  }
  hkArray<hknpMotion> &getMotions() {
    WorldReadAccess read(m_threadSafetyCheck);
    return m_motions;
  }
  hknpMotion &accessMotion(hknpMotionId id) {
    WorldWriteAccess write(m_threadSafetyCheck);
    return getMotions()[int(id.value())];
  }
};
struct hknpDeactivationState {
  unsigned m_referencePosition, m_referenceOrientation;
  short m_accumVelocityDiff;
  unsigned char m_frameCounter, m_numDeactivationChecks;
  unsigned char m_velocityScaleSquared[2];
};
typedef hkHandle<unsigned short, 65535, struct hknpIslandIdDiscriminant>
    IslandId;
class hknpDeactivatedIsland {
public:
  char cacheRanges[32];
  hkArray<hknpBodyId> m_bodyIds;
  hkArray<void *> m_activationListeners, m_bodyPairsWithoutCache;
  IslandId m_islandId, m_nextConnectedIslandId, m_headConnectedIslandId;
};
class hknpDeactivationManager {
  hknpWorld *m_world;
  hkArray<hknpDeactivationState> m_deactivationStates;
  hkArray<hknpDeactivatedIsland *> m_deactivatedIslands;
  hkArray<IslandId> m_freeIslandIds;

public:
  void deactivateIsland(const hknpSimulationThreadContext &,
                        hknpDeactivatedIsland *);
};
// src: PC_PDB_2019 0x141755420
void hknpDeactivationManager::deactivateIsland(
    const hknpSimulationThreadContext &tl, hknpDeactivatedIsland *island) {
  if (!island)
    return;
  IslandId islandId;
  if (m_freeIslandIds.getSize()) {
    islandId = m_freeIslandIds.back();
    m_freeIslandIds.popBack();
    m_deactivatedIslands[islandId.value()] = island;
  } else {
    islandId = IslandId(m_deactivatedIslands.getSize());
    m_deactivatedIslands.pushBack(island);
  }
  island->m_islandId = islandId;
  island->m_headConnectedIslandId = islandId;
  const hkAabb16 *previous = m_world->m_bodyManager.m_previousAabbs.begin();
  hknpBodyId global;
  global.m_value = 0;
  bool all = m_world->getEventDispatcher()->hasActivationSignal(global);
  for (int i = 0; i < island->m_bodyIds.getSize(); ++i) {
    hknpBodyId id = island->m_bodyIds[i];
    hknpBody &body = m_world->m_bodyManager.m_bodies[id.value()];
    if (body.m_flags & 8) {
      hknpMotion &motion = m_world->accessMotion(body.m_motionId);
      _mm_prefetch(reinterpret_cast<const char *>(&motion), _MM_HINT_NTA);
      m_world->m_bodyManager.removeActiveBodyGroup(id);
      hknpDeactivationState &state =
          m_deactivationStates[body.m_motionId.value()];
      if (state.m_numDeactivationChecks != 255)
        state.m_numDeactivationChecks = 0;
      motion.m_angularVelocity.setZero();
      motion.m_linearVelocity.setZero();
    }
    body.m_indexIntoActiveListOrDeactivatedIslandId = islandId.value();
    body.m_aabb = previous[static_cast<unsigned>(id.m_value)];
    if (all || m_world->getEventDispatcher()->hasActivationSignal(id)) {
      hknpBodyActivationEvent event(id);
      tl.m_commandWriter->exec(event);
    }
  }
  m_world->m_broadPhase->markBodiesDirty(island->m_bodyIds.begin(),
                                         island->m_bodyIds.getSize());
}
}   // namespace f4m_141755420
