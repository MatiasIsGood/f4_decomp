// src/f4staging/f4blk_140570000_6_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140576af0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140576af0 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSFixedString: the interned string and its out-of-line members)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    void* pData;
};

class DynamicMemoryManagementPol;

// src: PC_PDB_2019 (BSStringT<char, -1, DynamicMemoryManagementPol>)
template <class T, int N, class Policy>
class BSStringT
{
public:
    T* pString;
    unsigned short usLength;
    unsigned short usBufferLength;
};

// src: PC_PDB_2019 (TESForm: the form type at 0x1a)
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    char cData00[0x1a];
    unsigned char ucFormType;   // 0x1a
};

class TESNPC;

// src: PC_PDB_2019 (Actor::GetNPC)
class Actor
{
public:
    TESNPC* GetNPC() const;
};

// src: PC_PDB_2019 (BGSBaseAlias: its ID at 0x18)
class BGSBaseAlias
{
public:
    char cData00[0x18];
    unsigned int uiAliasID;   // 0x18
};

// src: PC_PDB_2019 (TESQuest::GetAlias)
class TESQuest
{
public:
    BGSBaseAlias* GetAlias(const BSFixedString& arName) const;
};

// src: PC_PDB_2019 (BGSRelationship: the parent NPC at 0x20)
class BGSRelationship
{
public:
    static const BGSRelationship* GetRelationship(const TESNPC* apNPC1, const TESNPC* apNPC2);
    const char* GetParentAssociationLabel() const;
    const char* GetChildAssociationLabel() const;

    char cData00[0x20];
    TESNPC* pParent;   // 0x20
};

extern BSFixedString DAT_1459da738;   // "Player"
extern Actor* DAT_145aa4388;          // the player

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const_iterator& operator++() { ++pCurrent; return *this; }
        const T& operator*() const { return *pCurrent; }

        const T* pCurrent;
    };

    template <class F>
    void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            const BSContainer::ForEachResult eResult = arFunctor(*it);
            if (eResult == BSContainer::Stop)
                break;
        }
    }

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }
};

// src: PC_PDB_2019 (BGSQuestInstanceText: which form fills each alias at 0x08; field names assumed)
struct BGSQuestInstanceText
{
    struct AliasForm
    {
        unsigned int uiAliasID;
        unsigned int uiFormID;
    };

    char cData00[8];
    BSTArray<AliasForm, BSTArrayHeapAllocator> AliasFormsA;   // 0x08
};

// Finds the entry of an alias.
struct FindAliasFormVisitor
{
    BSContainer::ForEachResult operator()(const BGSQuestInstanceText::AliasForm& arEntry)
    {
        if (arEntry.uiAliasID == uiAliasID)
        {
            pForm = TESForm::GetFormByNumericID(arEntry.uiFormID);
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }

    unsigned int uiAliasID;
    TESForm* pForm;
};

// src: PC_PDB_2019 (InstanceDataParserFunc: the quest, its instance data, the text being built)
struct InstanceDataParserFunc
{
    const char* GetRelationshipText(const char* apSubTag, const char* apLabel);

    // The NPC a name stands for: the player, or the NPC that fills the quest alias of that name.
    __forceinline void GetNPCForName(const BSFixedString& arName, TESNPC*& arpNPC) const
    {
        if (arName.pData == DAT_1459da738.pData)
        {
            arpNPC = DAT_145aa4388->GetNPC();
        }
        else if (pTextData)
        {
            const BGSBaseAlias* pAlias = pQuest->GetAlias(arName);
            if (pAlias)
            {
                FindAliasFormVisitor kFinder = { pAlias->uiAliasID, 0 };
                pTextData->AliasFormsA.ForEach(kFinder);
                if (kFinder.pForm && kFinder.pForm->ucFormType == 0x2d)
                {
                    arpNPC = reinterpret_cast<TESNPC*>(kFinder.pForm);
                }
            }
        }
    }

    const TESQuest* pQuest;                                     // 0x00
    const BGSQuestInstanceText* pTextData;                      // 0x08
    BSStringT<char, -1, DynamicMemoryManagementPol> ValueString;   // 0x10
};

// The label of the relationship between the two NPCs a quest text names (the player or an alias), seen from the first.
// src: PC_PDB_2019 0x140576af0
const char* InstanceDataParserFunc::GetRelationshipText(const char* apSubTag, const char* apLabel)
{
    const char* pLabel = 0;
    TESNPC* pFirst = 0;
    const BSFixedString subtag(apSubTag);
    GetNPCForName(subtag, pFirst);
    TESNPC* pSecond = 0;
    const BSFixedString label(apLabel);
    GetNPCForName(label, pSecond);
    const BGSRelationship* pRelationship = BGSRelationship::GetRelationship(pFirst, pSecond);
    if (pRelationship)
    {
        pLabel = pRelationship->pParent == pFirst ? pRelationship->GetParentAssociationLabel() : pRelationship->GetChildAssociationLabel();
    }
    return pLabel;
}
}   // namespace f4m_140576af0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
