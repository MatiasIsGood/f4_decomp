// src/f4staging/f4blk_142730000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include <string.h>

// @f4 0x142732100
namespace f4m_142732100 {
// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}


// src: PC_PDB_2019 0x142732100 (function name, parameters and the locals)
// src: PDB 1.10.155 (class, struct, member, method, enumeration and template argument names; layouts of the stand-in
// types; untouched ranges are gaps named by their offset)


// src: PDB 1.10.155 (enumeration MEM_CONTEXT: the enumerators)
enum MEM_CONTEXT
{
    MC_VM_SYSTEM = 0x12,
    MC_VM_OBJECT = 0x14,
    MC_VM_TYPES = 0x15
};

// src: PDB 1.10.155 (class AutoMemContext: its member and its guard operations)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = (MEM_CONTEXT)DAT_146a8c9c0;
        DAT_146a8c9c0 = (unsigned int)memContext;
    }

    void Leave() { DAT_146a8c9c0 = (unsigned int)iOldMemContext; }

    ~AutoMemContext() { Leave(); }

    MEM_CONTEXT iOldMemContext;
};

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 0x141b41d40, 0x141b41e60, 0x141b41ed0; src: PDB 1.10.155 (its member)
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& arString);
    const char* QString() const;
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor and the assignments)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) { RefCountPolicy<T>::Acquire(arOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr);
    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        if (pPtr != aRhs.pPtr)
        {
            RefCountPolicy<T>::Release(pPtr);
            pPtr = RefCountPolicy<T>::Acquire(aRhs.pPtr);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* GetPtr() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
    bool operator==(const BSTSmartPointer& aRhs) const { return pPtr == aRhs.pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 0x141b107a0, 0x141b10830
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash and its size)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& arKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, arKey, 0);
        return uiCRC;
    }
};

template <>
inline unsigned int BSTScatterTableDefaultHashPolicy<unsigned int>::Hash(const unsigned int& auiKey) const
{
    unsigned int uiCRC;
    BSCRC32::GenerateCRC(uiCRC, auiKey, 0);
    return uiCRC;
}

template <>
inline unsigned int BSTScatterTableDefaultHashPolicy<BSFixedString>::Hash(const BSFixedString& arKey) const
{
    unsigned int uiCRC;
    BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
    return uiCRC;
}

// src: PDB 1.10.155 (struct templates: the entry and its storage, the heap allocator, the traits)
template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    TLookup Key;
    TStored Value;
};

template <class TLookup, class TStored, template <class, class> class TKVStorage>
struct BSTScatterTableEntry : public TKVStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TKVStorage<TLookup, TStored>::Key; }
    const TStored& QValue() const { return TKVStorage<TLookup, TStored>::Value; }

    BSTScatterTableEntry* pNext;
};

template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

template <class TLookup, class TStored, template <class, class> class TKVStorage, class THashPolicy, class TAllocator,
          unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef BSTScatterTableEntry<TLookup, TStored, TKVStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members, HashToIndex and GetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType EntryType;
    typedef typename TTraits::LookupType LookupType;
    typedef typename TTraits::StoredType StoredType;

    struct NoOpPreviousValueFunctor
    {
    };

    template <class TFunctor>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const LookupType& aKey, const StoredType& aValue,
               TFunctor& arPreviousValueHandler)
    {
        if (!apTable)
            return false;

        EntryType* pBucket = apTable + HashToIndex(auiHashValue);
        if (pBucket->pNext)
        {
            EntryType* pCur = pBucket;
            do
            {
                if (pCur->QKey() == aKey)
                {
                    pCur->Value = aValue;
                    return true;
                }
                pCur = pCur->pNext;
            } while (pCur && pCur != pTerminator);

            if (uiFree == 0)
                return false;

            unsigned int uiIdx = uiLastFree;
            while (apTable[uiIdx].pNext)
            {
                if (uiIdx == 0)
                    uiIdx = uiSize;
                --uiIdx;
            }
            uiLastFree = uiIdx;
            EntryType* pFree = apTable + uiIdx;

            unsigned int uiBucketHash = Hash(pBucket->QKey());
            EntryType* pOwner = apTable + HashToIndex(uiBucketHash);
            if (pOwner == pBucket)
            {
                new (&pFree->Key) LookupType(aKey);
                new (&pFree->Value) StoredType(aValue);
                pFree->pNext = pBucket->pNext;
                pBucket->pNext = pFree;
            }
            else
            {
                while (pOwner->pNext != pBucket)
                    pOwner = pOwner->pNext;
                new (&pFree->Key) LookupType(pBucket->Key);
                new (&pFree->Value) StoredType(pBucket->Value);
                pFree->pNext = pBucket->pNext;
                pOwner->pNext = pFree;
                pBucket->Key = aKey;
                pBucket->Value = aValue;
                pBucket->pNext = pTerminator;
            }
        }
        else
        {
            new (&pBucket->Key) LookupType(aKey);
            new (&pBucket->Value) StoredType(aValue);
            pBucket->pNext = pTerminator;
        }
        --uiFree;
        (void)arPreviousValueHandler;
        return true;
    }

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }

    template <class TValue>
    bool GetAt(const EntryType* apTable, unsigned int auiHashValue, const LookupType& aKey, TValue& aValue) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = apTable + HashToIndex(auiHashValue);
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
        bool bFound = (pFound != 0);
        if (bFound) aValue = pFound->QValue();
        return bFound;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table, Rehash and the GetAt / SetAt wrappers)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
    void Rehash();

