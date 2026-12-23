// src/f4staging/f4blk_142790000_9_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1427993c0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1427993c0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1427993c0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, enumeration, enumerator and layout of the stand-in types; untouched
// ranges are gaps named by their offset; the typedef names in the scatter traits and the parameter names of
// BSTArray::Add and of the free operator== are ours)

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 0x141b41d70, 0x141b41fe0, 0x141b41e60; src: PDB 1.10.155 (class BSFixedString, its member, the
// constructors, the destructor and QString; the kit's BSFixedString.h is flag-only and declares no member, so this
// private stand-in carries the PDB's members)
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& arString);
    const char* QString() const;

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (operator== over two BSFixedString, the free function), with the body of the game's own copy; the
// parameter names are ours
inline bool operator==(const BSFixedString& aLhs, const BSFixedString& aRhs)
{
    return aLhs.pData == aRhs.pData;
}

// src: PC_PDB_2019 0x141b10830
namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

extern BSFixedString DAT_14671ebc0;   // sNoneTypeC
extern BSFixedString DAT_14671ebc8;   // sStringTypeC
extern BSFixedString DAT_14671ebd0;   // sIntTypeC
extern BSFixedString DAT_14671ebd8;   // sFloatTypeC
extern BSFixedString DAT_14671ebe0;   // sBoolTypeC
extern BSFixedString DAT_14671ebe8;   // sVarTypeC

// src: PDB 1.10.155 (struct BSIntrusiveRefCounted, its member, the default constructor, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (struct template BSTSmartPointerIntrusiveRefCount, Acquire and Release with their parameters)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) static_cast<BSIntrusiveRefCounted*>(apPtr)->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && static_cast<BSIntrusiveRefCounted*>(apPtr)->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template BSTSmartPointer, its member, the constructors, the destructor, both assignments
// and the conversion to bool)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
    BSTSmartPointer(const BSTSmartPointer& arPtr) : pPtr(arPtr.pPtr) { RefCountPolicy<T>::Acquire(arPtr.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arPtr)
    {
        if (arPtr.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            T* pNewPtr = arPtr.pPtr;
            RefCountPolicy<T>::Acquire(pNewPtr);
            pPtr = pNewPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    operator bool() const { return pPtr != 0; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: members, QKey and QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(aKey.pData), 0);
        return uiCRC;
    }
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected storage base, pNext, QKey and QValue)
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

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members, the constructor, HashToIndex,
// GetAt and QTerminatorAddr; the nested functor is the one the kernel's SetAt template is instantiated over)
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

    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(QTerminatorAddr()) {}

    static EntryType* QTerminatorAddr()
    {
        extern EntryType DAT_1438469f4;
        return &DAT_1438469f4;
    }

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }

    const EntryType* GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = &apTable[HashToIndex(auiHashValue)];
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

    template <class TPreviousValueFunctor>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue,
               TPreviousValueFunctor& aPreviousValueFunctor);

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PC_PDB_2019 0x142768e00, 0x1427aaa10 (Rehash); src: PDB 1.10.155 (class template BSTScatterTableBase: the
// bases, the constructor, GetAtImpl, SetAtImpl and the table member)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef BSTScatterTableKernel<TTraits> KernelType;
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    BSTScatterTableBase() : pTable(0) {}

    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const EntryType* pEntry = this->GetAt(pTable, this->Hash(aKey), aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue)
    {
        unsigned int uiHash = this->Hash(aKey);
        typename KernelType::NoOpPreviousValueFunctor noOp;
        while (!KernelType::SetAt(pTable, uiHash, aKey, aValue, noOp))
            Rehash();
        return true;
    }

private:
    void Rehash();

    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable over its traits)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int uiMinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage,
                                       THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, uiMinSize> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: the base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy,
                                      BSTScatterTableHeapAllocator, 8>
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

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases, GetAt and SetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::TableType TableType;

    bool GetAt(const KeyType& aKey, ValueType& aValue) const
    {
        return this->GetAtImpl(aKey, aValue);
    }

    bool SetAt(const KeyType& aKey, const ValueType& aValue)
    {
        return this->SetAtImpl(aKey, aValue);
    }
};

// src: PDB 1.10.155 (class template BSTHashMap over its base)
template <class TLookup, class TStored, template <class, class> class TTable = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: the constructor and Add; the
// parameter name of Add is ours)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}

    unsigned int Add(const T& arItem);
};

// src: PDB 1.10.155 (class template BSScrapArray: the base and the constructor)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
};

