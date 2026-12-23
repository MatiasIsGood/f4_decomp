// src/f4staging/f4blk_140bc0000_7_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x140bc7460
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_140bc7460 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140bc7460 (function name, parameter and locals)
// src: PDB 1.10.155 (class, struct, member, enumerator and layout of the stand-in types; untouched ranges are gaps named by their offset)

namespace Scaleform
{
    struct AllocInfo;
    class SysAllocPaged;

    // src: PDB 1.10.155 (struct, the intrusive list node base of the heap; its two link unions are one gap)
    template <class TOwner>
    struct ListNode
    {
        unsigned char unknown000[0x10];
    };

    // src: PDB 1.10.155 (class MemoryHeap: base, its slots up to Free)
    class MemoryHeap : public ListNode<MemoryHeap>
    {
    public:
        struct HeapDesc;
        struct LimitHandler;

    protected:
        virtual ~MemoryHeap();

    public:
        virtual void CreateArena(unsigned __int64, SysAllocPaged*) = 0;
        virtual void DestroyArena(unsigned __int64) = 0;
        virtual bool ArenaIsEmpty(unsigned __int64) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(unsigned __int64) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(unsigned __int64, const AllocInfo* = 0) = 0;
        virtual void* Alloc(unsigned __int64, unsigned __int64, const AllocInfo* = 0) = 0;
        virtual void* Realloc(void*, unsigned __int64) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155; no map name)

    // src: PDB 1.10.155 (Free in the global heap)
    class Memory
    {
    public:
        static void Free(void* apBlock) { DAT_146577eb0->Free(apBlock); }
    };

    // src: PDB 1.10.155 (the library's atomic layers: AtomicOps over its union of the value and the raw word, then the raw 4-byte
    // operations over their empty base; the pointer parameters are volatile where the PDB prototypes declare them). Written after
    // the Scaleform GFx 4.3 source, in our own words.
    struct AtomicOpsRawBase
    {
    };
    struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
    {
        typedef volatile long* InterlockTPtr;

        static long ExchangeAdd_NoSync(InterlockTPtr apTarget, long aiAddend) { return _InterlockedExchangeAdd(apTarget, aiAddend); }
    };
    template <class Impl>
    struct AtomicOpsRaw_DefImpl : public Impl
    {
    };
    template <int Bytes>
    struct AtomicOpsRaw;
    template <>
    struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
    {
    };
    // src: PDB 1.10.155 (class template, the exchange-add through the union of the value and the raw word)
    template <class T>
    class AtomicOps
    {
        typedef AtomicOpsRaw<sizeof(T)> Ops;
        union C2T_union
        {
            T c;
            long t;
        };

    public:
        static T ExchangeAdd_NoSync(volatile T* dest, T delta)
        {
            C2T_union valueBits;
            valueBits.c = delta;
            valueBits.t = Ops::ExchangeAdd_NoSync(reinterpret_cast<typename Ops::InterlockTPtr>(dest), valueBits.t);
            return valueBits.c;
        }
    };

    // src: PDB 1.10.155 (class String: the shared data block with its release, the member union, GetData, ToCStr and the
    // destructor). Written after the Scaleform GFx 4.3 source, in our own words.
    class String
    {
    protected:
        struct DataDesc
        {
            unsigned __int64 Size;
            volatile long RefCount;
            char Data[1];

            void Release()
            {
                if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                    Memory::Free(this);
            }
        };

