#include "f4_common.h"
#include "BSSimpleList.h"
#include "Setting.h"

// src: PC_PDB_2019 0x140165be0
// Shared/FormComponents/TESReactionForm.cpp

class TESForm;

class GROUP_REACTION
{
public:
    TESForm* pForm;         // 0x00
    uint32_t unk08;         // 0x08
    int iFightReaction;     // 0x0C
};

class BaseFormComponent
{
public:
    void* pVftable;         // 0x00
};

extern "C"
{
    void FUN_141b0f450(char* apBuffer, unsigned int* apInitState);
    void* FUN_141b0efd0(char* apBuffer, unsigned long long auiSize, unsigned int auiAlign, bool abUnknown);
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
}

inline void* operator new(size_t auiSize)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(DAT_1438cc980, auiSize, 0, false);
}

class MemoryContext
{
public:
    MemoryContext(unsigned int auiContext) : m_uiPrevious(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = auiContext;
    }

    ~MemoryContext() { DAT_146a8c9c0 = m_uiPrevious; }

private:
    unsigned int m_uiPrevious;
};

class TESReactionForm : public BaseFormComponent
{
public:
    void SetFightReaction(TESForm* apForm, int aiFightReaction);

    BSSimpleList<GROUP_REACTION*> m_reactionList;   // 0x08
    unsigned char m_cGroupFormType;                 // 0x18
};

// Allocates one list node holding the new reaction, or returns null.
__forceinline BSSimpleList<GROUP_REACTION*>* NewReactionNode(GROUP_REACTION* apReaction)
{
    BSSimpleList<GROUP_REACTION*>* pNew = new BSSimpleList<GROUP_REACTION*>;
    if (pNew)
    {
        pNew->m_item = apReaction;
        pNew->m_pkNext = 0;
    }
    else
    {
        return 0;
    }
    return pNew;
}

void TESReactionForm::SetFightReaction(TESForm* apForm, int aiFightReaction)
{
    MemoryContext context(98);

    if (!apForm)
        return;

    BSSimpleList<GROUP_REACTION*>* pNode = &m_reactionList;
    while (pNode)
    {
        GROUP_REACTION* pReaction = pNode->m_item;
        if (!pReaction)
            break;
        if (pReaction->pForm == apForm)
        {
            pReaction->iFightReaction = aiFightReaction;
            return;
        }
        pNode = pNode->m_pkNext;
    }

    if (!aiFightReaction)
        return;

    GROUP_REACTION* pNewReaction = new GROUP_REACTION;
    pNewReaction->pForm = apForm;
    pNewReaction->unk08 = 0;
    pNewReaction->iFightReaction = aiFightReaction;

    BSSimpleList<GROUP_REACTION*>* pTail = &m_reactionList;
    while (pTail->m_pkNext)
        pTail = pTail->m_pkNext;

    if (pTail->m_item)
        pTail->m_pkNext = NewReactionNode(pNewReaction);
    else
        pTail->m_item = pNewReaction;
}
