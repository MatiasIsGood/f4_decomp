// src/f4staging/f4blk_140d10000_9_f4_mbsintrusiverefcounted-nipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPointer.h"
#include "NiPoint3.h"
#include "Actor.h"

// @f4 0x140d19770
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140d19770 {
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class BGSImpactDataSet;
class BGSMaterialType;

class TBO_InstanceData : public BSIntrusiveRefCounted
{
  public:
    virtual ~TBO_InstanceData();
};
class BGSObjectInstance
{
  public:
    TESForm* object;
    TBO_InstanceData* instanceData;
    BGSObjectInstance(TESForm*, TBO_InstanceData*);
    BGSObjectInstance(const BGSObjectInstance&);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = instanceData;
        if (data && !data->DecRef())
            delete data;
    }
};
class TESObjectARMO : public TESForm
{
};
class TESObjectWEAP : public TESForm
{
  public:
    char weaponProperties[0x1f0 - sizeof(TESForm)];
    BGSImpactDataSet* impactDataSet;
    char animationProperties[0x2cf - 0x1f8];
    unsigned char weaponType;
};
class WeaponInstanceData : public TBO_InstanceData
{
  public:
    char weaponProperties[0x48];
    BGSImpactDataSet* impactDataSet;
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance
{
  public:
    BGSObjectInstanceT(T* form, TBO_InstanceData* data = nullptr) : BGSObjectInstance(form, data) {}
};
typedef BGSObjectInstanceT<TESObjectWEAP> Weapon;
class BGSBlockBashData
{
  public:
    void* formComponent;
    BGSImpactDataSet* impactDataSet;
    BGSMaterialType* materialType;
};
extern const BGSBlockBashData* FUN_140138f60(TESForm*, const TBO_InstanceData*);
static inline const BGSBlockBashData* blockData(const BGSObjectInstance& item)
{
    return FUN_140138f60(item.object, item.instanceData);
}
static inline BGSImpactDataSet* bashImpact(const BGSObjectInstance& item)
{
    const BGSBlockBashData* data = blockData(item);
    BGSImpactDataSet* impact;
    if (data)
        impact = data->impactDataSet;
    else
        impact = 0;
    return impact;
}
static inline BGSMaterialType* blockMaterial(const BGSObjectInstance& item)
{
    const BGSBlockBashData* data = blockData(item);
    return data ? data->materialType : 0;
}
static inline BGSImpactDataSet* weaponImpact(const Weapon& weapon)
{
    return weapon.instanceData ? static_cast<WeaponInstanceData*>(weapon.instanceData)->impactDataSet
                               : static_cast<TESObjectWEAP*>(weapon.object)->impactDataSet;
}
class BGSEquipIndex
{
  public:
    unsigned index;
};
// The shared Actor layout lacks these methods. Each returns an object through the second argument.
class ImpactActor : public Actor
{
  public:
    BGSEquipIndex FUN_140dffdd0(const Weapon&) const;
    Weapon FUN_140dffd00(BGSEquipIndex) const;
    Weapon FUN_140dffd80() const;
    Weapon FUN_140dffd20() const;
    BGSObjectInstanceT<TESObjectARMO> FUN_140e00200() const;
};
// The race lookup is a virtual call through slot 145 on the primary Actor interface.
struct ActorDispatch
{
    void* beforeRace[145];
    TESRace* (*getRace)(Actor*);
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry
{
    unsigned iHandleEntryBits;
    BSHandleRefObject* object;
};
extern HandleEntry DAT_1438cd030[];

// The handle resolver takes the handle by const reference and writes the smart pointer.
// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle& handle, NiPointer<Actor>& smartPointerOut)
{
    const unsigned bits = handle.iBits;
    if (bits)
    {
        const unsigned index = bits & 0x1fffff;
        const unsigned age = bits & 0x3e00000;
        HandleEntry& entry = DAT_1438cd030[index];
        smartPointerOut = static_cast<Actor*>(entry.object);
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
            (smartPointerOut->m_uiRefCount >> 11) != index)
            smartPointerOut = 0;
    }
    else
    {
        smartPointerOut = 0;
    }
    return smartPointerOut != 0;
}
struct ActorRef
{
    NiPointer<Actor> actor;
    explicit ActorRef(ActorHandle h) { FUN_140023870(h, actor); }
    ImpactActor* get() const { return static_cast<ImpactActor*>(actor.operator->()); }
    ImpactActor* operator->() const { return get(); }
};
// Both material lookups pass the limb enum as a 32-bit integer after the receiver.
extern BGSMaterialType* FUN_1406039a0(const TESRace*, int);
extern BGSMaterialType* FUN_140d716f0(Actor*, int);
class BGSImpactData
{
  public:
    char impactProperties[0x80];
    void* sound2;
};
extern BGSImpactData* FUN_1404acde0(BGSImpactDataSet*, const BGSMaterialType*);
extern Actor* DAT_1459d6fd0;

struct HitData
{
    NiPoint3 hitLocation;
    char contact[0x40 - 12];
    ActorHandle aggressor, target;
    char attack[0x10];
    Weapon weapon;
    char hitInfo[0x18];
    void* ammo;
    char damage[0xc4 - 0x88];
    unsigned flags;
    char damageInfo[8];
    int damagedLimb;
    bool HasFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
struct BGSFootstepEvent;
struct BGSCombatImpactEvent
{
    const HitData* hitData;
};

enum BSEventNotifyControl
{
    kContinue
};
// The event enters through the second base. Its virtual callback adjusts the receiver for sound playback.
struct CombatImpactSink : BSTEventSink<BGSCombatImpactEvent>
{
    virtual BSEventNotifyControl ProcessEvent(const BGSCombatImpactEvent&,
                                              BSTEventSource<BGSCombatImpactEvent>*) = 0;
};
class BGSImpactManager : public BSTEventSink<BGSFootstepEvent>, public CombatImpactSink
{
  public:
    struct ImpactSoundData
    {
        const BGSImpactData& rImpactData;
        const NiPoint3& rLocation;
        void *pObjectToFollow, *pSoundHandle1, *pSoundHandle2;
        bool bPlaySound1, bPlaySound2, bLowPriority;
        void* pPool;

