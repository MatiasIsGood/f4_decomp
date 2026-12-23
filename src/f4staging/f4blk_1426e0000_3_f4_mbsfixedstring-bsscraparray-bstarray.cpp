// src/f4staging/f4blk_1426e0000_3_f4_mbsfixedstring-bsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include <string.h>
#include <new>

// @f4 0x1426e3080
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1426e3080 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS

struct MemoryContextScope
{
    explicit MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

template <int TypeValue>
struct BSIntToType
{
};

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
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

inline bool operator==(const BSFixedString& a, const BSFixedString& b) { return a.pData == b.pData; }

namespace BSScript
{
    class BoundScript;
}

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arPtr) : pPtr(arPtr.pPtr) { if (arPtr.pPtr) arPtr.pPtr->IncRef(); }
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && p->DecRefInline() == 0)
            delete p;
    }

    __forceinline void DestroyInline()
    {
        T* p = pPtr;
        if (p && p->DecRefInline() == 0)
            delete p;
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arPtr);

    __forceinline const BSTSmartPointer& AssignInline(const BSTSmartPointer& arPtr)
    {
        T* pOldPtr = pPtr;
        if (arPtr.pPtr != pOldPtr)
        {
            T* apPtr = arPtr.pPtr;
            if (apPtr) apPtr->IncRef();
            pPtr = apPtr;
            if (pOldPtr && pOldPtr->DecRefInline() == 0)
                delete pOldPtr;
        }
        return *this;
    }

    T* operator->() const { return pPtr; }

    T* pPtr;
};

// BSTSmartPointer<BSScript::BoundScript>'s scalar deleting destructor (??_G).
void* FUN_141324470(void* apThis, unsigned int auiFlags);

namespace BSScript
{
    class BoundScript : public BSIntrusiveRefCounted
    {
    public:
        ~BoundScript() { ClearProperties(); }
        static void operator delete(void* apPtr) { MemoryManager::Instance().Deallocate(apPtr, false); }

        void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
        unsigned int DecRefInline() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

        void ClearProperties();
        static void MakeDiff(BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& arResult, const BoundScript& arSource);
        static void Copy(BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& arResult, const BoundScript& arSource);

        BSFixedString sClassName;   // +0x08
        unsigned int eDiffType : 3; // +0x10
        unsigned int uiOther : 29;
    };
}

template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    explicit BSTArray(uint32_t auiReserve)
    {
        BSTArrayAllocatorFunctor<TAllocator> kFunctor(this);
        InitialReserve(kFunctor, auiReserve, sizeof(T));
    }
    ~BSTArray()
    {
        T* pData = static_cast<T*>(this->QBuffer());
        if (pData)
        {
            uint32_t n = this->size;
            for (uint32_t i = 0; i < n; ++i)
                pData[i].~T();
            this->Deallocate();
            this->size = 0;
        }
    }

    uint32_t QSize() const { return size; }
    T& operator[](uint32_t i) { return static_cast<T*>(this->data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(this->data)[i]; }

    uint32_t Add(const T& arItem)
    {
        uint32_t uiIndex;
        {
            BSTArrayAllocatorFunctor<TAllocator> kFunctor(this);
            uiIndex = AddUninitialized(kFunctor, this->capacity, sizeof(T));
        }
        if (uiIndex != 0xFFFFFFFF)
            new (&static_cast<T*>(this->data)[uiIndex]) T(arItem);
        return uiIndex;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
    explicit BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};

template <class T>
class BSTSmallSharedArray
{
public:
    BSTSmallSharedArray() : uiSize(0) {}
    ~BSTSmallSharedArray()
    {
        if (uiSize == 1)
            reinterpret_cast<T*>(InternalStorage)->DestroyInline();
    }

    BSTSmallSharedArray& operator=(const BSTSmallSharedArray& arOther)
    {
        if (arOther.uiSize == 1)
        {
            if (uiSize == 1)
                *reinterpret_cast<T*>(InternalStorage) = *reinterpret_cast<const T*>(arOther.InternalStorage);
            else
                new (InternalStorage) T(*reinterpret_cast<const T*>(arOther.InternalStorage));
        }
        else
        {
            if (uiSize == 1)
                FUN_141324470(reinterpret_cast<T*>(InternalStorage), 0);
            pExternalStorage = arOther.pExternalStorage;
        }
        uiSize = arOther.uiSize;
        return *this;
    }

    template <class TInit>
    void Add(const TInit& arItemInitializer);
    template <class TAllocator>
    void CopyFrom(const BSTArray<T, TAllocator>& arArray);

    T& operator[](unsigned int aiIndex) { return QPtr()[aiIndex]; }
    const T& operator[](unsigned int aiIndex) const { return QPtr()[aiIndex]; }
    unsigned int QSize() const { return uiSize; }
    T* QPtr() { return uiSize > 1 ? pExternalStorage : reinterpret_cast<T*>(InternalStorage); }
    const T* QPtr() const { return uiSize > 1 ? pExternalStorage : reinterpret_cast<const T*>(InternalStorage); }

    unsigned int uiSize;
    union
    {
        T* pExternalStorage;
        unsigned char InternalStorage[sizeof(T)];
    };
};

template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    BSTScatterTableDefaultKVStorage(const TLookup& aKey, const TStored& aValue) : Key(aKey), Value(aValue) {}
    TLookup Key;
    TStored Value;
};

