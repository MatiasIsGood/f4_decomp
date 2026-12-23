// src/f4staging/f4blk_140340000_d_f4_mbsintrusiverefcounted-bsscraparray-bstarray-nipoint2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT2_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPointerHandle.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "TESForm.h"
#include <new>

// @f4 0x14034d490
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT2_SPECIAL_MEMBERS")
namespace f4m_14034d490 {
// TESObjectWEAP::Fire
// src: PDB 1.10.155 (class, struct, member, method, parameter, local and enumeration names, bases, layouts,
// virtual slots and template arguments of the stand-in types; untouched ranges are gaps named by their offset)
//
// The special-members switches are the shared headers' own: the arrays, NiPoint2 and the reference count are
// built, destroyed and released inline here, as the game's code does.
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT2_SPECIAL_MEMBERS

class AIProcess;
class Actor;
class AlchemyItem;
class BGSProjectile;
class CombatController;
class HandleManager;
class MagicItem;
class TESObjectCELL;
class TESObjectREFR;
class TESObjectWEAP;

// src: PDB 1.10.155 (class, member)
class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

// src: PDB 1.10.155 (the policy and Release): the last reference deletes the object
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apPtr)
    {
        if (apPtr)
        {
            if (apPtr->DecRef() == 0)
                delete apPtr;
        }
    }
};

// src: PDB 1.10.155 (class template, member, GetPtr)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (the manager and its nested class Entry: the members, IsValid, QAge and IsInUse)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: a
// class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// src: PDB 1.10.155 (the interface and both GetSmartPointer overloads with their parameters): the handle's entry
// gives the object, kept only while the entry is in use, has the handle's age and the object still names that
// entry (the bits of its count from eleven up); a stale handle that may be changed is cleared
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }

    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                aHandle.iBits = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (class template, base, the two constructors from a handle)
template <class ManagerInterface>
class BSPointerHandleSmartPointer;

// src: PDB 1.10.155 (the instances over a manager interface)
template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(aHandle, *this);
    }
    BSPointerHandleSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(aHandle, *this);
    }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > ObjectRefHandlePtr;

// src: PDB 1.10.155 (class, base, GetForcedTarget)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    ObjectRefHandle GetForcedTarget();

    uint8_t gap04[0x24];
};

// src: PDB 1.10.155 (class, bases, members, methods)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    void PlayWeaponFireSounds();
    bool QIsPlayer() const { return this == pPlayerRefr; }
    TESObjectCELL* GetParentCell() const { return pParentCell; }

    uint8_t gap030[0x88];
    TESObjectCELL* pParentCell;
    uint8_t gap0c0[0x40];
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    uint8_t gap108[0x8];

private:
    static TESObjectREFR* pPlayerRefr;
};

// src: PDB 1.10.155 (class template, bases, methods and parameters)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    BSTArray(unsigned int aiReserveSize) { InitialReserve(aiReserveSize); }
    ~BSTArray() { Clear(true); }

    T& operator[](unsigned int aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }

    bool SetSize(unsigned int aiNewSize)
    {
        bool result = true;
        if (aiNewSize == 0)
        {
            Clear(false);
        }
        else if (aiNewSize == size)
        {
            result = true;
        }
        else if (aiNewSize > this->QAllocSize())
        {
            if (this->QAllocSize() == 0)
                result = this->Allocate(aiNewSize, sizeof(T));
            else
                result = this->Reallocate(aiNewSize, size, 0, 0, sizeof(T));
            if (result)
                ConstructDefaultItems(size, aiNewSize - size);
        }
        else if (aiNewSize < size)
        {
            DestructItems(aiNewSize, size - aiNewSize);
        }
        else
        {
            ConstructDefaultItems(size, aiNewSize - size);
        }
        if (result)
            size = aiNewSize;
        return result;
    }

    template <class Source>
    unsigned int Add(Source aP0)
    {
        unsigned int index = AddUninitialized();
        if (index != 0xFFFFFFFF)
            ConstructItems<Source>(index, 1, aP0);
        return index;
    }

    void Clear(bool abFreeMemory)
    {
        T* item = static_cast<T*>(this->QBuffer());
        if (item)
        {
            unsigned int count = size;
            for (unsigned int i = 0; i < count; ++i)
            {
                item->~T();
                ++item;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }

private:
    bool InitialReserve(unsigned int aiReserveSize)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<BlockAllocator>(this), aiReserveSize, sizeof(T));
    }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    template <class Source>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, Source aP0)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            new (item) T(aP0);
            ++item;
        }
    }

    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            new (item) T;
            ++item;
        }
    }

    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            item->~T();
            ++item;
        }
    }
};

