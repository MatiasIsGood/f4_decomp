// src/f4staging/f4blk_140fc0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x140fc3220
namespace f4m_140fc3220 {
struct ObjectRefHandle {
  unsigned int value;
};
class TESForm {
public:
  virtual ~TESForm();
  char formState[0x12];
  unsigned char cFormType;
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  long refs;
};
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}
class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
};
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
};
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
};
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
  char referenceState[0xb0];

public:
  TESObjectREFR();
};
class ProjectileLaunchData;
class Projectile : public TESObjectREFR {
public:
  char projectileState[0x9c];
  ObjectRefHandle hDesiredTarget;
  char remainingState[0xc0];

public:
  Projectile(const ProjectileLaunchData &);
};

struct __declspec(align(16)) NiMatrix3 {
  float rows[3][4];
  NiMatrix3();
};
struct NiPoint3 {
  float x, y, z;
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
};
extern const NiMatrix3 DAT_143848810;
inline NiMatrix3::NiMatrix3() {
  _mm_store_ps(rows[0], _mm_load_ps(DAT_143848810.rows[0]));
  _mm_store_ps(rows[1], _mm_load_ps(DAT_143848810.rows[1]));
  _mm_store_ps(rows[2], _mm_load_ps(DAT_143848810.rows[2]));
}
extern const NiPoint3 DAT_145c08da0;
class BGSProjectile {
  char formState[0xc0];

public:
  unsigned int flags;
  bool GetFlag(unsigned int bit) const { return (flags >> bit) & 1; }
};
class Actor : public TESObjectREFR {
  char actorState[0x270];

public:
  ObjectRefHandle hCurrentCombatTarget;
};
class ProjectileLaunchData {
public:
  char originAndAngles[24];
  BGSProjectile *pProjectileBase;
  TESObjectREFR *pShooter;
  char sourceState[48];
  TESObjectREFR *pDesiredTarget;
};
struct TargetingSystem {
  char targetingState[0xc68];
  ObjectRefHandle hTarget;
};
extern TESObjectREFR *DAT_1459d6fd0;
extern TargetingSystem *DAT_145aa4388;
extern BGSProjectile *FUN_140fce280(Projectile const *self);
extern bool FUN_140dff2b0(Actor const *self);

template <class T> struct NiPointer {
  T *ptr;
  NiPointer() : ptr(0) {}
};
class bhkNPCollisionObject;
class MissileProjectile : public Projectile {
  NiMatrix3 DismemberedLimbRotation;
  NiPoint3 DismemberedLimbOffset;
  NiPointer<bhkNPCollisionObject> spModelCollision;
  unsigned int eImpactResult;
  bool bWaitingToInitialize3D, bDeferProcessImpale;

public:
  MissileProjectile(const ProjectileLaunchData &);
  virtual ~MissileProjectile();
};

// src: PC_PDB_2019 0x140fc3220
MissileProjectile::MissileProjectile(const ProjectileLaunchData &arLaunchData)
    : Projectile(arLaunchData), DismemberedLimbOffset(DAT_145c08da0),
      spModelCollision(), bWaitingToInitialize3D(false),
      bDeferProcessImpale(false) {
  cFormType = 0x42;
  eImpactResult =
      arLaunchData.pProjectileBase && arLaunchData.pProjectileBase->GetFlag(6)
          ? 2
          : 0;
  if (!arLaunchData.pDesiredTarget && arLaunchData.pShooter &&
      FUN_140fce280(this)->GetFlag(13)) {
    Actor *actor = arLaunchData.pShooter->cFormType == 0x41
                       ? static_cast<Actor *>(arLaunchData.pShooter)
                       : 0;
    ObjectRefHandle target;
    if (arLaunchData.pShooter == DAT_1459d6fd0)
      target = DAT_145aa4388->hTarget;
    else if (actor && FUN_140dff2b0(actor))
      target = actor->hCurrentCombatTarget;
    else
      return;
    hDesiredTarget = target;
  }
}
}   // namespace f4m_140fc3220
