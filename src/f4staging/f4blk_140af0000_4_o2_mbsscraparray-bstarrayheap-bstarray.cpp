// src/f4staging/f4blk_140af0000_4_o2_mbsscraparray-bstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <new>
#include "BSPointerHandle.h"
#include <stddef.h>

// @f4 0x140af40b0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140af40b0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140af40b0 (function and parameter names, capture and member names); src: PDB 1.10.155 (layouts below)

namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

class TESBoundObject;
class TESObjectREFR;


template <class TEvent>
class BSTEventSink;

template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++() { ++pCurrent; return *this; }

    const T* pCurrent;
};

template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() throw() {}
    BSTArray(const BSTArray& arOther) throw() : TAllocator(static_cast<const TAllocator&>(arOther)) {}
    ~BSTArray() throw()
    {
        if (TAllocator::QBuffer())
        {
            T* pItem = static_cast<T*>(TAllocator::QBuffer());
            const unsigned int remaining = size;
            for (unsigned int i = 0; i < remaining; ++i)
                pItem[i].~T();
            TAllocator::Deallocate();
            size = 0;
        }
    }

    unsigned int QSize() const throw() { return size; }

    BSTArrayConstIterator<T> begin() const throw()
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(TAllocator::data));
    }
    BSTArrayConstIterator<T> end() const throw()
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(TAllocator::data) + size);
    }

    const T& operator[](unsigned int aiIndex) const throw() { return static_cast<const T*>(TAllocator::QBuffer())[aiIndex]; }

    template <class TValue, class TAllocator2>
    bool CopyTo(BSTArray<TValue, TAllocator2>& arOther) const throw();

    bool Insert(unsigned int aiIndex, const T& arItem) throw()
    {
        bool bInserted = InsertUninitialized(BSTArrayAllocatorFunctor<TAllocator>(static_cast<TAllocator*>(this)), TAllocator::QBuffer(), TAllocator::QAllocSize(), aiIndex, sizeof(T));
        if (bInserted)
        {
            struct Inserted { T* value; } item = { static_cast<T*>(TAllocator::QBuffer()) + aiIndex };
            if (item.value)
                new (item.value) T(arItem);
        }
        return bInserted;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() throw() {}
};

template <class TFirst, class TSecond>
struct BSTTuple
{
    TFirst First;
    TSecond Second;
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocatorCore() throw() : uiAllocSize(0), uiUsingInternalBuffer(1) {}
    BSTSmallArrayHeapAllocatorCore(const BSTSmallArrayHeapAllocatorCore& arOther) throw() : uiAllocSize(0), uiUsingInternalBuffer(1) {}

    void Deallocate() throw();
    void* QBuffer() throw() { return uiUsingInternalBuffer ? static_cast<void*>(Buffer.InternalA) : Buffer.pExternal; }
    const void* QBuffer() const throw() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

template <int iSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
};

template <class T, int iCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<iCount * sizeof(T)> >
{
public:
    typedef BSTArray<T, BSTSmallArrayHeapAllocator<iCount * sizeof(T)> > BaseArray;

    BSTSmallArray() throw() {}
    BSTSmallArray(const BSTSmallArray& arOther) throw() : BaseArray(arOther) { arOther.CopyTo(*this); }
    const T& operator[](unsigned int aiIndex) const throw()
    {
        const unsigned char* p = reinterpret_cast<const unsigned char*>(this);
        const void* pData = (*reinterpret_cast<const unsigned int*>(p) & 0x80000000u) ? static_cast<const void*>(p + 8) : *reinterpret_cast<void* const*>(p + 8);
        return static_cast<const T*>(pData)[aiIndex];
    }
    unsigned int QSize() const throw() { return this->size; }
};

struct InvInterfaceStateChangeEvent
{
    enum EVENT_TYPE
    {
        ItemAdded = 0
    };

    InvInterfaceStateChangeEvent(EVENT_TYPE aeType, unsigned int auiItemIndex) throw() : eType(aeType), uiItemIndex(auiItemIndex) {}

    EVENT_TYPE eType;
    unsigned int uiItemIndex;
};

template <class TEvent>
class BSTEventSource
{
public:
    void Notify(const TEvent& arEvent) throw();

