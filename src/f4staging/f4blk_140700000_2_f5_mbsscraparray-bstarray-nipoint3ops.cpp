// src/f4staging/f4blk_140700000_2_f5_mbsscraparray-bstarray-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AIProcess.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>
#include <string.h>
#include <intrin.h>
#include "Actor.h"

// @f4 0x140702c70
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("VF1")
namespace f4m_140702c70 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class ActorEquipManager;
class BGSAIOperationsMeter;
class BGSProcedureTravelExecState;
class BSPathingAvoidNodeArray;
class PackageLocation;
class TESObjectCELL;
class TESWorldSpace;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    T *old = m_pObject;
    if (old)
      old->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

// The travel procedure tests the result of slot 90 and ignores the result of slot 249.
struct ActorTravelVTable {
  void (*before90[90])();
  bool (*query90)(Actor *);
  void (*before249[158])();
  void (*notify249)(Actor *);
};
inline const ActorTravelVTable *TravelMethods(Actor *actor) {
  return *reinterpret_cast<const ActorTravelVTable *const *>(actor);
}
// The secondary dispatch returns a state number that the procedure compares against zero.
struct TravelStateVTable {
  void (*before36[36])();
  int (*query36)(ActorState *);
};
inline int QueryTravelState(ActorState *state) {
  return (*reinterpret_cast<const TravelStateVTable *const *>(state))->query36(state);
}
inline bool IsFlying(const ActorState *state) {
  unsigned int flight = state->nFlyState;
  return flight != 0 && flight != 5;
}
inline bool GetActorFlag22(const Actor *actor) {
  unsigned int flags;
  memcpy(&flags, actor->m_uFlags, sizeof flags);
  return (flags >> 22) & 1;
}
inline Actor *AsActor(TESObjectREFR *apRef) { return apRef->cFormType == 0x41 ? static_cast<Actor *>(apRef) : 0; }

class TESPackage {
public:
  char pad00[0x20];
  unsigned int uiPackFlags;
  bool GetPackFlag1() const { return (uiPackFlags >> 1) & 1; }
};

template <class T> struct BSTSmartPointerIntrusiveRefCount {};
template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  BSTSmartPointer() : pPtr(0) {}
  template <class U> BSTSmartPointer(const BSTSmartPointer<U, RefCount> &arOther) : pPtr(arOther.pPtr) {
    if (pPtr)
      _InterlockedIncrement(&pPtr->uiRefCount);
  }
  ~BSTSmartPointer() {
    T *pold = pPtr;
    if (pold && _InterlockedDecrement(&pold->uiRefCount) == 0)
      delete pold;
  }
  const BSTSmartPointer &operator=(T *apPtr);
  void reset() {
    T *pold = pPtr;
    if (pold) {
      pPtr = 0;
      if (_InterlockedDecrement(&pold->uiRefCount) == 0)
        delete pold;
    }
  }
  T *operator->() const { return pPtr; }
  operator bool() const { return pPtr != 0; }
  T *pPtr;
};

extern void *FUN_1400030d0(unsigned __int64 aSize);

class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  void SetAngleToFace(float afAngle, float afTolerance) {
    ucGoalClientData &= ~8;
    ucGoalClientData |= 4;
    fGoalAngle = afAngle;
    if (afTolerance != FLT_MIN)
      fGoalAngleTolerance = afTolerance;
  }
  void SetGoalType(bool abSoft) {
    ucGoalClientData &= ~3;
    ucGoalClientData |= abSoft ? 1 : 2;
  }
  void SetPreferPreferredPath(bool abPrefer) {
    if (abPrefer)
      usFlags |= 8;
    else
      usFlags &= ~8;
  }
  volatile long uiRefCount;
  char pad0c[0x48 - 0xc];
  float fGoalAngle;
  float pad4c[2];
  float fGoalAngleTolerance;
  NiPoint3 GoalLocation;
  char pad64[0x83 - 0x64];
  unsigned char ucGoalClientData;
  char pad84[0xba - 0x84];
  unsigned short usFlags;
  char padbc[0x140 - 0xbc];
};
class PathingRequest : public BSPathingRequest {
public:
  PathingRequest();
  virtual ~PathingRequest();
  // The caller skips construction on a null allocation.
  static void *operator new(size_t aSize) throw() { return FUN_1400030d0(aSize); }
};
extern unsigned int FUN_14077b640();
extern unsigned int FUN_1407926c0();

