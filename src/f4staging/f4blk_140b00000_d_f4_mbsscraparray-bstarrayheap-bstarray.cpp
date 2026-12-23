// src/f4staging/f4blk_140b00000_d_f4_mbsscraparray-bstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x140b0d8d0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140b0d8d0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESObjectREFR;
class TESBoundObject;

template <int A, int B>
class BSUntypedPointerHandle {};

template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    unsigned int uiHandle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace InventoryInterface {
class Handle {
public:
    Handle(ObjectRefHandle ahItemOwner, TESBoundObject* apObject);
    Handle(const Handle& arOther) { FUN_1401a3480(arOther); }
    ~Handle() { FUN_1401a3530(); }
    void FUN_1401a3480(const Handle& arOther);
    void FUN_1401a3530();
    unsigned int uiID;
};
}

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();
};

class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    BSTSmallArrayHeapAllocator()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }
    unsigned short* QInternalBuffer() { return Buffer.internal; }
    unsigned short* QHeapBuffer() { return uiUsingInternalBuffer ? 0 : Buffer.heap; }
    unsigned short* QBuffer() { return uiUsingInternalBuffer ? QInternalBuffer() : QHeapBuffer(); }
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union {
        unsigned short internal[4];
        unsigned short* heap;
    } Buffer;
};

class StackIndexArray : public BSTSmallArrayHeapAllocator, public BSTArrayBase {
public:
    StackIndexArray() {}
    StackIndexArray(const StackIndexArray& arOther) { arOther.FUN_140a97480(*this); }
    ~StackIndexArray()
    {
        if (QBuffer()) {
            Deallocate();
            size = 0;
        }
    }
    bool FUN_140a97480(StackIndexArray& arDest) const;
    unsigned short& operator[](unsigned int auiIndex) { return QBuffer()[auiIndex]; }
    unsigned short operator[](unsigned int auiIndex) const
    {
        return const_cast<StackIndexArray*>(this)->QBuffer()[auiIndex];
    }
};

class InventoryUserUIInterfaceEntry {
public:
    InventoryUserUIInterfaceEntry(ObjectRefHandle ahItemOwner, TESBoundObject* apObject, unsigned int auiStackID)
        : hInvHandle(ahItemOwner, apObject)
    {
        AddStackID(auiStackID);
    }
    void AddStackID(unsigned int auiStackID);

    InventoryInterface::Handle hInvHandle;
    StackIndexArray usStackIndexA;
    unsigned int QHandleID() const { return hInvHandle.uiID; }
};

class ContainerMenuBase {
public:
    class ItemSorter {
    public:
        enum SORT_ON_FIELD { SOF_ALPHABETICAL = 0 };

        int operator()(const InventoryUserUIInterfaceEntry& arEntry1, const InventoryUserUIInterfaceEntry& arEntry2) const
        {
            unsigned int uiEntry2StackID = arEntry2.usStackIndexA[0];
            unsigned int uiEntry1StackID = arEntry1.usStackIndexA[0];
            SORT_ON_FIELD eSortField = eSortFieldA[uiCurrentSort];
            return Sort(arEntry1.QHandleID(), arEntry2.QHandleID(), uiEntry1StackID, uiEntry2StackID, eSortField);
        }

        SORT_ON_FIELD eSortFieldA[14];
        unsigned int uiCurrentSort;

    private:
        static int Sort(unsigned int aEntry1HandleID, unsigned int aEntry2HandleID, unsigned int auiEntry1StackID,
                        unsigned int auiEntry2StackID, SORT_ON_FIELD aSortField);
    };
};

class BGSInventoryItem {
public:
    TESBoundObject* pObject;
    void* spStackData;
};

struct InvInterfaceStateChangeEvent {
    InvInterfaceStateChangeEvent(int aeChange, unsigned int auiIndex) : eChange(aeChange), uiIndex(auiIndex) {}
    int eChange;
    unsigned int uiIndex;
};

