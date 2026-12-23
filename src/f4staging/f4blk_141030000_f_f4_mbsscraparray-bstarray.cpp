// src/f4staging/f4blk_141030000_f_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <new>

// @f4 0x14103f210
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14103f210 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

extern float DAT_143722bc8; // the required-amount multiplier of the resource manager
extern float DAT_143722be0; // the regeneration time of the resource manager

class Actor;
class ActorValueInfo;
class CombatController;
class CombatInventory;
class HandleManager;

// src: PDB 1.10.155 (class BSHandleRefObject with its base NiRefObject written flat: the virtual functions, the reference count and its increment and decrement)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    unsigned int m_uiRefCount;

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

// ours: a placeholder for the form header, its size and virtual table only, so the handle-reference base sits at the game's offset in the actor stand-in
class TESFormBase {
public:
    virtual ~TESFormBase();
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (class Actor: the form header placeholder and the handle-reference base only; the other bases and members are not written)
class Actor : public TESFormBase, public BSHandleRefObject {
};

// src: PDB 1.10.155 (class template NiPointer: the member, the constructor, the destructor, the assignment of a pointer and the conversion)
template <class T>
class NiPointer {
public:
    T* pObject;

    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject) {
            pObject->DecRefCount();
        }
    }
    NiPointer& operator=(T* apObject)
    {
        if (pObject != apObject) {
            T* pOld = pObject;
            if (apObject) {
                apObject->IncRefCount();
            }
            pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
    operator T*() const { return pObject; }
};

// src: PDB 1.10.155 (the handle bits and the null handle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}

    static const BSUntypedPointerHandle hNull;

    uint32_t iBits;
};

// src: PDB 1.10.155 (class template BSPointerHandle: the wrapped handle member; the PDB class derives from the untyped handle)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle kHandle;
};

typedef BSPointerHandle<Actor> ActorHandle;

// ours: one entry of the pointer-handle table, the bits and the object pointer
struct HandleTableEntry {
    uint32_t iBits;
    BSHandleRefObject* pObject;
};

extern HandleTableEntry DAT_1438cd030[]; // the pointer-handle table

// src: PDB 1.10.155 (class template BSPointerHandleManagerInterface: the static GetSmartPointer, its body is the text's own)
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        const uint32_t iBits = aHandle.kHandle.iBits;
        if (iBits) {
            const uint32_t uiIndex = iBits & 0x1FFFFF;
            const uint32_t uiAge = iBits & 0x3E00000;
            HandleTableEntry& rEntry = DAT_1438cd030[uiIndex];
            spSmartPointerOut = rEntry.pObject ? static_cast<T*>(rEntry.pObject) : 0;
            if (!(rEntry.iBits & 0x4000000) || (rEntry.iBits & 0x3E00000) != uiAge
                || (static_cast<uint32_t>(spSmartPointerOut.pObject->m_uiRefCount) >> 11) != uiIndex) {
                spSmartPointerOut = 0;
            }
        } else {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// ours (the PDB has CombatHandlePtrProxy for this pairing): a cached actor pointer paired with the handle that is only needed when the cache is empty.
class CombatCachedActor {
public:
    CombatCachedActor(Actor* apCached, const ActorHandle& arHandle)
        : pCached(apCached)
        , hHandle(apCached ? reinterpret_cast<const ActorHandle&>(BSUntypedPointerHandle<21, 5>::hNull) : arHandle)
    {
    }

    Actor* pCached;
    ActorHandle hHandle;
};

// src: PDB 1.10.155 (class template CombatHandlePtr: the smart pointer and the raw pointer members and the conversion; the constructor from the cached pair is the text's own)
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatCachedActor& arCached)
    {
        if (arCached.hHandle.kHandle.iBits != 0) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arCached.hHandle, spActor);
            pActor = spActor.pObject;
        } else {
            pActor = arCached.pCached;
        }
    }

    operator T*() const { return pActor; }

    NiPointer<T> spActor;
    T* pActor;
};