public:
    typedef BSTScatterTableKernel<TTraits> KernelType;
    typedef typename TTraits::LookupType LookupType;
    typedef typename TTraits::StoredType StoredType;
    typedef typename TTraits::EntryType EntryType;

    bool GetAtImpl(const LookupType& arKey, StoredType& arOut) const
    {
        return KernelType::GetAt(pTable, Hash(arKey), arKey, arOut);
    }

    __forceinline bool SetAtImpl(const LookupType& arKey, const StoredType& arValue)
    {
        unsigned int uiHash = Hash(arKey);
        typename KernelType::NoOpPreviousValueFunctor functor;
        while (!KernelType::SetAt(pTable, uiHash, arKey, arValue, functor))
            Rehash();
        return true;
    }

    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable over its traits)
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

// src: PDB 1.10.155 (class template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases, GetAt and SetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::TableType TableType;

    bool GetAt(const KeyType& arKey, ValueType& arOut) const
    {
        return GetAtImpl(arKey, arOut);
    }

    __forceinline bool SetAt(const KeyType& arKey, const ValueType& arValue)
    {
        return SetAtImpl(arKey, arValue);
    }
};

// src: PDB 1.10.155 (class template BSTHashMap over its base)
template <class TLookup, class TStored, class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable> >
{
};

class BSStorage;

namespace BSScript
{
    class ILoader;

    // src: PDB 1.10.155 (base, virtual slots 0 to 7)
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        virtual void SetLoader(ILoader*) = 0;
        virtual void SetLinkedCallback(void*) = 0;
        virtual void Update(float) = 0;
        virtual void UpdateTasklets(float) = 0;
        virtual void SetOverstressed(bool) = 0;
        virtual bool IsCompletelyFrozen() const = 0;
        virtual bool RegisterObjectType(unsigned int auiTypeID, const char* asObjectTypeName) = 0;
    };

    // src: PDB 1.10.155 (struct, the virtual destructor)
    struct IVMObjectBindInterface
    {
        virtual ~IVMObjectBindInterface();
    };

    // src: PDB 1.10.155 (class, the virtual destructor)
    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface();
    };

    // src: PDB 1.10.155 (class, the virtual destructor)
    class IVMDebugInterface
    {
    public:
        virtual ~IVMDebugInterface();
    };

    namespace Internal
    {
        // src: PDB 1.10.155 (bases, members at their offsets; the size, 0xc080)
        class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface, public IVMSaveLoadInterface,
                               public IVMDebugInterface
        {
        public:
            virtual bool RegisterObjectType(unsigned int auiTypeID, const char* asObjectTypeName);

        private:
            uint8_t unknown028[0xc0 - 0x28];

        public:
            BSSpinLock kTypeInfoLock;
        private:
            uint8_t unknown0c8[0x1c8 - 0xc8];
        public:
            BSTHashMap<unsigned int, BSFixedString, BSTDefaultScatterTable<unsigned int, BSFixedString> > kTypeIDToObjectType;
            BSTHashMap<BSFixedString, unsigned int, BSTDefaultScatterTable<BSFixedString, unsigned int> > kObjectTypeToTypeID;
        };
    }
}

