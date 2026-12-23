// src/f4staging/f4blk_1411b0000_b_o2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x1411bb8b0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1411bb8b0 {
#define NIPOINT3_SPECIAL_MEMBERS
struct HandleBase {
  virtual ~HandleBase();
  virtual void destroy();
  volatile long count;
  void release() {
    if (!(_InterlockedDecrement(&count) & 0x3ff))
      destroy();
  }
};

class ActorStance {
public:
    unsigned char stance, weapon, direction;
    enum Stance { Standing, Cover = 4 }; Stance GetStance() const { return static_cast<Stance>(stance); } static bool IsCover(int value) { return value >= Cover; }
};
struct EmptyPredicate {};
struct HasItemClosure {
  EmptyPredicate *pPredicate;
};
struct ForEachEquippedShim {
  HasItemClosure *pFunctor;
};
class AIProcess {
public:
  int FUN_1411c81c0(unsigned char, ForEachEquippedShim &);
  __forceinline int ForEachEquippedItem(unsigned char type, HasItemClosure functor) {
    ForEachEquippedShim shim = {&functor};
    return FUN_1411c81c0(type, shim);
  }
};

enum ACTOR_STANCE_LOCATION { STANCE_LOCATION_AIM };
class Actor {
public:
  char objectData[0x20];
  HandleBase handle;
  char referenceData[0xa0];
  NiPoint3 position;
  char actorState[0x224];
  AIProcess *pCurrentProcess;
  ActorStance GetFullStance() const;
  NiPoint3 &GetActorRotation(NiPoint3 &) const;
  bool GetStanceLocation(ACTOR_STANCE_LOCATION, const ActorStance &, const NiPoint3 &, const NiPoint3 &, NiPoint3 &) const;
  bool IsPointInAimCone(const NiPoint3 &, float) const;
};


struct CombatState {
  char targetState[0x22];
  bool bTargetKnown;
};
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

extern bool FUN_140023870(const ActorHandle &, Actor *&);

struct ActorRef {
  Actor *held;
  Actor *actor;
  ActorRef() : held(0) {}
  ActorRef(const ActorSource &source, Actor *&value, Actor *&result) {
    value = 0;
    held = 0;
    Resolve(source, value, result);
  }
  void Set(const ActorSource &source, Actor *&value, Actor *&result) {
    value = 0;
    Resolve(source, value, result);
  }
  void Resolve(const ActorSource &source, Actor *&value, Actor *&result) {
    if (source.handle) {
      FUN_140023870(source.handle, held);
      value = held;
      result = value;
      actor = value;
    } else {
      result = source.direct;
      actor = source.direct;
    }
  }
};

class CombatCoverEdge {
public:
  char edgeData[88];
};
struct CombatCoverLocation {
  char referenceState[16];
  CombatCoverEdge CoverEdge;
  char CoverEdgeSegment[24];
  NiPoint3 CoverLocation, AttackLocation;
};
extern NiPoint3 DAT_145c08da0;
extern float DAT_145ada1f8;
extern const float DAT_1437213f8, DAT_143721428;
class CombatCoverUtilities {
public:
  static bool CheckCoverAngle(const CombatCoverEdge &, const NiPoint3 &, const NiPoint3 &, bool, unsigned, float);
};
class CombatBehaviorContextCover {
public:
  CombatCoverLocation *spCoverLocation;
  void *spSuppressiveFireBehavior;
  float UpdateTimer[2], fEnteredCoverTimeStamp, fAttackedFromCoverTimeStamp;
  unsigned char ucAttackFromCoverFailedCount;
  bool bAttackLocationThreatened, bAttackLocationInvalid;
  bool UpdateCoverLocationData();
};

// src: PC_PDB_2019 0x1411bb8b0
bool CombatBehaviorContextCover::UpdateCoverLocationData() {
  bAttackLocationThreatened = bAttackLocationInvalid = false;
  if (spCoverLocation) {
    CombatController *controller = DAT_146a8c8f0->pController->pCombatController;
    Actor *heldAttacker;
    Actor *attacker;
    ActorRef spattacker(ActorSource(controller->spCachedAttacker, ActorHandle(controller->hAttacker)), heldAttacker, attacker);
    // Q14: sptarget is default-constructed before the controller is read again (the held = 0 store
    // comes first in the game); heldX/X are the register copies that the releases below use.
    ActorRef sptarget;
    controller = DAT_146a8c8f0->pController->pCombatController;
    Actor *heldTarget;
    Actor *target;
    sptarget.Set(ActorSource(controller->spCachedTarget, ActorHandle(controller->hTarget)), heldTarget, target);
    ActorStance stance = attacker->GetFullStance();
    if (!CombatCoverUtilities::CheckCoverAngle(spCoverLocation->CoverEdge, spCoverLocation->AttackLocation, target->position, stance.GetStance() >= ActorStance::Cover, stance.direction == 0, DAT_145ada1f8 * DAT_1437213f8))
        bAttackLocationInvalid = true;
    EmptyPredicate predicate = {};
    HasItemClosure closure = {&predicate};
    if (!target->pCurrentProcess->ForEachEquippedItem(43, closure)) {
        ActorStance attackStance = {stance.stance, 1, stance.direction};
        NiPoint3 attackLocation(DAT_145c08da0.x, DAT_145c08da0.y, DAT_145c08da0.z);
        NiPoint3 actorRotation(DAT_145c08da0.x, DAT_145c08da0.y, DAT_145c08da0.z);
        if (!attacker->GetStanceLocation(STANCE_LOCATION_AIM, attackStance, attacker->position, attacker->GetActorRotation(actorRotation), attackLocation)) {
            attackLocation.x = spCoverLocation->AttackLocation.x;
            attackLocation.y = spCoverLocation->AttackLocation.y;
            attackLocation.z = spCoverLocation->AttackLocation.z;
        }
        if (target->IsPointInAimCone(attackLocation, DAT_145ada1f8 * DAT_143721428))
            bAttackLocationThreatened = true;
    }
    if (heldTarget) {
        heldTarget->handle.release();
        heldAttacker = spattacker.held;
    }
    if (heldAttacker)
        heldAttacker->handle.release();
  }
  return true;
}
}   // namespace f4m_1411bb8b0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