namespace BSScript
{
    class ErrorLogger;
    class ILoader;
    class ITypeLinkedCallback;
    class IVirtualMachine;
    class ObjectTypeInfo;
    class PropertyGroupInfo;

    // src: PDB 1.10.155 (class TypeInfo, the union and the enumerators)
    class TypeInfo
    {
    public:
        enum RawType
        {
            NONE = 0,
            OBJECT = 1,
            STRING = 2,
            INT = 3,
            FLOAT = 4,
            BOOL = 5,
            VAR = 6,
            STRUCT = 7,
            TYPE_MAX = 8,
            ARRAY_TYPE_START = 10,
            ARRAY_OBJECT = 11,
            ARRAY_STRING = 12,
            ARRAY_INT = 13,
            ARRAY_FLOAT = 14,
            ARRAY_BOOL = 15,
            ARRAY_VAR = 0x10,
            ARRAY_STRUCT = 0x11,
            ARRAY_TYPE_MAX = 0x12,
            RAWTYPE_FORCE_UINT32_SIZE = -1
        };

        TypeInfo(RawType aeRawType)
        {
            uData.pComplexTypeInfo = 0;
            uData.eRawType = aeRawType;
        }
        TypeInfo(ObjectTypeInfo* apObjTypeInfo, bool abIsArray);
        TypeInfo(const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& arObjTypeInfo, bool abIsArray);
        TypeInfo(class StructTypeInfo* apStructTypeInfo, bool abIsArray);
        TypeInfo(const BSTSmartPointer<class StructTypeInfo, BSTSmartPointerIntrusiveRefCount>& arStructTypeInfo, bool abIsArray);

        union
        {
            RawType eRawType;
            class IComplexType* pComplexTypeInfo;
        } uData;

        static const unsigned __int64 uiComplexTypeIsArrayFlagC;
    };

    // src: PDB 1.10.155 (class IComplexType, its base and virtual functions; the size, 0x10)
    class IComplexType : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IComplexType();
        virtual TypeInfo::RawType GetRawType() const = 0;
    };

    // src: PDB 1.10.155 (class IObjectProcessor and its virtual functions; the size, 0x8)
    class IObjectProcessor
    {
    public:
        virtual ~IObjectProcessor();
        virtual IObjectProcessor* Clone() const = 0;
        virtual void SetLoader(ILoader* apLoader) = 0;
        virtual bool Process(const BSFixedString& arName) = 0;
    };

    class LinkerProcessor;

    // src: PDB 1.10.155 (class ObjectTypeInfo, its base, members and the nested enumeration; the size, 0x58)
    class ObjectTypeInfo : public IComplexType
    {
        friend class LinkerProcessor;

    public:
        enum LinkValidState
        {
            NOT_LINKED = 0,
            CURRENTLY_LINKING = 1,
            LINKED_INVALID = 2,
            LINKED_VALID = 3
        };

        virtual ~ObjectTypeInfo();
        virtual TypeInfo::RawType GetRawType() const;

        bool QValid() const { return eLinkedValid != LINKED_INVALID; }

    private:
        ObjectTypeInfo(const BSFixedString& arName);

    public:
        BSFixedString sName;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pParentTypeInfo;
        BSFixedString sDocString;
        BSTArray<BSTSmartPointer<PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> kPropertyGroups;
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

    // src: PDB 1.10.155 (class StructTypeInfo, its base, members and the nested enumeration; the size, 0x70)
    class StructTypeInfo : public IComplexType
    {
        friend class LinkerProcessor;

    public:
        struct StructVar;

        enum LinkValidState
        {
            NOT_LINKED = 0,
            CURRENTLY_LINKING = 1,
            LINKED_INVALID = 2,
            LINKED_VALID = 3
        };

        virtual ~StructTypeInfo();
        virtual TypeInfo::RawType GetRawType() const;

        bool QValid() const { return eLinkedValid != LINKED_INVALID; }

    private:
        StructTypeInfo(const BSFixedString& asName,
                       const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& apContainingObjType);

    public:
        BSFixedString sName;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pContainingObjTypeInfo;
        BSTArray<StructVar, BSTArrayHeapAllocator> VariablesA;
        BSTHashMap<BSFixedString, unsigned int, BSTDefaultScatterTable> VarNameIndexMap;
        LinkValidState eLinkedValid;
    };

    // src: PC_PDB_2019 0x142710a60, 0x142710b20 (parameter names in the free functions' declarations)
    bool StringIsArrayType(const char* asType, BSFixedString& asElementType);
    bool StringIsStructType(const char* asType, BSFixedString& arsClassName);

    // src: PDB 1.10.155 (class LinkerProcessor, its base, members and virtual functions; the size, 0xa0)
    class LinkerProcessor : public IObjectProcessor
    {
    public:
        virtual ~LinkerProcessor();
        virtual IObjectProcessor* Clone() const;
        virtual void SetLoader(ILoader* apLoader);
        virtual bool Process(const BSFixedString& arName);

        bool ConvertVariableType(const BSFixedString& asType, TypeInfo& arType);

    private:
        IVirtualMachine* pVM;
        ErrorLogger& rErrorHandler;
        ILoader* pLoader;
        ITypeLinkedCallback* pTypeLinkedCallback;
        bool bForceReload;
        BSScrapArray<BSFixedString> LoadedParentsA;
        BSScrapArray<BSFixedString> ObjectsToTypecheckA;
        BSScrapArray<BSFixedString> ProcessQueueA;
        BSTHashMap<BSFixedString, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>& rClassMap;
        BSTHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>& rStructMap;
    };
}

