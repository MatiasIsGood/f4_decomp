// src/f4staging/f4blk_141150000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x1411522f0
namespace f4m_1411522f0 {
struct HandleBase {
  virtual ~HandleBase();
  virtual void destroy();
  volatile long count;
  void release() {
    if (!(_InterlockedDecrement(&count) & 0x3ff))
      destroy();
  }
};
struct Actor {
  char objectData[0x20];
  HandleBase handle;
  char referenceAndActorState[0x100];
  unsigned movementFlags;
};

extern bool FUN_140023870(const unsigned &, Actor *&);

struct CombatState;
struct CombatController {
  char behaviorState[0x48];
  CombatState *pCombatState;
  char steering[0x18];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
struct ActorHandle {
  unsigned value;
  ActorHandle(unsigned v) : value(v) {}
  ActorHandle(const ActorHandle &h) : value(h.value) {}
  operator unsigned() const { return value; }
};
extern const ActorHandle DAT_1438cce04;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *a, const ActorHandle &h)
      : direct(a), handle(a ? DAT_1438cce04 : h) {}
};

struct ActorRef {
  Actor *held;
  Actor *actor;
  ActorRef(const ActorSource &source) : held(0) {
    if (source.handle) {
      FUN_140023870(source.handle.value, held);
      actor = held;
    } else
      actor = source.direct;
  }
};

extern float DAT_145ac7a08;
extern SettingT<GameSettingCollection>
    fCombatFlyingAttackTargetDistanceThreshold;
void FUN_1410c7fd0(CombatBehaviorThread *, bool);
void FUN_1410c7be0(CombatBehaviorThread *);
class CombatPath {
public:
  virtual ~CombatPath();
  virtual void DeleteThis();
  virtual void Start();
  virtual void Pause();
  virtual void Resume();
  virtual void Update();
  long references;
  unsigned flags, hActor, eState;
  bool Running() const { return eState >= 1 && eState <= 4; }
};
template <class T> class NiPointer {
public:
  T *ptr;
  void Reset() {
    if (ptr) {
      T *old = ptr;
      ptr = 0;
      if (old && !_InterlockedDecrement(&old->references))
        old->DeleteThis();
    }
  }
};
struct AITimer {
  float fStartTime, fTargetTime;
  void Start(float interval) {
    fStartTime = DAT_145ac7a08;
    fTargetTime = interval;
  }
};

struct CombatTargetSelectorFixed {
  char selectorState[0x20];
  unsigned flags;
  bool Valid() const { return (flags & 2) == 0; }
};
struct CombatDisableActionController;
float FUN_1410b6b10(Actor *, const NiPoint3 *);
static inline bool InAttackRange(Actor *actor, const NiPoint3 &position) {
  float threshold = fCombatFlyingAttackTargetDistanceThreshold.uValue.f;
  float distance = FUN_1410b6b10(actor, &position);
  return !(distance > threshold * threshold);
}
class CombatBehaviorFlyingAttack {
public:
  NiPointer<CombatPath> spPath;
  NiPointer<CombatTargetSelectorFixed> spTargetSelector;
  NiPointer<CombatDisableActionController> spDisableActionController;
  NiPoint3 TargetLocation;
  AITimer CheckTargetTimer;
  void Update();
};

// src: PC_PDB_2019 0x1411522f0
void CombatBehaviorFlyingAttack::Update() {
  if (spPath.ptr) {
    spPath.ptr->Update();
    if (spPath.ptr->eState == 6) {
      CombatBehaviorThread *thread = DAT_146a8c8f0;
      FUN_1410c7fd0(thread, true);
      FUN_1410c7be0(thread);
    } else if (!spPath.ptr->Running()) {
      spPath.Reset();
    } else {
      if (DAT_145ac7a08 - CheckTargetTimer.fStartTime >=
          CheckTargetTimer.fTargetTime) {
        CombatController *state = DAT_146a8c8f0->pController->pCombatController;
        ActorRef sptarget(
            ActorSource(state->spCachedTarget, ActorHandle(state->hTarget)));
        Actor *retained = sptarget.held;

        if (!spTargetSelector.ptr->Valid() ||
            !InAttackRange(sptarget.actor, TargetLocation)) {
          FUN_1410c7be0(DAT_146a8c8f0);
        }
        CheckTargetTimer.Start(0.5f);
        if (retained)
          retained->handle.release();
      }
    }
  } else {
    CombatController *state = DAT_146a8c8f0->pController->pCombatController;
    ActorRef spattacker(
        ActorSource(state->spCachedAttacker, ActorHandle(state->hAttacker)));
    Actor *retained = spattacker.held;
    if ((spattacker.actor->movementFlags & 0x1c000) != 0x18000)
      FUN_1410c7be0(DAT_146a8c8f0);
    if (retained)
      retained->handle.release();
  }
}
}   // namespace f4m_1411522f0
