#include "Actor.h"
#include "BSPointerHandle.h"
#include "MemoryManager.h"
#include <intrin.h>

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
class ActorCause;
class TESObjectREFR;
class Projectile;
struct RefrMethods {
    void *formMethods[101];
    void (*setActorCause)(TESObjectREFR *, ActorCause *);
    ActorCause *(*getActorCause)(const TESObjectREFR *);
    void *refrMethods[124];
    void (*handleExisting)(Projectile *);
};
// The primary table also carries the reference and projectile virtual methods.
static inline const RefrMethods &ReferenceMethods(const TESObjectREFR *ref) {
    return **reinterpret_cast<const RefrMethods *const *>(ref);
}
template <class T> class NiPointer {
  public:
    T *ptr;
    NiPointer() : ptr(0) {}
    NiPointer(const NiPointer &other) : ptr(other.ptr) {
        if (ptr)
            ptr->BSHandleRefObject::IncRefCount();
    }
    ~NiPointer() {
        if (ptr)
            ptr->BSHandleRefObject::DecRefCount();
    }
    NiPointer &operator=(const NiPointer &other) { return *this = other.ptr; }
    NiPointer &operator=(T *object) {
        if (ptr != object) {
            T *previous = ptr;
            ptr = object;
            if (ptr)
                ptr->BSHandleRefObject::IncRefCount();
            if (previous)
                previous->BSHandleRefObject::DecRefCount();
        }
        return *this;
    }
    operator T *() const { return ptr; }
    T *operator->() const { return ptr; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
typedef BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>> ProjectileHandle;
extern const BSUntypedPointerHandle<21, 5> DAT_1438cce04;
extern RefHandle FUN_14000a8a0(TESObjectREFR *apPtr);
extern ProjectileHandle FUN_140d21bd0(Projectile *apPtr);
class BGSExplosion;
class EffectSetting {
  public:
    char effectData[0xe8];
    BGSExplosion *pExplosion;
};
struct BGSProjectile {
    char form[0xc0];
    unsigned flags;
    char data[0x24];
    BGSExplosion *pExplosion;
    char data2[0x58];
    unsigned char tracerFrequency;
    int GetType() const { return flags & 0x7f0000; }
    bool TestFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
class TBO_InstanceData {
  public:
    virtual void *Destroy(unsigned flags);
    long refCount;
    void DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0)
            Destroy(1);
    }
};
struct WeaponInstanceData : TBO_InstanceData {
    char data[0xec];
    float minPowerPerShot;
    char data2[0x10];
    unsigned flags;
    bool TestFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
class TESObjectWEAP {
  public:
    typedef WeaponInstanceData InstanceData;
    char form[0x294];
    float minPowerPerShot;
    char data[0x10];
    unsigned flags;
    char data2[0x23];
    unsigned char type;
    bool TestFlag(const WeaponInstanceData *apData, unsigned bit) const {
        if (apData)
            return apData->TestFlag(bit);
        return ((flags >> bit) & 1) != 0;
    }
};
extern bool FUN_140663530(const TESObjectWEAP *self, const TESObjectWEAP::InstanceData *apData);
struct WeaponInstance;
// The copy and initialization calls receive the embedded instance as their destination.
extern WeaponInstance *FUN_1402f7bf0(WeaponInstance *self, const WeaponInstance &other);
extern WeaponInstance *FUN_1402f7b50(WeaponInstance *self, void *apForm, void *apData);
struct WeaponInstance {
    TESObjectWEAP *object;
    WeaponInstanceData *instanceData;
    WeaponInstance(const WeaponInstance &other) { FUN_1402f7bf0(this, other); }
    WeaponInstance(void *apForm, void *apData) { FUN_1402f7b50(this, apForm, apData); }
    ~WeaponInstance() {
        if (instanceData)
            instanceData->DecRef();
    }
};
struct EquipData {
    virtual ~EquipData();
    virtual void DeleteThis();
    long refCount;
    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }
};
class BGSEquipIndex {
  public:
    unsigned index;
};
struct BGSEquipIndexDefault : BGSEquipIndex {
    BGSEquipIndexDefault() { index = ~0u; }
};
class EquippedWeapon {
  public:
    WeaponInstance item;
    void *equipSlot;
    BGSEquipIndexDefault equipIndex;
    EquipData *spData;
    EquippedWeapon() : item(0, 0), equipSlot(0), spData(0) {}
    ~EquippedWeapon() {
        if (spData)
            spData->DecRef();
    }
};
class CombatController;
class TESObjectCELL;
class MagicItem;
class ProjectileLaunchData {
  public:
    char origin[0x18];
    BGSProjectile *pProjectileBase;
    TESObjectREFR *pShooter;
    CombatController *pShooterCombatController;
    WeaponInstance FromWeapon;
    void *pFromAmmo;
    BGSEquipIndex EquipIndex;
    char angles[0xc];
    TESObjectREFR *pDesiredTarget;
    TESObjectCELL *pParentCell;
    MagicItem *pSpell;
    char casting[0x10];
    int iArea;
    float fPower;
    float fScale;
    char launchOptions[8];
    bool bAlwaysHit;
    bool bNoDamageOutsideCombat;
    bool bAutoAim;
    bool bChainShatter;
    bool bDeferInitialization;
    bool bForceTracer;
    bool bForceConeOfFire;
    bool bIntentionalMiss;
    bool bAllow3D;
    bool bPenetrates;
    bool bIgnoreNearCollisions;
};
class Projectile : public TESObjectREFR {
  public:
    char refrData[0x9c];
    RefHandle hDesiredTarget;
    char soundHandles[0x10];
    BGSExplosion *pExplosion;
    MagicItem *pSpell;
    int eCastingSource;
    EffectSetting *pAVEffect;
    char visualEffects[0x38];
    float fPower;
    float fSpeedMult;
    float fRange;
    float fAge;
    char damageAndSource[0x34];
    float fScale;
    unsigned __int64 uiFlags;
    void SetFlag(unsigned __int64 aFlag, bool abSet) {
        if (abSet)
            uiFlags |= aFlag;
        else
            uiFlags &= ~aFlag;
    }
    void HandleExisting() { ReferenceMethods(this).handleExisting(this); }
    struct Manager;
    class FindMatchingProjectileFunctor {};
    static ProjectileHandle Launch(const ProjectileLaunchData &arData);
};
struct Projectile::Manager {
    NiPointer<Projectile> FUN_140c69390(const ProjectileLaunchData &arData,
                                        const Projectile::FindMatchingProjectileFunctor &arFunctor);
};
extern Projectile::Manager *DAT_1458d32f0;
extern TESObjectREFR *DAT_1459d6fd0;
class PlayerControls;
extern PlayerControls *DAT_1459da218;
extern void *FUN_140125080(unsigned __int64 blocksize);
// The expiration call takes the existing object directly, without a base adjustment.
extern void FUN_140fb6f20(Projectile *self);
// These constructors receive allocated storage and return the base pointer used by the handle.
extern Projectile *FUN_140fa4350(void *self, const ProjectileLaunchData &);
extern Projectile *FUN_140fb8880(void *self, const ProjectileLaunchData &);
extern Projectile *FUN_140fa20c0(void *self, const ProjectileLaunchData &);
extern Projectile *FUN_140fc3220(void *self, const ProjectileLaunchData &);
extern Projectile *FUN_140fb6e90(void *self, const ProjectileLaunchData &);
extern Projectile *FUN_140fa2e60(void *self, const ProjectileLaunchData &, int);
extern Projectile *FUN_140fa77b0(void *self, const ProjectileLaunchData &);
extern unsigned char FUN_140e3c8f0(const AIProcess *self);
extern void FUN_140e3c910(AIProcess *self, unsigned char aucCounter);
extern float FUN_141b12ec0();
extern void *FUN_1400030d0(unsigned __int64 aSize);
// The constructor returns the newly allocated object to the caller.
extern ActorCause *FUN_140699ae0(void *self, Actor *apActor);
class BGSDefaultObjectManager {
  public:
    char form[0x50];
    TESForm *playerFaction;
};
extern BGSDefaultObjectManager &FUN_14006b2a0();
extern void FUN_14047f0e0(TESObjectREFR *self, TESForm *apOwner);
extern bool FUN_140713bf0(const AIProcess *self, BGSEquipIndex aEquipIndex,
                          EquippedWeapon &arWeapon);
extern float FUN_1406617f0(const EquippedWeapon &arEquippedWeapon, const Actor &arFiringActor,
                           bool abPreviousPower);
extern void FUN_140f43bf0(PlayerControls *self);
extern void FUN_14089db30(CombatController *self, Projectile *apProjectile);
extern void FUN_1403df920(TESObjectCELL *self, TESObjectREFR *apRef, bool abOnTop);
extern bool FUN_140e13a10(const Actor *self);
extern unsigned int FUN_140e70580(const AIProcess *self, BGSEquipIndex aEquipIndex);
extern void FUN_140fcb6d0(Projectile *self);
static __forceinline Actor *AsActor(TESObjectREFR *apRef) {
    return apRef->cFormType == 0x41 ? static_cast<Actor *>(apRef) : 0;
}
static __forceinline RefHandle GetHandle(TESObjectREFR *apRef) {
    if (apRef && !(apRef->BSHandleRefObject::GetRefCount() & 0x3ff)) {
        RefHandle invalid;
        invalid.iBits = DAT_1438cce04.iBits;
        return invalid;
    }
    return FUN_14000a8a0(apRef);
}
static __forceinline ProjectileHandle GetHandle(Projectile *apRef) {
    if (apRef && !(apRef->BSHandleRefObject::GetRefCount() & 0x3ff)) {
        ProjectileHandle invalid;
        invalid.iBits = DAT_1438cce04.iBits;
        return invalid;
    }
    return FUN_140d21bd0(apRef);
}
// src: PC_PDB_2019 0x140fca260
ProjectileHandle Projectile::Launch(const ProjectileLaunchData &arData) {
    MemoryContext context(0x6a);
    NiPointer<Projectile> spProjectile;
    bool created = true;
    FindMatchingProjectileFunctor functor;
    if (arData.pProjectileBase) {
        switch (arData.pProjectileBase->GetType()) {
        case 0x10000:
            if (arData.FromWeapon.object && arData.FromWeapon.object->type == 7) {
                void *storage = FUN_140125080(0x2d0);
                spProjectile = storage ? FUN_140fa20c0(storage, arData) : 0;
            } else {
                void *storage = FUN_140125080(0x2c0);
                spProjectile = storage ? FUN_140fc3220(storage, arData) : 0;
            }
            break;
        case 0x20000: {
            void *storage = FUN_140125080(0x280);
            spProjectile = storage ? FUN_140fb8880(storage, arData) : 0;
            break;
        }
        case 0x40000: {
            if (arData.pProjectileBase->TestFlag(12)) {
                spProjectile = DAT_1458d32f0->FUN_140c69390(arData, functor);
                if (spProjectile) {
                    spProjectile->fAge = 0.0f;
                    spProjectile->HandleExisting();
                    created = false;
                    break;
                }
            }
            void *storage = FUN_140125080(0x380);
            Projectile *beam = storage ? FUN_140fa4350(storage, arData) : 0;
            if (spProjectile.ptr != beam) {
                Projectile *previous = spProjectile.ptr;
                if (beam)
                    beam->BSHandleRefObject::IncRefCount();
                spProjectile.ptr = beam;
                if (previous)
                    previous->BSHandleRefObject::DecRefCount();
            }
            break;
        }
        case 0x80000: {
            spProjectile = DAT_1458d32f0->FUN_140c69390(arData, functor);
            if (spProjectile) {
                FUN_140fb6f20(spProjectile);
                created = false;
            } else {
                void *storage = FUN_140125080(0x280);
                spProjectile = storage ? FUN_140fb6e90(storage, arData) : 0;
            }
            break;
        }
        case 0x100000: {
            void *storage = MemoryManager::Instance().Allocate(0x2b0, 0x10, true);
            spProjectile = storage ? FUN_140fa77b0(storage, arData) : 0;
            break;
        }
        case 0x200000: {
            void *storage = FUN_140125080(0x290);
            spProjectile = storage ? FUN_140fa2e60(storage, arData, arData.iArea) : 0;
            break;
        }
        case 0x400000: {
            void *storage = FUN_140125080(0x2d0);
            spProjectile = storage ? FUN_140fa20c0(storage, arData) : 0;
            break;
        }
        }
    }
    if (spProjectile) {
        spProjectile->SetFlag(2, !arData.bAllow3D);
        spProjectile->SetFlag(0x200000000, arData.bNoDamageOutsideCombat);
        spProjectile->SetFlag(0x400000000, arData.bIntentionalMiss);
        spProjectile->SetFlag(0x4000000000, arData.bPenetrates);
        spProjectile->SetFlag(0x20000000000, arData.bIgnoreNearCollisions);
        bool player = arData.pShooter && arData.pShooter == DAT_1459d6fd0;
        if (arData.pShooter && player)
            spProjectile->SetFlag(0x200000, arData.bAutoAim);
        Actor *shooterActor = arData.pShooter ? AsActor(arData.pShooter) : 0;
        AIProcess *process = shooterActor ? shooterActor->pCurrentProcess : 0;
        if (arData.bForceTracer) {
            spProjectile->uiFlags |= 0x10;
        } else if (process) {
            unsigned char frequency = arData.pProjectileBase->tracerFrequency;
            unsigned char counter = FUN_140e3c8f0(process) + 1;
            spProjectile->SetFlag(0x10, frequency && counter >= frequency);
            if (frequency)
                FUN_140e3c910(process, counter % frequency);
            else
                FUN_140e3c910(process, 0);
        } else if (arData.pProjectileBase) {
            unsigned char frequency = arData.pProjectileBase->tracerFrequency;
            if (frequency)
                spProjectile->SetFlag(0x10, FUN_141b12ec0() <= 1.0f / frequency);
        }
        if (arData.pDesiredTarget)
            spProjectile->hDesiredTarget = GetHandle(arData.pDesiredTarget);
        if (created) {
            Actor *actor = 0;
            if (arData.pShooter) {
                actor = AsActor(arData.pShooter);
                ActorCause *cause =
                    ReferenceMethods(arData.pShooter).getActorCause(arData.pShooter);
                if (!cause && actor) {
                    void *storage = FUN_1400030d0(0x18);
                    cause = storage ? FUN_140699ae0(storage, actor) : 0;
                }
                if (cause)
                    ReferenceMethods(spProjectile).setActorCause(spProjectile, cause);
            }
            if (player) {
                TESForm *owner = FUN_14006b2a0().playerFaction;
                if (owner)
                    FUN_14047f0e0(spProjectile, owner);
            }
            if (process) {
                WeaponInstance weapon(arData.FromWeapon);
                if (weapon.object && weapon.object->type >= 7 && weapon.object->type <= 9 &&
                    FUN_140663530(weapon.object, weapon.instanceData)) {
                    EquippedWeapon equippedWeap;
                    float power = FUN_140713bf0(process, arData.EquipIndex, equippedWeap)
                                      ? FUN_1406617f0(equippedWeap, *actor, true)
                                      : 1.0f;
                    float minPower = weapon.instanceData ? weapon.instanceData->minPowerPerShot
                                                         : weapon.object->minPowerPerShot;
                    if (power > 1.0f)
                        power = 1.0f;
                    else if (power < minPower)
                        power = minPower;
                    spProjectile->fPower = power * spProjectile->fPower;
                    if (player)
                        FUN_140f43bf0(DAT_1459da218);
                }
            }
            if (arData.pShooterCombatController)
                FUN_14089db30(arData.pShooterCombatController, spProjectile);
            if (arData.bAlwaysHit)
                spProjectile->uiFlags |= 0x1000;
            FUN_1403df920(arData.pParentCell, spProjectile, false);
            spProjectile->fScale = arData.fScale;
            if (arData.pSpell) {
                spProjectile->fPower *= arData.fPower;
                if (actor)
                    spProjectile->SetFlag(0x10000000, FUN_140e13a10(actor));
            }
            if (spProjectile->pAVEffect && arData.iArea > 0)
                spProjectile->pExplosion = spProjectile->pAVEffect->pExplosion;
            else
                spProjectile->pExplosion = arData.pProjectileBase->pExplosion;
            if (actor) {
                const TESObjectWEAP *weapon = arData.FromWeapon.object;
                if (weapon && (weapon->type == 7 || weapon->type == 9) &&
                    weapon->TestFlag(arData.FromWeapon.instanceData, 3) && actor->pCurrentProcess)
                    spProjectile->fPower *= static_cast<float>(
                        FUN_140e70580(actor->pCurrentProcess, arData.EquipIndex));
            }
            if (!arData.bDeferInitialization)
                FUN_140fcb6d0(spProjectile);
        }
    }
    return GetHandle(spProjectile.ptr);
}
