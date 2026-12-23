// src/f4staging/f4blk_1405b0000_3_f5_mbsscraparray-bstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "TESForm.h"

// @f4 0x1405b3270
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1405b3270 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BGSHeadPart;
class BGSAttackDataMap;
class TESRace;

// The scrap-allocated array's members (the game's inline forms).
template<class TElement> class BSTArray<TElement, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ~BSTArray() { Clear(true); }

    void DestructItems(unsigned int auiStartIndex, unsigned int auiCount)
    {
        TElement* pItems = static_cast<TElement*>(QBuffer()) + auiStartIndex;
        for (unsigned int i = 0; i < auiCount; ++i)
            pItems[i].~TElement();
    }

    void Clear(bool abFreeMemory)
    {
        if (QBuffer())
        {
            DestructItems(0, size);
            if (abFreeMemory)
                Deallocate();
            size = 0;
        }
    }

    void InitialReserve(unsigned int auiCount)
    {
        BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiCount, sizeof(TElement));
    }
};

template<class TElement> class BSScrapArray : public BSTArray<TElement, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
    explicit BSScrapArray(unsigned int auiReserveSize)
    {
        this->InitialReserve(auiReserveSize);
    }
};

namespace BSContainer
{
    enum ForEachResult : int
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

template<class T> class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

namespace BGSCharacterTint
{
    enum EntrySlot
    {
        ENTRY_SLOT_SKIN_TONE = 12
    };

    namespace Template
    {
        class Groups;
    }

    class Entry;

    class Entries : public BSTArray<Entry*, BSTArrayHeapAllocator>
    {
    public:
        Entry* GetFirstEntryForSlot(const Template::Groups* apGroups, EntrySlot aeSlot) const;
    };
}

class PlayerCharacter
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058;
    uint64_t unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8;
    uint64_t unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278, unk280, unk288, unk290, unk298;
    uint64_t unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358;
    uint64_t unk360, unk368, unk370, unk378, unk380, unk388, unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8;
    uint64_t unk3c0, unk3c8, unk3d0, unk3d8, unk3e0, unk3e8, unk3f0, unk3f8, unk400, unk408, unk410, unk418;
    uint64_t unk420, unk428, unk430, unk438, unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4a0, unk4a8, unk4b0, unk4b8, unk4c0, unk4c8, unk4d0, unk4d8;
    uint64_t unk4e0, unk4e8, unk4f0, unk4f8, unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578, unk580, unk588, unk590, unk598;
    uint64_t unk5a0, unk5a8, unk5b0, unk5b8, unk5c0, unk5c8, unk5d0, unk5d8, unk5e0, unk5e8, unk5f0, unk5f8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638, unk640, unk648, unk650, unk658;
    uint64_t unk660, unk668, unk670, unk678, unk680, unk688, unk690, unk698, unk6a0, unk6a8, unk6b0, unk6b8;
    uint64_t unk6c0, unk6c8, unk6d0, unk6d8, unk6e0, unk6e8, unk6f0, unk6f8, unk700, unk708, unk710, unk718;
    uint64_t unk720, unk728, unk730, unk738, unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7a0, unk7a8, unk7b0, unk7b8, unk7c0, unk7c8, unk7d0, unk7d8;
    uint64_t unk7e0, unk7e8, unk7f0, unk7f8, unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878, unk880, unk888, unk890, unk898;
    uint64_t unk8a0, unk8a8, unk8b0, unk8b8, unk8c0, unk8c8, unk8d0, unk8d8, unk8e0, unk8e8, unk8f0, unk8f8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938, unk940, unk948, unk950, unk958;
    uint64_t unk960, unk968, unk970, unk978, unk980, unk988, unk990, unk998, unk9a0, unk9a8, unk9b0, unk9b8;
    uint64_t unk9c0, unk9c8, unk9d0, unk9d8, unk9e0, unk9e8, unk9f0, unk9f8, unka00, unka08, unka10, unka18;
    uint64_t unka20, unka28, unka30, unka38, unka40, unka48, unka50, unka58, unka60, unka68, unka70, unka78;
    uint64_t unka80, unka88, unka90, unka98, unkaa0, unkaa8, unkab0, unkab8, unkac0, unkac8, unkad0, unkad8;
    uint64_t unkae0, unkae8, unkaf0, unkaf8, unkb00, unkb08, unkb10, unkb18, unkb20, unkb28, unkb30, unkb38;
    uint64_t unkb40, unkb48, unkb50, unkb58, unkb60, unkb68, unkb70, unkb78, unkb80, unkb88, unkb90, unkb98;
    uint64_t unkba0, unkba8, unkbb0, unkbb8, unkbc0, unkbc8, unkbd0, unkbd8, unkbe0, unkbe8, unkbf0, unkbf8;
    uint64_t unkc00, unkc08, unkc10, unkc18, unkc20, unkc28, unkc30, unkc38, unkc40, unkc48, unkc50, unkc58;
    uint64_t unkc60, unkc68, unkc70, unkc78, unkc80, unkc88, unkc90, unkc98, unkca0, unkca8, unkcb0, unkcb8;
    uint64_t unkcc0, unkcc8, unkcd0, unkcd8, unkce0, unkce8, unkcf0, unkcf8;
    BGSCharacterTint::Entries* pTintingData;
    uint64_t unkd08;
    TESRace* pCharGenRace;
};

