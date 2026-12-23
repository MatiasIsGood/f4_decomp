// src/f4staging/f4blk_140010000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
#include "havok_base.h"
#include "NiPoint3.h"
#include "TESObjectREFR.h"

// @f4 0x14001b430
#pragma push_macro("g_vectorfConstants")
namespace f4m_14001b430 {
// g_vectorfConstants: the shared map binds the name at 0x143828460, but the table starts at 0x143828450 (brief, kit 2026-11-27.2)
#define g_vectorfConstants DAT_143828450

// Havok query types: layouts as in the verified CalculateLOSInternal (0x1410b8e40)
class hknpBodyId {
public:
  unsigned m_serialAndIndex;
  hknpBodyId() : m_serialAndIndex(0x7fffffffu) {}
};
typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdDiscriminant> hknpMaterialId;
class hknpCollisionFilter;
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
  hknpQueryFilterData()
      : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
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
class hknpBSWorld : public hkReferencedObject {};
// vtables bound by address: ??_7hknpClosestHitCollector@@6B@ and ??_7hkBaseObject@@6B@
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
  hknpClosestHitCollector() : hknpCollisionQueryCollector(DAT_142c4a818), m_hasHit(false) {}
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
      : CustomCollideLayers(0), pnpCollector(0), eCollectorType(3), IncrementPickTime(true),
        AllowFailedPicks(true), bPickFailed(false) {}
  void SetStartEnd(const NiPoint3 &, const NiPoint3 &);
};

class NiAVObject;
class TES {
public:
  NiAVObject *Pick(bhkPickData &);
};
extern TES *DAT_145aa4288;
// TESObjectREFR::FindReferenceFor3D (static; the kit header has no methods)
extern TESObjectREFR *FUN_140408580(NiAVObject *apAVObjectIn);

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(T *object) : ptr(object) {
    if (ptr)
      ptr->IncRefCount();
  }
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
};

// collision filter word: layer in the low bits, collision group in the high 16
class CFilter {
public:
  unsigned int uiFilter;
  unsigned short QCollisionGroup() const { return static_cast<unsigned short>(uiFilter >> 16); }
};

namespace {

// src: PC_PDB_2019 0x14001b430
bool TestLOS(const NiPoint3 &arStart, const NiPoint3 &arEnd, const CFilter &arCollisionFilter) {
  bhkPickData kpickRes;
  hknpClosestHitCollector kcollector;
  kpickRes.pnpCollector = &kcollector;
  kpickRes.eCollectorType = 1;
  kpickRes.npCastQuery.m_filterData.m_collisionFilterInfo = (arCollisionFilter.QCollisionGroup() << 16) | 0x29;
  kpickRes.SetStartEnd(arStart, arEnd);
  NiAVObject *pPicked = DAT_145aa4288->Pick(kpickRes);
  NiPointer<TESObjectREFR> spRef(FUN_140408580(pPicked));
  return pPicked == 0;
}

}  // namespace
}   // namespace f4m_14001b430
#pragma pop_macro("g_vectorfConstants")
