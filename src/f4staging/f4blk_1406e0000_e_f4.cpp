// src/f4staging/f4blk_1406e0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x1406eedf0
namespace f4m_1406eedf0 {
class HandleManager;

// Reference-counted base of the game's objects.
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;
};

// Reference count whose low ten bits count the strong references.
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

// Base of the objects held by BSTSmartPointer.
class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    long DecRefCount() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* apObject) { apObject->IncRefCount(); }
    static void Release(T* apObject) {
        if (apObject && apObject->DecRefCount() == 0) {
            delete apObject;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& arPointer) : pObject(arPointer.pObject) {
        if (pObject) {
            RefManager<T>::Acquire(pObject);
        }
    }
    template <class U>
    BSTSmartPointer(U* const& apObject) : pObject(apObject) {
        if (apObject) {
            RefManager<U>::Acquire(apObject);
        }
    }
    BSTSmartPointer(BSTSmartPointer&& arPointer) : pObject(arPointer.pObject) { arPointer.pObject = nullptr; }
    ~BSTSmartPointer() { RefManager<T>::Release(pObject); }
    BSTSmartPointer& operator=(BSTSmartPointer&& arPointer) {
        if (pObject != arPointer.pObject) {
            T* old = pObject;
            pObject = arPointer.pObject;
            arPointer.pObject = old;
        }
        return *this;
    }
    T* operator->() const { return pObject; }
    T* get() const { return pObject; }

    T* pObject;
};

class BSPathingRequest : public BSIntrusiveRefCounted {};

class TESForm {
public:
    virtual ~TESForm();

    uint8_t pad08[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abIgnoreZ, bool abUseBound, bool abSkipDisabled) const;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) {}

    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : hHandle(arHandle.hHandle) {}

    Handle hHandle;
};

// Smart pointer that holds a reference on its object.
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    operator T*() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointer);
};

class Actor;

class AIProcess {
public:
    void SetTarget(Actor* apActor, BSPointerHandle<TESObjectREFR> ahTarget);
};

class BSPathingSolution : public BSIntrusiveRefCounted {};
class PathingRequest : public BSPathingRequest {};

class IMovementInterface {
public:
    virtual ~IMovementInterface();
};

class IMovementSetGoal : public IMovementInterface {
public:
    virtual bool SetGoal(const BSTSmartPointer<BSPathingRequest>& aspRequest);
    virtual void SetRequestRestrictions(const BSTSmartPointer<BSPathingRequest>& aspRequest);
    virtual void SetPath(const BSTSmartPointer<BSPathingSolution>& aspSolution, const BSTSmartPointer<BSPathingRequest>& aspRequest);
};

class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    virtual void Unk01();
    virtual void Unk02();
    virtual IMovementInterface* QueryInterface(const BSFixedString& arName);
};

enum FLY_STATE {
    FLY_STATE_NONE = 0,
    FLY_STATE_TAKEOFF = 1,
    FLY_STATE_CRUISING = 2,
    FLY_STATE_HOVERING = 3,
    FLY_STATE_LANDING = 4,
    FLY_STATE_PERCHING = 5,
    FLY_STATE_ACTION = 6
};

class ActorState {
public:
    virtual ~ActorState();

    FLY_STATE GetFlyState() const { return static_cast<FLY_STATE>(flyState); }
    bool IsFlying() const { return GetFlyState() != FLY_STATE_NONE && GetFlyState() != FLY_STATE_PERCHING; }

    uint32_t moveMode : 14;
    uint32_t flyState : 3;
    uint32_t lifeState : 4;
    uint32_t knockState : 4;
    uint32_t meleeAttackState : 3;
    uint32_t talkingToPlayer : 1;
    uint32_t forceRun : 1;
    uint32_t forceSneak : 1;
    uint32_t headTracking : 1;
    uint32_t stateFlags2;
};

class TESObjectREFRBody : public TESObjectREFR {
public:
    uint8_t pad30[0xF8];
};

class Actor : public TESObjectREFRBody, public ActorState {
public:
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;

    uint8_t pad138[0x1C8];
    AIProcess* currentProcess;
};

class PatrolActorPackageData {
public:
    BSPointerHandle<TESObjectREFR> GetCurrentReference();

    uint8_t pad00[0x8];
    uint32_t iState;
};

class IProcedureTreeExecState;

struct ProcedureExecArgs {
    Actor* pActor;
    void* pPackage;
};

