// src/f4staging/f4blk_140e20000_0_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x140e20060
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140e20060 {
#define BSTARRAY_SPECIAL_MEMBERS

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    long DecRefCount()
    {
        long lCount = _InterlockedDecrement(&uiRefCount);
        if (lCount == 0)
            DeleteSelf();
        return lCount;
    }
    long uiRefCount;
};

template <class T>
class NiPointer
{
public:
    // stores the pointer, then again after the count goes up: the game's own BSTArray<EquippedItem>::Add copy
    // (0x140011500) has the same two stores
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        T* pObject = arOther.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    T* m_pObject;
};

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    T* pPtr;
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

enum ENUM_FORM_ID
{
    kWeapon = 43,   // TESObjectWEAP
    kAmmo = 44      // TESAmmo
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;

};

class TESBoundObject : public TESForm {};
class MagicItem : public TESBoundObject {};
class SpellItem : public MagicItem {};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    BSTArrayIterator& operator=(const BSTArrayIterator& aRhs)
    {
        if (this != &aRhs)
            pEntry = aRhs.pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T* operator->() const { return pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    ~BSTArray() { Clear(true); }

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    uint32_t Add(const T& aItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + uiIndex) T(aItem);
        return uiIndex;
    }

    void Clear(bool abFreeMemory)
    {
        if (this->data)
        {
            DestructItems(0, size);
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }

private:
    void DestructItems(uint32_t auiStart, uint32_t auiCount)
    {
        T* pItem = static_cast<T*>(this->data) + auiStart;
        for (uint32_t i = 0; i < auiCount; ++i, ++pItem)
            pItem->~T();
    }
};

class BGSEquipSlot : public TESForm
{
public:

    BSTArray<BGSEquipSlot*, BSTArrayHeapAllocator> ParentSlotA;
    unsigned int uiFlags;
};

class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(const BGSObjectInstance& arOther);
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

class EquippedItemData : public NiRefObject {};

// Field names are guesses.
class EquippedItem
{
public:
    BGSObjectInstance item;
    const BGSEquipSlot* pEquipSlot;
    BGSEquipIndex equipIndex;
    NiPointer<EquippedItemData> spData;
};

// Placeholder slots 0x00-0x28 only put the named virtuals at their real offsets.
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void CopyComponent(BaseFormComponent* apComponent);
};

class BGSEquipType : public BaseFormComponent
{
public:
    // slot 0x38 returns pEquipSlot; the base ignores the argument
    virtual const BGSEquipSlot* UnknownVirtual38(const TBO_InstanceData* apInstanceData) const;
    static BGSEquipType* GetFormAsEquipType(TESForm* apForm);

    const BGSEquipSlot* pEquipSlot;
};

namespace MagicSystem { enum CastingSource { kLeftHand, kRightHand, kOther, kInstant }; }

class Actor;
class AIProcess
{
public:
    void ClearEquippedItem(Actor* apActor, TESForm* apItem, const BGSEquipSlot* apSlot);
};

class NiPoint3
{
public:
    float x, y, z;
};

class TESObjectREFR : public TESForm
{
public:
    BGSEquipIndex GetEquipIndex(const BGSEquipSlot* apSlot) const;

    uint64_t uiUnknown020, uiUnknown028, uiUnknown030, uiUnknown038, uiUnknown040, uiUnknown048;
    uint64_t uiUnknown050, uiUnknown058, uiUnknown060, uiUnknown068, uiUnknown070, uiUnknown078;
    uint64_t uiUnknown080, uiUnknown088, uiUnknown090, uiUnknown098, uiUnknown0A0, uiUnknown0A8;
    uint64_t uiUnknown0B0, uiUnknown0B8, uiUnknown0C0, uiUnknown0C8, uiUnknown0D0, uiUnknown0D8;
    uint64_t uiUnknown0E0, uiUnknown0E8, uiUnknown0F0, uiUnknown0F8, uiUnknown100, uiUnknown108;
};

class Actor : public TESObjectREFR
{
public:
    bool IsAttacking(BGSEquipIndex aEquipIndex) const;
    void InterruptAttack();
    void HandleItemEquip(bool abEquip);
    void SetSelectedSpell(MagicSystem::CastingSource aeSource, MagicItem* apItem);
    void ResetDamagePerSecond(Actor* apActor);