#define VF1(n) virtual void unresolved_vfunc_##n();
class IAIWorldLocation {
public:
  virtual ~IAIWorldLocation();
  VF1(l1) VF1(l2) VF1(l3) VF1(l4)
  virtual bool IsAtLocation(TESObjectREFR *apRef) const;
  virtual float GetAngle() const;
  virtual const NiPoint3 *GetLocation() const;
  virtual TESObjectCELL *GetCell() const;
  virtual TESWorldSpace *GetWorldSpace() const;
  VF1(l10)
  virtual float GetRadius() const;
  virtual bool unresolved_vfunc_l12() const;
  virtual bool HasAngle() const;
  VF1(l14)
  virtual float GetAngleTolerance() const;
  VF1(l16) VF1(l17)
  virtual ObjectRefHandle GetTargetHandle() const;
  VF1(l19)
  virtual bool unresolved_vfunc_l20() const;
};
class IPackageDataAIWorldLocationHandle {
public:
  virtual ~IPackageDataAIWorldLocationHandle();
  VF1(h1)
  virtual const PackageLocation *GetPackageLocation() const;
};

#undef VF1

struct PackageContext {
  Actor *actor;
};
class BGSProcessContext {
public:
  PackageContext *package;
  BGSProcedureTravelExecState *state;
};

extern TESPackage *FUN_140e2a710(AIProcess *self);
template <class H> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry DAT_1438cd030[];

// The static lookup takes a handle and an output reference without a manager instance.
// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

extern bool FUN_140da75a0(Actor const *self);
extern bool FUN_140d89e60(Actor const *self);
extern bool FUN_140e0fe20(Actor const *self);
// The output is compared directly with spRequest and released as a request at the end of the block.
extern bool FUN_140dae8e0(Actor const *self, BSTSmartPointer<BSPathingRequest> &);
extern bool FUN_140daf7c0(Actor const *self);
extern bool FUN_140daf860(Actor const *self);
extern bool FUN_140daf7a0(Actor const *self);
extern void FUN_140db0f00(Actor *self, bool aValue);
extern void FUN_140d81060(Actor *self);
extern bool FUN_140d79b00(Actor *self, bool abIncludeMount);
extern bool FUN_140486970(TESObjectREFR const *self);
extern void FUN_140d812f0(Actor *self, TESObjectREFR *apLandingMarker, bool abAllowSearch,
                          bool abAllowSearchNearDest, bool abUseFlightHeightOffset, bool abProceduralCrashLandC);
extern void FUN_140d81530(Actor *self, const PackageLocation *apPackLoc, bool abAllowSearch,
                          bool abAllowSearchNearDest, bool abUseFlightHeightOffset);
extern bool FUN_1406c0d00(BGSProcessContext &arContext, bool abMount);
extern bool FUN_1406a2e00(BGSAIOperationsMeter *self);
extern void FUN_140daf050(Actor *self, const BSTSmartPointer<BSPathingRequest> &aspRequest,
                          const NiPoint3 &aGoalLocation, TESObjectCELL *apCell, TESWorldSpace *apWorldSpace,
                          float afTargetRadius, BSPathingAvoidNodeArray *apAvoidNodes, bool bWalkingExitsOnly);