    BSSpinLock mLock;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingUnregistersA;
    unsigned char cNotifying;
};

class HandleBits
{
public:
    HandleBits() throw() : iBits(0) {}
    HandleBits(const HandleBits& a) throw() : iBits(a.iBits) {}
    unsigned int iBits;
};
class CopyHandle : public HandleBits
{
public:
    CopyHandle() throw() {}
    CopyHandle(const CopyHandle& a) throw() : HandleBits(a) {}
};
namespace InventoryInterface
{
class Handle;
}

// InventoryInterface::Handle construction (src: PDB 1.10.155); no public name is known for this address.
void FUN_1401a3480(InventoryInterface::Handle* apHandle, const InventoryInterface::Handle& arOther) throw();
void FUN_1401a33e0(InventoryInterface::Handle* apHandle, const CopyHandle* ahItemOwner, TESBoundObject* apObject) throw();

namespace InventoryInterface
{
class Handle
{
public:
    Handle(CopyHandle ahItemOwner, TESBoundObject* apObject) throw() { FUN_1401a33e0(this, &ahItemOwner, apObject); }
    Handle(const Handle& arOther) throw() { FUN_1401a3480(this, arOther); }
    ~Handle() throw();

    unsigned int uiID;
};
}

class InventoryUserUIInterfaceEntry
{
public:
    InventoryUserUIInterfaceEntry(const InventoryUserUIInterfaceEntry& arOther) throw() : hInvHandle(arOther.hInvHandle), usStackIndexA(arOther.usStackIndexA) {}
    InventoryUserUIInterfaceEntry(CopyHandle ahItemOwner, TESBoundObject* apObject, unsigned int auiStackID) throw() : hInvHandle(ahItemOwner, apObject), usStackIndexA()
    {
        AddStackID(auiStackID);
    }

    void AddStackID(unsigned int auiStackID) throw();

    InventoryInterface::Handle hInvHandle;
    BSTSmallArray<unsigned short, 4> usStackIndexA;
};

namespace InventoryUserUIUtils
{
struct ItemChangeComparator
{
    ItemChangeComparator();
    ItemChangeComparator(const ItemChangeComparator& arOther);

    uint8_t unknown000[0x98];
};

class ItemSorter : public ItemChangeComparator
{
public:
    static int Sort(unsigned int auiItemA, unsigned int auiItemB, unsigned int auiStackA, unsigned int auiStackB, bool abSortByCategory, ItemChangeComparator aComparator);

    int operator()(const InventoryUserUIInterfaceEntry& arA, const InventoryUserUIInterfaceEntry& arB) const;

    bool SortByCategory;
};

// @f4-second-body 0x140af0a60
int ItemSorter::operator()(const InventoryUserUIInterfaceEntry& arA, const InventoryUserUIInterfaceEntry& arB) const
{
    return Sort(arA.hInvHandle.uiID, arB.hInvHandle.uiID, arA.usStackIndexA[0], arB.usStackIndexA[0], SortByCategory, *this);
}
}

class InventoryUserUIInterface
{
public:
    BSTEventSource<InvInterfaceStateChangeEvent> stateChangeEventSource;
    CopyHandle hInventoryHandle;
    BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> aEntries;
};

class BGSInventoryItem
{
public:
    class Stack;

    TESBoundObject* pObject;
    void* spStackDataUnknown010;
};

// @f4-second-body 0x140a980e0
template <class T, class TCompare, class TAllocator, class TValue>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, TAllocator>& arArray, const TValue& arItem, const TCompare& arCompare, bool& arFound) throw()
{
    arFound = false;
    unsigned int uiIndex = (unsigned int)-1;
    int iLow = 0;
    if (arArray.QSize() == 0)
        return iLow;
    int iHigh = (int)arArray.QSize() - 1;
    while (iLow <= iHigh && uiIndex == (unsigned int)-1)
    {
        int iMid = iLow + ((iHigh - iLow) >> 1);
        int iResult = arCompare(arItem, arArray[iMid]);
        if (iResult > 0)
            iLow = iMid + 1;
        else if (iResult < 0)
            iHigh = iMid - 1;
        else
        {
            uiIndex = iMid;
            arFound = true;
        }
    }
    if (uiIndex == (unsigned int)-1)
        return iLow;
    return uiIndex;
}

