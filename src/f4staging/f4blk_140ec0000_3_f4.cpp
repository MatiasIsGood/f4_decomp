// src/f4staging/f4blk_140ec0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSPointerHandle.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140ec3d70
namespace f4m_140ec3d70 {
// PerkUtilities::UpdateHighlightedObjects (0x140ec3d70). src: PC_PDB_2019 (name, locals highlightObjectArena,
// previousHighlightedObjectMap, spvatsTarget; the callee names and template arguments bound in the map)

class NiAVObject;

// src: PC_PDB_2019 (VatsEffectTarget, 0xa8 bytes: intrusively reference counted; constructor and destructor bound in the map)
class VatsEffectTarget
{
public:
    explicit VatsEffectTarget(NiAVObject* apTarget);   // 0x1401e7d70
    ~VatsEffectTarget();                              // 0x1401e7e60

    // src: reasoned (allocated through the engine's memory manager)
    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    long uiRefCount;            // 0x0
    char cPad04[0xa8 - 4];      // the rest of the 0xa8 bytes (fields not modelled here)
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount: acquires and releases through the object's own count)
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apPtr) { _InterlockedIncrement(&apPtr->uiRefCount); }
    template <class T>
    static void Release(T* apPtr)
    {
        if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    explicit BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            RefManager::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager::Release(pPtr);
    }

    T* pPtr;
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: PC_PDB_2019 (TESObjectREFR); the virtual functions after TESForm's are numbered up to the one used (as the
// verified 0x1404318e0)
class TESObjectREFR : public TESForm
{
public:
    virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c(); virtual void Virtual4d();
    virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50(); virtual void Virtual51();
    virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54(); virtual void Virtual55();
    virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58(); virtual void Virtual59();
    virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c(); virtual void Virtual5d();
    virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60(); virtual void Virtual61();
    virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64(); virtual void Virtual65();
    virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68(); virtual void Virtual69();
    virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c(); virtual void Virtual6d();
    virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70(); virtual void Virtual71();
    virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74(); virtual void Virtual75();
    virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78(); virtual void Virtual79();
    virtual void Virtual7a(); virtual void Virtual7b(); virtual void Virtual7c(); virtual void Virtual7d();
    virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80(); virtual void Virtual81();
    virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84(); virtual void Virtual85();
    virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88(); virtual void Virtual89();
    virtual void Virtual8a();
    // VS2012 lays out overloaded virtuals in reverse declaration order: Get3D() lands in slot 0x8c (+0x460)
    virtual NiAVObject* Get3D() const;                    // slot 0x8c (+0x460)  src: PC_PDB_2019 0x140405e50
    virtual NiAVObject* Get3D(bool abBackground) const;   // slot 0x8b (+0x458)  src: PC_PDB_2019 0x14042ad90

    ObjectRefHandle GetHandle();   // src: PC_PDB_2019 0x140411410
};

namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiSeed);   // 0x141b107a0
}

// src: PC_PDB_2019 (ScrapHeap: the per-thread scrap heap; Deallocate bound in the map)
class ScrapHeap
{
public:
    void Deallocate(void* apMemory);   // 0x141b14580
};

// src: PC_PDB_2019 (BSTScatterTable building blocks: an entry is the key/value storage, then the chain pointer)
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy;

template <class T, class Handle>
struct BSTScatterTableDefaultHashPolicy<BSPointerHandle<T, Handle> >
{
    unsigned int operator()(const BSPointerHandle<T, Handle>& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey.iBits, 0);
        return uiHash;
    }
};

// src: PC_PDB_2019 (the two table allocators: the heap one keeps only the table, the scrap one also its scrap heap)
template <class Entry>
struct BSTScatterTableHeapAllocator
{
    void Deallocate(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void* pPad00;      // 0x00
    Entry* pEntries;   // 0x08
};

template <class Entry>
class BSTScatterTableScrapAllocator
{
public:
    void Deallocate(void* apMemory) { pHeap->Deallocate(apMemory); }

