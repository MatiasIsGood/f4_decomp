// src/f4staging/f4blk_1403f0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "ENUM_FORM_ID.h"

// @f4 0x1403ffea0
namespace f4m_1403ffea0 {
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

// Scoped read lock.  src: reasoned (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<const T> const_iterator;
    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

class TESForm;
template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arItem);

class BGSKeyword;
class TESContainer;

// src: PC_PDB_2019 (TESForm: the form type at 0x1a)
class TESForm
{
public:
    char cTESForm[0x1a];
    unsigned char cFormType;
};

class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (BGSKeywordForm::GetFormAsKeywordForm)
class BGSKeywordForm
{
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    // src: PC_PDB_2019 (BGSInventoryItem::Stack : BSIntrusiveRefCounted; next stack at 0x10, count at 0x20, flags at 0x24)
    class Stack
    {
    public:
        enum
        {
            EQUIP_STATE_MASK = 7,   // src: reasoned (the equip-state bits of the flags)
        };

        virtual ~Stack();

        bool HasKeyword(const BGSKeyword* apKeyword, const BGSKeywordForm* apKeywordForm) const;
        bool IsEquipped() const { return (usFlags & EQUIP_STATE_MASK) != 0; }

        unsigned int uiRefCount;   // 0x08
        Stack* pNextStack;         // 0x10
        void* spExtra;             // 0x18
        unsigned int iCount;       // 0x20
        unsigned short usFlags;    // 0x24
    };

    // Calls the functor on every stack until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEachStack(F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        Stack* pStack = pStackData;
        while (eResult == BSContainer::Continue && pStack)   // Q14: result test first keeps the stack walk top-tested, as in the game
        {
            eResult = arFunctor(*pStack);
            pStack = pStack->pNextStack;
        }
        return eResult;
    }

    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> DataA;
    unsigned int uiPad70;
    float fCachedWeight;
    mutable BSReadWriteLock RWLock;
};

// TESForm::GetFormComponent (PC_PDB_2019 0x140154b60; no map name)
TESContainer* FUN_140154b60(const TESBoundObject* apForm, unsigned int auiComponentType);

// Counts the items of a type whose stacks have the keyword, optionally only equipped ones.
struct KeywordItemCountFunctor   // src: reasoned name
{
    KeywordItemCountFunctor(const BGSKeyword* apKeyword, ENUM_FORM_ID aeFilterType, bool abEquippedOnly, BSScrapArray<TESForm*>* apOutObjects)
        : pOutObjects(apOutObjects), pKeywordForm(0), pKeyword(apKeyword), pCurrentObject(0), uiCount(0),
          eFilterType(aeFilterType), bEquippedOnly(abEquippedOnly)
    {
    }

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        pKeywordForm = arItem.pObject ? BGSKeywordForm::GetFormAsKeywordForm(arItem.pObject) : 0;
        if (!eFilterType || (arItem.pObject && arItem.pObject->cFormType == eFilterType))
        {
            pCurrentObject = arItem.pObject;
            arItem.ForEachStack(*this);
        }
        return BSContainer::Continue;
    }

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack)
    {
        if ((!bEquippedOnly || arStack.IsEquipped()) && arStack.HasKeyword(pKeyword, pKeywordForm))
        {
            uiCount += arStack.iCount;
            if (pOutObjects)
                AddUnique(*pOutObjects, pCurrentObject);
        }
        return BSContainer::Continue;
    }

    BSScrapArray<TESForm*>* pOutObjects;
    BGSKeywordForm* pKeywordForm;
    const BGSKeyword* pKeyword;
    TESForm* pCurrentObject;
    unsigned int uiCount;
    ENUM_FORM_ID eFilterType;
    bool bEquippedOnly;
};

// The captures of the lambda handed to TESContainer::ForEachContainerObject (the scratch item, then the functor).
struct ContainerObjectVisitor   // src: reasoned (the lambda's capture block)
{
    BGSInventoryItem& rScratchItem;
    KeywordItemCountFunctor& rFunctor;
};

void FUN_14041dfb0(TESContainer* apContainer, const ContainerObjectVisitor& arFunctor);   // TESContainer::ForEachContainerObject<lambda>

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: data.objectReference at 0xe0, pInventoryList at 0xf8)
class TESObjectREFR
{
public:
    unsigned int GetKeywordItemCount(const BGSKeyword* apKeyword, ENUM_FORM_ID aeFilterType, bool abEquippedOnly,
                                     BSScrapArray<TESForm*>* apOutObjects) const;

    char cTESForm[0xe0];
    TESBoundObject* pObjectReference;
    char cOBJ_REFR[0x10];
    BGSInventoryList* pInventoryList;
};

// How many items with the keyword the reference holds (in its inventory, or its base container).
// src: PC_PDB_2019 0x1403ffea0
unsigned int TESObjectREFR::GetKeywordItemCount(const BGSKeyword* apKeyword, ENUM_FORM_ID aeFilterType, bool abEquippedOnly,
                                                BSScrapArray<TESForm*>* apOutObjects) const
{
    KeywordItemCountFunctor func(apKeyword, aeFilterType, abEquippedOnly, apOutObjects);
    BGSInventoryList* pList = pInventoryList;
    if (pList)
    {
        BSAutoReadLock kLock(&pList->RWLock);
        pList->DataA.ForEach(func);
    }
    else
    {
        TESContainer* pContainer = pObjectReference ? FUN_140154b60(pObjectReference, 'TNCC') : 0;   // src: reasoned (the container component's type)
        if (pContainer)
        {
            ContainerObjectVisitor kVisitor = { BGSInventoryItem::GetScratchItem(), func };
            FUN_14041dfb0(pContainer, kVisitor);
        }
    }
    return func.uiCount;
}
}   // namespace f4m_1403ffea0
