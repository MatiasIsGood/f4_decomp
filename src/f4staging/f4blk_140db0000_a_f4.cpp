// src/f4staging/f4blk_140db0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "ActorValueOwner.h"
#include <intrin.h>

// @f4 0x140dba9e0
namespace f4m_140dba9e0 {
// Actor::InitDefaultWornImpl: gives an actor its default outfit, far skin and best weapons.

class Actor;
class BGSEquipSlot;
class BGSOutfit;
class TESAmmo;
class TESObjectWEAP;

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (the enum name); its one enumerator is a stand-in for the value the weapon search below passes
enum COMBAT_WEAPON_TYPE
{
    COMBAT_WEAPON_TYPE_7 = 7,
};

// src: modding community (WEAPON_TYPE values)
enum WEAPON_TYPE
{
    WEAPON_TYPE_ONE_HAND_SWORD = 1,
    WEAPON_TYPE_TWO_HAND_SWORD = 5,
    WEAPON_TYPE_TWO_HAND_AXE = 6,
    WEAPON_TYPE_BOW = 7,
    WEAPON_TYPE_GUN = 9,
    WEAPON_TYPE_GRENADE = 10,
};

// src: modding community (RESET_3D_FLAGS values)
enum RESET_3D_FLAGS
{
    RESET_3D_DONT_ADD_OUTFIT = 0x200,
};

// src: modding community (PROCESS_TYPE values)
enum PROCESS_TYPE
{
    PROCESS_TYPE_NONE = -1,
    PROCESS_TYPE_HIGH = 0,
};

// src: modding community (the inventory bit of a reference's change flags)
enum
{
    CHANGE_REFR_INVENTORY = 0x20,
};

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    void IncRef() { _InterlockedIncrement(&iRefCount); }
    long DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;
};

// src: PC_PDB_2019 (BSTSmartPointer with the intrusive reference count)
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
    {
        T* pNew = arOther.pObject;
        if (pNew)
            pNew->IncRef();
    }
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && pOld->DecRef() == 0)
            delete pOld;
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (BGSEquipIndex, 4 bytes)
class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

// src: PC_PDB_2019 (BGSChangeFlags, 4 bytes)
struct BGSChangeFlags
{
    BGSChangeFlags(unsigned int auiFlags) : uiFlags(auiFlags) {}

    unsigned int uiFlags;
};

// src: PC_PDB_2019 (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Calls the functor for each item until it asks to stop.
    template <class F>
    void ForEach(F& arFunctor) const
    {
        const_iterator it = begin();
        // Q14: the functor is called through a by-reference closure, which keeps the iterator in memory as the game does.
        auto visit = [&]() { return arFunctor(*it); };
        for (const_iterator itEnd = end(); it != itEnd; ++it)
        {
            if (visit() != BSContainer::Continue)
                break;
        }
    }
};

// src: PC_PDB_2019 (TBO_InstanceData: its reference count at 0x8)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: PC_PDB_2019 (TESBoundObject, 0x68 bytes)
class TESBoundObject : public TESForm
{
public:
    char cBoundData[0x48];
};

// The lambda the function hands to the instance data's object list: it equips each object (its body is the ForEach
// instance below).
struct lambda_168a5c8fba40805c2e3f00e60e57a9cb
{
    explicit lambda_168a5c8fba40805c2e3f00e60e57a9cb(Actor* apActor) : pActor(apActor) {}

    Actor* pActor;
};

void FUN_140dd1cc0(const BSTArray<TESBoundObject*>& arObjects, const lambda_168a5c8fba40805c2e3f00e60e57a9cb& arFunctor);   // BSTArray<TESBoundObject*>::ForEach<lambda>

// The instance data an actor's extra list holds: a list of objects to equip at 0x10.   src: reasoned (stand-in name)
class ActorInstanceData : public TBO_InstanceData
{
public:
    BSTArray<TESBoundObject*>* pObjects;
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    ~ExtraDataList();
    TBO_InstanceData* GetInstanceData() const;
};

// src: PC_PDB_2019 (BGSObjectInstance, 16 bytes)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance(const BGSObjectInstance& arOther);
    BGSObjectInstance& operator=(const BGSObjectInstance& arOther);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