    ScrapHeap* pHeap;   // 0x00
    Entry* pEntries;    // 0x08
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    // src: PC_PDB_2019 (the kernel's functor types named in the map)
    struct AlwaysMatchFunctor
    {
    };
    struct NoOpPreviousValueFunctor
    {
    };

    template <class Functor>
    bool ConditionalRemoveAt(Entry* apTable, unsigned int auiHash, const Key& akKey, Functor& aFunctor);
    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHash, const Key& akKey, const Value& aValue, Functor& aFunctor);

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    Entry* pSentinel;           // 0x10
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Kernel::Key Key;
    typedef typename Kernel::Value Value;
    typedef typename Kernel::Entry Entry;

    // src: PC_PDB_2019 (BSTScatterTableBase<>::Iterator: the current slot and the end of the table)
    struct Iterator
    {
        Iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        Entry* operator->() const { return pEntry; }
        bool operator!=(const Iterator& arOther) const { return pEntry != arOther.pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    // src: reasoned name (an empty slot below the end)
    static bool IsUnoccupied(const Entry* apEntry, const Entry* apEnd) { return apEntry < apEnd && !apEntry->pNext; }
    // the first occupied slot at or after apEntry (as the verified scatter-table walks)
    // Q14: the condition in an inline call keeps the game's top-tested loop
    static Entry* GetOccupied(Entry* apEntry, const Entry* apEnd)
    {
        while (IsUnoccupied(apEntry, apEnd))
            ++apEntry;
        return apEntry;
    }
    Iterator begin() const
    {
        Entry* pEntry = 0;
        Entry* pEnd = 0;
        if (kAllocator.pEntries)
        {
            pEntry = kAllocator.pEntries;
            pEnd = kAllocator.pEntries + this->uiCapacity;
            pEntry = GetOccupied(pEntry, pEnd);
        }
        Iterator it = { pEntry, pEnd };
        return it;
    }
    Iterator end() const
    {
        Entry* pEnd = kAllocator.pEntries ? kAllocator.pEntries + this->uiCapacity : 0;
        Iterator it = { pEnd, pEnd };
        return it;
    }

    unsigned int size() const { return this->uiCapacity - this->uiFree; }

    // src: reasoned names (the public entry points over the kernel and the private members)
    // (no name in the map: the pair callback the table is cleared with)
    static void FUN_140ee46e0(const Key& akKey, const Value& aValue);
    void Clear() { KillTable(FUN_140ee46e0, true); }
    bool RemoveAt(const Key& akKey)
    {
        typename Kernel::AlwaysMatchFunctor kFunctor;
        return this->ConditionalRemoveAt(kAllocator.pEntries, (*this)(akKey), akKey, kFunctor);
    }
    void SetAtImpl(const Key& akKey, const Value& aValue)
    {
        const unsigned int uiHash = (*this)(akKey);
        typename Kernel::NoOpPreviousValueFunctor kFunctor;
        while (!this->SetAt(kAllocator.pEntries, uiHash, akKey, aValue, kFunctor))
            Rehash();
    }

    ~BSTScatterTableBase() { KillTable(FUN_140ee46e0, true); }

protected:
    explicit BSTScatterTableBase(unsigned int auiCapacity);
    bool QContainsKeyImpl(const Key& akKey) const;
    template <class Functor>
    void ForEachImpl(const Functor& aFunctor) const;

private:
    template <class Functor>
    void KillTable(Functor& aFunctor, bool abFreeTable);
    void Rehash();

public:
    typename Traits::AllocatorType kAllocator;   // 0x18
};

// src: PC_PDB_2019 0x140ed39b0 (this instance; the kept copy): calls the functor on each pair, destroys the entries, frees
// the table when asked and resets the counts
// @f4-second-body 0x140ed39b0
template <class Traits>
template <class Functor>
void BSTScatterTableBase<Traits>::KillTable(Functor& aFunctor, bool abFreeTable)
{
    if (kAllocator.pEntries)
    {
        unsigned int uiRemaining = this->uiCapacity;
        if (uiRemaining)
        {
            Entry* pEntry = kAllocator.pEntries;
            do
            {
                --uiRemaining;
                if (pEntry->pNext)
                {
                    Key kKey = pEntry->key;
                    aFunctor(kKey, pEntry->value);
                    pEntry->pNext = 0;
                    // Q14: the value's pointer is read before the chain clear and released after it (the game's
                    // order; the smart pointer's own destructor reads it after the store)
                    BSTSmartPointerIntrusiveRefCount::Release(pEntry->value.pPtr);
                }
                ++pEntry;
            } while (uiRemaining);
        }
        if (abFreeTable)
        {
            kAllocator.Deallocate(kAllocator.pEntries);
            this->uiCapacity = 0;
            kAllocator.pEntries = 0;
        }
    }
    else
    {
        this->uiCapacity = 0;
    }
    this->uiFree = this->uiCapacity;
    this->uiGood = this->uiCapacity;
}

// src: PC_PDB_2019 (BSTHashMap building blocks: the traits name the table, BSTHashMapBase derives from it)
template <class Key, class Value>
struct BSTDefaultScatterTable
{
    typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > TableType;
};

template <class Key, class Value>
class BSTDefaultScrapScatterTable
{
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > TableType;
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef typename Table::TableType TableType;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::TableType
{
public:
    typedef typename Traits::TableType TableType;
    typedef typename TableType::Key Key;
    typedef typename TableType::Value Value;

    // src: PC_PDB_2019 (BSTHashMapBase<>::CopyKV: copies each pair into another map; out of line inside ForEachImpl)
    template <class OtherTraits>
    struct CopyKV
    {
        explicit CopyKV(BSTHashMapBase<OtherTraits>& arDest) : pDest(&arDest) {}

        BSTHashMapBase<OtherTraits>* pDest;
    };

    explicit BSTHashMapBase(unsigned int auiCapacity) : TableType(auiCapacity) {}

    bool QContainsKey(const Key& akKey) const { return this->QContainsKeyImpl(akKey); }

    template <class OtherTraits>
    void CopyTo(BSTHashMapBase<OtherTraits>& arDest) const { this->ForEachImpl(CopyKV<OtherTraits>(arDest)); }
};

typedef BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> VatsEffectTargetPtr;
typedef BSTHashMapBase<BSTHashMapTraits<ObjectRefHandle, VatsEffectTargetPtr, BSTDefaultScatterTable<ObjectRefHandle, VatsEffectTargetPtr> > >
    HighlightMap;
typedef BSTHashMapBase<BSTHashMapTraits<ObjectRefHandle, VatsEffectTargetPtr, BSTDefaultScrapScatterTable<ObjectRefHandle, VatsEffectTargetPtr> > >
    ScrapHighlightMap;

// the highlighted-object map (a file static of PerkUtilities, no name in the map; its table part is DAT_143796270)
extern HighlightMap DAT_143796268;

// src: PC_PDB_2019 (BSTObjectArenaScrapAllocBase: the scrap heap an object arena allocates from; constructor bound in the map)
class BSTObjectArenaScrapAllocBase
{
public:
    BSTObjectArenaScrapAllocBase();   // 0x141b13830

