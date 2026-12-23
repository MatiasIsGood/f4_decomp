#include "f4_common.h"
#include "BSSimpleList.h"

// src: PC_PDB_2019 0x1404e53f0
// Shared/TESForms/Gameplay/TESScript.cpp

struct ScriptVariable;

extern "C"
{
    bool FUN_1404e69d0(BSSimpleList<ScriptVariable*>* apList);
    void FUN_1404e6d80(BSSimpleList<ScriptVariable*>* apNode, void* apFunctor, void* apArg);
    void FUN_141b0f2e0(char* apBuffer, void* apBlock, bool abUnknown);
    void FUN_141b0f450(char* apBuffer, unsigned int* apInitState);
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
}

inline void FreeMemory(void* apBlock)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, apBlock, false);
}

struct ScriptVariable
{
    ~ScriptVariable()
    {
        if (unk10)
        {
            FreeMemory(unk10);
            unk10 = 0;
        }
    }

    uint64_t unk00;  // +0x00
    uint64_t unk08;  // +0x08
    void*    unk10;  // +0x10
    uint64_t unk18;  // +0x18
};

class Script
{
protected:
    void ClearVariableList();

private:
    unsigned char m_unk00[0x70];                  // +0x00
    BSSimpleList<ScriptVariable*> m_variableList; // +0x70
};

inline void operator delete(void* apBlock)
{
    FreeMemory(apBlock);
}

void Script::ClearVariableList()
{
    BSSimpleList<ScriptVariable*>* pList = &m_variableList;
    while (pList && !FUN_1404e69d0(pList))
    {
        if (pList->m_item)
            delete pList->m_item;

        BSSimpleList<ScriptVariable*>* pNext = pList->m_pkNext;
        if (pNext)
        {
            pList->m_pkNext = pNext->m_pkNext;
            pList->m_item = pNext->m_item;
            pNext->m_pkNext = 0;
            FUN_1404e6d80(pNext, 0, 0);
            delete pNext;
        }
        else
        {
            pList->m_item = 0;
        }
    }
}
