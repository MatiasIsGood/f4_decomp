// src/f4staging/f4blk_140fd0000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <math.h>
#include <intrin.h>

// @f4 0x140fd53b0
namespace f4m_140fd53b0 {
struct ProjectilePoint {
    float x, y, z;
    ProjectilePoint& operator=(const ProjectilePoint& rhs) {
        x = rhs.x; y = rhs.y; z = rhs.z;
        return *this;
    }
};
struct __declspec(align(16)) RotationRow {
    float x, y, z, w;
    RotationRow() {}
    RotationRow(const RotationRow& v) { _mm_store_ps(&x, _mm_load_ps(&v.x)); }
    RotationRow& operator=(const RotationRow& rhs) {
        x = rhs.x; y = rhs.y; z = rhs.z; w = rhs.w;
        return *this;
    }
};
struct __declspec(align(16)) ProjectileRotation {
    RotationRow first, second, third;
    ProjectileRotation() {}
    ProjectileRotation(const ProjectileRotation& v) : first(v.first), second(v.second), third(v.third) {}
    void FUN_141b92840(float yaw, float pitch, float roll);
    bool FUN_141b926f0(float& yaw, float& pitch, float& roll) const;
};
struct ProjectileNode {
    char objectState[0x30];
    ProjectileRotation rotation;
    ProjectilePoint position;
};
struct Projectile;
struct ProjectileMethods {
    void (*other[140])();
    ProjectileNode* (*getNode)(Projectile*);
};
struct Projectile {
    ProjectileMethods* methods;
    char formData[0xb8];
    ProjectilePoint angles;
    unsigned rotationState;
    ProjectilePoint position;
    char flightState[0xa4];
    ProjectilePoint movementDirection;
    char impactData[0xd4];
    unsigned __int64 flags;
    bool adjustsElevation() const { return ((flags >> 6) & 1) != 0; }
};
extern const float DAT_1437b2e60;
void FUN_140fd53b0(Projectile* projectile, bool rotate, bool elevate, ProjectileNode* node) {
    if (!node) node = projectile->methods->getNode(projectile);
    if (node) {
        node->position = projectile->position;
        if (rotate) {
            ProjectileRotation rotation;
            rotation.FUN_141b92840(projectile->angles.z, projectile->angles.x, projectile->angles.y);
            node->rotation = rotation;
        }
        if (elevate && projectile->adjustsElevation()) {
            ProjectileRotation rotation = node->rotation;
            float yaw, pitch, roll;
            rotation.FUN_141b926f0(yaw, pitch, roll);
            float sine = projectile->movementDirection.z;
            pitch = -(sine > -1.0f ? (sine < 1.0f ? asinf(sine) : DAT_1437b2e60) : -DAT_1437b2e60);
            rotation.FUN_141b92840(yaw, pitch, roll);
            node->rotation = rotation;
        }
    }
}
}   // namespace f4m_140fd53b0

// @f4 0x140fd58a0
namespace f4m_140fd58a0 {
class Actor;
class ActorCause;
class AIProcess;
class BGSDecalGroup;
class BGSHazard;
class BGSImpactData;
class BGSImpactDataSet;
class BGSImpactManager;
class BGSMaterialType;
class BSFixedString;
class BSTempEffectParticle;
class EffectSetting;
class Hazard;
class MagicItem;
class NiAVObject;
class NiCamera;
class NiMatrix3;
class TESObjectCELL;
class TESObjectREFR;

extern unsigned DAT_1438cce04;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
  BSUntypedPointerHandle() : uiHandle(DAT_1438cce04) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other)
      : uiHandle(other.uiHandle) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long uiRefCount;
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if (!(_InterlockedDecrement(&uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer() : pObject(0) {}
  ~NiPointer() throw() {
    if (pObject)
      pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pold = pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      pObject = apObject;
      if (pold)
        pold->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry
    DAT_1438cd030[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.uiHandle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >>
         11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.pObject != 0;
}

template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
  BSPointerHandleSmartPointer(const BSPointerHandle<T> &aHandle) throw() {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle,
                                                                       *this);
  }
};

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &pt) : x(pt.x), y(pt.y), z(pt.z) {}
  NiPoint3 &operator=(const NiPoint3 &pt) {
    x = pt.x;
    y = pt.y;
    z = pt.z;
    return *this;
  }
  NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
  NiPoint3 operator-(const NiPoint3 &pt) const {
    return NiPoint3(x - pt.x, y - pt.y, z - pt.z);
  }
  float Length() const { return sqrtf(x * x + y * y + z * z); }
};
__declspec(align(16)) class NiPoint3A : public NiPoint3 {
public:
  NiPoint3A() {}
  NiPoint3A(const NiPoint3 &pt) : NiPoint3(pt) {}
  NiPoint3A(const NiPoint3A &pt) { _mm_store_ps(&x, _mm_load_ps(&pt.x)); }
  explicit NiPoint3A(__m128 v) { _mm_store_ps(&x, v); }
  NiPoint3A operator-() const {
    return NiPoint3A(_mm_sub_ps(_mm_setzero_ps(), _mm_load_ps(&x)));
  }
};
class NiMatrix3 {
public:
  __m128 entry[3];
};

