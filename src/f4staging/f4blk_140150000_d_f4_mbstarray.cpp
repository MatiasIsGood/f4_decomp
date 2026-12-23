// src/f4staging/f4blk_140150000_d_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "TESForm.h"

// @f4 0x14015d6d0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14015d6d0 {
// src: PC_PDB_2019 (TESLeveledList, INSTANCE_FILTER, LEVELED_OBJECT, TESGlobal, TESLevItem, TESLevCharacter, TESLevSpell layouts & signatures)
// src: fnv_decomp src/fallout_shared/tesleveledlist.cpp (TESLeveledList::CalculateCurrentForm structural reference)

#define BSTARRAY_SPECIAL_MEMBERS

class BGSKeyword;
class ContainerItemExtra;
struct INSTANCE_FILTER;

// src: PC_PDB_2019 (Actor::GetLevel 0x140d79e90)
class Actor {
public:
    unsigned short GetLevel() const;
};

extern Actor* DAT_145aa4388; // PlayerCharacter singleton

namespace BSRandom {
unsigned int UnsignedInt(unsigned int auiMax);                       // 0x141b12c80
unsigned int UnsignedInt(unsigned int auiMin, unsigned int auiMax);  // 0x141b12d20
} // namespace BSRandom

// src: PC_PDB_2019 (TESGlobal, size 0x38)
class TESGlobal : public TESForm {
public:
    char cFormEditorID[0x10]; // BSStringT<char,-1,DynamicMemoryManagementPol> (+0x20)
    float fValue;             // +0x30
};

// src: PC_PDB_2019 (TESBoundObject, size 0x68)
class TESBoundObject : public TESForm {
public:
    unsigned char boundData[0x48]; // +0x20..0x68
};

// src: PC_PDB_2019
template <class T0, class T1>
struct BSTTuple {
    T0 first;
    T1 second;
};

// src: PC_PDB_2019
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray(const BSTArray& aCopy);

    ~BSTArray() {
        if (this->QBuffer()) {
            this->Deallocate();
            this->size = 0;
        }
    }

    template <class U, class OtherAllocator>
    bool CopyTo(BSTArray<U, OtherAllocator>& arDestArray) const;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray(const BSScrapArray& aCopy) : BSTArray<T, BSScrapArrayAllocator>(aCopy) {}
};

// src: PC_PDB_2019 (INSTANCE_FILTER, size 0x28)
struct INSTANCE_FILTER {
    unsigned int uiLevelOverride;                                      // +0x00
    unsigned char cTierStartLevel;                                     // +0x04
    unsigned char cAltLevelsPerTier;                                   // +0x05
    bool bEpic;                                                        // +0x06
    BSScrapArray<BSTTuple<BGSKeyword*, unsigned int> > KeywordChanceA; // +0x08

    const INSTANCE_FILTER& operator=(const INSTANCE_FILTER& arSource) {
        uiLevelOverride = arSource.uiLevelOverride;
        cTierStartLevel = arSource.cTierStartLevel;
        cAltLevelsPerTier = arSource.cAltLevelsPerTier;
        arSource.KeywordChanceA.CopyTo(KeywordChanceA);
        bEpic = arSource.bEpic;
        return *this;
    }
};

// src: PC_PDB_2019 (LEVELED_OBJECT, size 0x18)
struct LEVELED_OBJECT {
    TESForm* pForm;                 // +0x00
    ContainerItemExtra* pItemExtra; // +0x08
    unsigned short sCount;          // +0x10
    unsigned short sLevel;          // +0x12
    unsigned char cChanceNone;      // +0x14
};

enum LeveledListAllBelowForce {
    LL_ALL_BELOW_DEFAULT = 0,
    LL_ALL_BELOW_FORCE = 1,
    LL_ALL_BELOW_SHIFT_UP = 2
};

struct KeywordChanceFunctor {
    INSTANCE_FILTER* pFilter;
};

// BGSTypedFormValuePair::ForEachPair<lambda> (0x14015e4d0)
void FUN_14015e4d0(const KeywordChanceFunctor& arFunc, const void* apPairs);

