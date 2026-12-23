// src/f4staging/f4blk_142730000_3_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>

// @f4 0x142733220
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_142733220 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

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

// src: PC_PDB_2019 0x142742f40 (function name and parameters)
// src: PDB 1.10.155 (class, struct, member, method and layout of the stand-in types)

extern __declspec(thread) unsigned int DAT_146a8c9c0;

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
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& arString);
    const char* QString() const;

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

    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        T* pOldPtr = pPtr;
        RefCountPolicy<T>::Acquire(aRhs.pPtr);
        pPtr = aRhs.pPtr;
        RefCountPolicy<T>::Release(pOldPtr);
        return *this;
    }

    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* GetPtr() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the constructor, the destructor, begin, end, operator[],
// AddUninitialized, Add, Clear with its parameter and the member template ForEach)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }
};


namespace BSContainer
{
    enum ForEachResult;
}
namespace BSJobs
{
    class JobList;
}
struct BSTObjectArenaScrapAlloc;
class BSStorage;
template <class T0> class BSScrapArray;
template <class T0> class BSTEventSink;
template <class T0, class T1, unsigned int I2> class BSTObjectArena;
template <class T0> struct BSTScatterTableDefaultHashPolicy;
template <class T0, class T1> class BSTScrapHashMap;
template <class T0, template <class> class T1> class BSTSet;
template <class T0> class BSTThreadScrapFunction;
class BSScrapArrayAllocator;

namespace BSScript
{
    class Array;
    class BoundScript;
    class ICachedErrorMessage;
    class IFunction;
    struct IHandleReaderWriter;
    struct ILoader;
    struct IObjectHandlePolicy;
    class ISavePatcherInterface;
    class IStackCallbackFunctor;
    class ITypeLinkedCallback;
    class IVMDebugInterface;
    struct IVMObjectBindInterface;
    class IVMSaveLoadInterface;
    struct LogEvent;
    class ObjectBindPolicy;
    class Stack;
    struct StatsEvent;
    class Struct;

    // src: PDB 1.10.155 (enumeration Severity: the values)
    class ErrorLogger
    {
    public:
        enum Severity
        {
            ERR_INFO = 0,
            ERR_WARNING = 1,
            ERR_ERROR = 2,
            ERR_FATAL = 3,
            ERR_COUNT = 4
        };
    };

    class IComplexType;
    class ObjectTypeInfo;
    class StructTypeInfo;
    class Variable;

    // src: PDB 1.10.155 (enumeration RawType: the values)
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
            ARRAY_TYPE_MAX = 0x12
        };

        union
        {
            RawType eRawType;
            IComplexType* pComplexTypeInfo;
        } uData;
    };

    // src: PDB 1.10.155 (base, the size, 0x30, members)
    class Array : public BSIntrusiveRefCounted
    {
    public:
        Array(const TypeInfo& akElementType, unsigned int auiElementCount);
        static const unsigned int uiMaxArraySizeC;
        ~Array();

        TypeInfo ElementType;
        BSSpinLock ElementsLock;
        BSTArray<Variable, BSTArrayHeapAllocator> ElementsA;
    };

    // src: PDB 1.10.155 (base, the size, 0x10, virtual slots)
    class IStackCallbackFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IStackCallbackFunctor();
        virtual void CallQueued() = 0;
        virtual void CallCanceled() = 0;
        virtual void StartMultiDispatch() = 0;
        virtual void EndMultiDispatch() = 0;
        virtual void operator()(Variable) = 0;
        virtual bool CanSave() const;
    };

    // src: PDB 1.10.155 (members, the size, 0x30)
    class Object
    {
    public:
        ~Object();
        unsigned int DecRef();

        unsigned int bConstructed : 1;
        unsigned int bInitialized : 1;
        unsigned int bValid : 1;
        unsigned int uiRemainingPropsToInit : 29;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pType;
        BSFixedString sCurrentState;
        void* pLockStructure;
        unsigned __int64 hHandle;
        unsigned int uiRefCountAndHandleLock;
    };

    // src: PDB 1.10.155 (member, the size, 0x8)
    class AutoMultiDispatchCallback
    {
    public:
        AutoMultiDispatchCallback(const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& aspCallback) : spCallback(aspCallback)
        {
            if (spCallback) spCallback->StartMultiDispatch();
        }

        ~AutoMultiDispatchCallback()
        {
            if (spCallback) spCallback->EndMultiDispatch();
        }

        BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> spCallback;
    };

    // src: PDB 1.10.155 (base BSIntrusiveRefCounted, the destructor, virtual slots 0 to 61)