class InvInterfaceStateChangeEventSource {
public:
    void FUN_140aa25e0(const InvInterfaceStateChangeEvent& arEvent);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        if (this->data) {
            DestructItems(static_cast<T*>(this->data), size);
            this->Deallocate();
            size = 0;
        }
    }
    static void DestructItems(T* apItems, unsigned int auiCount)
    {
        for (unsigned int i = 0; i < auiCount; ++i)
            apItems[i].~T();
    }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    T* begin()
    {
        T* pitem = static_cast<T*>(this->data);
        if (!size)
            pitem = 0;
        return pitem;
    }
    T* end()
    {
        T* pitem;
        if (!size)
            pitem = 0;
        else
            pitem = static_cast<T*>(this->data) + size;
        return pitem;
    }
    void Insert(unsigned int auiIndex, const T& arValue)
    {
        if (InsertUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->data, this->capacity, auiIndex, sizeof(T)))
            new (&static_cast<T*>(this->data)[auiIndex]) T(arValue);
    }
};

class InventoryUserUIInterface : public InvInterfaceStateChangeEventSource {
public:
    unsigned char eventSourceState[0x58];
    ObjectRefHandle hInventoryRef;
    BSTArray<InventoryUserUIInterfaceEntry> stackedEntries;
};

struct ProcessedStack {
    const void* pStack;
    StackIndexArray usStackIDs;
};

// Closure of the lambda run by BGSInventoryItem::ForEachStack.
struct lambda_ForEachStack {
    BSTArray<ProcessedStack, BSScrapArrayAllocator>* pprocessedStacksA;
    unsigned short* puistackID;
    void* pvalidationFunctor;
    const BGSInventoryItem* pitem;
};

void FUN_140b0f3b0(const BGSInventoryItem* apItem, const lambda_ForEachStack& arFunctor);

// Closure of this lambda.
struct lambda_3dafc9562918b247d90c56c317a96471 {
    void* pvalidationFunctor;
    InventoryUserUIInterface* pinterface;
    const ContainerMenuBase::ItemSorter* psorter;
};

template <class T, class Compare>
__forceinline unsigned int SortedInsert(BSTArray<T>& arArray, const T& arValue, const Compare& arCompare)
{
    unsigned int index = ~0u;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int low = 0;
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            int iresult = arCompare(arValue, arArray[static_cast<unsigned int>(middle)]);
            if (iresult > 0)
                low = middle + 1;
            else if (iresult < 0)
                high = middle - 1;
            else
                index = middle;
        }
        if (index == ~0u)
            index = low;
    }
    if (index != ~0u)
        arArray.Insert(index, arValue);
    return index;
}

// src: PC_PDB_2019 0x140b0d8d0
int FUN_140b0d8d0(const lambda_3dafc9562918b247d90c56c317a96471* apThis, const BGSInventoryItem& arItem)
{
    BSTArray<ProcessedStack, BSScrapArrayAllocator> processedStacksA;
    unsigned short uistackID = 0;
    {
        lambda_ForEachStack functor = {
            &processedStacksA, &uistackID, apThis->pvalidationFunctor, &arItem
        };
        FUN_140b0f3b0(&arItem, functor);
    }

    for (ProcessedStack* pstack = processedStacksA.begin(), *pend = processedStacksA.end(); pstack != pend; ++pstack) {
        InventoryUserUIInterfaceEntry newEntry(apThis->pinterface->hInventoryRef, arItem.pObject, pstack->usStackIDs[0]);
        for (unsigned int i = 1; i < pstack->usStackIDs.size; ++i)
            newEntry.AddStackID(pstack->usStackIDs[i]);

        InvInterfaceStateChangeEvent newAddEvent(
            0, SortedInsert(apThis->pinterface->stackedEntries, newEntry, *apThis->psorter));
        apThis->pinterface->FUN_140aa25e0(newAddEvent);
    }
    return 1;
}
}   // namespace f4m_140b0d8d0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140b0dc60
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140b0dc60 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESObjectREFR;
class TESBoundObject;

