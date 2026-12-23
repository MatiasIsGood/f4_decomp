// src/f4staging/f4blk_140d10000_5_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140d15db0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_140d15db0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140d15db0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method and layout names of the stand-in types; untouched ranges are gaps named by their offset)

class EffectSetting;

struct EffectItemData
{
    unsigned char unknown000[0x10];
};

class TESCondition
{
public:
    unsigned char unknown000[0x8];
};

class EffectItem
{
public:
    bool Compare(const EffectItem* apCompare) const;

    EffectItemData data;
    EffectSetting* pEffectSetting;
    float fRawCost;
    TESCondition Conditions;
};

class TESForm
{
public:
    bool IsCreated() const;

    unsigned char unknown000[0x10];
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    unsigned char unknown01b[0x5];
};

template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T GetAt(unsigned int auiIndex) const { return auiIndex < size ? static_cast<const T*>(this->QBuffer())[auiIndex] : T(); }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

class MagicItem : public TESForm
{
public:
    unsigned char unknown020[0x78];
    BSTArray<EffectItem*, BSTArrayHeapAllocator> listOfEffects;
    unsigned char unknown0b0[0x20];
};

class AlchemyItem : public MagicItem
{
public:
    unsigned char unknown0d0[0x110];
};

class BGSCreatedObjectManager;

extern BGSCreatedObjectManager* DAT_1458d0788;  // the created-object manager instance pointer (src: PDB 1.10.155, pinstanceS of the singleton's QInstancePtr)

// src: PDB 1.10.155 (class BGSCreatedObjectManager: the nested data, the smart-pointer policy and the reference members)
class BGSCreatedObjectManager
{
public:
    struct CreatedMagicItemData
    {
        CreatedMagicItemData(MagicItem* apCreatedItem, unsigned int auiCount) : pCreatedItem(apCreatedItem), uiCount(auiCount) {}
        CreatedMagicItemData() : pCreatedItem(0), uiCount(0) {}

        MagicItem* pCreatedItem;
        unsigned int uiCount;
    };

    struct BSTCreatedObjectSmartPointerPolicy
    {
        static AlchemyItem* Acquire(AlchemyItem* apPtr)
        {
            if (apPtr && apPtr->IsCreated() && apPtr->cFormType == 0x30)
                DAT_1458d0788->IncrementRef(apPtr);
            return apPtr;
        }

        static void Release(AlchemyItem* apPtr)
        {
            if (apPtr && apPtr->IsCreated() && apPtr->cFormType == 0x30)
                DAT_1458d0788->DecrementRef(apPtr);
        }
    };

    void IncrementRef(AlchemyItem* apItem);
    void DecrementRef(AlchemyItem* apItem);

    unsigned char unknown000[0xd0];
};

// src: PDB 1.10.155 (class template BSTSmartPointer: the pointer, acquisition and release on assignment)
template <class T, class TPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(TPolicy::Acquire(apPtr)) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(TPolicy::Acquire(arOther.pPtr)) {}
    ~BSTSmartPointer() { TPolicy::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            TPolicy::Acquire(apPtr);
            pPtr = apPtr;
            TPolicy::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (this != &arOther)
        {
            T* pOldPtr = pPtr;
            pPtr = TPolicy::Acquire(arOther.pPtr);
            TPolicy::Release(pOldPtr);
        }
        return *this;
    }

    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    bool operator!() const { return !pPtr; }
    bool operator==(T* apPtr) const { return pPtr == apPtr; }
    bool operator!=(T* apPtr) const { return pPtr != apPtr; }
    void SetPtr(T* apPtr) { pPtr = apPtr; }

    T* pPtr;
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b107a0
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int auiInitialValue);
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the key and value and their accessors)
template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    const TLookup& QKey() const { return Key; }
    const TStored& QValue() const { return Value; }

private:
    TLookup Key;
    TStored Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage base and pNext)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSIntToType)
template <int TypeValue>
struct BSIntToType
{
};

// src: PDB 1.10.155 (namespace BSCRC32: the sized CRC helper)
namespace BSCRC32
{
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<4>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned int*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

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

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members and the nested functors; SetAt declared only, where the game's copy is)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct NoOpPreviousValueFunctor
    {
    };

