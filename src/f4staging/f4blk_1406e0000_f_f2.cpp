// src/f4staging/f4blk_1406e0000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <float.h>
#include <intrin.h>

// @f4 0x1406ef2c0
namespace f4m_1406ef2c0 {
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
  template <class Handle> explicit NiPointer(const Handle &h) throw();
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

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ReferenceHandle;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    ReferenceManager;

template <class T>
template <class Handle>
inline NiPointer<T>::NiPointer(const Handle &h) throw() : m_pObject(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(h, *this);
}
class TESBoundObject : public TESForm {};
struct __declspec(align(16)) NiPoint3A : NiPoint3 {};
struct OBJ_REFR {
  NiPoint3A Angle, Location;
  TESBoundObject *pObjectReference;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void Predestroy(void);
  virtual void PreModelLoaderQueueing(void);
  virtual bool GetEditorLocation(class NiPoint3 &, class NiPoint3 &,
                                 class TESForm *&, class TESForm *);
  virtual class BGSLocation *GetEditorLocation(void) const;
  virtual bool IsTalking(void) const;
  virtual void ForceEditorLocation(class BGSLocation *);
  virtual void Update3DPosition(bool);
  virtual void UpdateSoundCallBack(bool);
  virtual bool SetDialoguewithPlayer(bool, bool, class TESTopicInfo *);
  virtual void AddDynamicIdleCRC(unsigned int);
  virtual void GetPreviousDynamicIdleCRCS(unsigned int *, unsigned int) const;
  virtual bool GetFullLODRef(void) const;
  virtual void SetFullLODRef(bool);
  virtual class BGSAnimationSequencer *GetSequencer(void) const;
  virtual bool QCanUpdateSync(void) const;
  virtual bool GetAllowPromoteToPersistent(void) const;
  virtual bool DoesFloat(void) const;
  char referenceComponents[0xb8 - 0x30];
  class TESObjectCELL *pParentCell;
  OBJ_REFR data;
  TESObjectCELL *GetParentCell() const { return pParentCell; }
  const NiPoint3 &GetPosition() const { return data.Location; }
  ReferenceHandle GetHandle() throw();
  bool IsMarker() const throw();
  class TESWorldSpace *GetWorldSpace() const throw();
  bool HasFormFlag(unsigned bit) const { return (iFormFlags >> bit) & 1; }
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;
class BSPathingRequest;
class BSPathingAvoidNodeArray;
class AIProcess;
class Actor : public TESObjectREFR {
public:
  char movementData[0x300 - sizeof(TESObjectREFR)];
  AIProcess *pCurrentProcess;
  float GetFlightRadius() const throw();
  void BuildRequest(const BSTSmartPointer<BSPathingRequest> &, const NiPoint3 &,
                    TESObjectCELL *, TESWorldSpace *, float,
                    BSPathingAvoidNodeArray *, bool) throw();
  bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest> &) throw();
};
class PatrolActorPackageData {
public:
  void *dispatch;
  unsigned eState;
  ReferenceHandle GetCurrentReference() throw();
};

extern const float DAT_142c9bdc0;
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
  virtual ~BSPathingRequest() throw();
  volatile long uiRefCount;
  char startParameters[0x48 - 12];
  BSPathingGoal Goal;
  char restrictionsAndSearch[0xc0 - 0x48 - sizeof(BSPathingGoal)];
  float fRadius;
  char searchSettings[0x140 - 0xc4];
  void IncRef() { _InterlockedIncrement(&uiRefCount); }
  long DecRef() { return _InterlockedDecrement(&uiRefCount); }
  void DeleteThis() { delete this; }
};
extern void *AllocateDefaultAlignedBytes(size_t) throw();
class PathingRequest : public BSPathingRequest {
public:
  static void *operator new(size_t n) throw() {
    return AllocateDefaultAlignedBytes(n);
  }
  PathingRequest() throw();
};
class PathingRequestFly : public PathingRequest {
public:
  ReferenceHandle hRef;
  const class TESIdleForm *pIdle;
  float fIdleTargetSpeed, fHeightOffsetMin, fHeightOffsetMax;
  bool bUseHeightOffset;
  PathingRequestFly() throw();
};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer(T *p) throw() : ptr(p) {
    if (p)
      p->IncRef();
  }
  template <class U>
  BSTSmartPointer(const BSTSmartPointer<U> &rhs) throw() : ptr(rhs.ptr) {
    if (ptr)
      ptr->IncRef();
  }
  ~BSTSmartPointer() throw() {
    T *old = ptr;
    if (old && old->DecRef() == 0)
      old->DeleteThis();
  }
  const BSTSmartPointer &operator=(T *) throw();
  template <class U>
  const BSTSmartPointer &operator=(const BSTSmartPointer<U> &rhs) throw() {
    T *old = ptr;
    if (rhs.ptr)
      rhs.ptr->IncRef();
    ptr = rhs.ptr;
    if (old && old->DecRef() == 0)
      old->DeleteThis();
    return *this;
  }
  T *operator->() const { return ptr; }
};
class AIProcess {
public:
  void SetTarget(Actor *, ReferenceHandle) throw();
};
class BGSProcedurePatrolExecState {
public:
  void *dispatch;
  float fStandardPatrolPointRadius;
  PatrolActorPackageData *pPatrolData;
  char childProcedures[0x48 - 0x18];
  BSTSmartPointer<PathingRequest> spPathRequest;
};
struct BGSProcessContextData {
  Actor *pActor;
};
class BGSProcessContext {
public:
  BGSProcessContextData *pData;
  BGSProcedurePatrolExecState *pExecState;
  void SetNodeFailed() throw();
};
class BGSProcedurePatrol {
protected:
  void StartTravelToRefLow(BGSProcessContext &, bool) const throw();
};
class PlayerCharacter {
public:
  bool IsSleepingorResting() throw();
};
extern PlayerCharacter *DAT_145aa4388;

