#include "f4_common.h"
#include "AIProcess.h"
#include "TESObjectREFR.h"

// src: PDB 1.10.155, the reference handle at the start of an acquire entry.
struct ObjectstoAcquire
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
};

extern unsigned char DAT_1438cc980[];   // MemoryManager::Instance's cached buffer
extern unsigned DAT_1438cce00;   // MemoryManager::Instance's init fence

bool FUN_14000ab60(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* apHandle, TESObjectREFR*& apOut) throw(); // Q14: Retains the reference cleanup order.   // BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer  // src: PDB 1.10.155
void FUN_1400aa8e0(BSSimpleList<TESObjectREFR*>* apNode) throw(); // Q14: Retains the reference cleanup order.   // BSSimpleList<TESObjectREFR *>::~BSSimpleList<TESObjectREFR *>  // src: PDB 1.10.155
void FUN_140e33e70(ObjectstoAcquire* apObject, int aiFlags) throw(); // Q14: Retains the reference cleanup order.   // ObjectstoAcquire::`scalar deleting destructor'  // src: PDB 1.10.155
void FUN_140e34810(BSSimpleList<ObjectstoAcquire*>* apNode, void* apArg1, void* apArg2) throw(); // Q14: Retains the reference cleanup order.   // BSSimpleList<ObjectstoAcquire *>::RemoveAll  // src: PDB 1.10.155
void FUN_141b0f2e0(unsigned char* apBuffer, void* apMemory, bool abFlag) throw(); // Q14: Retains the reference cleanup order.   // MemoryManager::Deallocate  // src: PDB 1.10.155
void FUN_141b0f450(unsigned char* apBuffer, unsigned int* apFence) throw(); // Q14: Retains the reference cleanup order.   // MemoryManager::UpdateInitState  // src: PDB 1.10.155

// src: The resolved handle owns one reference until the operation is complete.
class ResolvedReference
{
public:
    explicit ResolvedReference(TESObjectREFR* ref) : m_object(ref) {}

    ~ResolvedReference() throw()
    {
        if (m_object)
            m_object->DecRefCount();
    }

private:
    TESObjectREFR* m_object;
};

