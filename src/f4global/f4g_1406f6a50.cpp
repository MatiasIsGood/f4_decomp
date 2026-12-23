#define BSSPINLOCK_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "Actor.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <float.h>
#include "NiPoint3.h"

class AIProcess;
class TESQuest;
class TESIdleForm;
class Calendar;
class BSActorPathingMessageQueue;
class BGSProcedureSandboxExecState;
class BGSProcessContext;
struct PackageContext {
  Actor *actor;
  TESQuest *quest;
};
class BGSProcessContext {
public:
  PackageContext *package;
  TESQuest *GetQuest() const { return package->quest; }
};
extern unsigned DAT_1438cce04;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
static inline ObjectRefHandle invalidTarget() {
  ObjectRefHandle h;
  h.iBits = DAT_1438cce04;
  return h;
}

struct SubgraphIdentifier {
  unsigned __int64 id;
};
extern void FUN_1406f65b0(BGSProcedureSandboxExecState *self);
extern void FUN_1406faa00(BGSProcedureSandboxExecState *self,
                          class Actor &arActor, class TESQuest *apQuest,
                          bool abInitializingProcedure);
extern void *FUN_14000da30(BSActorPathingMessageQueue *self,
                           unsigned int deleteFlags);
extern unsigned int FUN_1406f72b0(BGSProcedureSandboxExecState const *self,
                                  class Actor &arActor);
// Each resolver fills a single owning pointer. Its caller releases the handle reference.
template<class T> struct HandleOwner;
typedef HandleOwner<TESObjectREFR> RefOwner;
typedef HandleOwner<Actor> ActorOwner;
extern void FUN_140dafed0(Actor *self);
extern void FUN_140e39fd0(AIProcess *self);
extern bool FUN_14047c180(TESObjectREFR *self, unsigned int aiMarkerIndex,
                          class Actor *apActor, bool abVal,
                          bool abAllowOverwriting);
extern void FUN_140e75350(AIProcess *self, unsigned int aiId);
extern void FUN_140e752f0(AIProcess *self,
                          class TESIdleForm const *apFurnitureIdle);
extern void FUN_140e75640(AIProcess *self,
                          class NiPoint3 const &arPoint);
extern void FUN_140e75690(AIProcess *self, float afAngle);
extern void
FUN_140e75730(AIProcess *self,
              struct SubgraphIdentifier const &arNewSubgraphID);
extern void FUN_140e756e0(AIProcess *self, float afNewTimeTargetC);
extern void FUN_140e75800(AIProcess *self, float afLeftFootAnimTime,
                          float afRightFootTime);
extern void FUN_140e39170(AIProcess *self, class Actor const &arActor,
                          class TESObjectREFR &arFurniture,
                          bool abResetFurnitureAnimPlayed);
extern unsigned int FUN_14047c6e0(TESObjectREFR *self, class Actor *apActor,
                                  bool abIgnoreReservations);
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
extern float FUN_140d1dae0(Calendar const *self);
extern float FUN_14065d660(float afEngergyLevel, int aiProcIndex);
extern bool FUN_1406f6500(BGSProcedureSandboxExecState const *self);
// The three setters receive the address of a separate copy of each handle.
extern void FUN_1406f5e30(BGSProcedureSandboxExecState *, BGSProcessContext &,
                          int, const ObjectRefHandle&);
extern void FUN_140e77e90(AIProcess *, Actor &, const ObjectRefHandle&);
// GetMarkerUser takes the object first and returns its handle through the second argument.
extern const ActorHandle& FUN_14047bd90(const TESObjectREFR *, ActorHandle&, unsigned, bool);
// SetTarget also takes a pointer to a temporary copy of the handle.
extern void FUN_140e2a2a0(AIProcess *, Actor *, const ObjectRefHandle&);
extern void FUN_141b10d00(BSTArrayBase *);
extern void FUN_1414a5bd0(SubgraphIdentifier *);
extern float DAT_145ac7a08;
extern Calendar *DAT_1458d0ac0;
extern const int DAT_143740530[];
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject* spPointer;
};
extern HandleEntry DAT_1438cd030[];

