// src/f4staging/f4blk_141190000_9_f4_mnirefobjectdecref.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIREFOBJECTDECREF_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AITimer.h"
#include "Actor.h"
#include <new>

// @f4 0x141199a10
#pragma push_macro("NIREFOBJECTDECREF_SPECIAL_MEMBERS")
namespace f4m_141199a10 {
#define NIREFOBJECTDECREF_SPECIAL_MEMBERS

static inline bool inCover(const Actor &state) {
  return state.nStance - 2u <= 3;
}
static inline bool exitingCover(const ActorState *state) {
  return (state->nStance - 2u <= 3) && ((state->nGunState - 6u) & ~2u) == 0;
}
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  T *operator->() const { return ptr; }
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
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle &handle, NiPointer<Actor> &out) {
  if (handle.iBits) {
    unsigned index = handle.iBits & 0x1fffff;
    unsigned age = handle.iBits & 0x3e00000;
    HandleEntry &entry = DAT_1438cd030[index];
    out = static_cast<Actor *>(entry.object);
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
      out = 0;
    }
  } else
    out = 0;
  return out.ptr != 0;
}

// A by-value copy gives the selected handle its own storage.
struct ActorHandleCopy {
  ActorHandle id;
  ActorHandleCopy(const ActorHandle &h) : id(h) {}
  ActorHandleCopy(const ActorHandleCopy &h) : id(h.id) {}
};
extern const ActorHandleCopy DAT_1438cce04;
struct ActorSource {
  Actor *direct;
  ActorHandleCopy handle;
  ActorSource(ActorHandleCopy h, Actor *ptr)
      : direct(ptr), handle(!ptr ? h : DAT_1438cce04) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.id.iBits) {
      FUN_140023870(source.handle.id, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

class CombatGroup;
class CombatController {
public:
  char state[0x40];
  CombatGroup *pCombatGroup;
  char state2[0x68 - 0x48];
  ActorHandle hAttacker, hTarget;
  char updateState[0x178 - 0x70];
  Actor *spCachedAttacker, *spCachedTarget;
};
class CombatBehaviorController {
public:
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
  CombatController *GetCombatController() const {
    return pController->pCombatController;
  }
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;

class CombatPath : public NiRefObject {
public:
  ActorHandle actorHandle;
  unsigned eState;
  int eLastState;
  bool moving() const {
    return eState == 1 || eState == 3 || eState == 7 || eState == 9;
  }
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void Update();
  virtual void slot6();
  virtual void Repath();
};
class CombatCoverSearchResult : public NiRefObject {};
class CombatCoverLocation {
public:
  char location[0xac];
  unsigned flags;
  bool test(unsigned bit) const { return (flags >> bit) & 1; }
};
extern void *FUN_1400030d0(size_t);
class CombatAimController {};
class CombatPathController {};
class CombatCoverSearch;
class CombatEnterCoverPathController : public CombatPathController {
  char controllerData[0x40];

public:
  void *operator new(size_t size) { return FUN_1400030d0(size); }
  CombatEnterCoverPathController(CombatCoverLocation *, float, float, float,
                                 float);
};
struct CommandOptions {
  unsigned bits;
  CommandOptions(unsigned flags) : bits(flags) {}
};
class CombatDisableAimController : public CombatAimController {
  char controllerData[0x40];

public:
  void *operator new(size_t size) { return FUN_1400030d0(size); }
  CombatDisableAimController(void *, unsigned, CommandOptions);
};

extern bool FUN_14100b600(CombatCoverSearchResult *,
                          NiPointer<CombatCoverLocation> &);
extern void FUN_1410129d0(CombatEnterCoverPathController *,
                          CombatAimController *);
extern void FUN_1411da5e0(CombatPath *, CombatPathController *);
extern void FUN_1410c7fd0(CombatBehaviorThread *, bool);
extern void FUN_1410c7be0(CombatBehaviorThread *);
extern bool FUN_141011920(Actor *);
extern float FUN_141b12e50(float, float);
extern float DAT_145ac7a08, DAT_143723f60, DAT_143723f78, DAT_143723f90,
    DAT_143723fa8;
extern const float DAT_142c4b1f4;
class CombatBehaviorSearchTakeCover {
public:
  NiPointer<CombatPath> spPath;
  NiPointer<CombatCoverSearch> spCoverSearch;
  NiPointer<CombatCoverSearchResult> spCoverSearchResult;
  NiPointer<CombatCoverLocation> spCoverLocation;
  NiPointer<CombatAimController> spAimController;
  AITimer WaitTimer;
  void Update();
};
// src: PC_PDB_2019 0x141199a10
void CombatBehaviorSearchTakeCover::Update() {
  if (spPath.ptr) {
    spPath->Update();
    CombatPath *path = spPath.ptr;
    if (path->eState == 6) {
      CombatBehaviorThread *thread = DAT_146a8c8f0;
      FUN_1410c7fd0(thread, true);
      FUN_1410c7be0(thread);
      return;
    }
    if (spCoverSearchResult.ptr &&
        (path->eLastState == 1 || path->eLastState == 7) && !spPath->moving()) {
      FUN_14100b600(spCoverSearchResult.ptr, spCoverLocation);
      spCoverSearchResult = 0;
      CombatEnterCoverPathController *cover =
          new CombatEnterCoverPathController(spCoverLocation.ptr, DAT_142c4b1f4,
                                             DAT_142c4b1f4, DAT_142c4b1f4,
                                             DAT_142c4b1f4);
      CombatDisableAimController *aim = new CombatDisableAimController(
          DAT_146a8c8f0->GetCombatController(), 6, 0x80000000);
      FUN_1410129d0(cover, aim);
      FUN_1411da5e0(spPath.ptr, cover);
      spPath->Repath();
    } else if (path->eState == 5) {
      float wait = FUN_141b12e50(DAT_143723f60, DAT_143723f78);
      if (!spCoverLocation->test(10) && !spCoverLocation->test(11))
        wait += FUN_141b12e50(DAT_143723f90, DAT_143723fa8);
      WaitTimer.fStartTime = DAT_145ac7a08;
      WaitTimer.fTargetTime = wait;
      spPath = 0;
    }
  } else if (DAT_145ac7a08 - WaitTimer.fStartTime >= WaitTimer.fTargetTime) {
    CombatController *controller = DAT_146a8c8f0->GetCombatController();
    ActorRef spattacker(
        ActorSource(controller->hAttacker, controller->spCachedAttacker));
    Actor *actor = spattacker.actor;

    if (inCover(*actor) && !exitingCover(actor) && spCoverLocation->test(11) &&
        FUN_141011920(actor)) {
      float wait = FUN_141b12e50(DAT_143723f90, DAT_143723fa8);
      WaitTimer.fStartTime = DAT_145ac7a08;
      WaitTimer.fTargetTime = wait;
    } else
      FUN_1410c7be0(DAT_146a8c8f0);
  }
}
}   // namespace f4m_141199a10
#pragma pop_macro("NIREFOBJECTDECREF_SPECIAL_MEMBERS")