// src: PC_PDB_2019 (BGSObjectInstanceT)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT() : BGSObjectInstance(0, 0) {}
    T* GetObject() const { return static_cast<T*>(pObject); }
};

// src: PC_PDB_2019 (TESAmmo)
class TESAmmo : public TESBoundObject
{
};

// src: PC_PDB_2019 (TESObjectARMO)
class TESObjectARMO : public TESBoundObject
{
};

// src: PC_PDB_2019 (TESObjectWEAP: its weapon type at 0x2cf)
class TESObjectWEAP : public TESBoundObject
{
public:
    char cWeaponData[0x2cf - 0x68];
    char cType;
};

// src: PC_PDB_2019 (BGSOutfit: its items at 0x20)
class BGSOutfit : public TESForm
{
public:
    BSTArray<TESForm*> OutfitItemA;
};

// src: PC_PDB_2019 (TESActorBaseData)
class TESActorBaseData
{
public:
    unsigned short GetLevel() const;
};

// src: PC_PDB_2019 (TESNPC: actor data at 0x68, geared-up weapon limit at 0x23e, far skin at 0x2a0, outfit at 0x2b0)
class TESNPC : public TESBoundObject
{
public:
    TESActorBaseData actorData;
    char cActorBase[0x23e - 0x69];
    unsigned char ucGearedUpWeapons;
    char cHead[0x2a0 - 0x23f];
    TESObjectARMO* pFarSkin;
    char cPowerArmorFurniture[0x2b0 - 0x2a8];
    BGSOutfit* pDefOutfit;
};

// The reference's interfaces between the form and the actor value owner.
class TESObjectREFRInterfaces
{
public:
    virtual ~TESObjectREFRInterfaces();

    char cInterfaces[0x30];
};

// src: PC_PDB_2019 (TESObjectREFR, 0x110 bytes: its base object at 0xe0, its extra data at 0x100)
class TESObjectREFR : public TESForm, public TESObjectREFRInterfaces, public ActorValueOwner
{
public:
    // src: PC_PDB_2019 (TESObjectREFR::AddOutfitFunctor)
    class AddOutfitFunctor
    {
    public:
        AddOutfitFunctor(TESObjectREFR* apRef, BGSOutfit* apOutfit, unsigned short ausLevel) : pRef(apRef), pOutfit(apOutfit), usLevel(ausLevel) {}
        BSContainer::ForEachResult operator()(TESForm* apForm);

        TESObjectREFR* pRef;
        BGSOutfit* pOutfit;
        unsigned short usLevel;
    };