template<class T>
struct HandleOwner {
  T *ptr;
  HandleOwner() : ptr(0) {}
  ~HandleOwner() {
    if (ptr)
      ptr->BSHandleRefObject::DecRefCount();
  }
  HandleOwner& operator=(T* object) {
    if (ptr != object) {
      T *old = ptr;
      if (object)
        object->BSHandleRefObject::IncRefCount();
      ptr = object;
      if (old)
        old->BSHandleRefObject::DecRefCount();
    }
    return *this;
  }
};

// @f4-second-body 0x14000ab60
bool FUN_14000ab60(ObjectRefHandle& aHandle, RefOwner& spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry& rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR*>(rEntry.spPointer);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.ptr->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}

// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle& aHandle, ActorOwner& spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry& rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<Actor*>(rEntry.spPointer);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.ptr->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}
// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const ObjectRefHandle& aHandle, RefOwner& spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry& rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR*>(rEntry.spPointer);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.ptr->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}


class BSActorPathingMessageQueue {
public:
  long refs;

  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  struct Messages {
    unsigned capacity;
    __declspec(align(8)) char localMessages[24];
    BSTArrayBase count;
    Messages() : capacity(0x80000000) { FUN_141b10d00(&count); }
  } MessagesA;
  BSSpinLock MessagesALock;
  BSActorPathingMessageQueue() : refs(0), MessagesALock() {}
};
static_assert(sizeof(BSActorPathingMessageQueue) == 56, "Queue size");
struct QueuePtr {
  BSActorPathingMessageQueue *ptr;
  void operator=(BSActorPathingMessageQueue *p) {
    BSActorPathingMessageQueue *old = ptr;
    if (p != old) {
      if (p)
        _InterlockedIncrement(&p->refs);
      ptr = p;
      if (old && !_InterlockedDecrement(&old->refs))
        FUN_14000da30(old, 1);
    }
  }
};
struct PathRequest {
  virtual ~PathRequest();
  long refCount;
};
struct SandBoxTarget {
  ObjectRefHandle hTarget;
  int eProcedure, iBaseScore;
  unsigned iFurnitureIndex;
  int iCachedScore;
};
struct EntryData {
  NiPoint3 position;
  const TESIdleForm *idle;
  SubgraphIdentifier subgraph;
  float angle, left, right;
  EntryData() { FUN_1414a5bd0(&subgraph); }
};
struct SandboxFurnitureInfo {
  unsigned status;
  PathRequest *path;
  EntryData entryData;
  unsigned marker;
  char queryState[12];
};
static_assert(sizeof(SandboxFurnitureInfo) == 80, "Furniture record size");
template <class T>
class SandboxArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T &operator[](unsigned idx) { return static_cast<T *>(data)[idx]; }
};
class BGSProcedureSandboxExecState {
public:
  void *vftable;
  unsigned eState;
  SandboxArray<SandBoxTarget> PotentialTargets;
  SandboxArray<SandboxFurnitureInfo> PotentialFurnitures;
  void *pLocation, *pAllowedTargets;
  PathRequest *spPathRequest;
  QueuePtr spPathToFurnitureQueue;
  int iNumPendingPathRequests;
  unsigned uiBitFlag;
  int eProcedure;
  void *pProcedureExecState;
  char TargetWrapper[32];
  float fProcedureDuration, fLastTimeChanged;
  float NextTimeToChangeLocations, NextTimeToScanWorld, AtLocationLongEnough;
  int iIdleMarkers;
  float HeightUp, HeightDown;
  ObjectRefHandle hCurrentTargetObject;
  unsigned char cCurrentTargetMarker;
  ObjectRefHandle hPrevTargetObject;
  unsigned iActivityStartDay;
  float fActivityStartHour, fActivityDuration, fEnergy, fMinWanderDist;
  int eActivity;
  unsigned char ucProcedureWeight[7];
  bool bStarted, bShouldPickNewProcedure, bChair, bBed, bWanderPreferred,
      bMightHaveNextLocation, bReservationWasStolen;
  bool hasFurnitureForActivity() const {
    switch (eActivity) {
    case 0:
      return bBed;
    case 1:
    case 2:
    case 3:
      return bChair;
    default:
      return false;
    }
  }
  void clearActivityFurniture() {
    switch (eActivity) {
    case 0:
      bBed = false;
      break;
    case 1:
    case 2:
    case 3:
      bChair = false;
      break;
    }
  }

protected:
  unsigned PickProcedure(BGSProcessContext &, Actor &, bool, unsigned,
                         bool);
};
// src: PC_PDB_2019 0x1406f6a50
unsigned BGSProcedureSandboxExecState::PickProcedure(
    BGSProcessContext &arContext, Actor &arActor, bool abInitializingProcedure,
    unsigned auiNextTargetIndex, bool abUseFurnitureInfo) {
  bStarted = true;
  bShouldPickNewProcedure = false;
  bool sameProcedure = true;
  if (auiNextTargetIndex == ~0u) {
    FUN_1406f65b0(this);
    if (!(NextTimeToScanWorld - DAT_145ac7a08 > 0.f) || abInitializingProcedure)
      FUN_1406faa00(this, arActor, arContext.GetQuest(),
                    abInitializingProcedure);
    spPathToFurnitureQueue = new BSActorPathingMessageQueue;
    for (unsigned i = 0; i < PotentialFurnitures.size; ++i) {
      PathRequest *old = PotentialFurnitures[i].path;
      if (old) {
        PotentialFurnitures[i].path = 0;
        if (!_InterlockedDecrement(&old->refCount))
          delete old;
      }
      PotentialFurnitures[i].status = 0;
    }
    auiNextTargetIndex = FUN_1406f72b0(this, arActor);
    if (auiNextTargetIndex != ~0u) {
      RefOwner spnewTarget;
      FUN_14000ac90(PotentialTargets[auiNextTargetIndex].hTarget, spnewTarget);
      RefOwner spoldTarget;
      FUN_14000ab60(hCurrentTargetObject, spoldTarget);
      if (spoldTarget.ptr != spnewTarget.ptr) {
        int proc = PotentialTargets[auiNextTargetIndex].eProcedure;
        if (proc != 2 && proc != 4 && proc != 5)
          eState = 4;
      }
    }
  }
  if (eState != 4) {
    if (auiNextTargetIndex != ~0u) {
      SandBoxTarget &target = PotentialTargets[auiNextTargetIndex];
      int proc = target.eProcedure;
      RefOwner spnewTarget;
      FUN_14000ac90(target.hTarget, spnewTarget);
      RefOwner spoldTarget;
      FUN_14000ab60(hCurrentTargetObject, spoldTarget);
      if (proc != -1 &&
          (proc != eProcedure || spoldTarget.ptr != spnewTarget.ptr) &&
          (proc != 3 || eProcedure != 2 ||
           (spnewTarget.ptr != spoldTarget.ptr && spoldTarget.ptr)) &&
          (proc != 2 || eProcedure != 3 ||
           (spnewTarget.ptr != spoldTarget.ptr && spnewTarget.ptr))) {
        Actor *actor = arContext.package->actor;
        AIProcess *process = actor->pCurrentProcess;
        FUN_140dafed0(actor);
        FUN_140e39fd0(process);
        sameProcedure = false;
        hPrevTargetObject = hCurrentTargetObject;
        unsigned char previousMarker = cCurrentTargetMarker;
        if (spoldTarget.ptr)
          FUN_14047c180(spoldTarget.ptr, previousMarker, &arActor, false, false);
        FUN_1406f5e30(this, arContext, target.eProcedure, ObjectRefHandle(target.hTarget));
        for (unsigned i = 0; i < 7; ++i) {
          unsigned char old = ucProcedureWeight[i], next = old + 1;
          ucProcedureWeight[i] = next >= old ? next : 255;
        }
        RefOwner spcurrentTargetObject;
        FUN_14000ab60(hCurrentTargetObject, spcurrentTargetObject);
        unsigned marker;
        TESObjectREFR *currentTarget = spcurrentTargetObject.ptr;
        if (abUseFurnitureInfo) {
          SandboxFurnitureInfo &furniture =
              PotentialFurnitures[PotentialTargets[auiNextTargetIndex].iFurnitureIndex];
          EntryData entryData;
          entryData = furniture.entryData;
          marker = furniture.marker;
          cCurrentTargetMarker = static_cast<unsigned char>(marker);
          process = actor->pCurrentProcess;
          if (process) {
            FUN_140e77e90(process, *actor, ObjectRefHandle(hCurrentTargetObject));
            FUN_140e75350(process, marker);
            FUN_140e752f0(process, entryData.idle);
            FUN_140e75640(process, entryData.position);
            FUN_140e75690(process, entryData.angle);
            FUN_140e75730(process, entryData.subgraph);
            if (entryData.left == FLT_MAX && entryData.right == FLT_MAX)
              FUN_140e756e0(process, -1.f);
            else
              FUN_140e75800(process, entryData.left, entryData.right);
            if (currentTarget)
              FUN_140e39170(process, *actor, *currentTarget, true);
          }
        } else {
          if (currentTarget)
            marker = FUN_14047c6e0(currentTarget, &arActor, false);
          else
            marker = ~0u;
          cCurrentTargetMarker = marker == ~0u ? 0 : static_cast<unsigned char>(marker);
        }
        ucProcedureWeight[eProcedure] = 1;
        if (eProcedure == 2) {
          eProcedure = -1;
          RefOwner spprev;
          FUN_14000ab60(hPrevTargetObject, spprev);
          if (spprev.ptr) {
            ActorHandle user;
            const ActorHandle& markerUser = FUN_14047bd90(spprev.ptr, user, previousMarker, false);
            ActorOwner spcurrentUser;
            FUN_140023870(markerUser, spcurrentUser);
            if (!spcurrentUser.ptr || spcurrentUser.ptr == &arActor) {
              FUN_14047c180(spprev.ptr, marker, &arActor, true, false);
              eProcedure = 2;
              ObjectRefHandle& current = hCurrentTargetObject;
              current = hPrevTargetObject;
              cCurrentTargetMarker = previousMarker;
              FUN_14000ab60(current, spcurrentTargetObject);
            }
          }
        }
        FUN_140e2a2a0(arActor.pCurrentProcess, &arActor, ObjectRefHandle(hCurrentTargetObject));
        fLastTimeChanged = FUN_140d1dae0(DAT_1458d0ac0);
        eState = 1;
      }
      if (eProcedure == -1)
        bShouldPickNewProcedure = true;
      else if (sameProcedure) {
        fProcedureDuration = FUN_14065d660(fEnergy, eProcedure);
        fLastTimeChanged = FUN_140d1dae0(DAT_1458d0ac0);
      }
    } else {
      bShouldPickNewProcedure = true;
      eProcedure = -1;
    }
    if (FUN_1406f6500(this)) {
      bool usingFurniture = hasFurnitureForActivity();
      if (usingFurniture && eProcedure != DAT_143740530[eActivity] &&
          !(eProcedure == 2 && DAT_143740530[eActivity] == 3)) {
        clearActivityFurniture();
      }
    }
    if (bReservationWasStolen) {
      bReservationWasStolen = false;
      if (sameProcedure || eProcedure == -1) {
        bShouldPickNewProcedure = false;
        FUN_1406f5e30(this, arContext, 4, invalidTarget());
      }
    }
  }
  return auiNextTargetIndex;
}