    uint64_t uiUnknown110, uiUnknown118, uiUnknown120, uiUnknown128, uiUnknown130, uiUnknown138;
    uint64_t uiUnknown140, uiUnknown148, uiUnknown150, uiUnknown158, uiUnknown160, uiUnknown168;
    uint64_t uiUnknown170, uiUnknown178, uiUnknown180, uiUnknown188, uiUnknown190, uiUnknown198;
    uint64_t uiUnknown1A0, uiUnknown1A8, uiUnknown1B0, uiUnknown1B8, uiUnknown1C0, uiUnknown1C8;
    uint64_t uiUnknown1D0, uiUnknown1D8, uiUnknown1E0, uiUnknown1E8, uiUnknown1F0, uiUnknown1F8;
    uint64_t uiUnknown200, uiUnknown208, uiUnknown210, uiUnknown218, uiUnknown220, uiUnknown228;
    uint64_t uiUnknown230, uiUnknown238, uiUnknown240, uiUnknown248, uiUnknown250, uiUnknown258;
    uint64_t uiUnknown260, uiUnknown268, uiUnknown270, uiUnknown278, uiUnknown280, uiUnknown288;
    uint64_t uiUnknown290, uiUnknown298, uiUnknown2A0, uiUnknown2A8, uiUnknown2B0, uiUnknown2B8;
    uint64_t uiUnknown2C0, uiUnknown2C8, uiUnknown2D0, uiUnknown2D8, uiUnknown2E0, uiUnknown2E8;
    uint64_t uiUnknown2F0, uiUnknown2F8;
    AIProcess* pCurrentProcess;   // +0x300
    class ActorMover* pActorMover;   // +0x308
    class BGSKeyword* pSpeakingAnimArchType;   // +0x310
    uint64_t uiUnknown318;
    class TESPackage* pInitialPackage;   // +0x320
    class CombatController* pCombatController;   // +0x328
    class TESFaction* pVendorFaction;   // +0x330
    uint64_t uiUnknown338, uiUnknown340, uiUnknown348, uiUnknown350, uiUnknown358, uiUnknown360;
    uint64_t uiUnknown368;
    class BGSDialogueBranch* pExclusiveBranch;   // +0x370
    uint32_t uiUnknown378;
    uint32_t uiUnknown37C;
    uint32_t uiUnknown380;
    uint32_t uiUnknown384;
    float fCheckMyDeadBodyTimer;   // +0x388
    float fVoiceTimer;   // +0x38C
    float fVoiceLengthTotal;   // +0x390
    float fUnderWaterTimer;   // +0x394
    int iThiefCrimeStamp;   // +0x398
    int iActionValue;   // +0x39C
    float fTimeronAction;   // +0x3A0
    uint32_t uiUnknown3A4;
    unsigned int iIntimidateBribeDayStamp;   // +0x3A8
    float fEquippedWeight;   // +0x3AC
    uint64_t uiUnknown3B0, uiUnknown3B8, uiUnknown3C0;
    uint64_t uiUnknown3C8, uiUnknown3D0, uiUnknown3D8, uiUnknown3E0;
    uint64_t uiUnknown3E8, uiUnknown3F0, uiUnknown3F8, uiUnknown400;
    class CastPowerItem* pCastPowerItems;   // +0x408
    class TESForm* pSelectedPower;   // +0x410
    class TESRace* pRace;   // +0x418
    class Perks* pPerks;   // +0x420
    uint64_t uiUnknown428;
    uint32_t uiUnknown430;
    uint32_t uiUnknown434;
    uint32_t uiUnknown438;
    unsigned int uiFlags;   // +0x43C
    unsigned int uiMoreFlags;   // +0x440
    uint32_t uiUnknown444;
    uint64_t uiUnknown448;
    uint64_t uiUnknown450;
    uint32_t uiUnknown458;
    uint32_t uiUnknown45C;
    uint64_t uiUnknown460;
    uint64_t uiUnknown468;
    uint32_t uiUnknown470;
    float fLastUpdate;   // +0x474
    unsigned int iLastSeenTime;   // +0x478
    float fArmorRating;   // +0x47C
    float fArmorBaseFactorSum;   // +0x480
    uint32_t uiUnknown484;
    uint8_t ucUnknown488;
    char cSoundCallBackSet;   // +0x489
    bool bTrespassing;   // +0x48A
    uint8_t ucUnknown48B;
    uint32_t uiUnknown48C;
};

class ScrapHeap;
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : pScrapHeap(0), data(0), capacity(0) {}
    void Deallocate();

    ScrapHeap* pScrapHeap;   // name is a guess
    void* data;
    uint32_t capacity;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

class PlayerCharacter : public Actor
{
public:
    const EquippedItem& GetLastOneHandItem(uint32_t auiIndex) const;
    void ClearLastOneHandItems();