// src: PDB 1.10.155 (class template, base, constructors)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
    BSScrapArray(unsigned int auiReserveSize) : BSTArray<T, BSScrapArrayAllocator>(auiReserveSize) {}
};

// src: PDB 1.10.155 (class, methods)
class AimModel
{
public:
    void CalculateFireVecs(float afYawRad, float afPitchRad, float afConeRadiusMult, BSScrapArray<NiPoint2>& arCalculatedVectors) const;
    void ApplyShotRecoil();
};

// src: PDB 1.10.155 (members)
struct AMMO_DATA
{
    BGSProjectile* pProjectile;
    unsigned int uiHealth;
    unsigned char cFlags;
    float fDamage;
};

// src: PDB 1.10.155 (class, member data)
class TESAmmo : public TESForm
{
public:
    uint8_t gap020[0x140];
    AMMO_DATA data;
};

// src: PDB 1.10.155 (class, base)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: PDB 1.10.155 (class, members, the assignment)
class BGSObjectInstance
{
public:
    BGSObjectInstance& operator=(const BGSObjectInstance& arOther);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

// src: PDB 1.10.155 (class template, base, methods)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    T* QObject() const { return static_cast<T*>(pObject); }
    const typename T::InstanceData* QInstanceData() const { return static_cast<const typename T::InstanceData*>(spInstanceData.GetPtr()); }
    T* operator->() const { return static_cast<T*>(pObject); }
};

// src: PDB 1.10.155 (enumerators)
enum SOUND_LEVEL
{
    SOUND_LEVEL_LOUD = 0,
    SOUND_LEVEL_NORMAL = 1,
    SOUND_LEVEL_SILENT = 2,
    SOUND_LEVEL_VERY_LOUD = 3,
    SOUND_LEVEL_QUIET = 4,
    SOUND_LEVEL_COUNT = 5
};

// src: PDB 1.10.155 (enumerators)
enum WEAPON_RUMBLE_PATTERN
{
    RUMBLE_CONSTANT = 0,
    RUMBLE_PERIODIC_SQUARE = 1,
    RUMBLE_PERIODIC_TRIANGLE = 2,
    RUMBLE_PERIODIC_SAWTOOTH = 3,
    RUMBLE_PATTERN_COUNT = 4
};

// src: PDB 1.10.155 (enumerators)
enum WEAPON_TYPE
{
    WEAPON_NONE = -1,
    WEAPON_HAND_TO_HAND = 0,
    WEAPON_ONE_HAND_SWORD = 1,
    WEAPON_ONE_HAND_DAGGER = 2,
    WEAPON_ONE_HAND_AXE = 3,
    WEAPON_ONE_HAND_MACE = 4,
    WEAPON_TWO_HAND_SWORD = 5,
    WEAPON_TWO_HAND_AXE = 6,
    WEAPON_BOW = 7,
    WEAPON_STAFF = 8,
    WEAPON_GUN = 9,
    WEAPON_GRENADE = 10,
    WEAPON_MINE = 11,
    WEAPON_TYPE_COUNT = 12
};

// src: PDB 1.10.155 (class, method)
class AiFormulas
{
public:
    static int GetSoundLevelValue(SOUND_LEVEL aeSoundLevel, float afSoundLevelMult);
};

class WeaponFiredEvent;

