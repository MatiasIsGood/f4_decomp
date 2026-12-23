// src/f4staging/f4blk_141100000_8_f5_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x141108670
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141108670 {
#define NIPOINT3_SPECIAL_MEMBERS

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  NiPointer(T *apObject) : m_pObject(apObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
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
  T *operator->() const { return m_pObject; }
};

class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  TESForm *GetSpace() const;
  void IncRefCount() { BSHandleRefObject::IncRefCount(); }
  void DecRefCount() { BSHandleRefObject::DecRefCount(); }
  unsigned int QRefCount() const { return BSHandleRefObject::GetRefCount(); }
  char referenceState[0xf8];
};
class IMovementState {
public:
  virtual ~IMovementState();
  virtual void vf1();
  virtual void vf2();
  virtual void vf3();
  virtual void vf4();
  virtual void vf5();
  virtual void vf6();
  virtual void vf7();
  virtual void vf8();
  virtual void vf9();
  virtual void vf10();
  virtual void vf11();
  virtual void vf12();
  virtual void vf13();
  virtual void vf14();
  virtual void vf15();
  virtual float DoGetLookingHeight() const;
};
class Actor : public TESObjectREFR, public IMovementState {
public:
  float GetRadius() const;
};
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle(const BSPointerHandle &aRhs) { this->iBits = aRhs.iBits; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
struct HandleEntry {
  unsigned int uiState;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut) {
    if (aHandle.iBits) {
      unsigned int uiIndex = aHandle.iBits & 0x1fffff;
      unsigned int uiAge = aHandle.iBits & 0x3e00000;
      HandleEntry &rEntry = DAT_1438cd030[uiIndex];
      spSmartPointerOut = static_cast<T *>(rEntry.pObject);
      if (!(rEntry.uiState & 0x4000000) || (rEntry.uiState & 0x3e00000) != uiAge ||
          (spSmartPointerOut->QRefCount() >> 11) != uiIndex) {
        spSmartPointerOut = 0;
      }
    } else
      spSmartPointerOut = 0;
    return spSmartPointerOut.m_pObject != 0;
  }
};
extern const ActorHandle DAT_1438cce04;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h) : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(source.handle, held);
      actor = held.m_pObject;
    } else {
      actor = source.direct;
    }
  }
};

template <class T> inline T Min(T a, T b) { return (a < b) ? a : b; }