// src: PC_PDB_2019 0x142732100
bool BSScript::Internal::VirtualMachine::RegisterObjectType(unsigned int auiTypeID, const char* asObjectTypeName)
{
    bool bAlreadyRegistered = false;
    AutoMemContext memContext(MC_VM_SYSTEM, true, "", 0);
    BSFixedString stypeName(asObjectTypeName);
    BSAutoLock<BSSpinLock> lock(kTypeInfoLock);
    unsigned int uiExistingID;
    if (kObjectTypeToTypeID.GetAt(stypeName, uiExistingID))
    {
        bAlreadyRegistered = true;
    }
    else if (kTypeIDToObjectType.GetAt(auiTypeID, stypeName))
    {
        bAlreadyRegistered = true;
    }
    else
    {
        BSFixedString ciobjType(asObjectTypeName);
        kObjectTypeToTypeID.SetAt(ciobjType, auiTypeID);
        kTypeIDToObjectType.SetAt(auiTypeID, ciobjType);
    }
    return !bAlreadyRegistered;
}
}   // namespace f4m_142732100

// @f4 0x1427324d0
namespace f4m_1427324d0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct MemoryContextScope_1427324d0 {
    explicit MemoryContextScope_1427324d0(uint32_t a_context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
    ~MemoryContextScope_1427324d0() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class BSFixedString;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer { public: T* ptr; };

namespace BSScript {
class ObjectTypeInfo;
namespace Internal {
class VirtualMachine {
public:
    virtual bool GetScriptObjectType(const BSFixedString& asName, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& arObjType);

private:
    bool GetObjectTypeImpl(const BSFixedString& a_name, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& a_type);

public:
    uint8_t unk08[0xb8];
    BSSpinLock typeInfoLock;   // +0xc0
};
}
}

// src: PC_PDB_2019 0x1427324d0
// Looks the script type up under the type lock, with the memory context set to 0x12.
bool BSScript::Internal::VirtualMachine::GetScriptObjectType(const BSFixedString& asName, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& arObjType)
{
    MemoryContextScope_1427324d0 context(0x12);
    BSAutoLock<BSSpinLock> guard(typeInfoLock);
    return GetObjectTypeImpl(asName, arObjType);
}
}   // namespace f4m_1427324d0

// @f4 0x142732580
namespace f4m_142732580 {
// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

namespace BSStringPool { class Entry; }

// src: PC_PDB_2019 0x141b41ca0, 0x141b41d70, 0x141b41e60, 0x141b41ed0; src: PDB 1.10.155 (its member)
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arString);
    BSStringPool::Entry* pData;
};

bool operator==(const BSFixedString& aLhs, const BSFixedString& aRhs) { return aLhs.pData == aRhs.pData; }

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }
    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor and the assignments)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apObject) : pPtr(apObject) { RefCountPolicy<T>::Acquire(apObject); }
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { RefCountPolicy<T>::Acquire(aRhs.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }
    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }
    const BSTSmartPointer& operator=(T* apRhs)
    {
        if (apRhs != pPtr)
        {
            T* pOldPtr = pPtr;
            RefCountPolicy<T>::Acquire(apRhs);
            pPtr = apRhs;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        if (aRhs.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(aRhs.pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }
    T* pPtr;
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830, 0x141b107a0
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash and its size)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const;
};

// src: PDB 1.10.155 (the specialization for BSFixedString: Hash)
template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int Hash(const BSFixedString& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aKey), 0);
        return uiCRC;
    }
};

// src: PDB 1.10.155 (the specialization for unsigned int: Hash)
template <>
struct BSTScatterTableDefaultHashPolicy<unsigned int>
{
    unsigned int Hash(const unsigned int& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, aKey, 0);
        return uiCRC;
    }
};

// src: PDB 1.10.155 (struct templates: the entry and its storage, the heap allocator, the traits)
template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    TLookup Key;
    TStored Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the key, the value and the link)
