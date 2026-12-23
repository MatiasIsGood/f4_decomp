// src/f4staging/f4blk_140dc0000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include <intrin.h>
#include <math.h>

// @f4 0x140dc25b0
namespace f4m_140dc25b0 {
class BSIntrusiveRefCounted {
public:
  unsigned uiRefCount;
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *pObject;
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    T *old = pObject;
    if (old &&
        !_InterlockedDecrement(reinterpret_cast<long *>(&old->uiRefCount)))
      delete old;
  }
  explicit BSTSmartPointer(T *ptr) : pObject(ptr) {
    if (ptr)
      _InterlockedIncrement(reinterpret_cast<long *>(&ptr->uiRefCount));
  }
  T *operator->() const { return pObject; }
  operator T *() const { return pObject; }
};
class IMovementInterface {
public:
  virtual ~IMovementInterface();
};
class IMovementPathManager : public IMovementInterface {
public:
  struct Methods {
    void *preceding[9];
    bool (*GetDistanceToGoal)(const IMovementPathManager *, float &);
  };
  bool GetDistanceToGoal(float &distance) const {
    return (*reinterpret_cast<Methods *const *>(this))
        ->GetDistanceToGoal(this, distance);
  }
};
extern const BSFixedString DAT_1465948e0;
class IMovementControllerRegisterInterface {
public:
  virtual ~IMovementControllerRegisterInterface();
  virtual bool RegisterInterface(const BSFixedString &, IMovementInterface &);
  virtual IMovementInterface *GetInterface(const BSFixedString &);
  virtual const IMovementInterface *GetInterface(const BSFixedString &) const;
};
class MovementControllerAI : public IMovementControllerRegisterInterface,
                             public BSIntrusiveRefCounted {};
class MovementControllerNPC : public MovementControllerAI {};
class IMovementParameters : public BSIntrusiveRefCounted {
public:
  virtual ~IMovementParameters();
  virtual float GetSpeed() const;
};
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
  virtual ~BSPathingRequest();
  char requestState[0x100 - 0xc];
  BSTSmartPointer<IMovementParameters> spDefaultParameters;
};
class ActorMover {
public:
  bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest> &) const;
};
class IMovementState {
public:
  struct Methods {
    void *preceding[5];
    float (*DoGetMovementSpeed)(const IMovementState *);
  };
  Methods *methods;
  float GetMovementSpeed() const { return methods->DoGetMovementSpeed(this); }
  float DenormalizeSpeed(float) const;
};
class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
};
class TESObjectREFR : public TESForm {
public:
  char referenceState[0x48 - 0x20];
  IAnimationGraphManagerHolder animationGraph;
};
template <unsigned IndexBits, unsigned AgeBits> struct BSUntypedPointerHandle {
  unsigned iBits;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
struct BSPointerHandle : Handle {
  BSPointerHandle(const BSPointerHandle &other) { iBits = other.iBits; }
};
extern unsigned DAT_1438cce04;
class AIProcess {
public:
  float GetFurnitureEntryFootstepDeltaTarget() const;
  BSPointerHandle<TESObjectREFR> FUN_140e75370() const;
  bool GetFurnitureEntryLeftFootFirst() const;
};
class BSTObjectArenaScrapAllocBase {
public:
  void *pScrapHeap;
  BSTObjectArenaScrapAllocBase();
};
struct SyncPointArena;
extern void FUN_140de4120(SyncPointArena *);
struct SyncPointArena : BSTObjectArenaScrapAllocBase {
  struct Page;
  Page *pHead, **ppTail, *pCurr, *pAvail;
  char *pCurrAddPos, *pCurrHeadPos;
  unsigned Size;
  SyncPointArena()
      : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0),
        pCurrHeadPos(0), Size(0) {}
  ~SyncPointArena() { FUN_140de4120(this); }
};
enum SyncPointTypes { LeftFoot, RightFoot };
namespace AnimationSystemUtils {
struct ActiveSyncInfo {
  SyncPointArena SyncPointA;
  float fCurrentTime, fTimeMultiplier, fDuration;
  ActiveSyncInfo() : fCurrentTime(0), fTimeMultiplier(1), fDuration(-1) {}
};
bool GetActiveSyncInfo(const IAnimationGraphManagerHolder &, ActiveSyncInfo &);
bool CalculateSpeedAdjustToSyncAnimationCycles(float, float,
                                               const ActiveSyncInfo &, float,
                                               const SyncPointTypes &, float &);
} // namespace AnimationSystemUtils
extern float DAT_1437926b8;
class Actor : public TESObjectREFR {
public:
  char otherBases[0x128 - 0x50];
  IMovementState movementState;
  char actorState[0x300 - 0x130];
  AIProcess *pCurrentProcess;
  char AIState[0x10];
  BSTSmartPointer<MovementControllerNPC> spMovementController;
  ActorMover *GetCurrentActorMover() const;

protected:
  void AdjustSpeedToSyncToFurnitureEntry(float &) throw();
};
// src: PC_PDB_2019 0x140dc25b0
void Actor::AdjustSpeedToSyncToFurnitureEntry(float &arfSpeedToAdjust) throw() {
  BSTSmartPointer<MovementControllerNPC> controller(
      spMovementController.pObject);
  float footstepTime =
      pCurrentProcess ? pCurrentProcess->GetFurnitureEntryFootstepDeltaTarget()
                      : -1.0f;
  BSTSmartPointer<BSPathingRequest> sprequest;
  IMovementPathManager *path =
      controller ? static_cast<IMovementPathManager *>(
                       controller->GetInterface(DAT_1465948e0))
                 : 0;
  if (pCurrentProcess && path &&
      pCurrentProcess->FUN_140e75370().iBits != DAT_1438cce04 &&
      footstepTime >= 0 &&
      GetCurrentActorMover()->GetCurrentRequest(sprequest) &&
      sprequest->spDefaultParameters) {
    float requested = movementState.DenormalizeSpeed(
        sprequest->spDefaultParameters->GetSpeed());
    float current = movementState.GetMovementSpeed();
    float fdistanceToGoal = 0;
    AnimationSystemUtils::ActiveSyncInfo syncInfo;
    if (fabsf(requested - current) < DAT_1437926b8 * requested &&
        path->GetDistanceToGoal(fdistanceToGoal) &&
        AnimationSystemUtils::GetActiveSyncInfo(animationGraph, syncInfo)) {
      float fadjustAmount = 0;
      AnimationSystemUtils::CalculateSpeedAdjustToSyncAnimationCycles(
          requested, fdistanceToGoal, syncInfo, footstepTime,
          pCurrentProcess->GetFurnitureEntryLeftFootFirst() ? LeftFoot
                                                            : RightFoot,
          fadjustAmount);
      arfSpeedToAdjust += fadjustAmount;
    }
  }
}
}   // namespace f4m_140dc25b0

