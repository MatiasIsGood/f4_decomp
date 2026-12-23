// src/f4staging/f4blk_140700000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSFixedString.h"

// @f4 0x1407003d0
namespace f4m_1407003d0 {
class Actor;
class TESPackage;
class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() {
    if (!(_InterlockedDecrement((long *)&m_uiRefCount) & 1023))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  bool HasFormFlag(unsigned bit) const { return (iFormFlags >> bit) & 1; }
};
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  template <class H> explicit NiPointer(const H &handle);
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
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
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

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
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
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
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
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
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefrHandles;
template <class T>
template <class H>
NiPointer<T>::NiPointer(const H &handle) : m_pObject(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle,
                                                                     *this);
}
class AIProcess {
public:
  ObjectHandle FUN_140e75370() const;
  ObjectHandle FUN_140e753a0() const;
  void SetTarget(Actor *, ObjectHandle);
};
class ActorState {
public:
  struct Methods {
    void *other[36];
    unsigned (*GetSitSleepState)(ActorState *);
  } *methods;
};
class Actor {
public:
  char referenceComponents[0x128];
  ActorState state;
  char actorData[0x300 - 0x130];
  AIProcess *pCurrentProcess;
};
struct AITargetContext {
  Actor *actor;
  TESPackage *package;
};
class IAITarget {
public:
  struct Methods {
    void *base[4];
    ObjectHandle *(*GetTarget)(IAITarget *, ObjectHandle *,
                               const AITargetContext &);
    void *location[2];
    bool (*IsAtTarget)(IAITarget *, const AITargetContext &, TESObjectREFR *);
    bool (*HasNextTarget)(IAITarget *);
    void (*NextTarget)(IAITarget *);
  } *methods;
};
class IProcedureTreeExecState {};
class BGSProcedureActivateExecState : public IProcedureTreeExecState {};
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refCount;
};
struct PathRequest {
  BSPathingRequest *ptr;
  PathRequest() : ptr(0) {}
  ~PathRequest() {
    BSPathingRequest *request = ptr;
    if (request && !_InterlockedDecrement(&request->refCount))
      delete request;
  }
};
class BGSProcessContext {
public:
  struct State {
    Actor *actor;
    TESPackage *package;
  } *state;
};
class BGSProcedureSitSleepExecState {
public:
  void *behaviorType;
  IAITarget *pFurniture;
  BGSProcedureActivateExecState *pActivateExecState;
  BSPathingRequest *spPathRequest;
  bool bSleep, bIgnoreReservations;

protected:
  void ProcessHigh(BGSProcessContext &);
};
extern void FUN_140717100(BGSProcessContext *self);
extern bool FUN_14000ac90(void *aHandle, void *spSmartPointerOut);
extern void FUN_140e2a1f0(AIProcess *self, bool abValue);
extern void FUN_140e78c30(AIProcess *self, class Actor &arActor);
extern void FUN_1407170e0(BGSProcessContext *self);
extern bool FUN_14000ab60(void *aHandle, void *spSmartPointerOut);
extern unsigned int FUN_14047c410(TESObjectREFR *self,
                                  class Actor const *apActorC,
                                  bool abIgnoreReservations);
extern bool FUN_14047c9a0(TESObjectREFR const *self);
extern bool FUN_14047f770(TESObjectREFR const *self,
                          class Actor const *apTestOwner, bool abUseFaction,
                          bool abRequiresOwner);
extern void FUN_140700c00(BGSProcedureSitSleepExecState *self,
                          class BGSProcessContext &arContext);
extern bool FUN_140daf860(Actor const *self);
extern bool FUN_140dae8e0(Actor const *self, void *aspRetPathingSolution);
extern void FUN_1406c4020(BGSProcedureActivateExecState *self,
                          void *arRequestOut);