template <class TLookup, class TStored, class TKVStorage>
struct BSTScatterTableEntry
{
    TLookup Key;
    TStored Value;
    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, class TKVStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef BSTScatterTableEntry<TLookup, TStored, TKVStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members, HashToIndex and GetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType EntryType;
    typedef typename TTraits::LookupType LookupType;

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }

    const EntryType* HashToEntry(const EntryType* apTable, unsigned int auiHashValue) const
    {
        return apTable + HashToIndex(auiHashValue);
    }

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const LookupType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = HashToEntry(apTable, aHashValue);
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key == aKey)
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

    template <class TStoredType>
    bool GetAt(const EntryType* apTable, unsigned int auiHashValue, const LookupType& aKey, TStoredType& aValue) const
    {
        const EntryType* pEntry = GetAt(apTable, auiHashValue, aKey);
        bool bFound = (pEntry != 0);
        if (bFound)
            aValue = pEntry->Value;
        return bFound;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases and the table)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef BSTScatterTableKernel<TTraits> KernelType;
    typedef typename TTraits::LookupType LookupType;
    typedef typename TTraits::StoredType StoredType;
    typedef typename TTraits::EntryType EntryType;

    bool GetAt(const LookupType& aKey, StoredType& aValue) const
    {
        return GetAtImpl(aKey, aValue);
    }

protected:
    bool GetAtImpl(const LookupType& aKey, StoredType& aValue) const
    {
        unsigned int auiHash = this->Hash(aKey);
        return KernelType::GetAt(pTable, auiHash, aKey, aValue);
    }

public:

    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable over its traits)
template <class TLookup, class TStored, template <class, class> class TKVStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int uiMinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TKVStorage<TLookup, TStored>, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TKVStorage<TLookup, TStored> > >, uiMinSize> >
{
public:
    typedef typename BSTScatterTableTraits<TLookup, TStored, TKVStorage<TLookup, TStored>, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TKVStorage<TLookup, TStored> > >, uiMinSize>::EntryType EntryType;
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: the base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8> {};

// src: PDB 1.10.155 (class template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases, GetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::TableType TableType;

    bool GetAt(const KeyType& arKey, ValueType& arOut) const
    {
        return TTraits::TableType::GetAt(arKey, arOut);
    }
};

// src: PDB 1.10.155 (class template BSTHashMap over its base)
template <class TLookup, class TStored, class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable> >
{
};

namespace BSScript
{
    class IComplexType;
    class ObjectTypeInfo;
    class StructTypeInfo;

    namespace Internal
    {
        class VirtualMachine;
    }

    // src: PDB 1.10.155 (class tree: IComplexType from BSIntrusiveRefCounted; GetRawType)
    class IComplexType : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IComplexType();
    };

    // src: PDB 1.10.155 (class; the size, 0x58; members and QLinked/QValid used)
    class ObjectTypeInfo : public IComplexType
    {
    public:
        bool QLinked() const { return eLinkedValid == 3; }
        bool QValid() const { return eLinkedValid == 2 || eLinkedValid == 3; }

        BSFixedString sName;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pParentTypeInfo;
        BSFixedString sDocString;
        uint8_t unknown028[0x18];
        unsigned int eLinkedValid : 2;
        unsigned int bConst : 1;
        unsigned int uiUserFlagCount : 5;
        unsigned int uiVariableCount : 10;
        unsigned int uiVariableUserFlagCount : 6;
        unsigned int uiInitialValueCount : 10;
        unsigned int uiPropertyCount : 10;
        unsigned int uiStaticFunctionCount : 9;
        unsigned int uiEmptyStateMemberFunctionCount : 11;
        unsigned int uiNamedStateCount : 7;
        unsigned int uiInitialState : 7;
        void* pData;
    };

    // src: PDB 1.10.155 (class; the base)
    class StructTypeInfo : public IComplexType
    {
    };
}

namespace BSScript
{
    // src: PDB 1.10.155 (struct; only the type of the virtual machine's reference member, never called here)
    struct IObjectHandlePolicy;

    namespace Internal
    {
        // src: PC_PDB_2019 0x142732580 (function name, parameters and the local)
        // src: PDB 1.10.155 (bases, members at their offsets, the virtual functions this function calls in the PDB's order)
        class VirtualMachine
        {
        public:
            virtual ~VirtualMachine();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual bool GetScriptObjectTypeNoLoad(unsigned int auiTypeID, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& arObjType) const;

