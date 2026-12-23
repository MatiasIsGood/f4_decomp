// src/f4staging/f4blk_140fe0000_e_f4_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkcdRay.h"
#include "havok_base.h"
#include "NiPoint3.h"
#include "Actor.h"
#include "AIProcess.h"
#include "BSPathingLocation.h"
#include "NiTransform.h"

// @f4 0x140feeb90
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140feeb90 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern const float DAT_142c4b1a0;
extern const hkSimdFloat32 DAT_143828670;
typedef hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> hknpBodyId;
typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdBaseDiscriminant> hknpMaterialId;
struct hknpCollisionResult {
  struct BodyInfo {
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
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
    m_queryBodyInfo.m_bodyId = m_queryBodyInfo.m_bodyId.invalid();
    m_queryBodyInfo.m_shapeKey = ~0u;
    m_queryBodyInfo.m_shapeMaterialId = m_queryBodyInfo.m_shapeMaterialId.invalid();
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
  virtual void reset() = 0;
  virtual void addHit(const hknpCollisionResult &) = 0;
  virtual bool hasHit() const = 0;
  virtual int getNumHits() const = 0;
  virtual const hknpCollisionResult *getHits() const = 0;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
  void addHit(const hknpCollisionResult &);
  bool hasHit() const;
  int getNumHits() const;
  const hknpCollisionResult *getHits() const;
  hkInplaceArray<hknpCollisionResult, 10> m_hits;

  __forceinline hknpAllHitsCollector() { reset(); }
  ~hknpAllHitsCollector() { reset(); }
  void reset() {
    m_hits.clear();
    m_earlyOutThreshold = DAT_143828670;
  }
};

class CFilter {
public:
  union {
    unsigned value;
    struct {
      unsigned short layer, group;
    };
  };
};
struct hknpRayCastQueryResult : public hknpCollisionResult {};
class hknpBSWorld : public hkReferencedObject {};
class hknpCollisionFilter;
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
  hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()),
      m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  hkUint8 m_levelOfDetail;
  hknpCollisionQuery() { m_filter = 0; m_levelOfDetail = 0; }
};
struct hknpRayCastQuery : hknpCollisionQuery {
  hkcdRay m_ray;
  unsigned m_flags;
  hknpRayCastQuery() : m_flags(0) {}
};
class bhkPickData {
public:
  hknpRayCastQuery npCastQuery;
  hknpRayCastQueryResult npResult;
  hkRefPtr<const hknpBSWorld> spCastWorld;
  unsigned __int64 CustomCollideLayers;
  hknpCollisionQueryCollector *pnpCollector;
  unsigned eCollectorType;
  bool IncrementPickTime, AllowFailedPicks, bPickFailed;
  // The constructor uses one world scale for both endpoints.
  bhkPickData(CFilter, const NiPoint3 &, const NiPoint3 &, float);
  void SetCollector(hknpCollisionQueryCollector *collector) {
    pnpCollector = collector;
    eCollectorType = 0;
  }
};

extern const float DAT_1458d08d0;
static inline hkVector4f ToHavok(const NiPoint3 &point, float scale) {
  hkVector4f scaled;
  scaled.m_quad.m128_f32[0] = point.x * scale;
  scaled.m_quad.m128_f32[1] = point.y * scale;
  scaled.m_quad.m128_f32[2] = point.z * scale;
  scaled.m_quad.m128_f32[3] = 0.0f;
  return scaled;
}

