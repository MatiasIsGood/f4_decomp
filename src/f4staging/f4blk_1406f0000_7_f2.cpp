// src/f4staging/f4blk_1406f0000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <intrin.h>
#include <float.h>

// @f4 0x1406f79b0
namespace f4m_1406f79b0 {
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

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ReferenceHandle;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    ReferenceManager;
class MarkerUserPointer : public NiPointer<TESObjectREFR> {
public:
  explicit MarkerUserPointer(const ReferenceHandle handle) {
    ReferenceManager::GetSmartPointer(handle, *this);
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  ActorHandle GetMarkerUser(unsigned, bool) const;
};
class ActorState {
public:
  virtual void unresolved_vfunc_0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual void slot6();
  virtual void slot7();
  virtual void slot8();
  virtual void slot9();
  virtual void slot10();
  virtual void slot11();
  virtual void slot12();
  virtual void slot13();
  virtual void slot14();
  virtual void slot15();
  virtual void slot16();
  virtual void slot17();
  virtual void slot18();
  virtual void slot19();
  virtual void slot20();
  virtual void slot21();
  virtual void slot22();
  virtual void slot23();
  virtual void slot24();
  virtual void slot25();
  virtual void slot26();
  virtual void slot27();
  virtual void slot28();
  virtual void slot29();
  virtual void slot30();
  virtual void slot31();
  virtual void slot32();
  virtual void slot33();
  virtual void slot34();
  virtual void slot35();
  virtual unsigned GetSitSleepState() const;
};
class Actor : public TESObjectREFR {
public:
  char referenceAndMagicTarget[0x128 - sizeof(TESObjectREFR)];
  ActorState state;
  void StopInteractingQuick(bool, bool, bool);
};
class Calendar;
extern Calendar *DAT_1458d0ac0;
extern float FUN_140d1dae0(const Calendar *);
extern bool FUN_140daf800(const Actor *);
extern bool FUN_140db03e0(Actor *, NiPoint3 &);
extern float FUN_14040f5b0(const TESObjectREFR *, const NiPoint3 &);
extern ActorHandle DAT_145aa4390;
extern unsigned DAT_1438cce04;
extern float DAT_14371bd08;
extern const float DAT_142cb8f90;
extern int DAT_143740530[];
struct AITimeStamp {
  float fTimeStamp;
  AITimeStamp() : fTimeStamp(-FLT_MAX) {}
};
template <class T> struct SandboxArray : BSTArrayHeapAllocator, BSTArrayBase {};
class BGSProcedureSandboxExecState {
public:
  void *vftable;
  unsigned eState;
  SandboxArray<struct SandBoxTarget> PotentialTargets;
  SandboxArray<struct SandboxFurnitureInfo> PotentialFurnitures;
  const class IAIWorldLocation *pLocation;
  const class PackageTarget *pAllowedTargets;
  class BSPathingRequest *spPathRequest;
  class BSActorPathingMessageQueue *spPathToFurnitureQueue;
  int iNumPendingPathRequests;
  unsigned uiBitFlag;
  int eProcedure;
  void *pProcedureExecState;
  char TargetWrapper[32];
  float fProcedureDuration, fLastTimeChanged;
  AITimeStamp NextTimeToChangeLocations, NextTimeToScanWorld,
      AtLocationLongEnough;
  int iIdleMarkers;
  float HeightUp, HeightDown;
  ReferenceHandle hCurrentTargetObject;
  unsigned char cCurrentTargetMarker;
  ReferenceHandle hPrevTargetObject;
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

  bool flag(unsigned n) const { return ((uiBitFlag >> n) & 1) != 0; }
  bool MatchesActivity(int desired) const {
    if (eProcedure != desired && (eProcedure != 2 || desired != 3))
      return false;
    return true;
  }

protected:
  bool IsActivityFinished(bool *);
  bool IsActivityActive() const;
  bool ShouldPickNewProcedure(Actor *apActor) throw();
};
// src: PC_PDB_2019 0x1406f79b0
bool BGSProcedureSandboxExecState::ShouldPickNewProcedure(
    Actor *apActor) throw() {
  bool lostFurniture = false;
  if (bBed && !flag(1)) {
    bBed = false;
    lostFurniture = true;
  }
  if (bChair && !flag(4) && !flag(0)) {
    bChair = false;
    lostFurniture = true;
  }
  if (!bReservationWasStolen) {
    NiPointer<TESObjectREFR> sptarget;
    ReferenceManager::GetSmartPointer(hCurrentTargetObject, sptarget);
    if (sptarget) {
      MarkerUserPointer spmarkerUser(
          sptarget->GetMarkerUser(cCurrentTargetMarker, false));
      if (spmarkerUser && spmarkerUser.m_pObject != apActor) {
        bReservationWasStolen = true;
        Actor *actor = spmarkerUser->cFormType == 65
                           ? static_cast<Actor *>(spmarkerUser.m_pObject)
                           : 0;
        if (actor) {
          unsigned state = actor->state.GetSitSleepState();
          if (state == 3 || state == 7)
            apActor->StopInteractingQuick(true, true, true);
        }
      }
    }
  }
  if (FUN_140daf800(apActor)) {
    NiPoint3 goalPt;
    if (FUN_140db03e0(apActor, goalPt)) {
      float distance = DAT_14371bd08;
      NiPointer<Actor> spPlayer;
      ActorManager::GetSmartPointer(DAT_145aa4390, spPlayer);
      if (spPlayer && FUN_14040f5b0(spPlayer, goalPt) < distance * distance)
        bReservationWasStolen = true;
    }
  }
  if (lostFurniture || bReservationWasStolen) {
    hPrevTargetObject.iBits = DAT_1438cce04;
    hCurrentTargetObject.iBits = DAT_1438cce04;
    cCurrentTargetMarker = 255;
    NextTimeToScanWorld = AITimeStamp();
    return true;
  }
  if (bShouldPickNewProcedure || eProcedure == -1 || fProcedureDuration <= 0 ||
      !bStarted || IsActivityFinished(0))
    return true;
  if (IsActivityActive() && hasFurnitureForActivity())
    return !MatchesActivity(DAT_143740530[eActivity]);
  bool result = false;
  float elapsed = FUN_140d1dae0(DAT_1458d0ac0) - fLastTimeChanged;
  if (elapsed < 0)
    elapsed += DAT_142cb8f90;
  if (elapsed > fProcedureDuration)
    result = true;
  return result;
}
}   // namespace f4m_1406f79b0