class TESForm {
public:
  virtual ~TESForm();
  char formData[12];
  unsigned formID;
  char formFlags[2];
  unsigned char cFormType;
};
struct TESModelMethods {
  void *lifetime[7];
  const char *(*GetModel)(const void *);
};
class TESModel {
public:
  TESModelMethods *methods;
  char modelData[0x28];
  const char *GetModel() const throw() { return methods->GetModel(this); }
};
class BGSImpactData : public TESForm, public TESModel {
public:
  enum ORIENTATION : int;
  float fEffectDuration;
  ORIENTATION eOrient;
  char impactFields[0x38];
  BGSHazard *pHazard;
};
class BGSMaterialType {
public:
  char formData[0x60];
  BSFixedString *materialNameStorage;
  const BSFixedString &GetName() const {
    return *reinterpret_cast<const BSFixedString *>(&materialNameStorage);
  }
};
struct MagicItemMethods {
  void *formMethods[105];
  int (*GetCastingType)(const MagicItem *);
};
class MagicItem : public TESForm {
public:
  int GetCastingType() const throw() {
    return (*reinterpret_cast<MagicItemMethods *const *>(this))
        ->GetCastingType(this);
  }
};
class ActorCause {
public:
  BSPointerHandle<Actor> hActor;
  const BSPointerHandle<Actor> &GetActor() const { return hActor; }
};
struct RefMethods {
  void *formMethods[102];
  ActorCause *(*GetActorCause)(const TESObjectREFR *);
  void *moreMethods[37];
  NiAVObject *(*Get3D)(const TESObjectREFR *);
};
class TESBoundObject : public TESForm {};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0x88];
  TESObjectCELL *pParentCell;
  char refData2[0x20];
  TESBoundObject *pObjectReference;
  char refData3[0x28];
  BSPointerHandle<TESObjectREFR> GetHandle() throw();
  const char *GetBaseFullName() const throw();
  ActorCause *GetActorCause() const throw() {
    return (*reinterpret_cast<RefMethods *const *>(this))->GetActorCause(this);
  }
  NiAVObject *Get3D() const throw() {
    return (*reinterpret_cast<RefMethods *const *>(this))->Get3D(this);
  }
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x1f0];
  AIProcess *pCurrentProcess;
};
inline Actor *AsActor(TESObjectREFR *obj) {
  return obj ? (obj->cFormType == 65 ? static_cast<Actor *>(obj) : 0) : 0;
}
class BGSProjectile : public TESBoundObject {
public:
  char projectileData[0xe0];
  float fForce;
};
class NiCamera {
public:
  char objectData[0xa0];
  NiPoint3 kWorldTranslate;
};
class TESObjectWEAP : public TESBoundObject {
public:
  struct InstanceData {
    char instanceFields[0x58];
    BGSImpactDataSet *pImpactDataSet;
  };
  char weaponFields[0x178];
  InstanceData weaponData;
};
template <class T> struct BGSObjectInstanceT {
  T *pObject;
  typename T::InstanceData *spInstanceData;
};