// src: PDB 1.10.155 (class, members, methods, the nested structs and the defaults)
class TESObjectWEAP : public TESForm
{
public:
    struct RangedData
    {
        BGSProjectile* pOverrideProjectile;
        float fFireSeconds;
        float fFiringRumbleLeftMotorStrength;
        float fFiringRumbleRightMotorStrength;
        float fFiringRumbleDuration;
        float fReloadSeconds;
        float fBoltChargeSeconds;
        float fSightedTransitionSeconds;
        unsigned int fRumblePeriod;
        WEAPON_RUMBLE_PATTERN eRumblePattern;
        unsigned char cNumProjectiles;
    };

    struct InstanceData : public TBO_InstanceData
    {
        bool GetFlags(unsigned int auiFlags) const { return (uiFlags & auiFlags) != 0; }

        uint8_t gap010[0x58];
        TESAmmo* pAmmo;
        uint8_t gap070[0x28];
        RangedData* pRangedData;
        uint8_t gap0a0[0x50];
        float fSoundLevelMult;
        uint8_t gap0f4[0x1c];
        unsigned int uiFlags;
        SOUND_LEVEL eSoundLevel;
        uint8_t gap118[0x1f];
        char eType;
    };

    struct Data : public InstanceData
    {
    };

    static void Fire(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, TESObjectREFR* apSource, BGSEquipIndex aEquipIndex, TESAmmo* apAmmo, AlchemyItem* apPoison);
    static void EjectShellCasing(TESObjectREFR& arSource, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);
    static void SendWeaponFiredEvent(WeaponFiredEvent& arEvent);

    TESAmmo* QAmmo(const InstanceData* apInstanceData) const
    {
        return apInstanceData ? apInstanceData->pAmmo : WeaponData.pAmmo;
    }

    BGSProjectile* GetOverrideProjectile(const InstanceData* apInstanceData) const
    {
        BGSProjectile* pprojectile = 0;
        if (apInstanceData && apInstanceData->pRangedData)
            pprojectile = apInstanceData->pRangedData->pOverrideProjectile;
        else if (WeaponData.pRangedData)
            pprojectile = WeaponData.pRangedData->pOverrideProjectile;
        return pprojectile;
    }

    BGSProjectile* GetProjectile(const TESAmmo* apAmmo, const InstanceData* apInstanceData) const
    {
        BGSProjectile* pprojectile = GetOverrideProjectile(apInstanceData);
        if (!pprojectile && apAmmo)
            pprojectile = apAmmo->data.pProjectile;
        return pprojectile;
    }

    unsigned char GetNumProjectiles(const InstanceData* apInstanceData) const
    {
        unsigned char cnumProjectiles = ucDefaultNumProjectiles;
        if (apInstanceData && apInstanceData->pRangedData)
            cnumProjectiles = apInstanceData->pRangedData->cNumProjectiles;
        else if (WeaponData.pRangedData)
            cnumProjectiles = WeaponData.pRangedData->cNumProjectiles;
        return cnumProjectiles;
    }

    SOUND_LEVEL GetSoundLevel(const InstanceData* apInstanceData) const
    {
        return apInstanceData ? apInstanceData->eSoundLevel : WeaponData.eSoundLevel;
    }

    float QSoundLevelMult(const InstanceData* apInstanceData) const
    {
        return apInstanceData ? apInstanceData->fSoundLevelMult : WeaponData.fSoundLevelMult;
    }

    int GetSoundLevelValue(const InstanceData* apInstanceData) const
    {
        return AiFormulas::GetSoundLevelValue(GetSoundLevel(apInstanceData), QSoundLevelMult(apInstanceData));
    }

    // the bolt-action bit of the flags
    bool QBoltAction(const InstanceData* apInstanceData) const
    {
        return apInstanceData ? apInstanceData->GetFlags(1 << 22) : WeaponData.GetFlags(1 << 22);
    }

    // the bit of the flags for a weapon that ejects no shells
    bool QDisableShells(const InstanceData* apInstanceData) const
    {
        return apInstanceData ? apInstanceData->GetFlags(1 << 24) : WeaponData.GetFlags(1 << 24);
    }

