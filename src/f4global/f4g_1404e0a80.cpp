#include "f4_common.h"
#include "BSSimpleList.h"

// src: PC_PDB_2019 0x1404e0a80
// Shared/TESForms/Gameplay/TESScript.cpp

struct ACTION_OBJECT
{
    uint32_t m_unk00; // +0x00
};

extern "C"
{
    void FUN_1404e5bb0(BSSimpleList<ACTION_OBJECT*>* apNode);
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

inline void operator delete(void* apBlock)
{
    FreeMemory(apBlock);
}

class ActionList : public BSSimpleList<ACTION_OBJECT*>
{
public:
    ~ActionList()
    {
        FUN_1404e5bb0(this);
    }
};

class ScriptLocals
{
public:
    void ClearActionList();

private:
    void* m_pMasterScript;      // +0x00
    char m_cFlags;              // +0x08
    ActionList* m_pActionList;  // +0x10
    void* m_pLocalList;         // +0x18
    void* m_pScriptEffectData;  // +0x20
};

void ScriptLocals::ClearActionList()
{
    if (!m_pActionList)
        return;

    while (m_pActionList->m_item)
    {
        ActionList* pList = m_pActionList;
        ACTION_OBJECT* pItem = pList->m_item;
        ActionList* pNext = (ActionList*)pList->m_pkNext;
        if (pNext)
        {
            pList->m_pkNext = pNext->m_pkNext;
            pList->m_item = pNext->m_item;
            pNext->m_pkNext = 0;
            delete pNext;
        }
        else
        {
            pList->m_item = 0;
        }

        delete pItem;
    }

    delete m_pActionList;
    m_pActionList = 0;
}