namespace {
void RunEpicAdjustment(unsigned short aPlayerLevel, int& arTargetLevel, INSTANCE_FILTER& arOutInstanceFilter);
}

class TESLevItem;
class TESLevCharacter;
class TESLevSpell;

// src: PC_PDB_2019 (TESLeveledList, size 0x30)
class TESLeveledList : public BaseFormComponent {
public:
    virtual unsigned char GetChanceNone();                                   // slot 7 (+0x38)
    virtual bool GetMultCalc();                                              // slot 8 (+0x40)
    virtual int GetMaxLevelDifference();                                     // slot 9 (+0x48)
    virtual const char* GetOverrideName();                                   // slot 10 (+0x50)
    virtual bool GetCanContainFormsOfType(ENUM_FORM_ID aeType) const = 0;    // slot 11 (+0x58)

    TESGlobal* pChanceGlobal;          // +0x08
    void* pKeywordChanceA;             // +0x10
    LEVELED_OBJECT* pLeveledListA;     // +0x18
    LEVELED_OBJECT** pScriptAddedListA;// +0x20
    unsigned char ucScriptListCount;   // +0x28
    unsigned char ucBaseListCount;     // +0x29
    unsigned char cChanceNone;         // +0x2a
    unsigned char cLLFlags;            // +0x2b
    unsigned char cMaxUseAllCount;     // +0x2c

    TESGlobal* GetSpecialGlobal() const;

    bool GetCalcAllBelow() const {
        return (cLLFlags & 1) != 0;
    }

    unsigned int QMaxListIndex() const {
        return 0xff;
    }

    void AddKeywordChancesToInstanceFilter(INSTANCE_FILTER& arFilter) const {
        KeywordChanceFunctor func;
        func.pFilter = &arFilter;
        FUN_14015e4d0(func, pKeywordChanceA);
    }

    static TESLeveledList* GetFormAsLeveledList(TESForm* apForm);

protected:
    void CalculateCurrentForm(
        unsigned short asLevel,
        TESForm*& apOutForm,
        unsigned short& asOutCount,
        ContainerItemExtra*& apOutExtra,
        INSTANCE_FILTER& arOutInstanceFilter,
        bool abRecurse,
        LeveledListAllBelowForce aeAllBelowForce,
        bool abEpicLoot,
        bool abClampToPlayer);
};

// src: PC_PDB_2019 (TESLevItem, TESLevCharacter, TESLevSpell: TESLeveledList at +0x68)
class TESLevItem : public TESBoundObject, public TESLeveledList {};
class TESLevCharacter : public TESBoundObject, public TESLeveledList {};
class TESLevSpell : public TESBoundObject, public TESLeveledList {};

inline TESLeveledList* TESLeveledList::GetFormAsLeveledList(TESForm* apForm) {
    if (apForm) {
        int iFormType = apForm->cFormType;
        if (iFormType == 0x2e) {
            return static_cast<TESLevItem*>(apForm);
        } else if (iFormType == 0x38) {
            return static_cast<TESLevCharacter*>(apForm);
        } else if (iFormType == 0x55) {
            return static_cast<TESLevSpell*>(apForm);
        }
    }
    return 0;
}

