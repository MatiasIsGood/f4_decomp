// src/f4staging/f4blk_141180000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x14118e1e0
namespace f4m_14118e1e0 {
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};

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
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandleManagerInterface<Actor, HandleManager>
    ActorHandleManager;
extern const ActorHandle DAT_1438cce04;
extern float DAT_145ac7a08;
class CombatGroup;
class CombatArea;
class CombatState {
public:
  bool GetTargetLastSuspectedLocation(NiPoint3 &) const;
};
class CombatInventory;
struct CombatController {
  char controllerData[0x40];
  CombatGroup *pCombatGroup;
  CombatState *pCombatState;
  CombatState &GetCombatState() const { return *pCombatState; }
  CombatInventory *pCombatInventory;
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
  void SetFailed(bool);
  void Ascend();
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
  explicit ActorRef(const ActorSource &src) {
    if (src.handle.iBits) {
      ActorHandleManager::GetSmartPointer(src.handle, held);
      actor = held.m_pObject;
    } else
      actor = src.direct;
  }
};

struct AITimer {
  float fStartTime, fTargetTime;
};
class CombatPath : public NiRefObject {
public:
  virtual void Initialize();
  virtual void Clear();
  virtual void Reset();
  virtual void Update();
  enum STATE { kIdle, kFirstActive, kLastActive = 4, kFailed = 6 };
  unsigned hActor;
  STATE eState;
  bool Active() const {
    return eState >= kFirstActive && eState <= kLastActive;
  }
  void Stop();
};
class CombatBehavior {
protected:
  bool CheckTargetChanged();
};
class CombatRange {
public:
  CombatRange() : fMinRange(0.0f), fMaxRange(0.0f) {}
  float fMinRange, fMaxRange;
};
class CombatAIFormulas {
public:
  static void CalcOptimalRanges(Actor *, const NiPoint3 &, CombatRange &);
};
class CombatUtilities {
public:
  static float CalculateDistanceSquared(const TESObjectREFR *,
                                        const NiPoint3 &);
};
class CombatBehaviorContextFindAttackLocation {
public:
  static bool CheckTargetVisible();
};
extern float DAT_14371f1f0;
class CombatBehaviorAcquireOptimalRange : public CombatBehavior {
public:
  NiPointer<CombatPath> spPath;
  AITimer CheckPathTimer;
  void Update() throw();
};
// src: PC_PDB_2019 0x14118e1e0
void CombatBehaviorAcquireOptimalRange::Update() throw() {
  spPath->Update();
  if (spPath->eState == CombatPath::kFailed) {
    CombatBehaviorThread *thread = DAT_146a8c8f0;
    thread->SetFailed(true);
    thread->Ascend();
    return;
  }
  if (!spPath->Active() || CheckTargetChanged()) {
    DAT_146a8c8f0->Ascend();
    return;
  }
  if (DAT_145ac7a08 - CheckPathTimer.fStartTime >= CheckPathTimer.fTargetTime) {
    NiPoint3 targetLocation;
    if (CurrentController()->GetCombatState().GetTargetLastSuspectedLocation(
            targetLocation)) {
      CombatController *controller = CurrentController();
      ActorRef spattacker(
          ActorSource(controller->spCachedAttacker, controller->hAttacker));
      CombatRange optimalRange;
      CombatAIFormulas::CalcOptimalRanges(spattacker.actor, targetLocation,
                                          optimalRange);
      float distance = CombatUtilities::CalculateDistanceSquared(
          spattacker.actor, targetLocation);
      if (distance >= optimalRange.fMinRange * optimalRange.fMinRange &&
          distance <= optimalRange.fMaxRange * optimalRange.fMaxRange &&
          CombatBehaviorContextFindAttackLocation::CheckTargetVisible())
        spPath->Stop();
    }
    float interval = DAT_14371f1f0;
    CheckPathTimer.fStartTime = DAT_145ac7a08;
    CheckPathTimer.fTargetTime = interval;
  }
}
}   // namespace f4m_14118e1e0
