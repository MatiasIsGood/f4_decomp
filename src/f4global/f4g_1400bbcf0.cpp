#include "f4_common.h"
#include "TESForm.h"
#include "BSSimpleList.h"
#include "Setting.h"

#include <typeinfo>
extern "C" void* __cdecl __RTDynamicCast(void* inptr, long VfDelta, void* SrcType, void* TargetType, int isReference) throw();
class TESFile;

extern char DAT_1438cc980[];          // MemoryManager::Instance cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager::Instance uiinitFence
void FUN_141b0f450(char* apBuffer, unsigned int* apFence) throw();                              // MemoryManager::UpdateInitState
void* FUN_141b0efd0(void* apManager, uint64_t auiSize, uint32_t auiAlign, bool abAligned) throw();   // MemoryManager::Allocate
void FUN_141b0f2e0(void* apManager, void* apMemory, bool abAligned) throw();                        // MemoryManager::Deallocate

__forceinline void* GetMemoryManager() throw()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}
class ExtraDataList;

class TESObjectREFR : public TESForm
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    ExtraDataList* pExtraList;   // 100
};

class ExtraDataList
{
public:
    void SetWaterLightRef(TESObjectREFR* apRef, bool abAdd) throw();
};

TESFile* FUN_140153690(TESForm* apForm, int aiIndex) throw();              // TESForm::GetFile
void FUN_1401549f0(unsigned int& arFormID, TESFile* apFile) throw();       // TESForm::AddCompileIndex
TESForm* FUN_140152c90(unsigned int auiFormID) throw();                    // TESForm::GetFormByNumericID
bool FUN_1403f4da0(TESObjectREFR* apRef) throw();                          // TESObjectREFR::GetPersistFlagValue
void FUN_1400b4b70(BSSimpleList<TESObjectREFR*>* apList, void (*apfn)(BSSimpleList<TESObjectREFR*>*, void*), void* apData) throw();   // BSSimpleList::RemoveAll

template <class T>
__forceinline void ListAddHead(BSSimpleList<T>* apList, const T& aItem)
{
    if (apList->m_item)
    {
        void* pMem = FUN_141b0efd0(GetMemoryManager(), sizeof(BSSimpleList<T>), 0, false);
        BSSimpleList<T>* pNode;
        if (pMem)
        {
            pNode = (BSSimpleList<T>*)pMem;
            pNode->m_item = apList->m_item;
            pNode->m_pkNext = 0;
        }
        else
            pNode = 0;
        pNode->m_pkNext = apList->m_pkNext;
        apList->m_pkNext = pNode;
        apList->m_item = aItem;
    }
    else
        apList->m_item = aItem;
}

template <class T>
__forceinline void ListRemoveAll(BSSimpleList<T>* apList)
{
    while (apList->m_pkNext)
    {
        BSSimpleList<T>* pNext = apList->m_pkNext->m_pkNext;
        apList->m_pkNext->m_pkNext = 0;
        BSSimpleList<T>* pNode = apList->m_pkNext;
        if (pNode)
        {
            FUN_1400b4b70(pNode, 0, 0);
            FUN_141b0f2e0(GetMemoryManager(), pNode, false);
        }
        apList->m_pkNext = pNext;
    }
    apList->m_item = 0;
}

struct RefrList : public BSSimpleList<TESObjectREFR*>
{
    __forceinline RefrList() throw() { m_item = 0; m_pkNext = 0; }
    __forceinline ~RefrList() throw() { ListRemoveAll(this); }
};

struct ScopedMemoryContext
{
    __forceinline ScopedMemoryContext(uint32_t auiContext) throw() : uiOld(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    __forceinline ~ScopedMemoryContext() throw() { DAT_146a8c9c0 = uiOld; }
    uint32_t uiOld;
};

class ExtraLitWaterRefs
{
public:
    virtual ~ExtraLitWaterRefs();
    void InitItem(TESForm* apOwner);

    void* pNext;                                 // 08
    uint8_t ucType;                              // 10
    BSSimpleList<TESObjectREFR*> RefList;        // 18
};

// src: PC_PDB_2019 0x1400bbcf0
void ExtraLitWaterRefs::InitItem(TESForm* apOwner)
{
    ScopedMemoryContext kContext(0x5e);
    BSSimpleList<TESObjectREFR*>* pIter = &RefList;
    RefrList newlist;

    for (; pIter; pIter = pIter->m_pkNext)
    {
        if (!pIter->m_pkNext && !pIter->m_item)
            break;
        unsigned int tempint = (unsigned int)(uintptr_t)pIter->m_item;
        FUN_1401549f0(tempint, FUN_140153690(apOwner, -1));
        TESObjectREFR* pRef = (TESObjectREFR*)__RTDynamicCast(FUN_140152c90(tempint), 0, (void*)&typeid(TESForm), (void*)&typeid(TESObjectREFR), 0);
        if (pRef && FUN_1403f4da0(pRef))
        {
            pRef->pExtraList->SetWaterLightRef((TESObjectREFR*)apOwner, true);
            ListAddHead(&newlist, pRef);
        }
    }

    ListRemoveAll(&RefList);
    for (pIter = &newlist; pIter && pIter->m_item; pIter = pIter->m_pkNext)
        ListAddHead(&RefList, pIter->m_item);

    ListRemoveAll(&newlist);

}