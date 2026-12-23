#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "TESForm.h"

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};


class TESContainer;

// src: PC_PDB_2019 (TESBoundObject, a TESForm)
class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR> GetOriginalReferenceHandle() const;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's next stack at 0x10, its extra data list at 0x18)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int iRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        ExtraDataList* spExtra;
    };

    static BGSInventoryItem& GetScratchItem();

    // Visits the stacks until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (Stack* pStack = pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = arFunctor(*pStack);
        return eResult;
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

enum
{
    FORM_COMPONENT_CONTAINER = 0x544e4343,   // the container component's type, 'CCNT'
};

TESContainer* FUN_140154b60(const TESBoundObject* apForm, unsigned int auiComponentType);   // TESForm::GetFormComponent
bool FUN_14000ac90(const BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arspRefr);   // BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: its BSHandleRefObject at 0x20, data.objectReference at 0xe0, pInventoryList at 0xf8)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool HasObjectId(unsigned int aId, bool abSkipRefHandleCheck) const;

    char cOBJ_REFR[0xb0];
    TESBoundObject* pObjectReference;
    char cOBJ_REFR2[0x10];
    BGSInventoryList* pInventoryList;
};

// The reference a handle names, kept alive while the pointer is held.
inline NiPointer<TESObjectREFR> GetSmartPointer(const BSPointerHandle<TESObjectREFR>& arHandle)
{
    NiPointer<TESObjectREFR> spRefr;
    FUN_14000ac90(arHandle, spRefr);
    return spRefr;
}

// Finds an inventory object by its form ID, or (unless told to skip it) an item stack that came from a reference with it.
struct ForEachContainerObjectFindFormID
{
    // Checks the original reference of one stack.
    struct StackVisitor
    {
        BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
        {
            NiPointer<TESObjectREFR> spRefr(GetSmartPointer(arStack.spExtra->GetOriginalReferenceHandle()));
            if (spRefr && spRefr->iFormID == rFind.uiFormID)
                rFind.bFound = true;
            return rFind.bFound ? BSContainer::Stop : BSContainer::Continue;
        }

        ForEachContainerObjectFindFormID& rFind;
    };

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        if (arItem.pObject->iFormID == uiFormID)
            bFound = true;
        else if (!bSkipRefHandleCheck)
        {
            StackVisitor kStackVisitor = { *this };
            arItem.ForEachStack(kStackVisitor);
        }
        return bFound ? BSContainer::Stop : BSContainer::Continue;
    }

    unsigned int uiFormID;
    bool bSkipRefHandleCheck;
    bool bFound;
};

// The container lambda: visits the base container's objects through the scratch item.
struct ContainerObjectVisitor
{
    BGSInventoryItem& rScratchItem;
    ForEachContainerObjectFindFormID& rFunctor;
};

void FUN_14041e1a0(TESContainer* apContainer, const ContainerObjectVisitor& arFunctor);   // TESContainer::ForEachContainerObject<lambda>

// Whether the reference holds an object with the form ID (or a stack that came from a reference with it).
// src: PC_PDB_2019 0x1403fb1a0
bool TESObjectREFR::HasObjectId(unsigned int aId, bool abSkipRefHandleCheck) const
{
    ForEachContainerObjectFindFormID findFormID = { aId, abSkipRefHandleCheck, false };
    BGSInventoryList* pList = pInventoryList;
    if (pList)
    {
        BSAutoReadLock kLock(pList->rwLock);
        for (BSTArray<BGSInventoryItem>::const_iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
        {
            if (it->pObject->iFormID == findFormID.uiFormID)
                findFormID.bFound = true;
            else if (!findFormID.bSkipRefHandleCheck)
            {
                ForEachContainerObjectFindFormID::StackVisitor kStackVisitor = { findFormID };
                BSContainer::ForEachResult eStackResult = BSContainer::Continue;
                for (const BGSInventoryItem::Stack* pStack = it->pStackData; eStackResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
                    eStackResult = kStackVisitor(*pStack);
            }
            if (findFormID.bFound)
                break;
        }
    }
    else
    {
        TESContainer* pContainer = pObjectReference ? FUN_140154b60(pObjectReference, FORM_COMPONENT_CONTAINER) : 0;
        if (pContainer)
        {
            ContainerObjectVisitor kVisitor = { BGSInventoryItem::GetScratchItem(), findFormID };
            FUN_14041e1a0(pContainer, kVisitor);
        }
    }
    return findFormID.bFound;
}