    float GetFiringRumbleLeftMotorStrength() const
    {
        return WeaponData.pRangedData ? WeaponData.pRangedData->fFiringRumbleLeftMotorStrength : fDefaultFiringRumbleLeftMotorStrength;
    }

    float GetFiringRumbleRightMotorStrength() const
    {
        return WeaponData.pRangedData ? WeaponData.pRangedData->fFiringRumbleRightMotorStrength : fDefaultFiringRumbleRightMotorStrength;
    }

    float GetFiringRumbleDuration() const
    {
        return WeaponData.pRangedData ? WeaponData.pRangedData->fFiringRumbleDuration : fDefaultFiringRumbleDuration;
    }

    unsigned int GetFiringRumblePeriod() const
    {
        return WeaponData.pRangedData ? WeaponData.pRangedData->fRumblePeriod : fDefaultFiringRumblePeriod;
    }

    WEAPON_RUMBLE_PATTERN GetRumblePattern() const
    {
        return WeaponData.pRangedData ? WeaponData.pRangedData->eRumblePattern : eDefaultFiringRumblePattern;
    }

    bool IsThrownWeapon() const { return WeaponData.eType == WEAPON_GRENADE || WeaponData.eType == WEAPON_MINE; }

    static const float fDefaultFiringRumbleLeftMotorStrength;
    static const float fDefaultFiringRumbleRightMotorStrength;
    static const float fDefaultFiringRumbleDuration;
    static const unsigned int fDefaultFiringRumblePeriod;
    static const WEAPON_RUMBLE_PATTERN eDefaultFiringRumblePattern;
    static const unsigned char ucDefaultNumProjectiles;

    uint8_t gap020[0x178];
    Data WeaponData;
    uint8_t gap2d0[0x30];
};

// src: PDB 1.10.155 (names); the values are the ones the game's code uses
const float TESObjectWEAP::fDefaultFiringRumbleLeftMotorStrength = 0.5f;
const float TESObjectWEAP::fDefaultFiringRumbleRightMotorStrength = 1.0f;
const float TESObjectWEAP::fDefaultFiringRumbleDuration = 0.33f;
const unsigned int TESObjectWEAP::fDefaultFiringRumblePeriod = 0;
const WEAPON_RUMBLE_PATTERN TESObjectWEAP::eDefaultFiringRumblePattern = RUMBLE_CONSTANT;
const unsigned char TESObjectWEAP::ucDefaultNumProjectiles = 1;

// src: PDB 1.10.155 (class, methods). The shared map gives the names of the two getters to other addresses, so they
// are called through their placeholders.
class AIProcess
{
public:
    bool FUN_140e79360() const; // AIProcess::GetAlwaysHit, src: PDB 1.10.155
    bool FUN_140e793a0() const; // AIProcess::GetDoNoDamage, src: PDB 1.10.155
    void SetDoNoDamage(bool abDoNoDamage);
    void PlayFireSounds(const Actor& arFiringActor, BGSEquipIndex aEquipIndex) const;

    uint8_t gap00[0xe8];
};

