#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "Actor.h"
#include "NiPointer.h"
#include "AIProcess.h"
#include "BSPathingLocation.h"
#include <intrin.h>

class TESIdleForm;
class BGSAction;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;

// The caller supplies handle storage after the reference and passes the returned pointer on.
extern Handle *FUN_140411410(TESObjectREFR *self, Handle *result);
class BGSSynchronizedAnimationManager;
// The synchronized scene lookup receives the address of the temporary handle.
extern bool FUN_140811870(const BGSSynchronizedAnimationManager *self, const Handle *ahRef);

// Slot 36 returns the state used in the switch. Its inherited declaration has no result.
// The call takes the movement subobject directly after the reference and magic bases.
struct ActorMovementView : TESObjectREFR, MagicTarget {
  ActorState state;
};
struct SitSleepState {
  void *movementMethods[36];
  unsigned (*GetSitSleepState)(ActorState *);
};
static inline unsigned GetSitSleepState(ActorState &state) {
  return (*reinterpret_cast<SitSleepState **>(&state))->GetSitSleepState(&state);
}

class PlayerCharacter : public Actor {
public:
  char playerState[0xdfd - sizeof(Actor)];
  bool bForceQuestTargetRepath : 1;
  bool bSpeaking : 1;
  bool bIsSleeping : 1;
  bool bActorinSneakRange : 1;
  bool bGreetingPlayer : 1;
};
class TESBoundObject : public TESForm {};

typedef NiPointer<TESObjectREFR> RefPointer;
// The idle lookup takes a pointer slot. Assignment reloads the package target after retaining it.
extern bool FUN_14000ac90(const Handle &aHandle, TESObjectREFR *&spSmartPointerOut);
// The package lookup can update its handle through the first argument.
extern bool FUN_14000ab60(Handle &aHandle, RefPointer &spSmartPointerOut);
struct HighProcessData {
  char state[0x3e4];
  float fIdleTimer;
  char idleSettings[0x410 - 0x3e8];
  TESIdleForm *pIdleToPlay;
  TESIdleForm *pTalkIdle;
  BSFixedString LoadingDynamicIdleFilename;
  Handle hIdleTarget;
  char idleState[0x571 - 0x42c];
  bool bPickNewIdle, bSkipVoiceEndIdleStop;
};
class IAIWorldLocation {
public:
  virtual void Slot0() = 0;
  virtual void Slot1() = 0;
  virtual void Slot2() = 0;
  virtual void Slot3() = 0;
  virtual void Slot4() = 0;
  virtual void Slot5() = 0;
  virtual void Slot6() = 0;
  virtual void Slot7() = 0;
  virtual void Slot8() = 0;
  virtual void Slot9() = 0;
  virtual void Slot10() = 0;
  virtual void Slot11() = 0;
  virtual void Slot12() = 0;
  virtual void Slot13() = 0;
  virtual void Slot14() = 0;
  virtual void Slot15() = 0;
  virtual void Slot16() = 0;
  virtual void Slot17() = 0;
  // The virtual call takes a hidden destination for the handle and returns its address.
  virtual Handle *GetReferenceHandle(Handle *result) = 0;
};
class ActorPackageData {
public:
  virtual ~ActorPackageData();
};
class GuardPackageData : public ActorPackageData {
public:
  char guardState[0x30];
  IAIWorldLocation *pWarnFromLoc;
  IAIWorldLocation *QWarnFromLoc() const { return pWarnFromLoc; }
};
class TESPackage;
struct DialogueState {
  char state[0x40];
  unsigned mode;
};
extern BGSSynchronizedAnimationManager *DAT_1459d7608;
extern DialogueState *DAT_1458e2a30;
extern PlayerCharacter *DAT_145aa4388;
extern unsigned DAT_1438cce04, DAT_145aa4258;
extern float DAT_14371ace8, DAT_14371acd0;
extern __declspec(thread) TESForm *DAT_146a8c890;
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
              Data);

