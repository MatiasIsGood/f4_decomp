// src/f4staging/f4blk_140840000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <math.h>
#include <float.h>
#include <intrin.h>

// @f4 0x14084b830
namespace f4m_14084b830 {
class TESObjectCELL;

class BSFixedString;

class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}

  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
  const unsigned *Raw() const { return &this->value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
};
class Actor : public TESObjectREFR {
public:
  char actorFields[0x128 - 0xc0];
  struct Movement {
    struct Methods {
      void *previous[5];
      float (*speed)(Movement *) throw();
    } *methods;
  } movement;
  void StopMoving(float) throw();
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle DAT_1438cce04;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    ObjectManager;

struct CombatController {
  char state[0x68];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
  ActorSource Target() throw() {
    return ActorSource(spCachedTarget, ActorHandle(hTarget));
  }
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorContextChargingMovement {
public:
  char movementState[0x38];

  bool CheckMoveTarget() const throw();
};
struct ContextEntry {
  unsigned __int64 node;
  unsigned offset, size;
};
struct ContextStore {
  char *data;
  unsigned __int64 capacity;
  unsigned entryCapacity;
  union {
    ContextEntry local[4];
    ContextEntry *heap;
  };
  ContextEntry *Entries() { return entryCapacity & 0x80000000u ? local : heap; }
};
struct CombatBehaviorThread {
  char stack[0x128];
  ContextStore *context;
  unsigned index;
  char nodeState[0x24];
  CombatBehaviorController *pController;
  CombatBehaviorContextChargingMovement *Context() throw() {
    return reinterpret_cast<CombatBehaviorContextChargingMovement *>(
        context->data + context->Entries()[index].offset);
  }
  void Ascend() throw();
  void Restart() throw();
  void SetFailed(bool) throw();
  void Fail() throw() {
    SetFailed(true);
    Ascend();
  }
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
extern float DAT_145ac7a08;
struct AITimer {
  float fStartTime, fTargetTime;
  bool IsSet() const { return !(fTargetTime <= -FLT_MAX); }
  bool Elapsed() const { return DAT_145ac7a08 - fStartTime >= fTargetTime; }
  void Start(float t) {
    fStartTime = DAT_145ac7a08;
    fTargetTime = t;
  }
};
class CombatPath {
public:
  virtual ~CombatPath() throw();
  virtual void DeleteThis() throw();
  virtual void Start();
  virtual void Pause();
  virtual void Resume();
  virtual void Update() throw();
  long refs;
  unsigned flags, hActor, eState;
};
class ActionInput {
public:
  struct Data {
    float value;
    Data() throw() : value(0.0f) {}
  };
};
class CombatAnimation {
public:
  enum ANIM { AOE_ATTACK = 32 };
  CombatAnimation(Actor *, ANIM, ActionInput::Data) throw();
  ~CombatAnimation() throw();
  bool Check() throw();
  bool Execute() throw();
  bool GetEventData(const BSFixedString &, float &) throw();
  unsigned __int64 ActionData[12];
  unsigned __int64 ClipData[4];
  unsigned eState;
};

extern const BSFixedString DAT_1458d5330;
extern const float DAT_145a593f8, DAT_14371fbe0;
extern float FUN_1410aebd0(Actor *, Actor *, float &) throw();
class CombatBehaviorAnimate {
  CombatPath *spPath;
  void *spDisableActionController;
  AITimer fAnimTimer;
  CombatAnimation::ANIM eAnimation;
  ActionInput::Data ActionData;
  bool bTurnTowardTarget;

public:
  void Update() throw();
};
// src: PC_PDB_2019 0x14084b830
void CombatBehaviorAnimate::Update() throw() {
  ActorRef spattacker(
      DAT_146a8c8f0->pController->pCombatController->Attacker());
  if (fAnimTimer.IsSet()) {
    if (fAnimTimer.Elapsed())
      DAT_146a8c8f0->Ascend();
    return;
  }
  if (spPath)
    spPath->Update();
  if (bTurnTowardTarget && !DAT_146a8c8f0->Context()->CheckMoveTarget()) {
    DAT_146a8c8f0->Fail();
    return;
  }
  if (bTurnTowardTarget && spPath && spPath->eState == 6) {
    DAT_146a8c8f0->Ascend();
    return;
  }
  if (spPath && spPath->eState >= 1 && spPath->eState <= 4)
    return;
  ActorRef sptarget(DAT_146a8c8f0->pController->pCombatController->Target());
  if (!spattacker.actor || !sptarget.actor)
    return;
  if (bTurnTowardTarget) {
    float fjunk = 0;
    if (fabsf(FUN_1410aebd0(spattacker.actor, sptarget.actor, fjunk)) >
        DAT_145a593f8 * DAT_14371fbe0) {
      DAT_146a8c8f0->Restart();
      return;
    }
  }
  if (spattacker.actor->movement.methods->speed(&spattacker.actor->movement) <
      5.f) {
    CombatAnimation anim(spattacker.actor, eAnimation, ActionData);
    if (anim.Check()) {
      float ftime = 1.f;
      anim.GetEventData(DAT_1458d5330, ftime);
      anim.Execute();
      fAnimTimer.Start(ftime);
    } else
      DAT_146a8c8f0->Ascend();
  } else
    spattacker.actor->StopMoving(1.f);
}
}   // namespace f4m_14084b830