__forceinline bhkPickData::bhkPickData(CFilter aiFilter, const NiPoint3 &arFrom, const NiPoint3 &arTo, float scale)
    : CustomCollideLayers(0), pnpCollector(0), eCollectorType(3),
      IncrementPickTime(true), AllowFailedPicks(true), bPickFailed(false) {
  npCastQuery.m_filterData.m_collisionFilterInfo = aiFilter.value;
  hkVector4f start = ToHavok(arFrom, scale), end = ToHavok(arTo, scale);
  hkVector4f delta, dir, inv;
  delta.setSub(end, start);
  dir.setXYZ_W(delta, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
  dir.zeroIfTrue(dir.equalZero());
  inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
  inv.setInt24W(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
  npCastQuery.m_ray.m_direction = dir;
  npCastQuery.m_ray.m_invDirection = inv;
  npCastQuery.m_ray.m_origin = start;
}

// The destination precedes the filter and the two endpoints in the constructor call.
// @f4-second-body 0x140105f20
bhkPickData FUN_140105f20(CFilter aiFilter, const NiPoint3 &arFrom, const NiPoint3 &arTo) {
  return bhkPickData(aiFilter, arFrom, arTo, DAT_1458d08d0);
}

class NiAVObject {
public:
  char sceneState[0x70];
  NiTransform m_world;
};

// The eye-height fallback dispatches through virtual slot 221.
struct ActorMethods {
  void *precedingMethods[221];
  float (*eyeHeight)(const Actor *);
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

template<class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  NiPointer &operator=(T *object) {
    if (m_pObject != object) {
      T *previous = m_pObject;
      if (object)
        object->IncRefCount();
      m_pObject = object;
      if (previous)
        previous->DecRefCount();
    }
    return *this;
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  unsigned bits = aHandle.iBits;
  if (bits) {
    unsigned index = bits & 0x1fffff;
    unsigned age = bits & 0x3e00000;
    const HandleEntry &entry = DAT_1438cd030[index];
    spSmartPointerOut = static_cast<Actor *>(entry.pObject);
    if (!(entry.iHandleEntryBits & 0x4000000) ||
        (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  unsigned bits = aHandle.iBits;
  if (bits) {
    unsigned index = bits & 0x1fffff;
    unsigned age = bits & 0x3e00000;
    const HandleEntry &entry = DAT_1438cd030[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(entry.pObject);
    if (!(entry.iHandleEntryBits & 0x4000000) ||
        (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

// The filter accessor receives storage for its class result after the actor.
extern CFilter *FUN_140d961b0(const Actor *, CFilter *);
extern bool FUN_140e494a0(const AIProcess *, const Actor *, NiPoint3 &);
extern NiAVObject *FUN_140e78520(AIProcess *);
extern NiAVObject *FUN_140e78540(AIProcess *);
extern float FUN_140d86a10(const Actor *);
class IValidateGoalFunctor {
  char functorState[8];

public:
  virtual bool ValidateGoalCandidate(const BSPathingLocation &,
                                     const BSPathingLocation &) const = 0;
};

namespace VATSUtils {
class ValidateStrangerLineOfSightGoalToOriginFunctor : public IValidateGoalFunctor {
  ActorHandle hStranger;
  RefHandle hTarget;

public:
  virtual bool ValidateGoalCandidate(const BSPathingLocation &,
                                     const BSPathingLocation &) const;
};
} // namespace VATSUtils
// src: PC_PDB_2019 0x140feeb90
bool VATSUtils::ValidateStrangerLineOfSightGoalToOriginFunctor::
    ValidateGoalCandidate(const BSPathingLocation &arOrigin,
                          const BSPathingLocation &arPotentialGoal) const {
  NiPointer<Actor> spstranger;
  FUN_140023870(hStranger, spstranger);
  Actor *stranger = spstranger.m_pObject;
  if (stranger) {
    NiPoint3 origin = arPotentialGoal.Location;
    NiPoint3 eyeLocation;
    AIProcess *process = stranger->pCurrentProcess;
    if (process && FUN_140e494a0(process, stranger, eyeLocation))
      origin = eyeLocation;
    else {
      NiAVObject *node = process ? FUN_140e78520(process) : 0;
      if (node)
        origin = node->m_world.m_Translate;
      else
        origin.z += (*reinterpret_cast<ActorMethods **>(stranger))->eyeHeight(stranger);
    }
    NiPoint3 target = arOrigin.Location;
    NiPointer<TESObjectREFR> sptarget;
    FUN_14000ac90(hTarget, sptarget);
    TESObjectREFR *ref = sptarget.m_pObject;
    if (ref) {
      const unsigned char characterForm = 65;
      Actor *actor =
          ref->cFormType == characterForm ? static_cast<Actor *>(ref) : 0;
      if (actor) {
        NiAVObject *node =
            actor->pCurrentProcess ? FUN_140e78540(actor->pCurrentProcess) : 0;
        if (node)
          target = node->m_world.m_Translate;
        else
          target.z += FUN_140d86a10(actor) * DAT_142c4b1a0;
      }
    }
    {
      CFilter filter, actorFilter;
      filter.value =
          (static_cast<unsigned>(FUN_140d961b0(stranger, &actorFilter)->group) << 16) |
          6;
      bhkPickData pd = FUN_140105f20(filter, origin, target);
      hknpAllHitsCollector collector;
      pd.SetCollector(&collector);
    }
  }
  return true;
}
}   // namespace f4m_140feeb90
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