    // base subobjects (event sinks, movement filter, event sources) at +0x490..+0x628
    uint64_t uiUnknown490, uiUnknown498, uiUnknown4A0, uiUnknown4A8, uiUnknown4B0, uiUnknown4B8;
    uint64_t uiUnknown4C0, uiUnknown4C8, uiUnknown4D0, uiUnknown4D8, uiUnknown4E0, uiUnknown4E8;
    uint64_t uiUnknown4F0, uiUnknown4F8, uiUnknown500, uiUnknown508, uiUnknown510, uiUnknown518;
    uint64_t uiUnknown520, uiUnknown528, uiUnknown530, uiUnknown538, uiUnknown540, uiUnknown548;
    uint64_t uiUnknown550, uiUnknown558, uiUnknown560, uiUnknown568, uiUnknown570, uiUnknown578;
    uint64_t uiUnknown580, uiUnknown588, uiUnknown590, uiUnknown598, uiUnknown5A0, uiUnknown5A8;
    uint64_t uiUnknown5B0, uiUnknown5B8, uiUnknown5C0, uiUnknown5C8, uiUnknown5D0, uiUnknown5D8;
    uint64_t uiUnknown5E0, uiUnknown5E8, uiUnknown5F0, uiUnknown5F8, uiUnknown600, uiUnknown608;
    uint64_t uiUnknown610, uiUnknown618, uiUnknown620;
    BSSpinLock ActorToDisplayOnHUDLock;   // +0x628
    BSSpinLock QuestTargetLock;   // +0x630
    uint64_t uiUnknown638, uiUnknown640, uiUnknown648, uiUnknown650, uiUnknown658, uiUnknown660;
    uint64_t uiUnknown668, uiUnknown670, uiUnknown678, uiUnknown680, uiUnknown688, uiUnknown690;
    uint64_t uiUnknown698, uiUnknown6A0, uiUnknown6A8, uiUnknown6B0, uiUnknown6B8;
    uint32_t uiUnknown6C0;
    uint32_t uiUnknown6C4;
    uint64_t uiUnknown6C8, uiUnknown6D0, uiUnknown6D8, uiUnknown6E0, uiUnknown6E8, uiUnknown6F0;
    uint64_t uiUnknown6F8;
    uint64_t uiUnknown700, uiUnknown708;
    uint64_t uiUnknown710, uiUnknown718;
    NiPoint3 BulletAutoAim;   // +0x720
    NiPoint3 CachedVelocity;   // +0x72C
    uint64_t uiUnknown738, uiUnknown740, uiUnknown748;
    uint64_t uiUnknown750, uiUnknown758, uiUnknown760;
    uint64_t uiUnknown768, uiUnknown770, uiUnknown778;
    BSTArray<class TESImageSpaceModifier*> pAnimationImageSpaceModifierA;   // +0x780
    BSTArray<class ImageSpaceModifierInstanceForm*> pAnimationImageSpaceInstanceA;   // +0x798
    uint64_t uiUnknown7B0, uiUnknown7B8, uiUnknown7C0;
    BSSimpleList<class TESQuestStageItem*> listQuestLog;   // +0x7C8
    uint64_t uiUnknown7D8, uiUnknown7E0, uiUnknown7E8;
    uint64_t uiUnknown7F0, uiUnknown7F8, uiUnknown800, uiUnknown808, uiUnknown810, uiUnknown818;
    uint64_t uiUnknown820, uiUnknown828, uiUnknown830, uiUnknown838, uiUnknown840, uiUnknown848;
    uint64_t uiUnknown850, uiUnknown858, uiUnknown860, uiUnknown868, uiUnknown870, uiUnknown878;
    uint64_t uiUnknown880, uiUnknown888;
    uint64_t uiUnknown890, uiUnknown898, uiUnknown8A0, uiUnknown8A8;
    class TESWorldSpace* pCachedWorldspace;   // +0x8B0
    NiPoint3 ExteriorPosition;   // +0x8B8
    uint32_t uiUnknown8C4;
    uint64_t uiUnknown8C8, uiUnknown8D0, uiUnknown8D8, uiUnknown8E0;
    uint64_t uiUnknown8E8, uiUnknown8F0, uiUnknown8F8, uiUnknown900, uiUnknown908, uiUnknown910;
    uint64_t uiUnknown918, uiUnknown920, uiUnknown928, uiUnknown930, uiUnknown938, uiUnknown940;
    uint64_t uiUnknown948, uiUnknown950, uiUnknown958, uiUnknown960, uiUnknown968, uiUnknown970;
    uint64_t uiUnknown978, uiUnknown980, uiUnknown988, uiUnknown990, uiUnknown998, uiUnknown9A0;
    uint64_t uiUnknown9A8;
    uint64_t uiUnknown9B0, uiUnknown9B8;
    class BSPathingSolution* pFlightMountPathingSolution;   // +0x9C0
    const class TESObjectCELL* pFlightMountPreloadCell;   // +0x9C8
    uint64_t uiUnknown9D0;
    BSTArray<unsigned int> RumorTopicInfoList;   // +0x9D8
    unsigned int TestChallangeInfoID;   // +0x9F0
    uint32_t uiUnknown9F4;
    class DialoguePackage* pClosestConversation;   // +0x9F8
    class DialoguePackage* pAIConversationRunning;   // +0xA00
    int iNumberofStealWarnings;   // +0xA08
    float fStealWarningTimer;   // +0xA0C
    int iNumberofPickpocketWarnings;   // +0xA10
    float fPickPocketWarningTimer;   // +0xA14
    uint32_t uiUnknownA18;
    uint32_t uiUnknownA1C;
    uint64_t uiUnknownA20;
    class TESFaction* pCurrentPrisonFaction;   // +0xA28
    unsigned int iJailSentence;   // +0xA30
    uint32_t uiUnknownA34;
    uint64_t uiUnknownA38;
    class BGSNote* pCurrHolotape;   // +0xA40
    uint64_t uiUnknownA48;
    int iVampireFeedDetection;   // +0xA50
    unsigned int uiMapMarkerIterator;   // +0xA54
    uint32_t uiUnknownA58;
    uint32_t uiUnknownA5C;
    unsigned int uiDialogueCameraLastSceneID;   // +0xA60
    uint32_t uiUnknownA64;
    uint64_t uiUnknownA68, uiUnknownA70, uiUnknownA78, uiUnknownA80, uiUnknownA88, uiUnknownA90;
    uint64_t uiUnknownA98, uiUnknownAA0, uiUnknownAA8, uiUnknownAB0, uiUnknownAB8, uiUnknownAC0;
    uint64_t uiUnknownAC8, uiUnknownAD0, uiUnknownAD8, uiUnknownAE0, uiUnknownAE8, uiUnknownAF0;
    uint64_t uiUnknownAF8, uiUnknownB00, uiUnknownB08, uiUnknownB10;
    uint32_t uiUnknownB18;
    uint32_t uiUnknownB1C;
    uint64_t uiUnknownB20, uiUnknownB28, uiUnknownB30;
    uint64_t uiUnknownB38, uiUnknownB40, uiUnknownB48;
    NiPoint3 GrabUserRotation;   // +0xB50
    uint32_t uiUnknownB5C;
    float fGrabObjectWeight;   // +0xB60
    float fGrabDistance;   // +0xB64
    unsigned int uiSecondsToSleepPerUpdate;   // +0xB68
    unsigned int uiSleepSeconds;   // +0xB6C
    uint64_t uiUnknownB70;
    uint64_t uiUnknownB78;
    class NiAVObject* p1stPersonTorso;   // +0xB80
    class NiAVObject* p1stPersonEye;   // +0xB88
    float fEyeHeight;   // +0xB90
    float fGreetTimer;   // +0xB94
    float fEncumberedTimer;   // +0xB98
    float fPowerAttackTimer;   // +0xB9C
    float fAutoReloadTimer;   // +0xBA0
    float fPivotToFaceCamera;   // +0xBA4
    int ihourstosleep;   // +0xBA8
    int iAmountStolenSold;   // +0xBAC
    unsigned int uiValueStolen;   // +0xBB0
    uint32_t uiUnknownBB4;
    uint32_t uiUnknownBB8;
    float fSortActorDistanceTimer;   // +0xBBC
    float fSitHeadingDelta;   // +0xBC0
    uint32_t uiUnknownBC4;
    class TeleportPath* pPlayerMarkerPath;   // +0xBC8
    unsigned int uiSkillTrainingsThisLevel;   // +0xBD0
    uint32_t uiUnknownBD4;
    class TESClass* pDefaultClass;   // +0xBD8
    uint64_t uiUnknownBE0, uiUnknownBE8, uiUnknownBF0, uiUnknownBF8;
    class AlchemyItem* pPendingPoison;   // +0xC00
    uint64_t iLastPlayingTimeUpdate;   // +0xC08
    uint64_t iTotalPlayingTime;   // +0xC10
    unsigned int iCharacterSeed;   // +0xC18
    uint32_t uiUnknownC1C;
    class TESForm* pLastKnownGoodLocation;   // +0xC20
    uint64_t uiUnknownC28;
    uint64_t uiUnknownC30;
    uint64_t uiUnknownC38;
    uint64_t uiUnknownC40;
    float fDropAngleMod;   // +0xC48
    float fLastDropAngleMod;   // +0xC4C
    uint64_t uiUnknownC50, uiUnknownC58, uiUnknownC60;
    uint32_t uiUnknownC68;
    float fHomingTargetTimer;   // +0xC6C
    uint64_t uiUnknownC70;
    class CombatGroup* pCombatGroup;   // +0xC78
    uint64_t uiUnknownC80, uiUnknownC88, uiUnknownC90;
    BSTArray<EquippedItem, BSTArrayHeapAllocator> LastOneHandItemArray;   // +0xC98
};

