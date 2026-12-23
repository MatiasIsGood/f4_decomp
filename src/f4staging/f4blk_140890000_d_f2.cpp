// src/f4staging/f4blk_140890000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x14089d760
namespace f4m_14089d760 {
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
};
class TESObjectCELL;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
  char transformState[0x10];
  union {
    __m128 position;
    NiPoint3 location;
  };
};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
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
  ActorSource(Actor *ptr, ActorHandle h)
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
class CombatGroup;
class CombatBehaviorController;
class TaskQueueInterface;
enum PROCESS_TYPE { PROCESS_HIGH };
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
  void ChangeProcessLevel(PROCESS_TYPE, PROCESS_TYPE);
};

extern TaskQueueInterface *DAT_145ac64f0;
extern float DAT_14371cfa0;
extern void FUN_14108c8f0(CombatState *self, int aeOldLevel, int aeNewLevel);
extern void FUN_14102ef00(CombatGroup const *self, class Actor *apMember,
                          int aeOldLevel, int aeNewLevel);
extern void FUN_1410bfa50(CombatBehaviorController *self);
extern void FUN_1408a2680(CombatController *self);
extern int FUN_140db8920(Actor const *self);
extern float FUN_141b8f780(NiPoint3 const *self);
extern void FUN_140d5b990(TaskQueueInterface *self, class Actor *apActor,
                          class TESObjectCELL *apCell,
                          class NiPoint3 const &aLocation, float afHeading,
                          bool abUpdatePitchRoll, bool aUpdate3dPosition);
// src: PC_PDB_2019 0x14089d760
void CombatController::ChangeProcessLevel(PROCESS_TYPE aeOldLevel,
                                          PROCESS_TYPE aeNewLevel) {
  ActorRef spattacker(ActorSource(spCachedAttacker, hAttacker));
  Actor *attacker = spattacker.actor;
  FUN_14108c8f0(pCombatState, aeOldLevel, aeNewLevel);
  FUN_14102ef00(pCombatGroup, attacker, aeOldLevel, aeNewLevel);
  if (aeOldLevel == PROCESS_HIGH || aeNewLevel == PROCESS_HIGH) {
    FUN_1410bfa50(pBehaviorController);
    FUN_1408a2680(this);
    fLowMovementDelta = -1.0f;
  }
  ActorRef sptarget(ActorSource(spCachedTarget, hTarget));
  Actor *target = sptarget.actor;
  if (aeNewLevel == PROCESS_HIGH && target &&
      FUN_140db8920(target) == PROCESS_HIGH) {
    __m128 delta = _mm_sub_ps(target->position, attacker->position);
    NiPoint3 targetVec = {delta.m128_f32[0], delta.m128_f32[1],
                          delta.m128_f32[2]};
    if ((targetVec.x != 0 || targetVec.y != 0) &&
        targetVec.y * targetVec.y + targetVec.x * targetVec.x +
                targetVec.z * targetVec.z <
            DAT_14371cfa0 * DAT_14371cfa0) {
      TESObjectCELL *cell = attacker->parentCell;
      TaskQueueInterface *queue = DAT_145ac64f0;
      float heading = FUN_141b8f780(&targetVec);
      FUN_140d5b990(queue, attacker, cell, attacker->location, heading, false,
                    false);
    }
  }
  sptarget.held.Set(0);
  spattacker.held.Set(0);
}
}   // namespace f4m_14089d760
