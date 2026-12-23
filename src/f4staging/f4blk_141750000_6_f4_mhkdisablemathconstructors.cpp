// src/f4staging/f4blk_141750000_6_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include "havok_base.h"

// @f4 0x141756de0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141756de0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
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
  Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
  ~Accessor() { m_owner.releaseReadAccess(); }
};
template <> struct hknpThreadSafetyCheck::Accessor<1> {
  hknpThreadSafetyCheck &m_owner;
  Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) { m_owner.acquireWriteAccess(); }
  ~Accessor() { m_owner.releaseWriteAccess(); }
};
struct hknpMotionId : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdBaseDiscriminant> {};
class hknpShape;
class hknpBody {
public:
  hkTransformf m_transform;
  enum Flags {
    STATIC = 1,
    ACTIVE = 8,
    ACTIVE_OR_STATIC = STATIC | ACTIVE,
    ACTIVATE_ON_CONTACT = 16
  };
  hkFlags<Flags, unsigned> m_flags;
  bool testLowFlags(Flags mask) const {
    const Flags selected = static_cast<Flags>(m_flags.get() & mask);
    return (selected & static_cast<hkUint8>(selected)) != 0;
  }
  unsigned m_collisionFilterInfo;
  const hknpShape *m_shape;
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
  hkPackedUnitVector<4> m_motionToBodyRotation;
  hkUlong m_userData;
};
class hknpBodyManager {
public:
  class hknpWorld *m_world;
  class hknpMotionManager *m_motionManager;
  hkArray<hknpBody> m_bodies;
  hkBool m_bodyBufferIsUserOwned;
  hknpBodyId m_firstFreeBodyId;
  hkArray<hkAabb16> m_previousAabbs;
  char allocationAndActiveLists[144];
};
class hknpMotion {
public:
  hkVector4f m_centerOfMassAndMassFactor;
  hkQuaternionf m_orientation;
  hkHalf m_inverseInertia[4];
  hknpBodyId m_firstAttachedBodyId;
  hkHandle<unsigned, 0x7fffffff, struct hknpSolverIdDiscriminant> m_solverId;
  hkHalf m_linearVelocityCage[3], m_integrationFactor;
  hkHandle<unsigned short, 65535, struct hknpMotionPropertiesIdBaseDiscriminant>
      m_motionPropertiesId;
  hkHalf m_maxLinearAccelerationDistancePerStep, m_maxRotationToPreventTunneling;
  unsigned char m_cellIndex, m_spaceSplitterWeight;
  hkVector4f m_linearVelocity, m_angularVelocity;
  hkVector4f m_previousStepLinearVelocity, m_previousStepAngularVelocity;
};
struct hknpQueryFilterData {
  unsigned short m_materialId;
  unsigned m_collisionFilterInfo;
  hkUint64 m_userData;

  hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
  void setFromBody(const hknpBody &body) {
    m_materialId = body.m_materialId;
    m_collisionFilterInfo = body.m_collisionFilterInfo;
    m_userData = body.m_userData;
  }
};
class hknpCollisionFilter : public hkReferencedObject {
public:
  virtual void filterBodyPairs();
  virtual void filterBodyPair();
  virtual bool isCollisionEnabled(int, const hknpQueryFilterData &, const hknpBody &) const;
  virtual bool isCollisionEnabled(int, unsigned char) const;
};
class hknpModifierManager {
public:
  char m_modifiersAndDetectors[0x5e8];
  hkRefPtr<hknpCollisionFilter> m_collisionFilter;
};
namespace hknpBSBroadPhaseConfigUtil {
unsigned char getBroadphaseLayer(const hknpBody &);
unsigned char getBroadphaseLayerAsActive(const hknpBody &);
bool isCollisionEnabled(int, int);
} // namespace hknpBSBroadPhaseConfigUtil
class hknpWorld;
class hknpSimulationContext;
class hknpSimulationThreadContext;
struct hknpBodyIdPair;
struct hkTaskGraph {
  struct TaskIdDiscriminant;
};
template <class T> class hkBlockStream {
public:
  class Writer;
};
class hknpBroadPhase {
public:
  struct AabbQuery {
    union {
      hkAabb16 m_aabb16;
      hkIntVector m_packed;
    };
    const hknpCollisionFilter *m_collisionFilter;
    hknpQueryFilterData m_filterData;
    const hknpBody *m_bodies;
    explicit AabbQuery(const hkAabb16 &bounds)
        : m_packed(*reinterpret_cast<const hkIntVector *>(&bounds)), m_bodies(0) {
      m_collisionFilter = 0;
    }
  };
  enum UpdateMode {};
  virtual ~hknpBroadPhase();
  virtual void addBodies(const hknpBodyId *, int, hknpBody *);
  virtual void removeBodies(const hknpBodyId *, int, hknpBody *);
  virtual void markBodiesDirty(hknpBodyId *, int);
  virtual void update(hknpBody *, UpdateMode);
  virtual void optimize(hknpBody *);
  virtual hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>
  buildTaskGraph(hknpWorld *, hknpSimulationContext *, hkBlockStream<hknpBodyIdPair> *,
                 hkTaskGraph *);
  virtual void getExtents(hkAabb16 &) const;
  virtual void findAllPairs(const hknpSimulationThreadContext &,
                            hkBlockStream<hknpBodyIdPair>::Writer *);
  virtual void findNewPairs(const hknpSimulationThreadContext &, hknpBody *, const hkAabb16 *,
                            hkBlockStream<hknpBodyIdPair>::Writer *);
  virtual void queryAabb(const AabbQuery &query, hkArray<hknpBodyId> &hits) const;
};
class hknpMotionManager {
public:
  hknpBodyManager *m_bodyManager;
  hkArray<hknpMotion> m_motions;
  char allocationAndGrid[48];
};
class hknpWorld : public hkReferencedObject {
public:
  hknpBodyManager m_bodyManager;
  hknpMotionManager m_motionManager;
  char simulationState[336 - 288];
  hknpModifierManager *m_modifierManager;
  char spatialManagers[0x20];
  hknpBroadPhase *m_broadPhase;
  char otherManagers[1680 - 384];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;