        union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };
        typedef union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        } DataDescUnion;

        DataDesc* GetData() const
        {
            DataDescUnion dataBits;
            dataBits.pData = pData;
            dataBits.HeapTypeBits = (dataBits.HeapTypeBits & ~(unsigned __int64)3);
            return dataBits.pData;
        }

    public:
        ~String() { GetData()->Release(); }

        const char* ToCStr() const { return GetData()->Data; }
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (class Value: the script value, its layout and the members the code uses)
        class Value
        {
        protected:
            enum ValueTypeControl
            {
                VTC_ManagedBit = 0x40,
                VTC_TypeMask = 0x8f
            };

            // src: PDB 1.10.155 (the two calls the assignment makes; its allocation base is left out)
            class ObjectInterface
            {
            public:
                void ObjectAddRef(Value* apValue, void* apData);
                void ObjectRelease(Value* apValue, void* apData);
            };

        public:
            enum ValueType
            {
                VT_Undefined = 0x00,
                VT_UInt = 0x04,
                VT_String = 0x06
            };

            const Value& operator=(const Value& arSource)
            {
                if (this != &arSource)
                {
                    if (IsManagedValue()) ReleaseManagedValue();
                    Type = arSource.Type;
                    mValue = arSource.mValue;
                    DataAux = arSource.DataAux;
                    if (arSource.IsManagedValue()) AcquireManagedValue(arSource);
                }
                return *this;
            }

            String ToString() const;

            __forceinline bool GetBool() const { return mValue.BValue; }
            __forceinline unsigned long GetUInt() const { return mValue.UIValue; }

            __forceinline void SetUInt(unsigned long auiValue)
            {
                ChangeType(VT_UInt);
                mValue.UIValue = auiValue;
            }

            __forceinline void SetString(const char* apText)
            {
                ChangeType(VT_String);
                mValue.pString = apText;
            }

        protected:
            ObjectInterface* pObjectInterface;

            union ValueUnion
            {
                long IValue;
                unsigned long UIValue;
                double NValue;
                bool BValue;
                const char* pString;
                const char** pStringManaged;
                const wchar_t* pStringW;
                void* pData;
            };

            ValueType Type;
            ValueUnion mValue;
            unsigned __int64 DataAux;

            __forceinline bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            __forceinline void ChangeType(ValueType aeType)
            {
                if (IsManagedValue()) ReleaseManagedValue();
                Type = aeType;
            }

            void AcquireManagedValue(const Value& arSource)
            {
                pObjectInterface = arSource.pObjectInterface;
                pObjectInterface->ObjectAddRef(this, mValue.pData);
            }

            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }
        };

        class Movie;

        // src: PDB 1.10.155 (class FunctionHandler and its Params: the arguments of a call from the script; its reference-count
        // base and virtual functions are left out)
        class FunctionHandler
        {
        public:
            struct Params
            {
                Value* pRetVal;
                Movie* pMovie;
                Value* pThis;
                Value* pArgsWithThisRef;
                Value* pArgs;
                unsigned int ArgCount;
                void* pUserData;
            };
        };
    }
}

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (class NiPointer: the member, the conversion and operator->)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

protected:
    T* m_pObject;
};

// src: PC_PDB_2019 (class BSReadWriteLock: LockForRead 0x141b10930, UnlockRead 0x141b10bf0); src: PDB 1.10.155 (the members). A
// private stand-in: the shared BSReadWriteLock header declares neither member yet.
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

private:
    unsigned int uiWriterThread;
    volatile unsigned int uiLock;
};

// src: PDB 1.10.155 (struct template BSAutoLockReadLockPolicy: Lock and Unlock)
template <class TLock>
struct BSAutoLockReadLockPolicy
{
    static void Lock(TLock& arLock) { arLock.LockForRead(); }
    static void Unlock(TLock& arLock) { arLock.UnlockRead(); }
};

// src: PDB 1.10.155 (class template BSTSmartPointer: the member, operator-> and operator!=)
template <class T, template <class> class TRefCountPolicy>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    bool operator!=(const T* apOther) const { return pPtr != apOther; }

private:
    T* pPtr;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (class TESObject: base; the size, 0x20)
class TESObject : public TESForm
{
};

// src: PDB 1.10.155 (class TESBoundObject: base; the size, 0x68)
class TESBoundObject : public TESObject
{
public:
    unsigned char unknown020[0x48];
};

// src: PDB 1.10.155 (class TESObjectMISC: the primary base; the size, 0x168; the other bases and the members are one gap)
class TESObjectMISC : public TESBoundObject
{
public:
    unsigned char unknown068[0x100];
};

// src: PDB 1.10.155 (class TESKey: base; the size, 0x168)
class TESKey : public TESObjectMISC
{
};

class ContainerItemExtra;
class ExtraDataList;
class BGSTerminal;
class NiTexture;

// src: PDB 1.10.155 (struct REFR_LOCK: the members and IsLocked)
struct REFR_LOCK
{
    bool IsLocked() const { return (cFlags & 1) != 0; }

    unsigned char cBaseLevel;
    TESKey* pKey;
    char cFlags;
    unsigned int uiNumTries;
};

// src: PDB 1.10.155 (struct BSIntrusiveRefCounted: the member)
struct BSIntrusiveRefCounted
{
private:
    volatile unsigned int uiRefCount;
};

// src: PC_PDB_2019 0x1401a5f80 (GetScratchItem); src: PDB 1.10.155 (members and QObject; Stack: base, members and the
// virtual destructor)
class BGSInventoryItem
{
public:
    class Stack : public BSIntrusiveRefCounted
    {
    public:
        virtual ~Stack();

