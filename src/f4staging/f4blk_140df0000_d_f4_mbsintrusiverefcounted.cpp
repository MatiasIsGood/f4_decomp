// src/f4staging/f4blk_140df0000_d_f4_mbsintrusiverefcounted.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "TESForm.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSFixedString.h"

// @f4 0x140dfd310
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
namespace f4m_140dfd310 {
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

class BGSEquipIndex {
public:
    unsigned int value;
};

class BGSEquipSlot;
class AIProcess;
class CombatController;
class TESObjectWEAP;
template<class T> class BGSObjectInstanceT;

// The shared Actor.h has no ReloadWeapon member and no virtual table, so the class is declared here with the
// fields this function reads at their PDB offsets.
class Actor {
public:
    virtual bool ReloadWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);

    unsigned char pad_008[0x2f8];
    AIProcess* pCurrentProcess;           // 0x300
    unsigned char pad_308[0x20];
    CombatController* pCombatController;  // 0x328
};
class BGSInventoryItem;
class TESBoundObject : public TESForm {};

class TESAmmo : public TESBoundObject {
public:
    unsigned char pad_0020[0x148];
    unsigned int charge;
};

class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* base, TBO_InstanceData* data);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = instanceData;
        if (data && !data->DecRef())
            delete data;
    }

    TESForm* object;
    TBO_InstanceData* instanceData;
};

class TESObjectWEAP : public TESBoundObject {
public:
    struct InstanceData : TBO_InstanceData {
        unsigned char pad_0010[0x58];
        TESAmmo* ammo;
        unsigned char pad_0070[0xa0];
        unsigned int flags;
        unsigned char pad_0114[0x1c];
        unsigned short capacity;
    };
    unsigned char pad_0020[0x178];
    InstanceData weaponData;
};

template<class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    T* GetObject() const { return static_cast<T*>(object); }
    const typename T::InstanceData* GetInstanceData() const
    {
        return static_cast<const typename T::InstanceData*>(instanceData);
    }

    TESAmmo* GetAmmo() const
    {
        return GetInstanceData() ? GetInstanceData()->ammo : GetObject()->weaponData.ammo;
    }

    unsigned short GetCapacity() const
    {
        return GetInstanceData() ? GetInstanceData()->capacity : GetObject()->weaponData.capacity;
    }

    bool IsSingleReload() const
    {
        if (GetInstanceData())
            return (GetInstanceData()->flags & 8) != 0;
        return (GetObject()->weaponData.flags & 8) != 0;
    }
};
typedef BGSObjectInstanceT<TESObjectWEAP> Weapon;

class BGSEntryPoint {
public:
    enum ENTRY_POINT { kModifyAmmoCharge = 125 };
    static bool HandleEntryPoint(ENTRY_POINT entry, Actor* actor, ...);
};

class ActorEquipManager {
public:
    bool UnequipObject(Actor*, const BGSObjectInstance&, unsigned int, const BGSEquipSlot*,
                       unsigned int, bool, bool, bool, bool, const BGSEquipSlot*);
    bool EquipObject(Actor*, const BGSObjectInstance&, unsigned int, unsigned int,
                     const BGSEquipSlot*, bool, bool, bool, bool, bool);
};

class CombatController {
public:
    void Disarmed(Actor*);
};

namespace ActorSounds {
    void RefreshWeaponIdleSound(const Actor&, const Weapon&, BGSEquipIndex);
}

enum BIPED_OBJECT { kWeapon = 41 };

class BipedAnim : public BSIntrusiveRefCounted {
public:
    ~BipedAnim();
    static void operator delete(void* address) { MemoryManager::Instance().Deallocate(address, false); }
    bool SetBipObjectGraphVar(BIPED_OBJECT, const BSFixedString&, int);
};

// Intrusive smart pointer: a copy retains, the destructor releases and deletes at zero.
template<class T> struct BSTSmartPointerIntrusiveRefCount;
template<class T, template<class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
    }
    ~BSTSmartPointer()
    {
        T* target = pPtr;
        if (target && !target->DecRef())
            delete target;
    }

    T* pPtr;
};

typedef BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> BipedPointer;

static inline const BipedPointer& GetBiped(const Actor* actor, bool firstPerson)
{
    typedef const BipedPointer& (*GetBipedFn)(const Actor*, bool);
    struct BipedVTable {
        void* other[161];
        GetBipedFn GetBiped;
    };
    return (*reinterpret_cast<const BipedVTable* const*>(actor))->GetBiped(actor, firstPerson);
}

// The game passes a lambda that captures these four locals by reference to
// BGSInventoryItem::ForEachStack<lambda> (PC_PDB_2019 0x140e0c3d0, parameter arFunctor). The lambda's generated
// name cannot be bound, so a struct with the same layout stands in for the closure.
struct AmmoStackVisitor {
    float& maxCharge;
    unsigned int& best;
    unsigned int& current;
    unsigned int& equipped;
};

