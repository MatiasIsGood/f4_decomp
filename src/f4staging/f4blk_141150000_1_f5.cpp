// src/f4staging/f4blk_141150000_1_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "AIProcess.h"
#include <float.h>

// @f4 0x1411519f0
namespace f4m_1411519f0 {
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
template <class T, class Handle> static __forceinline bool ResolveHandle(const Handle &handle, NiPointer<T> &out) {
    if (handle.iBits) {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned age = handle.iBits & 0x3e00000;
        HandleEntry &entry = DAT_1438cd030[index];
        out = static_cast<T *>(entry.object);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (out.ptr->m_uiRefCount >> 11) != index) {
            out = 0;
        }
    } else
        out.reset();
    return out.ptr != 0;
}
// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle &handle, NiPointer<Actor> &out) {
    return ResolveHandle(handle, out);
}
// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const ReferenceHandle &handle, NiPointer<TESObjectREFR> &out) {
    return ResolveHandle(handle, out);
}
extern const ActorHandle DAT_1438cce04;

struct ActorSource {
    Actor *direct;
    ActorHandle handle;
    ActorSource(Actor *ptr, ActorHandle h) : direct(ptr) { handle.iBits = (ptr ? DAT_1438cce04 : h).iBits; }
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

struct CombatState;
class CombatController {
public:
    char behaviorState[0x48];
    CombatState *pCombatState;
    char steering[0x18];
    ActorHandle hAttacker, hTarget;
    char actorState[0x108];
    Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
    char state[0x68];
    CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
    void SetFailed(bool);
    void Ascend();
    char stackAndExecutionState[0x158];
    CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
extern float DAT_145ac7a08;
class CombatPath : public NiRefObject {
public:
    virtual void PathOperation02();
    virtual void PathOperation03();
    virtual void PathOperation04();
    virtual void Update();
    unsigned hActor;
    int eState;
    bool failed() const { return eState == 6; }
    bool running() const { return eState >= 1 && eState <= 4; }
};

struct CombatDisableActionController : NiRefObject {};
struct CombatTimer : AITimer {
    bool active() const { return -FLT_MAX < fTargetTime; }
    bool elapsed() const { return DAT_145ac7a08 - fStartTime >= fTargetTime; }
    void Start(float t) {
        fStartTime = DAT_145ac7a08;
        fTargetTime = t;
    }
    void Reset() {
        fStartTime = -FLT_MAX;
        fTargetTime = -FLT_MAX;
    }
};
class CombatAIFormulas {
public:
    static float CalcPerchAttackTime(Actor *apActor);
};
class CombatBehaviorPerchAttack {
protected:
    bool CheckTargetAngle(TESObjectREFR *apPerch, Actor *apTarget) const;

public:
    NiPointer<CombatPath> spPath;
    NiPointer<CombatDisableActionController> spDisableActionController;
    CombatTimer WaitTimer, CheckTargetTimer;
    void Update();
};
// The direct actor calls use the actor as receiver. The shared class lacks these members.
extern bool FUN_140dac6c0(Actor *self);       // HasRequestedFlight
extern bool FUN_140d79d30(Actor *self);       // EnterFurniture
extern bool FUN_140e00e60(Actor *self);       // IsMidAction
extern bool FUN_140d71c70(Actor const *self); // CanFly
extern void FUN_140dac560(Actor *self);       // RequestFlight
extern void FUN_140d79c60(Actor *self);       // ClearFurniture

// The shared process class omits this getter. The caller supplies the result buffer after the receiver.
extern const ReferenceHandle *FUN_140e75370(const AIProcess *, ReferenceHandle *);
// src: PC_PDB_2019 0x1411519f0
void CombatBehaviorPerchAttack::Update() {
    CombatController *state = DAT_146a8c8f0->pController->pCombatController;
    ActorRef spattacker(ActorSource(state->spCachedAttacker, state->hAttacker));
    if (!WaitTimer.active()) {
        if (spPath.ptr) {
            spPath.ptr->Update();
            if (spPath.ptr->failed()) {
                CombatBehaviorThread *thread = DAT_146a8c8f0;
                thread->SetFailed(true);
                thread->Ascend();
            } else if (!spPath.ptr->running())
                spPath = 0;
        } else {
            unsigned flyState = spattacker.actor->nFlyState;
            if (flyState == 5) {
                if (!FUN_140dac6c0(spattacker.actor)) {
                    FUN_140d79d30(spattacker.actor);
                    spDisableActionController = 0;
                    WaitTimer.Start(CombatAIFormulas::CalcPerchAttackTime(spattacker.actor));
                }
            } else if (flyState == 2)
                DAT_146a8c8f0->Ascend();
        }
    }
    if (CheckTargetTimer.active() && CheckTargetTimer.elapsed()) {
        if (spPath.ptr || WaitTimer.active()) {
            state = DAT_146a8c8f0->pController->pCombatController;
            ActorRef sptarget(ActorSource(state->spCachedTarget, state->hTarget));
            ReferenceHandle handle;
            AIProcess *process = spattacker.actor->pCurrentProcess;
            const ReferenceHandle *occupied = FUN_140e75370(process, &handle);
            NiPointer<TESObjectREFR> spperch;
            FUN_14000ac90(*occupied, spperch);
            if (spperch.ptr && !CheckTargetAngle(spperch.ptr, sptarget.actor)) {
                if (WaitTimer.active())
                    WaitTimer.fTargetTime = -1.0f;
                else
                    DAT_146a8c8f0->Ascend();
            }
        }
        CheckTargetTimer.Start(1.0f);
    }
    if (WaitTimer.active() && WaitTimer.elapsed() && !FUN_140e00e60(spattacker.actor) &&
        FUN_140d71c70(spattacker.actor)) {
        spPath = 0;
        FUN_140dac560(spattacker.actor);
        FUN_140d79c60(spattacker.actor);
        WaitTimer.Reset();
        CheckTargetTimer.Reset();
    }
}
}   // namespace f4m_1411519f0