class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        virtual void SetLoader(BSScript::ILoader*) = 0;
        virtual void SetLinkedCallback(BSScript::ITypeLinkedCallback*) = 0;
        virtual void Update(float) = 0;
        virtual void UpdateTasklets(float) = 0;
        virtual void SetOverstressed(bool) = 0;
        virtual bool IsCompletelyFrozen() const = 0;
        virtual bool RegisterObjectType(unsigned int, const char*) = 0;
        virtual bool GetScriptObjectType(unsigned int, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetScriptObjectType(const BSFixedString&, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetScriptObjectTypeNoLoad(unsigned int, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetScriptObjectTypeNoLoad(const BSFixedString&, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetTypeIDForScriptObject(const BSFixedString&, unsigned int&) const = 0;
        virtual void GetScriptObjectsWithATypeID(BSScrapArray<BSFixedString>&) const = 0;
        virtual bool GetParentNativeType(const BSFixedString&, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool TypeIsValid(const BSFixedString&) = 0;
        virtual bool ReloadType(const char*) = 0;
        virtual void TasksToJobs(BSJobs::JobList&) = 0;
        virtual void CalculateFullReloadList(const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy>&, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>&) const = 0;
        virtual bool GetScriptStructType(const BSFixedString&, BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetScriptStructTypeNoLoad(const BSFixedString&, BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetChildStructTypes(const BSFixedString&, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>&) const = 0;
        virtual bool CreateObject(const BSFixedString&, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateObject(const BSFixedString&, const BSTScrapHashMap<BSFixedString, BSScript::Variable>&, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateStruct(const BSFixedString&, BSTSmartPointer<BSScript::Struct, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateArray(BSScript::TypeInfo::RawType, const BSFixedString&, unsigned int, BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateArray(const BSScript::TypeInfo&, unsigned int, BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool BindNativeMethod(BSScript::IFunction*) = 0;
        virtual void SetCallableFromTasklets(const char*, const char*, bool) = 0;
        virtual void SetCallableFromTasklets(const char*, const char*, const char*, bool) = 0;
        virtual void ForEachBoundObject(unsigned __int64, const BSTThreadScrapFunction<enum BSContainer::ForEachResult __cdecl (BSScript::Object*)>&) = 0;
        virtual bool FindBoundObject(unsigned __int64, const char*, bool, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, bool) const = 0;
        virtual void MoveBoundObjects(unsigned __int64, unsigned __int64) = 0;
        virtual void ResetAllBoundObjects(unsigned __int64) = 0;
        virtual bool CastObject(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool SetPropertyValue(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, const char*, const BSScript::Variable&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetPropertyValue(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, const char*, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetVariableValue(unsigned __int64, const BSFixedString&, unsigned int, BSScript::Variable&) const = 0;
        virtual bool GetVariableValue(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, unsigned int, BSScript::Variable&) const = 0;
        virtual bool HandleImplementsEvent(unsigned __int64, const BSFixedString&) const = 0;
        virtual bool AddEventRelay(unsigned __int64, const BSFixedString&, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual void RemoveEventRelay(unsigned __int64, const BSFixedString&, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual void RemoveAllEventRelays(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual void SendEvent(unsigned __int64, const BSFixedString&, const BSTThreadScrapFunction<bool __cdecl (BSScrapArray<BSScript::Variable>&)>&, const BSTThreadScrapFunction<bool __cdecl (BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> const&)>&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool DispatchStaticCall(const BSFixedString&, const BSFixedString&, const BSTThreadScrapFunction<bool __cdecl (BSScrapArray<BSScript::Variable>&)>&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool DispatchMethodCall(unsigned __int64, const BSFixedString&, const BSFixedString&, const BSTThreadScrapFunction<bool __cdecl (BSScrapArray<BSScript::Variable>&)>&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool DispatchMethodCall(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, const BSFixedString&, const BSTThreadScrapFunction<bool __cdecl (BSScrapArray<BSScript::Variable>&)>&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool DispatchUnboundMethodCall(unsigned __int64, const BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount>&, const BSFixedString&, const BSTThreadScrapFunction<bool __cdecl (BSScrapArray<BSScript::Variable>&)>&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool IsWaitingOnLatent(unsigned int) const = 0;
        virtual void ReturnFromLatent(unsigned int, const BSScript::Variable&) = 0;
        virtual BSScript::ErrorLogger& GetErrorLogger() const = 0;
        virtual const BSScript::IObjectHandlePolicy& GetObjectHandlePolicy() const = 0;
        virtual BSScript::IObjectHandlePolicy& GetObjectHandlePolicy() = 0;
        virtual const BSScript::ObjectBindPolicy& GetObjectBindPolicy() const = 0;
        virtual BSScript::ObjectBindPolicy& GetObjectBindPolicy() = 0;
        virtual BSScript::ISavePatcherInterface& GetSavePatcherInterface() = 0;
        virtual void RegisterForLogEvent(BSTEventSink<BSScript::LogEvent>*) = 0;
        virtual void UnregisterForLogEvent(BSTEventSink<BSScript::LogEvent>*) = 0;
        virtual void RegisterForStatsEvent(BSTEventSink<BSScript::StatsEvent>*) = 0;
        virtual void UnregisterForStatsEvent(BSTEventSink<BSScript::StatsEvent>*) = 0;
        virtual void PostCachedErrorToLogger(const BSScript::ICachedErrorMessage&, BSScript::ErrorLogger::Severity) const = 0;
        virtual void PostCachedErrorToLogger(const BSScript::ICachedErrorMessage&, unsigned int, BSScript::ErrorLogger::Severity) const = 0;
    };



}

// src: PC_PDB_2019 0x141b10830, 0x141b107a0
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

template <class TLookup, class TStored, class TKVStorage>
struct BSTScatterTableEntry
{
    TLookup Key;
    TStored Value;
    BSTScatterTableEntry* pNext;
};

template <class TEntry>
struct BSTScatterTableHeapAllocator
{
    unsigned int uiAllocSize;
};

template <class TLookup, class TStored, class TKVStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef BSTScatterTableEntry<TLookup, TStored, TKVStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members, HashToIndex)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType EntryType;
    typedef typename TTraits::LookupType LookupType;
    typedef typename TTraits::StoredType StoredType;

    unsigned int HashToIndex(unsigned int auiHash) const { return auiHash & (uiSize - 1); }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table, ForEachImpl)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef BSTScatterTableKernel<TTraits> KernelType;
    typedef typename TTraits::LookupType LookupType;
    typedef typename TTraits::StoredType StoredType;
    typedef typename TTraits::EntryType EntryType;

    template <class TFunctor>
    void ForEachImpl(const TFunctor& aFunctor) const;

    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable over its traits)
template <class TLookup, class TStored, template <class, class> class TKVStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int uiMinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TKVStorage<TLookup, TStored>, THashPolicy<TLookup>,
                                      TAllocator<BSTScatterTableEntry<TLookup, TStored, TKVStorage<TLookup, TStored> > >, uiMinSize> >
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

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::TableType TableType;

    template <class TFunctor>
    void ForEachImpl(const TFunctor& aFunctor) const { TTraits::TableType::ForEachImpl(aFunctor); }
};

// src: PDB 1.10.155 (class template BSTHashMap over its base)
template <class TLookup, class TStored, class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable> >
{
};

// src: PDB 1.10.155 (struct BSTObjectArenaScrapAllocBase: the member)
class ScrapHeap;
struct BSTObjectArenaScrapAllocBase
{
    ScrapHeap* pScrapHeap;
};

// src: PDB 1.10.155 (struct BSTObjectArenaScrapAlloc: the base, Deallocate)
struct BSTObjectArenaScrapAlloc : private BSTObjectArenaScrapAllocBase
{
    void Deallocate(void* apBlock) const;
};

// src: PDB 1.10.155 (class template BSTObjectArena: the base, the nested Page with its members, Clear with its parameter, QSize)
template <class T, class TAllocator, unsigned int PageItems>
class BSTObjectArena : public TAllocator
{
public:
    struct Page
    {
        char cBuffer[256];
        Page* pNext;
    };

    void Clear(bool abFreeMemory)
    {
        if (Size != 0)
        {
            Page** ppArenaLink = &pHead;
            while (Size != 0)
            {
                reinterpret_cast<T*>(pCurrHeadPos)->~T();
                Page* pPage = *ppArenaLink;
                pCurrHeadPos += sizeof(T);
                if (pCurrHeadPos >= reinterpret_cast<char*>(&pPage->pNext))
                {
                    Page* pNextPage = pPage->pNext;
                    if (pPage == pCurr)
                    {
                        pCurrAddPos = 0;
                        pCurrHeadPos = 0;
                        ppTail = ppArenaLink;
                        pCurr = 0;
                    }
                    else
                        pCurrHeadPos = reinterpret_cast<char*>(pNextPage);
                    if (abFreeMemory)
                        this->Deallocate(pPage);
                    else
                    {
                        pPage->pNext = pAvail;
                        pAvail = pPage;
                    }
                    *ppArenaLink = pNextPage;
                }
                --Size;
            }
        }
        Page** ppArenaLink2 = &pHead;
        while (*ppArenaLink2)
        {
            Page* pNextPage = (*ppArenaLink2)->pNext;
            Page* pPage = *ppArenaLink2;
            if (pPage == pCurr)
            {
                pCurrAddPos = 0;
                pCurrHeadPos = 0;
                ppTail = ppArenaLink2;
                pCurr = 0;
            }
            else
                pCurrHeadPos = reinterpret_cast<char*>(pNextPage);
            if (abFreeMemory)
                this->Deallocate(pPage);
            else
            {
                pPage->pNext = pAvail;
                pAvail = pPage;
            }
            *ppArenaLink2 = pNextPage;
        }
        ppTail = &pHead;
        pCurr = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        if (abFreeMemory)
        {
            while (pAvail)
            {
                Page* pNextPage = pAvail->pNext;
                this->Deallocate(pAvail);
                pAvail = pNextPage;
            }
        }
    }

    unsigned int QSize() const { return Size; }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PDB 1.10.155 (struct CollectStructsFunctor: its members)
struct CollectStructsFunctor
{
    const BSFixedString& asParentObjectName;
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arStructTypesA;
};

// ForEachImpl of the struct-type map, instantiated for the collecting callback (captures the parent name and the output arena)
void FUN_142751900(const void* apStructTypeMap, const CollectStructsFunctor& aFunctor);


namespace BSScript
{
    namespace Internal
    {
        // src: PDB 1.10.155 (base, the lock and the struct-type map at their offsets, the size, 0xc080)
        class VirtualMachine : public IVirtualMachine
        {
        public:
            virtual bool GetChildStructTypes(const BSFixedString& asParentObjectName, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arStructTypesA) const;

            uint8_t unknown000[0xb0];
            BSSpinLock kTypeInfoLock;
            uint8_t unknown0c8[0xd8];
            BSTHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<BSFixedString, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> > > kStructTypeMap;
            uint8_t unknown01c8[0xbec8];
        };
    }
}

// src: PC_PDB_2019 0x142733220 (function name, parameters)
bool BSScript::Internal::VirtualMachine::GetChildStructTypes(const BSFixedString& asParentObjectName, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arStructTypesA) const
{
    arStructTypesA.Clear(true);
    BSAutoLock<BSSpinLock> lock(const_cast<BSSpinLock&>(kTypeInfoLock));
    CollectStructsFunctor functor = { asParentObjectName, arStructTypesA };
    FUN_142751900(&kStructTypeMap, functor);
    return arStructTypesA.QSize() > 0;
}
}   // namespace f4m_142733220
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
