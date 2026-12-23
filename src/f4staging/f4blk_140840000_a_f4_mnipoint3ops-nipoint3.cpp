// src/f4staging/f4blk_140840000_a_f4_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x14084aec0
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14084aec0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
class BSHandleRefObject : public NiRefObject {
public:
  void Release() throw() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor;
struct ActorHeadingMethods { void *earlierMethods[199]; float (*GetHeading)(const Actor *); };
class Actor : public TESObjectREFR {
public:
  char referenceData[0xd0 - 0x30];
  NiPoint3 Location;
  float GetHeading() const { return (*reinterpret_cast<ActorHeadingMethods *const *>(this))->GetHeading(this); }
  float GetRadius() const;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(reinterpret_cast<long *>(&value->m_uiRefCount));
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
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5>>
  CreateHandle(T *) throw();
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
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
class CombatController {
public:
  char controllerState[0x68];
  ActorHandle hAttacker, hTarget;
  char updateState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
class CombatBehaviorController {
public:
  char behaviorState[0x68];
  CombatController *pCombatController;
};
inline ActorHandle GetHandle(Actor *target) {
  if (target && !(target->m_uiRefCount & 0x3ff))
    return DAT_1438cce04;
  return ActorManager::CreateHandle(target);
}
class CombatBehaviorContextChargingMovement {
public:
  char movementState[0x20];
  ActorHandle hMoveTarget;
};
struct CombatBehaviorThread {
  char stack[0x158];
  CombatBehaviorController *pController;
  void Ascend() throw();
  void SetFailed(bool) throw();
  void Fail() throw() {
    SetFailed(true);
    Ascend();
  }
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;

class CombatObject : public NiRefObject {
public:
  void Release() { DecRefCount(); }
  virtual void Save();
  virtual void Load();
  virtual void PostLoad();
};
struct CombatPathParameters { char pathState[0x90]; float fNormalizedSpeed; };
class CombatPath : public CombatObject {
public:
  virtual void Update();
  virtual void Stop();
  virtual void Begin();
  struct RequestMethods {
    void *pathMethods[17];
    CombatPathParameters *(*GetParameters)(CombatPath *);
  };
  CombatPathParameters *GetParameters() { return (*reinterpret_cast<RequestMethods **>(this))->GetParameters(this); }
};
struct CommandFlag {
  unsigned flags;
  explicit CommandFlag(unsigned value) : flags(value) {}
};
struct CommandOptions {
  unsigned flags;
  CommandOptions(const CommandFlag &flag) : flags(flag.flags) {}
};
class CombatDisableAimController : public CombatObject {
  char controllerData[0x30];
public:
  CombatDisableAimController(void *, unsigned int, CommandOptions);
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT(const T &value) : bits(value) {}
};
class CombatPathUtilities {
public:
  static CombatPath *CreatePath(Actor *, const NiPoint3 &, float, CombatFlagsT<__int64>);
};
extern float FUN_1411dad10(int);
extern bool FUN_1410b4a90(TESObjectREFR *, const NiPoint3 &, NiPoint3 &, float);
extern CombatBehaviorContextChargingMovement *FUN_140872590(void *);
extern float DAT_145c08da8;
extern const float DAT_14371fd60;
extern float DAT_14371fd78;
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  NiPoint3A() {}
  NiPoint3A(float ax, float ay, float az) : NiPoint3(ax,ay,az) {}
  NiPoint3A operator*(float scale) const {
    NiPoint3A result;
    _mm_store_ps(&result.x, _mm_mul_ps(_mm_load_ps(&x), _mm_set1_ps(scale)));
    return result;
  }
  NiPoint3A operator+(const NiPoint3A &other) const {
    NiPoint3A result;
    _mm_store_ps(&result.x, _mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&other.x)));
    return result;
  }
};
class CombatBehaviorSprintAway {
  char contextAction;
  NiPointer<CombatPath> spPath;
  NiPointer<CombatDisableAimController> spAimController;
public:
  void Enter();
};
// src: PC_PDB_2019 0x14084aec0
void CombatBehaviorSprintAway::Enter() {
  CombatController *controller = DAT_146a8c8f0->pController->pCombatController;
  ActorRef spattacker(ActorSource(controller->spCachedAttacker, controller->hAttacker));
  controller = DAT_146a8c8f0->pController->pCombatController;
  ActorRef sptarget(ActorSource(controller->spCachedTarget, controller->hTarget));
  if (spattacker.actor && sptarget.actor) {
    NiPoint3A attackerHeading;
    attackerHeading.z = DAT_145c08da8;
    float angle = spattacker.actor->GetHeading();
    attackerHeading.x = sinf(angle);
    attackerHeading.y = cosf(angle);
    const NiPoint3 &origin = spattacker.actor->Location;
    NiPoint3A offset = attackerHeading * DAT_14371fd60;
    NiPoint3A destination(origin.x + offset.x, origin.y + offset.y, origin.z + offset.z);
    NiPoint3A destinationPlusRadius = destination + attackerHeading * spattacker.actor->GetRadius();
    if (FUN_1410b4a90(spattacker.actor, spattacker.actor->Location, destinationPlusRadius, 0.0f)) {
      float tolerance = DAT_14371fd78;
      spPath.Set(CombatPathUtilities::CreatePath(spattacker.actor, destination,
                                                tolerance * spattacker.actor->GetRadius(), 7));
      CombatPath *path = spPath.ptr;
      float speed = FUN_1411dad10(5);
      CombatPathParameters *parameters = path->GetParameters();
      CombatPath *currentPath = spPath.ptr;
      parameters->fNormalizedSpeed = speed;
      currentPath->Begin();
      spAimController.Set(new CombatDisableAimController(DAT_146a8c8f0->pController->pCombatController, 6, CommandFlag(0)));
      CombatBehaviorContextChargingMovement *ctx = FUN_140872590(this);
      ctx->hMoveTarget = GetHandle(sptarget.actor);
      return;
    }
  }
  DAT_146a8c8f0->Fail();
}
}   // namespace f4m_14084aec0
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