    virtual void unresolved_vfunc_74(); virtual void unresolved_vfunc_75(); virtual void unresolved_vfunc_76(); virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78(); virtual void unresolved_vfunc_79(); virtual void unresolved_vfunc_80(); virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82(); virtual void unresolved_vfunc_83(); virtual void unresolved_vfunc_84(); virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86(); virtual void unresolved_vfunc_87(); virtual void unresolved_vfunc_88(); virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90(); virtual void unresolved_vfunc_91(); virtual void unresolved_vfunc_92(); virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94(); virtual void unresolved_vfunc_95(); virtual void unresolved_vfunc_96(); virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98(); virtual void unresolved_vfunc_99(); virtual void unresolved_vfunc_100(); virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102(); virtual void unresolved_vfunc_103(); virtual void unresolved_vfunc_104(); virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106(); virtual void unresolved_vfunc_107(); virtual void unresolved_vfunc_108(); virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    // slot 111 (+0x378)   src: modding community (name); the parameters are reasoned from the calls
    virtual void AddWornItem(TESBoundObject* apObject, BSTSmartPointer<ExtraDataList> aspExtra, int aiNumber, bool abForceEquip, BGSEquipIndex aEquipIndex);
    virtual void unresolved_vfunc_112(); virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114(); virtual void unresolved_vfunc_115(); virtual void unresolved_vfunc_116();
    // slot 117 (+0x3a8): called before the worn items are set up again   src: reasoned (name)
    virtual void RemoveAllObjectsWorn();
    virtual void unresolved_vfunc_118(); virtual void unresolved_vfunc_119(); virtual void unresolved_vfunc_120(); virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122(); virtual void unresolved_vfunc_123(); virtual void unresolved_vfunc_124(); virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126(); virtual void unresolved_vfunc_127(); virtual void unresolved_vfunc_128(); virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130(); virtual void unresolved_vfunc_131(); virtual void unresolved_vfunc_132(); virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134(); virtual void unresolved_vfunc_135(); virtual void unresolved_vfunc_136(); virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138(); virtual void unresolved_vfunc_139(); virtual void unresolved_vfunc_140(); virtual void unresolved_vfunc_141();
    virtual void unresolved_vfunc_142(); virtual void unresolved_vfunc_143(); virtual void unresolved_vfunc_144(); virtual void unresolved_vfunc_145();
    virtual void unresolved_vfunc_146(); virtual void unresolved_vfunc_147(); virtual void unresolved_vfunc_148(); virtual void unresolved_vfunc_149();
    virtual void unresolved_vfunc_150(); virtual void unresolved_vfunc_151(); virtual void unresolved_vfunc_152(); virtual void unresolved_vfunc_153();
    virtual void unresolved_vfunc_154(); virtual void unresolved_vfunc_155(); virtual void unresolved_vfunc_156(); virtual void unresolved_vfunc_157();
    virtual void unresolved_vfunc_158(); virtual void unresolved_vfunc_159(); virtual void unresolved_vfunc_160(); virtual void unresolved_vfunc_161();
    virtual void unresolved_vfunc_162();
    virtual void unresolved_vfunc_163(); virtual void unresolved_vfunc_164(); virtual void unresolved_vfunc_165(); virtual void unresolved_vfunc_166();
    virtual void unresolved_vfunc_167(); virtual void unresolved_vfunc_168(); virtual void unresolved_vfunc_169(); virtual void unresolved_vfunc_170();
    virtual void unresolved_vfunc_171(); virtual void unresolved_vfunc_172(); virtual void unresolved_vfunc_173(); virtual void unresolved_vfunc_174();
    virtual void unresolved_vfunc_175(); virtual void unresolved_vfunc_176(); virtual void unresolved_vfunc_177(); virtual void unresolved_vfunc_178();
    virtual void unresolved_vfunc_179(); virtual void unresolved_vfunc_180(); virtual void unresolved_vfunc_181(); virtual void unresolved_vfunc_182();
    virtual void unresolved_vfunc_183(); virtual void unresolved_vfunc_184(); virtual void unresolved_vfunc_185(); virtual void unresolved_vfunc_186();
    virtual void unresolved_vfunc_187(); virtual void unresolved_vfunc_188(); virtual void unresolved_vfunc_189(); virtual void unresolved_vfunc_190();
    virtual void unresolved_vfunc_191();
    virtual bool IsDead(bool abNotEssential) const;   // slot 192 (+0x600)

    bool MakeInventoryChanges();
    bool HasOutfitItems(BGSOutfit* apOutfit);
    void AddWornOutfit(BGSOutfit* apOutfit, bool abForceUpdate);
    BGSObjectInstanceT<TESObjectWEAP> GetBestWeapon(COMBAT_WEAPON_TYPE aeCombatType, WEAPON_TYPE aeType, bool abCheckAmmo, float* apfValue) const;
    bool WearingObject(TESBoundObject* apObject, unsigned int* apuiStackID) const;
    TESAmmo* GetBestAmmo(unsigned int* apuiStackID) const;
    unsigned int GetInventoryObjectCount(const TESBoundObject* apObject) const;
    unsigned int GetInventoryItemStack(const BGSObjectInstance& arObject) const;

    char cRefData[0xe0 - 0x60];
    TESNPC* pObjectReference;
    char cRefLocation[0x100 - 0xe8];
    BSTSmartPointer<ExtraDataList> spExtraList;
    char cRefTail[0x110 - 0x108];
};

// src: PC_PDB_2019 (MagicTarget, 0x18 bytes)
class MagicTarget
{
public:
    virtual ~MagicTarget();

    void* pPostUpdateDispelList;
    unsigned char ucFlags;
};

// src: PC_PDB_2019 (AIProcess: its process level at 0xdf)
class AIProcess
{
public:
    void ClearEquippedItems(Actor* apActor);
    bool Get3DUpdateFlag(RESET_3D_FLAGS aeFlag) const;
    bool FUN_140e48330() const;   // AIProcess::QFarGeometry
    char cProcessData[0xdf];
    unsigned char ucProcessLevel;
};