template <class TLookup, class TStored, template <class, class> class TKVStorage>
struct BSTScatterTableEntry : public TKVStorage<TLookup, TStored>
{
    BSTScatterTableEntry(const TLookup& aKey, const TStored& aValue, BSTScatterTableEntry* apNext)
        : TKVStorage<TLookup, TStored>(aKey, aValue), pNext(apNext)
    {
    }
    TStored& QValue() { return this->Value; }
    const TLookup& QKey() const { return this->Key; }
    const TStored& QValue() const { return this->Value; }

    BSTScatterTableEntry* pNext;
};

template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

template <class TLookup, class TStored, template <class, class> class TKVStorage, class THashPolicy, class TAllocator, unsigned int uiMinSize>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TKVStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const ValueType&) {}
    };

    unsigned int HashToIndex(unsigned int auiHash) const { return auiHash & (uiSize - 1); }

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = apTable + HashToIndex(aHashValue);
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class TFunctor>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue, TFunctor& arPreviousValueHandler)
    {
        if (!apTable)
            return false;

        unsigned int uiMask = uiSize - 1;
        EntryType* pBucket = apTable + (auiHashValue & uiMask);
        if (!pBucket->pNext)
        {
            new (pBucket) EntryType(aKey, aValue, pTerminator);
            --uiFree;
            return true;
        }

        EntryType* pCurr = pBucket;
        do
        {
            if (pCurr->QKey() == aKey)
            {
                arPreviousValueHandler(pCurr->QValue());
                pCurr->QValue() = aValue;
                return true;
            }
            pCurr = pCurr->pNext;
        } while (pCurr != pTerminator);

        unsigned int uiCurFree = uiFree;
        EntryType* pFree = 0;
        if (uiCurFree == 0)
            return false;

        do
        {
            uiLastFree = (uiLastFree - 1) & uiMask;
            EntryType* pCandidate = apTable + uiLastFree;
            if (!pCandidate->pNext)
                pFree = pCandidate;
        } while (!pFree);

        uiFree = uiCurFree - 1;

        EntryType* pHome = apTable + HashToIndex(this->Hash(pBucket->QKey()));
        if (pBucket == pHome)
        {
            new (pFree) EntryType(aKey, aValue, pBucket->pNext);
            pBucket->pNext = pFree;
        }
        else
        {
            EntryType* pPrev = pHome;
            while (pPrev->pNext != pBucket)
                pPrev = pPrev->pNext;

            memcpy_s(pFree, sizeof(EntryType), pBucket, sizeof(EntryType));
            pPrev->pNext = pFree;

            new (pBucket) EntryType(aKey, aValue, pTerminator);
        }
        return true;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef BSTScatterTableKernel<TTraits> KernelType;
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const EntryType* pEntry = KernelType::GetAt(pTable, this->Hash(aKey), aKey);
        bool bFound = (pEntry != 0);
        if (bFound) aValue = pEntry->QValue();
        return bFound;
    }

    template <class TFunctor>
    __forceinline bool SetAtImpl(const KeyType& aKey, const ValueType& aValue, TFunctor& arPreviousValue)
    {
        unsigned int uiHash = this->Hash(aKey);
        while (!KernelType::SetAt(pTable, uiHash, aKey, aValue, arPreviousValue))
            Rehash();
        return true;
    }

private:
    void Rehash();

public:
    EntryType* pTable;
};

template <class TLookup, class TStored, template <class, class> class TKVStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int uiMinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TKVStorage, THashPolicy<TLookup>,
                                                                         TAllocator<BSTScatterTableEntry<TLookup, TStored, TKVStorage> >, uiMinSize> >
{
};

template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy,
                                                       BSTScatterTableHeapAllocator, 8>
{
};

template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::TableType TableType;

    bool GetAt(const KeyType& aKey, ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
    __forceinline bool SetAt(const KeyType& aKey, const ValueType& aValue)
    {
        typename TableType::KernelType::NoOpPreviousValueFunctor functor;
        return this->SetAtImpl(aKey, aValue, functor);
    }
};

template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

