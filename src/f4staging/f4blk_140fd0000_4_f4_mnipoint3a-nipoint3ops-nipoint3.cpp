// src/f4staging/f4blk_140fd0000_4_f4_mnipoint3a-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "NiPoint3A.h"
#include "TESObjectREFR.h"

// @f4 0x140fd4370
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140fd4370 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
extern const hkSimdFloat32 DAT_143828670;
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {
  typedef hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> Base;
  hknpBodyId() {}
  explicit hknpBodyId(int v) : Base(v) {}
  static hknpBodyId invalid() { return hknpBodyId(0x7fffffff); }
};
struct hknpMaterialId : hkHandle<unsigned short, 0xffff, struct hknpMaterialIdBaseDiscriminant> {
  typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdBaseDiscriminant> Base;
  hknpMaterialId() {}
  explicit hknpMaterialId(int v) : Base(v) {}
  static hknpMaterialId invalid() { return hknpMaterialId(0xffff); }
};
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
    m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
    m_queryBodyInfo.m_shapeKey = ~0u;
    m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
    m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_queryBodyInfo.m_shapeUserData = 0;
    m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
    m_hitBodyInfo.m_shapeKey = ~0u;
    m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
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
class NiAVObject;
class CFilter {
public:
  unsigned value;
};
struct hknpRayCastQueryResult : public hknpCollisionResult {};
class hknpBSWorld;
class bhkPickData {
public:
  struct RayQueryStorage {
    hkVector4f query[6];
  };
  RayQueryStorage npCastQuery;
  hknpRayCastQueryResult npResult;
  hkRefPtr<const hknpBSWorld> spCastWorld;
  unsigned __int64 CustomCollideLayers;
  hknpCollisionQueryCollector *pnpCollector;
  unsigned eCollectorType;
  bool IncrementPickTime, AllowFailedPicks, bPickFailed;
  bhkPickData(CFilter, const NiPoint3 &, const NiPoint3 &);
  void SortAllCollectorHits();
  float GetHitFraction(const hknpRayCastQueryResult &) const;
};
struct PickVisitor {
  bool *ignoreHead;
  bhkPickData *pickData;
  bool *finished;
};
extern unsigned FUN_140fdc750(NiAVObject *, PickVisitor *);
struct hknpShapeCastQueryResult : hknpCollisionResult {};
class hknpThreadSafetyCheck {
public:
  void acquireReadAccess();
  void releaseReadAccess();
};
struct SurfaceMaterial {
  char properties[16];
  bool useRaycast;
  char response[63];
};
struct MaterialLibrary {
  char settings[40];
  SurfaceMaterial *materials;
};
class hknpBSWorld : public hkReferencedObject {
public:
  char simulation[0x5b8];
  MaterialLibrary *materials;
  char managers[0xc0];
  hknpThreadSafetyCheck check;
  MaterialLibrary *GetMaterialLibrary() {
    struct Scope {
      hknpThreadSafetyCheck &check;
      Scope(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
      ~Scope() { check.releaseReadAccess(); }
    } guard(check);
    return materials;
  }
  bool needsRaycast(hknpMaterialId material) {
    return GetMaterialLibrary()->materials[material.value()].useRaycast;
  }
};
class bhkWorld {
public:
  char worldState[0x60];
  hknpBSWorld *spWorldNP;
};

class BGSProjectile;
class NiNode;
class NiAVObject {
public:
  struct Methods {
    void *objectMethods[4];
    NiNode *(*asNode)(NiAVObject *);
  } *methods;
};
class bhkNPCollisionObject {
public:
  char objectState[16];
  NiAVObject *sceneObject;
  NiNode *AsNode() { return sceneObject ? sceneObject->methods->asNode(sceneObject) : 0; }
};
struct ReferenceMethods {
  void *formMethods[0x8b];
  NiAVObject *(*get3D)(TESObjectREFR *, bool);
};
class BGSMaterialType {
public:
  char form[0x68];
  unsigned materialID;
};
class Projectile : public TESObjectREFR {
public:
  // Two aligned contact vectors give each record a 64-byte stride.
  struct __declspec(align(16)) ImpactCreation {
    NiPoint3A ContactPoint, ContactNormal;
    TESObjectREFR *pCollidee;
    CFilter CollisionFilter;
    hknpBodyId CollisionBodyId;
    unsigned iCollisionShapeKey;
    bool bSpellCast, bBackface, bTrigger;
  };
  struct Methods {
    void *referenceMethods[0xdc];
    bool (*getKillOnCollision)(Projectile *);
    void *projectileQueries[2];
    bool (*getAllowMovement)(Projectile *);
    unsigned (*getCollisionGroup)(Projectile *);
    void *projectileActions[3];
    unsigned (*addImpact)(Projectile *, const ImpactCreation &);
  };
  const Methods *dispatch() const { return *reinterpret_cast<const Methods *const *>(this); }
  char projectileState[0x150];
  unsigned __int64 uiFlags;

protected:
  virtual bool HandleHits(const hknpAllHitsCollector &, const NiPoint3 &, const NiPoint3 &);
};
class TaskQueueInterface;
extern float DAT_1437b2f70;
extern TaskQueueInterface *DAT_145ac64f0;
extern const __m128 DAT_145ad6f50, DAT_142c66b00;
extern void FUN_140fc8210(Projectile::ImpactCreation *, TESObjectREFR *, const hknpCollisionResult &,
                          bool);
extern class bhkWorld *FUN_1403b49a0(TESObjectCELL const *self);
// The layer query returns the 32-bit collision layer enum.
extern int FUN_1402fabd0(BGSProjectile const *self);
extern class TESObjectREFR *FUN_14063baf0(class hknpBSWorld const &arWorld, struct hknpBodyId aBodyId);
extern bool FUN_140fd3be0(class TESObjectREFR *apCollidee, class CFilter aiFilter,
                          class Projectile *apProjectile, struct hknpBodyId aHitBodyId);
extern class bhkNPCollisionObject *FUN_141d7f2f0(class bhkWorld const *apWorld,
                                                 struct hknpBodyId const &aBodyId);
extern bool FUN_141d8d5e0(struct hknpShapeCastQueryResult const &arResult,
                          class bhkWorld const &arWorld);
// The limb enum occupies a 32-bit argument slot and receives the sentinel -1.
extern class BGSMaterialType *FUN_140fd1da0(Projectile *self, class TESObjectREFR *apTargetRef,
                                            class NiPoint3 const &arHitLocation,
                                            class CFilter aCollisionFilter, struct hknpBodyId aBodyId,
                                            unsigned int aShapeKey, class NiNode *apClosestBone,
                                            int aeDamagedLimb);
// Both calls take the low seven filter bits as a 32-bit layer enum.
extern bool FUN_140fd4ad0(Projectile *self, class TESObjectREFR *apTargetRef,
                          class NiPoint3 const &arHitLocation, class NiPoint3 const &arHitNormal,
                          int aeCollisionLayer, unsigned int auiMaterial);
extern void FUN_140d5bbb0(TaskQueueInterface *self, float afSplashingBodySize,
                          class NiPoint3 const &aSplashLocation);
extern bool FUN_140fd5070(Projectile *self, class TESObjectREFR *apTarget, int aeCollisionLayer);
extern void FUN_140fcb600(Projectile *self);

static __forceinline bool PickActor(TESObjectREFR *actor, bhkPickData &actorPick, bool ignoreHead) {
  NiAVObject *root = (*reinterpret_cast<ReferenceMethods **>(actor))->get3D(actor, false);
  bool finished = false;
  PickVisitor visitor = {&ignoreHead, &actorPick, &finished};
  FUN_140fdc750(root, &visitor);
  actorPick.SortAllCollectorHits();
  return finished;
}
// src: PC_PDB_2019 0x140fd4370
bool Projectile::HandleHits(const hknpAllHitsCollector &arCollector, const NiPoint3 &arFrom,
                            const NiPoint3 &arTo) {
  bool allowMovement = true;
  bhkWorld *world = pParentCell ? FUN_1403b49a0(pParentCell) : 0;
  for (int i = 0; allowMovement && i < arCollector.getNumHits(); ++i) {
    const hknpCollisionResult *hit = &arCollector.getHits()[i];
    unsigned filter = hit->m_hitBodyInfo.m_shapeCollisionFilterInfo;
    if ((filter >> 16) == dispatch()->getCollisionGroup(this))
      continue;
    bool useRaycast =
        (filter & 127) == 8 && world->spWorldNP->needsRaycast(hit->m_hitBodyInfo.m_shapeMaterialId);
    hknpRayCastQueryResult raycastHit;
    // Both contact vectors use aligned full-width stores.
    __declspec(align(16)) NiPoint3A impactHitLocation, impactHitNormal;
    NiNode *bone = 0;
    if (useRaycast) {
      unsigned layer = FUN_1402fabd0(reinterpret_cast<const BGSProjectile *>(data.pObjectReference));
      CFilter pickFilter = {(layer & 127) | (dispatch()->getCollisionGroup(this) << 16)};
      bhkPickData actorPick(pickFilter, arFrom, arTo);
      hknpAllHitsCollector rayCollector;
      actorPick.pnpCollector = &rayCollector;
      actorPick.eCollectorType = 0;
      TESObjectREFR *actor = FUN_14063baf0(*world->spWorldNP, hit->m_hitBodyInfo.m_bodyId);
      if (actor) {
        if (PickActor(actor, actorPick, false)) {
          for (int j = 0; j < rayCollector.m_hits.getSize(); ++j) {
            hknpRayCastQueryResult currHit =
                static_cast<const hknpRayCastQueryResult &>(rayCollector.m_hits[j]);
            CFilter impactFilter = {currHit.m_hitBodyInfo.m_shapeCollisionFilterInfo};
            if (!FUN_140fd3be0(actor, impactFilter, this, currHit.m_hitBodyInfo.m_bodyId))
              continue;
            bhkNPCollisionObject *object =
                FUN_141d7f2f0(world, hknpBodyId(currHit.m_hitBodyInfo.m_bodyId));
            bone = object ? object->AsNode() : 0;
            raycastHit = currHit;
            NiPoint3 delta = arTo - arFrom;
            impactHitLocation = arFrom + delta * actorPick.GetHitFraction(raycastHit);
            impactHitNormal = raycastHit.m_normal.m_quad;
            break;
          }
        }
      }
    } else {
      const hknpShapeCastQueryResult *__restrict result =
          static_cast<const hknpShapeCastQueryResult *>(hit);
      const __m128 position = _mm_mul_ps(DAT_145ad6f50, result->m_position.m_quad);
      const __m128 normal = result->m_normal.m_quad;
      impactHitLocation = position;
      impactHitNormal = normal;
      if (FUN_141d8d5e0(*result, *world))
        impactHitNormal = _mm_mul_ps(normal, DAT_142c66b00);
    }
    if (raycastHit.m_hitBodyInfo.m_bodyId.isValid())
      hit = &raycastHit;
    else if (useRaycast)
      continue;
    if (!hit->m_hitBodyInfo.m_bodyId.isValid())
      continue;
    TESObjectREFR *target = FUN_14063baf0(*world->spWorldNP, hit->m_hitBodyInfo.m_bodyId);
    CFilter impactFilter = {hit->m_hitBodyInfo.m_shapeCollisionFilterInfo};
    BGSMaterialType *material =
        FUN_140fd1da0(this, target, impactHitLocation, impactFilter, hit->m_hitBodyInfo.m_bodyId,
                      hit->m_hitBodyInfo.m_shapeKey, bone, -1);
    unsigned materialID = material ? material->materialID : 0;
    unsigned layer = impactFilter.value & 127;
    bool spell = FUN_140fd4ad0(this, target, impactHitLocation, impactHitNormal, layer, materialID);
    ImpactCreation impactCData;
    FUN_140fc8210(&impactCData, target, *hit, spell);
    bool added = dispatch()->addImpact(this, impactCData) != ~0u;
    if (!added && layer == 11 && !(static_cast<unsigned char>(uiFlags >> 40) & 1)) {
      uiFlags |= 1ull << 40;
      FUN_140d5bbb0(DAT_145ac64f0, DAT_1437b2f70, impactHitLocation);
    }
    if (!added && target) {
      FUN_140fd5070(this, target, layer);
    } else {
      allowMovement = dispatch()->getAllowMovement(this);
      if (dispatch()->getKillOnCollision(this))
        FUN_140fcb600(this);
    }
  }
  return allowMovement;
}
}   // namespace f4m_140fd4370
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