// src: PDB 1.10.155 (class CombatController: the attacker handle, the cached attacker and the handle accessor; flat otherwise)
class CombatController {
public:
    ActorHandle QAttackerHandle() const { return hAttacker; }

    uint8_t unknown000[0x68];
    ActorHandle hAttacker;
    uint32_t unknown06c;
    uint8_t unknown070[0x108];
    NiPointer<Actor> spCachedAttacker;
};

// src: PDB 1.10.155 (the small-buffer allocator core and its union over the extension; members and accessors)
// The small-buffer allocator: a core (size, local-buffer flag, the heap pointer or the first local bytes) overlaid with
// the rest of the local buffer.
class BSTSmallArrayHeapAllocatorCore {
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }
    uint32_t QAllocSize() const { return uiAllocSize; }
    void Deallocate();
    void* QBuffer() { return uiUsingInternalBuffer ? static_cast<void*>(Buffer.InternalA) : Buffer.pExternal; }
    const void* QBuffer() const
    {
        return uiUsingInternalBuffer ? static_cast<const void*>(Buffer.InternalA) : Buffer.pExternal;
    }

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (class template BSTSmallArrayHeapAllocator: the union over the core and the extension, the constructor and the accessors)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    uint32_t QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }

    union {
        BSTSmallArrayHeapAllocatorCore Core;
        unsigned char BufferSpaceExtension[N + 8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (the array members used here: accessors, insertion, item construction, clear)
template <class T, class TArrayAllocator = BSTArrayHeapAllocator>
class BSTArray : public TArrayAllocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    T& operator[](uint32_t aiIndex) { return static_cast<T*>(TArrayAllocator::QBuffer())[aiIndex]; }
    const T& operator[](uint32_t aiIndex) const { return static_cast<const T*>(TArrayAllocator::QBuffer())[aiIndex]; }
    uint32_t GetSize() const { return size; }

    void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        T* pItems = static_cast<T*>(TArrayAllocator::QBuffer()) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i) {
            pItems[i].~T();
        }
    }

    void Clear(bool abFreeMemory)
    {
        if (TArrayAllocator::QBuffer()) {
            DestructItems(0, size);
            if (abFreeMemory) {
                TArrayAllocator::Deallocate();
            }
            size = 0;
        }
    }

    template <class TConstructArg>
    void ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, TConstructArg aArg)
    {
        T* pItem = static_cast<T*>(TArrayAllocator::QBuffer()) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i) {
            new (pItem) T(aArg);
            ++pItem;
        }
    }

    bool InsertUninitialized(uint32_t aiIndex)
    {
        return BSTArrayBase::InsertUninitialized(BSTArrayAllocatorFunctor<TArrayAllocator>(this), TArrayAllocator::QBuffer(),
            TArrayAllocator::QAllocSize(), aiIndex, sizeof(T));
    }

    bool Insert(uint32_t aiIndex, const T& aValue)
    {
        const bool bInserted = InsertUninitialized(aiIndex);
        if (bInserted) {
            ConstructItems<const T&>(aiIndex, 1, aValue);
        }
        return bInserted;
    }
};

// An array whose first N items live inside the object.
template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {
};

// src: PDB 1.10.155 (the pair type: members and constructors)
template <class TFirst, class TSecond>
struct BSTTuple {
    BSTTuple() {}
    BSTTuple(const TFirst& arFirst, const TSecond& arSecond) : First(arFirst), Second(arSecond) {}
    BSTTuple(const BSTTuple& arOtherPair) : First(arOtherPair.First), Second(arOtherPair.Second) {}

    TFirst First;
    TSecond Second;
};

