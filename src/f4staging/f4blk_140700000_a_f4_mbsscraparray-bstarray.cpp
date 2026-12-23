// src/f4staging/f4blk_140700000_a_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x14070a680
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14070a680 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class Actor;
class TESObjectREFR;

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void IncRefCount() { _InterlockedIncrement(&refCount); }
  void DecRefCount() throw() {
    if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
      DeleteThis();
  }
};
template <unsigned Bits, unsigned Age> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle() throw() { this->value = 0; }
  BSPointerHandle(const BSPointerHandle &other) throw() {
    this->value = other.value;
  }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

class TESBoundObject : public TESForm {};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceData[0xc0 - 0x30];
  NiPoint3 angle;
  float scale;
  NiPoint3 location;
  float positionPad;
  TESBoundObject *pObjectReference;
};

template <class T> class NiPointer {
public:
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = ptr;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      ptr = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  T *ptr;
};

extern const ObjectHandle DAT_1438cce04;
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> HandleType;
  static bool GetSmartPointer(HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    HandleType &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned value = aHandle.value;
  if (value) {
    const unsigned iIndex = value & 0x1fffff;
    const unsigned iAge = value & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.ptr->refCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
      aHandle.value = DAT_1438cce04.value;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}

struct BSTSmartPointerIntrusiveRefCount;
class BSIntrusiveRefCounted {
public:
  virtual void DeleteThis(unsigned int auiFlags) throw();
  long refCount;
};
class BSPathingSolution : public BSIntrusiveRefCounted {};
class PathingRequest : public BSPathingSolution {};

template <class T, class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() throw() : ptr(0) {}
  ~BSTSmartPointer() throw() {
    T *p = ptr;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      p->DeleteThis(1);
  }
  void Reset() throw() {
    T *old = ptr;
    if (old) {
      ptr = 0;
      if (_InterlockedDecrement(&old->refCount) == 0)
        old->DeleteThis(1);
    }
  }
};

class AIProcess {
public:
};

class Actor : public TESObjectREFR {
public:
  bool GetFlag(unsigned bit) const { return (m_uFlags >> bit) & 1; }
  char actorData[0x2d0 - 0xe8];
  unsigned m_uFlags;
  char pad2d4[0x300 - 0x2d4];
  AIProcess *pCurrentProcess;
};

extern bool FUN_140dae8e0(
    const Actor *self,
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>
        &aspRetPathingSolution) throw();
extern bool FUN_140daf7c0(const Actor *self) throw();

class BGSProcessContext {
public:
  struct Data {
    Actor *pActor;
  } *pData;
  void SetNodeSucceeded() throw();
};

class AITimeStamp {
public:
  float fTime;
};
class TESIdleForm;

class BGSProcedureUseIdleMarkerExecState {
public:
  void *vtbl;
  void *sinkVtbl;
  bool bNewPackage;
  ObjectHandle hActorRef;
  ObjectHandle hTarget;
  TESIdleForm *pCurrentIdle;
  int iPackageIdleNumber;
  BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount>
      spPathRequest;
  AITimeStamp AllowIdleTimer;
  int PathingFailedCounter;
  bool bSkipMovement;

protected:
  void UpdateAtTarget(BGSProcessContext &arContext) throw();
};

class BGSKeyword;
class BGSIdleCollection {
public:
  void *methods;
  unsigned char cIdleFlags, cIdleCount;
  enum PICK_TYPE { Random, Sequential };
  PICK_TYPE GetPickType();
};
class BGSIdleMarker : public TESBoundObject {
public:
  char modelData[0xb8 - sizeof(TESBoundObject)];
  BGSIdleCollection idles;
  char idleData[0xd8 - 0xb8 - sizeof(BGSIdleCollection)];
  BGSKeyword *pAnimArchetype, *pAnimFlavor;
};
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  explicit BSScrapArray(unsigned reserve) {
    size = 0;
    InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this),
                   reserve, sizeof(T));
  }
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};
extern unsigned FUN_140140990(BGSIdleCollection *, Actor *, TESObjectREFR *,
                              BSScrapArray<TESIdleForm *> *);
extern float FUN_14040f6f0(const TESObjectREFR *, const TESObjectREFR *, bool,
                           bool, bool);
extern bool FUN_140e35d80(const AIProcess *);
extern bool FUN_140daf7e0(const Actor *);
extern float FUN_14070b530(float);
extern bool FUN_140daea10(Actor *, float, float);
extern void *FUN_1406d13a0(void *, PathingRequest *);
extern TESIdleForm *FUN_140e46030(const AIProcess *);
extern bool FUN_140e358c0(AIProcess *, Actor &, bool, bool);
extern unsigned FUN_141b12c80(unsigned);
extern bool FUN_140e35510(AIProcess *, Actor &, int, TESIdleForm *, bool,
                          TESObjectREFR *);
