// src/f4staging/f4blk_140650000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14065f010
namespace f4m_14065f010 {
void FUN_14065f030(void* a, void* b, void* c, float d, float e);

// Reasoned: FUN_14065f030 without the third argument.
void FUN_14065f010(void* a, void* b, float d, float e)
{
    FUN_14065f030(a, b, NULL, d, e);
}
}   // namespace f4m_14065f010

// @f4 0x14065f030
namespace f4m_14065f030 {
class TESAmmo;
class ActorValueInfo {
public:
  char definition[0x170];
  int eAVType;
};
class ActorValue {
public:
  char attributes[0x150];
  ActorValueInfo *pMELEE_DAMAGE;
  char damageValues[0xf0];
  ActorValueInfo *pSTRENGTH;
  char specialValues[0x10];
  ActorValueInfo *pUNARMED_DAMAGE;
};
class ActorValueOwner;
struct ActorValueOps {
  void (*destroy)(ActorValueOwner *);
  float (*getValue)(const ActorValueOwner *, const ActorValueInfo &);
  void (*otherValueOperations[8])();
  bool (*isPlayer)(const ActorValueOwner *);
};
class ActorValueOwner {
public:
  ActorValueOps *ops;
  float get(const ActorValueInfo *value) const {
    return ops->getValue(this, *value);
  }
};
class TESForm {
public:
  char formData[0x1a];
  unsigned char formType;
  const ActorValueOwner *valueOwner() const {
    if (formType == 45)
      return reinterpret_cast<const ActorValueOwner *>(
          reinterpret_cast<const char *>(this) + 0x130);
    return reinterpret_cast<const ActorValueOwner *>(
        reinterpret_cast<const char *>(this) + 0x58);
  }
};
class TESObjectWEAP {
public:
  struct InstanceData {
    char attackData[0x120];
    ActorValueInfo *pSkill;
    char weaponProperties[0xf];
    signed char eType;
  };
};
extern float FUN_1406650e0(float);
extern float FUN_14065ef90(const ActorValueOwner *, float);
extern float FUN_14034d070(const TESObjectWEAP::InstanceData &,
                           const TESAmmo *);
extern ActorValue &FUN_14006b1f0();
extern float FUN_1406a1f70(const ActorValueOwner *, const ActorValueInfo &);
extern float DAT_143728460, DAT_143728550, DAT_143728538;
class CombatFormulas {
public:
  static float CalcWeaponDamage(const TESForm *,
                                const TESObjectWEAP::InstanceData *,
                                const TESAmmo *, float, float);
};
// src: PC_PDB_2019 0x14065f030
float CombatFormulas::CalcWeaponDamage(
    const TESForm *apActorForm, const TESObjectWEAP::InstanceData *apWeapon,
    const TESAmmo *apAmmo, float afCondition, float afDamageMultiplier) {
  const ActorValueInfo *skill = apWeapon ? apWeapon->pSkill : 0;
  const ActorValueOwner *actor = apActorForm ? apActorForm->valueOwner() : 0;
  float bonus = 0, meleeMult = 1, conditionBonus = 0;
  if (apWeapon) {
    switch (apWeapon->eType) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
      conditionBonus = FUN_1406650e0(afCondition);
      if (actor)
        meleeMult += actor->get(FUN_14006b1f0().pMELEE_DAMAGE);
      break;
    case -1:
    case 0:
      if (actor)
        bonus = actor->get(FUN_14006b1f0().pUNARMED_DAMAGE);
      conditionBonus = FUN_1406650e0(afCondition);
      break;
    case 7:
      conditionBonus = FUN_1406650e0(afCondition);
      break;
    case 9:
      if (actor && !apAmmo)
        meleeMult += actor->get(FUN_14006b1f0().pMELEE_DAMAGE);
      break;
    }
  } else if (actor && !apAmmo) {
    bonus = actor->get(FUN_14006b1f0().pUNARMED_DAMAGE);
  }
  float skillValue = actor && skill && skill->eAVType == 2
                         ? FUN_1406a1f70(actor, *skill)
                         : 100.0f;
  float skillMult = actor && skill && skill->eAVType == 2
                        ? FUN_14065ef90(actor, skillValue)
                        : 1.0f;
  float multiplier = skillMult * afDamageMultiplier * meleeMult;
  float damage = 0;
  if (apWeapon) {
    float baseMultiplier = DAT_143728460;
    damage = FUN_14034d070(*apWeapon, apAmmo) * baseMultiplier;
  }
  if (actor && actor->ops->isPlayer(actor) && apWeapon &&
      apWeapon->eType == 0) {
    float strengthMult = DAT_143728550;
    const ActorValueInfo *value = FUN_14006b1f0().pSTRENGTH;
    float strengthBase = DAT_143728538;
    damage *= actor->get(value) * strengthMult + strengthBase;
  }
  return (damage + conditionBonus + bonus) * multiplier;
}
}   // namespace f4m_14065f030

