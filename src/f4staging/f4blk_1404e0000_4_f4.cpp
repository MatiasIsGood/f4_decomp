// src/f4staging/f4blk_1404e0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include <windows.h>

// @f4 0x1404e4420
namespace f4m_1404e4420 {
class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

    static MemoryManager& GetSingleton();
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

class TESObjectREFR;

void FUN_1400b4b70(BSSimpleList<TESObjectREFR*>* apList, void (*apDeleter)(TESObjectREFR*, void*), void* apData);

template <class T>
__forceinline void DeleteListNode(BSSimpleList<T>* apNode)
{
    FUN_1400b4b70(apNode, 0, 0);
    MemoryManager::GetSingleton().Deallocate(apNode, false);
}

template <class T>
__forceinline void ListRemove(BSSimpleList<T>& arList, const T& arItem)
{
    BSSimpleList<T>* pnext = arList.m_pkNext;
    if (!pnext && !arList.m_item)
        return;

    BSSimpleList<T>* pcurrent = &arList;
    BSSimpleList<T>* pprev = &arList;
    while (pcurrent && pcurrent->m_item != arItem) {
        pprev = pcurrent;
        pcurrent = pcurrent->m_pkNext;
    }
    if (!pcurrent)
        return;

    if (pcurrent == &arList) {
        if (pnext) {
            arList.m_pkNext = pnext->m_pkNext;
            arList.m_item = pnext->m_item;
            pnext->m_pkNext = 0;
            DeleteListNode(pnext);
        } else {
            arList.m_item = 0;
        }
    } else {
        pprev->m_pkNext = pcurrent->m_pkNext;
        pcurrent->m_pkNext = 0;
        DeleteListNode(pcurrent);
    }
}

template <class T>
__forceinline void ListAddHead(BSSimpleList<T>& arList, const T& arItem)
{
    if (arList.m_item) {
        BSSimpleList<T>* pnode = (BSSimpleList<T>*)MemoryManager::GetSingleton().Allocate(sizeof(BSSimpleList<T>), 0, false);
        if (pnode) {
            pnode->m_item = arList.m_item;
            pnode->m_pkNext = 0;
        } else {
            pnode = 0;
        }
        pnode->m_pkNext = arList.m_pkNext;
        arList.m_pkNext = pnode;
    }
    arList.m_item = arItem;
}

class BSCriticalSectionLock {
public:
    BSCriticalSectionLock(CRITICAL_SECTION* apSection) : pSection(apSection) { EnterCriticalSection(pSection); }
    ~BSCriticalSectionLock() { LeaveCriticalSection(pSection); }

    CRITICAL_SECTION* pSection;
};

extern CRITICAL_SECTION DAT_1459d9f68;
extern BSSimpleList<TESObjectREFR*> DAT_1459d9f90;
extern BSSimpleList<TESObjectREFR*> DAT_1459d9fa0;
extern BSSimpleList<TESObjectREFR*> DAT_1459d9fc0;

class Script {
public:
    static void AddPendingDisabledReference(TESObjectREFR* apRef, bool abFade);
    static bool IsPendingDisabledReference(TESObjectREFR* apRef);
    static bool IsPendingFadeDisabledReference(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 0x1404e4420
void Script::AddPendingDisabledReference(TESObjectREFR* apRef, bool abFade)
{
    BSCriticalSectionLock lock(&DAT_1459d9f68);
    if (apRef) {
        ListRemove(DAT_1459d9fa0, apRef);
        if (!abFade) {
            if (!IsPendingDisabledReference(apRef))
                ListAddHead(DAT_1459d9f90, apRef);
        } else {
            if (!IsPendingFadeDisabledReference(apRef))
                ListAddHead(DAT_1459d9fc0, apRef);
        }
    }
}
}   // namespace f4m_1404e4420