extern NiPointer<PlayerCharacter> pPlayer;

class BGSAttackDataForm : public BaseFormComponent
{
public:
    void SetAttackDataMap(BGSAttackDataMap* apMap);

    BGSAttackDataMap* pAttackDataMap;
};

enum SEX
{
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

class TESRace : public TESForm
{
public:
    struct FaceRelatedData
    {
        const BGSCharacterTint::Template::Groups* pTintGroups;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        BSTArray<BGSHeadPart*, BSTArrayHeapAllocator>* pHeadPartsA;
    };

    bool GetFlag(unsigned int auiBit) const { return ((uiRaceFlags >> auiBit) & 1) != 0; }

    uint64_t unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090;
    BGSAttackDataForm AttackDataForm;
    uint64_t unk0a8, unk0b0, unk0b8, unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100;
    uint64_t unk108, unk110, unk118, unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160;
    uint64_t unk168, unk170, unk178, unk180, unk188, unk190, unk198;
    unsigned int uiRaceFlags;
    unsigned int unk1a4;
    uint64_t unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8, unk200;
    uint64_t unk208, unk210, unk218, unk220, unk228, unk230, unk238, unk240, unk248, unk250, unk258, unk260;
    uint64_t unk268, unk270, unk278, unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8, unk2c0;
    uint64_t unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8, unk300, unk308, unk310, unk318, unk320;
    uint64_t unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378, unk380;
    uint64_t unk388, unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8, unk3c0, unk3c8, unk3d0, unk3d8, unk3e0;
    uint64_t unk3e8, unk3f0, unk3f8, unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438, unk440;
    uint64_t unk448, unk450, unk458, unk460, unk468, unk470, unk478, unk480, unk488, unk490, unk498, unk4a0;
    uint64_t unk4a8, unk4b0, unk4b8, unk4c0, unk4c8, unk4d0, unk4d8, unk4e0, unk4e8, unk4f0, unk4f8, unk500;
    uint64_t unk508, unk510, unk518, unk520, unk528, unk530, unk538, unk540, unk548, unk550, unk558, unk560;
    uint64_t unk568, unk570, unk578, unk580, unk588, unk590, unk598, unk5a0, unk5a8, unk5b0, unk5b8, unk5c0;
    uint64_t unk5c8, unk5d0, unk5d8, unk5e0, unk5e8, unk5f0, unk5f8, unk600, unk608, unk610, unk618, unk620;
    uint64_t unk628, unk630, unk638, unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678, unk680;
    uint64_t unk688, unk690;
    FaceRelatedData* pFaceRelatedData[2];
};

class TESActorBase : public TESForm
{
public:
    uint64_t unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8, unk0c0, unk0c8, unk0d0, unk0d8;
    uint64_t unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170;
    BGSAttackDataForm AttackDataForm;
    uint64_t unk188, unk190, unk198, unk1a0, unk1a8;
};

class TESRaceForm : public BaseFormComponent
{
public:
    virtual bool SwitchRace(TESRace* apRace);

