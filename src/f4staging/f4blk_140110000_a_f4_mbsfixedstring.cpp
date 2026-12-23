// src/f4staging/f4blk_140110000_a_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14011a850
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_14011a850 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (class BSNonReentrantSpinLock, member uiLock, the methods Lock and Unlock with their bodies, the size, 0x4)
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        unsigned int uiSpinCount = 0;

        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&uiLock), 1, 0) != 0)
        {
            if (uiSpinCount < 10000)
            {
                ++uiSpinCount;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }

        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&uiLock), 0);
    }

    unsigned int uiLock;   // 0x0
};

// src: PDB 1.10.155 (the function GenerateCRC and its parameters)
namespace BSCRC32 { void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiInit); }

// src: PDB 1.10.155 (struct template BSIntToType)
template <int TypeValue>
struct BSIntToType
{
};

// src: PDB 1.10.155 (function templates CRC: the eight-byte form and the one that picks it by size)
namespace BSCRC32
{
    template <class TKeyData>
    unsigned int CRC(const TKeyData& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class TKeyData>
    unsigned int CRC(const TKeyData& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(TKeyData)>());
    }
}

class BSEventFlag;

namespace BSResource
{
    // src: PDB 1.10.155 (enumerators)
    enum ErrorCode
    {
        EC_NONE = 0,
        EC_NOT_EXIST = 1,
        EC_INVALID_PATH = 2,
        EC_FILE_ERROR = 3,
        EC_INVALID_TYPE = 4,
        EC_MEMORY_ERROR = 5,
        EC_BUSY = 6,
        EC_INVALID_PARAM = 7,
        EC_UNSUPPORTED = 8
    };

    struct Info;
    enum SeekMode;

    // src: PDB 1.10.155 (the destructor in slot 0, virtual slots 1 to 4, IncRef, DecRef, Close, QFlags, OrUserFlags and AndUserFlags with their parameters, members; the size, 0x10)
    class StreamBase
    {
    public:
        virtual ~StreamBase();
        virtual ErrorCode DoOpen() = 0;
        virtual void DoClose() = 0;
        virtual unsigned __int64 DoGetKey() const;
        virtual ErrorCode DoGetInfo(Info& arInfo);

        unsigned int IncRef()
        {
            unsigned int uiSeenFlags = uiFlags;
            unsigned int uiOldFlags;
            unsigned int uiNewFlags;
            do
            {
                uiOldFlags = uiSeenFlags;
                uiNewFlags = uiOldFlags + 0x1000;
                uiSeenFlags = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiNewFlags, uiOldFlags);
            } while (uiSeenFlags != uiOldFlags);
            return uiNewFlags & 0xFFFFF000;
        }

        unsigned int DecRef()
        {
            unsigned int uiSeenFlags = uiFlags;
            unsigned int uiOldFlags;
            unsigned int uiNewFlags;
            do
            {
                uiOldFlags = uiSeenFlags;
                uiNewFlags = uiOldFlags - 0x1000;
                uiSeenFlags = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiNewFlags, uiOldFlags);
            } while (uiSeenFlags != uiOldFlags);
            return uiNewFlags & 0xFFFFF000;
        }

        unsigned int QFlags() const { return uiFlags; }

        void OrUserFlags(unsigned int auiMask)
        {
            unsigned int uiOldFlags;
            do
            {
                uiOldFlags = uiFlags;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiOldFlags | auiMask, uiOldFlags) != uiOldFlags);
        }

        void AndUserFlags(unsigned int auiMask)
        {
            unsigned int uiOldFlags;
            do
            {
                uiOldFlags = uiFlags;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiOldFlags & auiMask, uiOldFlags) != uiOldFlags);
        }

        void Close()
        {
            AndUserFlags(0xfffffff1);
            DoClose();
        }

        unsigned int uiTotalSize;   // 0x8
        unsigned int uiFlags;       // 0xc
    };

    class Stream;
}