class CombatRange {
public:
  float fMinRange, fMaxRange;
  CombatRange(float afMinRange, float afMaxRange) : fMinRange(afMinRange), fMaxRange(afMaxRange) {}
};
struct AITimer {
  float fStartTime, fTargetTime;
};
extern float DAT_145ac7a08;
class CombatController;
class CombatAimController : public NiRefObject {
public:
  enum PRIORITY { kPriority0, kPriority1, kPriority2 };
  CombatAimController(CombatController *apCombatController, PRIORITY aePriority, const NiPoint3 &arAimLocation);
  virtual void vf2();
  virtual void vf3();
  virtual void vf4();
  virtual void vf5();
  virtual void vf6();
  virtual void vf7();
  virtual void vf8();
  virtual void vf9();
  virtual void vf10();
  virtual void vf11();
  virtual void vf12();
  virtual void Update();
  virtual void ClearCombatController();
  virtual CombatAimController *Clone() const;
  void ClearAim();
  void *operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
  unsigned char IsFlagClear(unsigned int auiBit) const { return ~(unsigned char)(Flags >> auiBit) & 1; }
  void CheckUpdate() {
    if (DAT_145ac7a08 - UpdateTimer.fStartTime >= UpdateTimer.fTargetTime && IsFlagClear(1))
      Update();
  }
  CombatController *pCombatController;
  NiPoint3 AimLocation;
  unsigned int hTarget;
  PRIORITY ePriority, eCurrentPriority;
  unsigned int uiOwnerID;
  unsigned int Flags;
  AITimer UpdateTimer;
};
class CombatInventory {
public:
  char inventoryState[0x1b0];
  float fMaxRange, fOptimalMinRange, fOptimalMaxRange, fActorExtents;
  char rangeState[0x1c];
  float fDetectionRange;
  float GetMaxRange() const { return Min(fMaxRange, fDetectionRange); }
  float GetClampedOptimalMaxRange() const { return Min(fOptimalMaxRange, fDetectionRange); }
};
class CombatState {
public:
  bool GetTargetLastSuspectedLocation(NiPoint3 &arLastSuspectedLocation) const;
};
class CombatController {
public:
  char eventSource[0x48];
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  char behavior[0x10];
  ActorHandle hAttacker, hTarget;
  char updateState[0x40];
  CombatAimController *pActiveAimController;
  char controllerState[0xc0];
  Actor *spCachedAttacker, *spCachedTarget;
};
extern bool FUN_1408a10f0(const CombatController *, const NiPoint3 &, float);
class CombatBehaviorController {
public:
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char state[0x158];
  CombatBehaviorController *pController;
  void SetFailed(bool abFailed);
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
inline CombatController *CurrentController() { return DAT_146a8c8f0->pController->pCombatController; }

class CombatAIFormulas {
public:
  static float CalcFindAttackLocationSearchDistance(Actor *apActor);
};

class BSPathingAvoidNode {
public:
  enum AVOID_NODE_TYPE { kPoint };
  NiPoint3 Point1, Point2;
  float fRadius, fCost;
  AVOID_NODE_TYPE eType;
  BSPathingAvoidNode(const NiPoint3 &arPoint, float afRadius, float afCost) {
    Point1.x = arPoint.x;
    Point1.y = arPoint.y;
    Point1.z = arPoint.z;
    fRadius = afRadius;
    fCost = afCost;
    eType = kPoint;
  }
};
class CombatPathingRequest {
public:
  virtual ~CombatPathingRequest();
  long refs;
  char searchParameters[0xba - 0xc];
  unsigned short Flags;
};
class CombatPath : public NiRefObject {
public:
  virtual void vf2();
  virtual void vf3();
  virtual void vf4();
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  virtual void vf8();
  virtual void vf9();
  virtual void vf10();
  virtual void vf11();
  virtual void vf12();
  virtual void vf13();
  virtual void vf14();
  virtual void vf15();
  virtual void vf16();
  virtual CombatPathingRequest *GetPathingRequest();
  void AddAvoidNode(const BSPathingAvoidNode &arAvoidNode);
};
extern void FUN_1411dad30(CombatPath *, float);

extern NiPoint3 DAT_145c08da0;
extern void *DAT_1437d2868[];
struct NodeMap {
  char allocatorState[12];
  unsigned int capacity, freeEntries, freeIndex;
  void *sentinel;
  void *allocator;
  void *entries;
  NodeMap() : capacity(0), freeEntries(0), freeIndex(0), sentinel(DAT_1437d2868), entries(0) {}
};
class CombatPathingGoalPolicyFindAttackLocation {
public:
  void *pRequest;
  char searchState[0x20];
  NiPointer<CombatAimController> spAimController;
  CombatRange OptimalRange, MaximumRange;
  Actor *spAttacker, *spTarget;
  NiPoint3 LOSLocationOffset, GoalLocation;
  NodeMap nodes;
  CombatPathingGoalPolicyFindAttackLocation(CombatAimController *apAimController, const CombatRange &arOptimalRange,
                                            const CombatRange &arMaximumRange)
      : pRequest(0), spAimController(apAimController), OptimalRange(arOptimalRange), MaximumRange(arMaximumRange),
        spAttacker(0), spTarget(0) {
    LOSLocationOffset.x = DAT_145c08da0.x;
    LOSLocationOffset.y = DAT_145c08da0.y;
    LOSLocationOffset.z = DAT_145c08da0.z;
    GoalLocation.x = DAT_145c08da0.x;
    GoalLocation.y = DAT_145c08da0.y;
    GoalLocation.z = DAT_145c08da0.z;
  }
  CombatPathingGoalPolicyFindAttackLocation(const CombatPathingGoalPolicyFindAttackLocation &);
  ~CombatPathingGoalPolicyFindAttackLocation();
};
struct PathReference {
  CombatPathingRequest *ptr;
  PathReference() : ptr(0) {}
  ~PathReference() {
    CombatPathingRequest *p = ptr;
    if (p && !_InterlockedDecrement(&p->refs))
      delete p;
  }
};
struct CombatPathingSearchPolicy {
  void *pState;
  CombatPathingSearchPolicy() : pState(0) {}
};
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
  CombatPathingSearchPolicyStandard()
      : pRequest(0), bBackwardSearch(false), bLargeActor(false), bCanWalk(true), bCanSwim(false), bCanFloat(false) {}
  CombatPathingRequest *pRequest;
  bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
};
template <class Goal, class Search> struct CombatPathRequestGeneric {
  PathReference spRequest;
  Goal GoalData;
  Search SearchData;
  CombatPathRequestGeneric(const Goal &g, const Search &s) : GoalData(g), SearchData(s) {}
};
typedef CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>
    PathRequest;