    private:
        BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spNextStack;
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra;
        unsigned int uiCount;
        unsigned short usFlags;
    };

    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* QObject() const { return pObject; }

private:
    TESBoundObject* pObject;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;
};

// src: PDB 1.10.155 (class ContainerObject: the members)
class ContainerObject
{
public:
    int i_count;
    TESBoundObject* pObj;
    ContainerItemExtra* pItemExtra;
};

template <class TFunctor>
struct ContainerItemVisit;
struct HasKeyVisit;

// src: PDB 1.10.155 (class TESContainer: base, members; ForEachContainerObject, a member template, under the placeholder of the
// instance this unit calls: the shared map's name for 0x140bcfe60 is a placeholder kind)
class TESContainer : public BaseFormComponent
{
public:
    // The member template, declared only (no instance of it is used here).
    template <class TFunc>
    BSContainer::ForEachResult FUN_140bcfe60(const TFunc& arFunc);

    // src: PDB 1.10.155 TESContainer::ForEachContainerObject (the one instance this unit calls, over the closure of
    // ForEachInventoryItem's lambda)
    BSContainer::ForEachResult FUN_140bcfe60(const ContainerItemVisit<HasKeyVisit>& arFunc);

protected:
    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
};

// src: PDB 1.10.155 (class BSTArrayConstIterator: the member, the constructor, the destructor, operator!=, operator* and
// operator++)
template <class T>
class BSTArrayConstIterator
{
    // BSTArray's begin and end build the iterators: the PDB's protected constructor implies this friend.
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

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the const begin, end and ForEach)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(QBuffer())); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(QBuffer()) + size); }

    template <class TFunctor>
    BSContainer::ForEachResult ForEach(const TFunctor& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (BSTArrayConstIterator<T> iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
        {
            eResult = functor(*iter);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

// src: PDB 1.10.155 (class template BSTEventSource: the members; a private stand-in: the shared header's BSTArray has no
// members yet)
template <class TEvent>
class BSTEventSource
{
private:
    BSSpinLock mLock;  // 00
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pSinksA;  // 08
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingRegistersA;  // 20
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingUnregistersA;  // 38
    unsigned char cNotifying;  // 50
};

namespace BGSInventoryListEvent
{
    struct Event;
}
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;

// src: PDB 1.10.155 (class BGSInventoryList: base, members, ForEach)
class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event>
{
public:
    template <class TFunctor>
    void ForEach(const TFunctor& arFunctor) const
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(RWLock);
        DataA.ForEach(arFunctor);
    }

private:
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;  // 58
    float fCachedWeight;  // 70
    unsigned char unknown074[0x4];
    mutable BSReadWriteLock RWLock;  // 78
};

// The closure of TESObjectREFR::ForEachInventoryItem's lambda (its captures in the compiler's order and kind, and its call
// operator). It sits at namespace scope: the compiler emits the members of a class declared inside a function as separate
// functions, as it does a lambda's, and the checker takes only the target's; here they stay inline.
template <class TFunctor>
struct ContainerItemVisit
{
    BGSInventoryItem& ritem;
    const TFunctor& arFunctor;

    // Declared only: it runs only inside the declared-only FUN_140bcfe60 instance, so it is not part of this function's bytes.
    BSContainer::ForEachResult operator()(ContainerObject* apContObj) const;
};

// src: PC_PDB_2019 0x14047fee0 (GetLock); src: PDB 1.10.155 (bases, members, ForEachInventoryItem; HasContainer under its
// placeholder: the shared map has no name for it). A private stand-in: the shared TESObjectREFR header declares none of these
// members yet.
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    REFR_LOCK* GetLock() const;

    // src: PDB 1.10.155 TESObjectREFR::HasContainer
    TESContainer* FUN_1404011f0() const;

    template <class TFunctor>
    void ForEachInventoryItem(const TFunctor& arFunctor, bool abSkipIfOriginalContainer) const
    {
        if (pInventoryList)
        {
            pInventoryList->ForEach(arFunctor);
        }
        else if (!abSkipIfOriginalContainer)
        {
            TESContainer* pContainer = FUN_1404011f0();
            if (pContainer)
            {
                BGSInventoryItem& ritem = BGSInventoryItem::GetScratchItem();

                // The lambda of this function, written out as the closure the compiler generates (its captures and its call
                // operator), because the checker binds only placeholders.
                const ContainerItemVisit<TFunctor> itemVisit = { ritem, arFunctor };
                pContainer->FUN_140bcfe60(itemVisit);
            }
        }
    }

    unsigned char unknown0B8[0x40];

protected:
    BGSInventoryList* pInventoryList;  // F8
    unsigned char unknown100[0x10];
};

// src: PDB 1.10.155 (class Actor: the primary base; the size, 0x490; the other bases and the members are one gap)
class Actor : public TESObjectREFR
{
public:
    unsigned char unknown110[0x380];
};

// src: PDB 1.10.155 (class PlayerCharacter: the primary base; the size, 0xE10; the other bases and the members are one gap)
class PlayerCharacter : public Actor
{
public:
    unsigned char unknown490[0x980];
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the members, QKey and QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage base, pNext, QKey and QValue)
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

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (struct template BSIntToType)
template <int TypeValue>
struct BSIntToType
{
};

namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC: the eight-byte form and the one that picks it by size)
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

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members and the two GetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::EntryType EntryType;

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = &apTable[aHashValue & (uiSize - 1)];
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

    template <class TResult>
    bool GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, TResult& aValue) const
    {
        const EntryType* pEntry = GetAt(apTable, auiHashValue, aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table and GetAtImpl)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const { return this->GetAt(pTable, this->Hash(aKey), aKey, aValue); }

private:
    typename TTraits::EntryType* pTable;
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

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and GetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PC_PDB_2019 0x142114620 (GetTextureName); src: PDB 1.10.155 (members)
class BSScaleformExternalTexture
{
public:
    const char* GetTextureName() const;

private:
    NiPointer<NiTexture> spGamebryoTexture;
    unsigned int uiRenderTarget;
    BSFixedString TexturePath;
};

// src: PC_PDB_2019 0x141ac8040 (Play); src: PDB 1.10.155 (members; Stop under its placeholder: the shared map has no name for it)
class BSSoundHandle
{
public:
    bool Play();

    // src: PDB 1.10.155 BSSoundHandle::Stop
    bool FUN_141ac8110();

protected:
    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x10; its Scaleform FunctionHandler base is left out)
class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();

    unsigned char unknown008[0x8];
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x10)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();

    unsigned char unknown008[0x8];
};

