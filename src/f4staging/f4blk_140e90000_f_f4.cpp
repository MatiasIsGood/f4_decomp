// src/f4staging/f4blk_140e90000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140e9f220
namespace f4m_140e9f220 {
class BGSLocation;
class TBO_InstanceData;

enum AQUIRE_TYPE : int;

class TESForm {
public:
    virtual ~TESForm();
    enum FormType { kNPC = 0x2d };
    unsigned char GetFormType() const { return formType; }

private:
    const void* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

class TESObject : public TESForm {};
class TESNPC : public TESForm {};
class TESFaction : public TESForm {};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BGSLocation* GetCurrentLocation() const;
};

class Actor : public TESObjectREFR {
public:
    static Actor* FindActorOwner(TESFaction* faction);
};

struct SmartPtr_14000ac90 {
    SmartPtr_14000ac90() : object(0) {}
    TESObjectREFR* get() const { return object; }

    TESObjectREFR* object;
};

bool ResolveHandle_14000ac90(const unsigned int* handle, SmartPtr_14000ac90& result);

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {};

template <class T>
Actor* ResolveOwner(const BSPointerHandle<T>& handle, SmartPtr_14000ac90& owner)
{
    const unsigned int value = handle.value;
    ResolveHandle_14000ac90(&value, owner);
    return static_cast<Actor*>(owner.get());
}

class OwnerReference {
public:
    OwnerReference() : actor(0) {}
    ~OwnerReference()
    {
        if (actor)
            actor->DecRefCount();
    }

    void Adopt(Actor* reference) { actor = reference; }
    Actor* get() const { return actor; }

private:
    Actor* actor;
};

class ProcessLists {
public:
    BSPointerHandle<Actor> GetActorRefInHigh(TESNPC* npc, bool includeDisabled);
    BSPointerHandle<Actor> GetActorRefInHigh(TESFaction* faction, bool includeDisabled, bool allowNonOwners);
};

extern ProcessLists* DAT_1458cee98;

class TESValueForm {
public:
    static int GetFormValue(const TESForm* form, const TBO_InstanceData* data);
};

class BGSAddToPlayerInventoryEvent {
public:
    BGSAddToPlayerInventoryEvent(TESObjectREFR* owner, BGSLocation* location, TESObjectREFR* source, TESForm* item,
                                 AQUIRE_TYPE acquisition, unsigned int value);

private:
    BSPointerHandle<TESObjectREFR> owner;
    BSPointerHandle<TESObjectREFR> source;
    BGSLocation* location;
    TESForm* item;
    AQUIRE_TYPE acquisition;
    unsigned int value;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager> {
    friend class PlayerCharacter;

protected:
    unsigned int AddEvent(unsigned int eventID, const void* event);
};

extern unsigned int DAT_14374ab80;

class PlayerCharacter : public Actor {
public:
    void AddPlayerAddItemEvent(TESObject* item, TESForm* owner, TESObjectREFR* source, AQUIRE_TYPE acquisition);
};

// src: PC_PDB_2019 0x140e9f220
void PlayerCharacter::AddPlayerAddItemEvent(TESObject* item, TESForm* owner, TESObjectREFR* source, AQUIRE_TYPE acquisition)
{
    OwnerReference ownerReference;
    SmartPtr_14000ac90 resolvedOwner;
    if (owner) {
        ProcessLists* processes = DAT_1458cee98;
        if (owner->GetFormType() == TESForm::kNPC) {
            ownerReference.Adopt(ResolveOwner(processes->GetActorRefInHigh(static_cast<TESNPC*>(owner), false),
                                              resolvedOwner));
        } else {
            TESFaction* faction = static_cast<TESFaction*>(owner);
            ownerReference.Adopt(ResolveOwner(processes->GetActorRefInHigh(faction, false, false), resolvedOwner));
            if (!ownerReference.get()) {
                if (Actor* actor = Actor::FindActorOwner(faction)) {
                    actor->IncRefCount();
                    ownerReference.Adopt(actor);
                    resolvedOwner.object = actor;
                }
            }
        }
    }

    const unsigned int value = TESValueForm::GetFormValue(item, 0);
    BGSAddToPlayerInventoryEvent event(ownerReference.get(), GetCurrentLocation(), source, item, acquisition, value);
    BGSStoryEventManager::QInstance().AddEvent(DAT_14374ab80, &event);
}
}   // namespace f4m_140e9f220

// @f4 0x140e9f440
namespace f4m_140e9f440 {
class hknpBSWorld;
class bhkWorld {
public:
    hknpBSWorld* GetWorldNP() const { return worldNP; }

private:
    uint8_t worldState[0x60];
    hknpBSWorld* worldNP;
};

extern __declspec(thread) bool DAT_146a8d539;
extern "C" void FUN_141d6d890(hknpBSWorld* world);
extern "C" void FUN_141d6d8b0(hknpBSWorld* world);
extern "C" void FUN_141d6d8f0(hknpBSWorld* world);

class bhkWorldLock {
public:
    explicit bhkWorldLock(bhkWorld* world) : mode(kWrite)
    {
        if (!DAT_146a8d539) {
            if (world) {
                lockedWorld = world->GetWorldNP();
                if (lockedWorld)
                    FUN_141d6d890(lockedWorld);
                return;
            }
        } else {
            mode = kNone;
        }
        lockedWorld = nullptr;
    }