    TESRace* pFormRace;
};

class TESNPC;

namespace TESNPCHelper
{
    struct MergeHeadPartsFunctor
    {
        MergeHeadPartsFunctor(BSScrapArray<BGSHeadPart*>& arFlattened, unsigned int& aruiSize) : rFlattened(arFlattened), ruiSize(aruiSize) {}
        BSContainer::ForEachResult operator()(BGSHeadPart* apPart) const;

        BSScrapArray<BGSHeadPart*>& rFlattened;
        unsigned int& ruiSize;
    };
}

class TESNPC : public TESActorBase, public TESRaceForm
{
public:
    virtual bool SwitchRace(TESRace* apRace);

    SEX GetSex();
    void CalculateBodyTintColor(NiColorA& arColor, BGSCharacterTint::Entry* apEntry, bool abA, bool abB);
    void GenerateFlattenedHeadPartArray(BSScrapArray<BGSHeadPart*>& arFlattened) const;
    void CopyHeadPartsFrom(BGSHeadPart* const* apSource, unsigned int auiCount, BGSHeadPart**& arpDest, unsigned int& aruiUsed);
    template<class F> void ForEachHeadPart(const F& arFunctor) const;
    static void SetAlternateHeadPartList(const TESNPC* apNPC, BGSHeadPart** apParts, unsigned int auiCount);

