// src/f4staging/f4blk_140e50000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140e54a30
namespace f4m_140e54a30 {
class TESObjectCELL;
extern void FUN_141b41ca0(BSFixedString *) throw();
extern void FUN_141b41e60(BSFixedString *) throw();
class ActionEventString : public BSFixedString {
public:
  ActionEventString() { FUN_141b41ca0(this); }
  ~ActionEventString() { FUN_141b41e60(this); }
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
  unsigned m_uFlags;
  void InitiateFlee(TESObjectREFR *from, bool once, bool knows, bool combat,
                    void *cell, TESObjectREFR *to, float fromDistance,
                    float toDistance) {
    typedef void (*Flee)(Actor *, TESObjectREFR *, bool, bool, bool, void *,
                         TESObjectREFR *, float, float);
    reinterpret_cast<Flee>((*reinterpret_cast<void ***>(this))[248])(
        this, from, once, knows, combat, cell, to, fromDistance, toDistance);
  }
  bool IsAnimationBlocked() const { return (m_uFlags >> 31) & 1; }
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
  explicit NiPointer(const Handle &h);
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
template <>
inline NiPointer<TESObjectREFR>::NiPointer(const Handle &h) : ptr(0) {
  RefManager::GetSmartPointer(h, *this);
}
class HighProcessData {
public:
  char state[0x3e4];
  float fIdleTimer;
  char idleSettings[0x410 - 0x3e8];
  void *pIdleToPlay;
  char fileData[8];
  BSFixedString LoadingDynamicIdleFilename;
  unsigned hIdleTarget;
  char idleState[0x571 - 0x42c];
  bool bPickNewIdle, bSkipVoiceEndIdleStop;
};
class AIProcess {
public:
  void AddToProcedureIndexRunning(Actor *, int) throw();
  Handle GetGenericLocation() const throw();

private:
  void ProcessFleeNonCombat_High(Actor *) throw();

public:
  void *pMiddleLow, *pMiddleHigh;
  HighProcessData *pHigh;
  char packageState[0xa8 - 0x18];
  TESBoundObject *pItemBeingUsed;
  char targetState[0xbc - 0xb0];
  Handle hTarget;
};
class TESPackage : public TESForm {
public:
  unsigned iPackFlags;
  bool HasFlag(unsigned bit) const {
    return ((unsigned char)(iPackFlags >> bit) & 1) != 0;
  }
  unsigned char cPackType;
  char conditions[0x40 - 0x25];
  class PackageTarget *pPackTarg;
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
extern float DAT_14371ace8, DAT_14371acd0;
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
  ActionEventString AnimEvent, TargetAnimEvent;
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
extern class TESPackage *FUN_140e2a710(AIProcess *self) throw();
extern bool FUN_140e6fe70(AIProcess *self, class Actor *apActor) throw();
extern bool FUN_140d89d90(Actor const *self) throw();
extern bool FUN_140d89db0(Actor const *self) throw();
extern class BGSDefaultObjectManager &FUN_14006b2a0() throw();
extern bool FUN_140f921f0(class Actor &arActor,
                          class TESActionData &arActionData,
                          class BSFixedString &arDynamicAnimationFilename,
                          bool abAllowActiveButReleasedRoots) throw();
__forceinline bool CanPlayIdle(AIProcess *process, Actor *actor) {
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

__forceinline void PlayIdle(AIProcess *process, Actor *actor) {
  const Handle invalid(DAT_1438cce04);
  RefPointer hIdleTarget;
  RefManager::GetSmartPointer(invalid, hIdleTarget);
  {
    RefPointer packageTarget;
    RefManager::GetSmartPointer(process->hTarget, packageTarget);
    hIdleTarget = packageTarget;
  }
  TESObjectREFR *target = process->pItemBeingUsed
                              ? process->pItemBeingUsed->methods->GetReference(
                                    process->pItemBeingUsed)
                              : hIdleTarget.ptr;
  if (process->pHigh->bPickNewIdle) {
    BGSDefaultObjectManager &defaults = FUN_14006b2a0();
    TESActionData action(ActionInput::Normal, actor, defaults.objects[53],
                         target, ActionInput::Data(0));
    if (FUN_140f921f0(*actor, action,
                      process->pHigh->LoadingDynamicIdleFilename, false) &&
        (action.pSequence || action.pAnimObjIdle)) {
      process->pHigh->bSkipVoiceEndIdleStop = false;
      process->pHigh->bPickNewIdle = false;
      float timer = DAT_145aa4258 ? DAT_14371ace8 : DAT_14371acd0;
      if (process->pHigh)
        process->pHigh->fIdleTimer = timer;
      process->pHigh->pIdleToPlay = 0;
      process->pHigh->hIdleTarget = DAT_1438cce04;
    } else {
      process->pHigh->bPickNewIdle = true;
    }
  }
}

class PackageTarget {
public:
  friend class AIProcess;

private:
  Handle GetTargReference() const throw();

public:
  int GetTargValue() const throw();
};
class FleePackage : public TESPackage {
public:
  void AddAvoidedRef(Handle) throw();
};
extern bool FUN_140d87240(const Actor *) throw();
extern TESObjectREFR *FUN_140e29280(AIProcess *, Actor *, bool) throw();
extern void FUN_140e2a2a0(AIProcess *, Actor *, const Handle &) throw();
extern unsigned FUN_14071a940(TESPackage *, Actor *) throw();
extern float FUN_14040f6f0(const TESObjectREFR *, const TESObjectREFR *, bool,
                           bool, bool) throw();
extern void FUN_140d892e0(Actor *, bool) throw();
extern Handle FUN_14000aac0(TESObjectREFR *) throw();
extern bool FUN_140daf7c0(const Actor *) throw();
extern void FUN_140e2a1f0(AIProcess *, bool) throw();
extern bool FUN_140e28f80(AIProcess *, Actor *, bool) throw();

// src: PC_PDB_2019 0x140e54a30
void AIProcess::ProcessFleeNonCombat_High(Actor *apActor) throw() {
  TESPackage *package = FUN_140e2a710(this);
  if (FUN_140d87240(apActor)) {
    AddToProcedureIndexRunning(apActor, 1);
    return;
  }
  RefPointer sptarget;
  RefManager::GetSmartPointer(hTarget, sptarget);
  if (!sptarget.ptr) {
    FUN_140e6fe70(this, apActor);
    RefManager::GetSmartPointer(hTarget, sptarget);
  }
  FUN_140e29280(this, apActor, false);
  PackageTarget *target = package->pPackTarg;
  if (!sptarget.ptr && target)
    FUN_140e2a2a0(this, apActor, target->GetTargReference());
  RefPointer sprefFleeTo(GetGenericLocation());
  if (!sptarget.ptr && !sprefFleeTo.ptr) {
    AddToProcedureIndexRunning(apActor, 1);
    return;
  }
  float toRadius = static_cast<float>(FUN_14071a940(package, apActor));
  float fromRadius =
      target ? static_cast<float>(target->GetTargValue()) : -1.0f;
  bool flee = sprefFleeTo.ptr
                  ? FUN_14040f6f0(apActor, sprefFleeTo.ptr, false, false,
                                  true) > toRadius * toRadius
                  : FUN_14040f6f0(apActor, sptarget.ptr, false, false, true) <
                        fromRadius * fromRadius;
  if (flee) {
    FUN_140d892e0(apActor, false);
    TESObjectREFR *from = sptarget.ptr;
    apActor->InitiateFlee(from, true, true, false, 0, sprefFleeTo.ptr,
                          fromRadius, toRadius);
    TESPackage *next = FUN_140e2a710(this);
    if (from && next && next->cPackType == 0x16)
      static_cast<FleePackage *>(next)->AddAvoidedRef(FUN_14000aac0(from));
  } else if (!FUN_140daf7c0(apActor)) {
    if (CanPlayIdle(this, apActor))
      PlayIdle(this, apActor);
  } else if (package->HasFlag(2) || package->HasFlag(1)) {
    FUN_140e2a1f0(this, true);
    AddToProcedureIndexRunning(apActor, 1);
    FUN_140e28f80(this, apActor, false);
  }
}
}   // namespace f4m_140e54a30