// src: PDB 1.10.155 (bases; the size, 0x70)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    unsigned char unknown020[0x50];
};

// src: PDB 1.10.155 (base; the size, 0xE0)
class GameMenuBase : public IMenu
{
public:
    unsigned char unknown070[0x70];
};

// src: PC_PDB_2019 0x140bc7460, 0x140bc87c0, 0x140bc94d0, 0x140bca4c0, 0x140bcac60 (Call, SetMode, SetHeaderText, OnMenuItemPress,
// OnHolotapeActivate); src: PDB 1.10.155 (base, the mode enumeration up to the last mode the code sets, CurrentModeIs,
// HackingIsActive, members; the size, 0x268)
class TerminalMenu : public GameMenuBase
{
public:
    enum Mode
    {
        TMM_INIT = 0,
        TMM_HACK = 1,
        TMM_LOGIN = 2,
        TMM_LIST = 3
    };

    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);

    void SetMode(Mode aeNewMode);
    bool CurrentModeIs(Mode aeMode) const { return eMode == aeMode; }
    void SetHeaderText();
    bool HackingIsActive() const;
    void OnMenuItemPress();
    bool OnHolotapeActivate();

private:
    Scaleform::GFx::Value gfxMenuElements[6];  // E0
    unsigned char unknown1A0[0x48];
    BSTHashMap<void*, unsigned int, BSTDefaultScatterTable> LastSelectionMap;  // 1E8
    unsigned char unknown218[0x8];
    BSScaleformExternalTexture DisplayImage;  // 220
    BSSoundHandle hCharScrollLoop;  // 238
    Mode eMode;  // 240
    unsigned char unknown244[0x1C];
    bool bAutoEjectHolotapeOnExit;  // 260
    bool CancelPressRegistered;  // 261
    bool AutoLoadHolotape;  // 262
};

namespace TerminalMenuUtils
{
    extern NiPointer<TESObjectREFR> DAT_145a68e40;   // TerminalMenuUtils::spTerminalRef (src: PDB 1.10.155; no map name)
    extern BGSTerminal* DAT_145a68c38;   // TerminalMenuUtils::pTerminalObj (src: PDB 1.10.155; no map name)
}

