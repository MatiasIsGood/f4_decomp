// src/f4staging/f4blk_140e50000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140e5e6f0
namespace f4m_140e5e6f0 {
class BSFixedString {
public:
  const char *data;
  BSFixedString() throw();
  ~BSFixedString() throw();
};
class TESIdleForm;
class BGSAction;
class TESObjectREFR;
class AIProcess;
class Actor;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  volatile long refCount;
  void release() throw() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  explicit BSPointerHandle(unsigned v) { this->value = v; }
  BSPointerHandle(const BSPointerHandle &other) { this->value = other.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
class TESForm {
public:
  virtual ~TESForm();
  char formIdentity[0x12];
  unsigned char formType;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  Handle GetHandle() throw();
};
class ActorState {
public:
  void **vtable;
  unsigned flags;
  unsigned GetSitSleepState() {
    return reinterpret_cast<unsigned (*)(ActorState *)>(vtable[36])(this);
  }
};
class Actor : public TESObjectREFR {
public:
  char referenceData[0x128 - 0x30];
  ActorState state;
  char animationData[0x2d0 - 0x138];
  unsigned boolBits;
  char processState[0x300 - 0x2d4];
  AIProcess *currentProcess;
  char actorData[0x43c - 0x308];
  unsigned moreFlags;
  bool IsTrespassing() const { return (moreFlags >> 12) & 1; }
  bool IsAnimationBlocked() const { return (boolBits >> 31) & 1; }
  void FaceTarget(TESObjectREFR *target) {
    reinterpret_cast<void (*)(Actor *, TESObjectREFR *)>(
        (*reinterpret_cast<void ***>(this))[97])(this, target);
  }
};
class TESBoundObject {
public:
  struct Methods {
    void *formMethods[51];
    TESObjectREFR *(*GetReference)(TESBoundObject *);
  } *methods;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->release();
    }
  }
  NiPointer &operator=(const NiPointer &rhs) {
    if (ptr != rhs.ptr) {
      T *old = ptr;
      if (rhs.ptr)
        _InterlockedIncrement(&rhs.ptr->refCount);
      ptr = rhs.ptr;
      if (old)
        old->release();
    }
    return *this;
  }
};
typedef NiPointer<TESObjectREFR> RefPointer;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.value;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = DAT_1438cd030[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        aHandle.value = 0;
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.value;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = DAT_1438cd030[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
class HighProcessData {
public:
  char state[0x3e4];
  float idleTimer;
  char idleSettings[0x410 - 0x3e8];
  void *currentIdle;
  char fileData[8];
  BSFixedString dynamicIdleFilename;
  unsigned idleTarget;
  char idleState[0x571 - 0x42c];
  bool bPlayIdle, bIdleStarted;
};
class AIProcess {
  void ProcessWarning_High(Actor *) throw();

public:
  void *pMiddleLow, *pMiddleHigh;
  HighProcessData *pHigh;
  char packageState[0xa8 - 0x18];
  TESBoundObject *pItemBeingUsed;
  char targetState[0xbc - 0xb0];
  Handle hTarget;
};
class TESPackage {
public:
  char formState[0x24];
  unsigned char type;
};
class TrespassPackage : public TESPackage {
public:
  char warningData[0xc8 - 0x25];
  float warningTimer;
};
struct DialogueState {
  char state[0x40];
  unsigned mode;
};
class BGSSynchronizedAnimationManager {
public:
  bool IsReferenceInSynchronizedScene(Handle) const throw();
};
extern BGSSynchronizedAnimationManager *DAT_1459d7608;
extern DialogueState *DAT_1458e2a30;
extern Actor *DAT_145aa4388;
extern unsigned DAT_1438cce04, DAT_145aa4258;
extern float DAT_14371ace8, DAT_14371acd0, DAT_14371b498;
extern __declspec(thread) void *DAT_146a8c890;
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
  BSFixedString AnimEvent, TargetAnimEvent;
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
  BGSActionData(ACTIONPRIORITY priority, Actor *source, BGSAction *action,
                TESObjectREFR *target, Data data) throw()
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  TESActionData(ACTIONPRIORITY priority, Actor *source, BGSAction *action,
                TESObjectREFR *target, Data data) throw()
      : BGSActionData(priority, source, action, target, data) {}
};

class BGSDefaultObjectManager {
public:
  char formData[32];
  BGSAction *objects[394];
};
class BGSDialogueBranch;
extern class TESPackage *FUN_140e2a710(AIProcess *self) throw();
extern bool FUN_140e6fe70(AIProcess *self, class Actor *apActor) throw();
extern bool FUN_140d89d90(Actor const *self) throw();
extern bool FUN_140d89db0(Actor const *self) throw();
extern class BGSDefaultObjectManager &FUN_14006b2a0() throw();
extern bool FUN_140f921f0(class Actor &arActor,
                          class TESActionData &arActionData,
                          class BSFixedString &arDynamicAnimationFilename,
                          bool abAllowActiveButReleasedRoots) throw();
extern bool FUN_140e3a4d0(AIProcess *self, class Actor *apActor, int aeType,
                          int aeSubtype, class TESObjectREFR *apTarget,
                          class BGSDialogueBranch *apBranch, bool abForceSub,
                          bool abStop, bool abQue, bool abSayCallBack) throw();
extern void FUN_140f5be40(TrespassPackage *self, int ainumb) throw();
extern void FUN_140e2a800(AIProcess *self, class Actor *apActor,
                          int ainumb) throw();

__forceinline bool CanPlayWarningIdle(AIProcess *process, Actor *actor) {
  if (!process->pHigh || (actor == DAT_145aa4388 && DAT_1458e2a30->mode == 1))
    return false;
  BGSSynchronizedAnimationManager *manager = DAT_1459d7608;
  if (manager->IsReferenceInSynchronizedScene(actor->GetHandle()))
    return false;
  switch (actor->state.GetSitSleepState()) {
  case 0:
  case 3:
  case 7:
    break;
  default:
    return false;
  }
  return (actor->state.flags & 0x1e0000) != 0xc0000 &&
         !actor->IsAnimationBlocked() && !FUN_140d89d90(actor) &&
         !FUN_140d89db0(actor);
}

__forceinline void PlayWarningIdle(AIProcess *process, Actor *actor) {
  const Handle invalid(DAT_1438cce04);
  RefPointer idleTarget;
  RefManager::GetSmartPointer(invalid, idleTarget);
  {
    RefPointer packageTarget;
    RefManager::GetSmartPointer(process->hTarget, packageTarget);
    idleTarget = packageTarget;
  }
  TESObjectREFR *target = process->pItemBeingUsed
                              ? process->pItemBeingUsed->methods->GetReference(
                                    process->pItemBeingUsed)
                              : idleTarget.ptr;
  if (process->pHigh->bPlayIdle) {
    BGSDefaultObjectManager &defaults = FUN_14006b2a0();
    TESActionData action(ActionInput::Normal, actor, defaults.objects[93],
                         target, ActionInput::Data(0));
    if (FUN_140f921f0(*actor, action, process->pHigh->dynamicIdleFilename,
                      false) &&
        (action.pSequence || action.pAnimObjIdle)) {
      process->pHigh->bIdleStarted = false;
      process->pHigh->bPlayIdle = false;
      float timer = DAT_145aa4258 ? DAT_14371ace8 : DAT_14371acd0;
      if (process->pHigh)
        process->pHigh->idleTimer = timer;
      process->pHigh->currentIdle = 0;
      process->pHigh->idleTarget = DAT_1438cce04;
    } else {
      process->pHigh->bPlayIdle = true;
    }
  }
}

// src: PC_PDB_2019 0x140e5e6f0
void AIProcess::ProcessWarning_High(Actor *apActor) throw() {
  TESPackage *package = FUN_140e2a710(this);
  RefPointer sptarget;
  RefManager::GetSmartPointer(hTarget, sptarget);
  if (!sptarget.ptr) {
    FUN_140e6fe70(this, apActor);
    RefManager::GetSmartPointer(hTarget, sptarget);
    if (!sptarget.ptr)
      return;
  }
  Actor *target =
      sptarget.ptr->formType == 0x41 ? static_cast<Actor *>(sptarget.ptr) : 0;
  if (!target)
    return;
  if (package && package->type == 0x17) {
    TrespassPackage *trespass = static_cast<TrespassPackage *>(package);
    if (target->IsTrespassing()) {
      if (trespass->warningTimer <= 0.0f) {
        DAT_146a8c890 = 0;
        apActor->FaceTarget(0);
        if (CanPlayWarningIdle(this, apActor))
          PlayWarningIdle(this, apActor);
        FUN_140e3a4d0(this, apActor, 3, 0x39, DAT_145aa4388, 0, false, false,
                      false, false);
        trespass->warningTimer += DAT_14371b498;
        FUN_140f5be40(trespass, 1);
        FUN_140e2a800(this, apActor, -1);
      }
      return;
    }
  } else {
    apActor->FaceTarget(0);
    int subtype = 0x31;
    if (package && package->type == 0x22)
      subtype = 0x2e;
    FUN_140e3a4d0(apActor->currentProcess, apActor, 3, subtype, target, 0,
                  false, false, true, false);
  }
  FUN_140e2a800(this, apActor, 1);
}
}   // namespace f4m_140e5e6f0
