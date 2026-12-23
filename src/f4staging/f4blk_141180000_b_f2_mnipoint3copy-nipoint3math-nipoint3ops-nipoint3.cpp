// src/f4staging/f4blk_141180000_b_f2_mnipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "AITimer.h"
#include "Actor.h"
#include "NiPointer.h"
#include "BSFixedString.h"

// @f4 0x14118b5a0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14118b5a0 {
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// No unwind frame surrounds the actor references or the movement animation.
// The calls in their lifetimes use nonthrowing declarations.
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

struct HandleEntry {
  unsigned uiState;
  BSHandleRefObject *pObject;
};

extern HandleEntry DAT_1438cd030[];
// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) throw() {
  if (aHandle.iBits) {
    unsigned uiIndex = aHandle.iBits & 0x1fffff;
    unsigned uiAge = aHandle.iBits & 0x3e00000;
    HandleEntry &entry = DAT_1438cd030[uiIndex];
    spSmartPointerOut = static_cast<Actor *>(entry.pObject);
    if (!(entry.uiState & 0x4000000) || (entry.uiState & 0x3e00000) != uiAge ||
        (spSmartPointerOut->BSHandleRefObject::GetRefCount() >> 11) != uiIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}
extern const ActorHandle DAT_1438cce04;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *a, ActorHandle h) : direct(a), handle() {
    handle.iBits = (a ? DAT_1438cce04 : h).iBits;
  }
};

struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  __forceinline ActorRef(const ActorSource &source) throw() {
    if (source.handle.iBits) {
      FUN_140023870(source.handle, held);
      actor = held;
    } else
      actor = source.direct;
  }
};

struct CombatState {
  char perception[0x21];
  bool bTargetLost;
  char detected[5];
  bool bTarget360LOS;
};

class CombatController {
public:
  char state[0x48];
  CombatState *pCombatState;
  char handles[0x18];
  ActorHandle hAttacker, hTarget;
  unsigned stanceState, eStance;
  char stanceData[0x100];
  Actor *spCachedAttacker;
  Actor *spCachedTarget;
};

struct BehaviorFrame {
  void *node;
  unsigned stackOffset, state;
};

struct BehaviorFrames {
  char *buffer;
  unsigned capacity, size;
  unsigned frameCapacity;
  union {
    BehaviorFrame *heap;
    BehaviorFrame local[1];
  };
  BehaviorFrame *entries() { return frameCapacity >> 31 ? local : heap; }
};

struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};

struct CombatBehaviorThread {
  char state[0x128];
  struct Cursor {
    BehaviorFrames *frames;
    unsigned index, depth;
  } current;
  Cursor getCurrent() const { return current; }
  char data[0x20];
  CombatBehaviorController *pController;
};

extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
extern const float DAT_142d79a04;
extern unsigned DAT_145ad9e28;
extern float DAT_145ac7a08, DAT_145ad9e30, DAT_14371ecf8, DAT_145ad9de8, DAT_14371ed10,
    DAT_14371ecc8, DAT_14371ed88, DAT_14371eda0, DAT_14371ee00, DAT_14371ee30, DAT_14371ee18,
    DAT_145ad9e34;
static inline bool elapsed(const AITimer &t) {
  return DAT_145ac7a08 - t.fStartTime >= t.fTargetTime;
}
static __forceinline AITimer &timer(CombatBehaviorThread *t) {
  CombatBehaviorThread::Cursor cursor = t->getCurrent();
  BehaviorFrames *f = cursor.frames;
  return *reinterpret_cast<AITimer *>(f->buffer + f->entries()[cursor.index].stackOffset +
                                      DAT_145ad9e28);
}
struct CombatRange {
  float min, max;
  float clamp(float value) const { return value > max ? max : (value < min ? min : value); }
};
template <class T> struct CombatFlagsT {
  T value;
  CombatFlagsT(T v) : value(v) {}
};

struct CombatPath;
struct PathTable {
  void *base[7];
  void (*start)(CombatPath *);
};

struct CombatPath {
  PathTable *vt;
  void IncRefCount();
  void DecRefCount();
  __forceinline void start() throw() { vt->start(this); }
};

struct CombatBehaviorStrafe {
  NiPointer<CombatPath> spPath;
  void Enter() throw();
};

