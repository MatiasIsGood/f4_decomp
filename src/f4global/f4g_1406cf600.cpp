#define NIPOINT3A_SPECIAL_MEMBERS
#include "Actor.h"
#include "ActorPackage.h"
#include "BSPathingLocation.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stdlib.h>
#include <float.h>

class TESObjectCELL {
public:
    char cellHeader[0x40];
    unsigned short sCellFlags;
};
class TESPackage {
public:
    int GetEscortFollowDistance();
};
extern const float DAT_14371b000, DAT_14371afe8, DAT_14371b018;
extern Actor *DAT_145aa4388;
extern bool FUN_140daf800(const Actor *);
extern float FUN_140d86500(const Actor *);
extern bool FUN_140d71b50(const Actor *);
extern unsigned char FUN_140d71b70(const Actor *);

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
// The actor passes the handle back in caller storage addressed by the second argument.
extern ActorHandle &FUN_140d89690(Actor *, ActorHandle &);

extern BSPathingLocation &FUN_1424891f0(BSPathingLocation *, const BSPathingLocation &);
extern void FUN_1424891c0(BSPathingLocation *);
class Pathing {
public:
    // The caller supplies result storage after the object and destroys the location after use.
    BSPathingLocation &FUN_140768570(BSPathingLocation &result, const Actor *);
};
extern Pathing *DAT_1458cd038;

class BSPathingLockData {
public:
    virtual ~BSPathingLockData();
    volatile long uiRefCount;
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    void DecRef() { long count = _InterlockedDecrement(&uiRefCount); if (!count) delete this; }
};

