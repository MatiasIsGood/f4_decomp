#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "Actor.h"
#include "AIProcess.h"
#include "BSPathingLocation.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "BSIntrusiveRefCounted.h"

class Actor;
class AIProcess;
class BGSLocation;
class BGSProcedureDialogueExecState;
class BGSStoryEventManager;
class BGSAIOperationsMeter;
class BSPathingAvoidNodeArray;
class BSPathingRequest;

class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
    unsigned iHandleEntryBits;
    BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

// The resolver receives a handle by address and fills the owning pointer.
// @f4-second-body 0x140023740
bool FUN_140023740(ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry &rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<Actor *>(rEntry.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut != nullptr;
}

class BGSScene {
  public:
    char sceneState[0x28];
    unsigned int uiFlags;
    bool TestFlag(unsigned int bit) const { return ((uiFlags >> bit) & 1) != 0; }
};

class TESPackage {
  public:
    char packageState[0x20];
    unsigned int uiFlags;
    bool TestFlag(unsigned int bit) const { return ((uiFlags >> bit) & 1) != 0; }
};

// These actor operations dispatch through the primary table. Knock state uses the movement base.
inline bool IsDead(Actor *actor) {
    typedef bool (*IsDeadFn)(Actor *, bool);
    return (*reinterpret_cast<IsDeadFn **>(actor))[192](actor, false);
}
inline BGSScene *GetCurrentScene(Actor *actor) {
    typedef BGSScene *(*SceneFn)(Actor *);
    return (*reinterpret_cast<SceneFn **>(actor))[92](actor);
}
inline void StopInteractingQuick(Actor *actor) {
    typedef void (*StopFn)(Actor *);
    (*reinterpret_cast<StopFn **>(actor))[246](actor);
}
inline void StandUp(Actor *actor) {
    typedef void (*StandFn)(Actor *);
    (*reinterpret_cast<StandFn **>(actor))[249](actor);
}
inline int GetKnockState(ActorState *state) {
    typedef int (*KnockStateFn)(ActorState *);
    return (*reinterpret_cast<KnockStateFn **>(state))[36](state);
}
// GetActorHandle stores the result in the second argument and returns its address.
extern ActorHandle *FUN_140d89690(Actor *, ActorHandle *);
class BSPathingSolution : public BSIntrusiveRefCounted {
  public:
    virtual ~BSPathingSolution();
};

class BSPathingGoal {
  public:
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
};

class BSPathingRequest : public BSIntrusiveRefCounted {
  public:
    virtual ~BSPathingRequest();
    char startState[0x48 - 0xc];
    BSPathingGoal Goal;
};

template <class T> class BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> {
  public:
    T *ptr;
    BSTSmartPointer() : ptr(0) {}
    BSTSmartPointer(T *p) : ptr(p) {
        if (ptr)
            _InterlockedIncrement(reinterpret_cast<long *>(&ptr->uiRefCount));
    }
    ~BSTSmartPointer() {
        T *p = ptr;
        if (p && p->DecRef() == 0)
            delete p;
    }
    T *operator->() const { return ptr; }
};
typedef BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> PathingRequestPtr;
typedef BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> PathingSolutionPtr;
// The goal owns a cell until the request has been built and installed.
extern void FUN_1424891c0(BSPathingLocation *);
class GoalLocation : public BSPathingLocation {
  public:
    ~GoalLocation() { FUN_1424891c0(this); }
};
class Pathing {
  public:
    // Both overloads construct the result in caller storage and the caller releases its cell.
    GoalLocation FUN_140768860(const NiPoint3 &arLocation, TESObjectCELL *apCell,
                               TESWorldSpace *apWorldSpace);
    GoalLocation FUN_140768570(const Actor *apActor);
};

class IAIWorldLocation {
  public:
    virtual void unresolved_vfunc_0();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();

    virtual bool IsRefAtLocation(const TESObjectREFR *apRef) const;
    virtual void unresolved_vfunc_6();

    virtual const NiPoint3 &GetPosition() const;
    virtual TESObjectCELL *GetCell() const;
    virtual TESWorldSpace *GetWorldSpace() const;
    virtual void unresolved_vfunc_10();

    virtual float GetRadius() const;
};

class IProcedureTreeExecState {
  public:
    virtual ~IProcedureTreeExecState();
};
struct ExecStateCreator {
    virtual void unresolved_vfunc_0();
    virtual IProcedureTreeExecState *Create();
};
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}
template <class T> struct Entry {
    BSStringPool::Entry *key;
    T *value;
    Entry *next;
};
template <class T, unsigned N> struct FactoryManager {
    char tableHeader[0xc];
    unsigned capacity;
    char freeListState[8];
    Entry<T> *sentinel;
    Entry<T> local[N];
    Entry<T> *entries;

    __forceinline Entry<T> *Find(const BSFixedString &name) {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, (unsigned __int64)name.pData, 0);
        Entry<T> *found = 0;
        if (entries) {
            Entry<T> *e = entries + (hash & (capacity - 1));
            if (e && e->next) {
                do {
                    if (e->key == name.pData) {
                        found = e;
                        break;
                    }
                    e = e->next;
                    if (!e)
                        break;
                } while (e != sentinel);
            }
        }
        return found;
    }
};
extern FactoryManager<ExecStateCreator, 256> &FUN_1406bf130();
extern BSFixedString DAT_145a030c0;