    ScrapHeap* pHeap;   // 0x00
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
};

// src: PC_PDB_2019 (BSTObjectArena<T, Allocator, N>: a chain of N-item pages; destructor bound in the map)
template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T aItems[N];
        Page* pNext;
    };

    BSTObjectArena()
    {
        ppNextLink = &pFirst;
        pReserved = 0;
        pEnd = 0;
        pFirst = 0;
        pLast = 0;
        pBegin = 0;
        uiSize = 0;
    }
    ~BSTObjectArena();   // 0x1402394e0

    T* EndPosition() const
    {
        T* pResult = pEnd;
        if (pLast && pEnd >= pLast->aItems + N && pLast->pNext)
            pResult = pLast->pNext->aItems;
        return pResult;
    }

    struct iterator
    {
        iterator(T* apItem, Page* apPage) : pItem(apItem), pPage(apPage) {}
        iterator& operator++()
        {
            ++pItem;
            if (pItem >= pPage->aItems + N)
            {
                pPage = pPage->pNext;
                if (pPage)
                    pItem = pPage->aItems;
            }
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pItem != arOther.pItem; }
        T& operator*() const { return *pItem; }

        T* pItem;
        Page* pPage;
    };
    iterator end() const { return iterator(EndPosition(), 0); }
    iterator begin() const { return pBegin == pEnd ? end() : iterator(pFirst ? pBegin : 0, pFirst); }