struct ImpactSoundData {
  BGSImpactData *pImpactData;
  const NiPoint3 *pLocation;
  NiAVObject *pObjectToFollow;
  void *pSound1;
  void *pSound2;
  bool bPlaySound1;
  bool bPlaySound2;
  bool bPlayedSound;
  void *pMovementData;
  ImpactSoundData(BGSImpactData *apImpactData, const NiPoint3 *apLocation)
      : pImpactData(apImpactData), pLocation(apLocation), pObjectToFollow(0),
        pSound1(0), pSound2(0), bPlaySound1(true), bPlaySound2(false),
        bPlayedSound(false), pMovementData(0) {}
};
struct ImpactSoundDebugData {};
extern NiPoint3 DAT_145c08da0;
struct SpawnData {
  BGSHazard *pHazard;
  TESObjectCELL *pCell;
  NiPoint3 kLocation;
  NiPoint3 kContactNormal;
  NiPoint3 kAngle;
  ActorCause *pActorCause;
  float fMagnitude;
  float fRadius;
  float fLifetime;
  bool bHostile;
  bool bFlag1;
  bool bFlag2;
  SpawnData()
      : kAngle(DAT_145c08da0), pActorCause(0), fMagnitude(0.0f), fRadius(0.0f), fLifetime(0.0f),
        bHostile(false), bFlag1(false), bFlag2(false) {}
};

extern BGSImpactDataSet *FUN_14006ff80(EffectSetting *self, bool abDualCasting) throw();
extern BGSMaterialType *FUN_1404b3580(unsigned int auiID) throw();
extern BGSImpactData *FUN_1404acde0(BGSImpactDataSet *self,
                                    const BGSMaterialType *apType) throw();
extern int FUN_1404ac130(const BGSImpactData *self) throw();
extern void FUN_140e37ec0(AIProcess *self, Actor *apActor,
                          const NiPoint3 &arLocation, int aiSoundLevel,
                          TESObjectREFR *apRef) throw();
extern NiCamera *FUN_140d3c6b0() throw();
extern const BSFixedString &FUN_140158810() throw();
extern void FUN_140436070(const NiPointer<TESObjectREFR> &ahTarget,
                          const NiPointer<TESObjectREFR> &ahCause,
                          unsigned int auiSourceFormID,
                          unsigned int auiProjectileFormID,
                          const BSFixedString &arMaterial) throw();
extern void FUN_1404ac180(BGSImpactData::ORIENTATION aeOrientation,
                          const NiPoint3A &arProjectileMovement,
                          const NiPoint3A &arSurfaceNormal, bool abBackface,
                          NiPoint3A &arOrientationVec) throw();
extern void FUN_141c93da0(const NiPoint3A &apVector, NiMatrix3 &arResult) throw();
extern BSTempEffectParticle *FUN_140734770(TESObjectCELL *apCell,
                                           float afLifetime,
                                           const char *apParticleFilename,
                                           const NiMatrix3 &aRotation,
                                           const NiPoint3 &aPosition,
                                           float afScale, unsigned int auiFlags,
                                           NiAVObject *apFollowObject) throw();
extern BSTempEffectParticle *FUN_140734560(TESObjectCELL *apCell,
                                           float afLifetime,
                                           const char *apParticleFilename,
                                           const NiPoint3 &aVector,
                                           const NiPoint3 &aPosition,
                                           float afScale, unsigned int aiFlags,
                                           NiAVObject *apFollowObject) throw();
extern void FUN_140268430(TESObjectCELL *cell, const char *collideeName,
                          float force, float decalSize, const char *nifName,
                          const BSFixedString &matName, const NiPoint3 &hitLoc,
                          const NiPoint3 &n) throw();
extern bool FUN_140d19f20(BGSImpactManager *self, ImpactSoundData &arSD,
                          const ImpactSoundDebugData &arDD) throw();
extern void FUN_140fbaa60(SpawnData *self, MagicItem *apSpell,
                          EffectSetting *apEffect, bool abDualCast,
                          float afScale) throw();
extern Hazard *FUN_140fbb520(const SpawnData &arSpawnData) throw();

