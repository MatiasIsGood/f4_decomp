// src/f4staging/f4blk_1410e0000_3_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "AITimer.h"
#include "BSPathingLocation.h"
#include "MemoryManager.h"
#include <float.h>
#include "NiPointer.h"

// @f4 0x1410e30d0
namespace f4m_1410e30d0 {
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
    unsigned state;
    BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
// The handle is read through the first pointer and the owned actor is written through the second.
// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle &handle, NiPointer<Actor> &out) {
    if (handle.iBits) {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned age = handle.iBits & 0x3e00000;
        HandleEntry &entry = DAT_1438cd030[index];
        out = static_cast<Actor *>(entry.object);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (out->m_uiRefCount >> 11) != index) {
            out = 0;
        }
    } else
        out = 0;
    return out != 0;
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
            actor = held;
        } else {
            actor = source.direct;
        }
    }
};

extern float FUN_14047e560(const TESObjectREFR *);
extern float FUN_140d864d0(const Actor *);
extern void FUN_142488da0(BSPathingLocation *);
extern void FUN_1424891c0(BSPathingLocation *);
// The location is constructed before resolving the attacker and destroyed on both exits.
struct EndLocation : BSPathingLocation {
    EndLocation() { FUN_142488da0(this); }
    ~EndLocation() { FUN_1424891c0(this); }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ReferenceHandle;
// The scoring and glance calls pass the address of a separate handle copy.
template <class Handle> struct HandleArgument : Handle {
    template <class H> HandleArgument(const H &h) { this->iBits = h.iBits; }
    HandleArgument(const HandleArgument &h) { this->iBits = h.iBits; }
};

struct CombatThreat {
    char objectData[0x14];
    ReferenceHandle hThreatRef;
    NiPoint3 ThreatLocation, ThreatAngle;
    float fRadius, fDamage;
};
struct CombatBehaviorContextAvoidThreat {
    CombatThreat *spThreat;
};
class CombatController {
  public:
    char behaviorState[0x48];
    void *pCombatState;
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
extern void FUN_1410c7fd0(CombatBehaviorThread *, bool);
extern void FUN_1410c7be0(CombatBehaviorThread *);

struct CombatPath : NiRefObject {
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    bool CanResumePath() const { return eState != 1 && eState != 3 && eState != 7 && eState != 9; }
    virtual void Update();
    virtual void Start();
    virtual void Resume();
    virtual void Slot8();
    virtual bool GetEndLocation(BSPathingLocation &);
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void SetSpeed(int);
    unsigned hActor, eState, eLastState;
};
struct CombatAimController : NiRefObject {
    char aimState[0x40 - 16];
};
struct CommandOptions {
    unsigned value;
    CommandOptions(unsigned v) : value(v) {}
};
extern void *FUN_1400030d0(size_t);
class CombatDisableAimController : public CombatAimController {
  public:
    // The constructor takes an untyped owner, a 32-bit priority and the options by value.
    CombatDisableAimController(void *owner, unsigned priority, CommandOptions options);
    static void *operator new(size_t n) { return FUN_1400030d0(n); }
};
struct CombatObject : NiRefObject {};
struct CombatViewControllerGlance : CombatObject {
    static __forceinline void *Allocate() {
        return MemoryManager::Instance().Allocate(sizeof(CombatViewControllerGlance), 0, false);
    }
    char viewState[64 - sizeof(CombatObject)];
};
// The glance constructor receives storage first and a separate handle copy after the priority.
extern CombatViewControllerGlance *FUN_1409bc4a0(void *, CombatController *, int,
                                                 HandleArgument<ReferenceHandle>, float, float);
// Assignment returns the destination smart pointer by reference.
extern NiPointer<CombatAimController> &FUN_140863df0(NiPointer<CombatAimController> *, CombatAimController *);
extern void FUN_14088e190(CombatAimController *);
extern void FUN_1411d9940(CombatPath *);
extern bool FUN_1411d9090(const CombatPath *);
extern void FUN_1411d9300(CombatPath *);
extern float FUN_140875280(const CombatPath *);
class CombatDialogueManager;
extern CombatDialogueManager *DAT_145a5c978;
extern bool FUN_141022d00(const CombatDialogueManager *, CombatController *, int, int, bool, float);
extern void FUN_14089ed60(CombatController *);
extern float FUN_141b12ec0();
class CombatBehaviorAvoidThreat;
// Both context lookups pass the action itself as the base subobject.
extern CombatBehaviorContextAvoidThreat *FUN_1410ed8d0(const CombatBehaviorAvoidThreat *);
extern void FUN_1408a1020(CombatController *, CombatObject *);
class CombatThreatMap;
extern CombatThreatMap *DAT_1458d3478;
extern float FUN_1410a8db0(const CombatThreatMap *, Actor *, const NiPoint3 &, float, float,
                           const CombatThreat *);
// The first score call passes a stack copy of the actor handle by address.
extern float FUN_1410a8f90(const CombatThreatMap *, HandleArgument<ActorHandle>, const NiPoint3 &, float,
                           float, float, float);
extern float DAT_145ac7a08;
extern const float DAT_142c4b1f4, DAT_142c4b1f0;
extern float DAT_143722ec8, DAT_143722f40, DAT_143722f70, DAT_143723000, DAT_143722fe8, DAT_143722fb8,
    DAT_143723018, DAT_143722f58, DAT_143722f88, DAT_143722fd0;
static inline CombatController *Controller() { return DAT_146a8c8f0->pController->pCombatController; }
struct ThreatCheck {
    const CombatThreatMap *map;
    float Score(Actor *attacker, const HandleArgument<ActorHandle> &attackerHandle) const {
        return FUN_1410a8f90(map, attackerHandle, attacker->data.Location, FUN_140d864d0(attacker),
                             FUN_14047e560(attacker), 0, DAT_143722f40);
    }
};
struct CombatTimer : AITimer {
    bool Elapsed() const { return DAT_145ac7a08 - fStartTime >= fTargetTime; }
    void Start(float t) {
        fStartTime = DAT_145ac7a08;
        fTargetTime = t;
    }
    void Clear() {
        fStartTime = -FLT_MAX;
        fTargetTime = -FLT_MAX;
    }
};
struct CombatBehaviorAvoidThreatBase {
    NiPointer<CombatPath> spPath;
    NiPointer<CombatPath> spInterruptedPath;
};
class CombatBehaviorAvoidThreat : public CombatBehaviorAvoidThreatBase {
  public:
    NiPointer<CombatAimController> spAimController;
    CombatTimer WaitTimer, CheckThreatTimer;
    float fThreatScore;
    void Update();
    static void Finish(bool failed) {
        CombatBehaviorThread *thread = DAT_146a8c8f0;
        FUN_1410c7fd0(thread, failed);
        FUN_1410c7be0(thread);
    }
    bool ShouldRestart(Actor *actor, const NiPoint3 &location) const {
        float factor = DAT_143722ec8;
        return FUN_1410a8db0(DAT_1458d3478, actor, location, 0, DAT_143722f40, 0) >= fThreatScore * factor;
    }
    void ClearAim() {
        if (spAimController)
            spAimController = 0;
    }
};
// src: PC_PDB_2019 0x1410e30d0
void CombatBehaviorAvoidThreat::Update() {
    if (WaitTimer.fTargetTime > DAT_142c4b1f4) {
        if (WaitTimer.Elapsed() || CheckThreatTimer.Elapsed()) {
            CombatController *controller = Controller();
            ActorRef spattacker(ActorSource(controller->spCachedAttacker, controller->hAttacker));
            Actor *attacker = spattacker.actor;

            ThreatCheck check = {DAT_1458d3478};
            float thresholdFactor = DAT_143722ec8;
            HandleArgument<ActorHandle> attackerHandle(Controller()->hAttacker);
            if (check.Score(attacker, attackerHandle) >= thresholdFactor * fThreatScore) {
                FUN_1411d9940(spPath);
                WaitTimer.Clear();
            } else if (WaitTimer.Elapsed()) {
                FUN_1410c7be0(DAT_146a8c8f0);
            }
            CheckThreatTimer.Start(DAT_143722f70);
        }
        return;
    }
    spPath->Update();
    if (spPath->eState == 6) {
        bool failed = FUN_1411d9090(spPath);
        Finish(failed);
    } else if (spPath->eLastState == 7 && spPath->CanResumePath()) {
        FUN_141022d00(DAT_145a5c978, Controller(), 3, 31, false, DAT_142c4b1f0);
        FUN_14089ed60(Controller());
        CombatController *controller = Controller();
        ActorRef spattacker(ActorSource(controller->spCachedAttacker, controller->hAttacker));
        Actor *attacker = spattacker.actor;

        float chance = DAT_143723000;
        if (FUN_141b12ec0() <= chance) {
            CombatThreat *threat = FUN_1410ed8d0(this)->spThreat;
            float damageFactor = DAT_143722fe8;
            float damage = threat->fDamage;
            if (damage > FUN_14047e560(attacker) * damageFactor) {
                float minDistance = DAT_143722fb8;
                if (FUN_140875280(spPath) > minDistance) {
                    FUN_140863df0(&spAimController,
                                  new CombatDisableAimController(Controller(), 6, 0x80000000u));
                    FUN_14088e190(spAimController);
                    spPath->SetSpeed(7);
                }
            }
        }
        CombatBehaviorContextAvoidThreat *context = FUN_1410ed8d0(this);
        void *memory = CombatViewControllerGlance::Allocate();
        FUN_1408a1020(Controller(),
                      memory
                          ? FUN_1409bc4a0(memory, Controller(), 4,
                                          context->spThreat
                                              ? HandleArgument<ReferenceHandle>(context->spThreat->hThreatRef)
                                              : HandleArgument<ReferenceHandle>(DAT_1438cce04),
                                          0, DAT_143723018)
                          : 0);
        spPath->Resume();
        CheckThreatTimer.Start(DAT_143722f58);
    } else if (spPath->eState == 5) {
        ClearAim();
        WaitTimer.Start(DAT_143722f88);
    } else if (spPath->eState == 2 && CheckThreatTimer.Elapsed()) {
        EndLocation endLocation;
        CombatController *controller = Controller();
        ActorRef spattacker(ActorSource(controller->spCachedAttacker, controller->hAttacker));
        Actor *attacker = spattacker.actor;

        if (!spAimController &&
            FUN_1410a8db0(DAT_1458d3478, attacker, attacker->data.Location, 0, DAT_143722f40, 0) <= 0) {
            FUN_1411d9300(spPath);
        } else {
            if (spPath->GetEndLocation(endLocation) && ShouldRestart(attacker, endLocation.Location)) {
                FUN_1411d9940(spPath);
            } else if (spAimController) {
                float minDistance = DAT_143722fd0;
                if (FUN_140875280(spPath) < minDistance)
                    ClearAim();
            }
        }
        CheckThreatTimer.Start(DAT_143722f70);
    }
}
}   // namespace f4m_1410e30d0
