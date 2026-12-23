// src/f4staging/f4blk_1410f0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x1410fa340
namespace f4m_1410fa340 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
class BGSWorldLocation {
public:
  NiPoint3 Point;
  void *pSpace;
};
class Actor;

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  BGSWorldLocation GetWorldLocation() const;
  char referenceState[160];
  NiPoint3 location;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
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
  BSPointerHandle() { value = 0; }
  explicit BSPointerHandle(unsigned v) { value = v; }

  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &handle,
      NiPointer<T> &out) throw() {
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

class Actor : public TESObjectREFR {};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandleManagerInterface<Actor, HandleManager>
    ActorHandleManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
extern const ActorHandle DAT_1438cce04;
extern float DAT_145ac7a08;
class CombatGroup;
class CombatArea;
struct CombatState {
  char state[0x22];
  bool bTargetKnown;
};
struct CombatInventory {
  char equipment[0x1b0];
  float fRange, fMinRange;
};
struct CombatController {
  char controllerData[0x40];
  CombatGroup *pCombatGroup;
  CombatState *pCombatState;
  CombatInventory *pInventory;
  char movementData[0x10];
  ActorHandle hAttacker, hTarget;
  char areaData[0x88];
  CombatArea *spCombatArea;
  char actorData[0x78];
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
  void SetFailed(bool) throw();
  void Ascend() throw();
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
inline CombatController *CurrentController() {
  return DAT_146a8c8f0->pController->pCombatController;
}
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *a, ActorHandle h)
      : direct(a), handle(a ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &src) throw() {
    if (src.handle.value) {
      ActorHandleManager::GetSmartPointer(src.handle, held);
      actor = held.ptr;
    } else
      actor = src.direct;
  }
};
class CombatObject {
public:
  virtual ~CombatObject();
  virtual void DeleteThis() throw();
  long refs;
};
template <class T> struct CombatPointer {
  T *ptr;
};
class BSPathingLocation {
public:
  NiPoint3 Point;
  void *pNavMesh;
  void *pNavMeshes;
  void *spCell;
  unsigned short triangle;
  unsigned char type, flags;
  BSPathingLocation() throw();
  ~BSPathingLocation() throw();
  bool ResolveNavMeshInfo();
};
struct AITimer {
  float fStartTime, fTargetTime;
};
class CombatPath : public CombatObject {
public:
  virtual void Initialize();
  virtual void Clear();
  virtual void Reset();
  virtual void Update() throw();
  virtual void End();
  virtual void StartPath();
  virtual void Pause();
  virtual bool GetDestination(BSPathingLocation &) const throw();
  unsigned hActor, eState, eLastState, eSpeed;
  AITimer RetryTimer, WaitTimer;
  bool Active() const { return eState >= 1 && eState <= 4; }
  bool Failed() const { return eState == 6; }
  void Stop() throw();
};

