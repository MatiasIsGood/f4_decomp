#define NIPOINT3A_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

class hknpCollisionFilter;
struct hknpQueryFilterData {
  hkHandle<unsigned short, 0xffff, struct MaterialTag> m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
  hknpQueryFilterData()
      : m_materialId(
            hkHandle<unsigned short, 0xffff, struct MaterialTag>::invalid()),
        m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  hkUint8 m_levelOfDetail;
  hknpCollisionQuery() {
    m_filter = 0;
    m_levelOfDetail = 0;
  }
};
struct hknpCollisionResult {
  struct BodyInfo {
    hkHandle<unsigned, 0x7fffffff, struct BodyTag> m_bodyId;
    hkHandle<unsigned short, 0xffff, struct MaterialTag> m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  hkPadSpu<unsigned> m_hitResult;
  hknpCollisionResult() { reset(); }
  void reset() {
    m_queryType = 0;
    m_position.setZero();
    m_normal.setZero();
    m_fraction = 3.40282e38f;
    // Q14: Initialize both records here to keep the loop based at the normal.
    m_queryBodyInfo.m_bodyId = m_queryBodyInfo.m_bodyId.invalid();
    m_queryBodyInfo.m_shapeKey = ~0u;
    m_queryBodyInfo.m_shapeMaterialId =
        m_queryBodyInfo.m_shapeMaterialId.invalid();
    m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_queryBodyInfo.m_shapeUserData = 0;
    m_hitBodyInfo.m_bodyId = m_hitBodyInfo.m_bodyId.invalid();
    m_hitBodyInfo.m_shapeKey = ~0u;
    m_hitBodyInfo.m_shapeMaterialId = m_hitBodyInfo.m_shapeMaterialId.invalid();
    m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_hitBodyInfo.m_shapeUserData = 0;
    m_hitResult = 0;
  }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
  hknpCollisionQueryCollector() : m_hints(0) {}
  virtual void addHit(const hknpCollisionResult &);
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
  virtual void reset() = 0;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
  void addHit(const hknpCollisionResult &);
  hkInplaceArray<hknpCollisionResult, 10> m_hits;

  __forceinline hknpAllHitsCollector() { reset(); }
  ~hknpAllHitsCollector() { reset(); }
  void reset() {
    m_hits.clear();
    m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
  }
};
struct hknpAabbQuery : hknpCollisionQuery {
  hkAabb m_aabb;
};
struct hknpThreadSafetyCheck {
  void acquireReadAccess();
  void releaseReadAccess();
};
struct ReadAccess {
  hknpThreadSafetyCheck &check;
  ReadAccess(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
  ~ReadAccess() { check.releaseReadAccess(); }
};
struct hknpModifierManager {
  char m_modifiers[0x5e8];
  hknpCollisionFilter *m_collisionFilter;
};
class hknpWorld {
public:
  char m_managers[0x150];
  hknpModifierManager *m_modifierManager;
  char m_worldData[0x690 - 0x158];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;
  void queryAabb(const hknpAabbQuery &, hknpCollisionQueryCollector *) const;
  __forceinline hknpCollisionFilter *getCollisionFilter() const {
    ReadAccess lock(m_threadSafetyCheck);
    hknpCollisionFilter *filter = m_modifierManager->m_collisionFilter;

    return filter;
  }
};
class hknpBSWorld : public hknpWorld {};
class bhkWorld {
public:
  char worldState[0x60];
  hkRefPtr<hknpBSWorld> spWorldNP;
};
extern void FUN_141d6d8d0(const hknpBSWorld *);
extern void FUN_141d6d8f0(const hknpBSWorld *);
extern void FUN_141d6d8b0(const hknpBSWorld *);
extern __declspec(thread) bool DAT_146a8d539;
struct WorldReadLock {
  hknpBSWorld *world;
  int mode;
  WorldReadLock(bhkWorld *w) : mode(0) {
    if (!DAT_146a8d539) {
      world = w->spWorldNP;
      if (world)
        FUN_141d6d8d0(world);
    } else {
      world = 0;
      mode = 2;
    }
  }
  ~WorldReadLock() {
    if (world) {
      if (mode == 0)
        FUN_141d6d8f0(world);
      else
        FUN_141d6d8b0(world);
    }
  }
};
class TESObjectCELL {
public:
  bhkWorld *GetbhkWorld() const;
};
class TESBoundObject : public TESForm {};
class BGSProjectile : public TESBoundObject {
public:
  char formState[0xc0 - sizeof(TESBoundObject)];
  unsigned iFlags;
  char projectileSettings[0x158 - 0xc4];
  BSFixedString cModel;
  bool hasTriggerFlag() const { return (iFlags >> 3) & 1; }
};

extern const NiPoint3 DAT_1438487d0;
extern const float DAT_145ad6ef8;
// Both corner calculations load the extent as an aligned vector.
struct __declspec(align(16)) QueryPoint : NiPoint3A {
  QueryPoint(const NiPoint3 &p) : NiPoint3A(p) {}
  QueryPoint(__m128 point) : NiPoint3A(point) {}
};
static inline QueryPoint minCorner(const NiPoint3A &center,
                                   const QueryPoint &extent) {
  return _mm_sub_ps(_mm_load_ps(&center.x), _mm_load_ps(&extent.x));
}
static inline QueryPoint maxCorner(const NiPoint3A &center,
                                   const QueryPoint &extent) {
  return _mm_add_ps(_mm_load_ps(&center.x), _mm_load_ps(&extent.x));
}
static inline void physicsPoint(const NiPoint3 &p, hkVector4f &v) {
  v(0) = p.x * DAT_145ad6ef8;
  v(1) = p.y * DAT_145ad6ef8;
  v(2) = p.z * DAT_145ad6ef8;
  v(3) = 0;
}
class Projectile : public TESObjectREFR {
public:
  bool TestProjectileInTriggerZone();
};
// src: PC_PDB_2019 0x140fcf230
bool Projectile::TestProjectileInTriggerZone() {
  BGSProjectile *projectile =
      static_cast<BGSProjectile *>(data.pObjectReference);
  bool result = false;
  if (projectile->hasTriggerFlag() && projectile->cModel.QLength() &&
      pParentCell) {
    bhkWorld *world = pParentCell->GetbhkWorld();
    if (world) {
      const NiPoint3A lo = minCorner(data.Location, DAT_1438487d0);
      const NiPoint3A hi = maxCorner(data.Location, DAT_1438487d0);
      hkAabb aabb;
      physicsPoint(lo, aabb.m_min);
      physicsPoint(hi, aabb.m_max);
      WorldReadLock lock(world);
      hknpAllHitsCollector collector;
      hknpAabbQuery query;
      query.m_aabb = aabb;
      query.m_filter = world->spWorldNP->getCollisionFilter();
      world->spWorldNP->queryAabb(query, &collector);
      for (int i = 0; !result && i < collector.m_hits.getSize(); ++i) {
        unsigned layer =
            collector.m_hits[i].m_hitBodyInfo.m_shapeCollisionFilterInfo & 127;
        result = false;
        if (layer == 12 || layer == 23 || layer == 24)
          result = true;
      }
    }
  }
  return result;
}