  const hknpBody &getBody(hknpBodyId id) const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    const hknpBody &body = m_bodyManager.m_bodies[id.value()];
    return body;
  }
  // The write guard is acquired before reading the caller's body ID.
  hknpBody &accessBody(const hknpBodyId &id) {
    hknpThreadSafetyCheck::Accessor<1> write(m_threadSafetyCheck);
    hknpBody *bodies = m_bodyManager.m_bodies.begin();
    return bodies[int(id.value())];
  }
  const hknpCollisionFilter *getCollisionFilter() const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    return m_modifierManager->m_collisionFilter.val();
  }
  const hknpMotion &getMotion(hknpMotionId id) const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    const hknpMotion &motion = m_motionManager.m_motions[id.value()];
    return motion;
  }
};
struct hknpBodyIdPair {
  hknpBodyId m_bodyA, m_bodyB;
};
class hknpCollisionCacheRange {
  void *m_startBlock;
  unsigned short m_startByteLocation, m_startBlockNumElements;
  int m_numElements;
};
struct hknpDeactivationState {
  unsigned m_referencePosition, m_referenceOrientation;
  short m_accumVelocityDiff;
  unsigned char m_frameCounter, m_numDeactivationChecks;
  unsigned char m_velocityScaleSquared[2];
};
typedef hkHandle<unsigned short, 65535, struct hknpIslandIdDiscriminant> IslandId;
class hknpActivationListener;
class hknpDeactivatedIsland {
public:
  struct ActivationInfo {
    hknpActivationListener *m_activationListener;
    void *m_userData;
  };
  hknpCollisionCacheRange m_inactiveCaches, m_inactiveChildCaches;
  hkArray<hknpBodyId> m_bodyIds;
  hkArray<ActivationInfo> m_activationListeners;
  hkArray<hknpBodyIdPair> m_bodyPairsWithoutCache;
  IslandId m_islandId, m_nextConnectedIslandId, m_headConnectedIslandId;
  unsigned short m_garbageIndex;
  hkBool m_useExclusiveCacheRanges, m_isMarkedForActivation;
  hknpDeactivatedIsland();
  static void *operator new(size_t size) {
    return hkMemoryRouter::getInstance().heap().blockAlloc(int(size));
  }
  static void operator delete(void *p, size_t size) {
    hkMemoryRouter::getInstance().heap().blockFree(p, int(size));
  }
};
class hknpDeactivationManager {
  hknpWorld *m_world;
  hkArray<hknpDeactivationState> m_deactivationStates;
  hkArray<hknpDeactivatedIsland *> m_deactivatedIslands;
  hkArray<IslandId> m_freeIslandIds;
  hkPointerMap<hkUlong, int> m_bodyLinks;
  hkArray<hknpBodyId> m_bodiesMarkedForDeactivation;
  hkArray<IslandId> m_islandsMarkedForActivation;
  hkArray<hknpDeactivatedIsland *> m_newlyDeactivatedIslands;
  hkArray<IslandId> m_inactiveIslands;
  int m_totalGarbage, m_garbageIterator, m_garbageIteratorEnd, m_largeIslandSize;

  hknpDeactivatedIsland *getIsland(IslandId id) const { return m_deactivatedIslands[id.value()]; }

public:
  enum AddInactiveBodyResult { ACTIVATE, ADDED, ALREADY_ADDED };
  AddInactiveBodyResult addInactiveBody(hknpBodyId bodyId);
};

static_assert(sizeof(hknpDeactivatedIsland) == 0x60, "island size");
static_assert(sizeof(hknpBody) == 0x90, "body stride");
static_assert(sizeof(hknpMotion) == 0x80, "motion stride");

