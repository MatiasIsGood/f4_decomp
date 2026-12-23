// src/f4staging/f4blk_140890000_2_f5_mbsfixedstring-bstarray-nipoint3a-nipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"

// @f4 0x140892070
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140892070 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS


template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  void Release(T *p) {
    if (p)
      p->DecRefCount();
  }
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

class CombatGroup;
class CombatBlackboard;
template <class T> class CombatFlagsT;
class CombatController {
public:
  bool CheckStraightPath(NiPoint3 &, float, float, CombatFlagsT<int>) const;
  bool CheckLocation(const NiPoint3 &, float, CombatFlagsT<int>) const;
  char controllerState[0x40];
  CombatGroup *pCombatGroup;
  char groupState[0x10];
  CombatBlackboard *pCombatBlackboard;
  char blackboardState[8];
  ActorHandle hAttacker, hTarget;
  char behaviorState[0x108];
  NiPointer<Actor> spCachedAttacker;
  NiPointer<Actor> spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  void Ascend();
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
extern const float DAT_142d79a04, DAT_142c4b1f0;
extern float DAT_145a5caac, DAT_14371e188;

template <class T> class CombatFlagsT {
public:
  T value;
  CombatFlagsT(const T &v) : value(v) {}
};

class CombatPath : public NiRefObject {
public:
  enum SPEED { ShuffleSpeed = 3 };
  enum DIRECTION { PositiveSide = 2, NegativeSide = 3 };
  static float CalculateSpeed(Actor *, SPEED, DIRECTION);
  virtual unsigned GetClassType() const;
  virtual void Unknown03();
  virtual void Unknown04();
  virtual void Update();
  virtual void Unknown06();
  virtual void Start();
  unsigned state, status;
  bool Active() const { return status >= 1 && status <= 4; }
};
class CombatBehaviorGunReload {
protected:
  void *currentAnimation;
};
class CombatBehaviorGunReloadBehindCover : public CombatBehaviorGunReload {
public:
  NiPointer<CombatPath> spPath;
  NiPoint3 StartLocation;
  void Update();
};

class ActionInput {
public:
  struct Data {
    union {
      float fData;
      int iData;
      unsigned uiData;
    };
    Data(float f) : fData(f) {}
  };
  virtual ~ActionInput();
  NiPointer<TESObjectREFR> spRef, spTargetRef;
  class BGSAction *pAction;
  enum ACTIONPRIORITY {};
  ACTIONPRIORITY ePriority;
  Data ActionData;
};
class ActionOutput {
public:
  BSFixedString AnimEvent, TargetAnimEvent;
  int iResult;
  class TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() {}
  unsigned uiFlags;
};
namespace AnimationSystemUtils {
struct UtilsClipData {
  void *clip;
  void *bound;
  float timing[4];
  ~UtilsClipData();
};
} // namespace AnimationSystemUtils
struct ClipArray : BSScrapArrayAllocator, BSTArrayBase {
  __forceinline ~ClipArray() {
    if (data) {
      AnimationSystemUtils::UtilsClipData *p = (AnimationSystemUtils::UtilsClipData *)data;
      if (size) {
        size_t n = size;
        do {
          p->~UtilsClipData();
          ++p;
        } while (--n);
      }
      Deallocate();
      size = 0;
    }
  }
};

class CombatAnimation {
public:
  enum ANIM { CoverAction = 26, Shuffle = 29 };
  BGSActionData ActionData;
  ClipArray ClipData;
  unsigned eState;
  static bool Execute(Actor *, ANIM, ActionInput::Data);
  float GetLength();
};
class CombatMovementAnimation : public CombatAnimation {
public:
  NiPoint3 MovementVector, EndLocation;
  float fMovementDirection, fMovementDistance;
  CombatMovementAnimation(Actor *, ANIM, const NiPoint3 &);
  bool FindAnimation(float, float, float, float);
  bool Execute();
};

namespace BSRandom {
float Float0To1();
}

struct CombatPathUtilities {
  static CombatPath *CreateAnimatedPath(Actor *, const NiPoint3 &, CombatFlagsT<__int64>);
  static CombatPath *CreateStraightPath(Actor *, const NiPoint3 &, float, CombatFlagsT<__int64>);
};
// The folded assignment receives the address of spPath and a path returned by the factory.
extern NiPointer<CombatPath> &FUN_140863fb0(NiPointer<CombatPath> *, CombatPath *);

static inline bool roll(float probability) { return BSRandom::Float0To1() <= probability; }
extern const NiPoint3 DAT_1438487e0;
struct CombatBehaviorAccessors {
  static void Fail();
};
struct CombatAnimatedPath {
  static unsigned GetClassType();
};

// src: PC_PDB_2019 0x140892070
void CombatBehaviorGunReloadBehindCover::Update() {
  CombatController *controller = DAT_146a8c8f0->pController->pCombatController;
  ActorRef spattacker(ActorSource(controller->spCachedAttacker.ptr, ActorHandle(controller->hAttacker)));
  Actor *attacker = spattacker.actor;
  if (spPath.ptr) {
    spPath.ptr->Update();
    if (spPath.ptr->Active())
      return;
    if (DAT_1438487e0 == StartLocation)
      DAT_146a8c8f0->Ascend();
    else if (spPath.ptr->status == 6 ||
             (spPath.ptr->GetClassType() == CombatAnimatedPath::GetClassType() &&
              !CombatAnimation::Execute(attacker, CombatAnimation::CoverAction, 0.0f)))
      CombatBehaviorAccessors::Fail();
    spPath = 0;
  } else if (attacker->nGunState != 4) {
    controller = DAT_146a8c8f0->pController->pCombatController;
    Actor *target =
        ActorRef(ActorSource(controller->spCachedTarget.ptr, ActorHandle(controller->hTarget))).actor;
    __m128 diff = _mm_sub_ps(attacker->data.Location, target->data.Location);
    NiPoint3 delta(diff.m128_f32[0], diff.m128_f32[1], diff.m128_f32[2]);
    NiPoint3 movement = StartLocation - attacker->data.Location;
    NiPoint3 lateral = delta.Cross(NiPoint3::UNIT_Z);
    float side = movement.x * lateral.x + movement.y * lateral.y + movement.z * lateral.z;
    float speed =
        CombatPath::CalculateSpeed(attacker, CombatPath::ShuffleSpeed,
                                   side > 0.0f ? CombatPath::PositiveSide : CombatPath::NegativeSide);
    if (DAT_146a8c8f0->pController->pCombatController->CheckStraightPath(StartLocation, speed, DAT_142c4b1f0,
                                                                         5)) {
      const NiPoint3 &start = StartLocation;
      NiPoint3 displacement;
      displacement.z = start.z - attacker->data.Location.z;
      displacement.y = start.y - attacker->data.Location.y;
      displacement.x = start.x - attacker->data.Location.x;
      NiPoint3A offset(displacement);
      CombatMovementAnimation shuffleAnim(attacker, CombatAnimation::Shuffle, offset);
      if (roll(DAT_14371e188) &&
          shuffleAnim.FindAnimation(0, shuffleAnim.fMovementDistance, 0, DAT_145a5caac)) {
        controller = DAT_146a8c8f0->pController->pCombatController;
        if (controller->CheckLocation(shuffleAnim.EndLocation, shuffleAnim.GetLength(), 11))
          FUN_140863fb0(&spPath, shuffleAnim.Execute() ? CombatPathUtilities::CreateAnimatedPath(
                                                             attacker, shuffleAnim.EndLocation, 0)
                                                       : 0);
      }
      if (!spPath.ptr) {
        FUN_140863fb0(&spPath,
                      CombatPathUtilities::CreateStraightPath(attacker, StartLocation, DAT_142d79a04, 3));
        spPath.ptr->Start();
      }
      StartLocation = DAT_1438487e0;
    } else
      DAT_146a8c8f0->Ascend();
  }
}
}   // namespace f4m_140892070
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