void TESLeveledList::CalculateCurrentForm(
    unsigned short asLevel,
    TESForm*& apOutForm,
    unsigned short& asOutCount,
    ContainerItemExtra*& apOutExtra,
    INSTANCE_FILTER& arOutInstanceFilter,
    bool abRecurse,
    LeveledListAllBelowForce aeAllBelowForce,
    bool abEpicLoot,
    bool abClampToPlayer)
{
    apOutForm = 0;
    asOutCount = 0;
    apOutExtra = 0;

    unsigned char ucChanceNone = GetChanceNone();
    if (ucChanceNone > 0) {
        int iRoll = BSRandom::UnsignedInt(0, 100);
        if (iRoll < ucChanceNone) {
            return;
        }
    }

    int iMaxLevel = asLevel;
    {
        int itargetlevel = iMaxLevel;
        unsigned int uiEpicRoll = BSRandom::UnsignedInt(100);
        unsigned short usPlayerLevel = DAT_145aa4388->GetLevel();

        if (!abEpicLoot) {
            TESGlobal* pSpecial = GetSpecialGlobal();
            if (pSpecial && uiEpicRoll < static_cast<unsigned int>(pSpecial->fValue)) {
                RunEpicAdjustment(usPlayerLevel, itargetlevel, arOutInstanceFilter);
                abEpicLoot = true;
                arOutInstanceFilter.bEpic = abEpicLoot;
                iMaxLevel = itargetlevel;
            }
        }

        if (abClampToPlayer && !abEpicLoot) {
            if (usPlayerLevel < iMaxLevel) {
                iMaxLevel = usPlayerLevel;
            }
        }
    }

    int iMinLevel = iMaxLevel;
    if ((GetCalcAllBelow() && aeAllBelowForce == LL_ALL_BELOW_DEFAULT) || aeAllBelowForce == LL_ALL_BELOW_FORCE) {
        int iMaxDiff = GetMaxLevelDifference();
        if (iMaxDiff) {
            iMinLevel = asLevel - iMaxDiff;
        } else {
            iMinLevel = -1;
        }
    }

    bool bShiftUp = (aeAllBelowForce == LL_ALL_BELOW_SHIFT_UP);
    unsigned int uiFirstIndex = static_cast<unsigned int>(-1);
    bool bDone = false;
    int iLastLevel = 0;
    bool bFoundRange = false;
    unsigned char ucChoices = 1;

    LEVELED_OBJECT* pList = pLeveledListA;
    if (pList) {
        for (unsigned char i = 0; i < ucBaseListCount && !bDone; ++i) {
            int iEntryLevel = pList[i].sLevel;
            if (iEntryLevel > iMaxLevel) {
                if (bShiftUp) {
                    if (iMinLevel == iMaxLevel) {
                        ucChoices = 1;
                        iLastLevel = 0;
                        uiFirstIndex = static_cast<unsigned int>(-1);
                        iMinLevel = iEntryLevel;
                    }
                    iMaxLevel = iEntryLevel;
                    bShiftUp = false;
                } else {
                    bDone = true;
                }
            }
            if (!bDone) {
                if (iEntryLevel > iLastLevel && (iLastLevel == 0 || !bFoundRange)) {
                    if (iEntryLevel >= iMinLevel) {
                        bFoundRange = true;
                    }
                    ucChoices = 1;
                    uiFirstIndex = i;
                    iLastLevel = iEntryLevel;
                } else {
                    ++ucChoices;
                }
            }
        }
    }

    INSTANCE_FILTER outInstanceFilter(arOutInstanceFilter);
    if (uiFirstIndex <= QMaxListIndex()) {
        unsigned int uiPick = uiFirstIndex + BSRandom::UnsignedInt(0, ucChoices);
        if (pList[uiPick].cChanceNone) {
            if (BSRandom::UnsignedInt(0, 100) <= pList[uiPick].cChanceNone) {
                return;
            }
        }

        TESForm* pForm = pList[uiPick].pForm;
        unsigned short usCount = pList[uiPick].sCount;
        AddKeywordChancesToInstanceFilter(outInstanceFilter);
        outInstanceFilter.uiLevelOverride = iMaxLevel;
        ContainerItemExtra* pExtra = pList[uiPick].pItemExtra;

        TESLeveledList* pSubList = GetFormAsLeveledList(pList[uiPick].pForm);
        if (pSubList && abRecurse) {
            TESForm* psubform = 0;
            unsigned short ussubcount = 0;
            ContainerItemExtra* psubextra = 0;
            pSubList->CalculateCurrentForm(
                static_cast<unsigned short>(iMaxLevel),
                psubform,
                ussubcount,
                psubextra,
                outInstanceFilter,
                abRecurse,
                aeAllBelowForce,
                abEpicLoot,
                abClampToPlayer);
            pForm = psubform;
            usCount *= ussubcount;
            if (psubextra) {
                pExtra = psubextra;
            }
        }

        apOutForm = pForm;
        asOutCount = usCount;
        apOutExtra = pExtra;
        arOutInstanceFilter = outInstanceFilter;
    }
}
}   // namespace f4m_14015d6d0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