// src: PDB 1.10.155 (class, members, methods, UseAmmo's slot)
class Actor : public TESObjectREFR
{
public:
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4a0();
    virtual void unknown4a8();
    virtual void unknown4b0();
    virtual void unknown4b8();
    virtual void unknown4c0();
    virtual void unknown4c8();
    virtual void unknown4d0();
    virtual void unknown4d8();
    virtual void unknown4e0();
    virtual void unknown4e8();
    virtual void unknown4f0();
    virtual void unknown4f8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void unknown5b8();
    virtual void unknown5c0();
    virtual void unknown5c8();
    virtual void unknown5d0();
    virtual void unknown5d8();
    virtual void unknown5e0();
    virtual void unknown5e8();
    virtual void unknown5f0();
    virtual void unknown5f8();
    virtual void unknown600();
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    virtual void unknown630();
    virtual void unknown638();
    virtual void unknown640();
    virtual void unknown648();
    virtual void unknown650();
    virtual void unknown658();
    virtual void unknown660();
    virtual void unknown668();
    virtual void unknown670();
    virtual void unknown678();
    virtual void unknown680();
    virtual void unknown688();
    virtual void unknown690();
    virtual void unknown698();
    virtual void unknown6a0();
    virtual void unknown6a8();
    virtual void unknown6b0();
    virtual void unknown6b8();
    virtual void unknown6c0();
    virtual void unknown6c8();
    virtual void unknown6d0();
    virtual void unknown6d8();
    virtual void unknown6e0();
    virtual void unknown6e8();
    virtual void unknown6f0();
    virtual void unknown6f8();
    virtual void unknown700();
    virtual void unknown708();
    virtual void unknown710();
    virtual void unknown718();
    virtual void unknown720();
    virtual void unknown728();
    virtual void unknown730();
    virtual void unknown738();
    virtual void unknown740();
    virtual void unknown748();
    virtual void unknown750();
    virtual void unknown758();
    virtual void unknown760();
    virtual void unknown768();
    virtual void unknown770();
    virtual void unknown778();
    virtual unsigned int UseAmmo(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex, unsigned int auiCount);

    TESAmmo* GetCurrentAmmo(BGSEquipIndex aEquipIndex) const;
    bool IsInActiveCombat() const;
    AimModel* GetAimModel(BGSEquipIndex aEquipIndex) const;
    void SetActionSoundValue(int aiValue);
    CombatController* QCombatController() const { return pCombatController; }

    uint8_t gap110[0x1f0];
    AIProcess* pCurrentProcess;
    uint8_t gap308[0x20];
    CombatController* pCombatController;
    uint8_t gap330[0x160];
};

// src: PDB 1.10.155 (class, base, members)
class VATSCommand : public BSIntrusiveRefCounted
{
public:
    int eAction; // ActionPoints::Action
    ObjectRefHandle hTarget;
    uint8_t gap0c[0x124];
};

// src: PDB 1.10.155 (the V.A.T.S. command's instance, which this function calls out of line)
template <>
struct BSTSmartPointerIntrusiveRefCount<VATSCommand>
{
    static void Release(VATSCommand* apPtr);
};

// src: PDB 1.10.155 (class, enumeration, members, GetCurrentAction)
class VATS
{
public:
    enum VATS_MODE_ENUM
    {
        VATS_MODE_NONE = 0,
        VATS_PLAYBACK = 1,
        VATS_MODE_COUNT = 2
    };

    bool GetCurrentAction(BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& aspCommand) const;

    uint8_t gap000[0x40];
    VATS_MODE_ENUM eMode;
    uint8_t gap048[0x50];
    NiPointer<Actor> spVATSAttacker;
    NiPointer<Actor> spStranger;
    uint8_t gapa8[0x30];
};

// src: PDB 1.10.155 (class, members)
class ProjectileLaunchData
{
public:
    ProjectileLaunchData();

    NiPoint3 Origin;
    NiPoint3 ContactNormal;
    BGSProjectile* pProjectileBase;
    TESObjectREFR* pShooter;
    CombatController* pShooterCombatController;
    BGSObjectInstanceT<TESObjectWEAP> FromWeapon;
    TESAmmo* pFromAmmo;
    BGSEquipIndex EquipIndex;
    float fZAngle;
    float fXAngle;
    float fYAngle;
    TESObjectREFR* pHomingTarget;
    TESObjectCELL* pParentCell;
    MagicItem* pSpell;
    int eCastingSource; // MagicSystem::CastingSource
    AlchemyItem* pPoison;
    int iArea;
    float fPower;
    float fScale;
    float fConeOfFireRadiusMult;
    int eTargetLimb; // BGSBodyPartDefs::LIMB_ENUM
    bool bAlwaysHit;
    bool bNoDamageOutsideCombat;
    bool bAutoAim;
    bool bUseOrigin;
    bool bDeferInitialization;
    bool bTracer;
    bool bForceConeOfFire;
    bool bIntentionalMiss;
    bool bAllow3D;
    bool bPenetrates;
    bool bIgnoreNearCollisions;
};

