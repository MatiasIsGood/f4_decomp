// src/f4staging/f4blk_1418d0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkAabb16.h"

// @f4 0x1418d61e0
#pragma push_macro("g_vectorfConstants")
namespace f4m_1418d61e0 {
#define g_vectorfConstants DAT_143828450

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> {};
struct hknpMotionIdDiscriminant;
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant> {};

template <class Id>
struct hkbnpRefCountedId : hkReferencedObject {
    Id m_id;
};

class hknpBody {
public:
    enum Flag {
        IS_STATIC = 1,
        IS_DYNAMIC = 2
    };

    hkTransformf m_transform;
    hkUint32 m_flags;
    unsigned char m_stateBeforeMotionId[0x24];
    hknpMotionId m_motionId;
    unsigned char m_remainingState[0x24];
};

class hknpBodyManager {
public:
    unsigned char m_bodySlots[0x10];
    hkArray<hknpBody> m_bodies;
    unsigned char m_remainingState[0xa8];
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();

    class ScopedReadAccess {
    public:
        explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ScopedReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };

private:
    unsigned char m_state[0x40];
};

class hknpWorld : public hkReferencedObject {
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        const hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
        return bodyId.value() < static_cast<hkUint32>(m_bodyManager.m_bodies.getCapacity()) &&
            (m_bodyManager.m_bodies[bodyId.value()].m_flags & (hknpBody::IS_STATIC | hknpBody::IS_DYNAMIC));
    }

