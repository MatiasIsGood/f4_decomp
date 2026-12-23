#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "TESForm.h"

class Actor;
class AIProcess;
class Calendar;
class TESNPC;
class TESPackage : public TESForm {
public:
  unsigned iPackFlags;
  signed char cPackType;
};
struct ActorPackage {
  BSSpinLock PackageLock;
  TESPackage *pPackage;
  void *pData;
  unsigned hTarget;
  int iCurrentProcedureIndex;
  float fPackageStartTime;
  unsigned iModifiedPackageFlag;
  unsigned short iModifiedInterruptFlag;
  unsigned char ucActorPackageFlags, ucPreferredSpeed;
  bool HasFlag(unsigned bit) const {
    return ((iModifiedPackageFlag >> bit) & 1) != 0;
  }
};
struct MiddleLowProcessData {
  int iHourPackageEvaluated;
};
struct MiddleHighProcessData;
struct HighProcessData {
  char movementData[0x70];
  const void *pSandBoxLocation;
  char animationData[0x378 - 0x78];
  float fPackageEvalTimer, fActionTimer, fProcedureEvalTimer;
  char commandState[0x55c - 0x384];
  int eCommandType;
};
struct ActorState {
  struct Methods {
    void *actorStateMethods[36];
    unsigned (*DoGetSitSleepState)(const ActorState *);
  } *methods;
};
template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

class Actor {
public:
  struct Methods {
    void *referenceAndActorMethods[254];
    bool (*IsInCombat)(const Actor *);
  } *methods;
  char referenceState[0x128 - 8];
  ActorState state;
  char processState[0x380 - 0x130];
  ObjectRefHandle hMyKiller;
};
class BSHandleRefObject : public NiRefObject {
public:
  void DecRef() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRef();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRef();
    }
    return *this;
  }
  T *operator->() const throw() { return m_pObject; }
  operator T *() const throw() { return m_pObject; }
  T *m_pObject;
};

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
      NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
inline bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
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
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

class AIProcess {
  MiddleLowProcessData *pMiddleLow;
  MiddleHighProcessData *pMiddleHigh;
  HighProcessData *pHigh;
  ActorPackage CurrentPackage;
  const ActorPackage *GetPackageData() const {
    return CurrentPackage.pPackage ? &CurrentPackage : 0;
  }
  bool CheckforNewPackage_High(Actor *apActor, bool abFlag) throw();
};
extern Calendar *DAT_1458d0ac0;
extern float DAT_14371c368, DAT_145b5b6d0;
extern TESPackage *FUN_140e72bb0(AIProcess *);
extern bool FUN_140e77f80(const AIProcess *);
extern void FUN_140e72c50(AIProcess *, Actor &);
extern float FUN_140d1dae0(const Calendar *);
extern bool FUN_140dff300(const Actor *);

extern TESNPC *FUN_140da4320(const Actor *);
extern TESPackage *FUN_1405b38f0(TESNPC *, Actor *);
extern void FUN_140e7a900(AIProcess *, Actor &, TESPackage &, TESObjectREFR *);
extern bool FUN_140e2f1c0(AIProcess *, Actor *, bool);
extern void FUN_140e85150(MiddleHighProcessData &, Actor &);
extern void FUN_140daa180(Actor *);
extern void FUN_140d8e290(Actor *);

// src: PC_PDB_2019 0x140e54780
bool AIProcess::CheckforNewPackage_High(Actor *apActor, bool abFlag) throw() {
  const ActorPackage *oldPackage = GetPackageData();
  bool wasFlagged = false;
  if (oldPackage)
    wasFlagged = oldPackage->HasFlag(21);
  bool changed = false;
  if ((!pHigh || !pHigh->eCommandType) && apActor) {
    switch (apActor->state.methods->DoGetSitSleepState(&apActor->state)) {
    case 0:
    case 3:
    case 7:
      break;
    default:
      return false;
    }
    if ((FUN_140e72bb0(this) && !abFlag) || FUN_140e77f80(this))
      return false;
    if (FUN_140e72bb0(this)) {
      int type = FUN_140e72bb0(this)->cPackType;
      if (type != 26 && type != 39)
        FUN_140e72c50(this, *apActor);
    }
    float hour = FUN_140d1dae0(DAT_1458d0ac0);
    if (abFlag || !CurrentPackage.pPackage ||
        pHigh->fPackageEvalTimer <= 0.0f ||
        pMiddleLow->iHourPackageEvaluated != static_cast<int>(hour)) {
      if (apActor->methods->IsInCombat(apActor) && !FUN_140dff300(apActor)) {
        const ObjectRefHandle handle(apActor->hMyKiller);
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<TESObjectREFR,
                                        HandleManager>::GetSmartPointer(handle,
                                                                        spref);
        TESPackage *package = FUN_1405b38f0(FUN_140da4320(apActor), apActor);
        if (package && package != CurrentPackage.pPackage)
          FUN_140e7a900(this, *apActor, *package, spref.m_pObject);
      }
      changed = FUN_140e2f1c0(this, apActor, abFlag);
      pMiddleLow->iHourPackageEvaluated = static_cast<int>(hour);
      pHigh->fPackageEvalTimer = DAT_14371c368;
    }
    pHigh->fPackageEvalTimer -= DAT_145b5b6d0;
    pHigh->fProcedureEvalTimer -= DAT_145b5b6d0;
    if (changed) {
      TESPackage *runOnce = FUN_140e72bb0(this);
      if (runOnce && runOnce->cPackType != 26 && runOnce->cPackType != 39)
        FUN_140e72c50(this, *apActor);
      FUN_140e85150(*pMiddleHigh, *apActor);
      FUN_140daa180(apActor);
      pHigh->pSandBoxLocation = 0;
      const ActorPackage *package = GetPackageData();
      if (wasFlagged && package && !package->HasFlag(21))
        FUN_140d8e290(apActor);
    }
  }
  return changed;
}