extern void FUN_140daeec0(Actor *self);
extern void FUN_140d81060(Actor *self);
extern void FUN_1406be890(class IProcedureTreeExecState *apExecState);
// src: PC_PDB_2019 0x1407003d0
void BGSProcedureSitSleepExecState::ProcessHigh(BGSProcessContext &arContext) {
  Actor *actor = arContext.state->actor;
  AIProcess *process = actor->pCurrentProcess;
  if (!process) {
    FUN_140717100(&arContext);
    return;
  }
  if (!pFurniture) {
    FUN_140717100(&arContext);
    return;
  }
  NiPointer<TESObjectREFR> spoccupiedFurniture(process->FUN_140e75370());
  NiPointer<TESObjectREFR> spcurrentFurniture(process->FUN_140e753a0());
  TESPackage *package = arContext.state->package;
  AITargetContext targContext = {actor, package};
  unsigned desired = bSleep ? 7 : 3;
  unsigned other = bSleep ? 3 : 7;
  unsigned state = actor->state.methods->GetSitSleepState(&actor->state);
  bool atTarget = spcurrentFurniture &&
                  pFurniture->methods->IsAtTarget(pFurniture, targContext,
                                                  spcurrentFurniture);
  if ((state == desired || state == other) && atTarget) {
    FUN_140e2a1f0(process, true);
    if (bSleep)
      FUN_140e78c30(process, *actor);
    FUN_1407170e0(&arContext);
    return;
  }
  ObjectHandle hgoalFurnitureRef;
  pFurniture->methods->GetTarget(pFurniture, &hgoalFurnitureRef, targContext);
  NiPointer<TESObjectREFR> spgoalFurnitureRef;
  RefrHandles::GetSmartPointer(hgoalFurnitureRef, spgoalFurnitureRef);
  bool finished = false;
  while (!finished) {
    if (spgoalFurnitureRef &&
        (spgoalFurnitureRef == spoccupiedFurniture ||
         FUN_14047c410(spgoalFurnitureRef, actor, bIgnoreReservations) !=
             ~0u) &&
        FUN_14047c9a0(spgoalFurnitureRef) &&
        FUN_14047f770(spgoalFurnitureRef, actor, true, false) &&
        !spgoalFurnitureRef.m_pObject->HasFormFlag(11))
      finished = true;
    else {
      if (!pFurniture->methods->HasNextTarget(pFurniture)) {
        spgoalFurnitureRef = 0;
        break;
      }
      pFurniture->methods->NextTarget(pFurniture);
      ObjectHandle next;
      hgoalFurnitureRef =
          *pFurniture->methods->GetTarget(pFurniture, &next, targContext);
      RefrHandles::GetSmartPointer(hgoalFurnitureRef, spgoalFurnitureRef);
    }
  }
  if (spgoalFurnitureRef) {
    process->SetTarget(actor, hgoalFurnitureRef);
    if ((state == desired || state == other) && spcurrentFurniture &&
        pFurniture->methods->IsAtTarget(pFurniture, targContext,
                                        spcurrentFurniture))
      FUN_1407170e0(&arContext);
    else {
      FUN_140700c00(this, arContext);
      process->SetTarget(actor, hgoalFurnitureRef);
    }
    RefrHandles::GetSmartPointer(
        static_cast<const ObjectHandle &>(process->FUN_140e75370()),
        spoccupiedFurniture);
    if (spoccupiedFurniture) {
      if (FUN_140daf860(actor)) {
        PathRequest spactorRequest, spactivateRequest;
        FUN_140dae8e0(actor, &spactorRequest);
        if (pActivateExecState) {
          FUN_1406c4020(pActivateExecState, &spactivateRequest);
          if (spactorRequest.ptr == spactivateRequest.ptr) {
            FUN_140daeec0(actor);
            FUN_140d81060(actor);
          }
        }
      }
      return;
    }
  } else
    bIgnoreReservations = true;
  FUN_1406be890(pActivateExecState);
  pActivateExecState = 0;
  FUN_140d81060(actor);
  FUN_140717100(&arContext);
}
}   // namespace f4m_1407003d0