struct BGSWorldLocation {
  NiPoint3 Point;
  TESForm *pSpace;
};
struct CombatPathDestinationLocation {
  BGSWorldLocation Location;
  float fRadius;
  CombatPathDestinationLocation(const NiPoint3 &arPoint, TESForm *apSpace, const float &afRadius) {
    Location.Point.x = arPoint.x;
    Location.Point.y = arPoint.y;
    Location.Point.z = arPoint.z;
    Location.pSpace = apSpace;
    fRadius = afRadius;
  }
};
template <class T> struct CombatFlagsT {
  T Flags;
};
extern CombatPath *FUN_14110b080(Actor *, const PathRequest &, const CombatPathDestinationLocation &,
                                 CombatFlagsT<__int64>);
extern const float DAT_1437efd28;

extern SettingT<GameSettingCollection> fCombatFindAttackLocationAvoidTargetCost;
extern SettingT<GameSettingCollection> fCombatFindAttackLocationAvoidTargetRadius;
extern SettingT<GameSettingCollection> fCombatFindAttackLocationCheckLOSInitialTime;
extern SettingT<GameSettingCollection> fCombatFindAttackLocationFindPartnerDistance;

class CombatBehaviorFindAttackLocation {
public:
  NiPointer<CombatPath> spPath;
  NiPointer<CombatAimController> spAimController;
  AITimer CheckLOSTimer;
  void Enter();
};

// src: PC_PDB_2019 0x141108670
void CombatBehaviorFindAttackLocation::Enter() {
  CombatController *pController = CurrentController();
  ActorRef spattacker(ActorSource(pController->spCachedAttacker, ActorHandle(pController->hAttacker)));
  pController = CurrentController();
  ActorRef sptarget(ActorSource(pController->spCachedTarget, ActorHandle(pController->hTarget)));

  NiPoint3 targetLocation;
  targetLocation.x = DAT_145c08da0.x;
  targetLocation.y = DAT_145c08da0.y;
  targetLocation.z = DAT_145c08da0.z;
  pController = CurrentController();
  if (pController->pActiveAimController && pController->pCombatState->GetTargetLastSuspectedLocation(targetLocation) &&
      FUN_1408a10f0(pController, targetLocation,
                    pController->pCombatInventory->GetMaxRange())) {
    NiPointer<CombatAimController> spAim(pController->pActiveAimController->Clone());
    spAim->Flags |= 2;
    spAim->ClearAim();
    CombatRange maximumRange(0.0f, pController->pCombatInventory->GetMaxRange());
    CombatRange optimalRange(0.0f, Min(pController->pCombatInventory->GetClampedOptimalMaxRange(),
                                       pController->pCombatInventory->GetMaxRange()));
    CombatPathingGoalPolicyFindAttackLocation findAttackLocationGoal(spAim.m_pObject, optimalRange, maximumRange);
    CombatPathDestinationLocation findAttackLocationDestination(targetLocation, sptarget.actor->GetSpace(),
                                                                DAT_1437efd28);
    CombatFlagsT<__int64> parameters;
    parameters.Flags = 0x300008004 |
                       ((unsigned __int64)(unsigned int)fCombatFindAttackLocationFindPartnerDistance.uValue.f << 48);
    CombatPath *pPath =
        FUN_14110b080(spattacker.actor, PathRequest(findAttackLocationGoal, CombatPathingSearchPolicyStandard()),
                      findAttackLocationDestination, parameters);
    spPath = pPath;
    CombatPath *pCurrentPath = spPath.m_pObject;
    FUN_1411dad30(pCurrentPath, CombatAIFormulas::CalcFindAttackLocationSearchDistance(spattacker.actor));
    spPath->GetPathingRequest()->Flags |= 0x10;
    float fAvoidCost = fCombatFindAttackLocationAvoidTargetCost.uValue.f;
    float fAvoidRadius = fCombatFindAttackLocationAvoidTargetRadius.uValue.f;
    spPath->AddAvoidNode(BSPathingAvoidNode(targetLocation, sptarget.actor->GetRadius() + fAvoidRadius, fAvoidCost));
    spPath->Start();
    spAimController = new CombatAimController(
        CurrentController(), CombatAimController::kPriority2,
        NiPoint3(targetLocation.x, targetLocation.y, spattacker.actor->DoGetLookingHeight() + targetLocation.z));
    spAimController->CheckUpdate();
    float fInterval = fCombatFindAttackLocationCheckLOSInitialTime.uValue.f;
    CheckLOSTimer.fStartTime = DAT_145ac7a08;
    CheckLOSTimer.fTargetTime = fInterval;
  }
  if (!spPath.m_pObject) {
    CombatBehaviorThread *pThread = DAT_146a8c8f0;
    pThread->SetFailed(true);
    pThread->Ascend();
  }
}
}   // namespace f4m_141108670
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
