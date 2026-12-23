// src/f4staging/f4blk_140840000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "AITimer.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x14084bcd0
namespace f4m_14084bcd0 {
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  void reset() {
    if (ptr) {
      NiPointer previous;
      previous.ptr = ptr;
      ptr = 0;
    }
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
  }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle &handle, NiPointer<Actor> &out) {
  if (handle.iBits) {
    unsigned index = handle.iBits & 0x1fffff;
    unsigned age = handle.iBits & 0x3e00000;
    HandleEntry &entry = DAT_1438cd030[index];
    out.Set(static_cast<Actor *>(entry.object));
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (out.ptr->m_uiRefCount >> 11) != index) {
      out.Set(0);
    }
  } else
    out.reset();
  return out.ptr != 0;
}
extern const ActorHandle DAT_1438cce04;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h) : direct(ptr) {
    handle.iBits = (ptr ? DAT_1438cce04 : h).iBits;
  }
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      FUN_140023870(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

class CombatController {
public:
  char state[0x68];
  ActorHandle hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
  ActorSource Target() {
    return ActorSource(spCachedTarget, ActorHandle(hTarget));
  }
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
  CombatController *GetCombatController() const { return pCombatController; }
};

struct CombatBehaviorThread {
  char executionState[0x158];
  CombatBehaviorController *pController;
  void Ascend();
  void SetFailed(bool);
  void Fail() {
    SetFailed(true);
    Ascend();
  }
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
class ActionInput {
public:
  struct Data {
    float value;
    Data() : value(0.0f) {}
  };
};
class CombatAnimation {
public:
  enum ANIM { AOE_ATTACK = 32 };
  CombatAnimation(Actor *, ANIM, ActionInput::Data);
  ~CombatAnimation();
  bool Check();
  bool GetEventData(const BSFixedString &, float &);
  unsigned __int64 ActionData[12];
  unsigned __int64 ClipData[4];
  unsigned eState;
};

struct CommandFlag {
  unsigned flags;
  explicit CommandFlag(unsigned value) : flags(value) {}
};
struct CommandOptions {
  unsigned flags;
  CommandOptions(const CommandFlag &flag) : flags(flag.flags) {}
};

class CombatDisableAimController : public NiRefObject {
public:
  char controllerState[0x30];
  // The controller address is passed unchanged to the constructor.
  CombatDisableAimController(void *, unsigned, CommandOptions);
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
struct BSPathingGoal {
  char targetState[0x3b];
  unsigned char flags;
  char movementState[0x14];
  void SetPointToFace(const NiPoint3 &, float);
};
struct BSPathingRequest {
  char start[0x48];
  BSPathingGoal Goal;
  char restrictions[0x22];
  unsigned short searchFlags;
};
class CombatPath;
template <> class NiPointer<CombatPath> {
public:
  CombatPath *ptr;
};
class CombatPath {
public:
  virtual void UnresolvedSlot0();
  virtual void UnresolvedSlot1();
  virtual void UnresolvedSlot2();
  virtual void UnresolvedSlot3();
  virtual void UnresolvedSlot4();
  virtual void UnresolvedSlot5();
  virtual void UnresolvedSlot6();
  virtual void Start();
  virtual void UnresolvedSlot8();
  virtual void UnresolvedSlot9();
  virtual void UnresolvedSlot10();
  virtual void UnresolvedSlot11();
  virtual void UnresolvedSlot12();
  virtual void UnresolvedSlot13();
  virtual void UnresolvedSlot14();
  virtual void UnresolvedSlot15();
  virtual void UnresolvedSlot16();
  virtual BSPathingRequest *GetRequest();
};
class CombatBehaviorContextChargingMovement;
class CombatBehaviorAOEAttack;
// GetContext receives the action itself because its context base begins at
// offset zero.
extern CombatBehaviorContextChargingMovement *
FUN_140872590(const CombatBehaviorAOEAttack *);
extern void FUN_1408482d0(CombatBehaviorContextChargingMovement *, Actor *);
template <class T> struct CombatFlagsT {
  T flags;
  CombatFlagsT(T f) : flags(f) {}
};
extern CombatPath *FUN_1411f7b60(Actor *, Actor *, float,
                                 CombatFlagsT<__int64>);
// The shared assignment routine takes the path member and the path returned by
// CreatePath.
extern NiPointer<CombatPath> &FUN_140863fb0(NiPointer<CombatPath> *,
                                            CombatPath *);
extern const BSFixedString DAT_1458d5368;
extern const float DAT_14371fc58, DAT_14371c2f0;
extern float DAT_145a593f8;
class CombatBehaviorAOEAttack {
public:
  NiPointer<CombatDisableAimController> spAimController;
  NiPointer<CombatPath> spPath;
  AITimer fAOEAttackTimer;
  void Enter();
};
// src: PC_PDB_2019 0x14084bcd0
void CombatBehaviorAOEAttack::Enter() {
  spAimController.Set(new CombatDisableAimController(
      DAT_146a8c8f0->pController->GetCombatController(), 6, CommandFlag(0)));
  ActorRef spattacker(
      DAT_146a8c8f0->pController->GetCombatController()->Attacker());
  ActorRef sptarget(
      DAT_146a8c8f0->pController->GetCombatController()->Target());
  if (spattacker.actor && sptarget.actor) {
    CombatAnimation attackAnim(spattacker.actor, CombatAnimation::AOE_ATTACK,
                               ActionInput::Data());
    float ftime = 0;
    if (attackAnim.Check() && attackAnim.GetEventData(DAT_1458d5368, ftime)) {
      FUN_140863fb0(&spPath, FUN_1411f7b60(spattacker.actor, sptarget.actor,
                                           DAT_14371fc58, 5));
      float tolerance = DAT_145a593f8 * DAT_14371c2f0;
      const NiPoint3 &location = sptarget.actor->data.Location;
      BSPathingGoal &facing = spPath.ptr->GetRequest()->Goal;
      facing.SetPointToFace(location, tolerance);
      BSPathingGoal &goal = spPath.ptr->GetRequest()->Goal;
      goal.flags &= ~2;
      goal.flags |= 1;
      spPath.ptr->GetRequest()->searchFlags |= 1;
      spPath.ptr->Start();
      FUN_1408482d0(FUN_140872590(this), sptarget.actor);
    } else {
      DAT_146a8c8f0->Ascend();
    }
  } else {
    DAT_146a8c8f0->Fail();
  }
}
}   // namespace f4m_14084bcd0