extern void FUN_141b114b0(BSScrapArrayAllocator *) throw();
extern void FUN_141b10fc0(BSTArrayBase *) throw();
extern void FUN_141b41e60(BSFixedString *) throw();
extern void FUN_14016a880(void *) throw();
extern void *DAT_142c4a270[];
namespace AnimationSystemUtils {
struct UtilsClipData {
  void *clip;
  void *bound;
  float timing[4];
  ~UtilsClipData() throw();
};
} // namespace AnimationSystemUtils
struct BGSActionData {
  void **vt;
  char action[0x20];
  BSFixedString event;
  BSFixedString targetEvent;
  char flags[0x28];
  __forceinline ~BGSActionData() throw() {
    vt = DAT_142c4a270;
    FUN_141b41e60(&targetEvent);
    FUN_141b41e60(&event);
    FUN_14016a880(this);
  }
};

struct ClipArray : BSScrapArrayAllocator, BSTArrayBase {
  __forceinline ~ClipArray() throw() {
    if (data) {
      AnimationSystemUtils::UtilsClipData *p =
          static_cast<AnimationSystemUtils::UtilsClipData *>(data);
      if (size) {
        size_t remaining = size;
        do {
          p->~UtilsClipData();
          ++p;
        } while (--remaining);
      }
      FUN_141b114b0(this);
      size = 0;
    }
    FUN_141b10fc0(this);
  }
};

struct CombatAnimation {
  BGSActionData ActionData;
  ClipArray ClipData;
};

struct CombatMovementAnimation : CombatAnimation {
  __forceinline ~CombatMovementAnimation() throw() {}
  unsigned eState;
  unsigned stateAlign;
  NiPoint3 MovementVector, EndLocation;
  float fMovementDirection, fMovementDistance;
};

extern bool FUN_140d89f00(const Actor *) throw();
extern bool FUN_140dab700(const Actor *, const NiPoint3 &, float) throw();
extern float FUN_1412412e0(Actor *) throw();
extern void FUN_1412416b0(Actor *, const NiPoint3 &, CombatRange &) throw();
extern float FUN_141b12e50(float, float) throw();
extern void FUN_141c945f0(const NiPoint3 &, float, NiPoint3 &, unsigned) throw();
extern bool FUN_1408a2120(const CombatController *, const NiPoint3 &, const NiPoint3 &,
                          float) throw();
extern float FUN_140d864d0(const Actor *) throw();
// The speed and direction enums occupy two 32-bit arguments.
extern float FUN_1411dac30(Actor *, int speed, int direction) throw();
extern bool FUN_1408a1450(const CombatController *, NiPoint3 &, float, float,
                          CombatFlagsT<int>) throw();
extern float FUN_141b12ec0() throw();
extern bool FUN_1408a0420(const CombatController *, const NiPoint3 &) throw();
// The stance call explicitly passes 2 as its second argument.
extern void FUN_14089ed40(CombatController *, int) throw();
extern bool FUN_140e00d90(Actor *) throw();
extern unsigned char FUN_140df76c0(const Actor *) throw();
// Animation construction takes the local object, the actor, action 29 and a relative position.
extern void FUN_140ffa890(CombatMovementAnimation *, Actor *, unsigned, const NiPoint3 &) throw();
extern bool FUN_140ffa940(CombatMovementAnimation *, float, float, float, float) throw();
extern float FUN_140ff9f20(CombatAnimation *) throw();
extern bool FUN_1408a1210(const CombatController *, const NiPoint3 &, float,
                          CombatFlagsT<int>) throw();
extern bool FUN_140ffaa50(CombatMovementAnimation *) throw();
extern CombatPath *FUN_1411f85f0(Actor *, const NiPoint3 &, CombatFlagsT<__int64>) throw();
extern CombatPath *FUN_1411f84a0(Actor *, const NiPoint3 &, float, CombatFlagsT<__int64>) throw();
// Both calls assign the returned path to spPath through the folded pointer assignment.
extern NiPointer<CombatPath> &FUN_140863fb0(NiPointer<CombatPath> *, CombatPath *) throw();
extern void FUN_1410c7fd0(CombatBehaviorThread *, bool) throw();
extern void FUN_1410c7be0(CombatBehaviorThread *) throw();
static inline bool roll(float probability) { return FUN_141b12ec0() <= probability; }
static inline float smaller(float a, float b) { return a < b ? a : b; }
static inline float square(const NiPoint3 &p) { return p.Dot(p); }

