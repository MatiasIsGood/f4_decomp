// src/f4staging/f4blk_140df0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140df79c0
namespace f4m_140df79c0 {
// src: PC_PDB_2019 0x140df79c0
// Actor::WeapReloadSpeedModifiedCallback (Game/AI/Actor_ActorValueOwner.cpp): when the reload-speed actor value
// changes, scales it by the current weapon's reload speed and hands it to every animation graph of the actor.

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>; the count is at +8)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (TBO_InstanceData : BSIntrusiveRefCounted)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long uiRefCount;   // 08
};

// src: PC_PDB_2019 (TESObjectWEAP, only the reload speed)
class TESObjectWEAP
{
public:
    // src: PC_PDB_2019 (TESObjectWEAP::InstanceData)
    class InstanceData : public TBO_InstanceData
    {
    public:
        char pad10[0xc4 - 0x10];
        float fReloadSpeed;   // c4
    };

    char pad00[0x198];
    InstanceData weaponData;   // 198
};

// src: PC_PDB_2019 (BGSObjectInstanceT<T>: a form and its instance data)
template <class T>
class BGSObjectInstanceT
{
public:
    T* pObject;                                       // 00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;   // 08
};

// src: PC_PDB_2019
class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

extern BGSEquipIndex DAT_1458e2998;   // the default (right hand) equip index

class ActorValueInfo;

// The lambda the callback hands to every graph: it captures the new reload speed.
struct ReloadSpeedGraphFunctor140df79c0
{
    float* pfReloadSpeed;
};

// src: PC_PDB_2019 (BSAnimationGraphManager, reduced)
class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager();

    // ForEachAnimationGraph<lambda const>
    void FUN_140dfb4f0(const ReloadSpeedGraphFunctor140df79c0& arFunctor);

    volatile long uiRefCount;   // 08
};

// src: PC_PDB_2019 (IAnimationGraphManagerHolder; slot order from CommonLibF4)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(bool);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const;
};

// src: PC_PDB_2019 (TESForm .. the bases of TESObjectREFR before IAnimationGraphManagerHolder at +0x48)
class TESObjectREFRBases
{
public:
    virtual ~TESObjectREFRBases();

    char pad08[0x48 - 0x08];
};

// src: PC_PDB_2019 (Actor, reduced)
class Actor : public TESObjectREFRBases, public IAnimationGraphManagerHolder
{
public:
    static void WeapReloadSpeedModifiedCallback(Actor* apActor, const ActorValueInfo&, float afOriginalValue, float afDelta,
        Actor*);
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
};

void Actor::WeapReloadSpeedModifiedCallback(Actor* apActor, const ActorValueInfo&, float afOriginalValue, float afDelta,
    Actor*)
{
    float freloadSpeed = afOriginalValue + 1.0f + afDelta;
    BGSObjectInstanceT<TESObjectWEAP> weapon = apActor->GetCurrentWeapon(DAT_1458e2998);
    if (weapon.pObject)
    {
        TESObjectWEAP::InstanceData* pData = static_cast<TESObjectWEAP::InstanceData*>(weapon.spInstanceData.get());
        float fWeaponSpeed = pData ? pData->fReloadSpeed : weapon.pObject->weaponData.fReloadSpeed;
        freloadSpeed *= fWeaponSpeed;
    }
    ReloadSpeedGraphFunctor140df79c0 functor = { &freloadSpeed };
    BSTSmartPointer<BSAnimationGraphManager> spManager;
    if (apActor->GetAnimationGraphManagerImpl(spManager))
        spManager->FUN_140dfb4f0(functor);
}
}   // namespace f4m_140df79c0
