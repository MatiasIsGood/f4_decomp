// src/f4staging/f4blk_140db0000_e_f2_mhkdisablemathconstructors-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"

// @f4 0x140dbe170
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140dbe170 {
#define NIPOINT3_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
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
    Data(float value = 0) : f(value) {}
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

enum BSEventNotifyControl { kContinue };
template <class T> class BSTEventSource;
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const T &, BSTEventSource<T> *) = 0;
};
class NiAVObject;
class TESObjectCELL : public TESForm { public: bool Flag(unsigned bit) const { return (iFormFlags >> bit) & 1; } };
class TESObjectREFR : public TESForm {
public:
  char referenceBases[0xb8 - sizeof(TESForm)];
  TESObjectCELL* pParentCell;
  char rotation[16];
  NiPoint3 Location;
  char referenceState[0x110 - 0xdc];
  struct Methods {
    void* formMethods[140];
    NiAVObject* (*Get3D)(TESObjectREFR*);
  };
  NiAVObject* Get3D() { return (*reinterpret_cast<Methods**>(this))->Get3D(this); }
};
class MagicTarget {
  public:
  virtual ~MagicTarget();
  char magicData[0x18 - 8];
};
class ActorState {
  public:
  virtual ~ActorState();
  char movementState[0x10 - 8];
};
class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent { public: const NiPoint3 PosNiC; };
class hknpCharacterContext {};
class bhkCharacterController {
public:
  char controllerState[0x160];
  hkVector4f OutVelocity;
  char movementState[0x2a0 - 0x170];
  hknpCharacterContext Context;
  char contextState[0x300 - 0x2a1];
  unsigned iFlags;
  bool Flag(unsigned bit) const { return (iFlags >> bit) & 1; }
  char airState[0x442 - 0x304];
  bool bInAirPreMove;
  float GetFallDistance() const;
};
class AIProcess { public: bhkCharacterController* GetCharController(); };
class TESRace {
public:
  char raceData[0x1a0];
  unsigned uiFlags;
  bool Flag(unsigned bit) const { return (uiFlags >> bit) & 1; }
};
class Actor : public TESObjectREFR, public MagicTarget, public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent> {
public:
  char processState[0x300 - 0x158];
  AIProcess* pCurrentProcess;
  char actorData[0x418 - 0x308];
  TESRace* pRace;
  bhkCharacterController* GetCharController() const { return pCurrentProcess ? pCurrentProcess->GetCharController() : 0; }
  bool DoDamage(float, Actor*);
protected:
  virtual BSEventNotifyControl ProcessEvent(const bhkCharacterMoveFinishEvent&, BSTEventSource<bhkCharacterMoveFinishEvent>*);
};
extern __declspec(align(16)) const float DAT_142d3f0e0[4];
extern float DAT_143792610, DAT_143792a18, DAT_14372acc8;
extern unsigned DAT_14372ace0;
extern Actor* DAT_1459d6fd0;
class BSSoundHandle {
public:
  unsigned iSoundID;
  bool bAssumeSuccess;
  unsigned char eState;
  BSSoundHandle() : iSoundID(-1), bAssumeSuccess(false), eState(0) {}
  bool Play();
};
class BSAudioManager {
public:
  float GetListenerDistance(const NiPoint3&) const;
};
class BSAudio : public BSAudioManager {};
class ActorValueInfo;
class ActorValue {
public:
  char values[0x128];
  ActorValueInfo* pLEFT_MOBILITY_CONDITION;
  char mobilityValues[0x208-0x130];
  ActorValueInfo* pRIGHT_MOBILITY_CONDITION;
};
class TaskQueueInterface;
extern TaskQueueInterface* DAT_145ac64f0;
extern int FUN_1416a60d0(hknpCharacterContext const *self);
namespace Workshop { bool IsNewWorkshopItem(TESObjectREFR&); }
namespace FootIKUtils { void SetPositionUsingCastResults(Actor&, const NiPoint3&); }
extern float FUN_140dccfe0(class Actor & arActor, float afFallDistance, float afMinFallHeightMult);
namespace TESObjectREFR_Events { void SendOnPlayerFallLongDistance(float); }
extern class BSAudio & FUN_141ac9a70();
extern void FUN_141aca530(BSAudioManager *self, class BSSoundHandle & arHandle, char const * apSoundName, float afDistance, unsigned int auiUsageFlags, void * apData);
namespace BSRandom { int Int(int, int); }
extern class ActorValue & FUN_14006b1f0();
extern void FUN_140df7140(Actor *self, int aeModifier, class ActorValueInfo const & arInfo, float afDelta, class Actor * apSource);
extern void FUN_140d5bd90(TaskQueueInterface *self, class Actor * apActor, bool abVoice, bool abBlur);

