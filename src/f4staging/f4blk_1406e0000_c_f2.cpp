// src/f4staging/f4blk_1406e0000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"

// @f4 0x1406ecdc0
namespace f4m_1406ecdc0 {
class Actor;
class AIProcess;
class TESObjectREFR;
class HandleManager;

class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() throw() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
         0x3ff) == 0)
      DeleteThis();
  }
};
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
  T *operator->() const throw() { return m_pObject; }
  operator T *() const throw() { return m_pObject; }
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

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;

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

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xc0 - 0x30];
  NiPoint3 Angle;
  char locationData[0xe0 - 0xcc];
  TESForm *pObjectReference;
  bool IsHeadingMarkerReference() const throw() {
    return pObjectReference->IsHeadingMarker();
  }
  float GetDistanceSqFromReference(const TESObjectREFR *, bool, bool,
                                   bool) const throw();
};
class IMovementState {
public:
  virtual ~IMovementState();
  float GetMovementHeading() const throw();
};
class ActorState : public IMovementState {
public:
  unsigned int nMoveMode : 14;
  unsigned int nFlyState : 3;
  enum FlyState { Landed, TakingOff, Cruising, Hovering, Landing, Perching };
  FlyState GetFlyState() const { return static_cast<FlyState>(nFlyState); }
  bool IsFlying() const {
    return GetFlyState() != Landed && GetFlyState() != Perching;
  }
  bool IsCruising() const { return GetFlyState() == Cruising; }
};
extern const float DAT_142c9bdc0;
class BSPathingLocation {
public:
  NiPoint3 Location;
  void *pNavMesh, *pNavMeshes, *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  void SetHeadingFlags() throw() {
    uiClientData &= ~2;
    uiClientData |= 1;
  }
};
class BSPathingStart {
public:
  BSPathingLocation Location;
  float Tangent;
  char endPadding[4];
  void SetHeading(float heading) throw() {
    Tangent = heading;
    Location.SetHeadingFlags();
  }
};
class BSPathingGoal {
public:
  NiPoint3 TargetPoint;
  float fTargetAngleTolerance;
  char location[0x2b];
  unsigned char uiClientData;
  char locationPadding[4];
  float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
  void SetHeading(float heading) throw() {
    uiClientData &= ~8;
    uiClientData |= 4;
    TargetPoint.x = heading;
  }
  void SetHeading(float heading, float tolerance) throw() {
    uiClientData &= ~8;
    uiClientData |= 4;
    TargetPoint.x = heading;
    if (tolerance != DAT_142c9bdc0)
      fTargetAngleTolerance = tolerance;
  }
};
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refCount;
  unsigned priority;
  BSPathingStart Start;
  BSPathingGoal Goal;
};
class PathingRequest : public BSPathingRequest {};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer(T *p) throw() : pPtr(p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
  }
  ~BSTSmartPointer() throw() {
    T *old = pPtr;
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
  }
  T *operator->() const throw() { return pPtr; }
};
class AIProcess {
public:
  void SetTarget(Actor *, RefHandle) throw();
  enum HEAD_TRACK_TYPE {};
  HEAD_TRACK_TYPE GetCurrentHeadTrackType() const throw();
};
class Actor : public TESObjectREFR {
public:
  char actorState[0x128 - 0xe8];
  ActorState movement;
  char processState[0x300 - 0x138];
  AIProcess *pCurrentProcess;
  bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest> &) throw();
};
class PatrolActorPackageData {
public:
  void *vtable;
  int patrolState;
  RefHandle GetCurrentReference() throw();
};
class BGSProcessContext;
struct CleanupContext {
  Actor *actor;
  void *packageContext;
};
class IProcedureTreeExecState {
public:
  virtual ~IProcedureTreeExecState();
  virtual void CleanUp(CleanupContext &);
  virtual void Process();
  virtual void Save();
  virtual void Load();
  virtual const BSFixedString &GetName() const;
};
class StateFactory {
public:
  virtual ~StateFactory();
  virtual IProcedureTreeExecState *Create();
  virtual void Destroy(IProcedureTreeExecState *);
};
extern void *FUN_1406bf130();
extern StateFactory *FUN_1406beae0(void *, const BSFixedString &);
class BGSProcedurePatrolExecState {
public:
  char treeState[0x10];
  PatrolActorPackageData *pPatrolData;
  IProcedureTreeExecState *pIdleMarkerState;
  char travelState[0x28];
  BSTSmartPointer<PathingRequest> spCurrentRequest;
  char queueState[0x28];
  bool bPathThroughReference;

protected:
  friend class BGSProcedurePatrol;
  float GetPatrolPointRadius() const throw();
};
struct BGSProcessContextData {
  Actor *pActor;
  char packageData[0x10];
  void *packageContext;
};
class BGSProcessContext {
public:
  BGSProcessContextData *pData;
  BGSProcedurePatrolExecState *pExecState;
  void SetNodeFailed() throw();
};
class BGSAIOperationsMeter {
public:
  bool CheckPermissionForPathing() throw();
  void LogPathing() throw();
};
extern BGSAIOperationsMeter *DAT_145a01710;
extern float DAT_14371c2d8, DAT_14373fe84;
extern bool FUN_1406c0d00(BGSProcessContext &, bool) throw();
extern void FUN_1406f0fe0(Actor &, AIProcess &, PathingRequest *, float,
                          float) throw();
