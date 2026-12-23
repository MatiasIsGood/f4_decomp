// src/f4staging/f4blk_140d70000_3_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x140d73770
namespace f4m_140d73770 {
extern void FUN_141b41ca0(BSFixedString *) throw();
extern void FUN_141b41e60(BSFixedString *) throw();
struct ActionEventName : BSFixedString {
  ActionEventName() throw() { FUN_141b41ca0(this); }
  ~ActionEventName() throw() { FUN_141b41e60(this); }
};
class TESIdleForm;
class BGSAction;
class TESObjectREFR;

class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float f;
      unsigned u;
    };
    Data(float value) : f(value) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data) throw();

public:
  virtual ~ActionInput() throw();
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  unsigned ePriority;
  Data ActionData;
};
class ActionOutput {
public:
  ActionEventName AnimEvent, TargetAnimEvent;
  unsigned iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ActionOutput() throw()
      : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() throw() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data) throw()
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  TESActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data) throw()
      : BGSActionData(priority, source, action, target, data) {}
};

class BGSDefaultObjectManager {
public:
  char formData[32];
  BGSAction *objects[394];
};
extern BGSDefaultObjectManager &FUN_14006b2a0() throw();

class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class ActorValueInfo : public TESForm {};
extern TESForm *DAT_145a01610;
inline ActorValueInfo *GetJumpHeightModifier() {
  if (DAT_145a01610 && DAT_145a01610->cFormType == 0x62)
    return static_cast<ActorValueInfo *>(DAT_145a01610);
  return 0;
}
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &) const throw();
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceInterfaces[0x58 - 0x30];
  ActorValueOwner actorValues;
  float GetScale() const throw();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  void Release() {
    if (ptr)
      ptr->Release();
  }
};
class hknpCharacterContext {
  char contextData[0x60];
};
extern int FUN_1416a60d0(const hknpCharacterContext *) throw();
class bhkCharacterController {
  char characterData[0x2a0];
  hknpCharacterContext Context;

public:
  int GetState() const { return FUN_1416a60d0(&Context); }
  void Jump(float) throw();
};
class AIProcess {
public:
  bhkCharacterController *GetCharController() throw();
};
extern unsigned DAT_1437925c4;
extern bool DAT_143792718;
extern float DAT_14372aae8, DAT_14372ab00, DAT_14372c630;
class Actor;
extern Actor *DAT_1459d6fd0;
namespace PowerArmor {
bool QActorInPowerArmor(const Actor &) throw();
void DrainPlayerBattery(float) throw();
} // namespace PowerArmor
class Actor : public TESObjectREFR {
  char processData[0x300 - 0x60];
  AIProcess *pCurrentProcess;
  char characterData[0x43c - 0x308];
  unsigned uiFlags;

public:
  unsigned char GetMobilityCrippled() const throw();
  bool GetControllingActor(NiPointer<Actor> &) throw();
  bool IsInActiveCombat() const throw();
  bool IsJumpRestricted() const { return ((uiFlags >> 3) & 1) != 0; }
  void Jump(float afRequestedJumpHeightC);
};
// src: PC_PDB_2019 0x140d73770
void Actor::Jump(float afRequestedJumpHeightC) {
  if (GetMobilityCrippled() == DAT_1437925c4)
    return;
  bhkCharacterController *controller =
      pCurrentProcess ? pCurrentProcess->GetCharController() : 0;
  NiPointer<Actor> spactor;
  if (controller && GetControllingActor(spactor) &&
      !spactor.ptr->IsJumpRestricted()) {
    BGSDefaultObjectManager &defaults = FUN_14006b2a0();
    TESActionData actionData(ActionInput::Normal, spactor.ptr,
                             defaults.objects[44], 0, ActionInput::Data(0));
    bool canJump =
        actionData.DoIt() || controller->GetState() == 5 || IsInActiveCombat();
    if (!DAT_143792718 && canJump && spactor.ptr == this) {
      float height = afRequestedJumpHeightC;
      if (height <= 0.0f) {
        float baseHeight = DAT_14372aae8;
        height = GetScale() * baseHeight;
        if (controller->GetState() == 5)
          height *= DAT_14372ab00;
        ActorValueInfo *jumpModifier = GetJumpHeightModifier();
        if (jumpModifier) {
          float modifier = actorValues.GetActorValue(*jumpModifier);
          if (modifier != 0.0f)
            height *= modifier;
        }
      }
      controller->Jump(height);
      if (this == DAT_1459d6fd0 && PowerArmor::QActorInPowerArmor(*this))
        PowerArmor::DrainPlayerBattery(DAT_14372c630);
    }
  }
  spactor.Release();
}
}   // namespace f4m_140d73770