namespace TupleUtils {
// Orders pairs by their first member: 1 when the left one is greater, -1 when it is smaller, else 0.
// src: PDB 1.10.155 (the first-member comparison functor)
template <class TFirst, class TSecond>
struct FirstObjectSortingFunctor {
    int operator()(const BSTTuple<TFirst, TSecond>& arP0, const BSTTuple<TFirst, TSecond>& arP1) const
    {
        int iResult = 0;
        if (arP0.First > arP1.First) {
            iResult = 1;
        } else if (arP1.First > arP0.First) {
            iResult = -1;
        }
        return iResult;
    }
};
}

// src: PDB 1.10.155 (the sorted-array search and insertion templates)
// Binary search of a sorted array: the index of an equal item (arbFoundExact set), else where the value goes.
template <class T, class TOrderFunctor, class TArrayAllocator, class TSearchValue>
inline uint32_t FindFirstGreaterEqualSorted(const BSTArray<T, TArrayAllocator>& arArray, const TSearchValue& arValue,
    const TOrderFunctor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    uint32_t uiIndex = 0xFFFFFFFFu;
    if (arArray.GetSize() == 0) {
        uiIndex = 0;
    } else {
        int32_t iHigh = static_cast<int32_t>(arArray.GetSize()) - 1;
        int32_t iLow = 0;
        while (iLow <= iHigh && uiIndex == 0xFFFFFFFFu) {
            const int32_t iMid = iLow + ((iHigh - iLow) >> 1);
            const int iCompare = arFunctor(arValue, arArray[static_cast<uint32_t>(iMid)]);
            if (iCompare > 0) {
                iLow = iMid + 1;
            } else if (iCompare < 0) {
                iHigh = iMid - 1;
            } else {
                uiIndex = static_cast<uint32_t>(iMid);
                arbFoundExact = true;
            }
        }
        if (uiIndex == 0xFFFFFFFFu) {
            uiIndex = static_cast<uint32_t>(iLow);
        }
    }
    return uiIndex;
}

// src: PDB 1.10.155 (the three-argument search)
template <class T, class TOrderFunctor, class TArrayAllocator, class TSearchValue>
inline uint32_t FindFirstGreaterEqualSorted(const BSTArray<T, TArrayAllocator>& arArray, const TSearchValue& arValue,
    const TOrderFunctor& arFunctor)
{
    bool bFoundExact;
    return FindFirstGreaterEqualSorted(arArray, arValue, arFunctor, bFoundExact);
}

// Inserts a value into a sorted array; returns its index.
// src: PDB 1.10.155 (the sorted insertion)
template <class T, class TOrderFunctor, class TArrayAllocator>
inline uint32_t SortedInsert(BSTArray<T, TArrayAllocator>& arArray, const T& arValue, const TOrderFunctor& arFunctor)
{
    const uint32_t uiIndex = FindFirstGreaterEqualSorted(arArray, arValue, arFunctor);
    if (uiIndex != 0xFFFFFFFFu) {
        arArray.Insert(uiIndex, arValue);
    }
    return uiIndex;
}

// ours: a flat view of the game's heap array (data, capacity, size) for the inventory arrays; the PDB type is BSTArray of NiPointer<CombatInventoryItem>
template <class T>
class BSTHeapArray {
public:
    T* data;
    uint32_t capacity;
    uint32_t unknown00c;
    uint32_t size;
    uint32_t unknown014;
};

// ours: the resource request an item returns, the actor value and the amount
struct CombatItemResource {
    CombatItemResource() : pActorValue(0), fAmount(0.0f) {}

    float GetAmount() const { return fAmount; }

    const ActorValueInfo* pActorValue;
    float fAmount;
};

class CombatInventoryResourceManager;

// src: PDB 1.10.155 (class CombatInventoryItem: the virtual functions by slot, the category enumeration; unnamed slots are named by their offset)
class CombatInventoryItem {
public:
    enum CATEGORY {};

    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual float GetMaxRange() const; // src: PDB 1.10.155 (CombatInventoryItem virtual)
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual bool CheckShouldEquip(CombatController* apController) const;
    virtual bool GetResource(CombatController* apController, CombatItemResource& arResource) const;

};