class PathingLockData : public BSPathingLockData {
    char lockData[0x38];
public:
    static void *operator new(size_t size) {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
    // The constructor receives the address of the handle returned by the actor.
    PathingLockData(const unsigned *, bool);
};

template<class T> class PathingPtr {
public:
    T *pPtr;
    explicit PathingPtr(T *p) : pPtr(p) { if (p) p->IncRef(); }
    PathingPtr(const PathingPtr &rhs) : pPtr(rhs.pPtr) { if (pPtr) pPtr->IncRef(); }
    __forceinline ~PathingPtr() { T *old = pPtr; if (old) old->DecRef(); }
    T *operator->() const { return pPtr; }
    __forceinline void Clear() {
        T *old = pPtr;
        if (old) {
            pPtr = 0;
            old->DecRef();
        }
    }
    __forceinline PathingPtr &operator=(T *next) {
        T *old = pPtr;
        if (next != old) {
            if (next) next->IncRef();
            pPtr = next;
            if (old) old->DecRef();
        }
        return *this;
    }
};

class BSPathingStart {
public:
    BSPathingLocation Location;
    float Tangent;
    __forceinline void SetLocation(const BSPathingLocation &loc) {
        unsigned char clientData = Location.uiClientData;
        FUN_1424891f0(&Location, loc);
        Location.uiClientData = clientData;
    }
};
class BSPathingGoal {
public:
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
    __forceinline void SetLocation(const BSPathingLocation &loc) {
        unsigned char clientData = Location.uiClientData;
        FUN_1424891f0(&Location, loc);
        Location.uiClientData = clientData;
    }
};
class BSPathingSearchParameters {
public:
    float fPreferredCostFactor, fTangentSmoothingFactor;
    unsigned short uiRetryCount, uiFlags;
};
class BSPathingActorAttributes {
public:
    float fRadius, fHeight, fFloatHeight;
    PathingPtr<BSPathingLockData> spLockData;
    unsigned uiData;
    unsigned char ucTraversalFlags;
};
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    volatile long uiRefCount;
    BSPathingStart Start;
    BSPathingGoal Goal;
    char Restrictions[0x18];
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    char movementData[0x60];

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    void DecRef() { long count = _InterlockedDecrement(&uiRefCount); if (!count) delete this; }
};
class PathingRequest : public BSPathingRequest {
public:
    static void *operator new(size_t size) {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
    PathingRequest();
};
extern void FUN_1424c26d0(BSPathingRequest *, const PathingPtr<BSPathingLockData> &);
class BSPathingSolution;
extern void FUN_14249c4f0(BSPathingSolution *);
class BSPathingSolution {
public:
    volatile long refCount;
    bool IsValid() const;
    float ComputeTotalPathLength() const;
    __forceinline void IncRef() { _InterlockedIncrement(&refCount); }
    __forceinline void DecRef() {
        long count = _InterlockedDecrement(&refCount); if (!count) {
            FUN_14249c4f0(this);
            MemoryManager::Instance().Deallocate(this, false);
        }
    }
};

class BSActorPathingMessage {
public:
    int msgType;
    PathingPtr<BSPathingRequest> spRequest;
    PathingPtr<BSPathingSolution> spSolution;
    BSActorPathingMessage();
};
extern void *FUN_14000da30(class BSActorPathingMessageQueue*, unsigned);
extern void FUN_141b10d00(BSTArrayBase*);

class BSActorPathingMessageQueue {
public:
    static void* operator new(size_t size) {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
    bool TryPop(BSActorPathingMessage &);
    bool Push(const BSActorPathingMessage &);
    void IncRef() { _InterlockedIncrement(&refs); }
    void DecRef() {
        long count = _InterlockedDecrement(&refs);
        if (count == 0)
            FUN_14000da30(this, 1);
    }
    struct Messages {
        unsigned capacity;
        __declspec(align(8)) char localMessages[24];
        BSTArrayBase count;
        Messages() : capacity(0x80000000) { FUN_141b10d00(&count); }
    };
    struct QueueLock : BSSpinLock {
        QueueLock() {
            owningThread = 0;
            lockCount = 0;
        }
    };
    BSActorPathingMessageQueue() : refs(0), MessagesALock() {}

    long refs;
    Messages MessagesA;
    QueueLock MessagesALock;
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

class BGSProcedureEscortExecState {
public:
    char escortData[0x48];
    PathingPtr<BSPathingRequest> spEscortRequest, spEscortedRequest;
    PathingPtr<BSActorPathingMessageQueue> spEscortQueue, spEscortedQueue;
};
class BGSProcessParams {
public:
    char processData[0x18];
    ActorPackage *pActorPackage;
};
class BGSProcessContext {
public:
    BGSProcessParams &rParams;
    BGSProcedureEscortExecState &rExecState;
};

static __forceinline void BuildEscortPath(Actor *actor, const BSPathingLocation &goal,
    float radius, BSPathingLockData *lock, bool large, float goalRadius,
    PathingPtr<BSPathingRequest> &request, PathingPtr<BSActorPathingMessageQueue> &queue) {
    request = new PathingRequest;
    request->ActorAttributes.ucTraversalFlags = FUN_140d71b70(actor);
    BSPathingLocation start;
    request->Start.SetLocation(DAT_1458cd038->FUN_140768570(start, actor));
    FUN_1424891c0(&start);
    request->Goal.SetLocation(goal);
    request->ActorAttributes.fRadius = radius;
    FUN_1424c26d0(request.pPtr, PathingPtr<BSPathingLockData>(lock));
    if (large)
        request->ActorAttributes.ucTraversalFlags |= 0x10;
    else
        request->ActorAttributes.ucTraversalFlags &= ~0x10;
    BSPathingRequest *path = request.pPtr;
    path->Goal.fGoalRadius = goalRadius <= 0.0f ? FLT_MAX : goalRadius;
    request->SearchParameters.uiFlags |= 4;
    queue = new BSActorPathingMessageQueue;
    FUN_1424a4ab0(BSPathManager::Instance(), request, queue, true);
}

class BGSProcedureEscort {
protected:
    bool ShouldWaitForEscortTarget(BGSProcessContext &, Actor *, Actor *, BSPathingLocation &,
                                   float, float, bool *, bool *, float *, float *) const;
};

// src: PC_PDB_2019 0x1406cf600
bool BGSProcedureEscort::ShouldWaitForEscortTarget(BGSProcessContext &arContext,
    Actor *apActor, Actor *apEscortedActor, BSPathingLocation &goalLoc,
    float afGoalRadius, float afWaitDistance, bool *abSlowDownOut, bool *apbResultAvailable,
    float *apfDistEscorterToGoal, float *apfDistEscortedToGoal) const {
    BGSProcedureEscortExecState &state = arContext.rExecState;
    __declspec(align(16)) NiPoint3A delta = apActor->data.Location - apEscortedActor->data.Location;
    bool available = false;
    bool wait = false;
    TESPackage *package = arContext.rParams.pActorPackage->pPackage;
    BSPathingLocation escort, escorted;
    DAT_1458cd038->FUN_140768570(escort, apActor);
    DAT_1458cd038->FUN_140768570(escorted, apEscortedActor);
    PathingPtr<BSPathingRequest> &escortedRequest = state.spEscortedRequest;
    if (state.spEscortRequest.pPtr && escortedRequest.pPtr) {
        BSActorPathingMessage first, second;
        if (state.spEscortQueue->TryPop(first)) {
            if (state.spEscortedQueue->TryPop(second)) {
                available = true;
                state.spEscortRequest.Clear();
                escortedRequest.Clear();
                state.spEscortQueue.Clear();
                state.spEscortedQueue.Clear();
                PathingPtr<BSPathingSolution> escortPath = first.spSolution;
                PathingPtr<BSPathingSolution> escortedPath = second.spSolution;
                if (escortPath.pPtr && escortedPath.pPtr) {
                    if (!escortPath->IsValid()) {
                        available = false;
                        wait = true;
                    } else if (!escortedPath->IsValid()) {
                        wait = true;
                    } else {
                        float distance = first.spSolution->ComputeTotalPathLength();
                        float targetDistance = second.spSolution->ComputeTotalPathLength();
                        if (apfDistEscortedToGoal) *apfDistEscortedToGoal = targetDistance;
                        if (apfDistEscorterToGoal) *apfDistEscorterToGoal = distance;
                        if (distance < targetDistance) {
                            float limit;
                            if (afWaitDistance != 0.0f)
                                limit = afWaitDistance;
                            else {
                                int follow = package->GetEscortFollowDistance();
                                int minimum = follow <= 200 ? 200 : follow;
                                if (apEscortedActor == DAT_145aa4388)
                                    limit = float(minimum);
                                else if (apActor->pParentCell->sCellFlags & 1)
                                    limit = DAT_14371b000;
                                else
                                    limit = float(minimum) * DAT_14371afe8;
                            }
                            if (FUN_140daf800(apActor)) limit += DAT_14371b018;
                            float squared = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
                            limit *= limit;
                            if (abSlowDownOut) *abSlowDownOut = squared > limit * 0.44444f;
                            if (squared > limit) {
                                if (abSlowDownOut) *abSlowDownOut = false;
                                wait = true;
                            }
                        }
                    }
                }
            } else {
                state.spEscortQueue->Push(first);
            }
        }
    } else {
        ActorHandle handle;
        PathingPtr<BSPathingLockData> lock(new PathingLockData(&FUN_140d89690(apActor, handle).iBits, true));
        float escortedRadius = FUN_140d86500(apEscortedActor);
        float actorRadius = FUN_140d86500(apActor);
        float radius = actorRadius > escortedRadius ? actorRadius : escortedRadius;
        bool large = FUN_140d71b50(apActor) || FUN_140d71b50(apEscortedActor);
        BuildEscortPath(apActor, goalLoc, radius, lock.pPtr, large, afGoalRadius,
                        state.spEscortRequest, state.spEscortQueue);
        BuildEscortPath(apEscortedActor, goalLoc, radius, lock.pPtr, large, afGoalRadius,
                        escortedRequest, state.spEscortedQueue);
    }
    if (!available) wait = !FUN_140daf800(apActor);
    if (apbResultAvailable) *apbResultAvailable = available;
    FUN_1424891c0(&escorted);
    FUN_1424891c0(&escort);
    return wait;
}
