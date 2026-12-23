// src/f4staging/f4blk_1403f0000_a_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "NiPoint3.h"

// @f4 0x1403fac60
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1403fac60 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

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
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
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

    BSTArray() {}
    ~BSTArray()
    {
        if (Allocator::QBuffer())
        {
            Allocator::Deallocate();
            size = 0;
        }
    }

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }
};

// src: PC_PDB_2019 (BSScrapArray)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore: the allocated size and whether the local buffer is in use)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocator()
    {
        uiAllocSize = 0;
        bLocal = 1;
    }

    void* QBuffer() { return bLocal ? static_cast<void*>(cLocal) : pHeap; }

    union
    {
        void* pHeap;
        char cLocal[N];
    };
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
    BSTSmallArray() {}
    ~BSTSmallArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            size = 0;
        }
    }
};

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

class ExtraDataList;

// src: PC_PDB_2019 (TESBoundObject, a TESForm)
class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    TESBoundObject* pObject;
    void* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;   // 0x58
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;            // 0x78
};

// src: PC_PDB_2019 (ITEM_REMOVE_REASON)
enum ITEM_REMOVE_REASON
{
    IRR_NONE = 0,
};

class TESObjectREFR;

// The lambda RemoveAllOutfitItems passes to the inventory's ForEach: collects the objects that came from the outfit
// (its body is the ForEach instance FUN_14041b710).
struct lambda_3fa7211a206cbe8713fa76b8db17b899
{
    explicit lambda_3fa7211a206cbe8713fa76b8db17b899(BSScrapArray<TESBoundObject*>& arOutfitItems) : rOutfitItems(arOutfitItems) {}

    BSScrapArray<TESBoundObject*>& rOutfitItems;
};

void FUN_14041b710(BSTArray<BGSInventoryItem>& arItems, const lambda_3fa7211a206cbe8713fa76b8db17b899& arFunctor);   // BSTArray<BGSInventoryItem>::ForEach<lambda>

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: pInventoryList at 0xf8; RemoveItem is virtual slot 109, +0x368)
class TESObjectREFR : public TESForm
{
public:
    // What to remove, and where it goes.  src: PC_PDB_2019 (TESObjectREFR::RemoveItemData)
    struct RemoveItemData
    {
        RemoveItemData(TESBoundObject* apObject, int aiNumber) : pObject(apObject), iNumber(aiNumber), eReason(IRR_NONE), pOtherContainer(0), pDropLoc(0), pRotate(0) {}

        BSTSmallArray<ExtraDataList*, 2> stackData;
        TESBoundObject* pObject;
        int iNumber;
        ITEM_REMOVE_REASON eReason;
        TESObjectREFR* pOtherContainer;
        const NiPoint3* pDropLoc;
        const NiPoint3* pRotate;
    };

    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual BSPointerHandle<TESObjectREFR> RemoveItem(RemoveItemData& arData);   // slot 109 (+0x368)

    void RemoveAllOutfitItems();

    // Visits the inventory's items under its read lock.
    template <class F>
    void ForEachInventoryItem(const F& arFunctor)
    {
        BGSInventoryList* pList = pInventoryList;
        if (pList)
        {
            BSAutoReadLock kLock(&pList->rwLock);
            FUN_14041b710(pList->data, arFunctor);
        }
    }

    char cOBJ_REFR[0xd8];
    BGSInventoryList* pInventoryList;   // 0xf8
};

// Removes every item of the reference's inventory that came from its outfit.
// src: PC_PDB_2019 0x1403fac60
void TESObjectREFR::RemoveAllOutfitItems()
{
    BSScrapArray<TESBoundObject*> removeItemsA;
    ForEachInventoryItem(lambda_3fa7211a206cbe8713fa76b8db17b899(removeItemsA));
    for (BSScrapArray<TESBoundObject*>::iterator it = removeItemsA.begin(), itEnd = removeItemsA.end(); it != itEnd; ++it)
    {
        RemoveItemData kData(*it, 1);
        RemoveItem(kData);
    }
}
}   // namespace f4m_1403fac60
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
