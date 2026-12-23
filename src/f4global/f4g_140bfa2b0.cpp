#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "Workshop_WorkshopMenuNode.h"

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

class BGSKeyword;

template <unsigned int T>
class BGSTypedKeywordValueArray
{
public:
    bool HasKeyword(BGSKeyword* apKeyword) const;

    void* pArray;
    unsigned int uiSize;
    unsigned int uiPad0C;
};

class BGSConstructibleObject : public TESForm
{
public:
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    TESForm* pCreatedItem;
    uint64_t unk68;
    uint64_t unk70;
    BGSTypedKeywordValueArray<9> FilterKeywordA;
};

class BGSListForm : public TESForm
{
public:
    TESForm* GetItemAtIndex(unsigned int auiIndex);
};

namespace Workshop
{
    bool WorkshopCanShowRecipe(BGSConstructibleObject* apRecipe, BGSKeyword* apKeyword);
}

struct lambda_f900566ad1640050df7fcc79fa00cf16;

BSContainer::ForEachResult FUN_140bf9380(
    const lambda_f900566ad1640050df7fcc79fa00cf16& arFunc,
    TESForm* apForm,
    unsigned short ausRow,
    unsigned int auiColumn,
    unsigned int auiUniqueID,
    bool abVisible);

struct lambda_364e9d120db458f83811d7eccd6fed47
{
    BGSConstructibleObject*& pobj;
    bool& hasArtObj;
    lambda_f900566ad1640050df7fcc79fa00cf16& arForEachFunc;
    Workshop::WorkshopMenuNode* const& pThis;
    unsigned int& uiindex;
    unsigned short& uicolumn;
    bool& abVisible;

    lambda_364e9d120db458f83811d7eccd6fed47(
        BGSConstructibleObject*& aPobj,
        bool& aHasArtObj,
        lambda_f900566ad1640050df7fcc79fa00cf16& aForEachFunc,
        Workshop::WorkshopMenuNode* const& aThis,
        unsigned int& aIndex,
        unsigned short& aColumn,
        bool& aVisible)
        : pobj(aPobj)
        , hasArtObj(aHasArtObj)
        , arForEachFunc(aForEachFunc)
        , pThis(aThis)
        , uiindex(aIndex)
        , uicolumn(aColumn)
        , abVisible(aVisible)
    {
    }
};

class TESDataHandler
{
public:
    template <typename T>
    void ForEachFormOfType_140bfc7d0(ENUM_FORM_ID aFormType, const T& arFunc);
};

extern TESDataHandler* DAT_1458cf080;

inline bool IsFormDeleted(const TESForm* apForm)
{
    return (apForm->iFormFlags & 0x20) != 0;
}

struct lambda_d1ab9ddcb7088005ab87464afe58528c
{
    Workshop::WorkshopMenuNode*& pnode;
    lambda_f900566ad1640050df7fcc79fa00cf16& arForEachFunc;
    Workshop::WorkshopMenuNode* const pThis;
    unsigned int& uiindex;
    unsigned short& uicolumn;
    bool& abVisible;
    bool& bfound;

    BSContainer::ForEachResult operator()(TESForm* apForm) const;
};

// src: PC_PDB_2019 0x140bfa2b0
BSContainer::ForEachResult lambda_d1ab9ddcb7088005ab87464afe58528c::operator()(TESForm* apForm) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    if (apForm && !IsFormDeleted(apForm))
    {
        BGSConstructibleObject* pobj = static_cast<BGSConstructibleObject*>(apForm);
        if (pnode->pFilterKeyword && pobj->FilterKeywordA.HasKeyword(pnode->pFilterKeyword))
        {
            if (Workshop::WorkshopCanShowRecipe(pobj, pnode->pFilterKeyword) || pnode->ChildA.size > 0)
            {
                if (pobj->pCreatedItem->cFormType == 0x5e)
                {
                    TESForm* pItemForm = static_cast<BGSListForm*>(pobj->pCreatedItem)->GetItemAtIndex(0);
                    bool hasArtObj = false;
                    DAT_1458cf080->ForEachFormOfType_140bfc7d0(
                        static_cast<ENUM_FORM_ID>(0x81),
                        lambda_364e9d120db458f83811d7eccd6fed47(pobj, hasArtObj, arForEachFunc, pThis, uiindex, uicolumn, abVisible));
                    if (!hasArtObj)
                    {
                        FUN_140bf9380(
                            arForEachFunc,
                            pItemForm,
                            static_cast<Workshop::WorkshopMenuNode**>(pThis->ChildA.QBuffer())[uiindex]->uiRow,
                            uicolumn++,
                            static_cast<Workshop::WorkshopMenuNode**>(pThis->ChildA.QBuffer())[uiindex]->uiUniqueID,
                            abVisible);
                    }
                }
                else
                {
                    TESForm* pItemForm = (pnode->ChildA.size > 0 && static_cast<Workshop::WorkshopMenuNode**>(pnode->ChildA.QBuffer())[0]->pForm)
                        ? static_cast<Workshop::WorkshopMenuNode**>(pnode->ChildA.QBuffer())[0]->pForm
                        : pobj->pCreatedItem;
                    FUN_140bf9380(
                        arForEachFunc,
                        pItemForm,
                        static_cast<Workshop::WorkshopMenuNode**>(pThis->ChildA.QBuffer())[uiindex]->uiRow,
                        uicolumn++,
                        static_cast<Workshop::WorkshopMenuNode**>(pThis->ChildA.QBuffer())[uiindex]->uiUniqueID,
                        abVisible);
                }

                bfound = true;
                result = BSContainer::Stop;
            }
        }
    }
    return result;
}