// src: PDB 1.10.155 (class template, Acquire and Release with their parameter)
template <class TManaged>
struct BSTSmartPointerIntrusiveRefCount
{
    static TManaged* Acquire(TManaged* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(TManaged* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0) delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, member, the default constructor, the destructor, the copy assignment, the dereference; the size, 0x8)
template <class TManaged, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefCountPolicy<TManaged>::Release(pPtr); }

    TManaged* operator->() const { return pPtr; }
    TManaged& operator*() const { return *pPtr; }
    bool operator!() const { return pPtr == 0; }

    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        if (aRhs.pPtr != pPtr)
        {
            TManaged* pOldPtr = pPtr;
            pPtr = RefCountPolicy<TManaged>::Acquire(aRhs.pPtr);
            RefCountPolicy<TManaged>::Release(pOldPtr);
        }
        return *this;
    }

    TManaged* pPtr;   // 0x0
};

namespace BSResource
{
    // src: PDB 1.10.155 (base, the destructor in slot 0, virtual slots 5 to 19; the size, 0x10)
    class Stream : public StreamBase
    {
    public:
        virtual ~Stream();
        virtual void DoClone(BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arClone) const = 0;
        virtual ErrorCode DoRead(void* apBuffer, unsigned __int64 auiSize, unsigned __int64& aruiBytesRead) const = 0;
        virtual ErrorCode DoReadAt(void* apBuffer, unsigned __int64 auiSize, unsigned __int64& aruiBytesRead) const;
        virtual ErrorCode DoWrite(const void* apBuffer, unsigned __int64 auiSize, unsigned __int64& aruiBytesWritten) const = 0;
        virtual ErrorCode DoSeek(__int64 aiOffset, SeekMode aeMode, unsigned __int64& aruiNewPosition) const = 0;
        virtual ErrorCode DoSetEndOfStream();
        virtual ErrorCode DoPrefetchAt(unsigned __int64 auiOffset, unsigned __int64 auiSize, unsigned int auiTag) const;
        virtual ErrorCode DoStartTaggedPrioritizedRead(void* apBuffer, unsigned __int64 auiSize, unsigned __int64 auiOffset, unsigned int auiTag,
                                                       volatile unsigned int* apuiUserTag, unsigned int& aruiTag, BSEventFlag* apEvent) const;
        virtual ErrorCode DoWaitTags(volatile unsigned int* apuiTag, unsigned int auiTagCount, BSEventFlag* apEvent) const;
        virtual ErrorCode DoPrefetchAll(unsigned int auiTag) const;
        virtual bool DoGetName(BSFixedString& arResult) const;
        virtual ErrorCode DoCreateAsync(BSTSmartPointer<class AsyncStream, BSTSmartPointerIntrusiveRefCount>& arAsyncStream) const;
        virtual bool DoQTaggedPrioritizedReadSupported() const;
        virtual ErrorCode DoCreateOp(BSTSmartPointer<class ICacheDriveOp, BSTSmartPointerIntrusiveRefCount>& arOp, const char* apName) const;
        virtual bool DoGetIsFromArchive() const;
    };
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookupKey>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookupKey& arKey) const { return BSCRC32::CRC(arKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: Key, Value, QKey, QValue; the size, 0x10)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

    TLookupKey Key;         // 0x0
    TMappedValue Value;     // 0x8
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: base, pNext, destructor, operator=, QKey, QValue; the size, 0x18)
template <class TLookupKey, class TMappedValue, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookupKey, TMappedValue>
{
    ~BSTScatterTableEntry() { pNext = 0; }

    const BSTScatterTableEntry& operator=(const BSTScatterTableEntry& arRhs)
    {
        this->Key = arRhs.Key;
        this->Value = arRhs.Value;
        pNext = arRhs.pNext;
        return *this;
    }

    const TLookupKey& QKey() const { return TStorage<TLookupKey, TMappedValue>::QKey(); }
    const TMappedValue& QValue() const { return TStorage<TLookupKey, TMappedValue>::QValue(); }

    BSTScatterTableEntry* pNext;   // 0x10
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; typedef names are ours)
template <class TLookupKey, class TMappedValue, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int uiMinSize>
struct BSTScatterTableTraits
{
    typedef TLookupKey KeyType;
    typedef TMappedValue ValueType;
    typedef BSTScatterTableEntry<TLookupKey, TMappedValue, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel)