// @f4 0x140700c00
namespace f4m_140700c00 {
class BSHandleRefObject : public NiRefObject {
public:
  void DecRef() {
    long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class TESObjectCELL;
class TESWorldSpace;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *pParentCell;
  char rotation[0x10];
  NiPoint3 Location;
};
class AIProcess;
class Actor : public TESObjectREFR {
public:
  char state[0x130 - 0xe0];
  unsigned movement, action;
  char processState[0x300 - 0x138];
  AIProcess *pCurrentProcess;
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned iBits;
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other) : iBits(other.iBits) {}
};
template <class T, class Storage> class BSPointerHandle : public Storage {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectHandle;
template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer &operator=(T *obj) {
    T *old = pObject;
    if (old != obj) {
      if (obj)
        obj->IncRefCount();
      pObject = obj;
      if (old)
        old->DecRef();
    }
    return *this;
  }
  NiPointer() : pObject(0) {}
  explicit NiPointer(const ObjectHandle &handle);
  void reset() {
    if (pObject) {
      NiPointer<T> previous;
      previous.pObject = pObject;
      pObject = 0;
    }
  }
  ~NiPointer() {
    if (pObject)
      pObject->DecRef();
  }
};
struct HandleEntry {
  uint32_t iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                              NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};

// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.pObject != 0;
}
// @f4-second-body 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandles;
template <> inline NiPointer<TESObjectREFR>::NiPointer(const ObjectHandle &handle) : pObject(0) {
  RefHandles::GetSmartPointer(handle, *this);
}
struct TargetContext {
  Actor *actor;
  void *package;
  TargetContext(Actor *a, void *p) : actor(a), package(p) {}
};
class IAITarget {
public:
  virtual ~IAITarget();
  virtual void TargetSlot1();
  virtual void TargetSlot2();
  virtual void TargetSlot3();
  virtual ObjectHandle GetTarget(TargetContext &);
  virtual TESBoundObject *GetAcquireObject(TargetContext &);
};
class AIProcess {
public:
  char processData[0xdf];
  unsigned char ucProcessLevel;
  ObjectHandle FUN_140e75370() const;
};
class IProcedureTreeExecState {};
class BGSProcedureActivateExecState : public IProcedureTreeExecState {};
class BGSProcessContext {
public:
  TargetContext *pData;
  IProcedureTreeExecState *pExecState;
  bool bNodeSucceeded, bNodeFailed, bNodeRunning;
  BGSProcessContext(TargetContext *data, IProcedureTreeExecState *state)
      : pData(data), pExecState(state), bNodeSucceeded(false), bNodeFailed(false), bNodeRunning(false) {}
};
class IAIWorldLocation;
class BSPathingRequest;
class BGSProcedureSitSleepExecState {
  void *dispatch;
  IAITarget *pFurniture;
  BGSProcedureActivateExecState *pActivateExecState;
  BSPathingRequest *spPathRequest;
  bool bSleep, bIgnoreReservations;

protected:
  void ProcessActivate(BGSProcessContext &arContext);
};
extern void FUN_1406c3f40(BGSProcedureActivateExecState *, BGSProcessContext &);
extern unsigned FUN_140e75750(const AIProcess *);
extern void FUN_140e6fbc0(AIProcess *, Actor &, int);
extern void FUN_140e77e90(AIProcess *, Actor &, ObjectHandle);
extern bool FUN_140e75840(AIProcess *, Actor &, bool);
extern float FUN_140e75670(const AIProcess *);
extern const NiPoint3 &FUN_140e75620(const AIProcess *);
extern TESWorldSpace *FUN_14040f290(const TESObjectREFR *);
extern IAIWorldLocation *FUN_140007ff0(const NiPoint3 &, TESObjectCELL *, TESWorldSpace *, float, float);
extern void FUN_141b10830(unsigned &, unsigned __int64, unsigned);
extern void FUN_1406c3d20(BGSProcedureActivateExecState *, IAITarget *, int, TESBoundObject *,
                          const IAIWorldLocation *, bool);
extern void FUN_1406c3fe0(BGSProcedureActivateExecState *, BSPathingRequest *const &);
extern void FUN_140e36080(AIProcess *, const NiPoint3 &);
extern bool FUN_14047c180(TESObjectREFR *, unsigned, Actor *, bool, bool);