extern "C" {
    extern ActorEquipManager* DAT_1459d75c8;
    extern const BSFixedString DAT_1458d5338;

    // The shared class declarations omit these members.
    TESAmmo* Actor_GetCurrentAmmo_FUN_140db4ea0(const Actor*, BGSEquipIndex);
    bool Actor_EquipAmmo_FUN_140dfdf90(Actor*, BGSEquipIndex);
    bool Actor_ShouldUseAmmo_FUN_140dfde80(Actor*, const Weapon&);
    const BGSInventoryItem* TESObjectREFR_GetInventoryItem_FUN_1403fdf70(const Actor*, const TESBoundObject*);
    unsigned int TESObjectREFR_GetInventoryObjectCount_FUN_1403fb480(const Actor*, const TESBoundObject*);
    // The unused trailing int in the original declaration is absent at this call site.
    unsigned int AIProcess_GetCurrentAmmoCount_FUN_140e70580(const AIProcess*, BGSEquipIndex);
    void AIProcess_SetCurrentAmmoCount_FUN_140e70850(AIProcess*, BGSEquipIndex, unsigned int);
    void AIProcess_SetCurrentAmmo_FUN_140e705d0(AIProcess*, BGSEquipIndex, TESAmmo*);
    int BGSInventoryItem_ForEachStack_FUN_140e0c3d0(const BGSInventoryItem*, const AmmoStackVisitor&);
}

// src: PC_PDB_2019 0x140dfd310
bool Actor::ReloadWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex)
{
    // One exit: the result stays false unless the weapon, its ammunition and the process all exist.
    bool loaded = false;
    if (arWeapon.GetObject() && arWeapon.GetAmmo()) {
        AIProcess* process = pCurrentProcess;
        if (process) {
            TESAmmo* ammo = Actor_GetCurrentAmmo_FUN_140db4ea0(this, aEquipIndex);
            if (!ammo && Actor_EquipAmmo_FUN_140dfdf90(this, aEquipIndex))
                ammo = arWeapon.GetAmmo();

            // Charge is tracked per stack. Switch to the fullest stack before calculating the shot count.
            float fmaxAmmoHealth = 0.0f;
            bool charged = ammo && ammo->charge > 0;
            if (charged) {
                if (const BGSInventoryItem* item = TESObjectREFR_GetInventoryItem_FUN_1403fdf70(this, ammo)) {
                    unsigned int uimaxHealthStackID = 0;
                    unsigned int uicurrentStackID = 0;
                    unsigned int uiequippedStackID = ~0u;
                    AmmoStackVisitor visitor = {fmaxAmmoHealth, uimaxHealthStackID, uicurrentStackID, uiequippedStackID};
                    BGSInventoryItem_ForEachStack_FUN_140e0c3d0(item, visitor);
                    if (uiequippedStackID != uimaxHealthStackID) {
                        // Q14: Release each instance before constructing the next one.
                        {
                            BGSObjectInstance oldStack(ammo, 0);
                            DAT_1459d75c8->UnequipObject(this, oldStack, 1, 0, uiequippedStackID,
                                                         false, false, true, false, 0);
                        }
                        {
                            BGSObjectInstance newStack(ammo, 0);
                            DAT_1459d75c8->EquipObject(this, newStack, uimaxHealthStackID, 1, 0,
                                                       false, false, true, false, false);
                        }
                    }
                }
            }

            // A weapon with no capacity limit uses the available inventory count.
            const unsigned int capacity = arWeapon.GetCapacity() ? arWeapon.GetCapacity() : ~0u;
            unsigned int count = capacity;
            if (Actor_ShouldUseAmmo_FUN_140dfde80(this, arWeapon)) {
                if (charged) {
                    float fammoHealthMult = 1.0f;
                    BGSObjectInstance ammoInstance(ammo, 0);
                    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModifyAmmoCharge, this, &ammoInstance, &fammoHealthMult);
                    count = static_cast<unsigned int>(fammoHealthMult * fmaxAmmoHealth * (ammo ? ammo->charge : 0.0f));
                } else {
                    count = TESObjectREFR_GetInventoryObjectCount_FUN_1403fb480(this, ammo);
                }
            } else if (capacity == ~0u) {
                count = TESObjectREFR_GetInventoryObjectCount_FUN_1403fb480(this, ammo);
            }

            if (arWeapon.IsSingleReload()) {
                const unsigned int next = AIProcess_GetCurrentAmmoCount_FUN_140e70580(process, aEquipIndex) + 1;
                count = next < count ? next : count;
                count = capacity < count ? capacity : count;
            } else {
                count = capacity < count ? capacity : count;
            }
            AIProcess_SetCurrentAmmoCount_FUN_140e70850(process, aEquipIndex, count);
            loaded = count != 0;

            // Publish the loaded count to the third- and first-person weapon graphs.
        BipedPointer third(GetBiped(this, false));
            BipedPointer first(GetBiped(this, true));
            if (third.pPtr)
                third.pPtr->SetBipObjectGraphVar(kWeapon, DAT_1458d5338, count);
            if (first.pPtr && first.pPtr != third.pPtr)
                first.pPtr->SetBipObjectGraphVar(kWeapon, DAT_1458d5338, count);

            if (arWeapon.IsSingleReload())
                ActorSounds::RefreshWeaponIdleSound(*this, arWeapon, aEquipIndex);

            if (!loaded) {
                {
                    BGSObjectInstance empty(ammo, 0);
                    DAT_1459d75c8->UnequipObject(this, empty, 1, 0, ~0u,
                                                 false, false, true, false, 0);
                }
                AIProcess_SetCurrentAmmo_FUN_140e705d0(process, aEquipIndex, 0);
                if (pCombatController)
                    pCombatController->Disarmed(0);
            }
        }
    }
    return loaded;
}
}   // namespace f4m_140dfd310
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
