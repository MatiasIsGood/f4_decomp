// src/f4staging/f4blk_141d70000_0_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141d70640
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace f4m_141d70640 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants DAT_143828450

struct hkcdRay {
  hkVector4f m_origin, m_direction, m_invDirection;
};
class hknpBodyId {
public:
  unsigned m_serialAndIndex;
  hknpBodyId() : m_serialAndIndex(0x7fffffffu) {}
};
typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdDiscriminant>
    hknpMaterialId;
class hknpCollisionFilter;
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
  hknpQueryFilterData()
      : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0),
        m_userData(0) {}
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
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<unsigned __int64> m_shapeUserData;
    void reset() {
      m_bodyId = hknpBodyId();
      m_shapeKey = ~0u;
      m_shapeMaterialId = hknpMaterialId::invalid();
      m_shapeCollisionFilterInfo = 0;
      m_shapeUserData = 0;
    }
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
    m_hitResult = 0;
    m_fraction = 3.40282e38f;
    m_position.setZero();
    m_normal.setZero();
    m_queryBodyInfo.reset();
    m_hitBodyInfo.reset();
  }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
  hknpCollisionQueryCollector()
      : m_hints(0),
        m_earlyOutThreshold(hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>()) {}
  virtual void reset();
  virtual void addHit(const hknpCollisionResult &hit);
  virtual bool hasHit() const;
  virtual unsigned getNumHits() const;
  virtual const hknpCollisionResult *getHits() const;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
class hknpClosestHitCollector : public hknpCollisionQueryCollector {
public:
  hknpClosestHitCollector() : m_hasHit(false) {}
  hknpCollisionResult m_hit;
  hkBool m_hasHit;
};
struct hknpRayCastQuery : hknpCollisionQuery {
  hkcdRay m_ray;
  unsigned m_flags;
  hknpRayCastQuery() : m_flags(0) {}
};
class hknpCollisionFilter : public hkReferencedObject {
public:
  unsigned char m_type;
};
class hknpBSCustomCollisionFilter : public hknpCollisionFilter {
public:
  hkUlong CollideAgainstLayers;
  unsigned CustomFilter;
  bool IgnoreNoCollisionFlag;
  hknpBSCustomCollisionFilter() {
    m_type = 4;
    CollideAgainstLayers = 0;
    CustomFilter = 0;
    IgnoreNoCollisionFlag = false;
  }
};

extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];

struct TimerRecord {
  const char *name;
  unsigned ticks;
};
struct hkMonitorStream {
  void *start;
  TimerRecord *end;
  void *capacity;
  TimerRecord *limit;
  void timer(const char *name) {
    TimerRecord *command = end;
    if (command < limit) {
      command->name = name;
      const unsigned ticks = static_cast<unsigned>(__rdtsc());
      command->ticks = ticks;
      end = command + 1;
    }
  }
};

class hknpThreadSafetyCheck {
public:
  void acquireReadAccess();
  void releaseReadAccess();
  void acquireWriteAccess();
  void releaseWriteAccess();
  template <int Mode> class Accessor;
};
template <int Mode> class hknpThreadSafetyCheck::Accessor {
  hknpThreadSafetyCheck &m_owner;

public:
  Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) {
    if (Mode)
      m_owner.acquireWriteAccess();
    else
      m_owner.acquireReadAccess();
  }
  ~Accessor() {
    if (Mode)
      m_owner.releaseWriteAccess();
    else
      m_owner.releaseReadAccess();
  }
};
class BSReadWriteLock {
public:
  void LockForRead();
  void UnlockRead();
  void UnlockWrite();
};
class hknpWorld : public hkReferencedObject {
public:
  char worldState[0x150 - 0x10];
  struct hknpModifierManager {
    char modifierState[0x5e8];
    hkRefPtr<hknpCollisionFilter> m_collisionFilter;
  } *m_modifierManager;
  char managers[0x690 - 0x158];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;
  hknpCollisionFilter *getCollisionFilter() const {
    hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
    hknpCollisionFilter *const collisionFilter =
        m_modifierManager->m_collisionFilter;
    return collisionFilter;
  }
  void castRay(const hknpRayCastQuery &, hknpCollisionQueryCollector *) const;
};
class hknpBSWorld : public hknpWorld {
public:
  char worldData[0x6d8 - 0x698];
  BSReadWriteLock WorldLock;
};
class bhkPickData {
public:
  hknpRayCastQuery npCastQuery;
  hknpCollisionResult npResult;
  hkRefPtr<hknpBSWorld> spCastWorld;
  hkUlong CustomCollideLayers;
  hknpCollisionQueryCollector *pnpCollector;
  unsigned eCollectorType;
  bool IncrementPickTime, AllowFailedPicks, bPickFailed;
  void Reset();
};
class bhkWorld {
public:
  char worldState[0x60];
  hkRefPtr<hknpBSWorld> spWorldNP;
  bool PickObject(bhkPickData &arPickData);
};
extern __declspec(thread) bool DAT_146a8d539;

struct bhkWorldReadLock {
  hknpBSWorld *world;
  enum LockMode { Read, Write, Disabled };
  LockMode mode;
  __forceinline bhkWorldReadLock(bhkWorld *apWorld) : mode(Read) {
    if (!DAT_146a8d539) {
      world = apWorld->spWorldNP;
      if (world)
        world->WorldLock.LockForRead();
    } else {
      world = 0;
      mode = Disabled;
    }
  }
  __forceinline ~bhkWorldReadLock() {
    if (world) {
      if (mode == Read)
        world->WorldLock.UnlockRead();
      else
        world->WorldLock.UnlockWrite();
    }
  }
};

class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
  void sortHits();
};
extern bool DAT_146542c15, DAT_146542c16;
extern float DAT_146542c40, DAT_143851ef0, DAT_143851eec;
extern const unsigned DAT_142e3ec9c;

// src: PC_PDB_2019 0x141d70640
bool bhkWorld::PickObject(bhkPickData &arPickData) {
  bool hit = false;
  arPickData.Reset();
  if (arPickData.AllowFailedPicks && !DAT_146542c15 &&
      DAT_146542c40 > (DAT_146542c16 ? DAT_143851ef0 : DAT_143851eec)) {
    arPickData.bPickFailed = true;
  } else {
    static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18))
        ->timer("TtPickObject");
    hknpBSWorld *world = spWorldNP;
    if (world) {
      bhkWorldReadLock lock(this);
      arPickData.spCastWorld = world;
      hknpClosestHitCollector closest;
      hknpCollisionQueryCollector *collector =
          arPickData.pnpCollector ? arPickData.pnpCollector : &closest;
      collector->reset();
      hknpBSCustomCollisionFilter customFilter;
      customFilter.CollideAgainstLayers = arPickData.CustomCollideLayers;
      if (!arPickData.CustomCollideLayers) {
        arPickData.npCastQuery.m_filter = world->getCollisionFilter();
      } else {
        customFilter.CustomFilter =
            arPickData.npCastQuery.m_filterData.m_collisionFilterInfo;
        arPickData.npCastQuery.m_filterData.m_collisionFilterInfo =
            DAT_142e3ec9c;
        arPickData.npCastQuery.m_filter = &customFilter;
      }
      world->castRay(arPickData.npCastQuery, collector);
      if (collector->hasHit()) {
        hit = true;
        if (!arPickData.eCollectorType && arPickData.pnpCollector)
          static_cast<hknpAllHitsCollector *>(collector)->sortHits();
        arPickData.npResult = *collector->getHits();
      }
    }
    static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18))
        ->timer(DAT_142c630d0);
  }
  return hit;
}
}   // namespace f4m_141d70640
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
