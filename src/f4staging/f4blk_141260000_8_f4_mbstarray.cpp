// src/f4staging/f4blk_141260000_8_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x141268300
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141268300 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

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

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Appends a copy of the item; returns its index (-1 when the array could not grow).
    unsigned int Add(const T& arItem)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kAllocator(this);
        const unsigned int uiIndex = AddUninitialized(kAllocator, capacity, sizeof(T));
        if (uiIndex != 0xffffffff)
            new (static_cast<T*>(data) + uiIndex) T(arItem);
        return uiIndex;
    }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const;
};

inline void* operator new(size_t, void* apPlace) { return apPlace; }
inline void operator delete(void*, void*) {}

class TESBoundObject;

namespace PowerArmor
{
    bool IsPowerArmorBattery(const TESBoundObject* apObject);
}

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's next stack at 0x10, its count at 0x20)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int iRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        void* spExtra;
        unsigned int iCount;
    };

    // Visits the stacks until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEachStack(F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (Stack* pStack = pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = arFunctor(*pStack);
        return eResult;
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

namespace nsContainerMenu
{
    // Collects the power armor batteries of an inventory, stack by stack.  src: PC_PDB_2019 (nsContainerMenu::BatteryCollector, 40 bytes)
    struct BatteryCollector
    {
        struct Data
        {
            unsigned int uiCount;
            TESBoundObject* pObject;
            unsigned int uiStackID;
        };

        __forceinline BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
        {
            pCurrItem = &arItem;
            uiStackID = 0;
            BSContainer::ForEachResult eResult = BSContainer::Continue;
            for (const BGSInventoryItem::Stack* pStack = arItem.pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
                eResult = (*this)(*pStack);
            return BSContainer::Continue;
        }

        __forceinline BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack)
        {
            const TESBoundObject* const apObject = pCurrItem->pObject;
            if (PowerArmor::IsPowerArmorBattery(apObject))
            {
                TESBoundObject* const pObj = pCurrItem->pObject;
                const unsigned int uiCount = arStack.iCount;
                const unsigned int uiStack = uiStackID;
                const unsigned int uiIndex = ItemDataA.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&ItemDataA), ItemDataA.capacity, sizeof(Data));
                if (uiIndex != 0xffffffff)
                {
                    Data* const kEntry = static_cast<Data*>(ItemDataA.data) + uiIndex;
                    if (kEntry)
                    {
                        kEntry->uiCount = uiCount;
                        kEntry->pObject = pObj;
                        kEntry->uiStackID = uiStack;
                    }
                }
            }
            ++uiStackID;
            return BSContainer::Continue;
        }

        BSTArray<Data> ItemDataA;
        const BGSInventoryItem* pCurrItem;
        unsigned int uiStackID;
    };
}

// src: PC_PDB_2019 0x141268300  (BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<nsContainerMenu::BatteryCollector>)
BSContainer::ForEachResult FUN_141268300(const BSTArray<BGSInventoryItem>& arArray, nsContainerMenu::BatteryCollector& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (BSTArray<BGSInventoryItem>::const_iterator it = arArray.begin(), itEnd = arArray.end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}
}   // namespace f4m_141268300
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
