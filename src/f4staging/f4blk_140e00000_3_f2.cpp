// src/f4staging/f4blk_140e00000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140e03700
namespace f4m_140e03700 {
// Actor::DoMeleeAttack  src: PDB 1.10.155
// Spends the attack's action points, picks the melee target (the VATS target, the melee target search or the
// object hit), runs the sweep attack perk entry point, applies the hit or the miss and fires the weapon event.

struct Actor;
struct TESObjectREFR;
struct TESForm;
struct TESNPC;
struct TESObjectWEAP;
struct ActorValueInfo;
struct AIProcess;
struct CombatController;
struct MagicItem;
struct ProcessLists;

// The reference count block of a reference (TESObjectREFR + 0x20).  src: PDB 1.10.155 (BSHandleRefObject)
struct BSHandleRefObject;
struct BSHandleRefObjectVtbl {
    void (*Destroy)(BSHandleRefObject* self);
    void (*DeleteThis)(BSHandleRefObject* self);
};
struct BSHandleRefObject {
    const BSHandleRefObjectVtbl* vtable;
    long refCount;

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            vtable->DeleteThis(this);
    }
};

// The reference's virtual function table, as far as this function uses it.  src: PDB 1.10.155
struct ReferenceVtbl {
    void* earlierSlots[270];
    void (*StartPowerAttackCoolDown)(Actor* self);
};

struct TESObjectREFR {
    const ReferenceVtbl* vtable;     // 0x00
    char pad08[0x12];
    unsigned char formType;          // 0x1a
    char pad1b[0x05];
    BSHandleRefObject handleRefObject; // 0x20
};

struct ActorValueOwner;
struct ActorValueOwnerVtbl {
    void* slot0;
    float (*GetActorValue)(ActorValueOwner* self, ActorValueInfo* info);
    void* slots2to5[4];
    void (*ModActorValue)(ActorValueOwner* self, int modifier, ActorValueInfo* info, float delta);
};
struct ActorValueOwner {
    const ActorValueOwnerVtbl* vtable;
};

struct MagicTarget;
struct MagicTargetVtbl {
    void* slots0to3[4];
    bool (*IsInvulnerable)(MagicTarget* self);
};
struct MagicTarget {
    const MagicTargetVtbl* vtable;
};

struct Actor : TESObjectREFR {
    char pad30[0x28];
    ActorValueOwner actorValueOwner;      // 0x58  src: PDB 1.10.155
    char pad60[0xb0];
    MagicTarget magicTarget;              // 0x110 src: PDB 1.10.155
    char pad118[0x1e8];
    AIProcess* currentProcess;            // 0x300 src: PDB 1.10.155
    char pad308[0x20];
    CombatController* combatController;   // 0x328 src: PDB 1.10.155
    char pad330[0x50];
    unsigned int combatTargetHandle;      // 0x380 src: reasoned
};

struct BGSEquipIndex {
    unsigned int index;
};

struct BGSAttackData {
    char pad00[0x20];
    MagicItem* attackSpell;   // 0x20 src: PDB 1.10.155
    unsigned int flags;       // 0x28

    bool IsPowerAttack() const  // src: reasoned
    {
        return ((flags >> 2) & 1) != 0;
    }
};

struct TBO_InstanceData;
struct TBO_InstanceDataVtbl {
    void (*Destroy)(TBO_InstanceData* self, unsigned int deleteFlags);
};
struct TBO_InstanceData {
    const TBO_InstanceDataVtbl* vtable;
    long refCount;
};

// A weapon and its instance data.  src: PDB 1.10.155 (BGSObjectInstanceT<TESObjectWEAP>)
struct WeaponInstance {
    TESObjectWEAP* object;
    TBO_InstanceData* instanceData;

    void Release()
    {
        TBO_InstanceData* data = instanceData;
        if (data != nullptr && _InterlockedDecrement(&data->refCount) == 0)
            data->vtable->Destroy(data, 1);
    }
};

struct VATSCommand {
    char pad00[0x08];
    unsigned int targetHandle;  // 0x08
};

