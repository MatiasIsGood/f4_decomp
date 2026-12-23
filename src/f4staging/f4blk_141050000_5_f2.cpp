// src/f4staging/f4blk_141050000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <float.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x141055760
namespace f4m_141055760 {
// Reference-counted handle base embedded in references at +0x20.
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// Strong reference produced by a handle lookup.
struct RefPointer
{
    TESObjectREFR* object;

    void Release()
    {
        if (object) {
            BSHandleRefObject* handleObject = object;
            if ((_InterlockedDecrement(&handleObject->refCount) & 0x3FF) == 0) {
                handleObject->DeleteThis();
            }
        }
    }
};

// Target reference resolved either from a cached pointer or from its handle.
struct TargetRef
{
    RefPointer locked;       // 00
    TESObjectREFR* ref;      // 08
    TESObjectREFR* cached;   // 10
    uint32_t handle;         // 18
};

// Game setting: vtable, value, name.
struct Setting
{
    const void* const* vtable;
    union
    {
        float f;
        uint32_t u;
    } value;
    const char* name;
};

// Only the target handle (+0x68) and the cached target pointer (+0x178) are used here.
struct CombatController
{
    uint32_t GetTargetHandle() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(this) + 0x68); }
    TESObjectREFR* GetTarget() const { return *reinterpret_cast<TESObjectREFR* const*>(reinterpret_cast<const char*>(this) + 0x178); }
};

// Lazily created singleton returned by FUN_14006b1f0.
struct ReferenceHolder
{
    void* unk00;
    TESObjectREFR* reference;  // 08
};

extern uint32_t DAT_1438cce04;  // the empty handle
extern Setting DAT_143721f90;
extern Setting DAT_143721f60;
extern float DAT_145ac7a08;

void FUN_140023870(const uint32_t* handle, RefPointer* out);
ReferenceHolder* FUN_14006b1f0();
float FUN_140d7a100(TESObjectREFR* ref, TESObjectREFR* other);

// Countdown that is stopped while its duration is -FLT_MAX.
struct CombatTimer
{
    float startTime;  // 00
    float duration;   // 04

    bool IsStarted() const { return duration > -FLT_MAX; }
    bool IsExpired() const { return DAT_145ac7a08 - startTime >= duration; }
    void Start(float now, float length)
    {
        startTime = now;
        duration = length;
    }
    void Stop()
    {
        startTime = -FLT_MAX;
        duration = -FLT_MAX;
    }
};

class CombatMagicCasterWard
{
public:
    virtual ~CombatMagicCasterWard();

    bool FUN_1410559c0(CombatController* controller, bool flag);
    bool FUN_141055d30(CombatController* controller);
    bool FUN_141055760(CombatController* controller);

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    CombatTimer timer;  // 20
};

// Returns true when FUN_140d7a100 for the target is below the first setting, or when the delay timer has run out
// while FUN_1410559c0 and FUN_141055d30 both fail. Either of those succeeding stops the timer; a stopped timer is
// started with the second setting's value.
bool CombatMagicCasterWard::FUN_141055760(CombatController* controller)
{
    bool result = false;
    uint32_t targetHandle = controller->GetTargetHandle();
    TESObjectREFR* cached = controller->GetTarget();
    const uint32_t* handle = cached ? &DAT_1438cce04 : &targetHandle;

    TargetRef target;
    target.cached = cached;
    target.handle = *handle;
    target.locked.object = 0;
    if (target.handle) {
        FUN_140023870(&target.handle, &target.locked);
        target.ref = target.locked.object;
    } else {
        target.ref = target.cached;
    }
    TESObjectREFR* lockedObject = target.locked.object;
    TESObjectREFR* ref = target.ref;

    TESObjectREFR* other = FUN_14006b1f0()->reference;
    float threshold = DAT_143721f90.value.f;
    if (FUN_140d7a100(ref, other) < threshold) {
        result = true;
    } else if (!timer.IsStarted() || timer.IsExpired()) {
        if (FUN_1410559c0(controller, true) || FUN_141055d30(controller)) {
            timer.Stop();
        } else if (timer.IsStarted()) {
            result = true;
        } else {
            timer.Start(DAT_145ac7a08, DAT_143721f60.value.f);
        }
    }

    RefPointer locked = {lockedObject};
    locked.Release();
    return result;
}
}   // namespace f4m_141055760

// @f4 0x1410559c0
namespace f4m_1410559c0 {
class Actor;

class HandleManager;

template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(nullptr) {}
  ~NiPointer() throw() {
    if (m_pObject) {
      m_pObject->DecRefCount();
    }
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject) {
        apObject->IncRefCount();
      }
      m_pObject = apObject;
      if (pOld) {
        pOld->DecRefCount();
      }
    }
    return *this;
  }
  void reset() {
    if (m_pObject) {
      NiPointer previous;
      previous.m_pObject = m_pObject;
      m_pObject = nullptr;
    }
  }
  NiPointer &operator=(const NiPointer &arOther) {
    return *this = arOther.m_pObject;
  }
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) throw()
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};

class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw();
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != nullptr;
}

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != nullptr;
}

typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;