// src: PDB 1.10.155 (class CombatInventory: the combat controller pointer, the inventory arrays, the item validity test and the target function; flat otherwise)
class CombatInventory {
public:
    bool IsItemValid(const CombatInventoryItem* apItem) const;
    CombatController* GetCombatController() const { return pCombatController; }
    CombatInventoryItem* FindCurrentMaximumRangeItem(CombatInventoryItem::CATEGORY aeCategory) const;

    CombatController* pCombatController;
    BSTHeapArray<CombatInventoryItem*> InventoryArray[7];
};

// src: PDB 1.10.155 (class CombatInventoryResourceManager: the array, the owner, the inventory and the two multipliers, the constructor and CheckResource)
class CombatInventoryResourceManager {
public:
    struct ActorValueEntry {
        const ActorValueInfo* pActorValue;
        uint32_t unknown008;
        float fAvailable;
        float fMaximum;
    };

    CombatInventoryResourceManager(Actor* apOwner, const CombatInventory* apInventory, float afRequiredMult,
        float afRegenTime)
        : pOwner(apOwner)
        , pInventory(apInventory)
        , fRequiredMult(afRequiredMult)
        , fRegenTime(afRegenTime)
    {
    }

    ActorValueEntry& GetActorValueEntry(CombatInventoryItem* apItem, const ActorValueInfo* apActorValue);


    bool CheckResource(CombatInventoryItem* apItem)
    {
        CombatItemResource resource;
        if (apItem->GetResource(pInventory->GetCombatController(), resource)) {
            ActorValueEntry& rEntry = GetActorValueEntry(apItem, resource.pActorValue);
            const float fAmount = resource.GetAmount();
            if (fAmount * fRequiredMult >= rEntry.fAvailable && fAmount >= fRegenTime * rEntry.fMaximum) {
                return false;
            }
            rEntry.fAvailable -= fAmount;
        }
        return true;
    }

    BSTArray<ActorValueEntry, BSScrapArrayAllocator> ActorValueArray;
    Actor* pOwner;
    const CombatInventory* pInventory;
    float fRequiredMult;
    float fRegenTime;
};

// src: PC_PDB_2019 0x14103f210
CombatInventoryItem* CombatInventory::FindCurrentMaximumRangeItem(CombatInventoryItem::CATEGORY aeCategory) const
{
    CombatInventoryItem* pResult = 0;
    if (InventoryArray[aeCategory].size != 0) {
        BSTSmallArray<BSTTuple<float, CombatInventoryItem*>, 128> sortedItemArray;
        for (uint32_t uiIndex = 0; uiIndex < InventoryArray[aeCategory].size; ++uiIndex) {
            CombatInventoryItem* pItem = InventoryArray[aeCategory].data[uiIndex];
            if (IsItemValid(pItem)) {
                float fRange = pItem->GetMaxRange();
                if (fRange > 0.0f) {
                    SortedInsert(sortedItemArray, BSTTuple<float, CombatInventoryItem*>(fRange, pItem),
                        TupleUtils::FirstObjectSortingFunctor<float, CombatInventoryItem*>());
                }
            }
        }

        CombatHandlePtr<Actor> spattacker(
            CombatCachedActor(pCombatController->spCachedAttacker, pCombatController->QAttackerHandle()));
        CombatInventoryResourceManager resourceManager(spattacker, this, DAT_143722bc8, DAT_143722be0);
        for (int32_t iIndex = static_cast<int32_t>(sortedItemArray.GetSize()) - 1; iIndex >= 0; --iIndex) {
            CombatInventoryItem* pItem = sortedItemArray[iIndex].Second;
            if (pItem->CheckShouldEquip(pCombatController)) {
                if (resourceManager.CheckResource(pItem)) {
                    pResult = pItem;
                    break;
                }
            }
        }
    }
    return pResult;
}
}   // namespace f4m_14103f210
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
