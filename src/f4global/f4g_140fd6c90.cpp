#define NIPOINT3A_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "Actor.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include <limits.h>

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > RefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > ActorHandle;

class TESFaction;
class TESObjectCELL {
public:
    char cellHeader[0x40];
    unsigned short sCellFlags;
};
class TESBoundObject : public TESForm {
    char boundData[0x68 - sizeof(TESForm)];
};
struct BGSProjectileData {
    unsigned int iFlags;
    float fGravity, fSpeed, fRange;
    class TESObjectLIGH* pLight;
    TESObjectLIGH* pMuzzleFlashLight;
    float fExplosionProximity;
    float fExplosionTimer;
};
class BGSProjectile : public TESBoundObject {
public:
    char components[0xc0 - sizeof(TESBoundObject)];
    BGSProjectileData Data;
};

class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
};
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm*, TBO_InstanceData*);
    ~BGSObjectInstance() {
        TBO_InstanceData* old = spInstanceData;
        if (old && !old->DecRef())
            delete old;
    }
    TESForm* pObject;
    // The instance owns this reference and releases it at scope exit.
    TBO_InstanceData* spInstanceData;
};

struct ProcessLists {
    char processState[0x40];
    BSTArray<ActorHandle, BSTArrayHeapAllocator> highActorHandles;
};
struct ActorVTable {
    void* preceding[126];
    bool (*IsChild)(const Actor*);
};

extern ProcessLists* DAT_1458cee98;
extern Actor* DAT_145aa4388;
extern TESObjectREFR* DAT_1459d6fd0;
extern const float DAT_1437278f0;
extern const float DAT_142c4b7a8;
extern const float DAT_1437279f8;

class Projectile;
extern bool FUN_14000ac90(const RefHandle&, NiPointer<TESObjectREFR>&);
extern TESFaction* FUN_14047ed80(const TESObjectREFR*);
extern bool FUN_140023870(const ActorHandle&, NiPointer<Actor>&);
extern bool FUN_140d73f50(const Actor*);
extern bool FUN_140fcf690(Projectile*, Actor*, Actor*, TESFaction*);
// The variadic call passes the entry point as a 32-bit integer.
extern bool FUN_140560d00(int, Actor*, ...);
extern unsigned int FUN_141b12c80(unsigned int);
// GetHandle writes its return object through the second argument and returns that address.
extern RefHandle* FUN_140411410(TESObjectREFR*, RefHandle*);

static inline float SquaredDistance(const NiPoint3A& a, const NiPoint3A& b)
{
    __declspec(align(16)) NiPoint3A point = a - b;
    __m128 delta = _mm_load_ps(&point.x);
    __m128 square = _mm_mul_ps(delta, delta);
    __m128 yz = _mm_shuffle_ps(square, square, 0x99);
    square = _mm_add_ss(square, yz);
    yz = _mm_shuffle_ps(yz, yz, 0x55);
    square = _mm_add_ss(square, yz);
    return _mm_cvtss_f32(_mm_shuffle_ps(square, square, 0));
}

template<class T>
static inline void AssignTarget(Actor*& target, const T& next)
{
    if (target != next) {
        Actor* previous = target;
        if (next)
            next->IncRefCount();
        target = next;
        if (previous)
            previous->DecRefCount();
    }
}

static inline Actor* AsActor(TESObjectREFR* ref)
{
    return ref->cFormType == 0x41 ? static_cast<Actor*>(ref) : 0;
}

static inline bool TestActorFlag(const Actor& actor, unsigned int bit)
{
    return (*reinterpret_cast<const unsigned int*>(actor.m_uFlags) >> bit) & 1;
}

class Projectile : public TESObjectREFR {
    char impactAndMotion[0x1a8 - sizeof(TESObjectREFR)];
    RefHandle hShooter;
    RefHandle hDesiredTarget;
    char effects[0x230 - 0x1b0];
    float fExplosionTimer;
    char sourceAndScale[0x260 - 0x234];
    unsigned __int64 uiFlags;
    bool TestFlag(unsigned int bit) const { return (uiFlags >> bit) & 1; }
protected:
    bool CheckExplosionProximity();
};

// src: PC_PDB_2019 0x140fd6c90
bool Projectile::CheckExplosionProximity()
{
    BGSProjectile* base = static_cast<BGSProjectile*>(data.pObjectReference);
    float radius = base->Data.fExplosionProximity;
    if (pParentCell && !(pParentCell->sCellFlags & 1))
        radius *= DAT_1437278f0;
    float radiusSquared = radius * radius;
    bool triggered = false;
    TESFaction* ownerFaction = 0;
    Actor* target = 0;
    {
        NiPointer<TESObjectREFR> spshooter;
        RefHandle shooterHandle = hShooter;
        FUN_14000ac90(shooterHandle, spshooter);
        Actor* shooter = spshooter ? AsActor(spshooter) : 0;
        if (!shooter)
            ownerFaction = FUN_14047ed80(this);

        for (unsigned int i = 0; i < DAT_1458cee98->highActorHandles.size; ++i) {
            {
                const ActorHandle& handle = static_cast<ActorHandle*>(DAT_1458cee98->highActorHandles.data)[i];
                NiPointer<Actor> actor;
                FUN_140023870(handle, actor);
                AssignTarget(target, actor);
            }
            if (!target || (target->nFlyState != 0 && target->nFlyState != 5))
                continue;
            const ActorVTable* table = *reinterpret_cast<const ActorVTable* const*>(target);
            if (table->IsChild(target) || FUN_140d73f50(target) || TestActorFlag(*target, 26))
                continue;
            if (SquaredDistance(target->data.Location, data.Location) < radiusSquared &&
                FUN_140fcf690(this, target, shooter, ownerFaction)) {
                triggered = true;
                break;
            }
        }

        if (!TestFlag(14) && !triggered &&
            SquaredDistance(DAT_145aa4388->data.Location, data.Location) < radiusSquared &&
            FUN_140fcf690(this, DAT_145aa4388, shooter, ownerFaction)) {
            float ftriggerChance = DAT_142c4b7a8;
            BGSObjectInstance projectileBaseInstance(data.pObjectReference, 0);
            FUN_140560d00(3, DAT_145aa4388, &projectileBaseInstance, &ftriggerChance);
            if (FUN_141b12c80(UINT_MAX) % 100 < static_cast<unsigned int>(ftriggerChance)) {
                Actor* player = DAT_145aa4388;
                AssignTarget(target, player);
                triggered = true;
            } else {
                uiFlags |= 0x4000;
            }
        }
        if (triggered && target) {
            fExplosionTimer = (target == DAT_1459d6fd0
                ? static_cast<BGSProjectile*>(data.pObjectReference)->Data.fExplosionTimer : 0.0f) + DAT_1437279f8;
            RefHandle handle;
            hDesiredTarget = *FUN_140411410(target, &handle);
        }
    }
    if (target)
        target->DecRefCount();
    return triggered;
}
