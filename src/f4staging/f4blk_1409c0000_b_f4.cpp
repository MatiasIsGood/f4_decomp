// src/f4staging/f4blk_1409c0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"

// @f4 0x1409cb1f0
namespace f4m_1409cb1f0 {
// src: PC_PDB_2019 0x1409cb1f0
extern unsigned DAT_1438cce04;
struct Handle {
    unsigned id;
    Handle() : id(DAT_1438cce04) {}
    Handle(const Handle& other) : id(other.id) {}
};
struct Process { Handle FUN_140e753a0(); };
class Actor { public: char actorState[0x300]; Process* process; };
struct Form { virtual ~Form(); char formState[24]; };
struct RefBase {
    virtual ~RefBase(); virtual void DeleteThis();
    volatile long count;
    void Release() { if ((_InterlockedDecrement(&count)&1023)==0) DeleteThis(); }
};
struct KeywordInterface { virtual ~KeywordInterface(); virtual bool HasKeyword(void*, unsigned); };
struct Furniture : Form, RefBase { char referenceState[32]; KeywordInterface keywords; };
struct FurniturePtr {
    Furniture* value;
    ~FurniturePtr() { if (value) value->Release(); }
};
bool FUN_14000ab60(Handle*,Furniture**);
void* FUN_1401e29d0();
namespace PowerArmor {
bool OccupiedFurnitureIsPowerArmor(Actor& actor) {
    Handle current(actor.process ? Handle(actor.process->FUN_140e753a0()) : Handle());
    Furniture* raw = 0;
    FUN_14000ab60(&current,&raw);
    FurniturePtr furniture = {raw};
    if (furniture.value) {
        void* keyword = FUN_1401e29d0();
        if (furniture.value->keywords.HasKeyword(keyword,0)) return true;
    }
    return false;
}
}
}   // namespace f4m_1409cb1f0

// @f4 0x1409cbc40
namespace f4m_1409cbc40 {
class ActorValueInfo;
class AlchemyItem;
class BGSEquipSlot;
class TESAmmo;

class BSIntrusiveRefCounted
{
public:
    unsigned int DecRef() const { return _InterlockedDecrement(&lRefCount); }

    mutable volatile long lRefCount;
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && pObject->DecRef() == 0)
            delete pObject;
    }

    T* pPtr;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData = 0)
        : BGSObjectInstance(apObject, apInstanceData)
    {}
};

class BGSEquipIndex
{
public:
    uint32_t uiIndex;
};

class ActorValueOwner
{
public:
    enum Modifier
    {
        kDamage = 2
    };

    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arValue) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arValue) const;
    virtual float GetBaseActorValue(const ActorValueInfo& arValue) const;
    virtual void SetBaseActorValue(const ActorValueInfo& arValue, float afValue);
    virtual void ModBaseActorValue(const ActorValueInfo& arValue, float afAmount);
    virtual void ModActorValue(Modifier aeModifier, const ActorValueInfo& arValue, float afAmount);
};

class TESObjectREFR : public TESForm
{
public:
    char pad020[0x58 - sizeof(TESForm)];
    ActorValueOwner ValueOwner;
};

class TESObjectWEAP : public TESForm
{
public:
    static void Fire(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, TESObjectREFR* apShooter,
                     BGSEquipIndex aEquipIndex, TESAmmo* apAmmo, AlchemyItem* apPoison);

    char pad020[0x200 - sizeof(TESForm)];
    TESAmmo* pAmmo;
};

class Actor : public TESObjectREFR
{
public:
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) const;
};

class ActorEquipManager
{
public:
    bool EquipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiEquipIndex,
                     unsigned int auiCount, const BGSEquipSlot* apSlot, bool abQueue, bool abForce,
                     bool abPlaySounds, bool abApplyNow, bool abLocked);
    bool UnequipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiCount,
                       const BGSEquipSlot* apSlot, unsigned int auiEquipIndex, bool abQueue, bool abForce,
                       bool abPlaySounds, bool abApplyNow, const BGSEquipSlot* apReplacementSlot);
};

class ActorValue
{
public:
    char pad000[0x190];
    ActorValueInfo* pPowerArmorBattery;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

extern ActorEquipManager* DAT_1459d75c8;

namespace FusionCoreEjected
{
    void NotifyOfFusionCoreEjected();
}

namespace PowerArmor
{
    TESObjectWEAP* GetFusionCoreLaunchWeapon();
}

// src: PC_PDB_2019 0x1409cbc40
namespace PowerArmor
{
    void FireFusionCore(Actor& arWearer)
    {
        TESObjectWEAP* pWeapon = GetFusionCoreLaunchWeapon();
        if (!pWeapon)
            return;

        TESAmmo* pAmmo = pWeapon->pAmmo;
        DAT_1459d75c8->EquipObject(&arWearer, BGSObjectInstanceT<TESObjectWEAP>(pWeapon),
                                  0, 1, 0, false, false, false, false, false);
        TESObjectWEAP::Fire(BGSObjectInstanceT<TESObjectWEAP>(pWeapon), &arWearer,
                            arWearer.GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>(pWeapon)),
                            pAmmo, 0);

        const ActorValueInfo& rBattery = *BSTSingletonImplicit<ActorValue>::QInstance().pPowerArmorBattery;
        const ActorValueInfo& rDamageValue = *BSTSingletonImplicit<ActorValue>::QInstance().pPowerArmorBattery;
        arWearer.ValueOwner.ModActorValue(ActorValueOwner::kDamage, rDamageValue,
                                         -arWearer.ValueOwner.GetActorValue(rBattery));

        DAT_1459d75c8->UnequipObject(&arWearer, BGSObjectInstanceT<TESObjectWEAP>(pWeapon),
                                    1, 0, static_cast<unsigned int>(-1), false, false, false, false, 0);
        FusionCoreEjected::NotifyOfFusionCoreEjected();
    }
}
}   // namespace f4m_1409cbc40
