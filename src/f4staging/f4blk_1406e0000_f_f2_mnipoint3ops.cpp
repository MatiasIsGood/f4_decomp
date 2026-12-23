// src/f4staging/f4blk_1406e0000_f_f2_mnipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <float.h>
#include <intrin.h>
#include <math.h>

// @f4 0x1406ef6f0
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_1406ef6f0 {
#define NIPOINT3OPS_SPECIAL_MEMBERS

class Actor;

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
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) throw()
      : iBits(aRhs.iBits) {}
  const unsigned *QHandle() const { return &iBits; }
  unsigned int iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  template <class U>
  BSPointerHandle(const BSPointerHandle<U, Handle> &rhs) : Handle(rhs) {}
};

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

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ReferenceHandle;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    ReferenceManager;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char transformData[0xd0 - 0x30];
  NiPoint3 Location;
  bool HasFormFlag(unsigned bit) const { return (iFormFlags >> bit) & 1; }
};
class AIProcess;
class Actor : public TESObjectREFR {
public:
  char movementData[0x300 - sizeof(TESObjectREFR)];
  AIProcess *pCurrentProcess;
  ActorHandle GetActorHandle() throw();
};
class PatrolActorPackageData {
public:
  void *dispatch;
  unsigned eState;
  float fCurrentTimeAtReference;
  ReferenceHandle GetCurrentReference() throw();
};
class BGSProcedurePatrolExecState {
public:
  void *dispatch;
  float fStandardPatrolPointRadius;
  PatrolActorPackageData *pPatrolData;

protected:
  friend class BGSProcedurePatrol;
  float GetPatrolPointRadius() const throw();
};
struct BGSProcessContextData {
  Actor *pActor;
};
class BGSProcessContext {
public:
  BGSProcessContextData *pData;
  BGSProcedurePatrolExecState *pExecState;
  void SetNodeFailed() throw();
  void AtReference() {
    BGSProcedurePatrolExecState *current = pExecState;
    current->pPatrolData->fCurrentTimeAtReference = 0;
    current->pPatrolData->eState = 3;
  }
};
class BGSProcedurePatrol {
protected:
  void StartTravelToRefLow(BGSProcessContext &, bool) const throw();
  float TravelingToNextRefLow(BGSProcessContext &, bool, float) const throw();
};
class PlayerCharacter;
extern PlayerCharacter *DAT_145aa4388;
class ActorPackage {
public:
  char packageAndTarget[0x24];
  unsigned flags;
  bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
};
class BSPathingLocation {
public:
  NiPoint3 Location;
  void *pNavMesh, *pNavMeshes, *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  ~BSPathingLocation() throw();
};
class BSPathingLockData {
public:
  virtual ~BSPathingLockData() throw();
};
class PathingLockData : public BSPathingLockData {
public:
  char lockState[0x48 - sizeof(BSPathingLockData)];
  PathingLockData(const unsigned *, bool) throw();
  virtual ~PathingLockData() throw();
};
class Pathing {
public:
  BSPathingLocation MakePathingLocation(const Actor *) throw();
  BSPathingLocation MakePathingLocation(const TESObjectREFR *) throw();
};
extern Pathing *DAT_1458cd038;
extern bool FUN_140e99520(PlayerCharacter *self) throw();
extern class ActorPackage *FUN_140e72d30(AIProcess *self) throw();
extern float FUN_14040f6f0(TESObjectREFR const *self,
                           class TESObjectREFR const *apRef, bool abDisabled,
                           bool abSameSpace, bool abDiffZHeight) throw();
extern int FUN_140e3bae0(AIProcess *self, class Actor *apActor,
                         float afDistanceSq, float afShortDistSq,
                         float afLongDistSq, bool balarmcombat,
                         bool abpuretravel) throw();
extern void FUN_140e3bc40(AIProcess *self, class Actor *apActor, int emovemode,
                          bool abCheckAlwaysRun) throw();
extern bool FUN_1403eb220(class TESObjectREFR const *apRef1,
                          class TESObjectREFR const *apRef2,
                          bool abSameIfSameLandData) throw();
extern float FUN_140d87060(Actor const *self) throw();
extern bool FUN_140daf860(Actor const *self) throw();
extern float FUN_14076acd0(Pathing *self,
                           class BSPathingLocation const &aOrigin,
                           class BSPathingLocation const &aDestination,
                           float aMaxDist,
                           class BSPathingLockData *apActorLockData,
                           int aeDoorLockDisp) throw();
extern void FUN_140daeec0(Actor *self) throw();
extern void FUN_140d85230(Actor *self, class TESObjectREFR *apMarker,
                          bool abUseFollowerSpacing,
                          bool abMoveFollowersEvenIfVisible,
                          bool abUpdateData) throw();
extern bool FUN_140daf7c0(Actor const *self) throw();

// src: PC_PDB_2019 0x1406ef6f0
float BGSProcedurePatrol::TravelingToNextRefLow(BGSProcessContext &arContext,
                                                bool abRideHorse,
                                                float afTimeRemaining) const
    throw() {
  Actor *actor = arContext.pData->pActor;
  BGSProcedurePatrolExecState *state = arContext.pExecState;
  AIProcess *process = actor->pCurrentProcess;
  if (!process)
    return 0;
  ReferenceHandle href = state->pPatrolData->GetCurrentReference();
  NiPointer<TESObjectREFR> spref;
  ReferenceManager::GetSmartPointer(href, spref);
  if (!spref) {
    arContext.SetNodeFailed();
    return 0;
  }
  bool teleport = false;
  if (FUN_140e99520(DAT_145aa4388))
    teleport = true;
  else if (FUN_140daf860(actor)) {
    StartTravelToRefLow(arContext, abRideHorse);
    return 0;
  }
  int mode = 65;
  ActorPackage *package = FUN_140e72d30(process);
  bool alwaysRun = false;
  if (package->HasFlag(13)) {
    float distSq = FUN_14040f6f0(actor, spref, false, false, true);
    alwaysRun = distSq > 4096;
    if (alwaysRun) {
      float radius = state->GetPatrolPointRadius();
      float shortDist = radius * radius;
      mode = FUN_140e3bae0(process, actor, distSq, shortDist, shortDist * 4,
                           false, false);
    }
  }
  FUN_140e3bc40(process, actor, mode, alwaysRun);
  if (teleport) {
    bool sameSpace = FUN_1403eb220(actor, spref, true);
    float speed = FUN_140d87060(actor);
    speed = speed > 1.f ? speed : 1.f;
    float distance;
    if (sameSpace) {
      NiPoint3 delta = spref->Location - actor->Location;
      distance =
          sqrtf(delta.y * delta.y + delta.x * delta.x + delta.z * delta.z);
    } else {
      PathingLockData actorLockData(actor->GetActorHandle().QHandle(), true);
      BSPathingLocation start = DAT_1458cd038->MakePathingLocation(actor);
      BSPathingLocation end = DAT_1458cd038->MakePathingLocation(spref);
      distance =
          FUN_14076acd0(DAT_1458cd038, start, end, 4096, &actorLockData, 0);
    }
    if (distance != FLT_MAX) {
      afTimeRemaining -= distance / speed;
      arContext.AtReference();
      FUN_140daeec0(actor);
      FUN_140d85230(actor, spref, true, false, false);
      if (actor->HasFormFlag(5))
        afTimeRemaining = 0;
    } else
      afTimeRemaining = 0;
  } else if (FUN_140daf7c0(actor))
    arContext.AtReference();
  else
    afTimeRemaining = 0;
  return afTimeRemaining;
}
}   // namespace f4m_1406ef6f0
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