// src: PC_PDB_2019 (BGSSaveLoadGame)
class BGSSaveLoadGame
{
public:
    bool GetChange(TESForm* apForm, BGSChangeFlags aFlags);
};

// src: PC_PDB_2019 (ActorEquipManager)
class ActorEquipManager
{
public:
    bool EquipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiStackID, unsigned int auiNumber, const BGSEquipSlot* apSlot,
                     bool abQueueEquip, bool abForceEquip, bool abPlaySounds, bool abApplyNow, bool abLocked);
};

namespace PowerArmor
{
    bool QActorInPowerArmor(const Actor& arActor);
    void ReEquipArmor(Actor& arActor);
}

// src: PC_PDB_2019 (Actor: magic target at 0x110, process at 0x300)
class Actor : public TESObjectREFR, public MagicTarget
{
public:
    char cActorHead[0x300 - 0x128];
    AIProcess* pCurrentProcess;

    // The process level, or none without a process.   src: reasoned (helper name)
    int GetProcessLevel() const { return pCurrentProcess ? pCurrentProcess->ucProcessLevel : PROCESS_TYPE_NONE; }

protected:
    virtual void InitDefaultWornImpl(bool abWeapon, bool abAllowChanges);
};

extern __declspec(thread) unsigned int DAT_146a8c8bc;   // per-thread flag word; this function holds bit 0 set while changes are not allowed
extern BGSSaveLoadGame* DAT_145a73360;                   // BGSSaveLoadGame::pSaveLoadGame
extern BGSEquipIndex DAT_1458e2998;                      // the default equip index
extern ActorEquipManager* DAT_1459d75c8;                 // ActorEquipManager::pinstanceS
extern Actor* DAT_1459d6fd0;                             // the player
extern bool DAT_1437154d8;                               // when set, an actor gears up with one weapon only