            uint8_t unknown008_[0x88];
            BSScript::IObjectHandlePolicy& rkHandlePolicy;
            uint8_t unknown098_[0x28];
            mutable BSSpinLock kTypeInfoLock;
            uint8_t unknown0c8_[0xa0];
            BSTHashMap<BSFixedString, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<BSFixedString, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> > > kObjectTypeMap;
            BSTHashMap<BSFixedString, BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<BSFixedString, BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount> > > kStructTypeMap;
            BSTHashMap<unsigned int, BSFixedString, BSTDefaultScatterTable<unsigned int, BSFixedString> > kTypeIDToObjectType;
            BSTHashMap<BSFixedString, unsigned int, BSTDefaultScatterTable<BSFixedString, unsigned int> > kObjectTypeToTypeID;
        };

        // src: PC_PDB_2019 0x142732580
        bool VirtualMachine::GetScriptObjectTypeNoLoad(unsigned int auiTypeID, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& arObjType) const
        {
            arObjType = 0;
            BSAutoLock<BSSpinLock> lock(kTypeInfoLock);
            BSFixedString stypeName;
            if (kTypeIDToObjectType.GetAt(auiTypeID, stypeName))
            {
                if (!kObjectTypeMap.GetAt(stypeName, arObjType) || !arObjType.GetPtr() || !arObjType->QValid() || !arObjType->QLinked())
                    arObjType = 0;
            }
            return arObjType.GetPtr() != 0;
        }
    }
}
}   // namespace f4m_142732580

// @f4 0x142732790
namespace f4m_142732790 {
// BSScript::Internal::VirtualMachine::GetScriptObjectTypeNoLoad (0x142732790): the script object type of a name, but
// only when it is already loaded and linked.

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // the thread's memory context id

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    unsigned int uiPrevious;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.pData, 0);
        return uiHash;
    }
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

public:
    template <class V>
    __forceinline bool GetValueData(const key_type& kKey, unsigned __int64 aulData, V& rValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        return GetValueImpl(kKey, uiHash, rValue);
    }

protected:

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}


template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    // Copies out the key's value; false when the key is not there.
    template <class V>
    bool GetAt(const entry_type* apEntries, unsigned int auiHash, const key_type& akKey, V& arValue) const;

    template <class V>
    __forceinline bool GetAt(const key_type& akKey, V& arValue) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        return GetAt(this->pEntries, uiHash, akKey, arValue);
    }

    // Hands the removed value to the caller.
    struct AlwaysMatchExtractValueFunctor
    {
        explicit AlwaysMatchExtractValueFunctor(value_type* apValue) : pValue(apValue) {}

        value_type* pValue;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, F& arFunctor);

    __forceinline void RemoveAtData(const key_type& akKey, unsigned __int64 aulData, value_type& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void RemoveAtHash(const key_type& akKey, unsigned int auiHash, value_type& arValue)
    {
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, auiHash, akKey, kFunctor);
    }

    __forceinline value_type RemoveAndGet(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        value_type kValue;
        AlwaysMatchExtractValueFunctor kFunctor(&kValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
        return kValue;
    }

    __forceinline void RemoveAt(const key_type& akKey, value_type& arValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    // Lets go of the object, deleting it with its last reference.
    void Reset()
    {
        T* pOld = pPtr;
        if (pOld)
        {
            pPtr = 0;
            if (!_InterlockedDecrement(&pOld->uiRefCount))
                delete pOld;
        }
    }

    T* pPtr;
};

namespace BSScript
{
    class ObjectTypeInfo
    {
    public:
        enum LinkValidState
        {
            kNotLinked = 0,
            kCurrentlyLinking = 1,
            kLinkedInvalid = 2,
            kLinkedValid = 3
        };

        virtual ~ObjectTypeInfo();

        LinkValidState GetLinkValidState() const { return (LinkValidState)uiLinkValidState; }
        bool IsLinked() const { return GetLinkValidState() == kLinkedInvalid || GetLinkValidState() == kLinkedValid; }

        volatile long uiRefCount;           // 08
        char cPad0c[0x34];
        unsigned int uiLinkValidState : 2;  // 40
    };

    namespace Internal
    {
        class VirtualMachine
        {
        public:
            virtual bool GetScriptObjectTypeNoLoad(const BSFixedString& asObjectTypeName, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& arObjType) const;

            char cPad008[0xb8];
            mutable BSSpinLock kTypeInfoLock;                                                           // c0
            char cPad0c8[0xa0];
            BSTHashMap<BSFixedString, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> > kObjectTypeMap;   // 168
        };
    }
}

// src: PC_PDB_2019 0x142732790
bool BSScript::Internal::VirtualMachine::GetScriptObjectTypeNoLoad(const BSFixedString& asObjectTypeName, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& arObjType) const
{
    MemoryContextScope kContext(0x12);
    BSAutoLock<BSSpinLock> kLock(kTypeInfoLock);
    if (!kObjectTypeMap.GetAt(asObjectTypeName, arObjType) || !arObjType.pPtr || !arObjType.pPtr->IsLinked() || arObjType.pPtr->GetLinkValidState() != ObjectTypeInfo::kLinkedValid)
        arObjType.Reset();
    return arObjType.pPtr != 0;
}
}   // namespace f4m_142732790

