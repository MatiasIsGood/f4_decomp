// src/f4staging/f4blk_141180000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include "Actor.h"
#include "AITimer.h"

// @f4 0x14118c350
namespace f4m_14118c350 {
extern const float DAT_142c4b1f4;
extern float DAT_14371eed8;
extern float DAT_145ac7a08;
extern unsigned DAT_145ad9e48;

extern void FUN_14089ed60(void* controller);

// src: PDB 1.10.155 (CombatBehaviorCrouch::CrouchTimer, AITimer)
struct CombatBehaviorCrouch
{
    float fTimer;
    float fTargetTime;
};

// src: PDB 1.10.155
struct CombatControllerSlot
{
    char pad0[0x68];
    void* controller;
};

// src: PDB 1.10.155
struct CrouchTimerEntry
{
    unsigned pad0;
    unsigned pad4;
    unsigned offset;
    unsigned padC;
};

union EntryStorage
{
    CrouchTimerEntry* external;
    CrouchTimerEntry inlineEntries[1];
};

// src: PDB 1.10.155
struct CombatTimerArray
{
    void* base;
    char pad8[8];
    unsigned flags;
    char pad14[4];
    EntryStorage storage;
};

// src: PDB 1.10.155
struct ThreadCombatState
{
    char pad0[0x128];
    CombatTimerArray* timerArray;
    unsigned timerIndex;
    char pad134[0x24];
    CombatControllerSlot* controllerSlot;
};

// The per-thread combat state pointer.
extern __declspec(thread) ThreadCombatState* DAT_146a8c8f0;

// src: PDB 1.10.155 (AITimer value written to the restriction timer)
struct TimerValue
{
    float fTimer;
    float fTargetTime;
};

void FUN_14118c350(CombatBehaviorCrouch* self) // src: PDB 1.10.155 (CombatBehaviorCrouch::Exit)
{
    if (self->fTargetTime > -FLT_MAX)
    {
        FUN_14089ed60(DAT_146a8c8f0->controllerSlot->controller);

        TimerValue value;
        value.fTimer = DAT_145ac7a08;
        value.fTargetTime = DAT_14371eed8;

        CombatTimerArray* timers = DAT_146a8c8f0->timerArray;
        CrouchTimerEntry* entries;
        if (timers->flags & 0x80000000u)
            entries = timers->storage.inlineEntries;
        else
            entries = timers->storage.external;

        unsigned targetOffset = entries[DAT_146a8c8f0->timerIndex].offset;
        unsigned char* destination = (unsigned char*)timers->base + DAT_145ad9e48 + targetOffset;
        *(__int64*)destination = *(__int64*)&value;
    }
}
}   // namespace f4m_14118c350

// @f4 0x14118c450
namespace f4m_14118c450 {
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
extern bool FUN_140023870(const ActorHandle &, NiPointer<Actor> &);
extern const ActorHandle DAT_1438cce04;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h) : direct(ptr), handle() {
    handle.iBits = (ptr ? DAT_1438cce04 : h).iBits;
  }
};

struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  void Resolve(const ActorSource &source) {
    if (source.handle.iBits) {
      FUN_140023870(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

struct CombatState {
  char detectionState[0x27];
  bool bTarget360LOS;
  char lastLocations[0x20];
  AITimeStamp fTargetLastSeenTimeStamp;
  AITimeStamp LastSeen() const { return fTargetLastSeenTimeStamp; }
};

struct CombatAimController {
  char aimState[0x34];
  unsigned Flags;
  bool CheckFlag(unsigned bit) const { return ((Flags >> bit) & 1) != 0; }
};

class CombatController {
public:
  char behaviorState[0x48];
  CombatState *pCombatState;
  void *pCombatInventory, *pCombatBlackboard, *pBehaviorController;
  ActorHandle hAttacker, hTarget;
  char inventoryAndStance[0x40];
  CombatAimController *pActiveAimController;
  char behaviorStateAfterAim[0xc0];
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
class CombatBehaviorContextRangedMovement;
extern CombatBehaviorContextRangedMovement *FUN_141194d00(void *);
extern bool FUN_14118b300(CombatBehaviorContextRangedMovement *);
extern float FUN_1410b6a90(const TESObjectREFR *, const TESObjectREFR *);
extern void FUN_1410c7be0(CombatBehaviorThread *);
extern float DAT_145ac7a08, DAT_14371ef20, DAT_14371ef38, DAT_14371ef08;

// Q14: Keep the source and result together for the duration of the distance check.
struct TargetLookup {
  ActorRef result;
  ActorSource source;
  TargetLookup(CombatController *controller)
      : source(controller->spCachedTarget, ActorHandle(controller->hTarget)) {}
};

static inline bool TooClose(const ActorSource &attacker,
                            TargetLookup &&target, float range) {
  // Both temporary references are released before the distance call.
  Actor *actor = attacker.direct;
  ActorRef &targetRef = target.result;
  targetRef.Resolve(target.source);
  if (targetRef.held.ptr) {
    targetRef.held.ptr->DecRefCount();
    actor = attacker.direct;
  }

  ActorRef attackerRef;
  if (attacker.handle.iBits) {
    FUN_140023870(attacker.handle, attackerRef.held);
    attackerRef.actor = attackerRef.held.ptr;
    actor = attackerRef.actor;
    if (actor) {
      actor->DecRefCount();
      actor = attackerRef.actor;
    }
  }
  return FUN_1410b6a90(actor, targetRef.actor) < range * range;
}
static inline ActorSource Attacker(CombatController *s) {
  return ActorSource(s->spCachedAttacker, ActorHandle(s->hAttacker));
}
class CombatBehaviorCheckRangedTarget {
public:
  AITimer UpdateTimer;
  void Update();
};

// src: PC_PDB_2019 0x14118c450
void CombatBehaviorCheckRangedTarget::Update() {
  if (DAT_145ac7a08 - UpdateTimer.fStartTime >= UpdateTimer.fTargetTime) {
    CombatController *controller =
        DAT_146a8c8f0->pController->pCombatController;
    if (controller->pActiveAimController &&
        controller->pActiveAimController->CheckFlag(5)) {
      FUN_1410c7be0(DAT_146a8c8f0);
    } else if (DAT_145ac7a08 - controller->pCombatState->LastSeen().fTimeStamp >
               DAT_14371ef20) {
      FUN_1410c7be0(DAT_146a8c8f0);
    } else if (FUN_14118b300(FUN_141194d00(this))) {
      FUN_1410c7be0(DAT_146a8c8f0);
    } else if (!controller->pCombatState->bTarget360LOS) {
      float range = DAT_14371ef38;
      CombatController *current = DAT_146a8c8f0->pController->pCombatController;
      if (TooClose(Attacker(current), TargetLookup(current), range))
        FUN_1410c7be0(DAT_146a8c8f0);
    }
    float interval = DAT_14371ef08;
    UpdateTimer.fStartTime = DAT_145ac7a08;
    UpdateTimer.fTargetTime = interval;
  }
}
}   // namespace f4m_14118c450