namespace BSScript
{
    struct IObjectHandlePolicy
    {
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle) const = 0;
        virtual bool GetHandleType(unsigned __int64 auiHandle, unsigned int& auiType) const = 0;
        virtual bool IsHandleLoaded(unsigned __int64 auiHandle) const = 0;
        virtual bool IsHandleObjectAvailable(unsigned __int64 auiHandle) const = 0;
        virtual bool ShouldAttemptToCleanHandle(unsigned __int64 auiHandle) const = 0;
        virtual unsigned __int64 EmptyHandle() const = 0;
        virtual unsigned __int64 GetHandleForObject(unsigned int auiType, const void* apObject) const = 0;
        virtual bool HasParent(unsigned __int64 auiHandle) const = 0;
    };

    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        virtual void unk01();
        virtual void unk02();
        virtual void unk03();
        virtual void unk04();
        virtual void unk05();
        virtual void unk06();
        virtual void unk07();
        virtual void unk08();
        virtual void unk09();
        virtual void unk10();
        virtual void unk11();
        virtual void unk12();
        virtual void unk13();
        virtual void unk14();
        virtual void unk15();
        virtual void unk16();
        virtual void unk17();
        virtual void unk18();
        virtual void unk19();
        virtual void unk20();
        virtual void unk21();
        virtual void unk22();
        virtual void unk23();
        virtual void unk24();
        virtual void unk25();
        virtual void unk26();
        virtual void unk27();
        virtual void unk28();
        virtual void unk29();
        virtual void unk30();
        virtual void unk31();
        virtual void unk32();
        virtual void unk33();
        virtual void unk34();
        virtual void unk35();
        virtual void unk36();
        virtual void unk37();
        virtual void unk38();
        virtual void unk39();
        virtual void unk40();
        virtual void unk41();
        virtual void unk42();
        virtual void unk43();
        virtual void unk44();
        virtual void unk45();
        virtual void unk46();
        virtual void unk47();
        virtual void unk48();
        virtual void unk49();
        virtual void unk50();
        virtual IObjectHandlePolicy& GetObjectHandlePolicy();
    };

    struct IVMObjectBindInterface;

    class ObjectBindPolicy
    {
    public:
        virtual ~ObjectBindPolicy();
        virtual void unk01();
        virtual void unk02();
        virtual void AddBoundInfoImpl(unsigned __int64 auiCObjHandle);

        void AddBoundInfo(unsigned __int64 auiCObjHandle, const BSScrapArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> >& akBoundScripts);

        IVirtualMachine* pVM;                          // +0x08
        IVMObjectBindInterface* pBindInterface;        // +0x10
        BSSpinLock kAttachedScriptsLock;               // +0x18
        BSTHashMap<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> >, BSTDefaultScatterTable> kAttachedScripts;   // +0x20
    };
}

// src: PC_PDB_2019 0x1426e3080
void BSScript::ObjectBindPolicy::AddBoundInfo(unsigned __int64 auiCObjHandle, const BSScrapArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> >& akBoundScripts)
{
    if (auiCObjHandle != pVM->GetObjectHandlePolicy().EmptyHandle())
    {
        MemoryContextScope scope(0x16);
        BSScrapArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> > kaddedScripts(akBoundScripts.QSize());
        BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> pitem;
        bool bHasParent = pVM->GetObjectHandlePolicy().HasParent(auiCObjHandle);
        for (unsigned int i = 0; i < akBoundScripts.QSize(); ++i)
        {
            if (bHasParent)
            {
                BoundScript::MakeDiff(pitem, *akBoundScripts[i].pPtr);
                if (pitem->eDiffType != 2)
                    kaddedScripts.Add(pitem);
            }
            else if (akBoundScripts[i]->eDiffType != 3)
            {
                BoundScript::Copy(pitem, *akBoundScripts[i].pPtr);
                pitem->eDiffType = 0;
                kaddedScripts.Add(pitem);
            }
        }

        if (kaddedScripts.QSize() > 0)
        {
            BSAutoLock<BSSpinLock> lock(kAttachedScriptsLock);
            BSTSmallSharedArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> > attachedScripts;
            if (kAttachedScripts.GetAt(auiCObjHandle, attachedScripts))
            {
                for (unsigned int i = 0; i < kaddedScripts.QSize(); ++i)
                {
                    bool bFound = false;
                    for (unsigned int j = 0; !bFound && j < attachedScripts.QSize(); ++j)
                    {
                        bFound = attachedScripts[j]->sClassName == kaddedScripts[i]->sClassName;
                        if (bFound)
                            attachedScripts[j].AssignInline(kaddedScripts[i]);
                    }
                    if (!bFound)
                        attachedScripts.Add(kaddedScripts[i]);
                }
            }
            else
            {
                if (lock.pLock) attachedScripts.CopyFrom(kaddedScripts); else attachedScripts.CopyFrom(kaddedScripts);
            }
            kAttachedScripts.SetAt(auiCObjHandle, attachedScripts);
        }
        AddBoundInfoImpl(auiCObjHandle);
    }
}
}   // namespace f4m_1426e3080
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