// src: PDB 1.10.155 (class, member uiFlags, methods)
class Projectile : public TESObjectREFR
{
public:
    static BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5> > Launch(const ProjectileLaunchData& arData);
    static bool SetOriginAndDirection(ProjectileLaunchData& arData);

    bool IsFlagSet(uint64_t auiFlag) const { return (uiFlags & auiFlag) != 0; }

    uint8_t gap110[0x150];
    uint64_t uiFlags;
    uint8_t gap268[0x8];
};

// src: PDB 1.10.155 (class, members, constructor, destructor)
class WeaponFiredEvent
{
public:
    WeaponFiredEvent(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, const NiPointer<TESObjectREFR>& aspShooter, const BSScrapArray<NiPointer<Projectile> >& arLaunchedProjectileA)
        : rWeapon(arWeapon), spShooter(aspShooter), rLaunchedProjectileA(arLaunchedProjectileA) {}
    ~WeaponFiredEvent() {}

    const BGSObjectInstanceT<TESObjectWEAP>& rWeapon;
    const NiPointer<TESObjectREFR> spShooter;
    const BSScrapArray<NiPointer<Projectile> >& rLaunchedProjectileA;
};

// src: PDB 1.10.155 (class template, Notify)
template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& arEvent);
};

// src: PDB 1.10.155 (class, method)
class TaskQueueInterface
{
public:
    void QueueRemoveWeapon(Actor* apActor, TESObjectWEAP* apWeapon, BGSEquipIndex aEquipIndex);
};

// src: PDB 1.10.155 (functions, enumerations)
namespace Rumble
{
enum RUMBLE_TYPE
{
    BIG_MOTOR = 0,
    SMALL_MOTOR = 1
};

enum RUMBLE_PATTERN
{
    RP_CONSTANT = 0,
    RP_PERIODIC_SQUARE = 1,
    RP_PERIODIC_TRIANGLE = 2,
    RP_PERIODIC_SAWTOOTH = 3,
    RP_COUNT = 4
};

void AddPatternRumble(RUMBLE_TYPE aeType, float afIntensity, float afTime, RUMBLE_PATTERN aeRumblePattern, unsigned int auiPeriod);
void AddDiscreteRumble(RUMBLE_TYPE aeType, float afIntensity, float afTime);
}

// src: PDB 1.10.155 (class, slots Begin, End and Update)
class TESCameraState
{
public:
    virtual ~TESCameraState();
    virtual void unknown8();
    virtual void unknown10();
    virtual void unknown18();
    virtual void unknown20();
    virtual void unknown28();
    virtual void unknown30();
    virtual void unknown38();
    virtual void unknown40();
    virtual void Begin();
    virtual void End();
    virtual void Update(BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>& arNextState);
};

// src: PDB 1.10.155 (class, members, QIsInTrailerCameraMode)
class PlayerCamera
{
public:
    bool QIsInTrailerCameraMode() const { return bTrailerCameraMode; }

    uint8_t gap000[0x28];
    BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> spCurrentState;
    uint8_t gap030[0x17a];
    bool bTrailerCameraMode;
    uint8_t gap1ab[0x5];
};

// src: PDB 1.10.155 (class, member, QMenuMode)
class UI
{
public:
    bool QMenuMode() const { return uiMenuMode > 0; }

    uint8_t gap000[0x1e0];
    unsigned int uiMenuMode;
    uint8_t gap1e4[0x6c];
};

// The singletons' instance pointers and the event source have no shared-map names.
extern PlayerCamera* DAT_1458ceb28;                    // PlayerCamera's instance, src: PDB 1.10.155
extern VATS* DAT_1458e2a30;                            // VATS's instance, src: PDB 1.10.155
extern UI* DAT_1458d0898;                              // UI's instance, src: PDB 1.10.155
extern TaskQueueInterface* DAT_145ac64f0;              // TaskQueueInterface's instance, src: a reasoned name
extern BSTEventSource<WeaponFiredEvent> DAT_1458e3e90; // the weapon-fired event's source, src: a reasoned name

