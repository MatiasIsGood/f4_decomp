// src/f4staging/f4blk_140e30000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140e37930
namespace f4m_140e37930 {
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
class ExtraDataList;
struct NiAVObject { char objectState[0xbc]; float worldBoundRadius; };
struct TESRace { char raceData[0x1ac]; int size; };
class Actor : public TESObjectREFR {
public:
  char referenceData[0x100 - 0x30];
  ExtraDataList* extraList;
  char animationState[0x128 - 0x108];
  ActorState state;
  char animationData[0x2d0 - 0x138];
  unsigned boolBits;
  char processState[0x418 - 0x2d4];
  TESRace* pRace;
  char visibility[0x484 - 0x420];
  unsigned nVisFlags;
  bool IsAnimationBlocked() const { return (boolBits >> 31) & 1; }
  NiAVObject* Get3D() const {
    typedef NiAVObject* (*Getter)(const Actor*);
    return reinterpret_cast<Getter>((*reinterpret_cast<void***>(const_cast<Actor*>(this)))[140])(this);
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
  char state[0x344];
  float fDistanceSqFromPlayer;
  char idleTimers[0x3e4 - 0x348];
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
  public:
  void RandomlyPlaySpecialIdles(Actor *);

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
  char packageData[0x48 - 0x25];
  void* pIdleCollection;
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

extern class TESPackage *FUN_140e2a710(AIProcess *self) throw();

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

__forceinline void PlaySpecialIdle(AIProcess *process, Actor *actor) {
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
    TESActionData action(ActionInput::Normal, actor, defaults.objects[53],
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

class PlayerCamera;
extern PlayerCamera* DAT_1458ceb28;
extern float DAT_145ac7444, DAT_143845850, DAT_143845854, DAT_14371b8d0, DAT_14371b8e8;
extern unsigned DAT_145ac7950;
extern __int64 DAT_145ac7940, DAT_145ac7948;
extern bool FUN_140daf800(const Actor*) throw();
extern bool FUN_140db86e0(const Actor*) throw();
extern unsigned* FUN_140e75370(AIProcess*, unsigned*) throw();
extern bool FUN_14124e7f0(const PlayerCamera*, unsigned) throw();
extern __int64 FUN_141b158f0() throw();
extern TESPackage* FUN_14008b6a0(const ExtraDataList*) throw();
extern bool FUN_140d728a0(Actor*) throw();

// src: PC_PDB_2019 0x140e37930
void AIProcess::RandomlyPlaySpecialIdles(Actor* apActor) {
  if (!pHigh || !(DAT_145ac7444 > 0) || !apActor ||
      (FUN_140daf800(apActor) && !FUN_140db86e0(apActor)) ||
      !apActor->Get3D() || (apActor->nVisFlags & 7) != 7) return;
  unsigned furniture;
  if ((!apActor->state.GetSitSleepState() && *FUN_140e75370(this, &furniture) != DAT_1438cce04) ||
      apActor->state.GetSitSleepState() == 7 ||
      (apActor == DAT_145aa4388 && !FUN_14124e7f0(DAT_1458ceb28, 1))) return;
  if (!(DAT_145ac7950 & 1)) {
    DAT_145ac7950 |= 1;
    DAT_145ac7940 = 0;
    DAT_145ac7948 = 0;
  }
  DAT_145ac7940 = FUN_141b158f0();
  DAT_145ac7948 = static_cast<__int64>(DAT_143845850 * 100.0f);
  float distance = apActor->Get3D()->worldBoundRadius * 0.015625f * DAT_14371b8d0;
  if (apActor->pRace && apActor->pRace->size >= 2) distance *= DAT_14371b8e8;
  if (!pHigh->currentIdle && distance * distance >= pHigh->fDistanceSqFromPlayer) {
    TESPackage* package = FUN_140e2a710(this);
    if (package && package->type == 0x1c) package = FUN_14008b6a0(apActor->extraList);
    if ((!package || (!package->pIdleCollection && package->type != 0x1a)) &&
        !FUN_140d728a0(apActor) && !apActor->IsAnimationBlocked() && CanPlayIdle(this, apActor))
      PlaySpecialIdle(this, apActor);
  }
  float elapsed = static_cast<float>(FUN_141b158f0() - DAT_145ac7940) * DAT_143845854;
  DAT_145ac7444 -= elapsed;
}
}   // namespace f4m_140e37930
