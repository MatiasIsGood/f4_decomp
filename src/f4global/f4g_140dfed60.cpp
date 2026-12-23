#include "Actor.h"
#include "AIProcess.h"
#include "BSSpinLock.h"

class TESFaction;
class CombatGroup;
class PlayerCamera;
class PlayerCharacter;
class TESPackage;
class CombatManager;
class BGSScene;
class MenuTopicManager;
class BGSDefaultObjectManager;
class BGSAction;
class CombatController;

enum ACTOR_ASSISTANCE : int;
enum ACTOR_CONFIDENCE : int;
enum SIT_SLEEP_STATE : int;
enum ACTOR_ACTION_TYPE : int;

extern bool FUN_140e447f0(AIProcess const *self);
extern float FUN_140d7a5d0(Actor const *self);
extern float FUN_14040f6f0(TESObjectREFR const *self, class TESObjectREFR const *apRef, bool abDisabled,
                           bool abSameSpace, bool abDiffZHeight);
extern float FUN_140d89a10(Actor const *self);
extern bool FUN_14124e7f0(PlayerCamera const *self, unsigned int auiState);
extern void FUN_140ea38b0(PlayerCharacter *self, bool abConsiderResume, bool abSwitchingTo1stP);
extern class TESFaction *FUN_140d7ed10(Actor const *self);
extern bool FUN_14102e560(CombatGroup const *self);
extern bool FUN_140d96510(Actor *self);
extern bool FUN_140d84fe0(Actor *self);
extern bool FUN_1405a5510(TESFaction *self);
extern bool FUN_140d906e0(Actor *self, class Actor *apActor, char acAttacked);
extern bool FUN_140e2a4d0(AIProcess const *self);
extern void FUN_140e2a4f0(AIProcess *self, bool abFlag);
extern void FUN_140d8e290(Actor *self);
extern class Actor *FUN_140eb5ce0(PlayerCharacter *self);
extern void FUN_140d8a3b0(Actor *self, bool abFlag, bool abWorkShopCommandMode);
extern void FUN_140eb5da0(PlayerCharacter *self, class Actor *apActor);
extern ACTOR_ASSISTANCE FUN_140da37c0(Actor *self);
extern ACTOR_CONFIDENCE FUN_140da3820(Actor *self);
extern void FUN_140e3b720(AIProcess *self, class Actor *apActor, class Actor *apTarget);
extern void FUN_140d892e0(Actor *self, bool bNotRunOnceDialogue);
extern class TESPackage *FUN_140e72bb0(AIProcess *self);
extern bool FUN_140dff300(Actor const *self);
extern void FUN_140e72c50(AIProcess *self, class Actor &arActor);
extern void FUN_140e6fbc0(AIProcess *self, class Actor &arActor, SIT_SLEEP_STATE aNewState);
extern bool FUN_141084ca0(CombatManager *self, class Actor *apActor, class CombatGroup *apGroup);
extern bool FUN_141084ba0(CombatManager *self, class Actor *apActor, class Actor *apTarget);
extern void FUN_14058d890(BGSScene *self, class TESObjectREFR const *apRef, ACTOR_ACTION_TYPE aeAction,
                          bool abActionDone);
extern void FUN_140ca3f50(MenuTopicManager *self, class TESObjectREFR *apRef, class BGSScene *apCurrentScene,
                          bool abShutMenu);
extern void FUN_140e45650(AIProcess *self, class Actor *apForActor, bool abHoldDefault);
extern class BGSDefaultObjectManager &FUN_14006b2a0();
extern bool FUN_140e04fb0(Actor *self, class BGSAction *apAction, class TESObjectREFR *apTarget);
extern void FUN_14089de40(CombatController *self, class Actor *apTarget);
extern void FUN_140d8a6d0(Actor *self);

// The caller passes only the template scene and tests the byte result.
extern bool FUN_1402c21f0(const BGSScene *);
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
// The handle getter takes the reference first and returns its output buffer.
extern RefHandle *FUN_140411410(TESObjectREFR *self, RefHandle *out);
class TESPackage {
public:
    char prefix[0x24];
    signed char type;
};
static inline bool GetFlag(unsigned flags, unsigned bit) {
    return ((flags >> bit) & 1) != 0;
}
class CombatController {
public:
    char prefix[0x6c];
    RefHandle hTarget;
};
class TESRace {
public:
    char prefix[0x1d8];
    unsigned flags;
};
class BGSScene {
public:
    char data[0x28];
    unsigned flags;
    char state[0x84];
    BGSScene *pTemplateScene;
    unsigned runtimeFlags;
};
struct ActorMethods {
    void *prefix[0x5c];
    BGSScene *(*GetCurrentScene)(const Actor *);
    void *beforeDead[0xc0 - 0x5d];
    bool (*IsDead)(const Actor *, bool);
    void *beforeGroup[0xf2 - 0xc1];
    CombatGroup *(*GetCombatGroup)(const Actor *);
    void *beforeInCombat[0xfe - 0xf3];
    bool (*IsInCombat)(const Actor *);
};
static inline const ActorMethods *Methods(const Actor *actor) {
    return *reinterpret_cast<const ActorMethods *const *>(actor);
}
class PlayerCharacter : public Actor {};
class BGSDefaultObjectManager {
public:
    char prefix[0x4c8];
    BGSAction *combatAction;
};
extern Actor *DAT_1459d6fd0;
extern PlayerCharacter *DAT_145aa4388;
extern PlayerCamera *DAT_1458ceb28;
extern CombatManager *DAT_1459d9dc8;
extern MenuTopicManager *DAT_1458ceb30;
extern BSSpinLock DAT_145ac7028;
extern __declspec(thread) unsigned DAT_146a8c9c0;