inline float VerticalVelocity(const bhkCharacterController& controller) {
  __m128 height = _mm_and_ps(_mm_load_ps(DAT_142d3f0e0), controller.OutVelocity.m_quad);
  height = _mm_or_ps(_mm_shuffle_ps(height, height, 0x4e), height);
  return _mm_cvtss_f32(_mm_or_ps(_mm_shuffle_ps(height, height, 0xb1), height)) * DAT_143792610;
}
// src: PC_PDB_2019 0x140dbe170
BSEventNotifyControl Actor::ProcessEvent(const bhkCharacterMoveFinishEvent& arEventC,
                                         BSTEventSource<bhkCharacterMoveFinishEvent>*) {
  if (Get3D() && pParentCell) {
    bhkCharacterController* controller = GetCharController();
    if (controller && controller->bInAirPreMove &&
        (FUN_1416a60d0(&controller->Context) == 2 || FUN_1416a60d0(&controller->Context) == 1) &&
        VerticalVelocity(*controller) < 0) {
      BGSDefaultObjectManager& defaults = FUN_14006b2a0();
      TESActionData actionData(ActionInput::Normal, this, defaults.objects[45], 0, ActionInput::Data());
      actionData.DoIt();
    }
    if (!Workshop::IsNewWorkshopItem(*this)) FootIKUtils::SetPositionUsingCastResults(*this, arEventC.PosNiC);
    if (controller && controller->Flag(7)) {
      if (!pRace->Flag(7) && !(pParentCell && pParentCell->Flag(4))) {
        float damage = FUN_140dccfe0(*this, controller->GetFallDistance(), 1.0f);
        if (damage > 0.0f) {
          DoDamage(damage, 0);
          if (this == DAT_1459d6fd0) {
            TESObjectREFR_Events::SendOnPlayerFallLongDistance(damage);
            float distance = FUN_141ac9a70().GetListenerDistance(Location);
            BSSoundHandle fallHandle;
            if (!(DAT_143792a18 >= damage))
              FUN_141aca530(&FUN_141ac9a70(), fallHandle, "FSTLandHardHeavy", distance, 0x12, 0);
            else
              FUN_141aca530(&FUN_141ac9a70(), fallHandle, "FSTLandHardLight", distance, 0x12, 0);
            fallHandle.Play();
          }
          float limbDamage = DAT_14372acc8 * damage;
          if (static_cast<unsigned>(BSRandom::Int(0, 100)) < DAT_14372ace0) {
            ActorValueInfo& leg = *FUN_14006b1f0().pLEFT_MOBILITY_CONDITION;
            FUN_140df7140(this, 2, leg, -limbDamage, this);
          }
          if (static_cast<unsigned>(BSRandom::Int(0, 100)) < DAT_14372ace0) {
            ActorValueInfo& leg = *FUN_14006b1f0().pRIGHT_MOBILITY_CONDITION;
            FUN_140df7140(this, 2, leg, -limbDamage, this);
          }
          FUN_140d5bd90(DAT_145ac64f0, this, true, true);
        }
      }
      controller->iFlags &= ~0x80;
    }
  }
  return kContinue;
}
}   // namespace f4m_140dbe170
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