class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
    virtual void Exit(const ProcedureExecArgs& arArgs);
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual const BSFixedString& GetName() const;
};

template <class T>
struct IBSTCreator {
    virtual ~IBSTCreator();
    virtual T* Create() const;
    virtual void Destroy(T* apObject) const;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

template <class Key, class Creator, int SIZE, template <class> class Singleton>
class BSTFactoryManager {
public:
    const Creator* GetFactory(const Key& arKey);
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> ExecStateFactoryManager;

void FUN_1406f0fe0(Actor* apActor, AIProcess* apProcess, PathingRequest* apRequest, float afDistanceSq, float afRadius);

extern const BSFixedString DAT_146594830;

class BGSProcedurePatrol;

class BGSProcedurePatrolExecState {
    friend class BGSProcedurePatrol;

protected:
    float GetPatrolPointRadius() const;

public:

    uint8_t pad00[0x10];
    PatrolActorPackageData* pPackageData;
    IProcedureTreeExecState* pSubState;
    uint8_t pad20[0x28];
    BSTSmartPointer<PathingRequest> spRequest;
    BSTSmartPointer<PathingRequest> spQueuedRequest;
    BSTSmartPointer<BSPathingSolution> spQueuedSolution;
    uint8_t pad60[0x18];
    bool bPathThroughReference;
};

struct ProcedureContextData {
    Actor* pActor;
    uint8_t pad08[0x10];
    void* pPackage;
};

class BGSProcessContext {
public:
    ProcedureContextData* pData;
    BGSProcedurePatrolExecState* pExecState;
};

class BGSProcedureBase {
public:
    static bool MountOrDismountHorse(BGSProcessContext& arContext, bool abAllowMount);
};

class BGSProcedurePatrol : public BGSProcedureBase {
protected:
    bool ShouldPathThroughReference(BGSProcessContext& arContext, const TESObjectREFR& arRef) const;
    bool StartUsingQueuedBuiltPath(BGSProcessContext& arContext, bool abAllowMount) const;
};

// src: PC_PDB_2019 0x1406eedf0
bool BGSProcedurePatrol::StartUsingQueuedBuiltPath(BGSProcessContext& arContext, bool abAllowMount) const {
    Actor* actor = arContext.pData->pActor;
    BGSProcedurePatrolExecState* state = arContext.pExecState;
    AIProcess* process = actor->currentProcess;
    if (state->pSubState) {
        ProcedureExecArgs args = {actor, arContext.pData->pPackage};
        state->pSubState->Exit(args);
        IProcedureTreeExecState* subState = state->pSubState;
        if (subState) {
            const IBSTCreator<IProcedureTreeExecState>* creator = BSTSingletonImplicit<ExecStateFactoryManager>::QInstance().GetFactory(subState->GetName());
            if (creator) {
                creator->Destroy(subState);
            }
        }
        state->pSubState = nullptr;
    }
    bool waiting;
    if (MountOrDismountHorse(arContext, abAllowMount) || (actor->IsFlying() && actor->GetFlyState() != FLY_STATE_CRUISING)) {
        waiting = true;
    } else {
        waiting = false;
        IMovementSetGoal* setGoal = static_cast<IMovementSetGoal*>(actor->QMovementControllerNPC()->QueryInterface(DAT_146594830));
        if (setGoal) {
            setGoal->SetPath(state->spQueuedSolution, state->spQueuedRequest.get());
        }
        {
            BSTSmartPointer<PathingRequest> oldRequest(static_cast<BSTSmartPointer<PathingRequest>&&>(state->spQueuedRequest));
            state->spQueuedRequest = static_cast<BSTSmartPointer<PathingRequest>&&>(state->spRequest);
            state->spRequest = static_cast<BSTSmartPointer<PathingRequest>&&>(oldRequest);
        }
        BSPointerHandle<TESObjectREFR> target = state->pPackageData->GetCurrentReference();
        NiPointer<TESObjectREFR> targetRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(target, targetRef);
        if (targetRef) {
            state->bPathThroughReference = ShouldPathThroughReference(arContext, *targetRef);
        }
        if (process) {
            process->SetTarget(actor, target);
            PathingRequest* path = state->bPathThroughReference ? state->spRequest.get() : nullptr;
            FUN_1406f0fe0(actor, process, path, actor->GetDistanceSqFromReference(targetRef, false, false, true),
                          state->GetPatrolPointRadius());
        }
        state->pPackageData->iState = 2;
    }
    return !waiting;
}
}   // namespace f4m_1406eedf0