class BGSProcedureBase {
public:
  static bool MountOrDismountHorse(BGSProcessContext &, bool) throw();
};
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContextScope {
  unsigned previous;
  MemoryContextScope(unsigned n) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = n;
  }
  ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
};
extern float DAT_14371c2d8, DAT_14373fe84;
extern const float DAT_14302e5b4;

// src: PC_PDB_2019 0x1406ef2c0
void BGSProcedurePatrol::StartTravelToRefLow(BGSProcessContext &arContext,
                                             bool abRideHorse) const throw() {
  Actor *actor = arContext.pData->pActor;
  BGSProcedurePatrolExecState *state = arContext.pExecState;
  AIProcess *process = actor->pCurrentProcess;
  if (!process)
    return;
  ReferenceHandle href = state->pPatrolData->GetCurrentReference();

  NiPointer<TESObjectREFR> spref;
  ReferenceManager::GetSmartPointer(href, spref);
  if (!spref) {
    arContext.SetNodeFailed();
    return;
  }
  process->SetTarget(actor, href);
  NiPointer<TESObjectREFR> sppatrolDestination(
      state->pPatrolData->GetCurrentReference());

  const bool flying = sppatrolDestination && sppatrolDestination->IsMarker() &&
                      sppatrolDestination->HasFormFlag(13);
  if (!DAT_145aa4388->IsSleepingorResting() &&
      !BGSProcedureBase::MountOrDismountHorse(arContext, abRideHorse)) {
    MemoryContextScope scope(0x4a);
    float radius = DAT_14302e5b4;
    if (flying) {
      BSTSmartPointer<PathingRequestFly> request(new PathingRequestFly);
      request->hRef = actor->GetHandle();
      state->spPathRequest = request;
      radius = FLT_MAX;
    } else
      state->spPathRequest = new PathingRequest;
    actor->BuildRequest(state->spPathRequest, spref->GetPosition(),
                        spref->GetParentCell(), spref->GetWorldSpace(), radius,
                        0, false);
    PathingRequest *request = state->spPathRequest.ptr;
    bool marker = spref->IsMarker();
    request->Goal.uiClientData &= ~3;
    request->Goal.uiClientData |= marker ? 1 : 2;
    if (actor->DoesFloat() && spref->DoesFloat())
      state->spPathRequest->Goal.uiClientData |= 16;
    if (flying)
      state->spPathRequest->fRadius = actor->GetFlightRadius();
    if (spref->data.pObjectReference->cFormType == 0x31) {
      state->spPathRequest->Goal.SetHeading(spref->data.Angle.z,
                                            DAT_14373fe84 * DAT_14371c2d8);
    } else if (spref->data.pObjectReference->IsHeadingMarker()) {
      state->spPathRequest->Goal.SetHeading(spref->data.Angle.z);
    }
    actor->SetPathfindingGoal(state->spPathRequest);
  }
  state->pPatrolData->eState = 2;
}
}   // namespace f4m_1406ef2c0

// @f4 0x1406efa90
namespace f4m_1406efa90 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator-=(const NiPoint3 &rhs) {
    x -= rhs.x;
    y -= rhs.y;
    z -= rhs.z;
    return *this;
  }
  friend NiPoint3 operator-(NiPoint3 a, const NiPoint3 &b) {
    a -= b;
    return a;
  }
  float SquaredLength() const { return x * x + y * y + z * z; }
  float DistanceSquared(const NiPoint3 &rhs) const {
    return (*this - rhs).SquaredLength();
  }
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  long refCount;

  void Delete() throw() { DeleteThis(); }
  void IncRefCount() throw() { _InterlockedIncrement(&refCount); }
  void DecRefCount() throw() {
    if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
      Delete();
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned handle;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &o) { handle = o.handle; }
  bool operator==(const BSPointerHandle &o) const { return handle == o.handle; }
};