// src: PC_PDB_2019 0x141756de0
hknpDeactivationManager::AddInactiveBodyResult
hknpDeactivationManager::addInactiveBody(hknpBodyId bodyId) {
  hknpBody &body = m_world->accessBody(bodyId);
  if (body.m_indexIntoActiveListOrDeactivatedIslandId != 0x7fffffff)
    return ALREADY_ADDED;

  hkInplaceArray<hknpBodyId, 32> hits;
  bool activate = false;
  IslandId islandId = IslandId::invalid();
  IslandId tailId = IslandId::invalid();
  hknpBodyId first = m_world->getMotion(body.m_motionId).m_firstAttachedBodyId;
  hknpBodyId current = first;
  do {
    hknpBody &attached = m_world->accessBody(current);
    hknpBroadPhase::AabbQuery aabbQuery(attached.m_aabb);
    aabbQuery.m_bodies = m_world->m_bodyManager.m_bodies.begin();
    m_world->m_broadPhase->queryAabb(aabbQuery, hits);

    hknpQueryFilterData queryFilterData;
    queryFilterData.setFromBody(attached);
    bool activateOnContact = attached.m_flags.anyIsSet(hknpBody::ACTIVATE_ON_CONTACT) != 0;
    for (int i = 0; i < hits.getSize(); ++i) {
      const hknpBody &other = m_world->getBody(hits[i]);
      bool needsActivation =
          activateOnContact || other.m_flags.anyIsSet(hknpBody::ACTIVATE_ON_CONTACT);
      bool enabled = hknpBSBroadPhaseConfigUtil::isCollisionEnabled(
          hknpBSBroadPhaseConfigUtil::getBroadphaseLayerAsActive(attached),
          hknpBSBroadPhaseConfigUtil::getBroadphaseLayer(other));
      if (enabled && m_world->getCollisionFilter())
        enabled = m_world->getCollisionFilter()->isCollisionEnabled(5, queryFilterData, other);
      if (needsActivation && enabled) {
        activate = true;
      } else if (!other.m_flags.anyIsSet(hknpBody::STATIC)) {
        if (!other.testLowFlags(hknpBody::ACTIVE_OR_STATIC)) {
          IslandId hitId(other.m_indexIntoActiveListOrDeactivatedIslandId);
          IslandId headId = getIsland(hitId)->m_headConnectedIslandId;
          hknpDeactivatedIsland *head = getIsland(headId);
          if (head->m_isMarkedForActivation)
            activate = true;
          if (!islandId.isValid()) {
            islandId = head->m_headConnectedIslandId;
          } else if (headId != islandId) {
            // Find the tail only when a second chain has to be joined.
            if (!tailId.isValid()) {
              tailId = islandId;
              IslandId next = getIsland(tailId)->m_nextConnectedIslandId;
              while (next.isValid()) {
                tailId = next;
                next = getIsland(next)->m_nextConnectedIslandId;
              }
            }
            // All islands in the appended chain now share the first head.
            IslandId last = head->m_headConnectedIslandId;
            hknpDeactivatedIsland *linked = getIsland(last);
            getIsland(tailId)->m_nextConnectedIslandId = last;
            linked->m_headConnectedIslandId = islandId;
            while (linked->m_nextConnectedIslandId.isValid()) {
              last = linked->m_nextConnectedIslandId;
              linked = getIsland(last);
              linked->m_headConnectedIslandId = islandId;
            }
            tailId = last;
          }
        } else if (enabled) {
          activate = true;
        }
      }
    }
    current = attached.m_nextAttachedBodyId;
  } while (current != first);

  hknpDeactivatedIsland *island;
  if (islandId.isValid()) {
    island = getIsland(islandId);
  } else {
    if (activate)
      return ACTIVATE;
    island = new hknpDeactivatedIsland();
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
    island->m_garbageIndex = hkUint16(m_inactiveIslands.getSize() - m_garbageIteratorEnd);
    m_inactiveIslands.pushBack(islandId);
  }

  first = m_world->getMotion(body.m_motionId).m_firstAttachedBodyId;
  current = first;
  do {
    hknpBody &attached = m_world->accessBody(current);
    attached.m_indexIntoActiveListOrDeactivatedIslandId = islandId.value();
    island->m_bodyIds.pushBack(current);
    current = attached.m_nextAttachedBodyId;
  } while (current != first);

  if (activate) {
    IslandId id = getIsland(islandId)->m_headConnectedIslandId;
    do {
      hknpDeactivatedIsland *linked = getIsland(id);
      if (!linked->m_isMarkedForActivation) {
        linked->m_isMarkedForActivation = true;
        m_islandsMarkedForActivation.pushBack(id);
      }
      id = linked->m_nextConnectedIslandId;
    } while (id.isValid());
  }
  return ADDED;
}
}   // namespace f4m_141756de0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
