// src/f4staging/f4blk_140df0000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140df90e0
namespace f4m_140df90e0 {
// src: PC_PDB_2019 0x140df90e0
extern float DAT_14372b688; // default damaged regen delay setting value
extern float DAT_14372b6e8;
extern float DAT_14372b6a0;
extern float DAT_14372b6b8;
extern float DAT_14372b6d0;
extern float DAT_14372b700;

class ActorValueInfo
{
public:
    char pad[0x170];
    unsigned int eType;   // +0x170
};

template <class T> struct BSTSingletonImplicit { static T& QInstance(); };

class ActorValue
{
public:
    char pad00[8];
    ActorValueInfo* pAV008;   // +0x08
    char pad10[0x80];
    ActorValueInfo* pAV090;   // +0x90
    char pad98[0x40];
    ActorValueInfo* pAV0d8;   // +0xd8
    char pade0[0xf0];
    ActorValueInfo* pAV1d0;   // +0x1d0
    char pad1d8[0x68];
    ActorValueInfo* pAV240;   // +0x240
};

class ActorValueOwner
{
public:
    virtual void Fn00();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const; // slot 1
};

class Actor
{
public:
    float GetDamagedActorValueRegenDelay(const ActorValueInfo& arInfo) const;
    char pad00[0x58];
    ActorValueOwner kValues;  // +0x58
};

float Actor::GetDamagedActorValueRegenDelay(const ActorValueInfo& arInfo) const
{
    float fDelay = DAT_14372b688;
    if (arInfo.eType == 5)
        return DAT_14372b6e8;
    if (&arInfo == BSTSingletonImplicit<ActorValue>::QInstance().pAV0d8)
    {
        const ActorValueInfo* pHealth = BSTSingletonImplicit<ActorValue>::QInstance().pAV090;
        if (kValues.GetActorValue(*pHealth) == 0.0f)
            return DAT_14372b6a0;
        return 0.0f;
    }
    if (&arInfo == BSTSingletonImplicit<ActorValue>::QInstance().pAV008)
        return DAT_14372b6b8;
    if (&arInfo == BSTSingletonImplicit<ActorValue>::QInstance().pAV240)
        return DAT_14372b6d0;
    if (&arInfo == BSTSingletonImplicit<ActorValue>::QInstance().pAV1d0)
        return DAT_14372b700;
    return fDelay;
}
}   // namespace f4m_140df90e0

// @f4 0x140df9200
namespace f4m_140df9200 {
class ActorValueInfo {
public:
  char definition[0x16c];
  unsigned uFlags;
  bool flag(unsigned bit) const { return ((uFlags >> bit) & 1) != 0; }
};
class ActorValue {
public:
  ActorValueInfo *pABSORB_CHANCE, *pACTION_POINTS;
  char values[0xd8 - 16];
  ActorValueInfo *pHEALTH;
  char limbValues[0x1c8 - 0xe0];
  ActorValueInfo *pRAD_HEALTH_MAX, *pFatigue, *pFATIGUE_AP_MAX;
  char resistance[0x270 - 0x1e0];
  ActorValueInfo *pWARD_POWER;
};
extern ActorValue &FUN_14006b1f0();
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetValue(const ActorValueInfo &) const;
  virtual float GetPermanentValue(const ActorValueInfo &) const;
  virtual void SetBase();
  virtual void Modify();
  virtual void Restore();
  virtual void Set();
  virtual float GetModifier(unsigned, const ActorValueInfo &) const;
};
class Actor;
extern bool FUN_140d71fa0(const Actor *, bool);
class AIProcess;
extern bool FUN_140da75a0(const Actor *);
extern float FUN_140e2a1d0(AIProcess *);
extern void FUN_140d98c60(Actor *, bool);
extern Actor *DAT_1459d6fd0;
extern float DAT_14371c4e8;
class Actor {
public:
  struct Methods {
    void *actorMethods[254];
    bool (*inBleedout)(Actor *);
  };
  char reference[0x58 - 8];
  ActorValueOwner values;
  char aiState[0x300 - 0x60];
  AIProcess *pCurrentProcess;
  char processState[0x43c - 0x308];
  unsigned uiFlags;
  bool hasFlag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }

protected:
  virtual float CheckClampDamageModifier(const ActorValueInfo &, float);
};
// src: PC_PDB_2019 0x140df9200
float Actor::CheckClampDamageModifier(const ActorValueInfo &arInfo,
                                      float afDelta) {
  const float origDelta = afDelta;
  float clamped = afDelta;
  if (origDelta < 0 && arInfo.flag(25)) {
    float current = values.GetModifier(1, arInfo);
    current += values.GetPermanentValue(arInfo);
    float available = values.GetModifier(2, arInfo) + current;
    if (available < -clamped) {
      clamped = -available;
      if (arInfo.flag(20))
        clamped += 1;
    } else if (arInfo.flag(20) && available + origDelta < 1)
      clamped += available + origDelta;
  }
  afDelta = clamped;
  if (FUN_140d71fa0(this, true) && &arInfo == FUN_14006b1f0().pHEALTH &&
      origDelta < 0) {
    ActorValueInfo *hpInfo = FUN_14006b1f0().pHEALTH;
    float hp = values.GetValue(*hpInfo);
    if (hp + origDelta < DAT_14371c4e8) {
      if (hp > DAT_14371c4e8)
        afDelta = -(hp - DAT_14371c4e8);
      else if (!(*reinterpret_cast<Methods *const *>(this))->inBleedout(this) &&
               this != DAT_1459d6fd0 && !FUN_140da75a0(this) && !hasFlag(5) &&
               pCurrentProcess && FUN_140e2a1d0(pCurrentProcess) <= 0) {
        FUN_140d98c60(this, false);
        afDelta = 0;
      } else
        afDelta = -0.001f;
    }
  }
  if (&arInfo == FUN_14006b1f0().pHEALTH && origDelta > 0) {
    ActorValueInfo *hpInfo = FUN_14006b1f0().pHEALTH;
    float hp = values.GetValue(*hpInfo);
    ActorValueInfo *limitInfo = FUN_14006b1f0().pRAD_HEALTH_MAX;
    float limit = values.GetValue(*limitInfo);
    if (hp + afDelta > limit)
      afDelta = limit - hp;
  }
  if (&arInfo == FUN_14006b1f0().pACTION_POINTS && origDelta > 0) {
    ActorValueInfo *apInfo = FUN_14006b1f0().pACTION_POINTS;
    float ap = values.GetValue(*apInfo);
    ActorValueInfo *limitInfo = FUN_14006b1f0().pFATIGUE_AP_MAX;
    float limit = values.GetValue(*limitInfo);
    if (ap + afDelta > limit)
      afDelta = limit - ap;
  }
  return afDelta;
}
}   // namespace f4m_140df9200

// @f4 0x140df9500
namespace f4m_140df9500 {
class AIProcess;

class ActorValueInfo {
public:
    bool IsDamageInverted() const { return (uFlags >> 26) & 1; }

private:
    char precedingFields[0x16c];
    unsigned int uFlags;
};

enum ACTOR_VALUE_MODIFIER { kPermanentModifier, kTemporaryModifier };

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const ActorValueInfo&) const;
    virtual float GetBaseActorValue(const ActorValueInfo&) const;
    virtual void SetBaseActorValue(const ActorValueInfo&, float);
    virtual void ModBaseActorValue(const ActorValueInfo&, float);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER, const ActorValueInfo&, float);
    virtual float GetActorValueModifier(ACTOR_VALUE_MODIFIER, const ActorValueInfo&) const;
};

class TESObjectREFRPrimary {
public:
    virtual ~TESObjectREFRPrimary();

private:
    char precedingFields[0x50];
};

class TESObjectREFR : public TESObjectREFRPrimary, public ActorValueOwner {
    char referenceFields[0xb0];
};

class Actor : public TESObjectREFR {
protected:
    static void CheckActorValueDamaged(Actor*, const ActorValueInfo&, float, float);
    float GetUncachedPermanentActorValue(const ActorValueInfo&) const;

private:
    char precedingProcessFields[0x1f0];
    AIProcess* pCurrentProcess;
};

class PlayerCharacter : public Actor {
public:
    void HandleAttributeDamaged(const ActorValueInfo&, float);
};

extern "C" Actor* DAT_1459d6fd0;
extern "C" PlayerCharacter* DAT_145aa4388;
extern "C" void FUN_140df9770(Actor*, const ActorValueInfo&, bool);

// src: PC_PDB_2019 0x140df9500
void Actor::CheckActorValueDamaged(Actor* actor, const ActorValueInfo& info, float originalValue, float delta)
{
    if (actor) {
        if (actor->pCurrentProcess) {
            const float newValue = originalValue + delta;
            float undamagedValue = actor->GetActorValueModifier(kTemporaryModifier, info);
            undamagedValue += actor->GetUncachedPermanentActorValue(info);
            bool damaged = !(delta >= 0.0f) && !(newValue >= undamagedValue);
            bool restored = delta > 0.0f && !(newValue < undamagedValue);
            if (info.IsDamageInverted()) {
                damaged = delta > 0.0f && newValue > undamagedValue;
                restored = !(delta >= 0.0f) && newValue == undamagedValue;
            }
            if (damaged) {
                FUN_140df9770(actor, info, true);
                if (actor == DAT_1459d6fd0 && undamagedValue > 0.0f) {
                    DAT_145aa4388->HandleAttributeDamaged(info, newValue / undamagedValue);
                }
            } else if (restored) {
                FUN_140df9770(actor, info, false);
            }
        }
    }
}
}   // namespace f4m_140df9500
