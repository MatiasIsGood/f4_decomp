#include "f4_common.h"
#include "Actor.h"
#include "ActorValue.h"
#include "AIProcess.h"
#include "NiPointer.h"
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "BSIntrusiveRefCounted.h"

class ActorValueInfo {
public:
  char infoData[0x170];
  int eAVType;
};
class TESBoundObject;
class MagicItem;
class BGSEquipSlot;
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
  virtual ~TBO_InstanceData();
};
class BGSObjectInstance {
public:
  TESBoundObject *object;
  TBO_InstanceData *data;
  ~BGSObjectInstance() {
    TBO_InstanceData *instance = data;
    if (instance && !instance->DecRef())
      delete instance;
  }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle &handle, NiPointer<Actor> &out) {
  if (handle.iBits) {
    unsigned index = handle.iBits & 0x1fffff;
    unsigned age = handle.iBits & 0x3e00000;
    HandleEntry &entry = DAT_1438cd030[index];
    out = static_cast<Actor *>(entry.object);
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (out->BSHandleRefObject::GetRefCount() >> 11) != index)
      out = 0;
  } else
    out = 0;
  return out != 0;
}
// IsDead dispatches through the primary table at slot 192.
struct ActorMethods {
  void *referenceSlots[192];
  bool (*IsDead)(const Actor *, bool);
};
// The call passes the process first, then the return buffer, then the slot.
extern BGSObjectInstance *FUN_140e2bf70(const AIProcess *, BGSObjectInstance *, const BGSEquipSlot *);
class MagicItem {
public:
  struct Methods {
    void *formMethods[103];
    int (*GetSpellType)(const MagicItem *);
    void *setCastingType;
    int (*GetCastingType)(const MagicItem *);
    void *magicMethods[11];
    bool (*IsPoison)(const MagicItem *);
  } *methods;
};
class EffectItem;
class EffectSetting {
public:
  char effectData[0x70];
  unsigned flags;
  bool Recovers() const { return ((flags >> 1) & 1) != 0; }
};
class ActiveEffect {
public:
  virtual ~ActiveEffect();
  char effectState[0x30];
  ActorHandle hCaster;
  char targetState[0x0c];
  MagicItem *pSpell;
  EffectItem *pEffect;
  void *target;
  TESBoundObject *pSource;
  char castingData[0x28];
  int eCastingSource;
};
class ValueModifierEffect : public ActiveEffect {
protected:
  virtual void ModifyActorValue(Actor *, float, const ActorValueInfo *);
  const ActorValueInfo *pWhichActorValue;
  float fLastAVDelta;
};
extern Actor *DAT_1459d6fd0;
extern unsigned DAT_1438cce04;
extern EffectSetting *FUN_140c4eb80(const ActiveEffect *);
extern const ActorValueInfo *FUN_14006fad0(const EffectSetting *);
// The radiation call takes a reference to the single actor pointer stored here.
extern void FUN_140438520(const NiPointer<TESObjectREFR> &, bool);
extern bool FUN_14006d2f0(EffectItem *);
extern bool FUN_140d79eb0(Actor *, float, Actor *);
// Casting source and modifier travel in 32-bit integer argument registers.
extern const BGSEquipSlot *FUN_140e11710(const Actor *, int);
extern void FUN_140e15990(Actor *, Actor *, TESBoundObject *, MagicItem *,
                          int);
extern bool FUN_140ea3ba0();
extern void FUN_140df7140(Actor *, int, const ActorValueInfo &, float,
                          Actor *);

// src: PC_PDB_2019 0x140c8b180
void ValueModifierEffect::ModifyActorValue(
    Actor *apActor, float afModifier,
    const ActorValueInfo *apOverrideActorValue) {
  if (!apActor)
    return;
  if (!apOverrideActorValue)
    apOverrideActorValue = pWhichActorValue;
  bool track = pWhichActorValue == apOverrideActorValue;
  float before =
      track ? apActor->GetActorValue(*apOverrideActorValue) : 0.0f;
  bool player = apActor == DAT_1459d6fd0;
  bool radiation =
      ActorValue::QInstance().pRADS == apOverrideActorValue && afModifier > 0;
  int type = pSpell ? pSpell->methods->GetSpellType(pSpell) : 14;
  if (radiation) {
    NiPointer<TESObjectREFR> actor(apActor);
    const ActorValueInfo *ingestion = ActorValue::QInstance().pRAD_INGESTION_RESISTANCE;
    const EffectSetting *setting = FUN_140c4eb80(this);
    bool ingested = FUN_14006fad0(setting) == ingestion;
    FUN_140438520(actor, ingested);
  }
  if (player && FUN_140c4eb80(this)->Recovers() &&
      (type == 4 ||
       (type == 6 && pSpell->methods->GetCastingType(pSpell) == 0) ||
       (type == 7 && !pSpell->methods->IsPoison(pSpell) &&
        (ActorValue::QInstance().pHEALTH == apOverrideActorValue ||
         apOverrideActorValue->eAVType == 1)))) {
    if (ActorValue::QInstance().pHEALTH == apOverrideActorValue && afModifier < 0) {
      float after = before + afModifier;
      if (after <= 0) {
        const ActorValueInfo &health = *ActorValue::QInstance().pHEALTH;
        apActor->RestoreActorValue(health, 1.0f - after);
      }
    }
    apActor->ModActorValue(static_cast<ACTOR_VALUE_MODIFIER>(0), *apOverrideActorValue, afModifier);
  } else {
    NiPointer<Actor> spcasterActor;
    ActorHandle caster = hCaster;
    FUN_140023870(caster, spcasterActor);
    if (!FUN_14006d2f0(pEffect))
      spcasterActor = 0;
    if (FUN_140c4eb80(this)->Recovers()) {
      FUN_140df7140(apActor, 1, *apOverrideActorValue, afModifier,
                    spcasterActor);
    } else if (ActorValue::QInstance().pHEALTH == apOverrideActorValue &&
               afModifier < 0) {
      bool alive =
          !(*reinterpret_cast<ActorMethods **>(apActor))->IsDead(apActor, false) && apActor->hMyKiller.iBits == DAT_1438cce04;
      bool killed = FUN_140d79eb0(apActor, -afModifier, spcasterActor) ||
                    apActor->hMyKiller.iBits != DAT_1438cce04;
      if (pSource && alive && killed && spcasterActor &&
          spcasterActor->pCurrentProcess) {
        TESBoundObject *used;
        {
          BGSObjectInstance equipped;
          used = FUN_140e2bf70(spcasterActor->pCurrentProcess, &equipped,
              FUN_140e11710(spcasterActor, eCastingSource))->object;
        }
        if (used == pSource)
          FUN_140e15990(spcasterActor, apActor, pSource, pSpell,
                        eCastingSource);
      }
    } else if (apActor != DAT_1459d6fd0 || !FUN_140ea3ba0()) {
      FUN_140df7140(apActor, 2, *apOverrideActorValue, afModifier,
                    spcasterActor);
    }
  }
  if (track)
    fLastAVDelta =
        apActor->GetActorValue(*apOverrideActorValue) - before;
}