        ImpactSoundData(const BGSImpactData& data, const NiPoint3& location, bool alternate)
            : rImpactData(data), rLocation(location), pObjectToFollow(nullptr),
              pSoundHandle1(nullptr), pSoundHandle2(nullptr), bPlaySound1(!alternate),
              bPlaySound2(alternate), bLowPriority(false), pPool(nullptr)
        {
        }
    };
    struct ImpactSoundDebugData
    {
    };
    bool PlayImpactDataSounds(ImpactSoundData&, const ImpactSoundDebugData&);
    virtual BSEventNotifyControl ProcessEvent(const BGSCombatImpactEvent&,
                                              BSTEventSource<BGSCombatImpactEvent>*);
};

// src: PC_PDB_2019 0x140d19770
BSEventNotifyControl BGSImpactManager::ProcessEvent(const BGSCombatImpactEvent& aEvt,
                                                    BSTEventSource<BGSCombatImpactEvent>*)
{
    ActorRef spaggressor(aEvt.hitData->aggressor);
    ActorRef sptarget(aEvt.hitData->target);
    if (spaggressor.actor && sptarget.actor)
    {
        BGSImpactDataSet* impactSet = 0;
        BGSMaterialType* material;
        if (aEvt.hitData->HasFlag(0))
        {
            if (aEvt.hitData->HasFlag(1))
            {
                ImpactActor* target = sptarget.get();
                Weapon weapon = target->FUN_140dffd00(target->FUN_140dffdd0(nullptr));
                material = blockMaterial(weapon);
            }
            else
            {
                auto shield = sptarget->FUN_140e00200();
                if (shield.object)
                    material = blockMaterial(shield);
                else if (sptarget->pRace)
                {
                    ImpactActor* target = sptarget.get();
                    int limb = aEvt.hitData->damagedLimb;
                    material =
                        FUN_1406039a0((*reinterpret_cast<ActorDispatch**>(target))->getRace(target), limb);
                }
                else
                {
                    material = 0;
                }
            }
            Weapon weapon(aEvt.hitData->weapon.object ? aEvt.hitData->weapon : spaggressor->FUN_140dffd80());
            if (aEvt.hitData->HasFlag(15))
            {
                auto shield = spaggressor->FUN_140e00200();
                impactSet = shield.object ? bashImpact(shield) : bashImpact(weapon);
            }
            else
                impactSet = weaponImpact(weapon);
        }
        else if (aEvt.hitData->HasFlag(15))
        {
            auto melee = sptarget->FUN_140dffd20();
            if (aEvt.hitData->HasFlag(16) && melee.object)
                material = blockMaterial(melee);
            else
                material = FUN_140d716f0(sptarget.actor, aEvt.hitData->damagedLimb);
            auto shield = spaggressor->FUN_140e00200();
            if (shield.object)
            {
                const BGSBlockBashData* bash = blockData(shield);
                if (bash)
                    impactSet = bash->impactDataSet;
            }
            else
            {
                Weapon weapon(aEvt.hitData->weapon.object
                                  ? aEvt.hitData->weapon
                                  : spaggressor->FUN_140dffd00(spaggressor->FUN_140dffdd0(nullptr)));
                if (weapon.object)
                {
                    const BGSBlockBashData* bash = blockData(weapon);
                    if (bash)
                        impactSet = bash->impactDataSet;
                }
            }
        }
        else
        {
            material = FUN_140d716f0(sptarget.actor, aEvt.hitData->damagedLimb);
            Weapon weapon(aEvt.hitData->weapon.object ? aEvt.hitData->weapon : spaggressor->FUN_140dffd80());
            unsigned char type = static_cast<TESObjectWEAP*>(weapon.object)->weaponType;
            if ((type == 7 || type == 9) && !aEvt.hitData->ammo)
                impactSet = bashImpact(weapon);
            else
                impactSet = weaponImpact(weapon);
        }
        if (material && impactSet)
        {
            BGSImpactData* impact = FUN_1404acde0(impactSet, material);
            if (impact)
            {
                bool second = sptarget.actor == DAT_1459d6fd0 && impact->sound2;
                NiPoint3 hitLocation(aEvt.hitData->hitLocation);
                ImpactSoundDebugData debugData;
                PlayImpactDataSounds(ImpactSoundData(*impact, hitLocation, second), debugData);
            }
        }
    }
    return kContinue;
}
}   // namespace f4m_140d19770
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
