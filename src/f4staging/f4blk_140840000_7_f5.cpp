// src/f4staging/f4blk_140840000_7_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "AITimeStamp.h"
#include "BSReadWriteLock.h"

// @f4 0x1408479b0
namespace f4m_1408479b0 {
template <class T> class NiPointer {
public:
    T *ptr;
    NiPointer() : ptr(0) {}
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }
    void reset() {
        if (ptr) {
            NiPointer previous;
            previous.ptr = ptr;
            ptr = 0;
        }
    }
    NiPointer &operator=(T *p) {
        if (ptr != p) {
            T *old = ptr;
            if (p)
                p->IncRefCount();
            ptr = p;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
    unsigned state;
    BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ReferenceHandle;
template <class T, class Handle>
static __forceinline bool ResolveHandle(const Handle &handle, NiPointer<T> &out, ReferenceHandle *mutableHandle) {
    if (handle.iBits) {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned age = handle.iBits & 0x3e00000;
        HandleEntry &entry = DAT_1438cd030[index];
        out = static_cast<T *>(entry.object);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (out.ptr->m_uiRefCount >> 11) != index) {
            if (mutableHandle)
                mutableHandle->iBits = 0;
            out = 0;
        }
    } else
        out.reset();
    return out.ptr != 0;
}
// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle &handle, NiPointer<Actor> &out) {
    return ResolveHandle(handle, out, 0);
}
// @f4-second-body 0x14000ab60
bool FUN_14000ab60(ReferenceHandle &handle, NiPointer<TESObjectREFR> &out) {
    return ResolveHandle(handle, out, &handle);
}
extern const ActorHandle DAT_1438cce04;

struct ActorSource {
    Actor *direct;
    ActorHandle handle;
    ActorSource(Actor *ptr, const ActorHandle &h) : direct(ptr) { handle.iBits = (ptr ? DAT_1438cce04 : h).iBits; }
};
struct ActorRef {
    NiPointer<Actor> held;
    Actor *actor;
    explicit ActorRef(const ActorSource &source) {
        if (source.handle.iBits) {
            FUN_140023870(source.handle, held);
            actor = held.ptr;
        } else {
            actor = source.direct;
        }
    }
};

class BGSWorldLocation {
public:
    NiPoint3 Point;
    TESForm *pSpace;
};
// GetWorldLocation returns a class through the buffer following the receiver.
extern BGSWorldLocation *FUN_14040bcb0(const TESObjectREFR *, BGSWorldLocation *);
class BGSKeyword;
struct CombatGroup {
    char state[0x18];
    unsigned targetCount;
};
// The shared primary table stops before slot 242. This call takes the actor and returns its group.
struct ActorVirtuals {
    void (*otherMethods[242])();
    CombatGroup *(*GetCombatGroup)(Actor *);
};
static inline CombatGroup *GetCombatGroup(Actor *actor) {
    return (*reinterpret_cast<ActorVirtuals **>(actor))->GetCombatGroup(actor);
}
// Slot one on the keyword base tests the supplied keyword and optional context.
struct KeywordVirtuals {
    void (*destructor)();
    bool (*HasKeyword)(const IKeywordFormBase *, const BGSKeyword *, void *);
};
static inline bool Matches(const IKeywordFormBase *base, const BGSKeyword *keyword) {
    return (*reinterpret_cast<const KeywordVirtuals *const *>(base))->HasKeyword(base, keyword, 0);
}
static inline bool HasFlag(const TESForm *form, unsigned bit) {
    return ((form->iFormFlags >> bit) & 1) != 0;
}
class CombatState {
public:
    char state[0x22];
    bool bTargetKnown;
    float GetUnreachableTargetDistance(Actor *apTarget) const;
};
class CombatController {
public:
    char behaviorState[0x48];
    CombatState *pCombatState;
    CombatState *GetState() { return pCombatState; }
    char steering[0x18];
    ActorHandle hAttacker, hTarget;
    char actorState[0x108];
    Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
    char state[0x68];
    CombatController *pCombatController;
};
struct CombatBehaviorThread {
    char stackAndExecutionState[0x158];
    CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
static inline CombatController *GetController() {
    return DAT_146a8c8f0->pController->pCombatController;
}
struct ReadGuard {
    BSReadWriteLock *lock;
    ReadGuard(BSReadWriteLock &l) : lock(&l) { lock->LockForRead(); }
    ~ReadGuard() {
        if (lock)
            lock->UnlockRead();
    }
};
struct LockedReferences {
    BSReadWriteLock lock;
    void *owner;
    void *collection;
};
struct LoadedReferences {
    char state[0x1f8];
    LockedReferences references;
};
extern LoadedReferences *DAT_1459d64c8;
extern BGSKeyword *DAT_1459dc098;
extern float DAT_14371ffe8, DAT_145ac7a08, DAT_14371feb0, DAT_14371fe80, DAT_14371fe98;
// The two direct actor calls take the receiver first. The shared class omits these methods.
extern unsigned char FUN_140df76c0(const Actor *self);     // GetMobilityCrippled
extern float FUN_140d7a290(const Actor *self);             // GetHealthPercentage
extern bool FUN_14000aef0(const ReferenceHandle &aHandle); // IsValid
class CombatAnimation {
public:
    enum ANIM { FlipThrow = 27 };
    static bool CanExecute(Actor *apActor, ANIM aeAnim);
};
class CombatAIFormulas {
public:
    static unsigned CalcThrowMaxTargets(Actor *apActor);
};
class CombatUtilities {
public:
    static float CalculateDistanceSquared(const TESObjectREFR *apRef1, const TESObjectREFR *apRef2);
};
static inline bool HasEnoughHealth(const Actor *actor, float minimum) {
    return FUN_140d7a290(actor) > minimum;
}
static inline bool IsWithinRadius(const TESObjectREFR *reference, const Actor *actor, float radius) {
    float distance = CombatUtilities::CalculateDistanceSquared(reference, actor);
    return !(distance > radius * radius);
}
class CombatBehaviorContextChargingMovement;
struct NearbyObjectSearch {
    BGSKeyword *&throwable;
    CombatBehaviorContextChargingMovement *context;
    const float &radius;
    const bool &targetMustBeOnOtherSide;
    const BGSWorldLocation &attacker;
    const BGSWorldLocation &target;
    float &closestDistSqr;
    bool &result;
};
// The visitor receives the collection and a block of eight captures.
extern void FUN_1408593d0(void *, const NearbyObjectSearch &);
class CombatBehaviorContextChargingMovement {
public:
    char movementState[0x30];
    AITimeStamp AllowFlipDynamicObject, AllowRecheckNearDynamicObject;
    AITimeStamp AllowAOEAttack, AllowSideswipe, AllowChargeRoar, AllowDisengage;
    ReferenceHandle hDynamicObjectThatTargetIsNear;
    float fTimeInCloseProximityToTarget, fTimeNearTargetWithoutHitting;
    bool bKeepTryingToFlipThrow;
    bool CheckShouldFlipThrow(bool);
};
// src: PC_PDB_2019 0x1408479b0
bool CombatBehaviorContextChargingMovement::CheckShouldFlipThrow(bool abVeryNear) {
    bool bresult = false;
    CombatController *controller = GetController();
    ActorRef spattacker(ActorSource(controller->spCachedAttacker, ActorHandle(controller->hAttacker)));
    Actor *attacker = spattacker.actor;
    if (attacker && GetController()->pCombatState->bTargetKnown && !FUN_140df76c0(attacker) &&
        CombatAnimation::CanExecute(attacker, CombatAnimation::FlipThrow)) {
        CombatGroup *group = GetCombatGroup(attacker);
        const unsigned count = group ? group->targetCount : 0;
        if (!group || count <= CombatAIFormulas::CalcThrowMaxTargets(attacker)) {
            if (abVeryNear || HasEnoughHealth(attacker, DAT_14371ffe8)) {
                bresult = bKeepTryingToFlipThrow && FUN_14000aef0(hDynamicObjectThatTargetIsNear);
                controller = GetController();
                ActorRef sptarget(ActorSource(controller->spCachedTarget, ActorHandle(controller->hTarget)));
                Actor *target = sptarget.actor;
                if (!(AllowFlipDynamicObject.fTimeStamp - DAT_145ac7a08 > 0) && target) {
                    if (!(AllowRecheckNearDynamicObject.fTimeStamp - DAT_145ac7a08 > 0)) {
                        AllowRecheckNearDynamicObject.fTimeStamp = DAT_14371feb0 + DAT_145ac7a08;
                        float fradiusBase = DAT_14371fe80;
                        float radius = abVeryNear ? DAT_14371fe98 : fradiusBase;
                        float fclosestDistSqr = fradiusBase * fradiusBase;
                        BGSWorldLocation worldLocTarget;
                        FUN_14040bcb0(target, &worldLocTarget);
                        BGSWorldLocation worldLocAttacker;
                        FUN_14040bcb0(attacker, &worldLocAttacker);
                        bool btargetMustBeOnOtherSide =
                            GetController()->GetState()->GetUnreachableTargetDistance(target) <= 0;
                        BGSKeyword *pthrowable = DAT_1459dc098;
                        NearbyObjectSearch search = {
                            pthrowable,       this,           radius,          btargetMustBeOnOtherSide,
                            worldLocAttacker, worldLocTarget, fclosestDistSqr, bresult};
                        LockedReferences *refs = &DAT_1459d64c8->references;
                        ReadGuard guard(refs->lock);
                        FUN_1408593d0(&refs->collection, search);
                    } else {
                        ReferenceHandle &objectHandle = hDynamicObjectThatTargetIsNear;
                        NiPointer<TESObjectREFR> spref;
                        FUN_14000ab60(objectHandle, spref);
                        TESObjectREFR *reference = spref.ptr;
                        if (reference) {
                            if (!HasFlag(reference, 11) && !HasFlag(reference, 5) &&
                                IsWithinRadius(reference, attacker, DAT_14371fe80) &&
                                Matches(reference, DAT_1459dc098))
                                bresult = true;
                            else {
                                objectHandle.iBits = DAT_1438cce04.iBits;
                                bKeepTryingToFlipThrow = false;
                            }
                        }
                    }
                }
            }
        }
    }
    return bresult;
}
}   // namespace f4m_1408479b0
