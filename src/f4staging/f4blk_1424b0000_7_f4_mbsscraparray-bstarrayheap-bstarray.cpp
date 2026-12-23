// src/f4staging/f4blk_1424b0000_7_f4_mbsscraparray-bstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "BSIntrusiveRefCounted.h"
#include <new>
#include <string.h>

// @f4 0x1424b72a0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1424b72a0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1424b72a0 (function name, the locals)
// src: PDB 1.10.155 (class, struct, member, method, enumeration, parameter and local names, bases, layouts and
// template arguments of the stand-in types; the template parameter names T, TAllocator, TTraits, TLookup, TStored,
// TStorage, THashPolicy, TAllocator (the allocator templates), CHUNK, TFunctor, TEntry, KeyType, ValueType, LookupType
// and EntryType are ours where the PDB gives none)

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830, 0x141b107a0
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (struct template BSIntToType)
template <int TypeValue>
struct BSIntToType
{
};

namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC: the two-byte dispatch, and the dispatch itself)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<2>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, static_cast<unsigned int>(aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash with its parameter)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTSetKeyValuePolicy: the item, the constructor, QKey, QValue and SetValue)
template <class TLookup, class TStored>
struct BSTSetKeyValuePolicy
{
    BSTSetKeyValuePolicy(const TLookup& aKey, const TStored&) : Item(aKey) {}

    const TLookup& QKey() const { return Item; }
    const TStored& QValue() const { return Item; }
    void SetValue(const TStored&) {}

    TLookup Item;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the storage policy base, the constructor, the link, QKey,
// QValue and SetValue with their parameters)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    BSTScatterTableEntry(const TLookup& aKey, const TStored& aValue, BSTScatterTableEntry* apNext)
        : TStorage<TLookup, TStored>(aKey, aValue), pNext(apNext) {}
    // the entry destructor the table's destructor calls for each used entry (out of line in the game)
    ~BSTScatterTableEntry();

    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }
    void SetValue(const TStored& aValue) { TStorage<TLookup, TStored>::SetValue(aValue); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
    // src: PC_PDB_2019 0x1424bf0d0 (Allocate, with its parameter), 0x1424bf510 (Deallocate, with its parameter)
    TEntry* Allocate(unsigned int auiCount);
    void Deallocate(TEntry* apBlock);
};

// MemoryManager.h comes after this point in some builds of the kit, so the bodies sit below the class.
template <class TEntry>
inline TEntry* BSTScatterTableHeapAllocator<TEntry>::Allocate(unsigned int auiCount)
{
    return static_cast<TEntry*>(MemoryManager::Instance().Allocate(auiCount * sizeof(TEntry), 0, false));
}

template <class TEntry>
inline void BSTScatterTableHeapAllocator<TEntry>::Deallocate(TEntry* apBlock)
{
    MemoryManager::Instance().Deallocate(apBlock, false);
}

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PC_PDB_2019 0x1424bcb60 (SetAt<NoOpPreviousValueFunctor> for unsigned short), 0x1424b9e90 (ConditionalRemoveAt<AlwaysMatchFunctor> for unsigned short); src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members, the functors, HashToIndex, HashToEntry, ConstructEntry, GetNewEntry, SetAt and ConditionalRemoveAt with their parameters)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    // src: PDB 1.10.155 (NoOpPreviousValueFunctor)
    struct NoOpPreviousValueFunctor
    {
        void operator()(const ValueType&) const {}
    };

    // src: PDB 1.10.155 (AlwaysMatchFunctor)
    struct AlwaysMatchFunctor
    {
        bool operator()(const KeyType&, const ValueType&) const { return true; }
    };

    static void ConstructEntry(EntryType* apEntry, EntryType* apNext, const KeyType& aKey, const ValueType& aValue);

    unsigned int HashToIndex(unsigned int aHashValue) const { return aHashValue & (uiSize - 1); }

    EntryType* HashToEntry(EntryType* apTable, unsigned int aHashValue)
    {
        return &apTable[HashToIndex(aHashValue)];
    }

    EntryType* GetNewEntry(EntryType* apTable);

    bool SetAt(EntryType* apTable, unsigned int auiHashValue, EntryType* apEntry);

    template <class TFunctor>
    bool SetAt(EntryType* apTable, unsigned int aHashValue, const KeyType& aKey, const ValueType& aValue, TFunctor& aFunctor);

    template <class TFunctor>
    bool ConditionalRemoveAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& arKey, TFunctor& arFunctor)
    {
        bool bRemoved = false;
        if (apTable)
        {
            EntryType* pEntry = HashToEntry(apTable, auiHashValue);
            if (pEntry->pNext)
            {
                EntryType* pPrev = 0;
                do
                {
                    if (pEntry->QKey() == arKey && arFunctor(pEntry->QKey(), pEntry->QValue()))
                    {
                        bRemoved = true;
                        EntryType* pNext = pEntry->pNext;
                        if (pNext == pTerminator)
                        {
                            if (pPrev)
                                pPrev->pNext = pTerminator;
                            pEntry->pNext = 0;
                        }
                        else
                        {
                            pEntry->pNext = 0;
                            memcpy_s(pEntry, sizeof(EntryType), pNext, sizeof(EntryType));
                            pNext->pNext = 0;
                        }
                        ++uiFree;
                    }
                    else
                    {
                        pPrev = pEntry;
                        pEntry = pEntry->pNext;
                    }
                } while (!bRemoved && pEntry != pTerminator);
            }
        }
        return bRemoved;
    }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