    template <class TPrevFunc>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue, TPrevFunc& arPreviousValueHandler);

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the nested iterators, the table; Rehash declared only, where the game's copy is)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct ConstIterator
    {
        ConstIterator(EntryType* apTable, unsigned int auiSize) : pCurr(0), pEnd(0)
        {
            if (apTable)
            {
                pCurr = apTable;
                pEnd = apTable + auiSize;
                while (IsEmptySlot()) ++pCurr;
            }
        }
        ConstIterator(EntryType* apCurr, const EntryType* apEnd) : pCurr(apCurr), pEnd(apEnd) {}
        ~ConstIterator() {}
        bool IsEmptySlot() const { return pCurr < pEnd && pCurr->pNext == 0; }
        const EntryType* operator->() const { return pCurr; }
        bool operator!=(const ConstIterator& arOther) const { return pCurr != arOther.pCurr; }
        ConstIterator& operator++()
        {
            do { ++pCurr; } while (IsEmptySlot());
            return *this;
        }

        EntryType* pCurr;
        const EntryType* pEnd;
    };

    struct Iterator : public ConstIterator
    {
        Iterator(EntryType* apTable, unsigned int auiSize) : ConstIterator(apTable, auiSize) {}
        Iterator(EntryType* apCurr, const EntryType* apEnd) : ConstIterator(apCurr, apEnd) {}
        EntryType* operator->() const { return this->pCurr; }
        const Iterator& operator++()
        {
            ConstIterator::operator++();
            return *this;
        }
    };

    void GetValueImpl(const ConstIterator& arIter, ValueType& aValue) const
    {
        if (arIter.pCurr)
            aValue = arIter.pCurr->QValue();
    }

    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue)
    {
        unsigned int auiHashValue = this->Hash(aKey);
        typename BSTScatterTableKernel<TTraits>::NoOpPreviousValueFunctor aPreviousValueHandler;
        while (!this->SetAt(pTable, auiHashValue, aKey, aValue, aPreviousValueHandler))
        {
            Rehash();
        }
        return true;
    }

protected:
    ConstIterator BeginImpl() const { return ConstIterator(pTable, this->uiSize); }
    ConstIterator EndImpl() const { return ConstIterator(pTable ? pTable + this->uiSize : 0, pTable ? pTable + this->uiSize : 0); }
    Iterator BeginImpl() { return Iterator(pTable, this->uiSize); }
    Iterator EndImpl() { return Iterator(pTable ? pTable + this->uiSize : 0, pTable ? pTable + this->uiSize : 0); }

private:
    void Rehash();

protected:
    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases, SetAt and the iterators)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::TableType::Iterator Iterator;
    typedef typename TTraits::TableType::ConstIterator ConstIterator;

    bool SetAt(const typename TTraits::KeyType& aKey, const typename TTraits::ValueType& aValue) { return this->SetAtImpl(aKey, aValue); }
    void GetValue(const ConstIterator& arIter, typename TTraits::ValueType& aValue) const { this->GetValueImpl(arIter, aValue); }
    ConstIterator Begin() const { return this->BeginImpl(); }
    ConstIterator End() const { return this->EndImpl(); }
    ConstIterator begin() const { return this->BeginImpl(); }
    ConstIterator end() const { return this->EndImpl(); }
    Iterator Begin() { return this->BeginImpl(); }
    Iterator End() { return this->EndImpl(); }
    Iterator begin() { return this->BeginImpl(); }
    Iterator end() { return this->EndImpl(); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

namespace MagicItemCreationHelpers
{
    // src: PC_PDB_2019 0x140d15db0
    void AddCreatedItem(BSTSmartPointer<AlchemyItem, BGSCreatedObjectManager::BSTCreatedObjectSmartPointerPolicy>& aspCreatedItem,
                        BSTHashMap<unsigned int, BGSCreatedObjectManager::CreatedMagicItemData, BSTDefaultScatterTable>& arTargetMap,
                        const BSTArray<EffectItem, BSTArrayHeapAllocator>& arEffectDataA,
                        AlchemyItem* (*CreationFunc)(const BSTArray<EffectItem, BSTArrayHeapAllocator>&, bool),
                        bool abCreatonFuncBoolParam)
    {
        const BSTArray<EffectItem, BSTArrayHeapAllocator>& kEffects = arEffectDataA;  // Q14: the effect array bound as a local reference, kept for the bytes (589 B with it, 591 B without; the PDB lists no such local)
        AlchemyItem* pFoundItem = 0;
        BGSCreatedObjectManager::CreatedMagicItemData entryData;
        for (BSTHashMap<unsigned int, BGSCreatedObjectManager::CreatedMagicItemData, BSTDefaultScatterTable>::Iterator iter = arTargetMap.begin();
             iter != arTargetMap.end() && !pFoundItem;
             ++iter)
        {
            arTargetMap.GetValue(iter, entryData);
            MagicItem* pItem = entryData.pCreatedItem;
            if (pItem && kEffects.size == pItem->listOfEffects.size)
            {
                bool bMatches = true;
                for (unsigned int uiIndex = 0; uiIndex < kEffects.size && bMatches; ++uiIndex)
                    bMatches = !kEffects[uiIndex].Compare(pItem->listOfEffects.GetAt(uiIndex));
                if (bMatches)
                    pFoundItem = static_cast<AlchemyItem*>(pItem);
            }
        }

        if (!pFoundItem)
        {
            pFoundItem = CreationFunc(kEffects, abCreatonFuncBoolParam);
            unsigned int uiFormID = pFoundItem->iFormID;  // Q14: the created item's form id, kept for the bytes (589 B with it, 583 B without; the PDB lists no such local)
            BGSCreatedObjectManager::CreatedMagicItemData createdData(static_cast<MagicItem*>(pFoundItem), 0);
            arTargetMap.SetAt(uiFormID, createdData);
        }

        aspCreatedItem = pFoundItem;
    }
}
}   // namespace f4m_140d15db0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
