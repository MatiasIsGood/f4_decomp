#define NIPOINT3_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "Actor.h"
#include "AIProcess.h"
#include "hkPlanarPrelude.h"
class TESWaterForm : public TESForm {};
class CFilter {
public:
  unsigned uiFilter;
  CFilter(unsigned filter = 0) : uiFilter(filter) {}
};
class bhkNPCollisionObject {
public:
  CFilter GetCollisionFilterInfo() const;
};
class bhkCharacterController : public bhkNPCollisionObject {
public:
  struct CheckGoodType {
    bool bCheckDangerous, bCheckActors, bCheckGround, bCheckEnvironment, bUseHitToleranceCheck;
  };
  bool CheckGoodPos(const NiPoint3 &, const CheckGoodType &, bool);
};
class hknpBSWorld : public hkReferencedObject {};
class bhkPickData {
public:
  char npCastQuery[0x60];
  struct {
    hkVector4f m_position;
    char resultData[0x50];
  } npResult;
  hkRefPtr<const hknpBSWorld> spCastWorld;
  uint64_t CustomCollideLayers;
  class hknpCollisionQueryCollector *pnpCollector;
  unsigned eCollectorType;
  bool IncrementPickTime, AllowFailedPicks, bPickFailed;
  bhkPickData(CFilter, const NiPoint3 &, const NiPoint3 &);
};
class bhkWorld {
public:
  bool PickObject(bhkPickData &);
};
class TESObjectCELL {
public:
  bool GetWaterHeight(const NiPoint3 &, float &,
                      BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> *);
  TESWaterForm *GetWaterType() const;
};
extern bhkWorld *FUN_1403b49a0(const TESObjectCELL *self);
extern float FUN_140d866a0(const Actor *self);
extern bhkCharacterController *FUN_140e72d50(AIProcess *self);
static inline bhkCharacterController *GetController(Actor *actor) {
  return actor->pCurrentProcess ? FUN_140e72d50(actor->pCurrentProcess) : 0;
}
static inline CFilter CollisionFilter(Actor *actor) {
  bhkCharacterController *controller = GetController(actor);
  const CFilter &filter = controller ? controller->GetCollisionFilterInfo() : CFilter();
  return CFilter(filter.uiFilter);
}
extern const __m128 DAT_142d3f0b0, DAT_142d3f0c0, DAT_142d3f0e0;
extern float DAT_143792610;
extern float DAT_143727ed8;
extern const float DAT_142c66a64;
static inline float MaskedComponent(const __m128 &mask, __m128 v) {
  __m128 a = _mm_and_ps(mask, v);
  __m128 b = _mm_or_ps(_mm_shuffle_ps(a, a, 0x4e), a);
  return _mm_cvtss_f32(_mm_or_ps(_mm_shuffle_ps(b, b, 0xb1), b));
}

// The actor arrives first. The shared layout has no declaration for this method.
// src: PC_PDB_2019 0x140da2370
bool IsLocationSafe(Actor *self, NiPoint3 &aLocation) {
  NiPoint3 footPoint(aLocation.x, aLocation.y, aLocation.z);
  NiPoint3 from, to;
  from.x = footPoint.x;
  from.y = footPoint.y;
  to.x = footPoint.x;
  to.y = footPoint.y;
  struct CastHeights {
    float top, bottom;
  } heights = {footPoint.z, footPoint.z};
  float height = FUN_140d866a0(self) * 0.25f;
  heights.top += height < DAT_142c66a64 ? height : DAT_142c66a64;
  heights.bottom -= DAT_143727ed8;
  from.z = heights.top;
  to.z = heights.bottom;
  bhkPickData positionFinder(CollisionFilter(self), from, to);
  TESObjectCELL *cell = self->pParentCell;
  if (cell && !FUN_1403b49a0(cell)->PickObject(positionFinder))
    return false;

  footPoint.x =
      MaskedComponent(DAT_142d3f0b0, positionFinder.npResult.m_position.m_quad) * DAT_143792610;
  footPoint.y =
      MaskedComponent(DAT_142d3f0c0, positionFinder.npResult.m_position.m_quad) * DAT_143792610;
  footPoint.z =
      MaskedComponent(DAT_142d3f0e0, positionFinder.npResult.m_position.m_quad) * DAT_143792610;
  TESWaterForm *water = cell ? cell->GetWaterType() : 0;
  if (water && water->GetDangerous()) {
    float waterHeight = 0.0f;
    cell->GetWaterHeight(footPoint, waterHeight, 0);
    if (waterHeight > footPoint.z) {
      float actorHeight = FUN_140d866a0(self);
      if (actorHeight != 0 && (waterHeight - footPoint.z) / actorHeight >= 0.01f)
        return false;
    }
  }
  bhkCharacterController *controller = GetController(self);
  if (controller) {
    bhkCharacterController::CheckGoodType checks = {true, true, true, true, false};
    return controller->CheckGoodPos(footPoint, checks, false);
  }
  return true;
}
