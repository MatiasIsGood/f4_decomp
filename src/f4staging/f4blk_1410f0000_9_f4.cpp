// src/f4staging/f4blk_1410f0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "TESForm.h"

// @f4 0x1410f90f0
namespace f4m_1410f90f0 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
      DeleteThis();
  }
  unsigned int uiRefCount;
};

template <class T>
class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      m_pObject = apObject;
      if (m_pObject)
        m_pObject->IncRefCount();
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J>
class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};

template <class T, class H>
class BSPointerHandle : public H {};

template <class H>
class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};

class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};

// src: PC_PDB_2019 0x140023870
template <class T, class M>
bool BSPointerHandleManagerInterface<T, M>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

class TESForm {
public:
  virtual ~TESForm();
  char formState[0x18];
};
__declspec(align(16)) class NiPoint3A : public NiPoint3 {};
struct OBJ_REFR {
  NiPoint3A Angle;
  NiPoint3A Location;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
  char refState[0xc0 - 0x30];

public:
  OBJ_REFR data;
};
class Actor : public TESObjectREFR {
public:
  float GetRadius() const;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
extern const ActorHandle DAT_1438cce04;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *p, const ActorHandle &h) : direct(p), handle(p ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ActorRef(const ActorSource &src) {
    if (src.handle.iBits) {
      BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(src.handle, held);
      actor = held;
    } else
      actor = src.direct;
  }
  operator Actor *() const { return actor; }
  Actor *operator->() const { return actor; }
};

struct CombatState {
  char targetTracking[0x20];
  bool bTargetDetected;
};
class CombatController {
  char eventState[0x48];

public:
  CombatState *pCombatState;

private:
public:
  struct CombatInventory {
    char items[0x1b0];
    float fMaxRange;
  } *pCombatInventory;

private:
  char controllerState[0x10];

public:
  ActorHandle hAttacker, hTarget;
  char behaviorState[0x108];
  NiPointer<Actor> spCachedAttacker, spCachedTarget;
  ActorHandle GetAttackerHandle() const { return hAttacker; }
  ActorHandle GetTargetHandle() const { return hTarget; }
};
class CombatBehaviorController {
  char state[0x68];

public:
  CombatController *pCombatController;
};
class CombatBehaviorThread {
  char executionState[0x158];

public:
  CombatBehaviorController *pController;
  void SetFailed(bool);
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
extern float DAT_145ac7a08, DAT_14371e848, DAT_14371cc10, DAT_14371e878,
    DAT_145ad8fc8, DAT_14371e890;
struct AITimer {
  float fStartTime, fTargetTime;
  bool Expired() const { return DAT_145ac7a08 - fStartTime >= fTargetTime; }
  void Start(float seconds) {
    fStartTime = DAT_145ac7a08;
    fTargetTime = seconds;
  }
};
class BSPathingLocation {
public:
  BSPathingLocation();
  ~BSPathingLocation();
  NiPoint3 Location;
  void *pNavMesh, *pNavMeshes, *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
};
class CombatObject : public NiRefObject {};
class CombatPath : public CombatObject {
public:
  virtual ~CombatPath();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Update();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual bool GetDestination(BSPathingLocation &);
  unsigned hActor, eState;
};
class CombatBehavior {
protected:
  bool CheckTargetChanged();
};
class CombatBehaviorFallback : public CombatBehavior {
  NiPointer<CombatPath> spPath;
  AITimer CheckPathTimer, WaitTimer;

public:
  void Update();
};
class CombatAIFormulas {
public:
  static float CalcFallbackWaitTime(Actor *apActor);
};
class CombatUtilities {
public:
  static float CalculateDistanceSquared(const TESObjectREFR *apRef, const NiPoint3 &arLocation);
  static float CalculateAnticipatedDistanceSquared(TESObjectREFR *apRef1, TESObjectREFR *apRef2, float afTime);
  static bool IsActorMovingToward(Actor *apActor, Actor *apTarget);
  static bool CheckMovementAngle(const NiPoint3 &arLocation, const NiPoint3 &arDestination, const NiPoint3 &arReferenceLocation, float afMaxAngle);
};
static inline CombatController *Controller() {
  return DAT_146a8c8f0->pController->pCombatController;
}
// src: PC_PDB_2019 0x1410f90f0
void CombatBehaviorFallback::Update() {
  if (spPath) {
    spPath->Update();
    if (spPath->eState == 6) {
      CombatBehaviorThread *thread = DAT_146a8c8f0;
      thread->SetFailed(true);
      thread->Ascend();
      return;
    }
    if (CheckTargetChanged()) {
      DAT_146a8c8f0->Ascend();
      return;
    }
    if (spPath->eState - 1 > 3) {
      spPath = 0;
      CombatController *controller = Controller();
      ActorRef spattacker(ActorSource(controller->spCachedAttacker, controller->GetAttackerHandle()));
      WaitTimer.Start(CombatAIFormulas::CalcFallbackWaitTime(spattacker));
      return;
    }
    if (CheckPathTimer.Expired()) {
      BSPathingLocation destination;
      if (spPath->GetDestination(destination)) {
        CombatController *controller = Controller();
        ActorRef spattacker(ActorSource(controller->spCachedAttacker, controller->GetAttackerHandle()));
        controller = Controller();
        ActorRef sptarget(ActorSource(controller->spCachedTarget, controller->GetTargetHandle()));
        float distance = CombatUtilities::CalculateDistanceSquared(spattacker, destination.Location);
        float radius = spattacker->GetRadius() * 1.5f;
        if (distance > radius * radius) {
          float range = DAT_14371e848 + Controller()->pCombatInventory->fMaxRange;
          if (CombatUtilities::CalculateAnticipatedDistanceSquared(spattacker, sptarget, DAT_14371cc10) > range * range ||
              CombatUtilities::IsActorMovingToward(spattacker, sptarget) ||
              !CombatUtilities::CheckMovementAngle(spattacker->data.Location, destination.Location, sptarget->data.Location, DAT_145ad8fc8 * DAT_14371e878)) {
            spPath = 0;
            WaitTimer.Start(DAT_14371e890);
          }
        }
      }
      CheckPathTimer.Start(0.1f);
    }
  } else if (WaitTimer.Expired()) {
    DAT_146a8c8f0->Ascend();
  }
}
}   // namespace f4m_1410f90f0