template <class TTableTraits>
class BSTScatterTableKernel : public TTableTraits, public TTableTraits::HashPolicyType
{
public:
    typedef typename TTableTraits::KeyType KeyType;
    typedef typename TTableTraits::ValueType ValueType;
    typedef typename TTableTraits::EntryType EntryType;

    unsigned int HashToIndex(unsigned int auiHash) const { return auiHash & (uiSize - 1); }
    const EntryType* HashToEntry(const EntryType* apTable, unsigned int auiHash) const { return &apTable[HashToIndex(auiHash)]; }
    static void DestructEntry(EntryType* apEntry) { apEntry->~EntryType(); }

protected:
    unsigned int uiSize;        // 0x4
    unsigned int uiFree;        // 0x8
    unsigned int uiLastFree;    // 0xc
    EntryType* pTerminator;     // 0x10
};

// src: PDB 1.10.155 (class template BSTScatterTableBase)
template <class TTableTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTableTraits>, public BSTScatterTableHeapAllocator<typename TTableTraits::EntryType>
{
public:
    typedef BSTScatterTableKernel<TTableTraits> KernelType;
    typedef typename TTableTraits::KeyType KeyType;
    typedef typename TTableTraits::ValueType ValueType;
    typedef typename TTableTraits::EntryType EntryType;

    // src: PDB 1.10.155 (struct BSTScatterTableBase::ConstIterator)
    struct ConstIterator
    {
        ConstIterator() : pCurr(0), pEnd(0) {}
        ConstIterator(EntryType* apCurr, const EntryType* apEnd) : pCurr(apCurr), pEnd(apEnd) {}
        ConstIterator(const ConstIterator& arRhs) : pCurr(arRhs.pCurr), pEnd(arRhs.pEnd) {}
        ~ConstIterator() {}

        static bool IsEndOrValid(const EntryType* apCurr, const EntryType* apEnd) { return apCurr >= apEnd || apCurr->pNext != 0; }
        bool operator!=(const ConstIterator& arRhs) const { return pCurr != arRhs.pCurr; }
        const ConstIterator& operator++()
        {
            do
            {
                ++pCurr;
            } while (pCurr < pEnd && !pCurr->pNext);
            return *this;
        }

        EntryType* pCurr;             // 0x0
        const EntryType* pEnd;        // 0x8
    };

    // src: PDB 1.10.155 (struct BSTScatterTableBase::Iterator)
    struct Iterator : public ConstIterator
    {
        Iterator() : ConstIterator() {}
        Iterator(EntryType* apCurr, const EntryType* apEnd) : ConstIterator(apCurr, apEnd) {}
        Iterator(const Iterator& arRhs) : ConstIterator(arRhs) {}

        const Iterator& operator=(const Iterator& arRhs)
        {
            pCurr = arRhs.pCurr;
            pEnd = arRhs.pEnd;
            return *this;
        }

        const Iterator& operator++()
        {
            ConstIterator::operator++();
            return *this;
        }
    };

protected:
    Iterator BeginImpl()
    {
        EntryType* pCurr = 0;
        const EntryType* pEnd = 0;
        if (pTable)
        {
            pEnd = pTable + this->uiSize;
            pCurr = pTable;
            while (!ConstIterator::IsEndOrValid(pCurr, pEnd))
                ++pCurr;
        }
        return Iterator(pCurr, pEnd);
    }

    Iterator EndImpl()
    {
        EntryType* pEnd = pTable ? pTable + this->uiSize : 0;
        return Iterator(pEnd, pEnd);
    }

    Iterator RemoveAtImpl(const Iterator& aWhere)
    {
        EntryType* pEntry = aWhere.pCurr;
        if (pEntry)
        {
            EntryType* pNext = pEntry->pNext;
            if (pNext)
            {
                if (pNext == this->pTerminator)
                {
                    EntryType* pPrev = const_cast<EntryType*>(this->HashToEntry(pTable, this->Hash(pEntry->QKey())));
                    if (pPrev != pEntry)
                    {
                        while (pPrev->pNext != pEntry)
                            pPrev = pPrev->pNext;
                        pPrev->pNext = this->pTerminator;
                    }
                    pNext = pEntry;
                    ++pEntry;
                }
                else
                {
                    *pEntry = *pNext;
                    if (pNext < pEntry)
                        ++pEntry;
                }
                KernelType::DestructEntry(pNext);
                ++this->uiFree;
            }
            while (!ConstIterator::IsEndOrValid(pEntry, aWhere.pEnd))
                ++pEntry;
        }
        return Iterator(pEntry, aWhere.pEnd);
    }

    EntryType* pTable;   // 0x20
};