extern bool FUN_140dae310(Actor *self, const BSTSmartPointer<BSPathingRequest> &aspPathingRequest);
extern void FUN_140e36080(AIProcess *self, const NiPoint3 &loc);
extern bool FUN_1406a2db0(BGSAIOperationsMeter *self);
extern const NiPoint3 *FUN_140e360b0(AIProcess const *self);
extern void FUN_1406a2df0(BGSAIOperationsMeter *self);
extern void FUN_140daeda0(Actor *self, float afDecelerationMult);
extern bool FUN_140daf800(Actor const *self);
extern void FUN_1407170e0(BGSProcessContext *self);
extern bool FUN_140e2adf0(AIProcess const *self);
extern void FUN_140e738c0(AIProcess *self);
extern bool FUN_140e45ec0(AIProcess const *self);
extern int FUN_140e45df0(AIProcess const *self);
extern bool FUN_140daea10(Actor *self, float afTargetAngle, float afAngleTolerance);
extern bool FUN_140717cc0(TESPackage *self);
extern void FUN_140e3bf50(AIProcess *self, float afTime);

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  volatile long uiRefCount;
};
class EquippedItemData : public NiRefObject {};
class BGSEquipSlot;
struct BGSObjectInstance {
  TESForm *pObject;
  BSTSmartPointer<TBO_InstanceData> spInstanceData;
};
struct BGSEquipIndex {
  unsigned int uiIndex;
};
struct EquippedItem {
  BGSObjectInstance Item;
  const BGSEquipSlot *pEquipSlot;
  BGSEquipIndex EquipIndex;
  NiPointer<EquippedItemData> spData;
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  // The element releases run in the caller before the buffer is freed.
  __forceinline ~BSScrapArray() {
    if (this->data) {
      T *pitems = static_cast<T *>(this->data);
      const uint32_t n = size;
      for (uint32_t i = 0; i < n; ++i, ++pitems)
        pitems->~T();
      this->Deallocate();
      size = 0;
    }
  }
};
struct CollectEquippedFunc {
  BSScrapArray<EquippedItem> *pitemArray;
};
extern void FUN_140705010(AIProcess *, unsigned char, const CollectEquippedFunc &);
extern void FUN_140e1c650(ActorEquipManager *self, Actor *apActor,
                          const BSScrapArray<EquippedItem> &arEquippedItemArray, bool abQueueEquip);

extern __declspec(thread) unsigned int DAT_146a8c9c0;
struct MemoryTagScope {
  MemoryTagScope(unsigned int auiTag) : uiSavedTag(DAT_146a8c9c0) { DAT_146a8c9c0 = auiTag; }
  ~MemoryTagScope() { DAT_146a8c9c0 = uiSavedTag; }
  unsigned int uiSavedTag;
};

extern BGSAIOperationsMeter *DAT_145a01710;
extern Actor *DAT_1459d6fd0;
extern ActorEquipManager *DAT_1459d75c8;
extern float DAT_14371af70;
extern float DAT_14371af88;

inline float SqrLength(const NiPoint3 &arPoint) {
  return arPoint.x * arPoint.x + arPoint.y * arPoint.y + arPoint.z * arPoint.z;
}
inline bool ModifiedFlag21(const ActorPackage *apPackage) { return (apPackage->iModifiedPackageFlag >> 21) & 1; }

class BGSProcedureTravelExecState {
public:
  virtual ~BGSProcedureTravelExecState();

protected:
  void ProcessHigh(BGSProcessContext &arContext, bool abRideHorse);

  void UpdateActorSpeed(BGSProcessContext &arContext, float afRadius);
  bool GetUseSoftRadius() const;
  const IAIWorldLocation *pDestination;
  const IPackageDataAIWorldLocationHandle *pPackLocData;
  BSTSmartPointer<PathingRequest> spRequest;
  bool bNewPackage;
  bool bDoneClothesChange;
  bool bPreferPreferredPath;
  bool bAtDestination;
  bool bForceSoftRadius;
  bool bForceHardRadius;
  bool bIgnoreHeading;
  bool bSearchForLandingSite;
  bool bAllowWarpingInDialogue;
  bool bTriggeredLandingProcedure;
};

class DestinationReference : public NiPointer<TESObjectREFR> {
public:
  explicit DestinationReference(const ObjectRefHandle &handle) { FUN_14000ac90(handle, *this); }
};

