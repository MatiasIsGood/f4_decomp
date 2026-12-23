// src: PC_PDB_2019 0x140c2df80
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include <intrin.h>

extern "C" char DAT_1438cc980[];            // the memory manager singleton
extern "C" unsigned int DAT_1438cce00;      // its initialisation state
extern "C" void FUN_141b0f450(char* apManager, unsigned int* apState);   // MemoryManager::UpdateInitState

class ScrapHeap
{
public:
    void Deallocate(void* apMemory);
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* m_pObject;
};

class BSTListScrapAllocator
{
public:
    static void Deallocate(void* apMemory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        reinterpret_cast<MemoryManager*>(DAT_1438cc980)->GetThreadScrapHeap()->Deallocate(apMemory);
    }
};

template <class T, class A>
class BSTList
{
public:
    struct Node
    {
        Node* pNext;
        Node* pPrev;
        T Item;
    };

    void Clear();

    Node* pSentinel;
};

template <class T, class A>
void BSTList<T, A>::Clear()
{
    if (pSentinel) {
        Node* pNode = pSentinel->pNext;
        while (pNode != pSentinel) {
            Node* pNext = pNode->pNext;
            pNode->Item.~T();
            A::Deallocate(pNode);
            pNode = pNext;
        }
        pSentinel->pPrev = pSentinel;
        pSentinel->pNext = pSentinel;
    }
}

template void BSTList<NiPointer<TESObjectREFR>, BSTListScrapAllocator>::Clear();