// @f4 0x142732cf0
namespace f4m_142732cf0 {
// src: PC_PDB_2019 (BSFixedString: the pooled string entry)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    void* pData;
};

namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

extern __declspec(thread) uint32_t DAT_146a8c9c0;   // the thread's memory context

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        T* pOld = pPtr;
        if (pOld != arRhs.pPtr)
        {
            pPtr = arRhs.pPtr;
            if (pPtr)
                _InterlockedIncrement(&pPtr->uiRefCount);
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (BSTScatterTable building blocks)
struct BSTScatterTableDefaultKVStorage
{
};
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        return uiHash;
    }
};
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};
template <class Entry>
struct BSTScatterTableHeapAllocator
{
    void* pPad00;       // 0x00
    Entry* pEntries;    // 0x08
};
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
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

    // The value stored under the key, if any (kept copy 0x142752690).
    // The entry holding the key, or null (src: reasoned name; GetAt and QContainsKey (e.g. 0x1427aa6a0) share this loop).
    // Q14: a one-exit helper of its own; written inline in GetAt, VS2012 proves the found entry non-null and drops the
    // null test the game keeps on the found path.
    const Entry* FindEntry(const Entry* apTable, unsigned int auiHashValue, const Key& aKey) const
    {
        const Entry* pFound = 0;
        if (apTable)
        {
            const Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    template <class V>
    bool GetAt(const Entry* apTable, unsigned int auiHashValue, const Key& aKey, V& aValue) const
    {
        const Entry* pFound = FindEntry(apTable, auiHashValue, aKey);
        const bool bFound = pFound != 0;
        if (bFound)
            aValue = pFound->value;
        return bFound;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType
{
};

template <class Key, class Value>
struct BSTDefaultScatterTable
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
};

// src: PC_PDB_2019 (BSTHashMapBase<Traits>: 8 bytes, then the scatter table)
template <class Traits>
class BSTHashMapBase
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef BSTScatterTable<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > Table;

    bool GetAt(const Key& aKey, Value& aValue) const
    {
        const unsigned int uiHash = kTable(aKey);
        return kTable.GetAt(kTable.pEntries, uiHash, aKey, aValue);
    }

    void* pPad00;
    Table kTable;   // 0x08
};

// src: PC_PDB_2019 (BSTHashMap<K, V, Table>)
template <class Key, class Value, template <class, class> class Table>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

namespace BSScript
{
// src: PC_PDB_2019 (BSScript::ObjectTypeInfo: reference counted, its link state in the low bits at 0x40)
class ObjectTypeInfo
{
public:
    enum LinkValidState   // src: reasoned names (the two low bits at 0x40; 3 = linked and valid)
    {
        kNotLinked = 0,
        kCurrentlyLinking = 1,
        kLinkedInvalid = 2,
        kLinkedValid = 3,
    };

    virtual ~ObjectTypeInfo();

    LinkValidState GetLinkValidState() const { return static_cast<LinkValidState>(cLinkFlags & 3); }

    long uiRefCount;        // 0x08
    char cPad0C[0x34];
    unsigned char cLinkFlags;   // 0x40
};

// src: PC_PDB_2019 (BSScript::LinkerProcessor, 160 bytes: VirtualMachine::kLinker)
class LinkerProcessor
{
public:
    virtual ~LinkerProcessor();
    virtual void unresolved_vfunc_01();
    virtual void unresolved_vfunc_02();
    virtual bool Process(const BSFixedString& asClassName);   // slot 3 (+0x18), src: reasoned name

    char cPad08[0x20];
    bool bReloading;        // 0x28, src: reasoned name
    char cPad29[0x77];
};

namespace Internal
{
// src: PC_PDB_2019 (BSScript::Internal::VirtualMachine)
class VirtualMachine
{
public:
    virtual bool ReloadType(char const* asObjectTypeName);

    char cPad08[0xb8];
    BSSpinLock kTypeInfoLock;   // 0xc0
    LinkerProcessor kLinker;    // 0xc8
    BSTHashMap<BSFixedString, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kObjectTypeMap;   // 0x168
};
}
}

// src: PC_PDB_2019 0x142732cf0
bool BSScript::Internal::VirtualMachine::ReloadType(char const* asObjectTypeName)
{
    BSAutoLock<BSSpinLock> kLock(kTypeInfoLock);
    kLinker.bReloading = true;
    BSFixedString asName(asObjectTypeName);
    bool bResult;   // Q14: set on both paths (an initial false is hoisted above the linker call; the game clears it only when linking fails)
    if (kLinker.Process(asName))
    {
        MemoryContextScope kContext(0x12);
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> spType;
        kObjectTypeMap.GetAt(BSFixedString(asObjectTypeName), spType);
        bResult = spType->GetLinkValidState() == ObjectTypeInfo::kLinkedValid;
    }
    else
    {
        bResult = false;
    }
    kLinker.bReloading = false;
    return bResult;
}
}   // namespace f4m_142732cf0