// src: PDB 1.10.155
inline void TESObjectWEAP::SendWeaponFiredEvent(WeaponFiredEvent& arEvent)
{
    DAT_1458e3e90.Notify(arEvent);
}

// Fires the weapon for its shooter: sets the launch data up, applies the V.A.T.S. command and the process's
// always-hit and no-damage switches, launches the projectiles, tells the listeners, then recoil, rumble,
// ammunition, sound level and shell casing.
// src: PC_PDB_2019 0x14034d490
void TESObjectWEAP::Fire(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, TESObjectREFR* apSource, BGSEquipIndex aEquipIndex, TESAmmo* apAmmo, AlchemyItem* apPoison)
{
    if (DAT_1458ceb28->QIsInTrailerCameraMode())
        DAT_1458ceb28->spCurrentState->Update(DAT_1458ceb28->spCurrentState);

    if (!apSource || !apSource->GetParentCell())
        return;

    // only actor references (form type 0x41, ACHR_ID) have a process, a combat controller and ammunition
    Actor* pactor = apSource->cFormType == 0x41 ? static_cast<Actor*>(apSource) : 0;
    bool bisPlayer = apSource->QIsPlayer();
    AIProcess* pprocess = pactor ? pactor->pCurrentProcess : 0;
    TESAmmo* pammo = apAmmo ? apAmmo : (pactor ? pactor->GetCurrentAmmo(aEquipIndex) : arWeapon->QAmmo(arWeapon.QInstanceData()));
    BGSProjectile* pprojectile = arWeapon.QObject() ? arWeapon->GetProjectile(pammo, arWeapon.QInstanceData()) : 0;

    if (pammo || !arWeapon->QAmmo(arWeapon.QInstanceData()))
    {
        ProjectileLaunchData launchData;
        launchData.pProjectileBase = pprojectile;
        launchData.pShooter = apSource;
        launchData.pShooterCombatController = pactor ? pactor->QCombatController() : 0;
        launchData.FromWeapon = arWeapon;
        launchData.pFromAmmo = pammo;
        launchData.EquipIndex = aEquipIndex;
        launchData.pParentCell = launchData.pShooter ? launchData.pShooter->GetParentCell() : 0;
        launchData.pPoison = apPoison;

        if (!Projectile::SetOriginAndDirection(launchData))
            return;

        BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spvatsCommand;
        if (DAT_1458e2a30->eMode == VATS::VATS_PLAYBACK && pactor == DAT_1458e2a30->spVATSAttacker)
            DAT_1458e2a30->GetCurrentAction(spvatsCommand);

        bool bdoNoDamage = false;
        if (pprocess && !pactor->IsInActiveCombat())
        {
            launchData.bAlwaysHit = launchData.bAlwaysHit || pprocess->FUN_140e79360();
            bdoNoDamage = pprocess->FUN_140e793a0();
            if (bdoNoDamage)
                pprocess->SetDoNoDamage(false);
        }

        const bool bstranger = spvatsCommand.GetPtr() && pactor && pactor == DAT_1458e2a30->spStranger;
        if (bstranger)
        {
            launchData.bAlwaysHit = true;
            launchData.pHomingTarget = ObjectRefHandlePtr(spvatsCommand->hTarget);
        }

        if (launchData.bAlwaysHit && !bstranger && !launchData.pHomingTarget)
            launchData.pHomingTarget = ObjectRefHandlePtr(pactor->spExtraList->GetForcedTarget());

        if (pprocess)
            pprocess->PlayFireSounds(*pactor, aEquipIndex);
        else
            apSource->PlayWeaponFireSounds();

        const float fzAngle = launchData.fZAngle;
        const float fxAngle = launchData.fXAngle;
        AimModel* paimModel = pactor ? pactor->GetAimModel(aEquipIndex) : 0;
        unsigned int uiammoUsed = 0;
        const unsigned int uinumProjectiles = arWeapon->GetNumProjectiles(arWeapon.QInstanceData());

        // one pass in this version; the loop and its name are inferred: it sets the angles back and counts the ammunition
        // for each shot, as the older game's loop over its shots does
        const unsigned int uinumShots = 1;
        for (unsigned int uishot = 0; uishot < uinumShots; ++uishot)
        {
            launchData.fZAngle = fzAngle;
            launchData.fXAngle = fxAngle;
            launchData.bNoDamageOutsideCombat = bdoNoDamage;

            BSScrapArray<NiPoint2> projectileLaunchVecs;
            if ((!launchData.bAlwaysHit || launchData.bForceConeOfFire) && paimModel)
            {
                projectileLaunchVecs.SetSize(uinumProjectiles);
                paimModel->CalculateFireVecs(launchData.fZAngle, launchData.fXAngle, launchData.fConeOfFireRadiusMult, projectileLaunchVecs);
            }

            BSScrapArray<NiPointer<Projectile> > projectilesFiredA(uinumProjectiles);
            for (unsigned int i = 0; i < uinumProjectiles; ++i)
            {
                if (i < projectileLaunchVecs.size)
                {
                    launchData.fZAngle = projectileLaunchVecs[i].x;
                    launchData.fXAngle = projectileLaunchVecs[i].y;
                }
                else
                {
                    launchData.fZAngle = fzAngle;
                    launchData.fXAngle = fxAngle;
                }

                BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > spprojectile(Projectile::Launch(launchData));
                projectilesFiredA.Add(spprojectile);
            }

            SendWeaponFiredEvent(WeaponFiredEvent(arWeapon, apSource, projectilesFiredA));

            if (projectilesFiredA.size != 0)
            {
                // a projectile with this flag set uses no ammunition
                if (!projectilesFiredA[0]->IsFlagSet(1 << 20))
                    ++uiammoUsed;
            }
        }

        if (paimModel)
            paimModel->ApplyShotRecoil();

        if (bisPlayer && pammo && !DAT_1458d0898->QMenuMode() && arWeapon->GetFiringRumbleDuration() > 0.0f)
        {
            if (arWeapon->GetRumblePattern() == RUMBLE_CONSTANT)
            {
                Rumble::AddDiscreteRumble(Rumble::SMALL_MOTOR, arWeapon->GetFiringRumbleRightMotorStrength(), arWeapon->GetFiringRumbleDuration());
                Rumble::AddDiscreteRumble(Rumble::BIG_MOTOR, arWeapon->GetFiringRumbleLeftMotorStrength(), arWeapon->GetFiringRumbleDuration());
            }
            else
            {
                Rumble::AddPatternRumble(Rumble::SMALL_MOTOR, arWeapon->GetFiringRumbleRightMotorStrength(), arWeapon->GetFiringRumbleDuration(),
                    static_cast<Rumble::RUMBLE_PATTERN>(arWeapon->GetRumblePattern()), arWeapon->GetFiringRumblePeriod());
                Rumble::AddPatternRumble(Rumble::BIG_MOTOR, arWeapon->GetFiringRumbleLeftMotorStrength(), arWeapon->GetFiringRumbleDuration(),
                    static_cast<Rumble::RUMBLE_PATTERN>(arWeapon->GetRumblePattern()), arWeapon->GetFiringRumblePeriod());
            }
        }

        if (pactor)
        {
            if (arWeapon->IsThrownWeapon())
                DAT_145ac64f0->QueueRemoveWeapon(pactor, arWeapon.QObject(), aEquipIndex);
            pactor->UseAmmo(arWeapon, aEquipIndex, uiammoUsed);
            pactor->SetActionSoundValue(arWeapon->GetSoundLevelValue(arWeapon.QInstanceData()));
        }

        if (!arWeapon->QBoltAction(arWeapon.QInstanceData()) && !arWeapon->QDisableShells(arWeapon.QInstanceData()))
            EjectShellCasing(*apSource, arWeapon, aEquipIndex);
    }
}
}   // namespace f4m_14034d490
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT2_SPECIAL_MEMBERS")