class TESForm {
public:
  virtual ~TESForm();
  char formData[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char data[0xd0 - 0x30];
  NiPoint3 location;
  const NiPoint3 &GetPosition() const { return location; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
template <class T> class NiPointer {
public:
  T *ptr;
  explicit NiPointer(const RefHandle &h) throw();
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->DecRefCount();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
  }
};

// One slot of the handle manager's table.
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  // Resolves a handle; a stale handle is cleared.
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.handle;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = DAT_1438cd030[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        aHandle.handle = 0;
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }

  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.handle;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = DAT_1438cd030[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }
};
template <>
inline NiPointer<TESObjectREFR>::NiPointer(const RefHandle &h) throw()
    : ptr(0) {
  BSPointerHandleManagerInterface<TESObjectREFR,
                                  HandleManager>::GetSmartPointer(h, *this);
}
class PatrolActorPackageData {
public:
  char packageData[8];
  unsigned eState;
  float fCurrentTimeAtReference;
  RefHandle GetCurrentReference() throw();
};
class BGSPackageDataList;
class IPackageData {
public:
  char header[8];
  unsigned char flags;
  bool Repeatable() const { return (flags >> 1) & 1; }
};
struct BGSProcessParams {
  struct Actor {
    char actorData[0x300];
    void *process;
  } *actor;
  void *procedure;
  BGSPackageDataList *packageData;
};
struct PatrolExecState {
  char processState[16];
  PatrolActorPackageData *data;
  char patrolState[0x79 - 0x18];
  bool finished;
};
class BGSProcessContext {
public:
  BGSProcessParams &rParams;
  PatrolExecState &rExecState;
  BGSPackageDataList &GetPackageData() const { return *rParams.packageData; }
};

extern IPackageData *FUN_1406c09e0(const void *, unsigned,
                                   BGSPackageDataList &) throw();
class BGSProcedurePatrol {
  void *vtable;
  char parameters[48];

protected:
  bool IsRepeatable(BGSProcessContext &context) const {
    IPackageData *p = FUN_1406c09e0(parameters, 2, context.GetPackageData());
    if (p)
      return p->Repeatable();
    return false;
  }
  float AtRefLow(BGSProcessContext &arContext, bool abRideHorse,
                 float afTimeRemaining) const;
};

extern void FUN_140717100(BGSProcessContext *) throw();
extern float FUN_1406f00a0(const BGSProcedurePatrol *,
                           const BGSPackageDataList &,
                           const TESObjectREFR *) throw();

extern bool FUN_140f57660(PatrolActorPackageData *, bool, bool) throw();
extern void FUN_1407170e0(BGSProcessContext *) throw();
extern void FUN_1406ef2c0(const BGSProcedurePatrol *, BGSProcessContext &,
                          bool) throw();
// src: PC_PDB_2019 0x1406efa90
float BGSProcedurePatrol::AtRefLow(BGSProcessContext &arContext,
                                   bool abRideHorse,
                                   float afTimeRemaining) const {
  PatrolExecState &state = arContext.rExecState;
  if (!arContext.rParams.actor->process)
    return 0;
  RefHandle href = state.data->GetCurrentReference();
  NiPointer<TESObjectREFR> spref;
  BSPointerHandleManagerInterface<TESObjectREFR,
                                  HandleManager>::GetSmartPointer(href, spref);
  if (!spref.ptr) {
    FUN_140717100(&arContext);
    return 0;
  }
  TESObjectREFR *ref = spref.ptr;
  float waitTime = FUN_1406f00a0(this, arContext.GetPackageData(), ref);
  const float currentTime = state.data->fCurrentTimeAtReference;
  float wait = waitTime - currentTime;
  if (wait < 0)
    wait = 0;
  float remaining = afTimeRemaining - wait;
  if (remaining > 0) {

    if (!FUN_140f57660(state.data, IsRepeatable(arContext), false)) {
      state.finished = true;
      FUN_1407170e0(&arContext);
      return 0;
    }
    NiPointer<TESObjectREFR> spnewref(state.data->GetCurrentReference());
    if (spnewref.ptr &&
        (spnewref.ptr == ref || ref->GetPosition().DistanceSquared(
                                    spnewref.ptr->GetPosition()) < 0.001f))
      remaining = 0;
    RefHandle hnewRef = state.data->GetCurrentReference();
    if (href == hnewRef) {
      PatrolExecState &exec = arContext.rExecState;
      exec.data->fCurrentTimeAtReference = 0;
      exec.data->eState = 3;
      if (wait <= 0)
        remaining = 0;
    } else
      FUN_1406ef2c0(this, arContext, abRideHorse);
  } else
    state.data->fCurrentTimeAtReference = currentTime + afTimeRemaining;
  return remaining;
}
}   // namespace f4m_1406efa90