// @f4 0x140dc2c40
namespace f4m_140dc2c40 {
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
  enum ACTIONPRIORITY { Immediate = 0, Normal = 2 };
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

template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
  BSUntypedPointerHandle(const BSUntypedPointerHandle &h)
      : uiHandle(h.uiHandle) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public H {};
class ActorValueInfo;
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &) const;
  virtual void ValueSlot2();
  virtual void ValueSlot3();
  virtual void ValueSlot4();
  virtual void ValueSlot5();
  virtual void ModActorValue(int, const ActorValueInfo &, float);
};
class IAnimationGraphManagerHolder {
public:
  virtual void GraphSlot0();
  virtual void GraphSlot1();
  virtual void GraphSlot2();
  virtual void GraphSlot3();
  virtual void GraphSlot4();
  virtual void GraphSlot5();
  virtual void GraphSlot6();
  virtual void GraphSlot7();
  virtual void GraphSlot8();
  virtual void GraphSlot9();
  virtual void GraphSlot10();
  virtual void GraphSlot11();
  virtual void GraphSlot12();
  virtual void GraphSlot13();
  virtual void GraphSlot14();
  virtual void GraphSlot15();
  virtual void GraphSlot16();
  bool GraphBool(unsigned id) const {
    bool value = false;
    GetGraphVariableImpl(id, value);
    return value;
  }
  virtual bool GetGraphVariableImpl(unsigned, bool &) const;
};
class TESObjectREFR : public TESForm {
public:
  char referenceBases[0x48 - 0x20];
  IAnimationGraphManagerHolder animation;
  void *keywordBase;
  ActorValueOwner values;
  char refData[0x110 - 0x60];
  BSPointerHandle<TESObjectREFR> GetHandle();
};
class MagicTarget {
public:
  virtual ~MagicTarget();
  virtual void MagicSlot1();
  virtual void MagicSlot2();
  virtual void MagicSlot3();
  virtual bool IsInvulnerable() const;
  char magicState[16];
};
class IMovementState {
public:
  virtual void MovementSlot0();
  virtual void MovementSlot1();
  virtual void MovementSlot2();
  virtual void MovementSlot3();
  virtual void MovementSlot4();
  virtual float GetSpeed() const;
  virtual void MovementSlot6();
  virtual void MovementSlot7();
  virtual void MovementSlot8();
  virtual void MovementSlot9();
  virtual void MovementSlot10();
  virtual void MovementSlot11();
  virtual void MovementSlot12();
  virtual void MovementSlot13();
  virtual void MovementSlot14();
  virtual void MovementSlot15();
  virtual void MovementSlot16();
  virtual void MovementSlot17();
  virtual void MovementSlot18();
  virtual void MovementSlot19();
  virtual void MovementSlot20();
  virtual void MovementSlot21();
  virtual void MovementSlot22();
  virtual void MovementSlot23();
  virtual void MovementSlot24();
  virtual void MovementSlot25();
  virtual void MovementSlot26();
  virtual void MovementSlot27();
  virtual void MovementSlot28();
  virtual void MovementSlot29();
  virtual void MovementSlot30();
  virtual bool DoGetSprinting() const;
  float NormalizeSpeed(float) const;
};
class ActorState : public IMovementState {
  unsigned moveMode, flags;

protected:
  bool DoSetMoveModeBits(unsigned short);
  bool DoClearMoveModeBits(unsigned short);
};
class ActorValue {
public:
  ActorValueInfo *pHEALTH, *pACTION_POINTS;
  char attributes[0xc0 - 0x10];
  ActorValueInfo *pENDURANCE;
  char skills[0x190 - 0xc8];
  ActorValueInfo *pPOWER_ARMOR_BATTERY;
};
extern ActorValue &FUN_14006b1f0();
class Actor;
extern Actor *DAT_1459d6fd0, *DAT_145aa4388;
extern float DAT_145b5b6d0, DAT_14372c540, DAT_14372ad10;
extern bool FUN_140560d00(int, Actor *, ...);
namespace GamePlayFormulas {
float CalcSprintingActionPoints(float, float, float);
}
class AIProcess {
public:
  void SetRegenDelay(const ActorValueInfo &, float);
};
enum DIALOGUE_SUBTYPE { BreathLoop = 105, BreathOut = 110 };
class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
  char movementData[0x300 - 0x138];
  AIProcess *pCurrentProcess;
  char equipData[0x3ac - 0x308];
  float fEquippedWeight;
  char actorStateData[0x43c - 0x3b0];
  unsigned uiFlags;
  bool IsOverEncumbered() const;
  bool IsOnMount() const;
  BSPointerHandle<Actor> GetMountHandle() const;
  const ActorValueInfo &GetActionCostActorValue() const;
  void HeavyBreath(DIALOGUE_SUBTYPE, bool);
  void ForceUpdateCachedMovementType() throw(); // Q14: Nonthrowing while
                                                // actionData is live.