template <class TTraits>
void BSTScatterTableKernel<TTraits>::ConstructEntry(EntryType* apEntry, EntryType* apNext, const KeyType& aKey, const ValueType& aValue)
{
    new (apEntry) EntryType(aKey, aValue, apNext);
}

// src: PC_PDB_2019 0x1424bfd90 (GetNewEntry for unsigned short; this body compiles to that copy exactly)
// The write-back on every pass, the mask held in a local and the single candidate pointer are what the kept copy
// needs; the step and the mask as two statements is what this caller needs (the kept copy matches either way).
// The local names uiMask and pCandidate are ours.
template <class TTraits>
typename BSTScatterTableKernel<TTraits>::EntryType* BSTScatterTableKernel<TTraits>::GetNewEntry(EntryType* apTable)
{
    EntryType* pFree = 0;
    if (uiFree > 0)
    {
        const unsigned int uiMask = uiSize - 1;
        do
        {
            --uiLastFree;
            uiLastFree &= uiMask;
            EntryType* pCandidate = &apTable[uiLastFree];
            if (!pCandidate->pNext)
                pFree = pCandidate;
        } while (!pFree);
        --uiFree;
    }
    return pFree;
}

// src: PC_PDB_2019 0x1424c1290 (SetAt with an entry, for unsigned short: the parameters)
// The entry form used when the table is rebuilt: the stored entry is copied whole, with no search for the key.
template <class TTraits>
bool BSTScatterTableKernel<TTraits>::SetAt(EntryType* apTable, unsigned int auiHashValue, EntryType* apEntry)
{
    if (apTable)
    {
        EntryType* pEntry = HashToEntry(apTable, auiHashValue);
        if (!pEntry->pNext)
        {
            memcpy_s(pEntry, sizeof(EntryType), apEntry, sizeof(EntryType));
            pEntry->pNext = pTerminator;
            --uiFree;
            return true;
        }

        EntryType* pFree = GetNewEntry(apTable);
        EntryType* pHome = HashToEntry(apTable, this->Hash(pEntry->QKey()));
        if (pEntry == pHome)
        {
            memcpy_s(pFree, sizeof(EntryType), apEntry, sizeof(EntryType));
            pFree->pNext = pEntry->pNext;
            pEntry->pNext = pFree;
        }
        else
        {
            EntryType* pPrev = pHome;
            while (pPrev->pNext != pEntry)
                pPrev = pPrev->pNext;
            memcpy_s(pFree, sizeof(EntryType), pEntry, sizeof(EntryType));
            pPrev->pNext = pFree;
            memcpy_s(pEntry, sizeof(EntryType), apEntry, sizeof(EntryType));
            pEntry->pNext = pTerminator;
        }
        return true;
    }
    return false;
}
template <class TTraits>
template <class TFunctor>
inline bool BSTScatterTableKernel<TTraits>::SetAt(EntryType* apTable, unsigned int aHashValue, const KeyType& aKey, const ValueType& aValue, TFunctor& aFunctor)
{
    if (apTable)
    {
        EntryType* pEntry = HashToEntry(apTable, aHashValue);
        if (!pEntry->pNext)
        {
            ConstructEntry(pEntry, pTerminator, aKey, aValue);
            --uiFree;
            return true;
        }

        EntryType* pIter = pEntry;
        do
        {
            if (pIter->QKey() == aKey)
            {
                aFunctor(pIter->QValue());
                pIter->SetValue(aValue);
                return true;
            }
            pIter = pIter->pNext;
        } while (pIter != pTerminator);

        EntryType* pFree = GetNewEntry(apTable);
        if (pFree)
        {
            EntryType* pHome = HashToEntry(apTable, this->Hash(pEntry->QKey()));
            if (pEntry == pHome)
            {
                ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                pEntry->pNext = pFree;
            }
            else
            {
                EntryType* pPrev = pHome;
                while (pPrev->pNext != pEntry)
                    pPrev = pPrev->pNext;
                memcpy_s(pFree, sizeof(EntryType), pEntry, sizeof(EntryType));
                pPrev->pNext = pFree;
                ConstructEntry(pEntry, pTerminator, aKey, aValue);
            }
            return true;
        }
        return false;
    }
    return false;
}