public:
  virtual ~ActionInput();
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
  BSFixedString AnimEvent, TargetAnimEvent;
  unsigned iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ActionOutput()
      : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, Actor *source, BGSAction *action,
                TESObjectREFR *target, Data data)
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt();
  TESActionData(ACTIONPRIORITY priority, Actor *source, BGSAction *action,
                TESObjectREFR *target, Data data)
      : BGSActionData(priority, source, action, target, data) {}
};

class BGSDefaultObjectManager {
public:
  char formData[32];
  BGSAction *objects[394];
};
class BGSDialogueBranch;
extern bool FUN_140d89d90(Actor const *self);
extern bool FUN_140d89db0(Actor const *self);
extern class BGSDefaultObjectManager &FUN_14006b2a0();
extern bool FUN_140f921f0(class Actor &arActor,
                          class TESActionData &arActionData,
                          class BSFixedString &arDynamicAnimationFilename,
                          bool abAllowActiveButReleasedRoots);
// The greeting passes both dialogue enums as integers.
extern bool FUN_140e3a4d0(AIProcess *self, class Actor *apActor, int aeType,
                          int aeSubtype, class TESObjectREFR *apTarget,
                          class BGSDialogueBranch *apBranch, bool abForceSub,
                          bool abStop, bool abQue, bool abSayCallBack);

class TESAIForm {};
class TESNPC {
public:
  char actorBase[0xf8];
  TESAIForm ai;
};
class TESWorldSpace;
extern TESForm *FUN_1403b3220(const TESObjectCELL *);
extern TESNPC *FUN_140da4320(const Actor *);
extern bool FUN_14014ceb0(const TESAIForm *);
extern TESPackage *FUN_140e72bb0(AIProcess *);
// The handle result uses caller storage before the actor argument.
extern Handle *FUN_14000a8a0(Handle *, TESObjectREFR *);
extern float FUN_14040f620(const TESObjectREFR *, const TESObjectREFR *, bool,
                           bool);