struct VATS {
    char pad00[0x40];
    int mode;                   // 0x40
    char pad44[0x54];
    Actor* attacker;            // 0x98
};

// A counted reference to a reference, released by hand.  src: PDB 1.10.155 (NiPointer<TESObjectREFR>)
struct ReferencePointer {
    TESObjectREFR* m_pObject;

    void Release()
    {
        if (m_pObject != nullptr) {
            BSHandleRefObject* refObject = &m_pObject->handleRefObject;
            refObject->DecRefCount();
        }
    }
};

struct BGSDefaultObjectManager {
    char pad00[0x20];
    TESForm* objects[64];
};

// Visits every high process actor that the sweep attack reaches.  src: PDB 1.10.155
struct SweepAttackFunctor {
    Actor* attacker;
    Actor* primaryTarget;
    BGSAttackData* attackData;
    BGSEquipIndex equipIndex;
    float reach;
};

class BSScrapArrayAllocator {
public:
    void* scrapHeap;
    void* data;
    unsigned int capacity;
};

// The projectiles the attack fired.  src: PDB 1.10.155 (BSScrapArray<NiPointer<Projectile> >)
struct ProjectileArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct WeaponFiredEvent {
    char data[0x18];
};

BGSAttackData** FUN_140e47320(AIProcess* process);
void FUN_140e0c880(Actor* actor, WeaponInstance* out, BGSEquipIndex equipIndex);
ActorValueInfo* FUN_140df7770(Actor* actor);
float FUN_140660370(ActorValueOwner* owner, BGSAttackData* attackData, WeaponInstance* weapon);
float FUN_140df66c0(Actor* actor, ActorValueInfo* info);
void FUN_140e47140(AIProcess* process, ActorValueInfo* info, float delay);
BGSDefaultObjectManager* FUN_14006b2a0();
void FUN_140e04fb0(Actor* actor, TESForm* action, TESObjectREFR* target);
void FUN_140ae21d0(ActorValueInfo* info);
bool FUN_1409cc980(Actor* actor);
void FUN_1409cb800(float drain);
int FUN_14034cdd0(TESObjectWEAP* weapon, TBO_InstanceData* instanceData);
TESNPC* FUN_140da4320(Actor* actor);
int FUN_1405ba140(TESNPC* npc);
void FUN_140da6df0(Actor* actor, int soundLevel);
bool FUN_140fe2290(VATS* vats, VATSCommand** command);
void FUN_14000ab60(unsigned int* handle, TESObjectREFR** out);
void FUN_1402bfcd0(VATSCommand* command);
Actor* FUN_140e014e0(Actor* actor, WeaponInstance* weapon);
bool FUN_140d73f50(Actor* actor);
Actor* FUN_140e060a0(Actor* actor, BGSEquipIndex equipIndex);
unsigned int* FUN_140411410(TESObjectREFR* ref, unsigned int* out);
void FUN_140560d00(int entryPoint, Actor* actor, WeaponInstance* weapon, float* value);
float FUN_140dfcc00(Actor* actor, WeaponInstance* weapon);
void FUN_140e0c680(ProcessLists* lists, SweepAttackFunctor* functor);
void FUN_140e05a30(Actor* actor, Actor* target, BGSEquipIndex equipIndex, void* hitData);
void FUN_140e155b0(Actor* actor, int archetype);
void FUN_140e03ec0(Actor* actor, MagicItem* spell, TESObjectREFR* target);
void FUN_14089dcd0(CombatController* controller, Actor* target);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor, unsigned int count, unsigned int itemSize);
struct ReferencePointer;
void FUN_14034e010(WeaponFiredEvent* event, WeaponInstance* weapon, ReferencePointer* firingActor, ProjectileArray* projectiles);
void FUN_14034a9b0(WeaponFiredEvent* event);
void FUN_14034e040(WeaponFiredEvent* event);
void FUN_141b114b0(BSScrapArrayAllocator* allocator);
void FUN_141b10fc0(BSTArrayBase* base);