struct CombatBehavior {
protected:
  bool CheckTargetChanged() throw();
};
class CombatBehaviorCircle : public CombatBehavior {
public:
  CombatPointer<CombatPath> spPath;
  AITimer CheckPathTimer;
  void Update();
};
extern float FUN_1410b67d0(TESObjectREFR *, TESObjectREFR *, float) throw();
extern float FUN_1410b6b10(const TESObjectREFR *, const NiPoint3 &) throw();
extern float DAT_14371cc10, DAT_14371e938, DAT_14371e968;
// src: PC_PDB_2019 0x1410fa340
void CombatBehaviorCircle::Update() {
  spPath.ptr->Update();
  if (spPath.ptr->Failed()) {
    CombatBehaviorThread *thread = DAT_146a8c8f0;
    thread->SetFailed(true);
    thread->Ascend();
  } else if (!spPath.ptr->Active() || CheckTargetChanged()) {
    DAT_146a8c8f0->Ascend();
  } else if (DAT_145ac7a08 - CheckPathTimer.fStartTime >=
             CheckPathTimer.fTargetTime) {
    CombatController *c = CurrentController();
    ActorRef spattacker(ActorSource(c->spCachedAttacker, c->hAttacker));
    c = CurrentController();
    ActorRef sptarget(ActorSource(c->spCachedTarget, c->hTarget));
    float distance =
        FUN_1410b67d0(spattacker.actor, sptarget.actor, DAT_14371cc10);
    CombatInventory *inventory = CurrentController()->pInventory;
    float minRange = inventory->fMinRange;
    if (distance > DAT_14371e938 + inventory->fRange) {
      spPath.ptr->Stop();
      DAT_146a8c8f0->Ascend();
    } else {
      BSPathingLocation destination;
      if (spPath.ptr->GetDestination(destination)) {
        float radius = DAT_14371e968 * minRange;
        if (!(FUN_1410b6b10(sptarget.actor, destination.Point) >=
              radius * radius)) {
          spPath.ptr->Stop();
          DAT_146a8c8f0->Ascend();
        }
      }
    }
    CheckPathTimer.fStartTime = DAT_145ac7a08;
    CheckPathTimer.fTargetTime = 0.1f;
  }
}
}   // namespace f4m_1410fa340

// @f4 0x1410faaf0
namespace f4m_1410faaf0 {
class BSHandleRefObject : public NiRefObject {
public:
    void Release() {
        if (!(_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff)) DeleteThis();
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(reinterpret_cast<long*>(&value->m_uiRefCount));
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
class CombatBehaviorThread {
public:
  char frameState[0x158];
  CombatBehaviorController *pController;
  void SetFailed(bool abFailed);
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
inline CombatController *CurrentController() {
  return DAT_146a8c8f0->pController->pCombatController;
}
class CombatPath : public NiRefObject {
public:
    virtual void Save();
    virtual void Load();
    virtual void PostLoad();
    virtual void Update();
    void Stop();
    ActorHandle hActor;
    unsigned eState;
    bool IsFailed() const { return eState == 6; }
    bool IsActive() const { return eState >= 1 && eState <= 4; }
};
class CombatBehavior {
protected:
    bool CheckTargetChanged();
};
class CombatBehaviorAction : public CombatBehavior {};
class AITimer {
public:
    float fStartTime, fTargetTime;
};
class CombatBehaviorBackoff : public CombatBehaviorAction {
public:
    NiPointer<CombatPath> spPath;
    AITimer CheckPathTimer;
    void Update();
};
extern float DAT_145ac7a08;
class CombatUtilities {
public:
    static bool IsActorMovingToward(Actor* apActor, Actor* apTarget);
};
// src: PC_PDB_2019 0x1410faaf0
void CombatBehaviorBackoff::Update() {
    spPath.ptr->Update();
    if (spPath.ptr->IsFailed()) {
        CombatBehaviorThread* thread = DAT_146a8c8f0;
        thread->SetFailed(true);
        thread->Ascend();
        return;
    }
    if (!spPath.ptr->IsActive() || CheckTargetChanged()) {
        DAT_146a8c8f0->Ascend();
        return;
    }
    if (DAT_145ac7a08 - CheckPathTimer.fStartTime >= CheckPathTimer.fTargetTime) {
        CombatController* controller = CurrentController();
        ActorRef spattacker(ActorSource(controller->spCachedAttacker, controller->hAttacker));
        controller = CurrentController();
        ActorRef sptarget(ActorSource(controller->spCachedTarget, controller->hTarget));
        if (CombatUtilities::IsActorMovingToward(spattacker.actor, sptarget.actor)) {
            spPath.ptr->Stop();
            DAT_146a8c8f0->Ascend();
        }
        CheckPathTimer.fStartTime = DAT_145ac7a08;
        CheckPathTimer.fTargetTime = 0.1f;
    }
}
}   // namespace f4m_1410faaf0