// src: PC_PDB_2019 0x1424c16f0 (SetAtImpl for unsigned short), 0x1424c1070 (RemoveImpl for unsigned short), 0x1424baca0 (ForEachImpl for the orphan array's shim); src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the constructor, the destructor, Rehash, SetAtImpl, RemoveImpl, ForEachImpl with their parameters, the table)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;

protected:
    BSTScatterTableBase(unsigned int auiSize);
    ~BSTScatterTableBase();

    static void NoOpKill(const KeyType&, const ValueType&) {}

    template <class TFunctor>
    void KillTable(TFunctor& aFunctor, bool abFreeMemory);

    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue)
    {
        unsigned int uiHash = this->Hash(aKey);
        typename BSTScatterTableKernel<TTraits>::NoOpPreviousValueFunctor functor;
        while (!this->SetAt(pTable, uiHash, aKey, aValue, functor))
            Rehash();
        return true;
    }

    bool RemoveImpl(const KeyType& aKey)
    {
        typename BSTScatterTableKernel<TTraits>::AlwaysMatchFunctor functor;
        return this->ConditionalRemoveAt(pTable, this->Hash(aKey), aKey, functor);
    }

    template <class TFunctor>
    void ForEachImpl(TFunctor& aFunctor) const;

private:
    void Rehash();

    typename TTraits::EntryType* pTable;
};

// src: PC_PDB_2019 0x1424bd5b0 (the constructor), 0x1424be300 (the destructor), 0x1424bc780 (KillTable), 0x1424c09c0
// (Rehash), 0x1424baca0 (ForEachImpl for the orphan array's shim): template members instantiated in this unit.
// The constructor and KillTable compile to the game's kept copies exactly; the destructor and Rehash do so row for
// row (the checker cannot name one callee of each). ForEachImpl follows the kept copy's begin/end walk but does not
// compile to it yet. NoOpKill is our name for the empty callback the destructor passes (folded in the game).
extern char DAT_1438a3a90;

template <class TTraits>
BSTScatterTableBase<TTraits>::BSTScatterTableBase(unsigned int auiSize)
{
    unsigned int uiNewSize;
    if (auiSize)
    {
        uiNewSize = 1;
        unsigned int uiBits = 31;
        while (uiNewSize < auiSize && uiBits--)
            uiNewSize += uiNewSize;
    }
    else
    {
        uiNewSize = 0;
    }
    this->uiSize = uiNewSize;
    this->uiFree = uiNewSize;
    this->uiLastFree = uiNewSize;
    this->pTerminator = reinterpret_cast<typename TTraits::EntryType*>(&DAT_1438a3a90);
    typename TTraits::EntryType* pNewTable = auiSize ? this->Allocate(uiNewSize) : 0;
    pTable = pNewTable;
    if (auiSize && pNewTable)
    {
        unsigned int uiCount = this->uiSize;
        while (uiCount--)
        {
            pNewTable->pNext = 0;
            ++pNewTable;
        }
    }
}

