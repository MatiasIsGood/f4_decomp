#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "Actor.h"
#include "AIProcess.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"

class TESBoundObject : public TESForm {};
class CombatController {
public:
    unsigned char state[0x18b];
    bool bPaused;
    bool bInactive;
};

class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
};

class BGSObjectInstance {
public:
    BGSObjectInstance() {}
    BGSObjectInstance(TESForm*, TBO_InstanceData*);
    ~BGSObjectInstance() {
        TBO_InstanceData* instance = spInstanceData;
        if (instance && !_InterlockedDecrement(reinterpret_cast<long*>(&instance->uiRefCount)))
            delete instance;
    }
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};
class TESObjectWEAP;
template<class T> class BGSObjectInstanceT : public BGSObjectInstance {};
typedef BGSObjectInstanceT<TESObjectWEAP> WeaponInstance;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > RefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > ActorHandle;
class TargetingActors : public BSTArray<ActorHandle, BSScrapArrayAllocator> {
public:
    ~TargetingActors() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

class ProcessLists;
class BGSDynamicPersistenceManager;
class ActorEquipManager;
class BGSEquipSlot;
class TaskQueueInterface;
class EquippedItem;
class Projectile;
typedef BSTArray<EquippedItem, BSTArrayHeapAllocator> EquippedItems;

struct PickUpVisitor {
    TESObjectREFR** object;
    Actor* actor;
};
struct ItemFilter {
    unsigned char* type;
    PickUpVisitor** visitor;
};

struct ActorCalls {
    void* formMethods[182];
    Projectile* (*IsProjectile)(TESObjectREFR*);
    void* referenceMethods[15];
    void (*PlayPickUpSound)(Actor*, TESBoundObject*, bool, bool);
    void* actorMethods[55];
    bool (*IsInCombat)(Actor*);
};
static inline const ActorCalls* Calls(TESObjectREFR* ref) {
    return *reinterpret_cast<const ActorCalls**>(ref);
}

extern BGSDynamicPersistenceManager* DAT_1458d0888;
extern ProcessLists* DAT_1458cee98;
extern RefHandle DAT_1438cce04;
extern Actor* DAT_145aa4388;
extern ActorEquipManager* DAT_1459d75c8;
extern TaskQueueInterface* DAT_145ac64f0;
extern void FUN_1401f3b50(class TESObjectREFR & arChild);
extern class TESForm * FUN_140152c90(unsigned int aiSearchID);
extern bool FUN_14018bf80(BGSDynamicPersistenceManager *self, class TESObjectREFR * apRef, class TESForm * apOwner);
// The calls below pass enum values in 32-bit argument slots.
extern void FUN_140e3a490(AIProcess *self, float afHeight);
extern bool FUN_140e352d0(AIProcess *self, class Actor & arActor, int aeDefaultAction, class TESBoundObject * apObject, class TESObjectREFR * apRef);
extern bool FUN_14047f770(TESObjectREFR const *self, class Actor const * apTestOwner, bool abUseFaction, bool abRequiresOwner);
extern bool FUN_14008b100(ExtraDataList const *self);
extern class TBO_InstanceData * FUN_14008a430(ExtraDataList const *self);
extern class TESForm * FUN_14047ed20(TESObjectREFR const *self);
extern void FUN_140d828f0(Actor *self, class TESObjectREFR * apRef, class BGSObjectInstance * apObj, int ainumb, int aiTotal, class TESForm * apowner, bool abAllowWarning);
extern void FUN_140094860(ExtraDataList *self);
extern class TESFile * FUN_140153690(TESForm const *self, int aiIndex);
extern bool FUN_1403f4da0(TESObjectREFR const *self);
extern bool FUN_1403f9170(TESObjectREFR const *self, int type);
extern void FUN_1403f9380(TESObjectREFR *self, class TESObjectREFR * apObject, int aiNumber);
extern unsigned int FUN_1403fdfc0(TESObjectREFR const *self, class BGSObjectInstance const & arObject);
// The out array uses a scrap allocator followed by the array count.
extern void FUN_140f069f0(ProcessLists*, unsigned, TESObjectREFR*, TargetingActors&);
// The caller passes the result address first and passes the next handle indirectly.
extern void FUN_14000a8a0(RefHandle*, TESObjectREFR*);
extern void FUN_140e2a2a0(AIProcess*, Actor*, const RefHandle&);
// The output occupies one pointer slot. The caller releases the resolved actor below.
extern bool FUN_140023740(ActorHandle&, Actor**);
// This accessor returns the lock passed to Lock. The following accessor returns the array.
extern BSSpinLock* FUN_140e7ace0(const AIProcess*);
extern const EquippedItems* FUN_140e7ad00(const AIProcess*);
// The array walk takes a closure with references to the type and visitor.
extern void FUN_140dd1fc0(const EquippedItems*, ItemFilter&);
// The receiver precedes the result buffer in the member call.
extern void FUN_1403ff8a0(const TESObjectREFR*, WeaponInstance*, int, int, bool, float*);
extern bool FUN_140d8eb70(const Actor*, const WeaponInstance&, bool);
extern bool FUN_140e1bcd0(ActorEquipManager*, Actor*, const BGSObjectInstance&, unsigned, unsigned,
                          const BGSEquipSlot*, bool, bool, bool, bool, bool);
extern void FUN_140d593a0(TaskQueueInterface*, TESObjectREFR* __restrict, bool);

static inline ExtraDataList* Extra(const TESObjectREFR* ref) { return ref->spExtraList.pPtr; }
static inline TESBoundObject* Object(const TESObjectREFR* ref) { return ref->data.pObjectReference; }
static inline bool HasGameFlag(const TESForm* form, unsigned bit) {
    return (static_cast<unsigned char>(form->sInGameFormFlags >> bit) & 1) != 0;
}
static inline void CreateHandle(RefHandle& handle, TESObjectREFR* ref) {
    if (ref && !(ref->m_uiRefCount & 0x3ff))
        handle = DAT_1438cce04;
    else
        FUN_14000a8a0(&handle, ref);
}
static inline int GetProcessLevel(const AIProcess* process) {
    return process ? process->ucProcessLevel : -1;
}
static inline bool IsHighProcess(AIProcess* process) {
    return GetProcessLevel(process) == 0;
}

// Actor lacks this declaration. The receiver arrives first, followed by the reference, count and sound flag.
// src: PC_PDB_2019 0x140d8f620
void Actor_PickUpObject(Actor* self, TESObjectREFR* apObjREFR, int aiCount, bool abPlayPickUpSounds)
{
    FUN_1401f3b50(*apObjREFR);
    if (HasGameFlag(apObjREFR, 3))
        FUN_14018bf80(DAT_1458d0888, apObjREFR, FUN_140152c90(0x28b));
    if (IsHighProcess(self->pCurrentProcess) &&
        (!self->pCombatController || self->pCombatController->bInactive || self->pCombatController->bPaused)) {
        FUN_140e3a490(self->pCurrentProcess, apObjREFR->data.Location.z - self->data.Location.z);
        FUN_140e352d0(self->pCurrentProcess, *self, 43, Object(apObjREFR), apObjREFR);
    }
    apObjREFR->RemoveChange(0);
    TESBoundObject* base = Object(apObjREFR);
    int type = base ? base->cFormType : 0;
    TargetingActors targetingObjectA;
    FUN_140f069f0(DAT_1458cee98, apObjREFR->GetFormID(), self, targetingObjectA);
    if (abPlayPickUpSounds)
        Calls(self)->PlayPickUpSound(self, base, true, false);

    RefHandle sprefhandle;
    CreateHandle(sprefhandle, apObjREFR);
    unsigned count = targetingObjectA.size;
    for (unsigned i = 0; i < count; ++i) {
        Actor* resolved = 0;
        FUN_140023740(static_cast<ActorHandle*>(targetingObjectA.data)[i], &resolved);
        Actor* spactor = resolved;
        if (spactor) {
            AIProcess* process = spactor->pCurrentProcess;
            RefHandle target = DAT_1438cce04;
            if (process)
                target = process->CurrentPackage.hTarget;
            Actor* next = target == sprefhandle ? self : 0;
            if (process) {
                RefHandle handle;
                CreateHandle(handle, next);
                FUN_140e2a2a0(spactor->pCurrentProcess, spactor, handle);
            }
            spactor->DecRefCount();
        }
    }

    if (!FUN_14047f770(apObjREFR, self, true, false) && IsHighProcess(self->pCurrentProcess)
        && !FUN_14008b100(Extra(apObjREFR))) {
        ExtraDataList* extra = Extra(apObjREFR);
        TESBoundObject* object = Object(apObjREFR);
        BGSObjectInstance objInstance(object, FUN_14008a430(extra));
        FUN_140d828f0(self, apObjREFR, &objInstance, aiCount, 0, FUN_14047ed20(apObjREFR), true);
        if (Calls(self)->IsInCombat(self) && self != DAT_145aa4388)
            FUN_140094860(Extra(apObjREFR));
    } else {
        FUN_140094860(Extra(apObjREFR));
    }

    bool remove = false;
    if (!(apObjREFR->iFormFlags & 1) && !FUN_140153690(apObjREFR, -1) && !FUN_1403f4da0(apObjREFR)) {
        if (!FUN_1403f9170(apObjREFR, 2) && !Calls(apObjREFR)->IsProjectile(apObjREFR)) {
            FUN_1403f9380(self, apObjREFR, aiCount);
            remove = true;
        } else {
            FUN_1403f9380(self, apObjREFR, aiCount);
        }
    } else {
        FUN_1403f9380(self, apObjREFR, aiCount);
    }

    if (Object(apObjREFR)->cFormType == 44) {
        PickUpVisitor visit = { &apObjREFR, self };
        PickUpVisitor* visitor = &visit;
        unsigned char filterType = 43;
        AIProcess* process = self->pCurrentProcess;
        BSAutoLock<BSSpinLock> lock(FUN_140e7ace0(process));
        if (const EquippedItems* items = FUN_140e7ad00(process)) {
            ItemFilter filter = { &filterType, &visitor };
            FUN_140dd1fc0(items, filter);
        }
    }
    if (!Calls(self)->IsInCombat(self) && type == 43) {
        WeaponInstance best;
        FUN_1403ff8a0(self, &best, 7, -1, false, 0);
        if (FUN_140d8eb70(self, best, true)) {
            ActorEquipManager* manager = DAT_1459d75c8;
            FUN_140e1bcd0(manager, self, best, FUN_1403fdfc0(self, best), 1, 0, false, false, true, false, false);
        }
    }
    apObjREFR->SetDelete(true);
    FUN_140d593a0(DAT_145ac64f0, apObjREFR, remove);
}