template <int A, int B>
class BSUntypedPointerHandle {};

template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    unsigned int uiHandle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace InventoryInterface {
class Handle {
public:
    Handle(ObjectRefHandle ahItemOwner, TESBoundObject* apObject);
    Handle(const Handle& arOther) { FUN_1401a3480(arOther); }
    ~Handle() { FUN_1401a3530(); }
    void FUN_1401a3480(const Handle& arOther);
    void FUN_1401a3530();
    unsigned int uiID;
};
}

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();
};

class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    BSTSmallArrayHeapAllocator()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }
    unsigned short* QInternalBuffer() { return Buffer.internal; }
    unsigned short* QHeapBuffer() { return uiUsingInternalBuffer ? 0 : Buffer.heap; }
    unsigned short* QBuffer() { return uiUsingInternalBuffer ? QInternalBuffer() : QHeapBuffer(); }
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union {
        unsigned short internal[4];
        unsigned short* heap;
    } Buffer;
};

class StackIndexArray : public BSTSmallArrayHeapAllocator, public BSTArrayBase {
public:
    StackIndexArray() {}
    StackIndexArray(const StackIndexArray& arOther) { arOther.FUN_140a97480(*this); }
    ~StackIndexArray()
    {
        if (QBuffer()) {
            Deallocate();
            size = 0;
        }
    }
    bool FUN_140a97480(StackIndexArray& arDest) const;
    unsigned short& operator[](unsigned int auiIndex) { return QBuffer()[auiIndex]; }
    unsigned short operator[](unsigned int auiIndex) const
    {
        return const_cast<StackIndexArray*>(this)->QBuffer()[auiIndex];
    }
};

class InventoryUserUIInterfaceEntry {
public:
    InventoryUserUIInterfaceEntry(ObjectRefHandle ahItemOwner, TESBoundObject* apObject, unsigned int auiStackID)
        : hInvHandle(ahItemOwner, apObject)
    {
        AddStackID(auiStackID);
    }
    void AddStackID(unsigned int auiStackID);

    InventoryInterface::Handle hInvHandle;
    StackIndexArray usStackIndexA;
    unsigned int QHandleID() const { return hInvHandle.uiID; }
};

class ContainerMenuBase {
public:
    class ItemSorter {
    public:
        enum SORT_ON_FIELD { SOF_ALPHABETICAL = 0 };

        int operator()(const InventoryUserUIInterfaceEntry& arEntry1, const InventoryUserUIInterfaceEntry& arEntry2) const
        {
            unsigned int uiEntry2StackID = arEntry2.usStackIndexA[0];
            unsigned int uiEntry1StackID = arEntry1.usStackIndexA[0];
            SORT_ON_FIELD eSortField = eSortFieldA[uiCurrentSort];
            return Sort(arEntry1.QHandleID(), arEntry2.QHandleID(), uiEntry1StackID, uiEntry2StackID, eSortField);
        }

        SORT_ON_FIELD eSortFieldA[14];
        unsigned int uiCurrentSort;

    private:
        static int Sort(unsigned int aEntry1HandleID, unsigned int aEntry2HandleID, unsigned int auiEntry1StackID,
                        unsigned int auiEntry2StackID, SORT_ON_FIELD aSortField);
    };
};

class BGSInventoryItem {
public:
    TESBoundObject* pObject;
    void* spStackData;
};

struct InvInterfaceStateChangeEvent {
    InvInterfaceStateChangeEvent(int aeChange, unsigned int auiIndex) : eChange(aeChange), uiIndex(auiIndex) {}
    int eChange;
    unsigned int uiIndex;
};

