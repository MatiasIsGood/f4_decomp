// src/f4staging/f4blk_1410b0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1410b7f70
namespace f4m_1410b7f70 {
class TESForm {
public:
  enum ENUM_FORM_ID { kFormMax = 0x7fffffff };
  char header[0x1a];
  unsigned char cFormType;
  ENUM_FORM_ID GetFormType() const {
    return static_cast<ENUM_FORM_ID>(cFormType);
  }
};
class TESAmmo : public TESForm {};
class Actor : public TESForm {};
class TESObjectREFR;

class BSIntrusiveRefCounted {
public:
  volatile long uiRefCount;
};
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
  virtual ~TBO_InstanceData();
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  T *pointer;
  ~BSTSmartPointer() {
    T *p = pointer;
    if (p && !_InterlockedDecrement(&p->uiRefCount))
      delete p;
  }
  operator T *() const { return pointer; }
};

class TESObjectWEAP : public TESForm {
public:
  class InstanceData : public TBO_InstanceData {
  public:
    char pad10[0x58];
    TESAmmo *pAmmo;
  };
  char pad1b[0xd0 - 0x1b];
  class MagicItem *pFormEnchanting;
  char padd8[0x198 - 0xd8];
  InstanceData weaponData;
  char pad208[0x2cf - 0x208];
  unsigned char eType;
};

class BGSObjectInstance {
public:
  TESForm *pObject;
  BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount>
      spInstanceData;
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData);
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  BGSObjectInstanceT(T *apObject, TBO_InstanceData *apInstanceData)
      : BGSObjectInstance(apObject, apInstanceData) {}
  T *GetObject() const { return static_cast<T *>(pObject); }
};

extern float FUN_14065f2f0(TESForm *apActorForm, TESForm *apTargetForm,
                           const BGSObjectInstanceT<TESObjectWEAP> &arWeapon,
                           const TESAmmo *apAmmo);

struct MagicItemMethods {
  const void *m000[105];
  int (*GetCastingType)(const void *);
  const void *m106[14];
  float (*GetChargeTime)(const void *);
};
class MagicItem : public TESForm {
public:
  int GetCastingType() const {
    return (*reinterpret_cast<const MagicItemMethods *const *>(this))
        ->GetCastingType(this);
  }
  float GetChargeTime() const {
    return (*reinterpret_cast<const MagicItemMethods *const *>(this))
        ->GetChargeTime(this);
  }
};

class TESShout : public TESForm {
public:
  struct Variation {
    void *pWord;
    MagicItem *pSpell;
    float fRecoveryTime;
  };
  char pad1b[0x68 - 0x1b];
  Variation Variations[3];
};
extern int FUN_1405589d0(const TESShout *self);

struct EffectItem;
class MagicItemTraversalFunctor {
public:
  virtual ~MagicItemTraversalFunctor() {}
  virtual int operator()(EffectItem *) = 0;
  union Result {
    float damage;
    void *object;
  } result;
  MagicItemTraversalFunctor() : result() {}
};
class HealthDamageFunctor : public MagicItemTraversalFunctor {
public:
  virtual int operator()(EffectItem *);
  TESObjectREFR *pCaster;
  TESObjectREFR *pTarget;
  HealthDamageFunctor(TESObjectREFR *caster = 0, TESObjectREFR *target = 0)
      : pCaster(caster), pTarget(target) {}
};
extern void FUN_1400793b0(const MagicItem *self,
                          MagicItemTraversalFunctor &arFunctor);

class CombatUtilities {
public:
  static float CalculateItemDPS(Actor *apAttacker,
                                const BGSObjectInstance &arItem,
                                TESForm *apSecondaryItem, Actor *apTarget);
};

// src: PC_PDB_2019 0x1410b7f70
float CombatUtilities::CalculateItemDPS(Actor *apAttacker,
                                        const BGSObjectInstance &arItem,
                                        TESForm *apSecondaryItem,
                                        Actor *apTarget) {
  float fDPS = 0.0f;
  TESForm *pItem = arItem.pObject;
  if (!pItem)
    return FUN_14065f2f0(apAttacker, apTarget,
                         BGSObjectInstanceT<TESObjectWEAP>(0, 0), 0);
  MagicItem *pMagicItem = 0;
  switch (pItem->GetFormType()) {
  case 0x18:
  case 0x19:
  case 0x1a:
    pMagicItem = static_cast<MagicItem *>(pItem);
    break;
  case 0x2b: {
    BGSObjectInstanceT<TESObjectWEAP> weapon(
        static_cast<TESObjectWEAP *>(pItem), arItem.spInstanceData);
    TESObjectWEAP *pWeapon = weapon.GetObject();
    if (!apSecondaryItem && (pWeapon->eType == 7 || pWeapon->eType == 9))
      apSecondaryItem =
          weapon.spInstanceData
              ? static_cast<TESObjectWEAP::InstanceData *>(
                    weapon.spInstanceData.pointer)
                    ->pAmmo
              : pWeapon->weaponData.pAmmo;
    if (pWeapon->eType == 8) {
      pMagicItem = pWeapon->pFormEnchanting;
    } else {
      TESAmmo *pAmmo =
          apSecondaryItem && apSecondaryItem->cFormType == 0x2c
              ? static_cast<TESAmmo *>(apSecondaryItem)
              : 0;
      fDPS = FUN_14065f2f0(apAttacker, apTarget, weapon, pAmmo);
    }
    break;
  }
  case 0x7b: {
    TESShout *pShout = static_cast<TESShout *>(pItem);
    pMagicItem = pShout->Variations[FUN_1405589d0(pShout)].pSpell;
    break;
  }
  }
  if (pMagicItem) {
    HealthDamageFunctor functor(reinterpret_cast<TESObjectREFR *>(apAttacker));
    FUN_1400793b0(pMagicItem, functor);
    if (functor.result.damage > 0.0f) {
      fDPS = functor.result.damage;
      if (pMagicItem->GetCastingType() == 1)
        fDPS /= pMagicItem->GetChargeTime() + 1.0f;
    }
  }
  return fDPS;
}
}   // namespace f4m_1410b7f70