// src: PC_PDB_2019 0x140702c70
void BGSProcedureTravelExecState::ProcessHigh(BGSProcessContext &arContext, bool abRideHorse) {
  Actor *pactor = arContext.package->actor;
  bNewPackage = false;
  AIProcess *pprocess = pactor->pCurrentProcess;
  if (!pprocess)
    return;
  TESPackage *ppackage = FUN_140e2a710(pprocess);
  if (!ppackage)
    return;
  bool bdone;
  if (spRequest && FUN_14077b640() == FUN_1407926c0())
    spRequest.reset();
  const float fradius = pDestination->GetRadius();
  bool bpathFailed = false;
  bool bpathing = false;
  bool bpathComplete = true;
  const int istate = QueryTravelState(pactor);
  DestinationReference spdestRef(pDestination->GetTargetHandle());
  const bool bself = spdestRef && spdestRef == pactor;
  if (FUN_140da75a0(pactor) ||
      (bAtDestination && (FUN_140d89e60(pactor) || pDestination->IsAtLocation(pactor) || bself)))
    bdone = true;
  else
    bdone = false;
  bool bpassenger = false;
  if (!bdone) {
    bpassenger = FUN_140e0fe20(pactor);
    if (abRideHorse && bpassenger)
      bdone = true;
  }
  if (bdone) {
    spRequest.reset();
  } else {
    bAtDestination = bdone = false;
    BSTSmartPointer<BSPathingRequest> spactorCurrentRequest;
    FUN_140dae8e0(pactor, spactorCurrentRequest);
    bool bwithin = false;
    if (spRequest && spRequest.pPtr == spactorCurrentRequest.pPtr) {
      const bool bdestIsActor = spdestRef && AsActor(spdestRef);
      const NiPoint3 diff = spRequest->GoalLocation - *pDestination->GetLocation();
      const float flimit = bdestIsActor ? DAT_14371af70 : DAT_14371af88;
      bwithin = flimit * flimit > SqrLength(diff);
    }
    if (bwithin) {
      bpathComplete = FUN_140daf7c0(pactor);
      bpathFailed = FUN_140daf860(pactor);
      bpathing = FUN_140daf7a0(pactor);
      bdone = bAtDestination = bpathComplete && !bpathFailed;
    }
    if (bTriggeredLandingProcedure)
      bTriggeredLandingProcedure = !IsFlying(pactor);
  }
  if (!bdone && !bTriggeredLandingProcedure) {
    if ((bpathComplete || bpathFailed) && !bAtDestination) {
      if (bpathFailed) {
        spRequest.reset();
        FUN_140db0f00(pactor, bAllowWarpingInDialogue);
        FUN_140d81060(pactor);
        return;
      }
      if (FUN_140d79b00(pactor, false)) {
        TravelMethods(pactor)->notify249(pactor);
        return;
      }
      if (!FUN_140d79b00(pactor, false)) {
        if (IsFlying(pactor)) {
          TESObjectREFR *pdestRef = spdestRef;
          if (pdestRef) {
            if (!FUN_140486970(pdestRef)) {
              if (pactor->nFlyState == 2) {
                FUN_140d812f0(pactor, pdestRef, false, bSearchForLandingSite, false, false);
                bTriggeredLandingProcedure = true;
              } else {
                TravelMethods(pactor)->notify249(pactor);
              }
            }
          } else if (pPackLocData) {
            FUN_140d81530(pactor, pPackLocData->GetPackageLocation(), false, bSearchForLandingSite, false);
          }
          return;
        }
        if (!FUN_1406c0d00(arContext, abRideHorse) && !bpassenger && !bself) {
          if (FUN_1406a2e00(DAT_145a01710)) {
            BGSProcedureTravelExecState *pstate = arContext.state;
            {
              MemoryTagScope tag(0x4a);
              UpdateActorSpeed(arContext, fradius);
              spRequest = new PathingRequest;
              FUN_140daf050(pactor, spRequest, *pDestination->GetLocation(), pDestination->GetCell(),
                            pDestination->GetWorldSpace(), fradius, 0, false);
            }
            if (pDestination->HasAngle() && !bIgnoreHeading) {
              const float fangle = pDestination->GetAngle();
              spRequest->SetAngleToFace(fangle, pDestination->GetAngleTolerance());
            }
            spRequest->SetGoalType(GetUseSoftRadius());
            spRequest->SetPreferPreferredPath(pstate->bPreferPreferredPath);
            if (TravelMethods(pactor)->query90(pactor) && pDestination->unresolved_vfunc_l20())
              spRequest->ucGoalClientData |= 0x10;
            if (!FUN_140dae310(pactor, spRequest))
              return;
            FUN_140e36080(pprocess, *pDestination->GetLocation());
            bpathFailed = FUN_140daf860(pactor);
            bpathComplete = FUN_140daf7c0(pactor);
            bdone = (bpathComplete || pactor == DAT_1459d6fd0) && bAtDestination;
          }
        }
      }
    }
    if (bpathing && !bdone && !bself && !FUN_140d79b00(pactor, false) && FUN_1406a2db0(DAT_145a01710) &&
        pDestination->unresolved_vfunc_l12()) {
      const NiPoint3 *plast = FUN_140e360b0(pprocess);
      if (plast) {
        const bool bdestIsActor = spdestRef && AsActor(spdestRef);
        const NiPoint3 last = *plast;
        NiPoint3 diff = last;
        diff -= *pDestination->GetLocation();
        const float flimit = bdestIsActor ? DAT_14371af70 : DAT_14371af88;
        if (SqrLength(diff) > flimit * flimit || (!bAtDestination && bpathComplete)) {
          if (!FUN_1406c0d00(arContext, abRideHorse)) {
            MemoryTagScope tag(0x4a);
            FUN_1406a2df0(DAT_145a01710);
            UpdateActorSpeed(arContext, fradius);
            spRequest = new PathingRequest;
            FUN_140daf050(pactor, spRequest, *pDestination->GetLocation(), pDestination->GetCell(),
                          pDestination->GetWorldSpace(), fradius, 0, false);
            spRequest->SetGoalType(GetUseSoftRadius());
            spRequest->SetPreferPreferredPath(bPreferPreferredPath);
            if (pDestination->HasAngle() && !bIgnoreHeading)
              spRequest->SetAngleToFace(pDestination->GetAngle(), pDestination->GetAngleTolerance());
            if (TravelMethods(pactor)->query90(pactor) && pDestination->unresolved_vfunc_l20())
              spRequest->ucGoalClientData |= 0x10;
            if (!FUN_140dae310(pactor, spRequest))
              return;
            FUN_140e36080(pprocess, *pDestination->GetLocation());
            bpathFailed = FUN_140daf860(pactor);
            bpathComplete = FUN_140daf7c0(pactor);
          }
        }
      }
    }
    if (bdone) {
      if (!FUN_140daf800(pactor))
        FUN_1407170e0(&arContext);
    } else if (FUN_140d79b00(pactor, false)) {
      TravelMethods(pactor)->notify249(pactor);
    }
    if (bself) {
      if (!FUN_140d79b00(pactor, false))
        FUN_140daeda0(pactor, 1.0f);
      bAtDestination = bself;
    }
    return;
  }
  if (!FUN_140e2adf0(pprocess))
    FUN_140e738c0(pprocess);
  if (GetActorFlag22(pactor) && !bIgnoreHeading && pDestination->HasAngle() && istate == 0 &&
      !FUN_140e45ec0(pprocess) && FUN_140e45df0(pactor->pCurrentProcess) == 0) {
    FUN_140daea10(pactor, pDestination->GetAngle(), pDestination->GetAngleTolerance());
  }
  if (ppackage->GetPackFlag1() && !FUN_140717cc0(ppackage))
    FUN_140e3bf50(pprocess, 0.0f);
  const ActorPackage *pcurrent = pprocess->CurrentPackage.pPackage ? &pprocess->CurrentPackage : 0;
  if (!bDoneClothesChange && pcurrent && ModifiedFlag21(pcurrent)) {
    bDoneClothesChange = true;
    BSScrapArray<EquippedItem> itemArray;
    CollectEquippedFunc collectA = {&itemArray};
    FUN_140705010(pactor->pCurrentProcess, 0x2b, collectA);
    CollectEquippedFunc collectB = {&itemArray};
    FUN_140705010(pactor->pCurrentProcess, 0x2c, collectB);
    FUN_140e1c650(DAT_1459d75c8, pactor, itemArray, false);
  }
  FUN_1407170e0(&arContext);
}
}   // namespace f4m_140702c70
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("VF1")