template <class T, class TCompare, class TAllocator>
unsigned int SortedInsert(BSTArray<T, TAllocator>& arArray, const T& arValue, const TCompare& arFunctor) throw()
{
    bool bFound;
    unsigned int index = FindFirstGreaterEqualSorted(arArray, arValue, arFunctor, bFound);
    if (index != (unsigned int)-1)
        arArray.Insert(index, arValue);
    return index;
}

struct ValidationFunctor;

struct StackCollectingFunctor
{
    StackCollectingFunctor(BSScrapArray<BSTTuple<const BGSInventoryItem::Stack*, BSTSmallArray<unsigned short, 4> > >& arProcessedStacks, unsigned short& ausUIStackID, const ValidationFunctor& arValidationFunctor, const BGSInventoryItem& arItem) : processedStacks(arProcessedStacks), uistackID(ausUIStackID), arValidationFunc(arValidationFunctor), arItemCapture(arItem) {}

    BSScrapArray<BSTTuple<const BGSInventoryItem::Stack*, BSTSmallArray<unsigned short, 4> > >& processedStacks;
    unsigned short& uistackID;
    const ValidationFunctor& arValidationFunc;
    const BGSInventoryItem& arItemCapture;
};

struct AddEntriesFunctor
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const;

    const ValidationFunctor& arValidationFunc;
    InventoryUserUIInterface* __this;
    const InventoryUserUIUtils::ItemSorter& arSortingFunc;
};

// BGSInventoryItem::ForEachStack (src: PDB 1.10.155), bound by address for the collected-stacks functor type.
BSContainer::ForEachResult FUN_140af68f0(const BGSInventoryItem* apItem, const StackCollectingFunctor& arFunctor) throw();

// The call operator of this function's lambda (src: PDB 1.10.155); no public name is known for this address.
static_assert(sizeof(InventoryUserUIInterfaceEntry)==32,"entry stride");
static_assert(offsetof(AddEntriesFunctor,__this)==8,"interface");
static_assert(sizeof(AddEntriesFunctor)==24,"captures");
static_assert(offsetof(InventoryUserUIInterface,hInventoryHandle)==88,"handle");
static_assert(offsetof(InventoryUserUIInterface,aEntries)==96,"entries");
static_assert(offsetof(InventoryUserUIInterfaceEntry,usStackIndexA)==8,"indices");
static_assert(offsetof(BSTSmallArrayHeapAllocatorCore,Buffer)==8,"buffer");
static_assert(offsetof(BGSInventoryItem,pObject)==0,"object");
BSContainer::ForEachResult FUN_140af40b0(const AddEntriesFunctor* apClosure, const BGSInventoryItem& arItem)
{
    BSScrapArray<BSTTuple<const BGSInventoryItem::Stack*, BSTSmallArray<unsigned short, 4> > > processedStacksA;
    unsigned short uistackID = 0;
    FUN_140af68f0(&arItem, StackCollectingFunctor(processedStacksA, uistackID, apClosure->arValidationFunc, arItem));

    BSTArrayConstIterator<BSTTuple<const BGSInventoryItem::Stack*, BSTSmallArray<unsigned short, 4> > > it = processedStacksA.begin();
    BSTArrayConstIterator<BSTTuple<const BGSInventoryItem::Stack*, BSTSmallArray<unsigned short, 4> > > end = processedStacksA.end();
    for (; it != end; ++it)
    {
        const BSTTuple<const BGSInventoryItem::Stack*, BSTSmallArray<unsigned short, 4> >& processedStack = *it;
        InventoryUserUIInterfaceEntry newEntry(apClosure->__this->hInventoryHandle, arItem.pObject, processedStack.Second[0]);
        for (unsigned int i = 1; i < processedStack.Second.QSize(); ++i)
            newEntry.AddStackID(processedStack.Second[i]);

        unsigned int uiItemIndex = SortedInsert(apClosure->__this->aEntries, newEntry, apClosure->arSortingFunc);

        InvInterfaceStateChangeEvent newAddEvent(InvInterfaceStateChangeEvent::ItemAdded, uiItemIndex);
        apClosure->__this->stateChangeEventSource.Notify(newAddEvent);
    }

    return BSContainer::Continue;
}
}   // namespace f4m_140af40b0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