    uint64_t unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218;
    uint64_t unk220, unk228, unk230, unk238, unk240, unk248, unk250, unk258, unk260;
    TESRace* pOriginalRace;
    TESNPC* pFaceNPC;
    float fMorphWeightX;
    float fMorphWeightY;
    float fMorphWeightZ;
    float fHeight;
    float fHeightMax;
};

// Q14: pointer iterator of the race's head-part array
template<class T> struct ArrayIterator
{
    ArrayIterator(T* apItem) : pItem(apItem) {}
    bool operator!=(const ArrayIterator& arOther) const { return pItem != arOther.pItem; }
    ArrayIterator& operator++() { ++pItem; return *this; }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: PC_PDB_2019 0x1405b3270
bool TESNPC::SwitchRace(TESRace* apRace)
{
    bool bIsPlayer = GetFormID() == 7;
    TESRace* pOldRace = pFormRace;
    if (!apRace)
        apRace = pOriginalRace;
    if (!apRace || apRace == pOldRace)
        return false;

    SetAlternateHeadPartList(this, nullptr, 0);
    if (pPlayer && bIsPlayer && pPlayer->pTintingData->size)
    {
        TESRace::FaceRelatedData* pFaceData = pOldRace->pFaceRelatedData[GetSex()];
        if (pFaceData && pFaceData->pTintGroups)
        {
            NiColorA newBody;
            // Q14: the tint entries through a named local (register choice)
            BGSCharacterTint::Entries* pEntries = pPlayer->pTintingData;
            CalculateBodyTintColor(newBody, pEntries->GetFirstEntryForSlot(pFaceData->pTintGroups, BGSCharacterTint::ENTRY_SLOT_SKIN_TONE), true, false);
        }
    }

    if (pOriginalRace == apRace)
    {
        pFormRace = apRace;
        RemoveChange(0x2000000);
        pOriginalRace = nullptr;
    }
    else if (!apRace->GetFlag(27) && !apRace->GetFlag(26))
    {
        pFormRace = apRace;
        AddChange(0x2000000);
        // Q14: a bool local set in two steps (keeps the setne/test form)
        bool doMergeHeadParts = true;
        if (bIsPlayer)
            doMergeHeadParts = apRace != pPlayer->pCharGenRace;
        if (doMergeHeadParts)
        {
            BSScrapArray<BGSHeadPart*> flattenedHeadPartsA(0x20);
            GenerateFlattenedHeadPartArray(flattenedHeadPartsA);
            BGSHeadPart** ptempHeadPartsA = nullptr;
            unsigned int uiusedFlags = 0;
            if (flattenedHeadPartsA.size)
                CopyHeadPartsFrom(static_cast<BGSHeadPart**>(flattenedHeadPartsA.QBuffer()), flattenedHeadPartsA.size, ptempHeadPartsA, uiusedFlags);
            SetAlternateHeadPartList(this, ptempHeadPartsA, uiusedFlags);
        }
        AddChange(0x800);
        if (!pOriginalRace)
            pOriginalRace = pOldRace;
        if (bIsPlayer && !pPlayer->pCharGenRace)
            pPlayer->pCharGenRace = pOriginalRace;
    }
    else
    {
        BSScrapArray<BGSHeadPart*> flattenedHeadPartsA(0x20);
        unsigned int uisize = 0;
        // Q14: inner scope so the functor shares its stack slot
        {
            TESNPCHelper::MergeHeadPartsFunctor functor(flattenedHeadPartsA, uisize);
            TESRace::FaceRelatedData* pFaceData = apRace->pFaceRelatedData[GetSex()];
            if (pFaceData && pFaceData->pHeadPartsA)
            {
                BSTArray<BGSHeadPart*, BSTArrayHeapAllocator>* pRaceParts = pFaceData->pHeadPartsA;
                unsigned int uiCount = pRaceParts->size;
                // Q14: begin set as zero-then-assign and end as a ternary with differently spelled tests (block order and registers)
                ArrayIterator<BGSHeadPart*> pBegin(nullptr);
                if (uiCount > 0)
                    pBegin = ArrayIterator<BGSHeadPart*>(static_cast<BGSHeadPart**>(pRaceParts->QBuffer()));
                ArrayIterator<BGSHeadPart*> pEnd(!uiCount ? nullptr : static_cast<BGSHeadPart**>(pRaceParts->QBuffer()) + uiCount);
                for (ArrayIterator<BGSHeadPart*> pIter = pBegin; pIter != pEnd; ++pIter)
                {
                    if (functor(*pIter) != BSContainer::FER_CONTINUE)
                        break;
                }
            }
            if (apRace->GetFlag(26))
                ForEachHeadPart(functor);
        }

        pFormRace = apRace;
        AddChange(0x2000000);
        // Q14: inner scope so the out-parameters reuse the home slots
        {
            BGSHeadPart** ptempHeadPartsA = nullptr;
            unsigned int uiusedFlags = 0;
            if (flattenedHeadPartsA.size)
                CopyHeadPartsFrom(static_cast<BGSHeadPart**>(flattenedHeadPartsA.QBuffer()), flattenedHeadPartsA.size, ptempHeadPartsA, uiusedFlags);
            // Q14: a clean copy of the out-parameter keeps it in a saved register
            BGSHeadPart** pParts = ptempHeadPartsA;
            SetAlternateHeadPartList(this, pParts, uiusedFlags);
            if (pParts)
                MemoryManager::Instance().Deallocate(pParts, false);
        }
        if (!pOriginalRace)
            pOriginalRace = pOldRace;
        if (bIsPlayer && !pPlayer->pCharGenRace)
            pPlayer->pCharGenRace = pOriginalRace;
    }

    if (fHeight == 0.0f)
        fHeight = 1.0f;
    if (fHeightMax == 0.0f)
        fHeightMax = 1.0f;
    AttackDataForm.SetAttackDataMap(pFormRace->AttackDataForm.pAttackDataMap);
    return true;
}
}   // namespace f4m_1405b3270
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