extern float DAT_14371bb58, DAT_14371bb40;
extern void *FUN_1400030d0(size_t);
struct BSPathingGoal {
  char target[0x10];
  BSPathingLocation Location;
};
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refCount;
  char start[0x48 - 0xc];
  BSPathingGoal Goal;
  char settings[0x140 - 0x88];
};
class PathingRequest : public BSPathingRequest {
public:
  PathingRequest();
  // Q14: Allocation failure branches around the constructor.
  static void *operator new(size_t n) throw() { return FUN_1400030d0(n); }
};
template <class T> class RequestPtr {
public:
  T *ptr;
  RequestPtr(T *request) : ptr(request) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  template <class U> RequestPtr(const RequestPtr<U> &other) : ptr(other.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~RequestPtr() {
    T *old = ptr;
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
  }
};
extern TESWorldSpace *FUN_14040f290(const TESObjectREFR *);
class BSPathingAvoidNodeArray;
// A converting smart pointer temporary holds the request for each call.
extern void FUN_140daf050(Actor *, const RequestPtr<BSPathingRequest> &,
                          const NiPoint3 &, TESObjectCELL *, TESWorldSpace *,
                          float, BSPathingAvoidNodeArray *, bool);
// The goal setter receives the same base request by reference.
extern bool FUN_140dae310(Actor *,
                          const RequestPtr<BSPathingRequest> &);
static inline bool IsAnimationBlocked(const Actor *actor) {
  return (*reinterpret_cast<const unsigned *>(actor->m_uFlags) >> 31) & 1;
}

struct GreetingContext {
  PlayerCharacter *player;
};

// The shared process layout has no methods. The process pointer takes the first argument.
// src: PC_PDB_2019 0x140e43f90
void ProcessGuardWarn(AIProcess *process, Actor *apActor, Actor *apWarnActor) {
  if (!process->pHigh)
    return;
  process->pHigh->bPickNewIdle = true;
  GreetingContext greeting;
  BGSSynchronizedAnimationManager *manager;
  Handle sceneHandle;
  if (!process->pHigh)
    goto greet; // Idle data is unavailable.
  greeting.player = DAT_145aa4388;
  if (apActor == greeting.player && DAT_1458e2a30->mode == 1)
    goto checkGreeting; // Skip the idle and join the greeting.
  manager = DAT_1459d7608;
  if (FUN_140811870(manager, FUN_140411410(apActor, &sceneHandle)))
    goto greet; // A synchronized scene bypasses idle selection.
  switch (GetSitSleepState(reinterpret_cast<ActorMovementView *>(apActor)->state)) {
  case 0:
  case 3:
  case 7:
    break;
  default:
    goto greet; // Other states go directly to the greeting.
  }
  if (apActor->nLifeState == 6 ||
      IsAnimationBlocked(apActor) || FUN_140d89d90(apActor) ||
      FUN_140d89db0(apActor))
    goto greet; // An unavailable actor skips the animation.
  {
    Handle invalid;
    invalid.iBits = DAT_1438cce04;
    TESObjectREFR *idleTarget = 0;
    FUN_14000ac90(invalid, idleTarget);
    TESObjectREFR *target = apWarnActor;
    if (!target) {
      {
        RefPointer packageTarget;
        FUN_14000ab60(process->hTarget, packageTarget);
        if (idleTarget != packageTarget) {
          TESObjectREFR *previous = idleTarget;
          if (packageTarget)
            packageTarget->IncRefCount();
          idleTarget = packageTarget;
          if (previous)
            previous->DecRefCount();
        }
      }
      target = process->pItemBeingUsed
                   ? process->pItemBeingUsed->IsReference()
                   : idleTarget;
    }
    if (process->pHigh->bPickNewIdle) {
      BGSDefaultObjectManager &defaults = FUN_14006b2a0();
      TESActionData action(ActionInput::Normal, apActor, defaults.objects[93],
                           target, ActionInput::Data(0));
      if (FUN_140f921f0(*apActor, action, process->pHigh->LoadingDynamicIdleFilename,
                        false) &&
          (action.pSequence || action.pAnimObjIdle)) {
        process->pHigh->bSkipVoiceEndIdleStop = false;
        process->pHigh->bPickNewIdle = false;
        float timer = DAT_145aa4258 ? DAT_14371ace8 : DAT_14371acd0;
        if (process->pHigh)
          process->pHigh->fIdleTimer = timer;
        process->pHigh->pIdleToPlay = 0;
        process->pHigh->hIdleTarget.iBits = DAT_1438cce04;
      } else {
        process->pHigh->bPickNewIdle = true;
      }
    }
    if (idleTarget)
      idleTarget->DecRefCount();
  }
greet:
  greeting.player = DAT_145aa4388;
checkGreeting:
  if (greeting.player->bGreetingPlayer)
    return;
  TESObjectCELL *playerCell = greeting.player->pParentCell;
  DAT_146a8c890 = FUN_1403b3220(playerCell);
  FUN_140e3a4d0(process, apActor, 3, 0x39, apWarnActor, 0, false, false, true,
                false);
  DAT_146a8c890 = 0;
  if (FUN_14014ceb0(&FUN_140da4320(apActor)->ai))
    return;
  GuardPackageData *data = 0;
  if (!FUN_140e72bb0(process))
    data = static_cast<GuardPackageData *>(process->CurrentPackage.pData);
  IAIWorldLocation *target = data ? data->QWarnFromLoc() : 0;
  if (target) {
    Handle handle;
    if (apActor && !(apActor->m_uiRefCount & 0x3ff))
      handle.iBits = DAT_1438cce04;
    else
      FUN_14000a8a0(&handle, apActor);
    const Handle actorHandle = handle;
    Handle reference;
    if (target->GetReferenceHandle(&reference)->iBits != actorHandle.iBits)
      return;
  }
  float warnDistance = DAT_14371bb58;
  if (FUN_14040f620(apWarnActor, apActor, false, false) > warnDistance) {
    RequestPtr<PathingRequest> request(new PathingRequest);
    {
      RequestPtr<BSPathingRequest> build(request);
      TESObjectCELL *cell = apWarnActor->pParentCell;
      FUN_140daf050(apActor, build, apWarnActor->data.Location, cell,
                    FUN_14040f290(apWarnActor), DAT_14371bb40, 0, false);
    }
    BSPathingLocation &location = request.ptr->Goal.Location;
    location.uiClientData &= ~1;
    location.uiClientData |= 2;
    FUN_140dae310(apActor, request);
  }
}
