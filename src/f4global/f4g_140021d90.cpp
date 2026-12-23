#include "f4_common.h"
#include "Setting.h"

extern int32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

extern "C" __declspec(dllimport) int __stdcall _stricmp(const char*, const char*);
void FUN_141b0f450(void*, void*);
void* FUN_141b0efd0(void*, int, int, int);

struct MemoryContextScope
{
    uint32_t saved;
    MemoryContextScope(uint32_t ctx)
    {
        saved = DAT_146a8c9c0;
        DAT_146a8c9c0 = ctx;
    }
    ~MemoryContextScope()
    {
        DAT_146a8c9c0 = saved;
    }
};

void SettingCollectionList<Setting>::Add(Setting* apSetting)
{
    MemoryContextScope scope(0x63);

    BSSimpleList<Setting*>* list = &SettingsA;
    BSSimpleList<Setting*>* node = (list->m_pkNext != 0 || list->m_item != 0) ? &SettingsA : 0;
    while (node != 0)
    {
        const char* k1 = (&node->m_item)[0]->pKey;
        const char* k2 = (&apSetting->pKey)[0];
        if (_stricmp(k1, k2) == 0)
            return;
        node = node->m_pkNext;
    }

    if (apSetting != 0)
    {
        if (list->m_item != 0)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(DAT_1438cc980, 0x10, 0, 0);
            BSSimpleList<Setting*>* newNode;
            if (memory != 0)
            {
                newNode = (BSSimpleList<Setting*>*)memory;
                newNode->m_item = list->m_item;
                newNode->m_pkNext = 0;
            }
            else
            {
                newNode = 0;
            }
            newNode->m_pkNext = list->m_pkNext;
            list->m_pkNext = newNode;
        }
        list->m_item = apSetting;
    }
}