struct BGSTopicSubtypeUnion {
    unsigned int uiType;
    unsigned int uiSubtype;
};

class BGSProcedureDialogueExecState : public IProcedureTreeExecState {
  public:
    unsigned int uiPad;
    ActorHandle hSpeaker;
    ActorHandle hTarget;
    BGSTopicSubtypeUnion TopicSelection;
};

struct BGSProcessData {
    Actor *pActor;
};

class BGSProcessContext {
  public:
    BGSProcessData *pData;
    IProcedureTreeExecState *pExecState;
    bool bNodeSucceeded;
    bool bNodeFailed;
    bool bNodeRunning;
    BGSProcessContext(BGSProcessData *apData, IProcedureTreeExecState *apState)
        : pData(apData), pExecState(apState), bNodeSucceeded(false), bNodeFailed(false), bNodeRunning(false) {
    }
};

class BGSDialogueEvent {
  public:
    BGSLocation *pLocation;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> hActor1;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> hActor2;
};

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

extern void FUN_1406c84b0(BGSProcedureDialogueExecState *self, BGSProcessContext &arContext);
extern void FUN_1407170e0(BGSProcessContext *self);
extern void FUN_140717100(BGSProcessContext *self);
extern bool FUN_140dae8e0(Actor const *self, PathingSolutionPtr &aspRetPathingSolution);
extern bool FUN_140daf7c0(Actor const *self);
extern bool FUN_140daf860(Actor const *self);
// The callee forwards the output to ActorMover::GetCurrentGoal(NiPoint3 &).
extern bool FUN_140db03e0(Actor *self, NiPoint3 &arRetLocation);
extern bool FUN_140d79b00(Actor *self, bool abIncludeMount);
extern void *FUN_1400030d0(unsigned __int64 aSize);
extern BSPathingRequest *FUN_1424c1f50(void *self);
extern BSPathingRequest *FUN_14077b570(void *self);
extern void FUN_140daef70(Actor *self, const PathingRequestPtr &aspRequest, BSPathingLocation &aGoalLocation,
                          float afTargetRadius, BSPathingAvoidNodeArray *apAvoidNodes,
                          bool abWalkingExitsOnly);
extern void FUN_1424c28f0(BSPathingRequest *self, unsigned int aiActorID);
extern bool FUN_140dae310(Actor *self, const PathingRequestPtr &aspPathingRequest);
extern bool FUN_140db9930(Actor *self);
extern bool FUN_140dae940(Actor *self, NiPoint3 aTargetPoint, float afAngleTolerance);
extern float FUN_14040f6f0(TESObjectREFR const *self, TESObjectREFR const *apRef, bool abDisabled,
                           bool abSameSpace, bool abDiffZHeight);
extern bool FUN_1406a2e00(BGSAIOperationsMeter *self);
extern const PathingRequestPtr &FUN_14000d790(PathingRequestPtr *self, BSPathingRequest *apRhs);
extern bool FUN_140daf800(Actor const *self);
extern TESPackage *FUN_140da8e60(Actor const *self);
extern void FUN_140d892e0(Actor *self, bool bNotRunOnceDialogue);
extern BGSLocation *FUN_14040eff0(TESObjectREFR const *self);
extern BGSStoryEventManager &FUN_14038ad70();
extern unsigned int FUN_1407ed840(BGSStoryEventManager *self, unsigned int auiIndex, void const *apEvent);
extern void FUN_140d816d0(Actor *self);
extern void FUN_1407e72e0(BGSDialogueEvent *self, BGSLocation *apLocation, TESObjectREFR *apActor1,
                          TESObjectREFR *apActor2);