    const hknpBody& getBody(const hknpBodyId& bodyId) const
    {
        const hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

    const hkTransformf& getBodyTransform(const hknpBodyId& bodyId) const
    {
        const hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
        return getBody(bodyId).m_transform;
    }

private:
    hknpBodyManager m_bodyManager;
    unsigned char m_stateBeforeThreadSafetyCheck[0x5b8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hkbSpatialQueryInterface {
public:
    virtual ~hkbSpatialQueryInterface();
};

class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface {};

class hkbnpPhysicsInterface : public hkbPhysicsInterface {
protected:
    virtual void getRigidBodyTransformImpl(hkReferencedObject* rigidBody, hkQsTransformf& transform) const;

private:
    hkRefPtr<hknpWorld> m_world;
};

// src: PC_PDB_2019 0x1418d61e0
void hkbnpPhysicsInterface::getRigidBodyTransformImpl(hkReferencedObject* rigidBody, hkQsTransformf& transform) const
{
    transform.setIdentity();
    if (m_world) {
        const hknpBodyId bodyId = static_cast<hkbnpRefCountedId<hknpBodyId>*>(rigidBody)->m_id;
        if (bodyId.isValid() && m_world->isBodyValid(bodyId))
            transform.setFromTransformNoScale(m_world->getBodyTransform(bodyId));
    }
}
}   // namespace f4m_1418d61e0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1418d6e60
namespace f4m_1418d6e60 {
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {};
template <class Id> class hkbnpRefCountedId : public hkReferencedObject {
public:
  Id m_id;
};
class hknpShape;
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const hknpShape *m_shape;
  hkAabb16 m_aabb;
  hknpBodyId m_id;
  hknpBodyId m_nextAttachedBodyId;
  unsigned m_motionId, m_broadPhaseId;
  unsigned short m_materialId;
  unsigned char m_qualityId, m_timAngle;
  unsigned short m_maxTimDistance, m_maxContactDistance;
  unsigned m_indexIntoActiveListOrDeactivatedIslandId;
  hkHalf m_radiusOfComCenteredBoundingSphere;
  unsigned char m_spuFlags, m_shapeSizeDiv16;
  hkPackedUnitVector<4> m_motionToBodyRotation;
  hkUint64 m_userData;
};
class hknpThreadSafetyCheck {
public:
  void acquireReadAccess();
  void releaseReadAccess();
};
struct ReadAccess {
  hknpThreadSafetyCheck &check;
  ReadAccess(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
  ~ReadAccess() { check.releaseReadAccess(); }
};
class hknpWorld {
public:
  char m_worldHeader[32];
  hkArray<hknpBody> m_bodies;
  char m_simulationState[0x660];
  hknpThreadSafetyCheck m_threadSafetyCheck;
  enum RebuildCachesMode { RebuildCaches = 0 };
  void setBodyCollisionFilterInfo(hknpBodyId, unsigned, RebuildCachesMode);
  __forceinline const hknpBody &getBody(hknpBodyId id) {
    ReadAccess lock(m_threadSafetyCheck);
    const hknpBody &body = m_bodies[int(id.value())];
    return body;
  }
};
class hkbnpPhysicsInterface : public hkReferencedObject {
  void *m_spatialQueries;
  hkRefPtr<hknpWorld> m_world;

protected:
  virtual void disableRigidBodyCollisionImpl(hkReferencedObject *,
                                             hkReferencedObject *, int) const;
};
extern int FUN_1416ddfb0(int, const char *, const char *, int);

static __forceinline int layerFromInfo(unsigned info) { return info & 31; }
static __forceinline int groupFromInfo(unsigned info) {
  return (info >> 15) & 65535;
}
static __forceinline int subSystemFromInfo(unsigned info) {
  return (info >> 5) & 31;
}
static __forceinline int excludedSubSystemFromInfo(unsigned info) {
  return (info >> 10) & 31;
}
static __forceinline unsigned calcFilterInfo(int layer, int systemGroup,
                                             int subSystemId,
                                             int dontCollideWith) {
  return (((systemGroup << 5 | dontCollideWith) << 5 | subSystemId) << 5) |
         layer;
}

// src: PC_PDB_2019 0x1418d6e60
void hkbnpPhysicsInterface::disableRigidBodyCollisionImpl(
    hkReferencedObject *attachee, hkReferencedObject *attacher,
    int attacheeLayer) const {
  if (!m_world)
    return;
  hknpBodyId id = static_cast<hkbnpRefCountedId<hknpBodyId> *>(attachee)->m_id;
  if (!id.isValid()) {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << "Stored rigid body is no longer valid.";
    FUN_1416ddfb0(0x22440081, assertBuf, "hkbnpPhysicsInterface.cpp", 1171);
    return;
  }
  const hknpBody &body = m_world->getBody(id);
  const hknpBody *other = 0;
  if (attacher) {
    hknpBodyId otherId =
        static_cast<hkbnpRefCountedId<hknpBodyId> *>(attacher)->m_id;
    if (!otherId.isValid()) {
      char assertBuf[512];
      hkErrStream ostr(assertBuf, sizeof(assertBuf));
      ostr << "Stored rigid body is no longer valid.";
      FUN_1416ddfb0(0x22440081, assertBuf, "hkbnpPhysicsInterface.cpp", 1183);
      return;
    }
    other = &m_world->getBody(otherId);
  }
  unsigned filterInfo = body.m_collisionFilterInfo;
  hknpBodyId updatedId;
  if (attacheeLayer == -1) {
    if (!other)
      return;
    updatedId = body.m_id;
    unsigned attacherInfo = other->m_collisionFilterInfo;
    filterInfo = calcFilterInfo(
        layerFromInfo(filterInfo), groupFromInfo(attacherInfo),
        subSystemFromInfo(attacherInfo), subSystemFromInfo(attacherInfo));
  } else {
    updatedId = body.m_id;
    filterInfo = calcFilterInfo(attacheeLayer, groupFromInfo(filterInfo),
                                subSystemFromInfo(filterInfo),
                                excludedSubSystemFromInfo(filterInfo));
  }
  m_world->setBodyCollisionFilterInfo(updatedId, filterInfo,
                                      hknpWorld::RebuildCaches);
}
}   // namespace f4m_1418d6e60
