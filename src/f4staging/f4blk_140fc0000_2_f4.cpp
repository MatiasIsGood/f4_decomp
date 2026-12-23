// src/f4staging/f4blk_140fc0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140fc2110
namespace f4m_140fc2110 {
class ActorValueInfo;
class BGSDamageType;
class SpellItem;
class TBO_InstanceData {
public:
  struct Methods {
    void (*destroy)(TBO_InstanceData *, unsigned);
  } *methods;
  long refs;
  void release() {
    if (!_InterlockedDecrement(&refs))
      methods->destroy(this, 1);
  }
};
class TESForm {
public:
  virtual ~TESForm();
  char formData[0x12];
  unsigned char formType;
};
class ActorValue {
public:
  char actorValues[0xa8];
  ActorValueInfo *damageResist;
};
class BGSDamageType : public TESForm {
public:
  ActorValueInfo *pResistance;
  SpellItem *pSpell;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
  ~BGSObjectInstance() {
    if (spInstanceData)
      spInstanceData->release();
  }
};
struct ActorValueOwner {
  struct Methods {
    void *other;
    float (*GetActorValue)(ActorValueOwner *, const ActorValueInfo &);
  } *methods;
};
class MagicCaster {
public:
  virtual void Reserved0();
  virtual void Reserved1();
  virtual bool CastSpellImmediate(SpellItem *, bool, TESForm *, float, bool,
                                  float, class Actor *);
};
class Actor : public TESForm {
public:
  struct Methods {
    void *other[124];
    MagicCaster *(*GetMagicCaster)(Actor *, unsigned);
  };
  char actorData[0x38];
  ActorValueOwner avOwner;
  MagicCaster *GetMagicCaster(unsigned source) {
    return (*reinterpret_cast<Methods **>(this))->GetMagicCaster(this, source);
  }
};
class HitData {
public:
  char head[0x58];
  char Weapon[0x10];
  char pad[0x20];
  void *pDamageTypesA;
  float fHealthDamage;
  float fTotalDamage;
  float fPhysicalDamage;
  float fTargetedLimbDamage;
  float fPercentBlocked;
  float fResistedPhysicalDamage;
  float fResistedTypedDamage;
  char pad2[0x18];
  unsigned uiFlags;
  bool TestFlag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
};
extern bool FUN_140e13fa0(Actor *self, const BGSDamageType &arDamageType);
extern float FUN_14065fbe0(const ActorValueInfo &arResistance, float afDamage,
                           float afResistancePoints);
extern void *FUN_1400030d0(unsigned __int64 aSize);
extern void FUN_140155140(void *&arpPairs, const TESForm *apForm, float afValue);
extern bool FUN_140560d00(int arg0, Actor *arg1, ...);
extern ActorValue &FUN_14006b1f0();
extern void FUN_141b10fd0(void *);
extern void FUN_141b10d00(void *);
extern const float DAT_142c48d60;

struct lambda_86cde3556b99907f66e79f12c3ac3a61 {
  Actor *&apTarget;
  const float &fMult;
  HitData *pHitData;
  Actor *&apAggressor;
  int operator()(TESForm *apForm, unsigned auiValue) const;
};

// src: PC_PDB_2019 0x140fc2110
int lambda_86cde3556b99907f66e79f12c3ac3a61::operator()(TESForm *apForm,
                                                         unsigned auiValue) const {
  if (apForm && auiValue && apForm->formType == 0xc) {
    BGSDamageType *damageType = static_cast<BGSDamageType *>(apForm);
    if (!apTarget || !FUN_140e13fa0(apTarget, *damageType)) {
      float one = DAT_142c48d60;
      float damage = static_cast<float>(auiValue) * fMult;
      float ftypedDamage = damage;
      ActorValueInfo *resist = damageType->pResistance;
      if (resist) {
        float percent =
            apTarget ? FUN_14065fbe0(*resist, ftypedDamage,
                                     apTarget->avOwner.methods->GetActorValue(
                                         &apTarget->avOwner, *resist))
                     : one;
        ftypedDamage *= percent;
        pHitData->fResistedTypedDamage += damage - ftypedDamage;
        if (damage > 0.0f) {
          if (!pHitData->pDamageTypesA) {
            void *block = FUN_1400030d0(0x18);
            void *array;
            if (block) {
              FUN_141b10fd0(block);
              FUN_141b10d00(static_cast<char *>(block) + 0x10);
              array = block;
            } else {
              array = 0;
            }
            pHitData->pDamageTypesA = array;
          }
          FUN_140155140(pHitData->pDamageTypesA, apForm, damage);
        }
      }
      BGSObjectInstance targetInstance(apTarget, 0);
      BGSObjectInstance aggressorInstance(apAggressor, 0);
      BGSObjectInstance damageTypeInstance(apForm, 0);
      if (apAggressor)
        FUN_140560d00(0x5d, apAggressor, pHitData->Weapon, &damageTypeInstance,
                      &targetInstance, &ftypedDamage);
      FUN_140560d00(0x5e, apTarget, &aggressorInstance, pHitData->Weapon,
                    &damageTypeInstance, &ftypedDamage);
      if (pHitData->TestFlag(19))
        FUN_140560d00(0x2d, apTarget, &aggressorInstance, pHitData->Weapon,
                      &ftypedDamage);
      if (ftypedDamage > 0.0f) {
        pHitData->fHealthDamage += ftypedDamage;
        if (resist == FUN_14006b1f0().damageResist)
          pHitData->fPhysicalDamage += ftypedDamage;
        if (damageType->pSpell && !pHitData->TestFlag(13) &&
            !pHitData->TestFlag(14)) {
          MagicCaster *mc = apAggressor ? apAggressor->GetMagicCaster(3) : apTarget->GetMagicCaster(3);
          mc->CastSpellImmediate(
              damageType->pSpell, false, apTarget, one, false, 0.0f, 0);
        }
      }
    }
  }
  return 1;
}
}   // namespace f4m_140fc2110