// src: PDB 1.10.155 (class template BSTScatterTable)
template <class TLookupKey, class TMappedValue, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int uiMinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookupKey, TMappedValue, TStorage, THashPolicy<TLookupKey>, TAllocator<BSTScatterTableEntry<TLookupKey, TMappedValue, TStorage> >, uiMinSize> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable)
template <class TLookupKey, class TMappedValue>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookupKey, TMappedValue, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8> {};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the size, 0x1; typedef names are ours)
template <class TLookupKey, class TMappedValue, class TTableType>
struct BSTHashMapTraits
{
    typedef TLookupKey KeyType;
    typedef TMappedValue ValueType;
    typedef TTableType TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: bases, Begin, End and RemoveAt by iterator; the size, 0x30)
template <class TTableTraits>
class BSTHashMapBase : public TTableTraits, private TTableTraits::TableType
{
public:
    typedef typename TTableTraits::TableType TableType;
    typedef typename TableType::Iterator Iterator;

    Iterator Begin() { return this->BeginImpl(); }
    Iterator End() { return this->EndImpl(); }
    Iterator RemoveAt(const Iterator& aWhere) { return this->RemoveAtImpl(aWhere); }
};

// src: PDB 1.10.155 (class template BSTHashMap; the size, 0x30)
template <class TLookupKey, class TMappedValue, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookupKey, TMappedValue, TTable<TLookupKey, TMappedValue> > >
{
};

// a .data lock with no name in the shared map: the registered-archive lock (src: PDB 1.10.155)
extern BSNonReentrantSpinLock DAT_1458d30a4;

// a .data scatter table with no name in the shared map: the registered archives (src: PDB 1.10.155)
extern BSTHashMap<BSFixedString, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> DAT_1436d5350;

// src: PDB 1.10.155 (class TESDataHandler, the method CloseAllRegisteredArchives)
class TESDataHandler
{
public:
    void CloseAllRegisteredArchives();
};

// src: PC_PDB_2019 0x14011a850
void TESDataHandler::CloseAllRegisteredArchives()
{
    DAT_1458d30a4.Lock();
    {
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream; // the current entry's stream, held across iterations (the assignment compares against the previous iteration's stream); 714 B with it, 626 B with a fresh temporary in each iteration

    typedef BSTHashMap<BSFixedString, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>::Iterator ArchiveIterator;

    for (ArchiveIterator iter = DAT_1436d5350.Begin(); iter != DAT_1436d5350.End(); iter = DAT_1436d5350.RemoveAt(iter))
    {
        if (iter.pCurr)
            spStream = iter.pCurr->QValue();

        if ((spStream->QFlags() & 8) != 0)
            spStream->Close();
    }
    }
    DAT_1458d30a4.Unlock();
}
}   // namespace f4m_14011a850
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
