// src/f4staging/f4blk_1410d0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1410d1ed0
namespace f4m_1410d1ed0 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
  bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
};
class BGSWorldLocation;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  BGSWorldLocation GetWorldLocation() const;
};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(const NiPointer &rhs) : ptr(rhs.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle DAT_1438cce04;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h)
      : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
class CombatInventory;
class CombatState;
class CombatController {
public:
  char controllerState[0x40];
  class CombatGroup *pCombatGroup;
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  void *pCombatBlackboard, *pBehaviorController;
  ActorHandle hAttacker, hTarget;
  char behaviorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorRef Attacker() {
    return ActorRef(ActorSource(spCachedAttacker, ActorHandle(hAttacker)));
  }
  ActorRef Target() {
    return ActorRef(ActorSource(spCachedTarget, ActorHandle(hTarget)));
  }
};

extern const float DAT_145c08da0, DAT_145c08da4, DAT_145c08da8;
struct NiPoint3 {
  float x, y, z;
  NiPoint3() : x(DAT_145c08da0), y(DAT_145c08da4), z(DAT_145c08da8) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
class BGSWorldLocation {
public:
  NiPoint3 position;
  void *world;
  BGSWorldLocation() : world(0) {}
};
class CombatRange {
public:
  float min, max;
  CombatRange() : min(0), max(0) {}
};
extern float FUN_140d864d0(Actor const *self);
extern float FUN_1411dac00(class Actor *apActor, int aeSpeed);
extern void FUN_14123eee0(class Actor *apActor, class Actor *apTarget,
                          class CombatRange &arAcquireRange);
extern float FUN_14103f730(CombatInventory const *self, int aeCategory);
extern float FUN_140dff8d0(Actor const *self);
extern float FUN_14108e920(CombatState const *self, class Actor *apTarget);
class CombatBehaviorFindObject {
public:
  struct SearchData {
    CombatController *pCombatController;
    Actor *pAttacker;
    float fAttackerRadius, fAttackerSpeed;
    BGSWorldLocation AttackerWorldLocation, TargetWorldLocation;
    float fCurrentOffensiveScore, fCurrentDefensiveScore;
    CombatRange AcquireRange;
    bool bTargetUnreachable;
    SearchData(CombatController *);
  };
};
// src: PC_PDB_2019 0x1410d1ed0
CombatBehaviorFindObject::SearchData::SearchData(
    CombatController *apCombatController)
    : pCombatController(apCombatController),
      pAttacker(apCombatController->Attacker().actor) {
  ActorRef sptarget = apCombatController->Target();
  fAttackerRadius = FUN_140d864d0(pAttacker);
  fAttackerSpeed = FUN_1411dac00(pAttacker, 5);
  AttackerWorldLocation = pAttacker->GetWorldLocation();
  TargetWorldLocation = sptarget.actor->GetWorldLocation();
  FUN_14123eee0(pAttacker, sptarget.actor, AcquireRange);
  fCurrentOffensiveScore =
      FUN_14103f730(apCombatController->pCombatInventory, 0);
  fCurrentDefensiveScore = FUN_140dff8d0(pAttacker);
  bTargetUnreachable = FUN_14108e920(apCombatController->pCombatState, 0) > 0;
}
}   // namespace f4m_1410d1ed0