extern NiPointer<PlayerCharacter> DAT_145aa4388;   // pPlayer (src: PDB 1.10.155; no map name)

namespace HackingGame
{
    extern unsigned char DAT_145a68d46;   // HackingGame::ucFlags (src: PDB 1.10.155; no map name)
    extern unsigned int DAT_143782940;   // HackingGame::uiNumGuesses (src: PDB 1.10.155; no map name)

    // src: PC_PDB_2019 0x140bcdd40, 0x140bcd500
    void SetSelection(unsigned int, unsigned int);
    void MakeSelection();
}

namespace UIUtils
{
    // src: PC_PDB_2019 0x1412be320
    void PlayMenuSound(const char* apSoundName);
}

// src: PC_PDB_2019 0x143731bf8
extern SettingT<GameSettingCollection> iTerminalDisplayRate;

// The closure of TerminalMenu::Call's lambda (its captures in the compiler's order and kind, and its call operator), at
// namespace scope for the reason given at ForEachInventoryItem's closure.
struct HasKeyVisit
{
    bool& bhasKey;
    REFR_LOCK*& plock;

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        bhasKey = arItem.QObject() == plock->pKey;
        return bhasKey ? BSContainer::Stop : BSContainer::Continue;
    }
};

void TerminalMenu::Call(const Scaleform::GFx::FunctionHandler::Params& params)
{
    const int iCallID = static_cast<int>(reinterpret_cast<__int64>(params.pUserData));

    switch (iCallID)
    {
    case 0:
        if (params.ArgCount == 6)
        {
            for (unsigned int uiElement = 0; uiElement < params.ArgCount; ++uiElement)
                gfxMenuElements[uiElement] = params.pArgs[uiElement];

            SetHeaderText();

            Mode eNewMode = TMM_LIST;
            if (TerminalMenuUtils::DAT_145a68e40)
            {
                REFR_LOCK* plock = TerminalMenuUtils::DAT_145a68e40->GetLock();
                if (plock)
                {
                    if (plock->IsLocked())
                    {
                        eNewMode = TMM_HACK;
                    }
                    else if (plock->pKey)
                    {
                        bool bhasKey = false;

                        // The lambda of this function, written out as the closure the compiler generates (its captures and its
                        // call operator), because the checker binds only placeholders.
                        const HasKeyVisit hasKeyVisit = { bhasKey, plock };
                        DAT_145aa4388->ForEachInventoryItem(hasKeyVisit, false);

                        if (bhasKey)
                            eNewMode = TMM_LOGIN;
                    }
                }
            }

            SetMode(eNewMode);
        }
        break;

    case 1:
        UIUtils::PlayMenuSound(params.pArgs[0].ToString().ToCStr());
        break;

    case 2:
        if (!AutoLoadHolotape)
        {
            if (params.pArgs[0].GetBool())
                hCharScrollLoop.Play();
            else
                hCharScrollLoop.FUN_141ac8110();
        }
        break;

    case 3:
        OnMenuItemPress();
        break;

    case 4:
        params.pRetVal->SetUInt(39);
        break;

    case 5:
        params.pRetVal->SetUInt(16);
        break;

    case 6:
        params.pRetVal->SetString(DisplayImage.GetTextureName());
        break;

    case 7:
        HackingGame::SetSelection(params.pArgs[0].GetUInt(), params.pArgs[1].GetUInt());
        break;

    case 8:
        if (HackingIsActive())
        {
            HackingGame::MakeSelection();
            UIUtils::PlayMenuSound("UITerminalCharEnter");
        }
        break;

    case 9:
    {
        unsigned int uiLastIndex = 0xFFFFFFFF;
        params.pRetVal->SetUInt(LastSelectionMap.GetAt(TerminalMenuUtils::DAT_145a68c38, uiLastIndex) ? uiLastIndex : 0);
        break;
    }

    case 11:
        params.pRetVal->SetUInt(HackingGame::DAT_143782940);
        break;

    case 12:
        params.pRetVal->SetUInt(iTerminalDisplayRate.uValue.u);
        break;

    case 13:
        OnHolotapeActivate();
        break;
    }
}

// @f4-second-body 0x140bca410
bool TerminalMenu::HackingIsActive() const
{
    return CurrentModeIs(TMM_HACK) && (HackingGame::DAT_145a68d46 & 1) && !(HackingGame::DAT_145a68d46 & 4);
}
}   // namespace f4m_140bc7460
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
