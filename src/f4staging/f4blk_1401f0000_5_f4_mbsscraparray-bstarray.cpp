// src/f4staging/f4blk_1401f0000_5_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSScrapArray.h"

// @f4 0x1401f5900
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1401f5900 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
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

class HandleManager;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

enum ITEM_REMOVE_REASON
{
    IRR_NONE = 0,
};

// src: PC_PDB_2019 (TESObjectREFR: the handle reference object at 0x20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    void RemoveAllItems(TESObjectREFR* apOtherContainer, ITEM_REMOVE_REASON aeReason);
    void CopyInventoryList(TESObjectREFR* apDestination, bool abFirst, bool abSecond) const;
};

// A BSTArray on the scrap heap.
// src: PC_PDB_2019 (BSScrapArray<T>)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    ~BSScrapArray()
    {
        if (data)
        {
            const uint32_t uiSize = size;
            T* pItem = static_cast<T*>(data);
            for (uint32_t i = 0; i < uiSize; ++i, ++pItem)
                pItem->~T();
            Deallocate();
            size = 0;
        }
    }

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

namespace Workshop
{
    void CollectLinkedWorkshopContainers(BSScrapArray<NiPointer<TESObjectREFR> >& arContainers, bool abIncludeSelf);
    void RefillSharedWorkshopContainer();
}

extern BSPointerHandle<TESObjectREFR> DAT_1458dfe3c;   // the shared workshop container

// Refills the shared workshop container with the inventories of every linked workshop container.
// src: PC_PDB_2019 0x1401f5900
void Workshop::RefillSharedWorkshopContainer()
{
    NiPointer<TESObjectREFR> spShared;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(DAT_1458dfe3c, spShared);
    if (spShared)
    {
        spShared->RemoveAllItems(0, IRR_NONE);
        BSScrapArray<NiPointer<TESObjectREFR> > kContainers;
        CollectLinkedWorkshopContainers(kContainers, false);
        if (kContainers.size)
        {
            BSScrapArray<NiPointer<TESObjectREFR> >::iterator it = kContainers.begin();
            BSScrapArray<NiPointer<TESObjectREFR> >::iterator& rit = it;   // Q14: the loop runs through a reference to the iterator, which keeps it in its stack slot as in the game
            for (BSScrapArray<NiPointer<TESObjectREFR> >::iterator itEnd = kContainers.end(); rit != itEnd; ++rit)
            {
                if (*rit)
                    (*rit)->CopyInventoryList(spShared, false, true);
            }
        }
    }
}
}   // namespace f4m_1401f5900
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