struct IBSTCreator {
  virtual ~IBSTCreator();
  virtual IProcedureTreeExecState *Create();
};
struct FactoryEntry {
  BSStringPool::Entry *key;
  IBSTCreator *value;
  FactoryEntry *next;
};
struct BSTFactoryManager {
  char managerState[12];
  unsigned capacity;
  char tableState[8];
  FactoryEntry *sentinel;
  FactoryEntry local[256];
  FactoryEntry *entries;
  __forceinline FactoryEntry *Find(const BSFixedString &name) {
    unsigned hash;
    FUN_141b10830(hash, reinterpret_cast<uintptr_t>(name.pData), 0);
    FactoryEntry *found = 0;
    if (entries) {
      FactoryEntry *e = entries + (hash & (capacity - 1));
      if (e && e->next) {
        do {
          if (e->key == name.pData) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return found;
  }
};
extern BSTFactoryManager &FUN_1406bf130();
extern BSFixedString DAT_145a030b8;
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern float DAT_14371aaa8;
struct ScopedMemoryTag {
  unsigned saved;
  ScopedMemoryTag() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x4a; }
  ~ScopedMemoryTag() { DAT_146a8c9c0 = saved; }
};

// src: PC_PDB_2019 0x140700c00
void BGSProcedureSitSleepExecState::ProcessActivate(BGSProcessContext &arContext) {
  Actor *actor = arContext.pData->actor;
  AIProcess *process = actor->pCurrentProcess;
  if (!process)
    return;
  if (pActivateExecState) {
    BGSProcessContext activateContext(arContext.pData, pActivateExecState);
    FUN_1406c3f40(pActivateExecState, activateContext);
    return;
  }
  unsigned interaction = (actor->action >> 18) & 3;
  if (interaction != 0 && interaction != 2)
    return;
  TargetContext targContext(actor, arContext.pData->package);
  ObjectHandle hfurniture = pFurniture->GetTarget(targContext);
  NiPointer<TESObjectREFR> spfurniture;
  RefHandles::GetSmartPointer(hfurniture, spfurniture);
  if (!spfurniture.pObject)
    return;
  NiPointer<TESObjectREFR> spcurrentFurniture(process->FUN_140e75370());
  bool exact = true;
  if (spcurrentFurniture.pObject != spfurniture.pObject || FUN_140e75750(process) == ~0u) {
    if (spcurrentFurniture.pObject)
      FUN_140e6fbc0(process, *actor, 9);
    FUN_140e77e90(process, *actor, hfurniture);
    exact = !process->ucProcessLevel && FUN_140e75840(process, *actor, false);
  }
  ScopedMemoryTag tag;
  float orientation = exact ? FUN_140e75670(process) : 0.0f;
  unsigned fly = (actor->movement >> 14) & 7;
  float radius = fly && fly != 5 ? DAT_14371aaa8 * 10.0f : DAT_14371aaa8;
  const NiPoint3 &position = exact ? FUN_140e75620(process) : spfurniture.pObject->Location;
  TESObjectCELL *cell = spfurniture.pObject->pParentCell;
  IAIWorldLocation *location =
      FUN_140007ff0(position, cell, FUN_14040f290(spfurniture.pObject), radius, orientation);
  FactoryEntry *factory = FUN_1406bf130().Find(DAT_145a030b8);
  pActivateExecState =
      factory && factory->value ? static_cast<BGSProcedureActivateExecState *>(factory->value->Create()) : 0;
  FUN_1406c3d20(pActivateExecState, pFurniture, 1, pFurniture->GetAcquireObject(targContext), location,
                exact);
  FUN_1406c3fe0(pActivateExecState, spPathRequest);
  FUN_140e36080(process, spfurniture.pObject->Location);
  BGSProcessContext activateContext(arContext.pData, pActivateExecState);
  FUN_1406c3f40(pActivateExecState, activateContext);
  if (exact)
    FUN_14047c180(spfurniture.pObject, FUN_140e75750(process), actor, true, false);
}
}   // namespace f4m_140700c00
