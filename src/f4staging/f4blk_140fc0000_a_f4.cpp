// src/f4staging/f4blk_140fc0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <new>

// @f4 0x140fcab40
namespace f4m_140fcab40 {
class BGSExplosion;
class TESObjectCELL;
class Actor;
class ActorCause;
class BGSLocation;
class TESTopicInfo;
class BGSAnimationSequencer;
class TESPackage;
class BGSScene;
class DialogueResponse;
class BGSDialogueBranch;
class TESObjectWEAP;

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned context) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = context;
  }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
template <class T> inline T *AllocateObject(size_t alignment) {
  return static_cast<T *>(MemoryManager::Instance().Allocate(
      sizeof(T), static_cast<unsigned>(alignment), alignment != 0));
}
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long uiRefCount;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *pInstanceData;
  BGSObjectInstance &operator=(const BGSObjectInstance &) throw();
  ~BGSObjectInstance() {
    TBO_InstanceData *instance = pInstanceData;
    if (instance && !_InterlockedDecrement(&instance->uiRefCount))
      delete instance;
  }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};
struct BGSProjectileData {
  unsigned iFlags;
  char projectileProperties[0x24];
  BGSExplosion *pExplosionType;
};
class BGSProjectile : public TESForm {
public:
  char modelAndComponents[0xc0 - 0x20];
  BGSProjectileData Data;
};
class BSHandleRefObject : public NiRefObject {};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void Predestroy();
  virtual void PreModelLoaderQueueing();
  virtual BGSLocation *GetEditorLocation() const;
  virtual bool GetEditorLocation(NiPoint3 &a_originalLocation,
                                 NiPoint3 &a_originalAngle,
                                 TESForm *&a_locationFormOut,
                                 TESForm *a_locationForm);
  virtual bool IsTalking() const;
  virtual void ForceEditorLocation(BGSLocation *a_location);
  virtual void Update3DPosition(bool a_warp);
  virtual void UpdateSoundCallBack(bool a_endSceneAction);
  virtual bool SetDialoguewithPlayer(bool a_flag, bool a_forceGreet,
                                     TESTopicInfo *a_topicInfo);
  virtual void AddDynamicIdleCRC(unsigned a_crc);
  virtual void GetPreviousDynamicIdleCRCS(unsigned *a_crcs,
                                          unsigned a_requestSize) const;
  virtual bool GetFullLODRef() const;
  virtual void SetFullLODRef(bool a_val);
  virtual BGSAnimationSequencer *GetSequencer() const;
  virtual bool QCanUpdateSync() const;
  virtual bool GetAllowPromoteToPersistent() const;
  virtual bool DoesFloat() const;
  virtual TESPackage *CheckForCurrentAliasPackage();
  virtual BGSScene *GetCurrentScene() const;
  virtual void SetCurrentScene(BGSScene *a_scene);
  virtual bool UpdateInDialogue(DialogueResponse *a_response, bool);
  virtual BGSDialogueBranch *GetExclusiveBranch() const;
  virtual void SetExclusiveBranch(BGSDialogueBranch *a_exclusiveBranch);
  virtual void StopCurrentDialogue(bool a_force);
  virtual void FadeCurrentDialogue();
  virtual void PauseCurrentDialogue();
  virtual void ResumeCurrentDialogue();
  virtual void SetActorCause(ActorCause *) throw();
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
  char rotation[0x10];
  NiPoint3 location;
  void SetLocationOnReference(const NiPoint3 &) throw();
};
class Actor : public TESObjectREFR {};
class ActorCause {
public:
  ActorCause(Actor *) throw();
  char causeData[0x18];
};
class TESObjectCELL {
public:
  void AddReference(TESObjectREFR *, bool) throw();
};
struct ObjectRefHandle {
  unsigned value;
  ObjectRefHandle(const ObjectRefHandle &other) : value(other.value) {}
};
extern ObjectRefHandle FUN_14000a8a0(TESObjectREFR *) throw();
extern ObjectRefHandle DAT_1438cce04;
extern NiPoint3 DAT_145c08da0;
extern float DAT_143727980;
class ProjectileLaunchData {
public:
  ProjectileLaunchData() throw();
  NiPoint3 origin, contactNormal;
  BGSProjectile *projectileBase;
  TESObjectREFR *shooter;
  class CombatController *shooterCombatController;
  BGSObjectInstanceT<TESObjectWEAP> fromWeapon;
  class TESAmmo *fromAmmo;
  unsigned equipIndex;
  float zAngle, xAngle, yAngle;
  TESObjectREFR *homingTarget;
  TESObjectCELL *parentCell;
  class MagicItem *spell;
  int castingSource;
  class AlchemyItem *poison;
  int area;
  float power, scale, coneOfFireRadiusMult;
  int targetLimb;
  bool alwaysHit, noDamageOutsideCombat, autoAim, useOrigin,
      deferInitialization, tracer, forceConeOfFire, intentionalMiss, allow3D,
      penetrates, ignoreNearCollisions;
};