// src: PC_PDB_2019 0x1427a6660 (the constructor and its parameters)
BSScript::StructTypeInfo::StructTypeInfo(const BSFixedString& asName,
                                         const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& apContainingObjType)
    : sName(asName), pContainingObjTypeInfo(apContainingObjType), eLinkedValid(NOT_LINKED)
{
}

// src: PC_PDB_2019 0x1427993c0
bool BSScript::LinkerProcessor::ConvertVariableType(const BSFixedString& asType, TypeInfo& arType)
{
    bool bResult = true;

    BSFixedString selementTypeName(asType);
    bool bIsArrayType = StringIsArrayType(asType.QString(), selementTypeName);

    if (selementTypeName == DAT_14671ebc0)
        arType = TypeInfo(TypeInfo::NONE);
    else if (selementTypeName == DAT_14671ebc8)
        arType = TypeInfo(bIsArrayType ? TypeInfo::ARRAY_STRING : TypeInfo::STRING);
    else if (selementTypeName == DAT_14671ebd0)
        arType = TypeInfo(bIsArrayType ? TypeInfo::ARRAY_INT : TypeInfo::INT);
    else if (selementTypeName == DAT_14671ebd8)
        arType = TypeInfo(bIsArrayType ? TypeInfo::ARRAY_FLOAT : TypeInfo::FLOAT);
    else if (selementTypeName == DAT_14671ebe0)
        arType = TypeInfo(bIsArrayType ? TypeInfo::ARRAY_BOOL : TypeInfo::BOOL);
    else if (selementTypeName == DAT_14671ebe8)
        arType = TypeInfo(bIsArrayType ? TypeInfo::ARRAY_VAR : TypeInfo::VAR);
    else
    {
        BSFixedString sobjTypeName(selementTypeName);
        bool bIsStructType = StringIsStructType(asType.QString(), sobjTypeName);

        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pobjType;
        BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> pstructType;

        rClassMap.GetAt(sobjTypeName, pobjType);
        if (!pobjType)
        {
            pobjType = new ObjectTypeInfo(sobjTypeName);
            rClassMap.SetAt(sobjTypeName, pobjType);
            ProcessQueueA.Add(sobjTypeName);

            if (bIsStructType)
            {
                pstructType = new StructTypeInfo(selementTypeName, pobjType);
                rStructMap.SetAt(selementTypeName, pstructType);
            }
        }
        else if (bIsStructType)
        {
            rStructMap.GetAt(selementTypeName, pstructType);
            if (!pstructType)
            {
                if (pobjType->eLinkedValid == ObjectTypeInfo::LINKED_INVALID || pobjType->eLinkedValid == ObjectTypeInfo::LINKED_VALID)
                    bResult = false;
                else
                {
                    pstructType = new StructTypeInfo(selementTypeName, pobjType);
                    rStructMap.SetAt(selementTypeName, pstructType);
                }
            }
            else if (!pstructType->QValid())
                bResult = false;
        }
        else if (!pobjType->QValid())
            bResult = false;

        if (bResult)
        {
            if (bIsStructType)
                arType = TypeInfo(pstructType, bIsArrayType);
            else
                arType = TypeInfo(pobjType, bIsArrayType);
        }
        else
            arType = TypeInfo(TypeInfo::NONE);
    }

    return bResult;
}
}   // namespace f4m_1427993c0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
