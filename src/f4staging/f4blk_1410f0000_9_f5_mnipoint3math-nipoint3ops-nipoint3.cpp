// src/f4staging/f4blk_1410f0000_9_f5_mnipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <float.h>
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "Actor.h"
#include "AITimer.h"

// @f4 0x1410f9cc0
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECT_CTOR_SPECIAL_MEMBERS")
namespace f4m_1410f9cc0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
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


// The heading query occupies virtual slot 199 on the primary actor interface.
struct ActorQueries {
  void (*baseMethods[199])();
  float (*GetHeading)(const Actor *);
};
static inline float Heading(const Actor *actor) {
  return (*reinterpret_cast<const ActorQueries *const *>(actor))->GetHeading(actor);
}

class CombatInventory {
public:
  char inventoryState[0x1b4];
  float fOptimalMinRange;
};
class CombatState {
public:
  char trackingState[0x22];
  bool bTargetKnown;
  char moveFlags[4];
  bool bTarget360LOS;
};
class CombatGroup;
class CombatBehaviorController;
template <class T> class CombatFlagsT {
public:
  T flags;
  CombatFlagsT(T value) : flags(value) {}
};
class CombatController {
public:
  char controllerState[0x40];
  CombatGroup *pCombatGroup;
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  void *pCombatBlackboard;
  CombatBehaviorController *pBehaviorController;
  ActorHandle hAttacker, hTarget;
  char updateState[0x20];
  float fLowMovementDelta;
  char cacheState[0x178 - 0x94];
  Actor *spCachedAttacker, *spCachedTarget;
  bool CheckStraightPath(NiPoint3 &, float, float, CombatFlagsT<int>) const;
};
class CombatBehaviorController {
public:
  char behaviorState[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char frameState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
inline CombatController *CurrentController() {
  return DAT_146a8c8f0->pController->pCombatController;
}

extern bool FUN_140d89f00(Actor const *self);
extern bool FUN_140dab700(Actor const *self, class NiPoint3 const &arPoint,
                          float afFOV);
extern float FUN_141b12ec0();
extern float FUN_14123c2e0(class Actor *apActor, class Actor *apTarget);
extern void FUN_141c945f0(class NiPoint3 const &arVector, float afAngle,
                          class NiPoint3 &arRotatedVector,
                          unsigned int auiAxis);
extern float FUN_140d864d0(Actor const *self);
// Speed and direction are passed as 32-bit enum values.
extern float FUN_1411dac30(class Actor *apActor, int aeSpeed, int aeDirection);
extern float FUN_1410934d0(class Actor *apActor);
extern float FUN_141093540(float afActorSize, float afDistance);
extern void FUN_1410c7fd0(CombatBehaviorThread *self, bool abFailed);
extern void FUN_1410c7be0(CombatBehaviorThread *self);
class CombatBehaviorContextCloseMovement;
extern CombatBehaviorContextCloseMovement *FUN_141102a80(void *self);

class CombatPath : public NiRefObject {
public:
  virtual void PathSlot2();
  virtual void PathSlot3();
  virtual void PathSlot4();
  virtual void PathSlot5();
  virtual void PathSlot6();
  virtual void Start();
};
class CombatTargetLocation {
public:
  virtual ~CombatTargetLocation();
  virtual void DeleteThis();
  long refCount;
  void AddRef() { _InterlockedIncrement(&refCount); }
  void Release() {
    if (!_InterlockedDecrement(&refCount))
      DeleteThis();
  }
};
class CombatBehaviorContextCloseMovement {
public:
  void *state;
  CombatTargetLocation *spTargetLocation;
  void SetLocation(CombatTargetLocation *value) {
    CombatTargetLocation *old = spTargetLocation;
    if (old != value) {
      if (value)
        value->AddRef();
      spTargetLocation = value;
      if (old)
        old->Release();
    }
  }
};
struct CombatTargetLocationAngle {
  float angle, width, start, end;
};
class CombatTargetMap;
extern CombatTargetMap *DAT_145ad8390;
extern float DAT_145ad8fe4, DAT_14371e950, DAT_145ad8fc8, DAT_14371e980,
    DAT_145ad8fe0, DAT_145ac7a08;
// The by-value actor handle is passed by address in a caller-owned copy.
extern CombatTargetLocation *FUN_141095580(CombatTargetMap *, unsigned,
                                           const ActorHandle &,
                                           const CombatTargetLocationAngle &,
                                           const NiPoint3 &);
extern CombatPath *FUN_1411f84a0(Actor *, const NiPoint3 &, float,
                                 CombatFlagsT<__int64>);
// This shared smart pointer assignment receives a path in this call.
extern NiPointer<CombatPath> &FUN_140863fb0(NiPointer<CombatPath> *, CombatPath *);
static inline float WrapAngle(float a) {
  float r = fmodf(a, DAT_145ad8fe0);
  if (r < 0.0f)
    r += DAT_145ad8fe0;
  return r;
}
class CombatBehaviorCircle {
public:
  NiPointer<CombatPath> spPath;
  AITimer CheckPathTimer;
  void Enter();
};

// src: PC_PDB_2019 0x1410f9cc0
void CombatBehaviorCircle::Enter() {
  CombatController *c = CurrentController();
  ActorRef spattacker(ActorSource(c->spCachedAttacker, ActorHandle(c->hAttacker)));
  c = CurrentController();
  ActorRef sptarget(ActorSource(c->spCachedTarget, ActorHandle(c->hTarget)));
  Actor *attacker = spattacker.actor;
  Actor *target = sptarget.actor;
  const NiPoint3 &targetLoc = target->data.Location;
  if (!FUN_140d89f00(attacker) &&
      FUN_140dab700(attacker, targetLoc, DAT_145ad8fe4)) {
    c = CurrentController();
    if (c->pCombatState->bTargetKnown) {
      NiPoint3 vec = spattacker.actor->data.Location - target->data.Location;
      const float squared = vec.x * vec.x + vec.y * vec.y + vec.z * vec.z;
      const float reach = CurrentController()->pCombatInventory->fOptimalMinRange;
      if (squared < reach * reach)
        vec *= reach / vec.Length();
      NiPoint3 newLocation = NiPoint3::ZERO;
      bool left = FUN_141b12ec0() <= 0.5f;
      float angle = FUN_14123c2e0(attacker, target);
      for (unsigned attempt = 0; attempt < 2; left = !left, ++attempt) {
        FUN_141c945f0(vec, left ? -angle : angle, newLocation, 2);
        newLocation += targetLoc;
        if (!FUN_140dab700(target, newLocation, DAT_145ad8fc8 * DAT_14371e950))
          continue;
        float minimum = DAT_14371e980;
        float radius = FUN_140d864d0(attacker);
        if (!(radius > minimum))
          radius = minimum;
        float speed = FUN_1411dac30(attacker, 2, left ? 2 : 3);
        if (!c->CheckStraightPath(newLocation, speed, radius,
                                  c->pCombatState->bTarget360LOS ? 9 : 1))
          continue;
        NiPoint3 newLocationOffset = newLocation - targetLoc;
        float heading =
            newLocationOffset.x == 0.0f && newLocationOffset.y == 0.0f
                ? Heading(attacker)
                : newLocationOffset.GetZAngleFromVector();
        float distance = newLocationOffset.Length();
        float width = FUN_141093540(FUN_1410934d0(attacker), distance);
        CombatTargetLocationAngle arc;
        arc.angle = WrapAngle(heading);
        arc.width = width;
        arc.start = WrapAngle(arc.angle - 0.5f * width);
        arc.end = WrapAngle(arc.angle + 0.5f * width);
        CombatTargetLocation *reservation = FUN_141095580(
            DAT_145ad8390, sptarget.actor->GetFormID(),
            ActorHandle(CurrentController()->hAttacker), arc, newLocationOffset);
        if (reservation) {
          reservation->AddRef();
          FUN_140863fb0(&spPath,
                        FUN_1411f84a0(spattacker.actor, newLocation, -1.0f, 2));
          spPath.ptr->Start();
          FUN_141102a80(this)->SetLocation(reservation);
          CheckPathTimer.fStartTime = DAT_145ac7a08;
          CheckPathTimer.fTargetTime = 0.1f;
          reservation->Release();
          break;
        }
      }
    }
  }
  if (!spPath.ptr) {
    CombatBehaviorThread *thread = DAT_146a8c8f0;
    FUN_1410c7fd0(thread, true);
    FUN_1410c7be0(thread);
  }
}
}   // namespace f4m_1410f9cc0
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECT_CTOR_SPECIAL_MEMBERS")
