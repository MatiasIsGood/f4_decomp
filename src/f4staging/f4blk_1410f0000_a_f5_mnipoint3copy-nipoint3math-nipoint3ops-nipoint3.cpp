// src/f4staging/f4blk_1410f0000_a_f5_mnipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AITimer.h"
#include "Actor.h"
#include "NiPoint3.h"

// @f4 0x1410fa710
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1410fa710 {
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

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
  ActorSource(Actor *ptr, ActorHandle h) : direct(ptr) {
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

class CombatInventory {
public:
  char inventoryState[0x1b4];
  float reach;
};
class CombatState {
public:
  char trackingState[0x22];
  bool melee;
};
template <class T> class CombatFlagsT;
class CombatController {
public:
  bool CheckStraightPath(NiPoint3 &, float, float, CombatFlagsT<int>) const;
  char controllerState[0x48];
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  char controllerLinks[0x10];
  ActorHandle hAttacker, hTarget;
  char updateState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
class CombatRange {
public:
  float min, max;
};

class CombatBehaviorController {
public:
  char behaviorState[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  void SetFailed(bool);
  void Ascend();
  char frameState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
static inline CombatController *CurrentController() {
  return DAT_146a8c8f0->pController->pCombatController;
}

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
  enum SPEED : int;
  enum DIRECTION : int;
  static float CalculateSpeed(Actor *, SPEED, DIRECTION);
};
class CombatBehaviorBackoff {
public:
  NiPointer<CombatPath> spPath;
  AITimer CheckPathTimer;
  void Enter();
};
extern float DAT_145ad8fe4, DAT_14371ea10, DAT_145ac7a08;
class CombatUtilities {
public:
  static bool IsActorMovingAway(Actor *, Actor *);
};
// Both actor queries take the attacker as their first argument.
extern bool FUN_140d89f00(const Actor *);
extern bool FUN_140dab700(const Actor *, const NiPoint3 &, float);
class CombatAIFormulas {
public:
  static void CalcAdvanceRanges(Actor *, Actor *, CombatRange &);
};

template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT(T v) : bits(v) {}
};

class CombatPathUtilities {
public:
  static CombatPath *CreateStraightPath(Actor *, const NiPoint3 &, float,
                                        CombatFlagsT<__int64>);
};
// The shared assignment takes the path member and the result of
// CreateStraightPath.
extern NiPointer<CombatPath> &FUN_140863fb0(NiPointer<CombatPath> *,
                                            CombatPath *);

// src: PC_PDB_2019 0x1410fa710
void CombatBehaviorBackoff::Enter() {
  CombatController *controller = CurrentController();
  ActorRef spattacker(
      ActorSource(controller->spCachedAttacker, controller->hAttacker));
  controller = CurrentController();
  ActorRef sptarget(
      ActorSource(controller->spCachedTarget, controller->hTarget));
  Actor *attacker = spattacker.actor;
  Actor *target = sptarget.actor;
  const NiPoint3 &targetPos = target->data.Location;

  if (!CombatUtilities::IsActorMovingAway(target, attacker) &&
      !FUN_140d89f00(attacker) &&
      FUN_140dab700(attacker, targetPos, DAT_145ad8fe4) &&
      CurrentController()->pCombatState->melee) {
    float reach = CurrentController()->pCombatInventory->reach;
    CombatRange advanceRanges = {0, 0};
    CombatAIFormulas::CalcAdvanceRanges(attacker, target, advanceRanges);
    NiPoint3 pos = attacker->data.Location;
    NiPoint3 vec = pos - targetPos;
    reach += advanceRanges.min;
    float threshold = DAT_14371ea10 * reach;
    if (vec.x * vec.x + vec.y * vec.y + vec.z * vec.z < threshold * threshold) {
      reach -= vec.UnitizeGetLength();
      NiPoint3 offset;
      NiPoint3 destination;
      offset.x = vec.x * reach;
      offset.y = vec.y * reach;
      offset.z = vec.z * reach;
      destination.x = pos.x + offset.x;
      destination.y = pos.y + offset.y;
      destination.z = pos.z + offset.z;
      float speed = CombatPath::CalculateSpeed(
          attacker, static_cast<CombatPath::SPEED>(2),
          static_cast<CombatPath::DIRECTION>(1));
      if (CurrentController()->CheckStraightPath(destination, speed, 64.f, 1)) {
        FUN_140863fb0(&spPath, CombatPathUtilities::CreateStraightPath(
                                   attacker, destination, -1.f, 2));
        spPath.ptr->Start();
        CheckPathTimer.fStartTime = DAT_145ac7a08;
        CheckPathTimer.fTargetTime = .1f;
      }
    }
  }
  if (!spPath.ptr) {
    CombatBehaviorThread *thread = DAT_146a8c8f0;
    thread->SetFailed(true);
    thread->Ascend();
  }
}
}   // namespace f4m_1410fa710
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