extern BGSImpactManager *DAT_1459da120;
extern float DAT_143727650;
extern float DAT_145b5b6d0;
extern unsigned DAT_145aa4390;
extern float DAT_1437928e0;
extern float DAT_1437928f8;
extern int DAT_145aa4258;
extern const char DAT_142c4bb83[];

class Projectile : public TESObjectREFR {
public:
  class ImpactData {
  public:
    char impactFields[0x4c];
    float fDecalSize;
    char impactFields2[10];
    bool bEffectSpawned;
    bool bBackface;
  };
  char projectileFields[0x70];
  NiPoint3 MovementDirection;
  NiPoint3 Velocity;
  void *spLight;
  void *spActorCause;
  BSPointerHandle<TESObjectREFR> hShooter;
  BSPointerHandle<TESObjectREFR> hDesiredTarget;
  char sounds[16];
  void *pExplosion;
  MagicItem *pSpell;
  int eCastingSource;
  EffectSetting *pAVEffect;
  char artFields[0x38];
  float fPower;
  char flightFields[0x1c];
  BGSObjectInstanceT<TESObjectWEAP> WeaponSource;
  char ammoFields[0x18];
  unsigned __int64 uiFlags;

  bool QDualCast() const { return ((uiFlags >> 28) & 1) != 0; }
  BGSImpactDataSet *GetImpactDataSet() const {
    BGSImpactDataSet *pset = 0;
    if (WeaponSource.pObject) {
      pset = WeaponSource.spInstanceData
                 ? WeaponSource.spInstanceData->pImpactDataSet
                 : WeaponSource.pObject->weaponData.pImpactDataSet;
    } else if (pAVEffect) {
      pset = FUN_14006ff80(pAVEffect, QDualCast());
    }
    return pset;
  }
  void ApplyDecals(const NiPoint3 &arContactPoint,
                   const NiPoint3 &arContactNormal, unsigned int aeMaterial,
                   bool abPermanent, BGSImpactData *apImpactData,
                   BGSDecalGroup *apDecalGroup, bool abForceAdd,
                   ImpactData *apImpactInstance) throw();

protected:
  void SpawnCollisionEffects(TESObjectREFR *apCollidee,
                             const NiPoint3 &arContactPoint,
                             const NiPoint3 &arContactNormal,
                             unsigned int aeMaterial,
                             bool abRotateToProjectileDirection,
                             ImpactData *apImpactInstance);
};

