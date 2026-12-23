#include "f4_common.h"
#include "BSSimpleList.h"

// src: PC_PDB_2019 0x14048f570 (Shared/TESForms/World/TESWeatherList.cpp)
// TESWeatherList::FlushList: frees every weather entry, then removes all list nodes.

extern char DAT_1438cc980[];          // the memory manager's storage
extern unsigned int DAT_1438cce00;    // its initialisation fence

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// src: PC_PDB_2019 (global operator delete forwards to the memory manager)
inline void operator delete(void* apMemory)
{
    MemoryManager::GetSingleton().Deallocate(apMemory, false);
}

// src: PC_PDB_2019 (WeatherEntry, reduced: no fields needed here)
struct WeatherEntry
{
};

// BSSimpleList<WeatherEntry*>::RemoveAll(void (*)(BSSimpleList<WeatherEntry*>*, void*), void*)
void FUN_1403994b0(BSSimpleList<WeatherEntry*>* apList, void (*apDeleteFunc)(BSSimpleList<WeatherEntry*>*, void*),
                   void* apUserData);

class TESWeatherList : public BSSimpleList<WeatherEntry*>
{
public:
    void FlushList();
};

void TESWeatherList::FlushList()
{
    for (BSSimpleList<WeatherEntry*>* pNode = this; pNode; pNode = pNode->m_pkNext)
        delete pNode->m_item;

    while (m_pkNext)
    {
        BSSimpleList<WeatherEntry*>* pNext = m_pkNext->m_pkNext;
        m_pkNext->m_pkNext = 0;
        if (m_pkNext)
        {
            BSSimpleList<WeatherEntry*>* pNode = m_pkNext;
            FUN_1403994b0(pNode, 0, 0);
            operator delete(pNode);
        }
        m_pkNext = pNext;
    }
    m_item = 0;
}