    Page* pFirst;          // 0x08
    Page** ppNextLink;     // 0x10
    Page* pLast;           // 0x18
    void* pReserved;       // 0x20
    T* pEnd;               // 0x28
    T* pBegin;             // 0x30
    unsigned int uiSize;   // 0x38
};

typedef BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32> RefArena;

extern unsigned int DAT_1458df4d8;
extern float DAT_14372c6a8;
extern float DAT_14372c6c0;
extern float DAT_1467230d0;
extern float DAT_1438c8334;

// src: PC_PDB_2019 (VatsEffectControl: the static entry points bound in the map)
class VatsEffectControl
{
public:
    static void AddTarget(const VatsEffectTargetPtr& aspTarget);      // 0x1401e83e0
    static void RemoveTarget(const VatsEffectTargetPtr& aspTarget);   // 0x1401e85a0
    static void Enable(bool abA, bool abB);    // 0x1401e8220
    static void Disable(bool abA);             // 0x1401e82a0
};

namespace PerkUtilities
{
bool CanHighlightObjects();                          // 0x140ec79f0
void ClearHighlightedObjects();                      // 0x140ec4310
void GatherHighlightObjects(RefArena& arArena);      // 0x140ec76a0
void UpdateHighlightedObjects();
}


// src: PC_PDB_2019 0x140ec3d70
void PerkUtilities::UpdateHighlightedObjects()
{
    if (CanHighlightObjects())
    {
        ScrapHighlightMap previousHighlightedObjectMap(DAT_143796268.size());
        previousHighlightedObjectMap.Clear();
        DAT_143796268.CopyTo(previousHighlightedObjectMap);

        const unsigned int uiOldCount = previousHighlightedObjectMap.size();
        if (uiOldCount != 0 && !(DAT_1458df4d8 > 0))
        {
            for (ScrapHighlightMap::Iterator it = previousHighlightedObjectMap.begin(), itEnd = previousHighlightedObjectMap.end(); it != itEnd; ++it)
                VatsEffectControl::AddTarget(it->value);
        }

        RefArena highlightObjectArena;
        GatherHighlightObjects(highlightObjectArena);

        for (RefArena::iterator it = highlightObjectArena.begin(), itEnd = highlightObjectArena.end(); it != itEnd; ++it)
        {
            TESObjectREFR* pRef = *it;
            if (DAT_143796268.QContainsKey(pRef->GetHandle()))
            {
                previousHighlightedObjectMap.RemoveAt(pRef->GetHandle());
            }
            else
            {
                VatsEffectTargetPtr spvatsTarget(new VatsEffectTarget(pRef->Get3D()));
                VatsEffectControl::AddTarget(spvatsTarget);
                DAT_143796268.SetAtImpl(pRef->GetHandle(), spvatsTarget);
            }

        }

        {
            for (ScrapHighlightMap::Iterator it = previousHighlightedObjectMap.begin(), itEnd = previousHighlightedObjectMap.end(); it != itEnd; ++it)
            {
                ObjectRefHandle hRef = it->key;
                DAT_143796268.RemoveAt(hRef);
                VatsEffectControl::RemoveTarget(it->value);
            }
        }

        const unsigned int uiNewCount = DAT_143796268.size();
        bool bChanged = false;
        bool bActive = false;
        if (uiOldCount != uiNewCount)
        {
            bChanged = true;
            bActive = (uiNewCount != 0);
        }
        if (bChanged)
        {
            if (bActive)
            {
                DAT_1467230d0 = DAT_14372c6a8;
                DAT_1438c8334 = DAT_14372c6c0;
                VatsEffectControl::Enable(false, true);
            }
            else
            {
                DAT_1467230d0 = 0.0f;
                DAT_1438c8334 = 1.0f;
                VatsEffectControl::Disable(true);
            }
        }
    }
    else
    {
        ClearHighlightedObjects();
    }
}
}   // namespace f4m_140ec3d70
