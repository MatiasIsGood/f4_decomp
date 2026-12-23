#include "f4_common.h"
#include "BSSimpleList.h"

// src: PC_PDB_2019 0x1404e31f0
// Shared/TESForms/Gameplay/TESScript.cpp

struct ScriptVariable
{
    ScriptVariable(ScriptVariable* apOther);

    uint64_t unk00; // +0x00
    uint64_t unk08; // +0x08
    uint64_t unk10; // +0x10
    uint64_t unk18; // +0x18
};

class Script
{
public:
    static void CopyVariableList(BSSimpleList<ScriptVariable*>* pCopyFromList,
                                 BSSimpleList<ScriptVariable*>* pCopyToList,
                                 Script* apUnused);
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

// Allocates one list node holding the copied variable, or returns null.
inline BSSimpleList<ScriptVariable*>* NewListNode(ScriptVariable* apCopy)
{
    BSSimpleList<ScriptVariable*>* pNew = new BSSimpleList<ScriptVariable*>;
    if (pNew)
    {
        pNew->m_item = apCopy;
        pNew->m_pkNext = 0;
    }
    else
    {
        return 0;
    }
    return pNew;
}

void Script::CopyVariableList(BSSimpleList<ScriptVariable*>* pCopyFromList,
                              BSSimpleList<ScriptVariable*>* pCopyToList,
                              Script* apUnused)
{
    if (!pCopyToList)
        return;
    if (!pCopyFromList)
        return;

    for (BSSimpleList<ScriptVariable*>* pNode = pCopyFromList; pNode;)
    {
        if (!pNode->m_pkNext && !pNode->m_item)
            break;

        ScriptVariable* pCopy = new ScriptVariable(pNode->m_item);
        if (pCopy)
        {
            BSSimpleList<ScriptVariable*>* pTail = pCopyToList;
            while (pTail->m_pkNext)
                pTail = pTail->m_pkNext;

            if (pTail->m_item)
                pTail->m_pkNext = NewListNode(pCopy);
            else
                pTail->m_item = pCopy;
        }

        pNode = pNode->m_pkNext;
    }
}