namespace UIUtils { void PlayMenuSound(const char* apSoundName); }

MagicSystem::CastingSource FUN_140e11730(Actor* apActor, const BGSEquipSlot* apSlot);   // Actor::GetMagicCastingSource

extern Actor* DAT_1459d6fd0;             // the player as an actor
extern PlayerCharacter* DAT_145aa4388;   // the player character singleton
extern __declspec(thread) void* DAT_146a8c8c8;   // thread-local pointer, meaning unknown

struct MagicEquipParams
{
    const BGSEquipSlot* pEquipSlot;
    bool bQueueEquip;
    bool bForceEquip;
};

class ActorEquipManager
{
protected:
    template <class T, class Params>
    void Unequip(Actor* apEquipper, T apEquipItem, Params& arParams);
    void RestoreLastOneHandItem(Actor* apActor, const BGSObjectInstance& arItem, const BGSEquipSlot* apSlot);
};

// src: PC_PDB_2019 0x140e20060
template <>
void ActorEquipManager::Unequip<SpellItem*, MagicEquipParams>(Actor* apEquipper, SpellItem* apEquipItem, MagicEquipParams& arParams)
{
    BGSEquipType* pEquipType = BGSEquipType::GetFormAsEquipType(apEquipItem);
    const BGSEquipSlot* pSlot = pEquipType ? pEquipType->UnknownVirtual38(0) : 0;
    bool bRestoreOneHandItems = false;
    BGSEquipIndex equipIndex = apEquipper->GetEquipIndex(pSlot);

    if (!arParams.bQueueEquip && apEquipper->IsAttacking(equipIndex))
    {
        ENUM_FORM_ID eType = static_cast<ENUM_FORM_ID>(apEquipItem->cFormType);
        if (eType == kWeapon || eType == kAmmo)
            apEquipper->InterruptAttack();
    }

    if (pSlot)
    {
        if (arParams.pEquipSlot)
            pSlot = arParams.pEquipSlot;
        else
            arParams.pEquipSlot = pSlot;

        if (!arParams.bQueueEquip)
        {
            if (apEquipper->pCurrentProcess)
                apEquipper->pCurrentProcess->ClearEquippedItem(apEquipper, apEquipItem, pSlot);
            bool bUsesHandSlots = (pSlot->uiFlags & 4) != 0;
            if (bUsesHandSlots && !DAT_146a8c8c8)
            {
                apEquipper->HandleItemEquip(true);
                bRestoreOneHandItems = apEquipper == DAT_1459d6fd0 && pSlot->ParentSlotA.size > 1;
            }
        }
    }

    if (apEquipper && arParams.pEquipSlot)
    {
        apEquipper->SetSelectedSpell(FUN_140e11730(apEquipper, arParams.pEquipSlot), 0);
        if (!DAT_146a8c8c8 && apEquipper == DAT_1459d6fd0)
            UIUtils::PlayMenuSound("UIMagicUnselect");
    }

    if (!arParams.bQueueEquip)
    {
        if (bRestoreOneHandItems)
        {
            BSScrapArray<EquippedItem> lastOneHandItemsA;
            for (uint32_t i = 0; i < DAT_145aa4388->LastOneHandItemArray.size; ++i)
                lastOneHandItemsA.Add(DAT_145aa4388->GetLastOneHandItem(i));
            DAT_145aa4388->ClearLastOneHandItems();
            BSScrapArray<EquippedItem>::iterator it(0);
            it = lastOneHandItemsA.begin();
            BSScrapArray<EquippedItem>::iterator itEnd = lastOneHandItemsA.end();
            for (; it != itEnd; ++it)
                RestoreLastOneHandItem(apEquipper, it->item, it->pEquipSlot);
        }
        apEquipper->ResetDamagePerSecond(0);
    }
}
}   // namespace f4m_140e20060
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