// @f4 0x14065f2f0
namespace f4m_14065f2f0 {
extern "C" float FUN_140fbf4e0(void* self, void* arg);
extern "C" float FUN_14065f340(void* self, void* arg);

extern "C" float FUN_14065f2f0(void* self, void* arg, void* arg2)
{
    float scale = FUN_140fbf4e0(self, arg);
    float value = FUN_14065f340(self, arg2);
    return value * scale;
}
}   // namespace f4m_14065f2f0

// @f4 0x14065f6d0
namespace f4m_14065f6d0 {
struct BGSAimModel {
  unsigned char form[0x20];
  float minCone, maxCone;
  float coneIncreasePerShot, coneDecreasePerSecond;
  unsigned coneDecreaseDelay;
  float sneakMultiplier, recoilSpring, recoilSights;
  float maxRecoil, minRecoil, hipMultiplier;
  unsigned shotsForRunaway;
  float recoilArc, recoilRotation, ironSightsMultiplier, stability;
};

struct WeaponData {
  unsigned char handling[0x88];
  BGSAimModel *aimModel;
  unsigned char properties[0xa6];
  unsigned char accuracyBonus;
  signed char type;
};
struct TESObjectWEAP {
  unsigned char form[0x198];
  WeaponData data;
};
struct WeaponInstance {
  TESObjectWEAP *weapon;
  WeaponData *instance;
  BGSAimModel *aimModel() const {
    return instance ? instance->aimModel : weapon->data.aimModel;
  }
  unsigned char bonus() const {
    return instance ? instance->accuracyBonus : weapon->data.accuracyBonus;
  }
};
struct Actor;
extern void FUN_140560d00(unsigned, Actor *, const WeaponInstance *, float &);
extern float FUN_14034d0b0(TESObjectWEAP *, WeaponData *);
extern float FUN_14034c8d0(TESObjectWEAP *, WeaponData *);
extern float DAT_1437293d8, DAT_1437293f0, DAT_143729408, DAT_143729420;
extern float DAT_143729438, DAT_143729450, DAT_143729468, DAT_143729480,
    DAT_143729498;
extern float DAT_143726c78;
inline float normalizedAccuracy(float value, float minimum, float maximum) {
  float fraction = (value - minimum) / (maximum - minimum);
  if (fraction > 0.0f) {
    if (fraction >= 1.0f)
      return 1.0f;
  } else {
    fraction = 0.0f;
  }
  return fraction;
}

// src: weapon accuracy game settings and the public aim model layout
float ComputeWeaponAccuracy(const WeaponInstance *weapon, Actor *actor) {
  float score = 0.0f;
  BGSAimModel *aim = weapon->aimModel();
  if (aim) {
    float modifier = 1.0f;
    if (actor)
      FUN_140560d00(0x86, actor, weapon, modifier);
    float cone =
        (aim->minCone + aim->maxCone) * aim->ironSightsMultiplier * modifier;
    float coneScore =
        1.0f - normalizedAccuracy(cone, DAT_1437293d8, DAT_1437293f0);
    float recoilMultiplier = FUN_14034d0b0(weapon->weapon, weapon->instance);
    float shots = float(aim->shotsForRunaway);
    float recoil = (aim->maxRecoil + aim->minRecoil) * recoilMultiplier /
                   (shots > 0.0f ? shots : 1.0f);
    float recoilScore =
        1.0f - normalizedAccuracy(recoil, DAT_143729408, DAT_143729420);
    float viewScore =
        normalizedAccuracy(FUN_14034c8d0(weapon->weapon, weapon->instance),
                           DAT_143729438, DAT_143729450);
    score = DAT_143729468 * coneScore + DAT_143729480 * recoilScore +
            DAT_143729498 * viewScore;
    score += weapon->bonus() * 0.01f;
  } else {
    int type = weapon->weapon->data.type;
    if (static_cast<unsigned>(type + 1) <= 7)
      score = DAT_143726c78;
  }
  return score;
}
}   // namespace f4m_14065f6d0

// @f4 0x14065f920
namespace f4m_14065f920 {
// Per-weapon noise data: multipliers at +0x2C, +0x34 and +0x3C.
struct N_F920Data {
    char unk00[0x2C];        // 00
    float moving;            // 2C
    char unk30[0x04];        // 30
    float sneaking;          // 34
    char unk38[0x04];        // 38
    float still;             // 3C
};

// The weapon as this code reads it: slot 104 (vtable offset 0x340) gives its noise data, +0x1B8 its mods.
class N_F920Weapon {
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual N_F920Data* GetNoiseData();  // 104

    char unk008[0x1B0];      // 008
    void* mods;              // 1B8
};

// The base object a type-0x41 item gives through slot 51 (its weapon at +0xE0).
struct N_F920Base {
    char unk000[0xE0];       // 000
    N_F920Weapon* weapon;    // 0E0
};

// The item: its type at +0x1A; slot 51 (vtable offset 0x198) gives its base.
class N_F920Item {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual N_F920Base* GetBase();  // 51

