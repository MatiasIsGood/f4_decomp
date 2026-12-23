// src/f4staging/f4blk_1410a0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1410af8c0
namespace f4m_1410af8c0 {
class TESForm {
public:
  char formHeader[0x1a];
  unsigned char formType;
};
class TESObjectWEAP : public TESForm {
public:
  char weapPad[0x260 - 0x1b];
  float fSpeed;
  char weapPad2[0x2cf - 0x264];
  unsigned char eWeaponType;
};

struct RefCounted {
  virtual ~RefCounted() throw();
  mutable long refs;
};
class TBO_InstanceData : public RefCounted {
public:
  char instPad[0xc8 - 0x10];
  float fSpeed;
};

class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *pInstanceData;
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData) throw();
  BGSObjectInstance(const BGSObjectInstance &arOther) throw();
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *data = pInstanceData;
    if (data && !_InterlockedDecrement(&data->refs))
      delete data;
  }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  BGSObjectInstanceT(const BGSObjectInstance &arOther) throw() : BGSObjectInstance(arOther) {}
  BGSObjectInstanceT(TESForm *apObject, TBO_InstanceData *apInstanceData) throw() : BGSObjectInstance(apObject, apInstanceData) {}
};

class ActorValueInfo;
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &arInfo) const;
};
class Actor {
public:
  char actorPad[0x58];
  ActorValueOwner actorValueOwner;
};
template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance() throw();
};
class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
  char avPad[0x290];
  ActorValueInfo *pProjectileSpeedValue;
};
class BGSProjectile {
public:
  char projPad[0xc0];
  unsigned int uiFlags;
  char projPad2[4];
  float fSpeed;
};
class CombatFormulas {
public:
  static float GetArrowWeaponSpeedMult(float afWeaponSpeed) throw();
};
extern const float DAT_142c48d60;
extern const float DAT_142c48d68;

class CombatUtilities {
public:
  static float CalculateProjectileSpeed(Actor *apActor, BGSProjectile *apProjectile, const BGSObjectInstance &arItem);
};

// src: PC_PDB_2019 0x1410af8c0
float CombatUtilities::CalculateProjectileSpeed(Actor *apActor, BGSProjectile *apProjectile, const BGSObjectInstance &arItem) {
  float fSpeed = apProjectile->fSpeed;
  BGSObjectInstanceT<TESObjectWEAP> weapon(arItem.pObject && arItem.pObject->formType == 0x2b ? BGSObjectInstanceT<TESObjectWEAP>(arItem) : BGSObjectInstanceT<TESObjectWEAP>(0, 0));
  if (weapon.pObject && static_cast<TESObjectWEAP *>(weapon.pObject)->eWeaponType == 7) {
    ActorValueInfo *pInfo = ActorValue::QInstance().pProjectileSpeedValue;
    float fSkill = apActor->actorValueOwner.GetActorValue(*pInfo);
    if (!(fSkill > 0.0f))
      fSkill = DAT_142c48d60;
    float fWeaponSpeed = weapon.pInstanceData ? weapon.pInstanceData->fSpeed : static_cast<TESObjectWEAP *>(weapon.pObject)->fSpeed;
    fSpeed *= CombatFormulas::GetArrowWeaponSpeedMult(fWeaponSpeed * fSkill);
  }
  if ((apProjectile->uiFlags & 0x7f0000) == 0x40000 || (apProjectile->uiFlags & 0x7f0000) == 0x80000)
    fSpeed = DAT_142c48d68;
  return fSpeed;
}
}   // namespace f4m_1410af8c0