extern void FUN_140e2a2e0(AIProcess *, ObjectHandle);
extern bool FUN_140ca5d20(Actor &, const BGSKeyword *);
extern bool FUN_140ca5ed0(Actor &, const BGSKeyword *);
extern float DAT_143741758, DAT_145ac7a08;
extern SettingT<GameSettingCollection> fAIMarkerDestinationRadius,
    fIdleMarkerAngleTolerance;
extern const float DAT_142c4b1f4;
// src: PC_PDB_2019 0x14070a680
void BGSProcedureUseIdleMarkerExecState::UpdateAtTarget(
    BGSProcessContext &arContext) throw() {
  NiPointer<TESObjectREFR> sptarget;
  BSPointerHandleManagerInterface<TESObjectREFR,
                                  HandleManager>::GetSmartPointer(hTarget,
                                                                  sptarget);
  Actor *actor = arContext.pData->pActor;
  AIProcess *process = actor->pCurrentProcess;
  TESObjectREFR *target = sptarget.ptr;
  if (!target)
    return;
  float radius = fAIMarkerDestinationRadius.uValue.f;
  if (!(FUN_14040f6f0(actor, target, false, false, false) > radius * radius)) {
    if ((pCurrentIdle && !FUN_140e35d80(process)) || actor->GetFlag(31) ||
        AllowIdleTimer.fTime - DAT_145ac7a08 > 0.0f)
      return;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>
        currentRequest;
    FUN_140dae8e0(actor, currentRequest);
    if (!currentRequest.ptr ||
        (!FUN_140daf7e0(actor) && FUN_140daf7c0(actor))) {
      float tolerance = DAT_143741758 * fIdleMarkerAngleTolerance.uValue.f;
      if (FUN_14070b530(target->angle.z - actor->angle.z) > tolerance) {
        if (FUN_140daea10(actor, target->angle.z, tolerance)) {
          FUN_140dae8e0(actor, currentRequest);
          FUN_1406d13a0(&spPathRequest,
                        static_cast<PathingRequest *>(currentRequest.ptr));
        }
      } else {
        if (AllowIdleTimer.fTime <= DAT_142c4b1f4)
          AllowIdleTimer.fTime = DAT_145ac7a08;
        BGSIdleMarker *marker =
            static_cast<BGSIdleMarker *>(target->pObjectReference);
        bool next = true;
        if (pCurrentIdle) {
          arContext.SetNodeSucceeded();
          if (marker && (marker->idles.cIdleFlags & 4))
            next = false;
        }
        if (FUN_140e46030(process)) {
          FUN_140e358c0(process, *actor, false, true);
        } else if (next) {
          if (marker->idles.cIdleCount > 0) {
            BSScrapArray<TESIdleForm *> idlearray(10);
            int count =
                FUN_140140990(&marker->idles, actor, target, &idlearray);
            if (count) {
              switch (marker->idles.GetPickType()) {
              case BGSIdleCollection::Random: {
                unsigned chosen = FUN_141b12c80(count);
                pCurrentIdle = idlearray[chosen];
                iPackageIdleNumber = chosen;
                break;
              }
              case BGSIdleCollection::Sequential:
                if (iPackageIdleNumber != -1 && iPackageIdleNumber + 1 < count)
                  ++iPackageIdleNumber;
                else
                  iPackageIdleNumber = 0;
                pCurrentIdle = idlearray[iPackageIdleNumber];
                break;
              }
              if (pCurrentIdle && !FUN_140e35510(actor->pCurrentProcess, *actor,
                                                 53, pCurrentIdle, false, 0))
                pCurrentIdle = 0;
            }
          } else {
            FUN_140e2a2e0(actor->pCurrentProcess, hTarget);
            if (marker->pAnimArchetype) {
              FUN_140ca5d20(*actor, marker->pAnimArchetype);
              arContext.SetNodeSucceeded();
            } else if (marker->pAnimFlavor) {
              FUN_140ca5ed0(*actor, marker->pAnimFlavor);
              arContext.SetNodeSucceeded();
            } else if (!FUN_140e35510(actor->pCurrentProcess, *actor, 53, 0,
                                      false, 0))
              pCurrentIdle = 0;
          }
        }
      }
    }
  } else {
    FUN_140e358c0(process, *actor, false, true);
    FUN_140e2a2e0(actor->pCurrentProcess, DAT_1438cce04);
    spPathRequest.Reset();
  }
}
}   // namespace f4m_14070a680
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
