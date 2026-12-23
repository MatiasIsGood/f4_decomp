// src/f4staging/f4blk_1410b0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1410b8e40
#pragma push_macro("g_vectorfConstants")
namespace f4m_1410b8e40 {
#define g_vectorfConstants DAT_143828450

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  NiPoint3 operator+(const NiPoint3 &p) const {
    return NiPoint3(x + p.x, y + p.y, z + p.z);
  }
  NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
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
    m_position.setZero();
    m_normal.setZero();
    m_fraction = 3.40282e38f;
    m_queryBodyInfo.reset();
    m_hitBodyInfo.reset();
  }
};

struct hknpRayCastQueryResult : hknpCollisionResult {};
struct hknpRayCastQuery : hknpCollisionQuery {
  hkcdRay m_ray;
  unsigned m_flags;
  hknpRayCastQuery() : m_flags(0) {}
};
class bhkWorld;
class hknpBSWorld : public hkReferencedObject {};
extern const void *DAT_142c4a818[], *DAT_142c4a7c0[];
struct hknpCollisionQueryCollector {
  const void **vftable;
  int m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
  hknpCollisionQueryCollector(const void **table)
      : vftable(table), m_hints(0),
        m_earlyOutThreshold(hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>()) {}
};
struct hknpClosestHitCollector : hknpCollisionQueryCollector {
  hknpCollisionResult m_hit;
  hkBool m_hasHit;
  hknpClosestHitCollector()
      : hknpCollisionQueryCollector(DAT_142c4a818), m_hasHit(false) {}
  ~hknpClosestHitCollector() { vftable = DAT_142c4a7c0; }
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
  bhkPickData()
      : CustomCollideLayers(0), pnpCollector(0), eCollectorType(3),
        IncrementPickTime(true), AllowFailedPicks(true), bPickFailed(false) {}
  void SetStartEnd(const NiPoint3 &, const NiPoint3 &);
  float GetHitFraction() const;
};
class Actor {
public:
  unsigned GetCurrentCollisionGroup() const;
};
class NiAVObject;
class TESObjectREFR {
public:
  static TESObjectREFR *FindReferenceFor3D(NiAVObject *);
};
class TES {
public:
  NiAVObject *Pick(bhkPickData &);
};
struct CollisionGroups {
  char filterState[0x1c];
  unsigned nextGroup;
  unsigned Acquire() {
    nextGroup = (nextGroup + 1) & 0xffff;
    if (!nextGroup)
      nextGroup = 10;
    return nextGroup;
  }
};
extern CollisionGroups *DAT_1458e0ad8;
extern TES *DAT_145aa4288;
// src: PC_PDB_2019 0x1410b8e40
bool CalculateLOSInternal(Actor *apActor, const NiPoint3 &arStartLocation,
                          const NiPoint3 &arEndLocation,
                          unsigned __int64 auiLayerFlags,
                          NiPoint3 *apHitLocation, TESObjectREFR **apRefHit,
                          float *apDistanceFraction) {
  bhkPickData pickData;
  hknpClosestHitCollector collector;
  pickData.pnpCollector = &collector;
  pickData.eCollectorType = 1;
  unsigned group =
      apActor ? apActor->GetCurrentCollisionGroup() : DAT_1458e0ad8->Acquire();
  pickData.npCastQuery.m_filterData.m_collisionFilterInfo = group << 16;
  pickData.SetStartEnd(arStartLocation, arEndLocation);
  pickData.CustomCollideLayers = auiLayerFlags;
  NiAVObject *hit = DAT_145aa4288->Pick(pickData);
  if (hit) {
    if (apRefHit)
      *apRefHit = TESObjectREFR::FindReferenceFor3D(hit);
    if (apHitLocation) {
      NiPoint3 d = arEndLocation - arStartLocation;
      *apHitLocation = arStartLocation + (d * pickData.GetHitFraction());
    }
    if (apDistanceFraction)
      *apDistanceFraction = pickData.GetHitFraction();
  }
  return !hit;
}
}   // namespace f4m_1410b8e40
#pragma pop_macro("g_vectorfConstants")