    char unk08[0x12];        // 08
    uint8_t formType;        // 1A
};

// The actor making the noise: flags at +0x2A8 (bit 6: silent, bit 13: loud) and its stance at +0x2CF.
struct N_F920Actor {
    char unk000[0x2A8];      // 000
    uint32_t flags;          // 2A8
    char unk2AC[0x23];       // 2AC
    int8_t stance;           // 2CF
};

// What the noise is computed for.
struct N_F920Context {
    N_F920Actor* actor;      // 00
};

extern float DAT_143728598;  // the silenced multiplier
extern float DAT_143728d90;  // the loud bonus

float FUN_140fbf4e0(N_F920Item* item);                           // the item's base noise
float FUN_14065f340(N_F920Item* item, N_F920Context* context);   // the context's noise factor
N_F920Data* FUN_140dfcb30(N_F920Item* item);                     // a type-0x41 item's noise data
bool FUN_140603fd0(void* mods);                                  // whether the mods silence the weapon

inline bool N_F920Bit(uint32_t flags, int bit)
{
    return (flags >> bit) & 1;
}

// src: reasoned name (the noise an item makes; the real name is not known yet).
// 0 for a silent actor; otherwise the item's noise times the context factor, silenced by the weapon's mods unless the
// actor has a stance, scaled by the noise data for the stance and raised for a loud actor.
float FUN_14065f920(N_F920Item* item, void* unused1, N_F920Context* context, void* unused2, N_F920Data* data)
{
    if (context->actor && N_F920Bit(context->actor->flags, 6)) {
        return 0.0f;
    }
    const float base = FUN_140fbf4e0(item);
    float noise = FUN_14065f340(item, context) * base;
    N_F920Weapon* weapon;
    if (item->formType == 0x2D) {
        weapon = reinterpret_cast<N_F920Weapon*>(item);
    } else if (item->formType == 0x41) {
        weapon = item->GetBase()->weapon;
    } else {
        weapon = NULL;
    }
    if (!data) {
        if (item->formType == 0x41) {
            data = FUN_140dfcb30(item);
        } else if (weapon) {
            data = weapon->GetNoiseData();
        } else {
            goto done;
        }
    }
    if (weapon && !(context->actor && context->actor->stance) && weapon->mods && FUN_140603fd0(weapon->mods)) {
        noise *= DAT_143728598;
    }
    if (data) {
        const int32_t stance = context->actor ? context->actor->stance : 0;
        if (stance) {
            if (static_cast<uint32_t>(stance - 7) <= 3) {
                noise *= data->sneaking;
            } else {
                noise *= data->moving;
            }
        } else {
            noise *= data->still;
        }
    }
done:
    if (context->actor && N_F920Bit(context->actor->flags, 13)) {
        noise += DAT_143728d90;
    }
    return noise;
}
}   // namespace f4m_14065f920

// @f4 0x14065fef0
namespace f4m_14065fef0 {
struct Object_14065fef0;

struct Object_14065fef0
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual unsigned char unk50();
};

extern float DAT_1437299c0;
extern float DAT_1437299d8;
extern float DAT_1437299f0;
extern float DAT_143729a08;

float FUN_14065fef0(Object_14065fef0* apArg1, float apArg2)
{
    if (apArg1 != 0)
    {
        if (apArg1->unk50() != 0)
        {
            return ((DAT_1437299f0 - DAT_143729a08) * (apArg2 * 0.01f)) + DAT_143729a08;
        }
    }
    return ((DAT_1437299c0 - DAT_1437299d8) * (apArg2 * 0.01f)) + DAT_1437299d8;
}
}   // namespace f4m_14065fef0

// @f4 0x14065ff70
namespace f4m_14065ff70 {
extern float DAT_1437299c0;
extern float DAT_1437299d8;
extern float DAT_142c4b198;
extern float DAT_143729a50;
extern float DAT_143729a68;
extern float DAT_143729a98;
extern float DAT_143729a80;
extern float DAT_143729ab0;

float FUN_14065ff70(float scale, float factor, float bonus, bool firstFlag, bool secondFlag, bool finalFlag)
{
    float value = (DAT_1437299c0 - DAT_1437299d8) * factor * DAT_142c4b198 + DAT_1437299d8;

    if (!secondFlag && !firstFlag) {
        value = (value + bonus) * scale * DAT_143729a50 + DAT_143729a68;
    }
    else {
        value = value * scale * DAT_143729a98 + DAT_143729a80;
    }

    if (finalFlag)
        value = value * DAT_143729ab0;

    return value;
}
}   // namespace f4m_14065ff70

// @f4 0x14065fff0
namespace f4m_14065fff0 {
extern "C" float DAT_1437286b8;

float FUN_14065fff0(float scalar)
{
    float factor = DAT_1437286b8;
    return scalar * factor;
}
}   // namespace f4m_14065fff0