// src: PC_PDB_2019 0x140fd58a0
void Projectile::SpawnCollisionEffects(TESObjectREFR *apCollidee,
                                       const NiPoint3 &arContactPoint,
                                       const NiPoint3 &arContactNormal,
                                       unsigned int aeMaterial,
                                       bool abRotateToProjectileDirection,
                                       ImpactData *apImpactInstance) {
  if (apImpactInstance) {
    if (apImpactInstance->bEffectSpawned)
      return;
    apImpactInstance->bEffectSpawned = true;
  }

  BGSImpactDataSet *pimpactSet = GetImpactDataSet();
  BGSMaterialType *pmaterial = FUN_1404b3580(aeMaterial);
  BGSImpactData *pimpact =
      (pimpactSet && pmaterial) ? FUN_1404acde0(pimpactSet, pmaterial) : 0;

  if (pimpact) {
    ActorCause *pcause = GetActorCause();
    BSPointerHandle<Actor> hactorCause =
        pcause ? pcause->GetActor() : BSPointerHandle<Actor>();
    NiPointer<Actor> spactorCause;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactorCause, spactorCause);
    if (spactorCause) {
      AIProcess *pprocess = spactorCause->pCurrentProcess;
      if (pprocess)
        FUN_140e37ec0(pprocess, spactorCause, arContactPoint,
                      FUN_1404ac130(pimpact), 0);
    }
  }

  if (AsActor(apCollidee) && !pSpell)
    return;

  NiPoint3 kcameraDiff = arContactPoint - FUN_140d3c6b0()->kWorldTranslate;
  float fmaxDistance = DAT_143727650;
  unsigned int uiskip;
  if (hShooter.uiHandle != DAT_145aa4390 && DAT_145b5b6d0 >= DAT_1437928e0)
    uiskip = 12;
  else
    uiskip = DAT_145b5b6d0 >= DAT_1437928f8 ? 4 : 0;
  if (DAT_145aa4258 ||
      kcameraDiff.Length() > fmaxDistance / (float)((uiskip >> 2) + 1))
    uiskip |= 3;

  if (apCollidee) {
    unsigned int uisourceID = 0;
    if (WeaponSource.pObject)
      uisourceID = WeaponSource.pObject->formID;
    else if (pSpell)
      uisourceID = pSpell->formID;
    ActorCause *pcause = GetActorCause();
    BSPointerHandle<Actor> hactorCause =
        pcause ? pcause->GetActor() : BSPointerHandle<Actor>();
    NiPointer<Actor> spactorCause;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactorCause, spactorCause);
    BSPointerHandle<TESObjectREFR> hrefrCause =
        spactorCause ? BSPointerHandle<TESObjectREFR>(spactorCause->GetHandle())
                     : BSPointerHandle<TESObjectREFR>();
    NiPointer<TESObjectREFR> sprefrCause;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hrefrCause, sprefrCause);
    BSPointerHandleSmartPointer<TESObjectREFR> sptarget(apCollidee->GetHandle());
    FUN_140436070(sptarget, sprefrCause, uisourceID,
                  pObjectReference->formID,
                  pmaterial ? pmaterial->GetName() : FUN_140158810());
  }

  if (!pimpact)
    return;

  if (!(uiskip & 10))
    ApplyDecals(arContactPoint, arContactNormal, aeMaterial, false, pimpact, 0,
                false, apImpactInstance);
  float fdecalSize = 0.0f;

  if (!(uiskip & 8)) {
    const char *pmodel = pimpact->GetModel();
    if (pmodel && *pmodel) {
      bool bbackface = apImpactInstance ? apImpactInstance->bBackface : false;
      NiPoint3A impactEffectVector;
      FUN_1404ac180(pimpact->eOrient, MovementDirection, arContactNormal,
                    bbackface, impactEffectVector);
      NiAVObject *pfollow = apCollidee ? apCollidee->Get3D() : 0;
      if (abRotateToProjectileDirection) {
        NiMatrix3 particleRot;
        FUN_141c93da0(impactEffectVector, particleRot);
        FUN_140734770(pParentCell, pimpact->fEffectDuration, pmodel,
                      particleRot, arContactPoint, 1.0f, 7, pfollow);
      } else {
        FUN_140734560(pParentCell, pimpact->fEffectDuration, pmodel,
                      impactEffectVector, arContactPoint, 1.0f, 7, pfollow);
      }
      const BSFixedString &matName =
          pmaterial ? pmaterial->GetName() : FUN_140158810();
      float fforce = static_cast<BGSProjectile *>(pObjectReference)->fForce;
      if (apImpactInstance)
        fdecalSize = apImpactInstance->fDecalSize;
      NiPoint3 spawnNorm = bbackface ? -impactEffectVector : impactEffectVector;
      FUN_140268430(pParentCell,
                    apCollidee ? apCollidee->GetBaseFullName() : DAT_142c4bb83,
                    fforce, fdecalSize, pmodel, matName, arContactPoint,
                    spawnNorm);
    }
  }

  if (!(uiskip & 1)) {
    ImpactSoundData soundData(pimpact, &arContactPoint);
    ImpactSoundDebugData debugData;
    FUN_140d19f20(DAT_1459da120, soundData, debugData);
  }

  if (pimpact->pHazard && pParentCell) {
    SpawnData spawnData;
    spawnData.pHazard = pimpact->pHazard;
    spawnData.pCell = pParentCell;
    spawnData.kLocation = arContactPoint;
    spawnData.kContactNormal = arContactNormal;
    spawnData.pActorCause = GetActorCause();
    spawnData.bHostile = pSpell ? pSpell->GetCastingType() != 2 : true;
    FUN_140fbaa60(&spawnData, pSpell, pAVEffect, QDualCast(), fPower);
    FUN_140fbb520(spawnData);
  }
}
}   // namespace f4m_140fd58a0