// src: PC_PDB_2019 0x1424bc780 (KillTable for a plain function: the parameters)
template <class TTraits>
template <class TFunctor>
void BSTScatterTableBase<TTraits>::KillTable(TFunctor& aFunctor, bool abFreeMemory)
{
    if (pTable)
    {
        typename TTraits::EntryType* pEntry = pTable;
        unsigned int uiCount = this->uiSize;
        while (uiCount--)
        {
            if (pEntry->pNext)
            {
                aFunctor(pEntry->QKey(), pEntry->QValue());
                pEntry->pNext = 0;
            }
            ++pEntry;
        }
        if (abFreeMemory)
        {
            this->Deallocate(pTable);
            this->uiSize = 0;
            pTable = 0;
        }
    }
    else
    {
        this->uiSize = 0;
    }
    this->uiFree = this->uiSize;
    this->uiLastFree = this->uiSize;
}

// src: PC_PDB_2019 0x1424be300 (the destructor)
template <class TTraits>
BSTScatterTableBase<TTraits>::~BSTScatterTableBase()
{
    KillTable(NoOpKill, true);
}

template <class TTraits>
void BSTScatterTableBase<TTraits>::Rehash()
{
    typedef typename TTraits::EntryType EntryType;
    const unsigned int uiOldSize = this->uiSize;
    EntryType* pOldTable = pTable;
    const unsigned int uiNewSize = uiOldSize ? uiOldSize * 2 : 8;
    pTable = this->Allocate(uiNewSize);
    this->uiSize = uiNewSize;
    this->uiFree = uiNewSize;
    this->uiLastFree = uiNewSize;
    if (pTable)
    {
        EntryType* pEntry = pTable;
        for (unsigned int uiCount = uiNewSize; uiCount != 0; --uiCount)
        {
            pEntry->pNext = 0;
            ++pEntry;
        }
    }
    if (pOldTable)
    {
        EntryType* pEntry = pOldTable;
        unsigned int uiCount = uiOldSize;
        while (uiCount--)
        {
            if (pEntry->pNext)
                this->SetAt(pTable, this->Hash(pEntry->QKey()), pEntry);
            ++pEntry;
        }
        this->Deallocate(pOldTable);
    }
}

template <class TTraits>
template <class TFunctor>
void BSTScatterTableBase<TTraits>::ForEachImpl(TFunctor& aFunctor) const
{
    typedef typename TTraits::EntryType EntryType;
    const EntryType* pIter = 0;
    const EntryType* pIterEnd = 0;
    if (pTable)
    {
        pIterEnd = pTable + this->uiSize;
        pIter = pTable;
        while (pIter < pIterEnd && !pIter->pNext)
            ++pIter;
    }
    const EntryType* pEnd = 0;
    if (pTable)
        pEnd = pTable + this->uiSize;
    while (pIter != pEnd)
    {
        if (aFunctor(pIter->QKey(), pIter->QValue()) == BSContainer::Stop)
            break;
        do
            ++pIter;
        while (pIter < pIterEnd && !pIter->pNext);
    }
}

// src: PDB 1.10.155 (class template BSTScatterTable: base, the constructor)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
public:
    BSTScatterTable(unsigned int auiSize) : BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >(auiSize) {}
};

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult, with its enumerators)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (struct template BSTSetTraits; the typedef name is ours)
template <class TLookup, template <class> class THashPolicy, template <class> class TAllocator>
struct BSTSetTraits
{
    typedef BSTScatterTable<TLookup, TLookup, BSTSetKeyValuePolicy, THashPolicy, TAllocator, 8> TableType;
};

// src: PC_PDB_2019 0x1424bf030 (AddElement for unsigned short), 0x1424c0d90 (RemoveElement for unsigned short), 0x1424c0370 (QSize for unsigned short); src: PDB 1.10.155 (class template BSTSetBase: the bases, the constructor, the nested shim functor with its member, the constructor and call operator, AddElement, RemoveElement, QSize and ForEach with their parameters and the shim local)
template <class TTraits>
class BSTSetBase : public TTraits, protected TTraits::TableType
{
public:
    typedef typename TTraits::TableType::KeyType LookupType;