// AIProcess::ClearObjectFromAcquireList - drops everything the process wanted to pick up that
// belongs to the supplied form ID, including matching references in the generic location list.
// src: PC_PDB_2019 0x140e2b010
void FUN_140e2b010(AIProcess* process, unsigned int aID)
{
    ObjectstoAcquire* pAcquire = process->pAcquireObject;
    if (pAcquire != nullptr)
    {
        TESObjectREFR* spref = nullptr;
        FUN_14000ab60(&pAcquire->hRef, spref);

        TESObjectREFR* pAcquireRef = spref;
        ResolvedReference resolved(pAcquireRef);
        if (pAcquireRef != nullptr)
        {
            if (pAcquireRef->iFormID == aID)
            {
                if (process->pAcquireObject != nullptr)
                    FUN_140e33e70(process->pAcquireObject, 1);
                process->pAcquireObject = nullptr;
            }
        }
    }

    ObjectstoAcquire* pSaved = process->pSavedAcquireObject;
    if (pSaved != nullptr)
    {
        TESObjectREFR* spSaved = nullptr;
        FUN_14000ab60(&pSaved->hRef, spSaved);

        TESObjectREFR* pSavedRef = spSaved;
        ResolvedReference resolved(pSavedRef);
        if (pSavedRef->iFormID == aID)
        {
            if (process->pSavedAcquireObject != nullptr)
                FUN_140e33e70(process->pSavedAcquireObject, 1);
            process->pSavedAcquireObject = nullptr;
        }
    }

    BSSimpleList<ObjectstoAcquire*>* pAcquireList = &process->ObjectList;
    BSSimpleList<ObjectstoAcquire*>* pNode = pAcquireList;
    if (pNode != nullptr)
    {
        do
        {
            ObjectstoAcquire* pItem = pNode->m_item;
            if (pItem == nullptr)
                break;
            pNode = pNode->m_pkNext;

            TESObjectREFR* spItem = nullptr;
            FUN_14000ab60(&pItem->hRef, spItem);

            TESObjectREFR* pItemRef = spItem;
            ResolvedReference resolved(pItemRef);
            if (pItemRef != nullptr)
            {
                if (pItemRef->iFormID == aID)
                {
                    BSSimpleList<ObjectstoAcquire*>* pFirst = pAcquireList->m_pkNext;
                    if (pFirst != nullptr || pAcquireList->m_item != nullptr)
                    {
                        // Q14: The iterator starts at the embedded list head.
                        BSSimpleList<ObjectstoAcquire*>* pCur = &process->ObjectList;
                        BSSimpleList<ObjectstoAcquire*>* pPrev = pAcquireList;
                        while (pCur != nullptr && pCur->m_item != pItem)
                        {
                            pPrev = pCur;
                            pCur = pCur->m_pkNext;
                        }
                        if (pCur != nullptr)
                        {
                            if (pCur == pAcquireList)
                            {
                                if (pFirst != nullptr)
                                {
                                    pAcquireList->m_pkNext = pFirst->m_pkNext;
                                    pAcquireList->m_item = pFirst->m_item;
                                    pFirst->m_pkNext = nullptr;
                                    FUN_140e34810(pFirst, nullptr, nullptr);
                                    if (DAT_1438cce00 != 2)
                                        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                                    FUN_141b0f2e0(DAT_1438cc980, pFirst, false);
                                }
                                else
                                {
                                    pAcquireList->m_item = nullptr;
                                }
                            }
                            else
                            {
                                pPrev->m_pkNext = pCur->m_pkNext;
                                pCur->m_pkNext = nullptr;
                                FUN_140e34810(pCur, nullptr, nullptr);
                                if (DAT_1438cce00 != 2)
                                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                                FUN_141b0f2e0(DAT_1438cc980, pCur, false);
                            }
                        }
                    }
                    FUN_140e33e70(pItem, 1);
                }
            }
        } while (pNode != nullptr);
    }

    BSSimpleList<TESObjectREFR*>* pLocationList = &process->GenericLocationsList;
    BSSimpleList<TESObjectREFR*>* pPrevLocation = nullptr;
    if (pLocationList != nullptr)
    {
        do
        {
            TESObjectREFR* pLocation = pLocationList->m_item;
            if (pLocation == nullptr)
                return;
            if (pLocation->iFormID == aID)
            {
                if (pPrevLocation != nullptr)
                {
                    BSSimpleList<TESObjectREFR*>* pNext = pPrevLocation->m_pkNext;
                    if (pNext != nullptr || pPrevLocation->m_item != nullptr)
                    {
                        BSSimpleList<TESObjectREFR*>* pCur = pPrevLocation;
                        BSSimpleList<TESObjectREFR*>* pPrev = pCur;
                        while (pCur != nullptr && pCur->m_item != pLocation)
                        {
                            pPrev = pCur;
                            pCur = pCur->m_pkNext;
                        }
                        if (pCur != nullptr)
                        {
                            if (pCur == pPrevLocation)
                            {
                                if (pNext != nullptr)
                                {
                                    pPrevLocation->m_pkNext = pNext->m_pkNext;
                                    pPrevLocation->m_item = pNext->m_item;
                                    pNext->m_pkNext = nullptr;
                                    FUN_1400aa8e0(pNext);
                                    if (DAT_1438cce00 != 2)
                                        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                                    FUN_141b0f2e0(DAT_1438cc980, pNext, false);
                                }
                                else
                                {
                                    pPrevLocation->m_item = nullptr;
                                }
                            }
                            else
                            {
                                pPrev->m_pkNext = pCur->m_pkNext;
                                pCur->m_pkNext = nullptr;
                                FUN_1400aa8e0(pCur);
                                if (DAT_1438cce00 != 2)
                                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                                FUN_141b0f2e0(DAT_1438cc980, pCur, false);
                            }
                        }
                    }
                    pLocationList = pPrevLocation->m_pkNext;
                }
                else
                {
                    BSSimpleList<TESObjectREFR*>* pFirst = pLocationList->m_pkNext;
                    if (pFirst != nullptr)
                    {
                        pLocationList->m_pkNext = pFirst->m_pkNext;
                        pLocationList->m_item = pFirst->m_item;
                        pFirst->m_pkNext = nullptr;
                        FUN_1400aa8e0(pFirst);
                        if (DAT_1438cce00 != 2)
                            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                        FUN_141b0f2e0(DAT_1438cc980, pFirst, false);
                    }
                    else
                    {
                        pLocationList->m_item = nullptr;
                    }
                }
            }
            else
            {
                pPrevLocation = pLocationList;
                pLocationList = pLocationList->m_pkNext;
            }
        } while (pLocationList != nullptr);
    }
}