static inline ActorPackage *ActivePackage(AIProcess *p) {
    return p->CurrentPackage.pPackage ? &p->CurrentPackage : 0;
}
static inline bool IsNewTarget(Actor *target, RefHandle current) {
    RefHandle handle;
    return !(*FUN_140411410(target, &handle) == current);
}

struct MemoryContext {
    unsigned saved;
    explicit MemoryContext(unsigned id) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    ~MemoryContext() { DAT_146a8c9c0 = saved; }
};

// Actor::StartCombat receives the actor first. The shared class lacks this member.
// src: PC_PDB_2019 0x140dfed60
bool StartCombat(Actor *actor, Actor *apTarget, Actor *apAlly) {
    MemoryContext context(0x71);
    if (actor == DAT_1459d6fd0 || actor->nLifeState == 6 || actor->nLifeState == 3 || apTarget == actor ||
        Methods(actor)->IsDead(actor, true) || GetFlag(*reinterpret_cast<const unsigned *>(actor->m_uFlags), 11) ||
        FUN_140e447f0(actor->pCurrentProcess) || (apTarget && Methods(apTarget)->IsDead(apTarget, false))) {
        return false;
    }
    if (FUN_140d7a5d0(actor) == 0.0f) {
        float distance = FUN_14040f6f0(actor, apTarget, false, false, true);
        float reach = FUN_140d89a10(actor) * 1.25f;
        if (distance > reach * reach) {
            return false;
        }
    }
    BSAutoLock<BSSpinLock> lock(DAT_145ac7028);
    if (apTarget && apTarget == DAT_1459d6fd0 && FUN_14124e7f0(DAT_1458ceb28, 12))
        FUN_140ea38b0(DAT_145aa4388, false, false);
    bool success = true;
    CombatGroup *group = apAlly ? Methods(apAlly)->GetCombatGroup(apAlly) : 0;
    if (!actor->pCombatController) {
        TESFaction *faction = FUN_140d7ed10(actor);
        if (group)
            FUN_140e2a4f0(actor->pCurrentProcess, FUN_14102e560(group));
        else if (apTarget && !GetFlag(apTarget->uiFlags, 15)) {
            if ((apTarget == DAT_145aa4388 && !FUN_140d96510(actor) && !FUN_140d84fe0(actor) &&
                 (!faction || !FUN_1405a5510(faction)) && FUN_140d906e0(actor, DAT_145aa4388, -1)) ||
                (apTarget != DAT_145aa4388 && apTarget->pCurrentProcess &&
                 !FUN_140e2a4d0(apTarget->pCurrentProcess) && !FUN_140d906e0(apTarget, actor, -1)))
                FUN_140e2a4f0(actor->pCurrentProcess, true);
        }
        // The process checks its package form before the actor tests the package flags.
        ActorPackage *package = ActivePackage(actor->pCurrentProcess);
        if (actor->pCurrentProcess->CurrentPackage.pPackage) {
            if (package && GetFlag(package->iModifiedPackageFlag, 21) &&
                !GetFlag(package->iModifiedPackageFlag, 20))
                FUN_140d8e290(actor);
        }
        if (apTarget && apTarget == DAT_1459d6fd0 && FUN_140eb5ce0(DAT_145aa4388) == actor) {
            FUN_140d8a3b0(actor, false, false);
            FUN_140eb5da0(DAT_145aa4388, 0);
        }
        if (GetFlag(actor->pRace->flags, 1) && !FUN_140da37c0(actor) && !FUN_140da3820(actor) && apTarget)
            FUN_140e3b720(actor->pCurrentProcess, actor, apTarget);
        else {
            FUN_140d892e0(actor, false);
            TESPackage *active = FUN_140e72bb0(actor->pCurrentProcess);
            int type = active ? active->type : -1;
            if (!FUN_140dff300(actor) || (type != 26 && type != 39))
                FUN_140e72c50(actor->pCurrentProcess, *actor);
            if (!FUN_140dff300(actor) && type != 39)
                FUN_140e6fbc0(actor->pCurrentProcess, *actor, SIT_SLEEP_STATE(9));
            if (group)
                success = FUN_141084ca0(DAT_1459d9dc8, actor, group);
            else if (apTarget)
                success = FUN_141084ba0(DAT_1459d9dc8, actor, apTarget);
            if (Methods(actor)->IsInCombat(actor) && !FUN_140dff300(actor)) {
                BGSScene *scene = Methods(actor)->GetCurrentScene(actor);
                if (scene) {
                    FUN_14058d890(scene, actor, ACTOR_ACTION_TYPE(1), false);
                    if ((scene->pTemplateScene ? FUN_1402c21f0(scene->pTemplateScene)
                                               : GetFlag(scene->runtimeFlags, 5)) &&
                        GetFlag(scene->flags, 2))
                        FUN_140ca3f50(DAT_1458ceb30, actor, scene, true);
                }
                FUN_140e45650(actor->pCurrentProcess, actor, false);
                FUN_140e04fb0(actor, FUN_14006b2a0().combatAction, 0);
            }
        }
    } else if (apTarget && IsNewTarget(apTarget, actor->pCombatController->hTarget)) {
        FUN_14089de40(actor->pCombatController, apTarget);
    } else if (group)
        FUN_141084ca0(DAT_1459d9dc8, actor, group);
    if (success)
        FUN_140d8a6d0(actor);
    return success;
}
