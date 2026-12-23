// src/f4staging/f4blk_140c30000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x140c3beb0
namespace f4m_140c3beb0 {
enum BSEventNotifyControl { kContinue, kStop };

template <class T> class BSTEventSource;
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const T &, BSTEventSource<T> *) = 0;
};
class PipboyValue {
public:
  virtual ~PipboyValue();
  virtual void CleanDirtyToGame();
  virtual void Serialize(void *);
  virtual void SerializeChanges(void *, bool);
  virtual unsigned char GetType();
  virtual void ValueChanged();
  unsigned uiId;
  bool IsDirtyToGame, IsDirtyToCompanion;
  PipboyValue *pParentValue;
};
template <class T> class PipboyPrimitiveValue : public PipboyValue {
public:
  T value;
  void Set(T newValue) {
    if (value != newValue) {
      value = newValue;
      ValueChanged();
    }
  }
};
class PipboyObject : public PipboyValue {
public:
  template <class T> T *GetMember(const BSFixedString &);
  void SetFloat(const BSFixedString &name, float value) {
    GetMember<PipboyPrimitiveValue<float>>(name)->Set(value);
  }
};
class PipboyDataGroup {
public:
  virtual ~PipboyDataGroup();
  char groupState[0x90];
};
extern void FUN_140c05110(PipboyDataGroup *);
extern void FUN_140c05130(PipboyDataGroup *);

class ActorValueInfo {
public:
  char formData[0x170];
  unsigned eAVType;
};
class ActorValue {
public:
  ActorValueInfo *firstValue;
  ActorValueInfo *pACTION_POINTS;
  ActorValueInfo *actionValues[7];
  ActorValueInfo *pATTACK_DAMAGE_MULT;
  ActorValueInfo *combatValues[6];
  ActorValueInfo *pCARRY_WEIGHT;
  ActorValueInfo *equipmentValues[9];
  ActorValueInfo *pEXPERIENCE;
  ActorValueInfo *pHEALTH;
  ActorValueInfo *otherValues[45];
  ActorValueInfo *pSTRENGTH;
};
extern ActorValue &FUN_14006b1f0();
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &) const;
  virtual float GetPermanentActorValue(const ActorValueInfo &) const;
  virtual float GetBaseActorValue(const ActorValueInfo &) const;
  virtual void SetBaseActorValue(const ActorValueInfo &, float);
  virtual void ModBaseActorValue(const ActorValueInfo &, float);
  virtual void ModActorValue(unsigned, const ActorValueInfo &, float);
  virtual float GetModifier(unsigned, const ActorValueInfo &) const;
};
extern const float DAT_142c4b1f0;
class PlayerCharacter {
public:
  char actorData[0x58];
  ActorValueOwner values;
  float GetLevelProgressPct(float) const;
};
extern PlayerCharacter *DAT_145aa4388;
namespace ActorValueEvents {
struct ActorValueChangedEvent {
  ActorValueInfo *pActorValue;
  PlayerCharacter *pActor;
  bool Is(ActorValueInfo *info) const { return pActorValue == info; }
};
} // namespace ActorValueEvents
extern BSFixedString DAT_145a69990, DAT_145a69998, DAT_145a699c0, DAT_145a699c8,
    DAT_145a699d8;
class PipboyPlayerInfoData
    : public PipboyDataGroup,
      public BSTEventSink<ActorValueEvents::ActorValueChangedEvent> {
  char otherEventSinks[0x60];
  PipboyObject &rPlayerInfoObject;
  void UpdateCarryWeightData();
  void FillArmorData();
  void FillWeaponData();

protected:
  virtual BSEventNotifyControl
  ProcessEvent(const ActorValueEvents::ActorValueChangedEvent &,
               BSTEventSource<ActorValueEvents::ActorValueChangedEvent> *);
};
// src: PC_PDB_2019 0x140c3beb0
BSEventNotifyControl PipboyPlayerInfoData::ProcessEvent(
    const ActorValueEvents::ActorValueChangedEvent &arEvent,
    BSTEventSource<ActorValueEvents::ActorValueChangedEvent> *) {
  if (arEvent.pActor == DAT_145aa4388) {
    if (arEvent.pActorValue == FUN_14006b1f0().pHEALTH) {
      FUN_140c05110(this);
      PlayerCharacter *player = DAT_145aa4388;
      const ActorValueInfo &first = *FUN_14006b1f0().pHEALTH;
      rPlayerInfoObject.SetFloat(DAT_145a69990,
                                 player->values.GetActorValue(first));
      ActorValueOwner &owner = DAT_145aa4388->values;
      const ActorValueInfo &value = *FUN_14006b1f0().pHEALTH;
      const ActorValueInfo &second = *FUN_14006b1f0().pHEALTH;
      float current = owner.GetActorValue(second);
      rPlayerInfoObject.SetFloat(DAT_145a69998,
                                 current - owner.GetModifier(2, value));
      FUN_140c05130(this);
    } else if (arEvent.pActorValue == FUN_14006b1f0().pACTION_POINTS) {
      FUN_140c05110(this);
      PlayerCharacter *player = DAT_145aa4388;
      const ActorValueInfo &first = *FUN_14006b1f0().pACTION_POINTS;
      rPlayerInfoObject.SetFloat(DAT_145a699c0,
                                 player->values.GetActorValue(first));
      ActorValueOwner &owner = DAT_145aa4388->values;
      const ActorValueInfo &value = *FUN_14006b1f0().pACTION_POINTS;
      const ActorValueInfo &second = *FUN_14006b1f0().pACTION_POINTS;
      float current = owner.GetActorValue(second);
      rPlayerInfoObject.SetFloat(DAT_145a699c8,
                                 current - owner.GetModifier(2, value));
      FUN_140c05130(this);
    }

    else if (arEvent.pActorValue == FUN_14006b1f0().pEXPERIENCE) {
      FUN_140c05110(this);
      rPlayerInfoObject.SetFloat(
          DAT_145a699d8, DAT_145aa4388->GetLevelProgressPct(DAT_142c4b1f0));
      FUN_140c05130(this);
    } else if (arEvent.pActorValue == FUN_14006b1f0().pCARRY_WEIGHT) {
      UpdateCarryWeightData();
    } else if (arEvent.pActorValue == FUN_14006b1f0().pSTRENGTH ||
               arEvent.Is(FUN_14006b1f0().pATTACK_DAMAGE_MULT)) {
      FillWeaponData();
    } else if (arEvent.pActorValue->eAVType == 4) {
      FillArmorData();
    }
  }
  return kContinue;
}
}   // namespace f4m_140c3beb0