extern Actor *DAT_1459d6fd0;
extern Pathing *DAT_1458cd038;
extern BGSAIOperationsMeter *DAT_145a01710;
extern const NiPoint3 DAT_1438487e0;
extern unsigned int DAT_14374ab74;
extern float DAT_14371b5d0;
extern float DAT_14371a9b8;
extern float DAT_145b5b6d0;

class BGSProcedureDialogueActivateExecState : public IProcedureTreeExecState {
  public:
    const IAIWorldLocation *pWaitLocation;
    const IAIWorldLocation *pTargetTriggerLocation;
    PathingRequestPtr spPathRequest;
    ActorHandle hActorToSpeakTo;
    float fEventWaitTimer;
    BGSTopicSubtypeUnion TopicSelection;
    BGSProcedureDialogueExecState *pDialogueExecState;
    bool bHeadTrackTarget;
    bool bSceneRequested;
    bool bScenePlaying;

  protected:
    void ProcessHigh(BGSProcessContext &arContext);
};

static __forceinline void WaitForDialogue(Actor *apTarget) {
    if (apTarget->pCurrentProcess && apTarget->pCurrentProcess->ucProcessLevel <= 1)
        FUN_140d816d0(apTarget);
}

// src: PC_PDB_2019 0x1406ca460
void BGSProcedureDialogueActivateExecState::ProcessHigh(BGSProcessContext &arContext) {
    Actor *pActor = arContext.pData->pActor;
    if (!pActor->pCurrentProcess)
        return;
    if (pDialogueExecState) {
        BGSProcessContext activateContext(arContext.pData, pDialogueExecState);
        FUN_1406c84b0(pDialogueExecState, activateContext);
        if (activateContext.bNodeSucceeded)
            FUN_1407170e0(&arContext);
        return;
    }
    NiPointer<Actor> sptargetActor;
    FUN_140023740(hActorToSpeakTo, sptargetActor);
    if (sptargetActor) {
        if (IsDead(sptargetActor)) {
            StopInteractingQuick(pActor);
            FUN_140717100(&arContext);
        } else if (sptargetActor == DAT_1459d6fd0) {
            PathingSolutionPtr spcurrentRequest;
            FUN_140dae8e0(pActor, spcurrentRequest);
            bool bArrived =
                !spPathRequest.ptr ||
                (static_cast<void *>(spPathRequest.ptr) == spcurrentRequest.ptr && FUN_140daf7c0(pActor));
            bool bRepath;
            if (!bArrived && !FUN_140daf860(pActor)) {
                NiPoint3 delta = DAT_1438487e0;
                FUN_140db03e0(pActor, delta);
                delta -= pWaitLocation->GetPosition();
                bRepath = delta.Dot(delta) > 10000.0f;
            } else {
                bRepath = pWaitLocation && !pWaitLocation->IsRefAtLocation(pActor);
            }
            if (bRepath) {
                if (FUN_140d79b00(pActor, false)) {
                    StandUp(pActor);
                } else {
                    MemoryContext context(0x4a);
                    void *pMemory = FUN_1400030d0(0x140);
                    PathingRequestPtr sprequest(pMemory ? FUN_1424c1f50(pMemory) : 0);
                    Pathing *pPathing = DAT_1458cd038;
                    GoalLocation targetLoc =
                        pPathing->FUN_140768860(pWaitLocation->GetPosition(), pWaitLocation->GetCell(),
                                                pWaitLocation->GetWorldSpace());
                    FUN_140daef70(pActor, sprequest, targetLoc, pWaitLocation->GetRadius(), 0, false);
                    unsigned char &clientData = sprequest->Goal.Location.uiClientData;
                    clientData &= ~1u;
                    clientData |= 2;
                    FUN_1424c28f0(sprequest.ptr, sptargetActor->iFormID);
                    FUN_140dae310(pActor, sprequest);
                }
            } else if (bArrived) {
                if (!pTargetTriggerLocation || pTargetTriggerLocation->IsRefAtLocation(sptargetActor)) {
                    if (bHeadTrackTarget) {
                        if (FUN_140db9930(sptargetActor) && GetKnockState(sptargetActor) == 0)
                            FUN_140dae940(sptargetActor, pActor->data.Location, 1.17549435e-38f);
                        if (FUN_140db9930(pActor) && GetKnockState(pActor) == 0)
                            FUN_140dae940(pActor, sptargetActor->data.Location, 1.17549435e-38f);
                    }
                    IProcedureTreeExecState *pState = 0;
                    Entry<ExecStateCreator> *it = FUN_1406bf130().Find(DAT_145a030c0);
                    if (it && it->value)
                        pState = it->value->Create();
                    pDialogueExecState = static_cast<BGSProcedureDialogueExecState *>(pState);
                    if (pDialogueExecState) {
                        ActorHandle hSpeaker;
                        pDialogueExecState->hSpeaker = *FUN_140d89690(pActor, &hSpeaker);
                        pDialogueExecState->hTarget = hActorToSpeakTo;
                        pDialogueExecState->TopicSelection = TopicSelection;
                    }
                }
            }
        } else {
            BGSScene *pScene = GetCurrentScene(pActor);
            if (pScene) {
                if (!bScenePlaying) {
                    if (!pScene->TestFlag(5) || !sptargetActor->pCurrentProcess) {
                        FUN_140717100(&arContext);
                    } else {
                        bSceneRequested = true;
                        pScene->uiFlags |= 4;
                        float fDistance = DAT_14371b5d0;
                        bool bFar;
                        if (!FUN_140daf7c0(pActor) && !FUN_140daf860(pActor)) {
                            NiPoint3 delta = DAT_1438487e0;
                            FUN_140db03e0(pActor, delta);
                            delta -= sptargetActor->data.Location;
                            bFar = delta.Dot(delta) > 10000.0f;
                        } else {
                            bFar = FUN_14040f6f0(pActor, sptargetActor, false, false, true) >
                                   fDistance * fDistance;
                        }
                        if (bFar) {
                            if (FUN_140d79b00(pActor, false)) {
                                StandUp(pActor);
                            } else if (FUN_1406a2e00(DAT_145a01710)) {
                                MemoryContext context(0x4a);
                                void *pMemory = FUN_1400030d0(0x140);
                                FUN_14000d790(&spPathRequest, pMemory ? FUN_14077b570(pMemory) : 0);
                                GoalLocation targetLoc = DAT_1458cd038->FUN_140768570(sptargetActor);
                                FUN_140daef70(pActor, spPathRequest, targetLoc, fDistance, 0, false);
                                unsigned char &clientData = spPathRequest->Goal.Location.uiClientData;
                                clientData &= ~1u;
                                clientData |= 2;
                                FUN_1424c28f0(spPathRequest.ptr, sptargetActor->iFormID);
                                FUN_140dae310(pActor, spPathRequest);
                            }
                        } else if (!FUN_140daf800(pActor)) {
                            if (sptargetActor != pActor) {
                                FUN_140dae940(sptargetActor, pActor->data.Location, 1.17549435e-38f);
                                FUN_140dae940(pActor, sptargetActor->data.Location, 1.17549435e-38f);
                            }
                            pScene->uiFlags &= ~4;
                            bScenePlaying = true;
                            WaitForDialogue(sptargetActor);
                        }
                    }
                }
            } else if (bSceneRequested) {
                NiPointer<Actor> spactorToSpeakTo;
                FUN_140023740(hActorToSpeakTo, spactorToSpeakTo);
                if (spactorToSpeakTo) {
                    TESPackage *pPackage = FUN_140da8e60(spactorToSpeakTo);
                    if (pPackage && pPackage->TestFlag(5))
                        FUN_140d892e0(spactorToSpeakTo, false);
                }
                FUN_1407170e0(&arContext);
            } else if (fEventWaitTimer < 0.0f) {
                BGSDialogueEvent actordialogueevent;
                FUN_1407e72e0(&actordialogueevent, FUN_14040eff0(pActor), pActor, sptargetActor);
                FUN_1407ed840(&FUN_14038ad70(), DAT_14374ab74, &actordialogueevent);
                fEventWaitTimer = DAT_14371a9b8;
                WaitForDialogue(sptargetActor);
            } else {
                fEventWaitTimer -= DAT_145b5b6d0;
                if (!(fEventWaitTimer > 0.0f))
                    FUN_140717100(&arContext);
            }
        }
    } else {
        FUN_140717100(&arContext);
    }
}