class BGSAttackData : public NiRefObject {};
class BGSEquipIndex {
public:
  unsigned int index;
};
class MagicItem;
class CheckForHostileCasterFunctor {
public:
  float distanceSquared;
  bool alreadyCast;
  bool hostile;
};
class Actor : public TESObjectREFR {
public:
  char actorState[0x130 - sizeof(TESObjectREFR)];
  unsigned nMoveAndLifeState : 25;
  unsigned nMeleeAttackState : 3;
  char combatState[0x380 - 0x134];
  ActorHandle hCurrentCombatTarget;
  bool IsPointInAimCone(const NiPoint3 &, float) const throw();
  bool IsMeleeAttacking() const throw();
  const NiPointer<BGSAttackData> &GetCurrentAttackData() const throw();
  bool IsRangedAttacking(BGSEquipIndex) const throw();
  float GetAimHeading() const throw();
  bool IsCasting(MagicItem *) throw();
  template <class F> void ForEachMagicCaster(F &) throw();
};
extern const ActorHandle DAT_1438cce04;
struct ActorSource {
  Actor *pDirect;
  ActorHandle hActor;
  ActorSource(Actor *actor, ActorHandle handle) throw()
      : pDirect(actor), hActor(actor ? DAT_1438cce04 : handle) {}
};
struct ActorRef {
  NiPointer<Actor> spHeld;
  Actor *pActor;
  ActorRef(const ActorSource &source) throw() {
    if (source.hActor.iBits) {
      ActorManager::GetSmartPointer(source.hActor, spHeld);
      pActor = spHeld;
    } else
      pActor = source.pDirect;
  }
  ActorRef(ActorHandle handle) throw() {
    ActorManager::GetSmartPointer(handle, spHeld);
    pActor = spHeld;
  }
  operator Actor *() const throw() { return pActor; }
  Actor *operator->() const { return pActor; }
};
class CombatTarget {
public:
  ActorHandle hActor;
  char combatTargetState[0xcc];
};
class CombatGroup {
public:
  char groupState[8];
  struct TargetList : BSTArrayHeapAllocator, BSTArrayBase {
    const CombatTarget &operator[](unsigned i) const {
      return static_cast<CombatTarget *>(data)[i];
    }
  } TargetArray;
};
class CombatController {
public:
  char behaviorState[0x40];
  CombatGroup *pCombatGroup;
  char handleState[0x20];
  ActorHandle hAttacker;
  char cachedState[0x178 - 0x6c];
  Actor *spCachedAttacker;
};
class CombatUtilities {
public:
  static float CalculateDistanceSquared(const TESObjectREFR *,
                                        const NiPoint3 &) throw();
  static bool IsTargetWithinStrikeAngle(Actor *, TESObjectREFR *,
                                        BGSAttackData *, float, float *,
                                        bool) throw();
  static bool CheckFiringArc(const NiPoint3 &, const NiPoint3 &, float,
                             float) throw();
};
extern float FUN_1410b8320(Actor *, TESObjectREFR *) throw();
struct RangedAttackVisitor {};
extern int FUN_14105cb60(Actor *, RangedAttackVisitor &) throw();
extern Actor *DAT_1459d6fd0;
extern BGSEquipIndex DAT_1436e000c;
extern float DAT_14371cc28, DAT_145ad7ae8, DAT_14371e368, DAT_145ad7848,
    DAT_143721d40;
class CombatMagicCasterWard {
protected:
  bool CheckForHostileTarget(const CombatController *apCombatController,
                             bool abAlreadyCast) const throw();
};
inline bool IsStartingRangedAttack(Actor *actor) {
  RangedAttackVisitor visitor = {};
  return FUN_14105cb60(actor, visitor) == 0;
}
inline float Square(float range) { return range * range; }
// src: PC_PDB_2019 0x1410559c0
bool CombatMagicCasterWard::CheckForHostileTarget(
    const CombatController *apCombatController, bool abAlreadyCast) const
    throw() {
  ActorHandle attacker = apCombatController->hAttacker;
  ActorRef spattacker(
      ActorSource(apCombatController->spCachedAttacker, attacker));
  const NiPoint3 &position = spattacker->data.Location;
  CombatGroup *group = apCombatController->pCombatGroup;
  bool hostile = false;
  for (unsigned i = 0; i < group->TargetArray.size && !hostile; ++i) {
    ActorRef sptarget(group->TargetArray[i].hActor);
    if (sptarget && (sptarget->hCurrentCombatTarget.iBits == attacker.iBits ||
                     sptarget == DAT_1459d6fd0)) {
      float distanceSquared =
          CombatUtilities::CalculateDistanceSquared(sptarget, position);
      if (distanceSquared <= DAT_14371cc28 * DAT_14371cc28 &&
          spattacker->IsPointInAimCone(sptarget->data.Location, DAT_145ad7ae8)) {
        if (sptarget->IsMeleeAttacking() &&
            (abAlreadyCast || sptarget->nMeleeAttackState == 1) &&
            CombatUtilities::IsTargetWithinStrikeAngle(
                sptarget, spattacker, sptarget->GetCurrentAttackData(), 1.0f, 0,
                false) &&
            distanceSquared < Square(FUN_1410b8320(sptarget, spattacker))) {
          hostile = true;
        } else if (sptarget->IsRangedAttacking(DAT_1436e000c) &&
                   (abAlreadyCast || IsStartingRangedAttack(sptarget)) &&
                   CombatUtilities::CheckFiringArc(
                       sptarget->data.Location, position, sptarget->GetAimHeading(),
                       DAT_145ad7848 * DAT_14371e368)) {
          hostile = true;
        } else if (sptarget->IsCasting(0) &&
                   CombatUtilities::CheckFiringArc(
                       sptarget->data.Location, position, sptarget->GetAimHeading(),
                       DAT_143721d40 * DAT_145ad7848)) {
          CheckForHostileCasterFunctor functor = {distanceSquared,
                                                  abAlreadyCast, false};
          sptarget->ForEachMagicCaster(functor);
          hostile = functor.hostile;
        }
      }
    }
  }
  return hostile;
}
}   // namespace f4m_1410559c0
