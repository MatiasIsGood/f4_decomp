#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "Actor.h"
#include "NiPointer.h"
#include "AITimer.h"

class CombatSuppressiveFireRequest;
class CombatCoverSearchResult;
class CombatPtr;
class CombatController;
class CombatRange { public: float fMin, fMax; };

class CombatCoverLocation {
public:
    char coverGeometry[0xac];
    unsigned Flags;
    bool Test(unsigned bit) const { return ((Flags >> bit) & 1) != 0; }
};

class CombatSuppressiveFireBehavior : public NiRefObject {
public:
    NiPoint3 TargetLocation;
    bool CheckReady() const;
};

class CombatAimController : public NiRefObject {
public:
    char aimState[0x24];
    unsigned Flags;
    char aimParameters[8];
};
// The constructor takes allocated storage and returns the initialized controller.
extern CombatAimController* FUN_140fef1b0(CombatAimController*, CombatController*, unsigned, const NiPoint3&);
extern void* FUN_1400030d0(size_t);
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > ActorHandle;
struct HandleEntry {
    unsigned iHandleEntryBits;
    BSHandleRefObject* pObject;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x140023740
bool FUN_140023740(ActorHandle& aHandle, NiPointer<Actor>& spSmartPointerOut) {
    const unsigned iBits = aHandle.iBits;
    if (iBits) {
        const unsigned iIndex = iBits & 0x1fffff;
        const unsigned iAge = iBits & 0x3e00000;
        HandleEntry& entry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<Actor*>(entry.pObject);
        if (!(entry.iHandleEntryBits & 0x4000000) ||
            (entry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

class ResolvedActor {
public:
    NiPointer<Actor> owner;
    Actor* actor;
    explicit ResolvedActor(ActorHandle handle) {
        FUN_140023740(handle, owner);
        actor = owner;
    }
};

class CombatPath : public NiRefObject {
public:
    virtual unsigned GetObjectType() const;
    virtual void SaveGame(class BGSSaveGameBuffer*) const;
    virtual void LoadGame(class BGSLoadGameBuffer*);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void PathSlot8();
    virtual bool GetPathDestination(class BSPathingLocation&) const;
    virtual bool GetPathDistance(float&) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float, NiPoint3&) const;
    virtual void PathSlot13();
    virtual void PathSlot14();
    virtual void SetAccelerationDecelerationMult(float,float);
    virtual void PathSlot16();
    virtual class BSPathingRequest* GetPathingRequest() const;
    virtual BSPathingRequest* GetRequest() const;
    virtual void PathSlot19();
    virtual void PathSlot20();
    virtual void PathSlot21();
    virtual void UpdateActivePath();
    enum STATE { ActiveFirst = 1, ActiveLast = 4, Arrived, Failed, Queued = 8 };
    ActorHandle hActor;
    STATE eState, eLastState;
    int eSpeed;
    AITimer RetryTimer, WaitTimer;
    void* spPathController;
    unsigned Flags;
    STATE GetState() const { return eState; }
    bool IsActive() const { return eState >= ActiveFirst && eState <= ActiveLast; }
    void SetState(STATE);
    void UpdatePathControllers();
};
extern float DAT_145ac7a08;
static inline void StartTimer(AITimer& timer, float duration) {
    timer.fStartTime = DAT_145ac7a08;
    timer.fTargetTime = duration;
}

class CombatCoveredPath : public CombatPath {
public:
    unsigned eInternalState;
    NiPointer<CombatPath> spCoveredPath;
    NiPointer<CombatCoverLocation> spCoverLocation;
    CombatCoverSearchResult* spCoverSearchResult;
    NiPointer<CombatAimController> spAimController;
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;
    AITimer CoverTimer;
    void ProcessEvent(CombatSuppressiveFireRequest&);
protected:
    bool RequestSuppressiveFire(NiPointer<CombatSuppressiveFireBehavior>&) const;
    bool ShouldPeek(Actor*) const;
    NiPoint3 CalculateAimLocation(const NiPoint3&) const;
    void BeginPath();
    void Repath();
    void UpdateCoveredPath();
};

class CombatPtr {
public:
    CombatCoveredPath* pObject;
    unsigned uiID;
};
// The delegate passes its embedded pointer as the constructor destination.
extern CombatPtr* FUN_1409b3be0(CombatPtr*, CombatCoveredPath*);
class CombatDelegateBase {
public:
    CombatPtr Ptr;
    void (*pFunction)(const CombatPtr&, CombatSuppressiveFireRequest&);
};
namespace CombatDelegateUtilities {
template<class T, class R, class A> class CombatDelegateFactory1 {
public:
    template<R (T::*Fn)(A)> static R EvaluateFunction(const CombatPtr&, A);
};
}
// Registration uses the controller directly as its event source.
extern void FUN_14087a350(CombatController*, unsigned, const CombatDelegateBase&);
extern bool FUN_141011200(const Actor*, const CombatCoverLocation*, const CombatRange&);
extern unsigned DAT_145a5c970;
extern const float DAT_143721848, DAT_143721830, DAT_143721890, DAT_1437218a8, DAT_142c48d68;

// The height query returns a float through movement slot 16 after both bases.
struct ActorMovementView {
    TESObjectREFR reference;
    MagicTarget magic;
    struct MovementMethods {
        void* beforeEyeHeight[16];
        float (*GetEyeHeight)(const IMovementState*);
    };
    const MovementMethods* methods;
    float GetEyeHeight() const {
        return methods->GetEyeHeight(reinterpret_cast<const IMovementState*>(&methods));
    }
};

static inline CombatController* GetCombatController(const Actor* actor) {
    return actor->pCombatController;
}

// src: SYMBOL_MAP 0x1408ac010
void CombatCoveredPath::UpdateCoveredPath() {
    spCoveredPath->Update();
    if (spCoveredPath->GetState() == Queued && eState != Queued) {
        if (!RequestSuppressiveFire(spSuppressiveFireBehavior) || spSuppressiveFireBehavior->CheckReady())
            BeginPath();
    } else if (spCoveredPath->GetState() == Failed) {
        if (!RequestSuppressiveFire(spSuppressiveFireBehavior) || spSuppressiveFireBehavior->CheckReady()) {
            spCoveredPath = 0;
            BeginPath();
        }
    } else if (spCoveredPath->GetState() == Arrived) {
        ResolvedActor resolved(hActor);
        Actor* actor = resolved.actor;
        float delay;
        if (ShouldPeek(actor)) {
            NiPoint3 aim = spSuppressiveFireBehavior
                ? spSuppressiveFireBehavior->TargetLocation
                : CalculateAimLocation(actor->data.Location);
            CombatAimController* controller;
            void* storage = FUN_1400030d0(sizeof(CombatAimController));
            if (storage) {
                controller = FUN_140fef1b0(static_cast<CombatAimController*>(storage),
                    GetCombatController(resolved.owner), 2,
                    NiPoint3(aim.x, aim.y, aim.z + reinterpret_cast<const ActorMovementView*>(actor)->GetEyeHeight()));
            } else {
                controller = 0;
            }
            spAimController = controller;
            spAimController->Flags |= 0x4000;
            delay = spCoverLocation->Test(10) ? 0.0f : DAT_143721848;
        } else {
            delay = DAT_143721830;
        }
        StartTimer(CoverTimer, delay);
        Flags |= 0x2000;
        spCoveredPath = 0;
        spSuppressiveFireBehavior = 0;
        SetState(eState);
        eInternalState = 0;
        if (GetCombatController(resolved.owner)) {
            CombatDelegateBase delegate;
            FUN_1409b3be0(&delegate.Ptr, this);
            typedef CombatDelegateUtilities::CombatDelegateFactory1<CombatCoveredPath, void,
                CombatSuppressiveFireRequest&> Factory;
            delegate.pFunction = &Factory::EvaluateFunction<&CombatCoveredPath::ProcessEvent>;
            FUN_14087a350(GetCombatController(resolved.owner), DAT_145a5c970, delegate);
        }
    } else if (spCoveredPath->IsActive() && DAT_145ac7a08 - CoverTimer.fStartTime >= CoverTimer.fTargetTime) {
        StartTimer(CoverTimer, DAT_143721890);
        ResolvedActor resolved(hActor);
        Actor* actor = resolved.actor;
        if (actor && spCoverLocation) {
            CombatRange range = { DAT_1437218a8, DAT_142c48d68 };
            if (!FUN_141011200(actor, spCoverLocation, range)) {
                spCoveredPath = 0;
                Repath();
            }
        }
    }
    if (IsActive()) {
        if (eInternalState == 2) UpdateActivePath();
        UpdatePathControllers();
    }
}