// src: PC_PDB_2019 0x14118b5a0
void CombatBehaviorStrafe::Enter() throw() {
  CombatController *active = DAT_146a8c8f0->pController->pCombatController;
  ActorRef spattacker(ActorSource(active->spCachedAttacker, active->hAttacker));
  active = DAT_146a8c8f0->pController->pCombatController;
  ActorRef sptarget(ActorSource(active->spCachedTarget, active->hTarget));

  Actor *actor = spattacker.actor;
  Actor *target = sptarget.actor;
  const NiPoint3 &goal = target->data.Location;
  CombatController *controller = DAT_146a8c8f0->pController->pCombatController;
  if (elapsed(timer(DAT_146a8c8f0)) && !FUN_140d89f00(actor) &&
      FUN_140dab700(actor, goal, DAT_145ad9e30)) {
    CombatState *state = controller->pCombatState;
    if (!state->bTargetLost) {
      NiPoint3 targetVec;
      targetVec = actor->data.Location - goal;
      NiPoint3 displacement;
      displacement = -targetVec;
      float distance = targetVec.UnitizeGetLength();
      bool lineOfSight = state->bTarget360LOS;
      float arc = FUN_1412412e0(actor) / distance;
      float angle = smaller(arc, DAT_145ad9de8 * DAT_14371ecf8);
      float spread = angle * distance * DAT_14371ed10;

      CombatRange optimalRange = {0, 0};
      FUN_1412416b0(actor, goal, optimalRange);
      float nearRange = distance;
      if (distance >= optimalRange.min)
        nearRange = optimalRange.clamp(distance - spread);
      float farRange =
          distance <= optimalRange.max ? optimalRange.clamp(distance + spread) : distance;
      NiPoint3 movementVectorArray[2];
      FUN_141c945f0(targetVec * FUN_141b12e50(nearRange, farRange), angle, movementVectorArray[0],
                    2);
      FUN_141c945f0(targetVec * FUN_141b12e50(nearRange, farRange), -angle, movementVectorArray[1],
                    2);
      bool direction = FUN_1408a2120(controller, movementVectorArray[1] + displacement,
                                     movementVectorArray[0] + displacement, 0.5f);

      for (unsigned n = 0; n < 2; direction = !direction, ++n) {
        if (spPath)
          break;
        NiPoint3 newLocation = goal + movementVectorArray[direction];
        float maxRadius = DAT_14371ecc8;
        float radius = smaller(FUN_140d864d0(actor) * 2.0f, maxRadius);
        float speed = FUN_1411dac30(actor, 2, direction ? 2 : 3);
        int flags = lineOfSight ? 0x2b : 0x23;
        if (!FUN_1408a1450(controller, newLocation, speed, radius, flags))
          continue;
        if (controller->eStance == 2 && roll(DAT_14371ed88) &&
            square(actor->data.Location - newLocation) < DAT_14371eda0 * DAT_14371eda0 &&
            (!lineOfSight || FUN_1408a0420(controller, newLocation)))
          FUN_14089ed40(controller, 2);
        if (roll(DAT_14371ee00) && !FUN_140e00d90(actor) && !FUN_140df76c0(actor)) {
          CombatMovementAnimation shuffleAnim;
          FUN_140ffa890(&shuffleAnim, actor, 29, newLocation - actor->data.Location);
          float movementDistance = shuffleAnim.fMovementDistance;
          float factor = DAT_14371ee30;
          float minimum = factor * movementDistance < movementDistance - DAT_14371ee18
                              ? factor * movementDistance
                              : movementDistance - DAT_14371ee18;
          if (!(minimum > 0))
            minimum = 0;
          if (FUN_140ffa940(&shuffleAnim, minimum, movementDistance, 0, DAT_145ad9e34) &&
              FUN_1408a1210(controller, shuffleAnim.EndLocation, FUN_140ff9f20(&shuffleAnim),
                            flags))
            FUN_140863fb0(&spPath, FUN_140ffaa50(&shuffleAnim)
                                       ? FUN_1411f85f0(actor, shuffleAnim.EndLocation, 0)
                                       : 0);
        }
        if (!spPath) {
          FUN_140863fb0(&spPath, FUN_1411f84a0(actor, newLocation, DAT_142d79a04, 2));
          spPath->start();
        }
      }
    }
  }
  if (!spPath) {
    CombatBehaviorThread *thread = DAT_146a8c8f0;
    FUN_1410c7fd0(thread, true);
    FUN_1410c7be0(thread);
  }
}
}   // namespace f4m_14118b5a0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