// @f4 0x1410f9900
namespace f4m_1410f9900 {
class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
         0x3ff) == 0)
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      m_pObject = apObject;
      if (m_pObject)
        m_pObject->IncRefCount();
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
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};

template <class T, class H> class BSPointerHandle : public H {};

template <class H> class BSPointerHandleManager {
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

template <class T, class M> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};

template <class T, class M>
bool BSPointerHandleManagerInterface<T, M>::GetSmartPointer(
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

__declspec(align(16)) class NiPoint3A : public NiPoint3 {};
struct OBJ_REFR {
  NiPoint3A Angle;
  NiPoint3A Location;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
  char refState[0xc0 - 0x30];

public:
  OBJ_REFR data;
};
class Actor : public TESObjectREFR {
public:
  float GetRadius() const;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
extern const ActorHandle DAT_1438cce04;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *p, const ActorHandle &h)
      : direct(p), handle(p ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ActorRef(const ActorSource &src) {
    if (src.handle.iBits) {
      BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
          src.handle, held);
      actor = held;
    } else
      actor = src.direct;
  }
  operator Actor *() const { return actor; }
  Actor *operator->() const { return actor; }
};

class CombatController {
  char controllerState[0x68];

public:
  ActorHandle hAttacker, hTarget;
  char behaviorState[0x108];
  NiPointer<Actor> spCachedAttacker, spCachedTarget;
  ActorHandle GetAttackerHandle() const { return hAttacker; }
  ActorHandle GetTargetHandle() const { return hTarget; }
};
class CombatBehaviorController {
  char state[0x68];

public:
  CombatController *pCombatController;
};
class CombatBehaviorThread {
  char executionState[0x158];

public:
  CombatBehaviorController *pController;
  void SetFailed(bool);
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
extern const float DAT_142c4b1ac;
extern float DAT_145ac7a08, DAT_145ad8fc8;
extern SettingT<GameSettingCollection> fCombatFallbackMaxAngle;
struct AITimer {
  float fStartTime, fTargetTime;
  bool Expired() const { return DAT_145ac7a08 - fStartTime >= fTargetTime; }
  void Start(float seconds) {
    fStartTime = DAT_145ac7a08;
    fTargetTime = seconds;
  }
};
class BSPathingLocation {
public:
  BSPathingLocation();
  ~BSPathingLocation();
  NiPoint3 Location;
  void *pNavMesh, *pNavMeshes, *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
};
class CombatObject : public NiRefObject {};
class CombatPath : public CombatObject {
public:
  virtual ~CombatPath();
  virtual void Initialize();
  virtual void Clear();
  virtual void Reset();
  virtual void Update();
  virtual void End();
  virtual void StartPath();
  virtual void Pause();
  virtual bool GetDestination(BSPathingLocation &);
  enum State { kFirstActive = 1, kLastActive = 4, kFailed = 6 };
  unsigned hActor;
  State eState;
  bool Failed() const { return eState == kFailed; }
  bool Active() const {
    return eState >= kFirstActive && eState <= kLastActive;
  }
};
class CombatBehavior {
protected:
  bool CheckTargetChanged();
};
class CombatBehaviorAction : public CombatBehavior {};
class CombatBehaviorFallbackToRanged : public CombatBehaviorAction {
  NiPointer<CombatPath> spPath;
  AITimer CheckPathTimer;

public:
  void Update();
};
class CombatUtilities {
public:
  static float CalculateDistanceSquared(const TESObjectREFR *apRef,
                                        const NiPoint3 &arLocation);
  static bool IsActorMovingToward(Actor *apActor, Actor *apTarget);
  static bool CheckMovementAngle(const NiPoint3 &arLocation,
                                 const NiPoint3 &arDestination,
                                 const NiPoint3 &arReferenceLocation,
                                 float afMaxAngle);
};
static inline CombatController *Controller() {
  return DAT_146a8c8f0->pController->pCombatController;
}
// src: PC_PDB_2019 0x1410f9900
void CombatBehaviorFallbackToRanged::Update() {
  spPath->Update();
  if (spPath->Failed()) {
    CombatBehaviorThread *thread = DAT_146a8c8f0;
    thread->SetFailed(true);
    thread->Ascend();
  } else if (spPath->Active() && !CheckTargetChanged()) {
    if (CheckPathTimer.Expired()) {
      BSPathingLocation destination;
      if (spPath->GetDestination(destination)) {
        CombatController *controller = Controller();
        ActorRef spattacker(ActorSource(controller->spCachedAttacker,
                                        controller->GetAttackerHandle()));
        float distance = CombatUtilities::CalculateDistanceSquared(
            spattacker, destination.Location);
        float radius = spattacker->GetRadius() * DAT_142c4b1ac;
        if (distance > radius * radius) {
          controller = Controller();
          ActorRef sptarget(ActorSource(controller->spCachedTarget,
                                        controller->GetTargetHandle()));
          if (CombatUtilities::IsActorMovingToward(spattacker, sptarget) ||
              !CombatUtilities::CheckMovementAngle(
                  spattacker->data.Location, destination.Location,
                  sptarget->data.Location,
                  DAT_145ad8fc8 * fCombatFallbackMaxAngle.uValue.f)) {
            DAT_146a8c8f0->Ascend();
          }
        }
      }
      CheckPathTimer.Start(0.1f);
    }
  } else {
    DAT_146a8c8f0->Ascend();
  }
}
}   // namespace f4m_1410f9900