// @f4 0x142732ea0
namespace f4m_142732ea0 {
// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

class ScrapHeap;

struct BSTObjectArenaScrapAllocBase
{
    BSTObjectArenaScrapAllocBase();   // fetches the thread's scrap heap

    ScrapHeap* pHeap;   // name is a guess
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
    void* Allocate(unsigned int auiSize) const;
};

template <class K, class V, class E, class A, int N, int M>
class BSTBTreePolicy : public A
{
public:
    struct Node
    {
        E Entries[6];
        Node* pNodes[7];
        unsigned int uiUsedEntries;
    };

    BSTBTreePolicy() : uiActiveEntry(0), uiAllocatedSize(6), pRoot(0), pAvailNodes(0)
    {
        Node* pNode = static_cast<Node*>(this->Allocate(N));
        pNode->uiUsedEntries = 0;
        pNode->pNodes[0] = 0;
        pRoot = pNode;
    }
    ~BSTBTreePolicy();

    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};

template <class T>
class BSTScrapSet
{
public:
    struct Entry
    {
        T Key;
    };

    BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> kTree;   // name is a guess
};

template <class T> struct BSTScatterTableDefaultHashPolicy {};

// Scatter table header shared by the set and the map below.  Field names follow other pdb packs.
template <class E>
class BSTScatterTableBase
{
public:
    unsigned int uiUnknown00;   // meaning unknown (empty bases)
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    E* pTerminator;
    uint64_t uiUnknown18;       // allocator, not used here
    E* pTable;
};

template <class K, template <class> class HashPolicy>
class BSTSet
{
public:
    struct Entry
    {
        K Key;
        Entry* pNext;
    };

    struct Iterator
    {
        const Entry* current;
        const Entry* limit;

        bool IsFree() const
        {
            return current < limit ? current->pNext == 0 : false;
        }

        void operator++()
        {
            do { ++current; } while (IsFree());
        }

        Iterator(const BSTScatterTableBase<Entry>& table) : current(0), limit(0)
        {
            if (table.pTable)
            {
                limit = table.pTable + table.uiSize;
                current = table.pTable;
                while (IsFree())
                    ++current;
            }
        }
    };

    const Entry* end() const { return kTable.pTable ? kTable.pTable + kTable.uiSize : 0; }