    explicit bhkWorldLock(hknpBSWorld* world) : lockedWorld(world), mode(kWrite)
    {
        if (!DAT_146a8d539) {
            if (lockedWorld)
                FUN_141d6d890(lockedWorld);
        } else {
            lockedWorld = nullptr;
            mode = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (lockedWorld) {
            if (mode == kRead)
                FUN_141d6d8f0(lockedWorld);
            else
                FUN_141d6d8b0(lockedWorld);
        }
    }

private:
    enum Mode { kRead, kWrite, kNone };
    hknpBSWorld* lockedWorld;
    Mode mode;
};

class CFilter {
public:
    void SetCollisionGroup(uint32_t group) { filter = (filter & 0xffffu) | (group << 16); }

private:
    uint32_t filter;
};

class bhkNPCollisionObject {
public:
    CFilter GetCollisionFilterInfo() const;
    void SetCollisionFilterInfo(CFilter filter)
    {
        (*reinterpret_cast<const VTable* const*>(this))->setCollisionFilterInfo(this, filter);
    }

private:
    struct VTable {
        void* precedingSlots[0x180 / sizeof(void*)];
        void (*setCollisionFilterInfo)(bhkNPCollisionObject*, CFilter);
    };
};

class bhkCharacterController : public bhkNPCollisionObject {
public:
    void SetCollisionGroup(uint32_t group);
    bhkWorld* GetWorld() const { return (*reinterpret_cast<const VTable* const*>(this))->getWorld(this); }

private:
    struct VTable {
        void* precedingSlots[0x200 / sizeof(void*)];
        bhkWorld* (*getWorld)(const bhkCharacterController*);
    };
};

extern "C" hknpBSWorld* FUN_141d7f860(bhkNPCollisionObject* object);

class AIProcess {
public:
    bhkNPCollisionObject* GetPoseBound() const;
};

class Actor {
public:
    virtual void ResetHavokPhysics();
    bhkCharacterController* GetCharController() const;

protected:
    uint8_t actorState[0x300 - sizeof(void*)];
    AIProcess* currentProcess;
};

class PlayerCharacter : public Actor {
public:
    void ResetHavokPhysics() override;
};

// src: PC_PDB_2019 0x140e9f440
void PlayerCharacter::ResetHavokPhysics()
{
    const uint32_t playerCollisionGroup = 8;
    Actor::ResetHavokPhysics();
    bhkCharacterController* controller = GetCharController();
    if (controller) {
        const bhkWorldLock lock(controller->GetWorld());
        controller->SetCollisionGroup(playerCollisionGroup);
    }

    if (currentProcess) {
        bhkNPCollisionObject* poseBound = currentProcess->GetPoseBound();
        if (poseBound) {
            const bhkWorldLock lock(FUN_141d7f860(poseBound));
            CFilter filter = poseBound->GetCollisionFilterInfo();
            filter.SetCollisionGroup(playerCollisionGroup);
            poseBound->SetCollisionFilterInfo(filter);
        }
    }
}
}   // namespace f4m_140e9f440
