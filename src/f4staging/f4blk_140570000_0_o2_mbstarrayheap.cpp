// src/f4staging/f4blk_140570000_0_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include <new>

// @f4 0x140570d60
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_140570d60 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140570d60 (BGSPerk::AddPerkEntry, BGSPerk::PerkEntryRankSortFunction, layouts)
// src: PDB 1.10.155 (class, member, virtual method and template names)

class Actor;
class BGSObjectInstance;
class BGSSoundDescriptorForm;
class BGSPerk;
class TESConditionItem;
class TESFile;
struct ConditionCheckParams;
enum PERK_ENTRY_TYPE;

// src: PDB 1.10.155 (class BGSPerkEntry, size 0x10)
class BGSPerkEntry
{
public:
    BGSPerkEntry();

    virtual bool CheckConditionFilters(unsigned int aiNumFilterForms, BGSObjectInstance** apFilterForms, ConditionCheckParams& arConditionParams);
    virtual unsigned char GetFunction();
    virtual void* GetFunctionData();
    virtual ~BGSPerkEntry();
    virtual PERK_ENTRY_TYPE GetType() const = 0;
    virtual void ClearData();
    virtual void InitItem(TESForm* apOwner);
    virtual bool Load(TESFile* apFile);
    virtual void SetConditionParams(ConditionCheckParams& arParams, BGSObjectInstance** apFilterForms);
    virtual void SetParent(BGSPerk* apPerk);
    virtual unsigned short GetID() const;
    virtual void ApplyPerkEntry(Actor* apActor) = 0;
    virtual void RemovePerkEntry(Actor* apActor) = 0;

    unsigned char cRank;      // 08
    unsigned char cPriority;  // 09
};

// src: PDB 1.10.155 (class BGSPerk, size 0x98; PerkEntries at 0x68)
class BGSPerk : public TESForm
{
public:
    bool AddPerkEntry(BGSPerkEntry* apPerkEntry);
    // src: PC_PDB_2019 0x140570fa0
    static int PerkEntryRankSortFunction(BGSPerkEntry* apPerkEntry1, BGSPerkEntry* apPerkEntry2);

    void* pFullNameVftable;                                      // 20 (TESFullName)
    BSFixedString FullName;                                      // 28
    void* pDescriptionVftable;                                   // 30 (TESDescription)
    uint64_t unk38;                                              // 38
    uint64_t unk40;                                              // 40
    void* pIconVftable;                                          // 48 (TESIcon)
    BSFixedString IconTextureName;                               // 50
    bool bTrait;                                                 // 58 (PerkData)
    unsigned char cLevel;                                        // 59
    unsigned char cNumRanks;                                     // 5A
    bool bPlayable;                                              // 5B
    bool bHidden;                                                // 5C
    TESConditionItem* pPerkConditionsHead;                       // 60 (TESCondition)
    BSTArray<BGSPerkEntry*, BSTArrayHeapAllocator> PerkEntries;  // 68
    BGSPerk* pNextPerk;                                          // 80
    BGSSoundDescriptorForm* pSound;                              // 88
    BSFixedString SWFFile;                                       // 90 (BSFixedStringCS)
};

// src: PDB 1.10.155 (BSTArray utility templates, defined in header so interprocedural analysis sees arValue is read-only)
template <class T, class TCompare, class TAllocator, class TKey>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, TAllocator>& arArray, const TKey& arValue, TCompare& arFunctor, bool& abFound)
{
    abFound = false;
    unsigned int uiSize = arArray.size;
    if (uiSize == 0)
        return 0;

    int iLow = 0;
    int iHigh = static_cast<int>(uiSize) - 1;
    int iFound = -1;
    while (iLow <= iHigh && iFound == -1) {
        int iMid = iLow + ((iHigh - iLow) >> 1);
        int iCmp = arFunctor(arValue, static_cast<const T*>(arArray.QBuffer())[iMid]);
        if (iCmp > 0)
            iLow = iMid + 1;
        else if (iCmp < 0)
            iHigh = iMid - 1;
        else {
            iFound = iMid;
            abFound = true;
        }
    }
    return static_cast<unsigned int>(iFound != -1 ? iFound : iLow);
}

template <class T, class TCompare, class TAllocator, class TKey>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, TAllocator>& arArray, const TKey& arValue, TCompare& arFunctor)
{
    bool bFound = false;
    return FindFirstGreaterEqualSorted(arArray, arValue, arFunctor, bFound);
}

template <class T, class TAllocator, class TKey>
unsigned int Find(const BSTArray<T, TAllocator>& arArray, const TKey& arValue)
{
    unsigned int uiFound = static_cast<unsigned int>(-1);
    for (unsigned int i = 0; i < arArray.size && uiFound == static_cast<unsigned int>(-1); ++i) {
        if (static_cast<const T*>(arArray.QBuffer())[i] == arValue)
            uiFound = i;
    }
    return uiFound;
}

template <class T, class TCompare, class TAllocator, class TKey>
unsigned int AddSorted(BSTArray<T, TAllocator>& arArray, const TKey& arValue, TCompare& arFunctor)
{
    unsigned int uiIndex = FindFirstGreaterEqualSorted(arArray, arValue, arFunctor);
    if (uiIndex != static_cast<unsigned int>(-1)) {
        BSTArrayAllocatorFunctor<TAllocator> allocator(&arArray);
        if (arArray.InsertUninitialized(allocator, arArray.QBuffer(), arArray.QAllocSize(), uiIndex, sizeof(T))) {
            T* pSlot = &static_cast<T*>(arArray.QBuffer())[uiIndex];
            if (pSlot)
                new (pSlot) T(arValue);
        }
    }
    return uiIndex;
}

// src: PC_PDB_2019 0x140570d60
bool BGSPerk::AddPerkEntry(BGSPerkEntry* apPerkEntry)
{
    if (apPerkEntry && Find(PerkEntries, apPerkEntry) == static_cast<unsigned int>(-1)) {
        AddSorted(PerkEntries, apPerkEntry, PerkEntryRankSortFunction);
        apPerkEntry->SetParent(this);
        return true;
    }
    return false;
}
}   // namespace f4m_140570d60
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