    template <class TFunctor>
    class SetForEachShimFunctor
    {
    public:
        SetForEachShimFunctor(TFunctor& arFunctor) : rFunctor(arFunctor) {}

        BSContainer::ForEachResult operator()(const LookupType& akKey, const LookupType&)
        {
            return rFunctor(akKey);
        }

        TFunctor& rFunctor;
    };

    typedef typename TTraits::TableType TableType;

    BSTSetBase(unsigned int auiSize);

    bool AddElement(const LookupType& arElem) { return this->SetAtImpl(arElem, arElem); }
    bool RemoveElement(const LookupType& arElem) { return this->RemoveImpl(arElem); }
    unsigned int QSize() const { return this->uiSize - this->uiFree; }

    template <class TFunctor>
    void ForEach(TFunctor& arFunctor) const
    {
        SetForEachShimFunctor<TFunctor> kfunctorShim(arFunctor);
        this->ForEachImpl(kfunctorShim);
    }
};

template <class TTraits>
BSTSetBase<TTraits>::BSTSetBase(unsigned int auiSize) : TableType(auiSize)
{
}

// src: PDB 1.10.155 (class template BSTSet: the base, the constructor)
template <class TLookup, template <class> class THashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<TLookup, THashPolicy, BSTScatterTableHeapAllocator> >
{
public:
    BSTSet(unsigned int auiSize);
};

template <class TLookup, template <class> class THashPolicy>
BSTSet<TLookup, THashPolicy>::BSTSet(unsigned int auiSize) : BSTSetBase(auiSize)
{
}

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: the constructor, the destructor, operator[] with
// its parameter, AddUninitialized, the two Add overloads with their parameters, InitialReserve with its parameter and
// Clear with its parameter; the inline members with their bodies as the template defines them)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    T& operator[](unsigned int aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }
    const T& operator[](unsigned int aiIndex) const { return static_cast<const T*>(this->QBuffer())[aiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& aValue)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff)
            new (&(*this)[uiIndex]) T(aValue);
        return uiIndex;
    }

    void Swap(unsigned int aiLeftIndex, unsigned int aiRightIndex)
    {
        T& rLeft = (*this)[aiLeftIndex];
        T& rRight = (*this)[aiRightIndex];
        const T item = rLeft;
        rLeft = rRight;
        rRight = item;
    }

    bool InitialReserve(unsigned int auiCount)
    {
        BSTArrayAllocatorFunctor<TAllocator> allocator(this);
        return BSTArrayBase::InitialReserve(allocator, auiCount, sizeof(T));
    }

    void Clear(bool abFreeMemory)
    {
        T* pItem = static_cast<T*>(this->QBuffer());
        if (pItem)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiItem = 0; uiItem < uiCount; ++uiItem)
            {
                pItem->~T();
                ++pItem;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }
};

// src: PC_PDB_2019 0x14074b230 (the functor's call operator for unsigned short); src: PDB 1.10.155 (struct template ArrayQuickSortFunctor: the call operator with its parameters)
template <class T>
struct ArrayQuickSortFunctor
{
    int operator()(const T& arLeft, const T& arRight) const
    {
        if (arLeft > arRight)
            return 1;
        if (arLeft < arRight)
            return -1;
        return 0;
    }
};

// src: PC_PDB_2019 0x14074ac10 (the partition for unsigned short); src: PDB 1.10.155 (function template ArrayPartitionRecursive with its parameters)
template <class T, class TFunctor, class TAllocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, TAllocator>& arArray, const TFunctor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    unsigned int uiLow = aiLowIndex;
    unsigned int uiHigh = aiHighIndex;
    const T& rPivot = arArray[aiLowIndex];
    while (uiLow < uiHigh)
    {
        while (uiLow < uiHigh && arFunctor(arArray[uiHigh], rPivot) > 0)
            --uiHigh;
        while (uiLow < uiHigh && arFunctor(arArray[uiLow], rPivot) <= 0)
            ++uiLow;
        if (uiLow < uiHigh)
            arArray.Swap(uiLow, uiHigh);
    }
    arArray.Swap(aiLowIndex, uiHigh);
    return uiHigh;
}

