// src/f4staging/f4blk_1406e0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1406ec780
namespace f4m_1406ec780 {
class Actor;
class AIProcess;
class TESObjectREFR;
class NiAVObject;
class BGSPackageDataList;
class BGSProcessContext;
class IProcedureTreeExecState;

template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
  void DecRefCount() {
    if (!(_InterlockedDecrement(&m_uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
class TESFormBase {
public:
  virtual ~TESFormBase();
  virtual void formVf1(); virtual void formVf2(); virtual void formVf3(); virtual void formVf4(); virtual void formVf5();
  virtual void formVf6(); virtual void formVf7(); virtual void formVf8(); virtual void formVf9(); virtual void formVf10();
  virtual void formVf11(); virtual void formVf12(); virtual void formVf13(); virtual void formVf14();
  virtual void formVf15(); virtual void formVf16(); virtual void formVf17(); virtual void formVf18();
  virtual void formVf19(); virtual void formVf20(); virtual void formVf21(); virtual void formVf22();
  virtual void formVf23(); virtual void formVf24(); virtual void formVf25(); virtual void formVf26();
  virtual void formVf27(); virtual void formVf28(); virtual void formVf29(); virtual void formVf30();
  virtual void formVf31(); virtual void formVf32(); virtual void formVf33(); virtual void formVf34();
  virtual void formVf35(); virtual void formVf36(); virtual void formVf37(); virtual void formVf38();
  virtual void formVf39(); virtual void formVf40(); virtual void formVf41(); virtual void formVf42();
  virtual void formVf43(); virtual void formVf44(); virtual void formVf45(); virtual void formVf46();
  virtual void formVf47(); virtual void formVf48(); virtual void formVf49(); virtual void formVf50();
  virtual void formVf51(); virtual void formVf52(); virtual void formVf53(); virtual void formVf54();
  virtual void formVf55(); virtual void formVf56(); virtual void formVf57(); virtual void formVf58();
  virtual void formVf59(); virtual void formVf60(); virtual void formVf61(); virtual void formVf62();
  virtual void formVf63(); virtual void formVf64(); virtual void formVf65(); virtual void formVf66();
  virtual void formVf67(); virtual void formVf68(); virtual void formVf69(); virtual void formVf70();
  virtual void formVf71(); virtual void formVf72(); virtual void formVf73(); virtual void formVf74();
  virtual void formVf75(); virtual void formVf76(); virtual void formVf77(); virtual void formVf78();
  virtual void formVf79(); virtual void formVf80(); virtual void formVf81(); virtual void formVf82();
  virtual void formVf83(); virtual void formVf84(); virtual void formVf85(); virtual void formVf86();
  virtual void formVf87(); virtual void formVf88(); virtual void formVf89(); virtual void formVf90();
  virtual void formVf91(); virtual void formVf92(); virtual void formVf93(); virtual void formVf94();
  virtual void formVf95(); virtual void formVf96(); virtual void formVf97(); virtual void formVf98();
  virtual void formVf99(); virtual void formVf100(); virtual void formVf101(); virtual void formVf102();
  virtual void formVf103(); virtual void formVf104(); virtual void formVf105(); virtual void formVf106();
  virtual void formVf107(); virtual void formVf108(); virtual void formVf109(); virtual void formVf110();
  virtual void formVf111(); virtual void formVf112(); virtual void formVf113(); virtual void formVf114();
  virtual void formVf115(); virtual void formVf116(); virtual void formVf117(); virtual void formVf118();
  virtual void formVf119(); virtual void formVf120(); virtual void formVf121(); virtual void formVf122();
  virtual void formVf123(); virtual void formVf124(); virtual void formVf125(); virtual void formVf126();
  virtual void formVf127(); virtual void formVf128(); virtual void formVf129(); virtual void formVf130();
  virtual void formVf131(); virtual void formVf132(); virtual void formVf133(); virtual void formVf134();
  virtual void formVf135(); virtual void formVf136(); virtual void formVf137(); virtual void formVf138();
  virtual void formVf139();
  virtual NiAVObject *Get3D() const;
  virtual void refrVf141(); virtual void refrVf142(); virtual void refrVf143(); virtual void refrVf144();
  virtual void refrVf145(); virtual void refrVf146(); virtual void refrVf147(); virtual void refrVf148();
  virtual void refrVf149(); virtual void refrVf150(); virtual void refrVf151(); virtual void refrVf152();
  virtual void refrVf153(); virtual void refrVf154(); virtual void refrVf155(); virtual void refrVf156();
  virtual void refrVf157(); virtual void refrVf158(); virtual void refrVf159(); virtual void refrVf160();
  virtual void refrVf161(); virtual void refrVf162(); virtual void refrVf163(); virtual void refrVf164();
  virtual void refrVf165(); virtual void refrVf166(); virtual void refrVf167(); virtual void refrVf168();
  virtual void refrVf169(); virtual void refrVf170(); virtual void refrVf171(); virtual void refrVf172();
  virtual void refrVf173(); virtual void refrVf174(); virtual void refrVf175(); virtual void refrVf176();
  virtual void refrVf177(); virtual void refrVf178(); virtual void refrVf179(); virtual void refrVf180();
  virtual void refrVf181(); virtual void refrVf182(); virtual void refrVf183(); virtual void refrVf184();
  virtual void refrVf185(); virtual void refrVf186(); virtual void refrVf187(); virtual void refrVf188();
  virtual void refrVf189(); virtual void refrVf190(); virtual void refrVf191(); virtual void refrVf192();
  virtual void refrVf193(); virtual void refrVf194(); virtual void refrVf195(); virtual void refrVf196();
  virtual void refrVf197(); virtual void refrVf198(); virtual void refrVf199(); virtual void refrVf200();
  virtual void refrVf201(); virtual void refrVf202(); virtual void refrVf203(); virtual void refrVf204();
  virtual void refrVf205(); virtual void refrVf206(); virtual void refrVf207(); virtual void refrVf208();
  virtual void refrVf209(); virtual void refrVf210(); virtual void refrVf211(); virtual void refrVf212();
  virtual void refrVf213(); virtual void refrVf214(); virtual void refrVf215(); virtual void refrVf216();
  virtual void refrVf217(); virtual void refrVf218(); virtual void refrVf219(); virtual void refrVf220();
  virtual void refrVf221(); virtual void refrVf222(); virtual void refrVf223(); virtual void refrVf224();
  virtual void refrVf225(); virtual void refrVf226(); virtual void refrVf227(); virtual void refrVf228();
  virtual void refrVf229(); virtual void refrVf230(); virtual void refrVf231(); virtual void refrVf232();
  virtual void refrVf233(); virtual void refrVf234(); virtual void refrVf235(); virtual void refrVf236();
  virtual void refrVf237(); virtual void refrVf238(); virtual void refrVf239(); virtual void refrVf240();
  virtual void refrVf241(); virtual void refrVf242(); virtual void refrVf243(); virtual void refrVf244();
  virtual void refrVf245(); virtual void refrVf246(); virtual void refrVf247(); virtual void refrVf248();
  virtual void InitiateGetUpPackage();
  char formState[0x18];
};
class TESObjectREFR : public TESFormBase, public BSHandleRefObject {
public:
  char referenceState[0xf8];
  bool IsSkyMarker() const;
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  NiPointer(const NiPointer &arPointer) : m_pObject(arPointer.m_pObject) {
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
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T &operator*() const { return *m_pObject; }
};
class HandleManager;
template <class T, class Handle> class BSPointerHandle;
struct HandleEntry {
  unsigned int iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const HandleType &aHandle,
                                                                  NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.m_pObject->m_uiRefCount) >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
template <class Interface> class BSPointerHandleSmartPointer : public NiPointer<typename Interface::ObjectType> {
public:
  BSPointerHandleSmartPointer(typename Interface::HandleType aHandle) { Interface::GetSmartPointer(aHandle, *this); }
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  bool operator==(const BSPointerHandle &aRhs) const { return this->iBits == aRhs.iBits; }
  NiPointer<T> get() const {
    NiPointer<T> spPointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, spPointer);
    return spPointer;
  }
  BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > getSmartPointer() const {
    return BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> >(*this);
  }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

enum SIT_SLEEP_STATE {
  kSitSleep_WaitingForSitAnim = 2,
  kSitSleep_IsSitting = 3,
  kSitSleep_WaitingForSleepAnim = 6,
  kSitSleep_IsSleeping = 7
};
enum FLY_STATE { kFly_None = 0, kFly_Cruising = 2, kFly_Perching = 5 };
class IMovementState {
public:
  virtual ~IMovementState();
  virtual void moveVf1(); virtual void moveVf2(); virtual void moveVf3(); virtual void moveVf4(); virtual void moveVf5();
  virtual void moveVf6(); virtual void moveVf7(); virtual void moveVf8(); virtual void moveVf9(); virtual void moveVf10();
  virtual void moveVf11(); virtual void moveVf12(); virtual void moveVf13(); virtual void moveVf14();
  virtual void moveVf15(); virtual void moveVf16(); virtual void moveVf17(); virtual void moveVf18();
  virtual void moveVf19(); virtual void moveVf20(); virtual void moveVf21(); virtual void moveVf22();
  virtual void moveVf23(); virtual void moveVf24(); virtual void moveVf25(); virtual void moveVf26();
  virtual void moveVf27(); virtual void moveVf28(); virtual void moveVf29(); virtual void moveVf30();
  virtual void moveVf31(); virtual void moveVf32(); virtual void moveVf33(); virtual void moveVf34();
  virtual void moveVf35();
  virtual SIT_SLEEP_STATE DoGetSitSleepState() const;
};
class ActorState : public IMovementState {
public:
  unsigned int nMoveMode : 14;
  unsigned int nFlyState : 3;
  unsigned int nLifeState : 4;
  unsigned int nKnockState : 4;
  unsigned int nMeleeAttackState : 3;
  unsigned int stateFlags2;
  FLY_STATE GetFlyState() const { return static_cast<FLY_STATE>(nFlyState); }
  bool IsFlying() const { return GetFlyState() != kFly_None && GetFlyState() != kFly_Perching; }
};
class PathingRequest {
public:
  virtual ~PathingRequest();
  long uiRefCount;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer() : pPtr(0) {}
  ~BSTSmartPointer() {
    T *pOld = pPtr;
    if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
      delete pOld;
  }
  const BSTSmartPointer &operator=(T *apRhs);
  operator T *() const { return pPtr; }
};
class Actor : public TESObjectREFR, public ActorState {
public:
  char actorData[0x1c8];
  AIProcess *pCurrentProcess;
  bool CanMove() const;
  bool CanFly() const;
  void StartFlight(FLY_STATE aeState);
  bool IsInSittingSleepingState(bool abIncludeMount);
  void InitiateLandingPackage(TESObjectREFR *apLandingMarker, bool abAllowSearch, bool abAllowSearchNearDest,
                              bool abUseFlightHeightOffset, bool abProceduralCrashLandC);
};
extern bool FUN_140dae8e0(const Actor *self, BSTSmartPointer<PathingRequest> &aspRetPathingRequest);
extern bool FUN_140daf800(const Actor *self);
extern bool FUN_140daf7a0(const Actor *self);
extern bool FUN_140d71a40(const Actor *self);

class AIProcess {
public:
  ObjectRefHandle FUN_140e75370() const;
  ObjectRefHandle FUN_140e753a0() const;
};
class PatrolActorPackageData {
public:
  enum PATROL_STATE { kNone = 0, kTravelToRef = 1, kTravelingToNextRef = 2, kAtRef = 3 };
  void *vtbl;
  PATROL_STATE eState;
  ObjectRefHandle GetCurrentReference();
  bool QHasPatrolPoints() const;
  bool SetNextReferenceForPatrol(bool abRepeatable, bool abWaitForOccupiedPoints);
};
class IPackageData {
public:
  virtual ~IPackageData();
};
class BGSPackageDataBool : public IPackageData {
public:
  bool bInitialized : 1;
  bool bValue : 1;
};
class BGSProcedureSitSleepExecState {
public:
  void Process(BGSProcessContext &arContext);
};
class BGSProcedureTreeExecStateFactory {
public:
  static void DestroySafe(IProcedureTreeExecState *apExecState);
};
class BGSProcedurePatrolExecState {
public:
  char treeState[0x10];
  PatrolActorPackageData *pPatrolData;
  void *pIdleMarkerState;
  BGSProcedureSitSleepExecState *pSitSleepState;
  char travelState[0x20];
  BSTSmartPointer<PathingRequest> spCurrentRequest;
  void *pRequestState;
  void *pBuiltRequests;
  char queueState[0x10];
  void *pBuildQueue;
  bool bComplete;
  bool bAtRef;
  bool bStartFlight;
  bool IsBuildQueueEmpty() const { return pBuildQueue == 0; }

protected:
  friend class BGSProcedurePatrol;
  float GetPatrolPointRadius() const;
};
struct BGSProcessContextData {
  Actor *pActor;
  void *pPackage;
  BGSPackageDataList *pPackageDataList;
  char processState[0x1b];
  bool bProcedureRunning;
};
class BGSProcessContext {
public:
  BGSProcessContextData *pData;
  BGSProcedurePatrolExecState *pExecState;
  BGSPackageDataList &GetPackageDataList() const { return *pData->pPackageDataList; }
  void SetNodeFailed();
};
class BGSAIWorldLocation {
public:
  virtual ~BGSAIWorldLocation();
  char locationState[8];
};
class BGSAIWorldLocationRefRadius : public BGSAIWorldLocation {
public:
  BGSAIWorldLocationRefRadius(const NiPointer<TESObjectREFR> &arRef, float afRadius, float afZRadius);
  virtual bool IsRefAt(TESObjectREFR *apThatRef) const;
  char refRadiusState[0x10];
};
class BGSProcedureBase {
public:
  class ParameterArray {
  public:
    void *pParams;
  };
  virtual ~BGSProcedureBase();
  virtual void procVf1(); virtual void procVf2(); virtual void procVf3(); virtual void procVf4(); virtual void procVf5();
  virtual void procVf6(); virtual void procVf7(); virtual void procVf8();
  virtual void StartProcedure(BGSProcessContext &arContext) const;
  ParameterArray Params;
};
extern float DAT_14371c458;
extern IPackageData *FUN_1406c09e0(BGSProcedureBase::ParameterArray *self, unsigned int aiIndex,
                                   BGSPackageDataList &aPackageDataList);

class BGSProcedurePatrol : public BGSProcedureBase {
protected:
  bool GetParamBool(BGSProcessContext &arContext, unsigned int aiIndex) const {
    BGSPackageDataBool *pParam = static_cast<BGSPackageDataBool *>(
        FUN_1406c09e0(const_cast<ParameterArray *>(&Params), aiIndex, arContext.GetPackageDataList()));
    if (pParam)
      return pParam->bValue;
    return false;
  }
  void ProcessHigh(BGSProcessContext &arContext) const;
  void AtRef(BGSProcessContext &arContext, bool abRideHorse) const;
  void StartAtRefBehavior(BGSProcessContext &arContext) const;
  void StartTravelToRef(BGSProcessContext &arContext, bool abRideHorse, bool abImperative) const;
  void TravelingToNextRef(BGSProcessContext &arContext, bool abRideHorse) const;
  void CreateQueueAndBuildPathToNextAndPathToFuture(BGSProcessContext &arContext, bool abPathRepeatableC) const;
  bool UpdateBuildQueue(BGSProcessContext &arContext, const TESObjectREFR &arCurrentPatrolReferenceC,
                        bool abPathRepeatableC) const;
  bool ShouldPathThroughReference(BGSProcessContext &arContext, const TESObjectREFR &arReferenceC) const;
  bool StartUsingQueuedBuiltPath(BGSProcessContext &arContext, bool abRideHorseC) const;
  void ClearBuildQueueAndRequests(BGSProcessContext &arContext) const;
};

// src: PC_PDB_2019 0x1406ec780
void BGSProcedurePatrol::ProcessHigh(BGSProcessContext &arContext) const {
  Actor *pActor = arContext.pData->pActor;
  BGSProcedurePatrolExecState *pState = arContext.pExecState;
  AIProcess *pProcess = pActor->pCurrentProcess;
  if (!pProcess)
    return;
  if (pActor->DoGetSitSleepState() == 0 && !pActor->CanMove())
    return;
  PatrolActorPackageData *pPatrolData = pState->pPatrolData;
  if (!pPatrolData) {
    arContext.SetNodeFailed();
    return;
  }
  if (pState->bStartFlight) {
    if (pActor->CanFly()) {
      if (pActor->Get3D()) {
        pActor->StartFlight(kFly_Cruising);
        pState->bStartFlight = false;
      }
      return;
    }
    pState->bStartFlight = false;
  }
  bool bRideHorse = GetParamBool(arContext, 4);
  if (pState->bAtRef) {
    AtRef(arContext, bRideHorse);
  } else if (pState->pSitSleepState) {
    if (pPatrolData->GetCurrentReference() == pProcess->FUN_140e753a0() &&
        (pActor->DoGetSitSleepState() == kSitSleep_WaitingForSitAnim ||
         pActor->DoGetSitSleepState() == kSitSleep_IsSitting ||
         pActor->DoGetSitSleepState() == kSitSleep_WaitingForSleepAnim ||
         pActor->DoGetSitSleepState() == kSitSleep_IsSleeping)) {
      BGSProcedureTreeExecStateFactory::DestroySafe(reinterpret_cast<IProcedureTreeExecState *>(pState->pSitSleepState));
      pState->pSitSleepState = 0;
      StartAtRefBehavior(arContext);
    } else {
      pState->pSitSleepState->Process(arContext);
      BSTSmartPointer<PathingRequest> spactorCurrentRequest;
      FUN_140dae8e0(pActor, spactorCurrentRequest);
      pState->spCurrentRequest = spactorCurrentRequest.pPtr;
    }
  } else {
    if (pPatrolData->eState == PatrolActorPackageData::kNone) {
      StartProcedure(arContext);
      if (pState->pPatrolData->QHasPatrolPoints())
        pPatrolData->eState = PatrolActorPackageData::kTravelToRef;
    }
    if (pActor->IsInSittingSleepingState(false) &&
        !(pPatrolData->GetCurrentReference() == pProcess->FUN_140e75370())) {
      pActor->InitiateGetUpPackage();
    } else if (!(pState->spCurrentRequest && FUN_140daf800(pActor) && !FUN_140daf7a0(pActor))) {
      if (pPatrolData->eState != PatrolActorPackageData::kTravelToRef) {
        BSTSmartPointer<PathingRequest> spactorCurrentRequest;
        FUN_140dae8e0(pActor, spactorCurrentRequest);
        if (!spactorCurrentRequest || spactorCurrentRequest != pState->spCurrentRequest)
          StartTravelToRef(arContext, GetParamBool(arContext, 4), true);
      }
      if (FUN_140d71a40(pActor)) {
        NiPointer<TESObjectREFR> spref = pPatrolData->GetCurrentReference().get();
        if (spref) {
          if (spref->IsSkyMarker()) {
            if (pActor->GetFlyState() != kFly_Cruising) {
              pPatrolData->eState = PatrolActorPackageData::kTravelToRef;
              pActor->InitiateGetUpPackage();
              return;
            }
          } else {
            if (pActor->IsFlying()) {
              pPatrolData->eState = PatrolActorPackageData::kTravelToRef;
              if (pActor->GetFlyState() == kFly_Cruising)
                pActor->InitiateLandingPackage(spref, false, false, false, false);
              else
                pActor->InitiateGetUpPackage();
              return;
            }
          }
        }
      }
      if (pState->pPatrolData->QHasPatrolPoints()) {
        switch (pPatrolData->eState) {
        case PatrolActorPackageData::kTravelToRef: {
          BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref =
              pPatrolData->GetCurrentReference().getSmartPointer();
          bool bRepeatable = GetParamBool(arContext, 2);
          float fRadiusPadding = DAT_14371c458;
          BGSAIWorldLocationRefRadius tempDest(spref, pState->GetPatrolPointRadius() + fRadiusPadding, 180.0f);
          bool bTravel = true;
          if (spref && tempDest.IsRefAt(pActor)) {
            if (!pState->pBuildQueue) {
              CreateQueueAndBuildPathToNextAndPathToFuture(arContext, bRepeatable);
              bTravel = pState->IsBuildQueueEmpty();
            } else if (UpdateBuildQueue(arContext, *spref, bRepeatable) && !pState->pBuiltRequests) {
              bTravel = false;
            }
            if (bTravel && !pState->pBuiltRequests && ShouldPathThroughReference(arContext, *spref)) {
              pState->pPatrolData->SetNextReferenceForPatrol(bRepeatable, true);
              BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
                  pPatrolData->GetCurrentReference(), spref);
            }
          }
          if (bTravel) {
            if (pState->pBuiltRequests) {
              StartUsingQueuedBuiltPath(arContext, bRideHorse);
              ClearBuildQueueAndRequests(arContext);
              if (pState->pPatrolData->SetNextReferenceForPatrol(bRepeatable, false))
                CreateQueueAndBuildPathToNextAndPathToFuture(arContext, bRepeatable);
            } else {
              StartTravelToRef(arContext, bRideHorse, false);
            }
          }
          break;
        }
        case PatrolActorPackageData::kTravelingToNextRef:
          TravelingToNextRef(arContext, bRideHorse);
          break;
        case PatrolActorPackageData::kAtRef:
          AtRef(arContext, bRideHorse);
          break;
        }
      }
    }
  }
  if (!pState->bComplete)
    arContext.pData->bProcedureRunning = true;
}
}   // namespace f4m_1406ec780