protected:
  float CalcEquippedWeight();
  void UpdateSprinting();
};
static inline bool TestBit(unsigned flags, unsigned bit) {
  return ((flags >> bit) & 1) != 0;
}
// src: PC_PDB_2019 0x140dc2c40
void Actor::UpdateSprinting() {
  bool allowRun = false;
  if (IsOverEncumbered() && NormalizeSpeed(GetSpeed()) > 1.0f) {
    float foverEncumberedRunAllowed = 0;
    const ActorValueInfo &points = *FUN_14006b1f0().pACTION_POINTS;
    if (values.GetActorValue(points) != 0)
      FUN_140560d00(131, this, &foverEncumberedRunAllowed);
    allowRun = foverEncumberedRunAllowed != 0;
  }
  if (allowRun ||
      (DoGetSprinting() && !IsOnMount() && !IsInvulnerable() &&
       (this == DAT_1459d6fd0 ||
        (TestBit(uiFlags, 1) &&
         GetHandle().uiHandle == DAT_145aa4388->GetMountHandle().uiHandle)))) {
    const ActorValueInfo &cost = GetActionCostActorValue();
    float before = values.GetActorValue(cost);
    float fdamage = 1;
    if (&cost == FUN_14006b1f0().pACTION_POINTS) {
      const ActorValueInfo &endurance = *FUN_14006b1f0().pENDURANCE;
      float elapsed = DAT_145b5b6d0;
      float weight = IsOnMount() ? 0.0f
                                 : (fEquippedWeight < 0 ? CalcEquippedWeight()
                                                        : fEquippedWeight);
      fdamage = GamePlayFormulas::CalcSprintingActionPoints(
          weight, elapsed, values.GetActorValue(endurance));
    } else if (&cost == FUN_14006b1f0().pPOWER_ARMOR_BATTERY)
      fdamage = DAT_14372c540 * DAT_145b5b6d0;
    FUN_140560d00(96, this, &fdamage);
    values.ModActorValue(2, cost, -fdamage);
    if (values.GetActorValue(cost) <= 0) {
      if (before > 0) {
        if (&cost == FUN_14006b1f0().pACTION_POINTS)
          HeavyBreath(BreathOut, true);
        if (pCurrentProcess)
          pCurrentProcess->SetRegenDelay(cost, DAT_14372ad10);
        BGSDefaultObjectManager &defaults = FUN_14006b2a0();
        TESActionData actionData(ActionInput::Normal, this,
                                 defaults.objects[55], 0, ActionInput::Data(0));
        actionData.DoIt();
        ForceUpdateCachedMovementType();
      }
    } else if (&cost == FUN_14006b1f0().pACTION_POINTS)
      HeavyBreath(BreathLoop, false);
  }
  bool sprinting = animation.GraphBool(11);
  if (sprinting != DoGetSprinting()) {
    if (sprinting)
      DoSetMoveModeBits(0x100);
    else
      DoClearMoveModeBits(0x100);
  }
}
}   // namespace f4m_140dc2c40
