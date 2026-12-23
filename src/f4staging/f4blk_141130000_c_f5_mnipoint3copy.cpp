// src/f4staging/f4blk_141130000_c_f5_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "Actor.h"
#include "AITimer.h"

// @f4 0x14113c060
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECT_CTOR_SPECIAL_MEMBERS")
namespace f4m_14113c060 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIREFOBJECT_CTOR_SPECIAL_MEMBERS


template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(T *p) {
    if (p)
      p->IncRefCount();
    ptr = p;
  }
  NiPointer(const NiPointer &o) {
    T *p = o.ptr;
    if (p)
      p->IncRefCount();
    ptr = p;
  }
  void Release(T *p) { if (p) p->DecRefCount(); }
  ~NiPointer() { Release(ptr); }
  NiPointer &operator=(T *p) {
    if (ptr != p) {
      T *old = ptr;
      if (p)
        p->IncRefCount();
      ptr = p;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<Actor *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.ptr->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}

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
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      FUN_140023870(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};


extern float DAT_145ac7a08, DAT_143722d30, DAT_143722d48;
extern const float DAT_142c4b1b4;
extern bool FUN_14040f230(const TESObjectREFR *);
extern float FUN_1410b6a90(const TESObjectREFR *, const TESObjectREFR *);
extern bool FUN_140d719e0(const Actor *);
extern void FUN_14113a900(class CombatPath *, float);
class CombatController {
public:
  char state[0x68];
  ActorHandle hAttacker, hTarget;
  char updateState[0x178 - 0x70];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char state[0x158];
  CombatBehaviorController *pController;
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
inline CombatController *CurrentController() {
  return DAT_146a8c8f0->pController->pCombatController;
}
template <class T> class CombatFlagsT {
public:
  T flags;
};

struct PathState {
  char pathData[0xba];
  unsigned short pathFlags;
  char movementData[0x20];
  unsigned char movementFlags;
};
class CombatPath : public NiRefObject {
public:
  virtual void vf2();
  virtual void vf3();
  virtual void vf4();
  virtual void vf5();
  virtual void vf6();
  virtual void Start();
  virtual void vf8();
  virtual void vf9();
  virtual void vf10();
  virtual void vf11();
  virtual void vf12();
  virtual void vf13();
  virtual void vf14();
  virtual void vf15();
  virtual void vf16();
  virtual PathState *GetState();
};
struct CombatPathingSearchPolicyStandard {
  void *pState, *pRequest;
  bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
  CombatPathingSearchPolicyStandard()
      : pState(0), pRequest(0), bBackwardSearch(false), bLargeActor(false), bCanWalk(true),
        bCanSwim(false), bCanFloat(false) {}
};
class CombatPathingRequest {
public:
  // Slot zero receives the free-storage flag after the final release.
  virtual void *ScalarDeletingDestructor(unsigned flags);
  long refs;
};
template<class T> struct BSTSmartPointerIntrusiveRefCount {
  static void Release(T *const &value) {
    if (value && !_InterlockedDecrement(&value->refs))
      value->ScalarDeletingDestructor(1);
  }
};
template <class T, template<class> class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    Policy<T>::Release(ptr);
  }
};
template <class T> struct CombatPathRequest {
  BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> spRequest;
};
template <class Goal, class Search = CombatPathingSearchPolicyStandard> class CombatPathRequestGeneric : CombatPathRequest<CombatPathingRequest> {
public:
  Goal GoalData;
  Search SearchData;
  CombatPathRequestGeneric(const Goal &goal, const Search &search)
      : GoalData(goal), SearchData(search) {}
};
struct CombatPathingGoalPolicy {
  class CombatPathingSearch *pSearch;
  CombatPathingGoalPolicy() : pSearch(0) {}
};
struct CombatPathingGoalPolicyFlee : CombatPathingGoalPolicy {
  NiPoint3 TargetLocation;
  float fFleeDistance;
  CombatPathingGoalPolicyFlee(const NiPoint3 &target, float distance)
      : TargetLocation(target), fFleeDistance(distance) {}
};
struct CombatPathDestinationNone {};
typedef CombatPathRequestGeneric<CombatPathingGoalPolicyFlee> FleeRequest;
extern CombatPath *FUN_141140750(Actor *, const FleeRequest &,
                                 const CombatPathDestinationNone &,
                                 CombatFlagsT<__int64>);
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
  enum PRIORITY { FleePriority = 5 };
  virtual void vf2();
  virtual void vf3();
  virtual void vf4();
  virtual void vf5();
  virtual void vf6();
  virtual void vf7();
  virtual void vf8();
  virtual void vf9();
  virtual void vf10();
  virtual void vf11();
  virtual void vf12();
  virtual void Update();
  char command[0x24];
  unsigned Flags;
  AITimer UpdateTimer;
  bool IsClear(unsigned bit) const { return ((~(Flags >> bit)) & 1) != 0; }
  // The constructor takes the current controller as an opaque pointer.
  CombatDisableAimController(void *, unsigned, CommandOptions);
  // Allocation failure skips the constructor.
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
class CombatBehaviorFleeBase {
public:
  NiPointer<CombatPath> spPath;
  NiPointer<CombatDisableAimController> spAim;
};
class CombatBehaviorFlee : public CombatBehaviorFleeBase {
public:
  float fAvoidNodeCost;
  void Enter();
};

// src: PC_PDB_2019 0x14113c060
void CombatBehaviorFlee::Enter() {
  CombatController *state = CurrentController();
  ActorRef spattacker(
      ActorSource(state->spCachedAttacker, ActorHandle(state->hAttacker)));
  state = CurrentController();
  ActorRef sptarget(
      ActorSource(state->spCachedTarget, ActorHandle(state->hTarget)));
  float range = FUN_14040f230(spattacker.actor) ? DAT_143722d30 : DAT_143722d48;
  float dist2 = FUN_1410b6a90(spattacker.actor, sptarget.actor);
  if (dist2 > range * range * DAT_142c4b1b4) {
    DAT_146a8c8f0->Ascend();
  } else {
    CombatPathingGoalPolicyFlee fleePolicy(sptarget.actor->data.Location,
                                           sqrtf(dist2) + range);
    CombatPathDestinationNone destination;
    CombatFlagsT<__int64> parameters = {7};
    CombatPath *path = FUN_141140750(
        spattacker.actor, FleeRequest(fleePolicy, CombatPathingSearchPolicyStandard()),
        destination, parameters);
    spPath = path;
    FUN_14113a900(spPath.ptr, fAvoidNodeCost);
    spPath.ptr->GetState()->pathFlags |= 1;
    CombatPath *fleePath = spPath.ptr;
    bool walk = FUN_140d719e0(spattacker.actor);
    PathState *movement = fleePath->GetState();
    if (walk)
      movement->movementFlags |= 2;
    else
      movement->movementFlags &= ~2;
    spPath.ptr->Start();
    spAim = new CombatDisableAimController(
        CurrentController(), CombatDisableAimController::FleePriority,
        CommandFlag(0));
    CombatDisableAimController *aim = spAim.ptr;
    if (DAT_145ac7a08 - aim->UpdateTimer.fStartTime >=
            aim->UpdateTimer.fTargetTime &&
        aim->IsClear(1))
      aim->Update();
  }
}
}   // namespace f4m_14113c060
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECT_CTOR_SPECIAL_MEMBERS")