class InvInterfaceStateChangeEventSource {
public:
    void FUN_140aa25e0(const InvInterfaceStateChangeEvent& arEvent);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        if (this->data) {
            DestructItems(static_cast<T*>(this->data), size);
            this->Deallocate();
            size = 0;
        }
    }
    static void DestructItems(T* apItems, unsigned int auiCount)
    {
        for (unsigned int i = 0; i < auiCount; ++i)
            apItems[i].~T();
    }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    T* begin()
    {
        T* pitem = static_cast<T*>(this->data);
        if (!size)
            pitem = 0;
        return pitem;
    }
    T* end()
    {
        T* pitem;
        if (!size)
            pitem = 0;
        else
            pitem = static_cast<T*>(this->data) + size;
        return pitem;
    }
    void Insert(unsigned int auiIndex, const T& arValue)
    {
        if (InsertUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->data, this->capacity, auiIndex, sizeof(T)))
            new (&static_cast<T*>(this->data)[auiIndex]) T(arValue);
    }
};

class InventoryUserUIInterface : public InvInterfaceStateChangeEventSource {
public:
    unsigned char eventSourceState[0x58];
    ObjectRefHandle hInventoryRef;
    BSTArray<InventoryUserUIInterfaceEntry> stackedEntries;
};

struct ProcessedStack {
    const void* pStack;
    StackIndexArray usStackIDs;
};

// Closure of the lambda run by BGSInventoryItem::ForEachStack.
struct lambda_ForEachStack {
    BSTArray<ProcessedStack, BSScrapArrayAllocator>* pprocessedStacksA;
    unsigned short* puistackID;
    void* pvalidationFunctor;
    const BGSInventoryItem* pitem;
};

void FUN_140b0f620(const BGSInventoryItem* apItem, const lambda_ForEachStack& arFunctor);

// Closure of this lambda.
struct lambda_dfe16f1f34cd310db60cc908a919e8a2 {
    void* pvalidationFunctor;
    InventoryUserUIInterface* pinterface;
    const ContainerMenuBase::ItemSorter* psorter;
};

template <class T, class Compare>
__forceinline unsigned int SortedInsert(BSTArray<T>& arArray, const T& arValue, const Compare& arCompare)
{
    unsigned int index = ~0u;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int low = 0;
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            int iresult = arCompare(arValue, arArray[static_cast<unsigned int>(middle)]);
            if (iresult > 0)
                low = middle + 1;
            else if (iresult < 0)
                high = middle - 1;
            else
                index = middle;
        }
        if (index == ~0u)
            index = low;
    }
    if (index != ~0u)
        arArray.Insert(index, arValue);
    return index;
}

// src: PC_PDB_2019 0x140b0dc60
int FUN_140b0dc60(const lambda_dfe16f1f34cd310db60cc908a919e8a2* apThis, const BGSInventoryItem& arItem)
{
    BSTArray<ProcessedStack, BSScrapArrayAllocator> processedStacksA;
    unsigned short uistackID = 0;
    {
        lambda_ForEachStack functor = {
            &processedStacksA, &uistackID, apThis->pvalidationFunctor, &arItem
        };
        FUN_140b0f620(&arItem, functor);
    }

    for (ProcessedStack* pstack = processedStacksA.begin(), *pend = processedStacksA.end(); pstack != pend; ++pstack) {
        InventoryUserUIInterfaceEntry newEntry(apThis->pinterface->hInventoryRef, arItem.pObject, pstack->usStackIDs[0]);
        for (unsigned int i = 1; i < pstack->usStackIDs.size; ++i)
            newEntry.AddStackID(pstack->usStackIDs[i]);

        InvInterfaceStateChangeEvent newAddEvent(
            0, SortedInsert(apThis->pinterface->stackedEntries, newEntry, *apThis->psorter));
        apThis->pinterface->FUN_140aa25e0(newAddEvent);
    }
    return 1;
}

}   // namespace f4m_140b0dc60
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