extern float DAT_14372c618;          // fPowerArmorPowerDrainPerMeleeAttack  src: PDB 1.10.155
extern Actor* DAT_1459d6fd0;         // the player  src: PDB 1.10.155
extern VATS* DAT_1458e2a30;          // src: PDB 1.10.155
extern ProcessLists* DAT_1458cee98;  // src: PDB 1.10.155
extern TESForm* DAT_1459dbf80;       // ActionAttackMissed  src: PDB 1.10.155

template <>
struct BSTArrayAllocatorFunctor<BSScrapArrayAllocator> : BSTArrayBase::IAllocatorFunctor {
    BSTArrayAllocatorFunctor(BSScrapArrayAllocator* allocator) : allocator(allocator) {}
    bool Allocate(unsigned int count, unsigned int itemSize);
    bool Reallocate(unsigned int minCount, unsigned int frontCount, unsigned int shiftCount, unsigned int backCount, unsigned int itemSize);
    void Deallocate();

    BSScrapArrayAllocator* allocator;
};

void FUN_140e03700(Actor* actor, BGSEquipIndex equipIndex, bool inCombatAttack)
{
    if (actor->currentProcess == nullptr)
        return;

    BGSAttackData** attackData = FUN_140e47320(actor->currentProcess);
    WeaponInstance weapon;
    FUN_140e0c880(actor, &weapon, equipIndex);

    if (*attackData != nullptr && !actor->magicTarget.vtable->IsInvulnerable(&actor->magicTarget)) {
        if ((*attackData)->IsPowerAttack())
            actor->vtable->StartPowerAttackCoolDown(actor);
        ActorValueInfo* costValue = FUN_140df7770(actor);
        float drain = FUN_140660370(&actor->actorValueOwner, *attackData, &weapon);
        if (drain > 0.0f) {
            float before = actor->actorValueOwner.vtable->GetActorValue(&actor->actorValueOwner, costValue);
            actor->actorValueOwner.vtable->ModActorValue(&actor->actorValueOwner, 2, costValue, -drain);
            if (!(actor->actorValueOwner.vtable->GetActorValue(&actor->actorValueOwner, costValue) > 0.0f) && actor->currentProcess != nullptr) {
                float rate = FUN_140df66c0(actor, costValue);
                FUN_140e47140(actor->currentProcess, costValue, (drain - before) / rate);
                FUN_140e04fb0(actor, FUN_14006b2a0()->objects[39], nullptr);
                FUN_140e04fb0(actor, FUN_14006b2a0()->objects[35], nullptr);
                FUN_140e04fb0(actor, FUN_14006b2a0()->objects[42], nullptr);
                if (actor == DAT_1459d6fd0)
                    FUN_140ae21d0(costValue);
            }
        } else if (actor == DAT_1459d6fd0 && FUN_1409cc980(actor)) {
            FUN_1409cb800(DAT_14372c618);
        }
    }

    int soundLevel;
    if (weapon.object != nullptr)
        soundLevel = FUN_14034cdd0(weapon.object, weapon.instanceData);
    else
        soundLevel = FUN_1405ba140(FUN_140da4320(actor));
    FUN_140da6df0(actor, soundLevel);

    if (inCombatAttack) {
        Actor* target = nullptr;
        if (DAT_1458e2a30->mode != 0 && DAT_1458e2a30->attacker != nullptr && actor == DAT_1458e2a30->attacker) {
            VATSCommand* command = nullptr;
            if (FUN_140fe2290(DAT_1458e2a30, &command)) {
                TESObjectREFR* targetRef = nullptr;
                FUN_14000ab60(&command->targetHandle, &targetRef);
                if (targetRef != nullptr) {
                    BSHandleRefObject* targetRefCount = &targetRef->handleRefObject;
                    if (targetRef->formType == 0x41)
                        target = static_cast<Actor*>(targetRef);
                    targetRefCount->DecRefCount();
                }
            }
            FUN_1402bfcd0(command);
        }
        if (target == nullptr && DAT_1458e2a30->mode == 0)
            target = FUN_140e014e0(actor, &weapon);
        if (target == nullptr || FUN_140d73f50(target)) {
            target = FUN_140e060a0(actor, equipIndex);
            if (actor != DAT_1459d6fd0 && target != nullptr) {
                unsigned int combatTarget = actor->combatTargetHandle;
                unsigned int targetHandle;
                if (*FUN_140411410(target, &targetHandle) != combatTarget)
                    target = nullptr;
            }
        }
        if (target != nullptr && (FUN_140d73f50(target) || target == actor))
            target = nullptr;

        float sweep = 0.0f;
        FUN_140560d00(50, actor, &weapon, &sweep);
        if (sweep != 0.0f) {
            SweepAttackFunctor visitor;
            visitor.attackData = *attackData;
            visitor.equipIndex = equipIndex;
            visitor.attacker = actor;
            visitor.primaryTarget = target;
            {
                WeaponInstance currentWeapon;
                FUN_140e0c880(actor, &currentWeapon, equipIndex);
                visitor.reach = FUN_140dfcc00(actor, &currentWeapon);
                currentWeapon.Release();
            }
            FUN_140e0c680(DAT_1458cee98, &visitor);
        }

        if (target != nullptr) {
            FUN_140e05a30(actor, target, equipIndex, nullptr);
            FUN_140e155b0(actor, -1);
        } else {
            FUN_140e04fb0(actor, DAT_1459dbf80, nullptr);
            if (*attackData != nullptr && (*attackData)->attackSpell != nullptr)
                FUN_140e03ec0(actor, (*attackData)->attackSpell, nullptr);
        }
        if (actor->combatController != nullptr)
            FUN_14089dcd0(actor->combatController, target);

        ProjectileArray projectiles;
        projectiles.allocator.scrapHeap = nullptr;
        projectiles.allocator.data = nullptr;
        projectiles.allocator.capacity = 0;
        FUN_141b10d00(&projectiles.base);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&projectiles.allocator);
        FUN_141b10d50(&projectiles.base, &functor, 0, 8);

        WeaponFiredEvent firedEvent;
        ReferencePointer firingActor;
        firingActor.m_pObject = actor;
        _InterlockedIncrement(&actor->handleRefObject.refCount);
        FUN_14034e010(&firedEvent, &weapon, &firingActor, &projectiles);
        firingActor.Release();
        FUN_14034a9b0(&firedEvent);
        FUN_14034e040(&firedEvent);

        if (projectiles.allocator.data != nullptr) {
            TESObjectREFR** fired = static_cast<TESObjectREFR**>(projectiles.allocator.data);
            unsigned int count = projectiles.base.size;
            for (unsigned int i = 0; i < count; ++i) {
                if (fired[i] != nullptr)
                    fired[i]->handleRefObject.DecRefCount();
            }
            FUN_141b114b0(&projectiles.allocator);
            projectiles.base.size = 0;
        }
        FUN_141b10fc0(&projectiles.base);
    }
    weapon.Release();
}
}   // namespace f4m_140e03700

// @f4 0x140e03c50
namespace f4m_140e03c50 {
struct Data_140e03c50
{
    uint8_t unk00[0xd8];
    void*   key; // 0xd8
};

// An embedded evaluator: slot 1 returns a value for a key.
struct Evaluator_140e03c50
{
    virtual void  unk00();
    virtual float Evaluate(void* key); // slot 1
};

struct Object_140e03c50;
Data_140e03c50* FUN_14006b1f0(Object_140e03c50* object);

struct Object_140e03c50
{
    bool FUN_140e03c50(float threshold);

    uint8_t             unk00[0x58];
    Evaluator_140e03c50 evaluator; // 0x58
};

// True when the evaluated value does not exceed the threshold.
bool Object_140e03c50::FUN_140e03c50(float threshold)
{
    Data_140e03c50* data = FUN_14006b1f0(this);
    return evaluator.Evaluate(data->key) - threshold <= 0.0f;
}
}   // namespace f4m_140e03c50