    uint64_t uiUnknown00;   // meaning unknown (empty bases)
    BSTScatterTableBase<Entry> kTable;
};

template <class T, class A, int N>
class BSTObjectArena;

namespace BSScript
{
    namespace Internal
    {
        class VirtualMachine;
    }
}

// Scatter table end-of-chain marker shared by all tables.
extern unsigned int DAT_1438becc0;

void FUN_142767be0(void* apEntry, void* apValue);   // no-op value callback
void FUN_142753340(void* apTable, void (*apCallback)(void*, void*), bool abFreeMemory);

template <class K, class V> struct BSTDefaultScatterTable;

template <class K, class V, template <class, class> class Table>
class BSTHashMap
{
public:
    struct Entry
    {
        K Key;
        V Value;
        Entry* pNext;
    };

    BSTHashMap()
    {
        kTable.uiSize = 0;
        kTable.uiFree = 0;
        kTable.uiLastFree = 0;
        kTable.pTerminator = reinterpret_cast<Entry*>(&DAT_1438becc0);
        kTable.pTable = 0;
    }
    ~BSTHashMap() { FUN_142753340(&kTable, FUN_142767be0, true); }

    uint64_t uiUnknown00;   // meaning unknown (empty bases)
    BSTScatterTableBase<Entry> kTable;
};

// Name is a guess: collects every script that has to reload with the given set.
struct ReloadListBuildFunctor
{
    ReloadListBuildFunctor(const BSScript::Internal::VirtualMachine& arVM,
        const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy>& arScriptSet,
        BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arScriptList)
        : pVM(&arVM), rScriptSet(arScriptSet), rScriptList(arScriptList)
    {
    }

    const BSScript::Internal::VirtualMachine* pVM;
    const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy>& rScriptSet;
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& rScriptList;
    BSTScrapSet<BSFixedString> kVisited;   // name is a guess
    // Filled from the machine's object types; the value type is not known here.
    BSTHashMap<BSFixedString, void*, BSTDefaultScatterTable> kTypeMap;   // name is a guess
};

void FUN_142762ab0(ReloadListBuildFunctor* apFunctor);
void FUN_14274baa0(ReloadListBuildFunctor* apFunctor, const BSFixedString* apScript);

namespace BSScript
{
    class ErrorLogger;
    struct IMemoryPagePolicy;
    struct IObjectHandlePolicy;
    class ObjectBindPolicy;
    struct IClientVM;
    struct IStackCallbackSaveInterface;
    struct IProfilePolicy;
    struct ISavePatcherInterface;

    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        unsigned int uiRefCount;
    };

    namespace Internal
    {
        class VirtualMachine : public IVirtualMachine
        {
        public:
            virtual void CalculateFullReloadList(
                const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy>& akScriptSet,
                BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arkScriptList) const;

            uint64_t uiUnknown10;   // other bases: not used here
            uint64_t uiUnknown18;
            uint64_t uiUnknown20;
            uint64_t uiUnknown28;
            uint64_t uiUnknown30;
            uint64_t uiUnknown38;
            uint64_t uiUnknown40;
            uint64_t uiUnknown48;
            uint64_t uiUnknown50;
            uint64_t uiUnknown58;
            uint64_t uiUnknown60;
            uint64_t uiUnknown68;
            uint64_t uiUnknown70;
            uint64_t uiUnknown78;
            ErrorLogger& rkErrorLogger;
            IMemoryPagePolicy& rkMemoryPagePolicy;
            IObjectHandlePolicy& rkHandlePolicy;
            ObjectBindPolicy& rkObjectBindPolicy;
            IClientVM& rkClientVM;
            IStackCallbackSaveInterface& rkStackCallbackSaveInterface;
            IProfilePolicy* pProfilePolicy;
            ISavePatcherInterface& rkSavePatcherInterface;
            mutable BSSpinLock kTypeInfoLock;
        };
    }
}

// src: PC_PDB_2019 0x142732ea0
void BSScript::Internal::VirtualMachine::CalculateFullReloadList(
    const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy>& akScriptSet,
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arkScriptList) const
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(18), false, 0, 0);
    BSAutoLock<BSSpinLock> kLock(kTypeInfoLock);
    ReloadListBuildFunctor kbuildFunctor(*this, akScriptSet, arkScriptList);
    FUN_142762ab0(&kbuildFunctor);
    typedef BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> ScriptSet;
    ScriptSet::Iterator it(akScriptSet.kTable);
    for (const ScriptSet::Entry* pEnd = akScriptSet.end(); it.current != pEnd; ++it)
        FUN_14274baa0(&kbuildFunctor, &it.current->Key);
}
}   // namespace f4m_142732ea0