// src: PC_PDB_2019 0x140dba9e0
void Actor::InitDefaultWornImpl(bool abWeapon, bool abAllowChanges)
{
    bool add = true;
    if (!abAllowChanges)
    {
        add = (DAT_146a8c8bc & 1) == 0;
        DAT_146a8c8bc |= 1;
    }

    RemoveAllObjectsWorn();
    if (pCurrentProcess)
        pCurrentProcess->ClearEquippedItems(this);
    MakeInventoryChanges();

    TESNPC* pnpc = pObjectReference;
    if (pnpc)
    {
        BGSOutfit* poutfit = pnpc->pDefOutfit;
        if (poutfit)
        {
            if (!HasOutfitItems(poutfit) && !(IsDead(false) && DAT_145a73360->GetChange(this, CHANGE_REFR_INVENTORY))
                && !pCurrentProcess->Get3DUpdateFlag(RESET_3D_DONT_ADD_OUTFIT))
            {
                AddOutfitFunctor addOutfit(this, poutfit, pObjectReference->actorData.GetLevel());
                poutfit->OutfitItemA.ForEach(addOutfit);
            }
            AddWornOutfit(poutfit, false);
        }

        if (PowerArmor::QActorInPowerArmor(*this))
            PowerArmor::ReEquipArmor(*this);

        if (GetProcessLevel() == PROCESS_TYPE_HIGH && pCurrentProcess->FUN_140e48330())
        {
            TESObjectARMO* pfarSkin = pnpc->pFarSkin;
            if (pfarSkin)
                AddWornItem(pfarSkin, BSTSmartPointer<ExtraDataList>(), 1, false, DAT_1458e2998);
        }

        if (abWeapon && !IsDead(true))
        {
            unsigned char ucgearedUpWeapons = pnpc->ucGearedUpWeapons;
            bool bequipped = false;
            BGSObjectInstanceT<TESObjectWEAP> bestWeapon[WEAPON_TYPE_GRENADE + 1];
            float fweaponValue[WEAPON_TYPE_GRENADE + 1];
            BGSObjectInstanceT<TESObjectWEAP> sortedBestWeapon[WEAPON_TYPE_GRENADE + 1];

            for (int i = WEAPON_TYPE_ONE_HAND_SWORD; i <= WEAPON_TYPE_GUN; ++i)
                bestWeapon[i] = GetBestWeapon(COMBAT_WEAPON_TYPE_7, static_cast<WEAPON_TYPE>(i), true, &fweaponValue[i]);

            // Of the two-handed sword and the two-handed axe only the better one stays.
            if (bestWeapon[WEAPON_TYPE_TWO_HAND_SWORD].pObject && bestWeapon[WEAPON_TYPE_TWO_HAND_AXE].pObject)
            {
                if (fweaponValue[WEAPON_TYPE_TWO_HAND_SWORD] > fweaponValue[WEAPON_TYPE_TWO_HAND_AXE])
                {
                    fweaponValue[WEAPON_TYPE_TWO_HAND_AXE] = 0.0f;
                    bestWeapon[WEAPON_TYPE_TWO_HAND_AXE] = BGSObjectInstanceT<TESObjectWEAP>();
                }
                else
                {
                    fweaponValue[WEAPON_TYPE_TWO_HAND_SWORD] = 0.0f;
                    bestWeapon[WEAPON_TYPE_TWO_HAND_SWORD] = BGSObjectInstanceT<TESObjectWEAP>();
                }
            }

            // Sorts the weapons by value, best first.
            for (int i = WEAPON_TYPE_ONE_HAND_SWORD; i <= WEAPON_TYPE_GUN; ++i)
            {
                float fbestValue = fweaponValue[i];
                int ibest = i;
                BGSObjectInstanceT<TESObjectWEAP> currentBest(bestWeapon[i]);
                for (int j = WEAPON_TYPE_ONE_HAND_SWORD; j <= WEAPON_TYPE_GUN; ++j)
                {
                    if (fweaponValue[j] > fbestValue)
                    {
                        ibest = j;
                        fbestValue = fweaponValue[j];
                        currentBest = bestWeapon[j];
                    }
                }
                sortedBestWeapon[i] = currentBest;
                fweaponValue[ibest] = 0.0f;
                bestWeapon[ibest] = BGSObjectInstanceT<TESObjectWEAP>();
            }

            if (DAT_1437154d8)
                ucgearedUpWeapons = 1;

            for (int i = WEAPON_TYPE_ONE_HAND_SWORD; i <= WEAPON_TYPE_GUN && ucgearedUpWeapons; ++i)
            {
                BGSObjectInstanceT<TESObjectWEAP>& rweapon = sortedBestWeapon[i];
                if (rweapon.GetObject() && !WearingObject(rweapon.GetObject(), 0))
                {
                    if (rweapon.GetObject()->cType == WEAPON_TYPE_BOW)
                    {
                        TESAmmo* pammo = GetBestAmmo(0);
                        if (pammo)
                            AddWornItem(pammo, BSTSmartPointer<ExtraDataList>(), GetInventoryObjectCount(pammo), false, DAT_1458e2998);
                    }

                    if (!bequipped)
                    {
                        ActorEquipManager* pequipManager = DAT_1459d75c8;
                        pequipManager->EquipObject(this, rweapon, GetInventoryItemStack(rweapon), GetInventoryObjectCount(rweapon.GetObject()), 0, false, false, false, false, false);
                        bequipped = true;
                        if (this == DAT_1459d6fd0)
                            break;
                    }
                    else
                    {
                        AddWornItem(rweapon.GetObject(), BSTSmartPointer<ExtraDataList>(), GetInventoryObjectCount(rweapon.GetObject()), false, DAT_1458e2998);
                    }
                    --ucgearedUpWeapons;
                }
            }
        }

        TBO_InstanceData* pinstanceData = spExtraList->GetInstanceData();
        if (pinstanceData)
        {
            BSTArray<TESBoundObject*>* pobjects = static_cast<ActorInstanceData*>(pinstanceData)->pObjects;
            if (pobjects)
            {
                lambda_168a5c8fba40805c2e3f00e60e57a9cb reEquip(this);
                FUN_140dd1cc0(*pobjects, reEquip);
            }
        }
    }

    if (!abAllowChanges)
    {
        if (!add)
            DAT_146a8c8bc |= 1;
        else
            DAT_146a8c8bc &= ~1u;
    }
}
}   // namespace f4m_140dba9e0