class Projectile : public TESObjectREFR {
public:
  char projectileState[0x1ac - 0xe0];
  ObjectRefHandle hDesiredTarget;
  char sound[0x10];
  BGSExplosion *pExplosion;
  char ballistics[0x230 - 0x1c8];
  float fExplosionTimer;
  char impactState[0x260 - 0x234];
  unsigned __int64 uiFlags;
  void Initialize() throw();
  static Projectile *
  SpawnProjectileInInventory(BGSProjectile *, TESObjectREFR *, TESObjectREFR *,
                             const BGSObjectInstanceT<TESObjectWEAP> &);
};
class GrenadeProjectile : public Projectile {
public:
  char grenadeState[0x280 - 0x268];
  GrenadeProjectile(const ProjectileLaunchData &) throw();
};

// src: PC_PDB_2019 0x140fcab40
Projectile *Projectile::SpawnProjectileInInventory(
    BGSProjectile *apProjectileBase, TESObjectREFR *apShooter,
    TESObjectREFR *apTarget,
    const BGSObjectInstanceT<TESObjectWEAP> &arFromWeapon) {
  MemoryContext context(0x6a);
  Projectile *projectile = 0;
  if (apProjectileBase &&
      (apProjectileBase->Data.iFlags & 0x7f0000) == 0x20000) {
    {
      ProjectileLaunchData data;
      data.projectileBase = apProjectileBase;
      data.shooter = apShooter;
      data.fromWeapon = arFromWeapon;
      data.origin.x = DAT_145c08da0.x;
      data.origin.y = DAT_145c08da0.y;
      data.origin.z = DAT_145c08da0.z;
      data.zAngle = data.xAngle = 0.0f;
      void *memory = AllocateObject<GrenadeProjectile>(16);
      projectile = memory ? ::new (memory) GrenadeProjectile(data) : 0;
    }
    if (projectile) {
      if (apShooter) {
        Actor *actor =
            apShooter->cFormType == 0x41 ? static_cast<Actor *>(apShooter) : 0;
        if (actor) {
          void *memory = AllocateObject<ActorCause>(0);
          projectile->SetActorCause(memory ? ::new (memory) ActorCause(actor)
                                           : 0);
        }
      }
      projectile->uiFlags |= 0x8502;
      if (apTarget && !(apTarget->m_uiRefCount & 0x3ff))
        projectile->hDesiredTarget = DAT_1438cce04;
      else {
        ObjectRefHandle target = FUN_14000a8a0(apTarget);
        projectile->hDesiredTarget = target;
      }
      projectile->Initialize();
      projectile->pExplosion = apProjectileBase->Data.pExplosionType;
      apTarget->parentCell->AddReference(projectile, false);
      projectile->SetLocationOnReference(apTarget->location);
      projectile->fExplosionTimer = DAT_143727980;
    }
  }
  return projectile;
}
}   // namespace f4m_140fcab40
