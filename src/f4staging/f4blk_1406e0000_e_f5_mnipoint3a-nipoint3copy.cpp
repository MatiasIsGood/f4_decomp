// src/f4staging/f4blk_1406e0000_e_f5_mnipoint3a-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "BSPathingLocation.h"
#include "MemoryManager.h"
#include <float.h>
#include <math.h>
#include <stdlib.h>

// @f4 0x1406ee010
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_1406ee010 {
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// Both path tangents occupy separate 16-byte aligned stack slots.
typedef __declspec(align(16)) NiPoint3A AlignedPoint;
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > RefHandle;
class PatrolActorPackageData {
public:
    // The caller supplies handle storage immediately after the object pointer.
    RefHandle &FUN_140f578b0(RefHandle &result, unsigned lookAhead, bool allowLoop);
};
template <class T> class NiPointer {
public:
  T *pObject;
  T *operator->() const { return pObject; }
  NiPointer &operator=(T *obj) {
    T *old = pObject;
    if (old != obj) {
      if (obj)
        obj->IncRefCount();
      pObject = obj;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  NiPointer() : pObject(0) {}
  explicit NiPointer(const RefHandle &handle);
  void reset() {
    if (pObject) {
      NiPointer<T> previous;
      previous.pObject = pObject;
      pObject = 0;
    }
  }
  ~NiPointer() {
    if (pObject)
      pObject->DecRefCount();
  }
};
struct HandleEntry {
  uint32_t iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.pObject != 0;
}

template <> inline NiPointer<TESObjectREFR>::NiPointer(const RefHandle &handle) : pObject(0) {
    FUN_14000ac90(handle, *this);
}

extern BSPathingLocation &FUN_1424891f0(BSPathingLocation *, const BSPathingLocation &);
extern void FUN_1424891c0(BSPathingLocation *);
extern float FUN_141b8f780(const NiPoint3 *);
class Pathing {
public:
    // The call passes result storage in the second argument and returns its address.
    BSPathingLocation &FUN_140768620(BSPathingLocation &result, const TESObjectREFR *);
};
extern Pathing *DAT_1458cd038;
class BSPathingStart {
public:
    BSPathingLocation Location;
    float Tangent;
    __forceinline void SetLocation(const BSPathingLocation &loc) {
        unsigned char clientData = Location.uiClientData;
        FUN_1424891f0(&Location, loc);
        Location.uiClientData = clientData;
    }
    __forceinline void SetHeading(float angle) {
        Tangent = angle;
        (&Location.uiClientData)[0] &= ~2;
        (&Location.uiClientData)[0] |= 1;
    }
    __forceinline void SetMoving(bool moving) {
        Location.uiClientData &= ~8;
        Location.uiClientData |= moving ? 8 : 0;
    }
};
class BSPathingGoal {
public:
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
    float GetZAngle(const NiPoint3 &, float) const;
    __forceinline float Heading(float fallback) const { return GetZAngle(Location.Location, fallback); }
    __forceinline void SetHeading(float angle) {
        Location.uiClientData &= ~8;
        Location.uiClientData |= 4;
        TargetPoint.x = angle;
    }
};
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    volatile long refCount;
    BSPathingStart Start;
    BSPathingGoal Goal;
    __forceinline void AddRef() { _InterlockedIncrement(&refCount); }
    __forceinline void Release() { if (!_InterlockedDecrement(&refCount)) delete this; }
};
class PathingRequest : public BSPathingRequest {};
class BSPathingSolution;
extern void FUN_14249c4f0(BSPathingSolution *);
class BSPathingSolution {
public:
    volatile long refCount;
    bool IsValid() const;
    bool FindTangentOnPath(float, NiPoint3 &) const;
    __forceinline void AddRef() { _InterlockedIncrement(&refCount); }
    __forceinline void Release() {
        if (!_InterlockedDecrement(&refCount)) {
            FUN_14249c4f0(this);
            MemoryManager::Instance().Deallocate(this, false);
        }
    }
};
class BSActorPathingMessageQueue;
extern void *FUN_14000da30(BSActorPathingMessageQueue *, unsigned);
template<class T> class PathingPtr {
public:
    T *pPtr;
    explicit PathingPtr(T *p = 0) : pPtr(p) { if (p) p->AddRef(); }
    __forceinline ~PathingPtr() { T *old = pPtr; if (old) old->Release(); }
    T *operator->() const { return pPtr; }
    __forceinline void Clear() {
        T *old = pPtr;
        if (old) {
            pPtr = 0;
            old->Release();
        }
    }
    PathingPtr &operator=(const PathingPtr &rhs) {
        T *old = pPtr;
        T *next = rhs.pPtr;
        if (next != old) {
            if (next) next->AddRef();
            pPtr = next;
            if (old) old->Release();
        }
        return *this;
    }
};
class BSActorPathingMessage {
public:
    int msgType;
    PathingPtr<BSPathingRequest> spRequest;
    PathingPtr<BSPathingSolution> spSolution;
    BSActorPathingMessage();
};
class BSActorPathingMessageQueue {
public:
    volatile long refCount;
    bool TryPop(BSActorPathingMessage &);
    __forceinline void Release() { if (!_InterlockedDecrement(&refCount)) FUN_14000da30(this, 1); }
};
class BSPathManager;
extern BSPathManager DAT_1458cd0a8;
extern unsigned DAT_1458cd0c8;
extern void DAT_142b51850();
extern BSPathManager *FUN_1424a4830(BSPathManager *);
extern bool FUN_1424a4ab0(BSPathManager *, const PathingPtr<BSPathingRequest> &,
                           const PathingPtr<BSActorPathingMessageQueue> &, bool);
class BSPathManager {
public:
    static __forceinline BSPathManager *Instance() {
        if (!(DAT_1458cd0c8 & 1)) {
            DAT_1458cd0c8 |= 1;
            FUN_1424a4830(&DAT_1458cd0a8);
            atexit(DAT_142b51850);
        }
        return &DAT_1458cd0a8;
    }
};
class BGSProcedureUseIdleMarkerExecState;
class BGSProcedureSitSleepExecState;
class BGSProcedurePatrolExecState {
public:
    void *methods;
    float fStandardPatrolPointRadius;
    PatrolActorPackageData *pPatrolData;
    BGSProcedureUseIdleMarkerExecState *pUseIdleMarkerExecState;
    BGSProcedureSitSleepExecState *pSitSleepExecState;
    char FurnTarget[0x20];
    PathingPtr<PathingRequest> spPathRequest, spNextPathRequest;
    PathingPtr<BSPathingSolution> spNextPath;
    PathingPtr<PathingRequest> spToOneAheadMarkerPathRequest, spOneToTwoAheadMarkerPathRequest;
    PathingPtr<BSActorPathingMessageQueue> spBuildingNextPathQueue;
protected:
    friend class BGSProcedurePatrol;
    float GetPatrolPointRadius() const;
};
class BGSProcessParams;
class BGSProcessContext {
public:
    BGSProcessParams &rParams;
    BGSProcedurePatrolExecState &rExecState;
};
class BGSProcedurePatrol {
protected:
    bool UpdateBuildQueue(BGSProcessContext &, const TESObjectREFR &, bool) const;
};
extern void FUN_1406edda0(const BGSProcedurePatrol *, const BGSProcessContext &, const TESObjectREFR &,
                          float, PathingPtr<PathingRequest> &);
extern const float DAT_14373fe80;
extern const float DAT_142c48d60;
extern float DAT_145a056d4;
static const float pi = 3.141592654f;
static __forceinline float NormalizeAngle(float angle) {
    if (angle > pi) angle = fmodf(angle - -pi, 2.0f * pi) - pi;
    else if (angle < -pi) angle = fmodf(angle - -pi, 2.0f * pi) + pi;
    return angle;
}

// src: PC_PDB_2019 0x1406ee010
bool BGSProcedurePatrol::UpdateBuildQueue(BGSProcessContext &arContext,
    const TESObjectREFR &arCurrentPatrolReferenceC, bool abPathRepeatableC) const {
    MemoryContext memory(0x4a);
    BGSProcedurePatrolExecState &state = arContext.rExecState;
    bool success = true;
    BSActorPathingMessage pathMessage;
    while (state.spBuildingNextPathQueue.pPtr && state.spBuildingNextPathQueue->TryPop(pathMessage)) {
        if (pathMessage.spRequest.pPtr == state.spToOneAheadMarkerPathRequest.pPtr ||
            pathMessage.spRequest.pPtr == state.spOneToTwoAheadMarkerPathRequest.pPtr) {
            bool failed = true;
            if (pathMessage.spSolution.pPtr && pathMessage.spSolution->IsValid()) {
                if (!state.spNextPathRequest.pPtr) {
                    RefHandle handle;
                    NiPointer<TESObjectREFR> sponeRefAhead(state.pPatrolData->FUN_140f578b0(handle, 1, abPathRepeatableC));
                    if (sponeRefAhead.pObject) {
                        FUN_1406edda0(this, arContext, *sponeRefAhead.pObject, state.GetPatrolPointRadius(), state.spNextPathRequest);
                        PathingRequest *request = state.spNextPathRequest.pPtr;
                        BSPathingLocation start;
                        request->Start.SetLocation(DAT_1458cd038->FUN_140768620(start, &arCurrentPatrolReferenceC));
                        FUN_1424891c0(&start);
                        if (state.spPathRequest.pPtr) {
                            float heading = state.spPathRequest->Goal.Heading(arCurrentPatrolReferenceC.data.Angle.z);
                            state.spNextPathRequest->Start.SetHeading(heading);
                        }
                        float angle = sponeRefAhead->data.Angle.z;
                        AlignedPoint pathTangent = NiPoint3::ZERO;
                        if ((pathMessage.spRequest.pPtr == state.spToOneAheadMarkerPathRequest.pPtr &&
                             pathMessage.spSolution->FindTangentOnPath(DAT_142c48d60, pathTangent)) ||
                            (pathMessage.spRequest.pPtr == state.spOneToTwoAheadMarkerPathRequest.pPtr &&
                             pathMessage.spSolution->FindTangentOnPath(0.0f, pathTangent))) {
                            if (pathTangent.x != 0 || pathTangent.y != 0)
                                angle = FUN_141b8f780(&pathTangent);
                        }
                        state.spNextPathRequest->Goal.SetHeading(angle);
                        state.spNextPathRequest->Goal.fNormalizedSpeedAtGoal = 1.0f;
                        failed = false;
                    }
                } else {
                    float incoming = state.spNextPathRequest->Goal.Heading(FLT_MAX);
                    float outgoing = state.spNextPathRequest->Goal.Heading(FLT_MAX);
                    AlignedPoint pathTangent = NiPoint3::ZERO;
                    if (pathMessage.spRequest.pPtr == state.spToOneAheadMarkerPathRequest.pPtr &&
                        pathMessage.spSolution->FindTangentOnPath(DAT_142c48d60, pathTangent) &&
                        (pathTangent.x != 0 || pathTangent.y != 0)) {
                        incoming = FUN_141b8f780(&pathTangent);
                        failed = false;
                    } else if (pathMessage.spRequest.pPtr == state.spOneToTwoAheadMarkerPathRequest.pPtr &&
                               pathMessage.spSolution->FindTangentOnPath(0.0f, pathTangent) &&
                               (pathTangent.x != 0 || pathTangent.y != 0)) {
                        outgoing = FUN_141b8f780(&pathTangent);
                        failed = false;
                    }
                    incoming = NormalizeAngle(incoming);
                    outgoing = NormalizeAngle(outgoing);
                    if (!failed) {
                        float delta = outgoing - incoming;
                        if (delta > pi) delta -= DAT_14373fe80;
                        else if (delta < -pi) delta += DAT_14373fe80;
                        float heading = fabsf(NormalizeAngle(delta)) < DAT_145a056d4 ? incoming + delta * 0.5f : outgoing;
                        state.spNextPathRequest->Goal.SetHeading(heading);
                        state.spNextPathRequest->Start.SetMoving(state.spPathRequest.pPtr &&
                            state.spPathRequest->Goal.fNormalizedSpeedAtGoal > 0.0f);
                        PathingPtr<BSPathingRequest> baseRequest(state.spNextPathRequest.pPtr);
                        FUN_1424a4ab0(BSPathManager::Instance(), baseRequest, state.spBuildingNextPathQueue, true);
                    }
                }
                if (pathMessage.spRequest.pPtr == state.spToOneAheadMarkerPathRequest.pPtr)
                    state.spToOneAheadMarkerPathRequest.Clear();
                else if (pathMessage.spRequest.pPtr == state.spOneToTwoAheadMarkerPathRequest.pPtr)
                    state.spOneToTwoAheadMarkerPathRequest.Clear();
            }
            success = !failed;
        } else if (pathMessage.spRequest.pPtr == state.spNextPathRequest.pPtr &&
                   pathMessage.spSolution.pPtr && pathMessage.spSolution->IsValid()) {
            state.spNextPath = pathMessage.spSolution;
            state.spBuildingNextPathQueue.Clear();
        }
    }
    return success;
}
}   // namespace f4m_1406ee010
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