// src: PC_PDB_2019 0x14074ace0 (the quicksort for unsigned short); src: PDB 1.10.155 (function template ArrayQuickSortRecursive with its parameters)
template <class T, class TFunctor, class TAllocator>
void ArrayQuickSortRecursive(BSTArray<T, TAllocator>& arArray, const TFunctor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    if (aiLowIndex < aiHighIndex)
    {
        const unsigned int uiPartitionIndex = ArrayPartitionRecursive(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (uiPartitionIndex != 0)
            ArrayQuickSortRecursive(arArray, arFunctor, aiLowIndex, uiPartitionIndex - 1);
        if (uiPartitionIndex < arArray.size - 1)
            ArrayQuickSortRecursive(arArray, arFunctor, uiPartitionIndex + 1, aiHighIndex);
    }
}

// src: PC_PDB_2019 0x14074afd0 (QuickSort for unsigned short in a scrap array: the parameters)
template <class T, class TFunctor, class TAllocator>
void QuickSort(BSTArray<T, TAllocator>& arArray, const TFunctor& arFunctor)
{
    if (arArray.size > 1)
        ArrayQuickSortRecursive(arArray, arFunctor, 0, arArray.size - 1);
}

// src: PDB 1.10.155 (function template ArrayQuickSort with its parameter)
template <class T, class TAllocator>
void ArrayQuickSort(BSTArray<T, TAllocator>& arArray)
{
    QuickSort(arArray, ArrayQuickSortFunctor<T>());
}

// src: PDB 1.10.155 (struct, the constructor with its parameter, the call operator with its parameter; the size, 0x20)
namespace
{
    struct OrphanVertexArray : BSTArray<unsigned short, BSScrapArrayAllocator>
    {
        OrphanVertexArray(const BSTSet<unsigned short, BSTScatterTableDefaultHashPolicy>& arSet)
        {
            InitialReserve(arSet.QSize());
            arSet.ForEach(*this);
        }

        BSContainer::ForEachResult operator()(unsigned short ausIndex)
        {
            Add(ausIndex);
            return BSContainer::Continue;
        }
    };
}

/// src: PDB 1.10.155 (member; the size, 0xc)
struct BSNavmeshVertex
{
    NiPoint3 Location;
};

// src: PDB 1.10.155 (members; the size, 0x18)
struct BSNavmeshTriangle
{
    unsigned short Vertices[3];
    unsigned short Triangles[3];
    float fHeight;
    unsigned int TriangleFlags;
    unsigned char ucTraversalFlags;
};

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slot 1, the two members used and DeleteVertex with its
// parameter, at their offsets; the members after them are left out)
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    BSNavmesh();

    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;

    void DeleteOrphanVertices();
    void DeleteVertex(unsigned short ausVertexIndex);

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
};

// src: PC_PDB_2019 0x1424b72a0
// Delete the remaining vertices in descending order so pending indices stay valid.
void BSNavmesh::DeleteOrphanVertices()
{
    BSTSet<unsigned short, BSTScatterTableDefaultHashPolicy> vertexSet(Vertices.size);
    for (unsigned short usVertexIndex = 0; usVertexIndex < Vertices.size; ++usVertexIndex)
        vertexSet.AddElement(usVertexIndex);

    for (unsigned int uiTriangleIndex = 0; uiTriangleIndex < Triangles.size; ++uiTriangleIndex)
    {
        for (unsigned int uiVertex = 0; uiVertex < 3; ++uiVertex)
        {
            // The index is read once into a local: the game keeps it in a register across the hash call and
            // compares that copy afterwards, where a reference to the triangle's field would be read again.
            const unsigned short usVertex = Triangles[uiTriangleIndex].Vertices[uiVertex];
            vertexSet.RemoveElement(usVertex);
        }
    }

    if (vertexSet.QSize() != 0)
    {
        OrphanVertexArray orphanVertexArray(vertexSet);
        ArrayQuickSort(orphanVertexArray);

        for (int iVertexIndex = static_cast<int>(orphanVertexArray.size) - 1; iVertexIndex >= 0; --iVertexIndex)
            DeleteVertex(orphanVertexArray[iVertexIndex]);
    }
}
}   // namespace f4m_1424b72a0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