class BGSProcedurePatrol {
protected:
  bool ShouldPathThroughReference(BGSProcessContext &,
                                  const TESObjectREFR &) const throw();
  void BuildAppropriatePathingRequest(const BGSProcessContext &,
                                      const TESObjectREFR &, float,
                                      BSTSmartPointer<PathingRequest> &) const
      throw();
  void StartTravelToRef(BGSProcessContext &, bool, bool) const throw();
};
// src: PC_PDB_2019 0x1406ecdc0
void BGSProcedurePatrol::StartTravelToRef(BGSProcessContext &arContext,
                                          bool abRideHorse,
                                          bool abImperative) const throw() {
  BGSProcedurePatrolExecState &state = *arContext.pExecState;
  bool wasPathThrough = state.bPathThroughReference;
  state.bPathThroughReference = false;
  if (state.pIdleMarkerState) {
    CleanupContext cleanUpContext = {arContext.pData->pActor,
                                     arContext.pData->packageContext};
    state.pIdleMarkerState->CleanUp(cleanUpContext);
    IProcedureTreeExecState *old = state.pIdleMarkerState;
    if (old) {
      const BSFixedString &name = old->GetName();
      StateFactory *factory = FUN_1406beae0(FUN_1406bf130(), name);
      if (factory)
        factory->Destroy(old);
    }
    state.pIdleMarkerState = 0;
  }
  Actor &actor = *arContext.pData->pActor;
  if (FUN_1406c0d00(arContext, abRideHorse))
    return;
  if (actor.movement.IsFlying() && !actor.movement.IsCruising())
    return;
  if (!abImperative && !DAT_145a01710->CheckPermissionForPathing())
    return;
  RefHandle href = state.pPatrolData->GetCurrentReference();
  NiPointer<TESObjectREFR> spref;
  BSPointerHandleManagerInterface<TESObjectREFR,
                                  HandleManager>::GetSmartPointer(href, spref);
  if (spref) {
    AIProcess *process = actor.pCurrentProcess;
    if (process) {
      process->SetTarget(&actor, href);
      DAT_145a01710->LogPathing();
      BSTSmartPointer<PathingRequest> &request = state.spCurrentRequest;
      BuildAppropriatePathingRequest(arContext, *spref,
                                     state.GetPatrolPointRadius(), request);
      if (!actor.pCurrentProcess->GetCurrentHeadTrackType()) {
        if (spref->pObjectReference->cFormType == 0x31)
          request->Goal.SetHeading(spref->Angle.z,
                                   DAT_14373fe84 * DAT_14371c2d8);
        else if (spref->IsHeadingMarkerReference())
          request->Goal.SetHeading(spref->Angle.z);
      }
      state.bPathThroughReference =
          ShouldPathThroughReference(arContext, *spref);
      if (wasPathThrough)
        request->Start.SetHeading(actor.movement.GetMovementHeading());
      state.pPatrolData->patrolState = 2;
      if (!state.bPathThroughReference)
        request->Goal.fNormalizedSpeedAtGoal = 0;
      actor.SetPathfindingGoal(request.pPtr);
      PathingRequest *pathThrough =
          state.bPathThroughReference ? request.pPtr : 0;
      FUN_1406f0fe0(actor, *process, pathThrough,
                    actor.GetDistanceSqFromReference(spref, false, false, true),
                    state.GetPatrolPointRadius());
    }
  } else {
    arContext.SetNodeFailed();
  }
}
}   // namespace f4m_1406ecdc0
